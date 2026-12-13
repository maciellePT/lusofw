/*
 * GDFU radio update target for ESP32. See GdfuTarget.h and GdfuTargetCore.h.
 */
#if defined(ESP32) && defined(LUSOFW_GDFU_TARGET)

#include "GdfuTarget.h"

#include <SPI.h>
#include <esp_ota_ops.h>
#include <esp_system.h>
#include <esp_attr.h>
#include <esp_task_wdt.h>
#include <helpers/ui/DisplayDriver.h>

#include "GdfuImageStream.h"
#include "GdfuRadio.h"
#include "GdfuTargetCore.h"

#ifndef GDFU_TARGET_IDLE_MS
  #define GDFU_TARGET_IDLE_MS (5UL * 60UL * 1000UL)   // no proxy for 5 min: back to the mesh
#endif
#ifndef GDFU_TARGET_CONFIRM_MS
  #define GDFU_TARGET_CONFIRM_MS 60000UL              // new firmware confirmed after 1 min up
#endif
#define GDFU_TARGET_MAGIC 0x47444655UL                // "GDFU"

RTC_NOINIT_ATTR static uint32_t s_gdfu_magic;

// Keep a firmware that came over the air in "pending verify" until gdfuTargetConfirmLoop()
// confirms it, instead of the Arduino core confirming it at boot. A reset before that rolls
// back to the previous firmware.
extern "C" bool verifyRollbackLater() { return true; }

uint32_t gdfuTargetId() {
  uint8_t mac[6] = { 0 };
  esp_efuse_mac_get_default(mac);
  uint32_t const id = ((uint32_t)mac[2] << 24) | ((uint32_t)mac[3] << 16) | ((uint32_t)mac[4] << 8) | mac[5];
  return id ? id : 0x01020304u;
}

void gdfuTargetArm() { s_gdfu_magic = GDFU_TARGET_MAGIC; }

bool gdfuTargetRequested() {
  bool const req = (s_gdfu_magic == GDFU_TARGET_MAGIC) && esp_reset_reason() == ESP_RST_SW;
  s_gdfu_magic = 0;
  return req;
}

void gdfuTargetConfirmLoop() {
  static bool done = false;
  if (done || millis() < GDFU_TARGET_CONFIRM_MS) return;
  done = true;
  esp_ota_img_states_t st;
  const esp_partition_t* running = esp_ota_get_running_partition();
  if (running && esp_ota_get_state_partition(running, &st) == ESP_OK && st == ESP_OTA_IMG_PENDING_VERIFY) {
    esp_ota_mark_app_valid_cancel_rollback();
  }
}

namespace {

class EspTargetIO : public GdfuTargetIO {
public:
  EspTargetIO(GdfuRadio& r, GdfuImageStream* st, DisplayDriver* d, int8_t led, uint32_t id, uint8_t profile)
    : _radio(r), _stream(st), _disp(d), _led(led), _id(id), _profile(profile) { _writer.h = &_h; }

  uint32_t nowMs() override { return millis(); }

  bool radioSend(const uint8_t* buf, size_t len) override {
    if (_led >= 0) digitalWrite(_led, HIGH);
    bool const ok = _radio.send(buf, len, 200);
    if (_led >= 0) digitalWrite(_led, LOW);
    return ok;
  }
  bool radioRecv(uint8_t* buf, size_t cap, size_t* out_len, uint32_t timeout_ms) override {
    int8_t rssi = 0;
    bool const ok = _radio.recv(buf, cap, out_len, &rssi, timeout_ms);
    if (ok) _rssi = rssi;
    refresh(false);
    return ok;
  }
  bool radioSetTxPower(uint8_t dbm) override { _dbm = dbm; return _radio.setTxPower(dbm); }

  uint32_t imageCapacity() override {
    const esp_partition_t* p = esp_ota_get_next_update_partition(NULL);
    return p ? p->size : 0;
  }
  bool imageBegin(uint32_t size) override {
    imageAbort();
    _part = esp_ota_get_next_update_partition(NULL);
    if (!_part || size > _part->size) return false;
    // Sequential writes: sectors are erased as data arrives, so START is answered at once.
    if (esp_ota_begin(_part, OTA_WITH_SEQUENTIAL_WRITES, &_h) != ESP_OK) { _h = 0; return false; }
    _open = true;
    _stream->begin(_part->size, CONFIG_IDF_FIRMWARE_CHIP_ID);
    return true;
  }
  bool imageHeaderOk(const uint8_t* d, size_t n) override {
    // Plain ESP image for this chip (refuses nRF52 images and other ESP32 chips), or a
    // GDZ1 compressed image, whose plain header is checked before anything is written.
    return _stream->header(d, n);
  }
  bool imageWrite(const uint8_t* d, size_t n) override {
    return _open && _stream->write(d, n, _writer);
  }
  bool imageEnd() override {
    if (!_open) return false;
    _open = false;
    if (!_stream->finish()) { esp_ota_abort(_h); return false; }
    return esp_ota_end(_h) == ESP_OK;   // verifies the plain ESP image (checksum, SHA-256)
  }
  bool imageActivate() override { return _part && esp_ota_set_boot_partition(_part) == ESP_OK; }
  void imageAbort() override {
    if (_open) { esp_ota_abort(_h); _open = false; }
  }

  void onProgress(uint32_t done, uint32_t total) override { _done = done; _total = total; refresh(false); }
  void onState(const char* s) override { _state = s; refresh(true); }

private:
  GdfuRadio& _radio;
  GdfuImageStream* _stream;   // 43 KB (inflate state + 32 KB window), heap, target mode only
  DisplayDriver* _disp;
  int8_t _led;
  uint32_t _id;
  uint8_t _profile;
  const esp_partition_t* _part = nullptr;
  esp_ota_handle_t _h = 0;
  bool _open = false;
  struct OtaWriter : GdfuImageWriter {
    esp_ota_handle_t* h;
    bool write(const uint8_t* d, size_t n) override { return esp_ota_write(*h, d, n) == ESP_OK; }
  } _writer;
  const char* _state = "ADV";
  uint32_t _done = 0, _total = 0, _last_draw = 0;
  int8_t _rssi = 0;
  uint8_t _dbm = 10;

  void refresh(bool force) {
    if (!_disp) return;
    uint32_t const now = millis();
    if (!force && now - _last_draw < 1000) return;
    _last_draw = now;
    char line[32];
    _disp->startFrame();
    _disp->setTextSize(1);
    _disp->setCursor(0, 0);  _disp->print("GDFU ALVO (radio)");
    snprintf(line, sizeof(line), "ID 0x%08lx", (unsigned long)_id);
    _disp->setCursor(0, 12); _disp->print(line);
    snprintf(line, sizeof(line), "%lu.%03lu MHz %ddBm", (unsigned long)(GdfuRadio::profileFrequency(_profile) / 1000000UL),
             (unsigned long)(GdfuRadio::profileFrequency(_profile) / 1000UL % 1000UL), _dbm);
    _disp->setCursor(0, 24); _disp->print(line);
    if (_total) snprintf(line, sizeof(line), "%s %lu%% %ddBm", _state, (unsigned long)((uint64_t)_done * 100 / _total), _rssi);
    else snprintf(line, sizeof(line), "%s", _state);
    _disp->setCursor(0, 36); _disp->print(line);
    _disp->setCursor(0, 48); _disp->print("RESET = sair");
    _disp->endFrame();
  }
};

}  // namespace

void gdfuTargetRun(const GdfuTargetBoardConfig& cfg, DisplayDriver* disp) {
  esp_task_wdt_delete(NULL);   // long radio waits; the loop has its own timeouts
  if (cfg.led >= 0) { pinMode(cfg.led, OUTPUT); digitalWrite(cfg.led, LOW); }

  uint32_t const id = gdfuTargetId();
  GdfuRadioPins pins = { cfg.cs, cfg.reset, cfg.busy, cfg.dio1, cfg.rxen, cfg.reset_delay_ms,
                         cfg.sck, cfg.miso, cfg.mosi };
  static GdfuRadio radio(SPI, pins);
  GdfuImageStream* stream = new GdfuImageStream();
  if (!stream) esp_restart();
  static EspTargetIO io(radio, stream, disp, cfg.led, id, cfg.profile);
  Serial.printf("GDFU target: id 0x%08lx, profile %u, board %u, slot %lu bytes\n", (unsigned long)id,
                cfg.profile, cfg.board_id, (unsigned long)io.imageCapacity());

  if (!radio.begin(cfg.profile, 10)) {
    Serial.println("GDFU target: radio init failed, back to the mesh");
    io.onState("RADIO ERR");
    delay(3000);
    esp_restart();
  }

  GdfuTargetConfig tc = { id, cfg.profile, cfg.board_id, 10, GDFU_TARGET_IDLE_MS };
  static GdfuTarget target(io, tc);
  target.begin();

  GdfuTarget::Result r;
  while ((r = target.step()) == GdfuTarget::RUNNING) {}

  Serial.println(r == GdfuTarget::DONE_ACTIVATED ? "GDFU target: new firmware, rebooting"
                                                 : "GDFU target: no proxy, back to the mesh");
  radio.standby();
  delay(100);
  esp_restart();
  for (;;) {}
}

#endif
