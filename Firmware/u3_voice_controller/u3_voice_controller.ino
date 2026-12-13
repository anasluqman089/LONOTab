#include <Arduino.h>
#include <Wire.h>
#include <SD_MMC.h>
#include <FS.h>
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>
#include <driver/i2s.h>
#include <esp_loader.h>
#include <esp32_port.h>

#define BTN_ASK_PIN     1   // SW3
#define BTN_SAVE_PIN    2   // SW4
#define BTN_QUIZ_PIN    42  // SW5
#define LED_PIN         38  // 2x4 WS2812B-V5
#define NUM_LEDS        8

#define MIC_WS_PIN      4   // ICS-43434
#define MIC_SCK_PIN     5
#define MIC_SD_PIN      6

#define SPK_BCLK_PIN    7   // MAX98357A
#define SPK_LRC_PIN     8
#define SPK_DIN_PIN     9

#define I2C_SDA_PIN     15  // MAX17048G
#define I2C_SCL_PIN     16
#define MAX17048_ADDR   0x36

#define SD_CLK_PIN      39  // 1-bit SDMMC
#define SD_CMD_PIN      40
#define SD_D0_PIN       41

#define U7_TX_PIN       43  // To U7 RXD0 (IO44)
#define U7_RX_PIN       44  // To U7 TXD0 (IO43)
#define U7_EN_PIN       17  // U7 Reset
#define U7_IO0_PIN      18  // U7 Boot

enum AppMode { MODE_TUTOR, MODE_NOTES, MODE_QUIZ };
AppMode currentMode = MODE_TUTOR;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
String currentTopicId = "bio_cell_structure";
int savedNoteIndex = 1;
int totalSavedNotes = 0;
unsigned long lastSaveClickTime = 0;
bool waitingForDoubleClick = false;

void setMatrixColor(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness = 40) {
  strip.setBrightness(brightness);
  for (int i = 0; i < NUM_LEDS; i++) strip.setPixelColor(i, strip.Color(r, g, b));
  strip.show();
}

float readBatteryPercent() {
  Wire.beginTransmission(MAX17048_ADDR);
  Wire.write(0x04);
  if (Wire.endTransmission(false) != 0) return -1.0f;
  Wire.requestFrom(MAX17048_ADDR, 2);
  if (Wire.available() == 2) return Wire.read() + (Wire.read() / 256.0f);
  return -1.0f;
}

bool flashBinaryToU7(const char* sdPath, uint32_t flashAddr) {
  File bin = SD_MMC.open(sdPath);
  if (!bin) return false;
  size_t fileSize = bin.size();

  if (esp_loader_flash_start(flashAddr, fileSize, 1024) != ESP_LOADER_SUCCESS) {
    bin.close();
    return false;
  }

  uint8_t buf[1024];
  while (bin.available()) {
    int len = bin.read(buf, sizeof(buf));
    if (esp_loader_flash_write(buf, len) != ESP_LOADER_SUCCESS) {
      bin.close();
      return false;
    }
  }
  bin.close();
  return true;
}

void checkAndUpdateU7FromSD() {
  if (!SD_MMC.exists("/firmware_u7/u7_pengpt.bin")) return;

  setMatrixColor(0, 0, 255);
  Serial1.end();

  loader_esp32_config_t config = {
    .baud_rate = 115200,
    .uart_port = UART_NUM_1,
    .uart_rx_pin = U7_RX_PIN,
    .uart_tx_pin = U7_TX_PIN,
    .reset_trigger_pin = U7_EN_PIN,
    .gpio0_trigger_pin = U7_IO0_PIN,
  };

  if (loader_port_esp32_init(&config) == ESP_LOADER_SUCCESS) {
    esp_loader_connect_args_t connect_config = ESP_LOADER_CONNECT_DEFAULT();
    if (esp_loader_connect(&connect_config) == ESP_LOADER_SUCCESS) {
      esp_loader_change_transmission_rate(921600);
      loader_port_change_transmission_rate(921600);

      bool okApp = flashBinaryToU7("/firmware_u7/u7_pengpt.bin", 0x10000);
      bool okWeights = true;
      if (SD_MMC.exists("/firmware_u7/pengpt_weights.bin")) {
        okWeights = flashBinaryToU7("/firmware_u7/pengpt_weights.bin", 0x410000);
      }

      if (okApp && okWeights) {
        SD_MMC.rename("/firmware_u7/u7_pengpt.bin", "/firmware_u7/u7_pengpt.done");
        if (SD_MMC.exists("/firmware_u7/pengpt_weights.bin")) {
          SD_MMC.rename("/firmware_u7/pengpt_weights.bin", "/firmware_u7/pengpt_weights.done");
        }
      }
      esp_loader_reset_target();
    }
    loader_port_esp32_deinit();
  }

  pinMode(U7_EN_PIN, INPUT);
  pinMode(U7_IO0_PIN, INPUT);
  Serial1.begin(115200, SERIAL_8N1, U7_RX_PIN, U7_TX_PIN);
}

void initI2S() {
  i2s_config_t mic_cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false
  };
  i2s_pin_config_t mic_pins = {
    .bck_io_num = MIC_SCK_PIN,
    .ws_io_num = MIC_WS_PIN,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = MIC_SD_PIN
  };
  i2s_driver_install(I2S_NUM_0, &mic_cfg, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &mic_pins);

  i2s_config_t spk_cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false
  };
  i2s_pin_config_t spk_pins = {
    .bck_io_num = SPK_BCLK_PIN,
    .ws_io_num = SPK_LRC_PIN,
    .data_out_num = SPK_DIN_PIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  i2s_driver_install(I2S_NUM_1, &spk_cfg, 0, NULL);
  i2s_set_pin(I2S_NUM_1, &spk_pins);
}

void playWavFile(const char* path) {
  File wav = SD_MMC.open(path);
  if (!wav) return;
  wav.seek(44);

  uint8_t buf[512];
  size_t bytesWritten;
  while (wav.available()) {
    int len = wav.read(buf, sizeof(buf));
    i2s_write(I2S_NUM_1, buf, len, &bytesWritten, portMAX_DELAY);
  }
  wav.close();
  i2s_zero_dma_buffer(I2S_NUM_1);
}

void runKssmTopic(String topicId) {
  currentTopicId = topicId;
  File f = SD_MMC.open("/kssm/" + topicId + ".json");
  if (!f) return;

  JsonDocument doc;
  deserializeJson(doc, f);
  f.close();

  String formula = doc["formula"] | "LearnSketch";
  formula.replace("\n", "\\n"); // Escape newlines for single-line UART transport
  const char* audioPath = doc["audio"] | "/audio/default.wav";

  setMatrixColor(255, 255, 255);
  Serial1.printf("WRITE:%s\n", formula.c_str());

  if (doc["draw"].is<JsonArray>()) {
    String drawJson;
    serializeJson(doc["draw"], drawJson);
    Serial1.printf("DRAW:%s\n", drawJson.c_str());
  }

  playWavFile(audioPath);
  setMatrixColor(0, 180, 255);
}

void saveCurrentNote(int noteIdx) {
  File f = SD_MMC.open("/saved_notes/note_" + String(noteIdx) + ".json", FILE_WRITE);
  if (!f) return;
  JsonDocument doc;
  doc["topic_id"] = currentTopicId;
  serializeJson(doc, f);
  f.close();
}

void loadSavedNote(int noteIdx) {
  File f = SD_MMC.open("/saved_notes/note_" + String(noteIdx) + ".json");
  if (!f) return;
  JsonDocument doc;
  deserializeJson(doc, f);
  f.close();
  runKssmTopic(doc["topic_id"].as<String>());
}

void setup() {
  pinMode(U7_EN_PIN, INPUT);
  pinMode(U7_IO0_PIN, INPUT);
  pinMode(BTN_ASK_PIN, INPUT);
  pinMode(BTN_SAVE_PIN, INPUT);
  pinMode(BTN_QUIZ_PIN, INPUT);

  strip.begin();
  setMatrixColor(0, 180, 255);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Serial1.begin(115200, SERIAL_8N1, U7_RX_PIN, U7_TX_PIN);

  SD_MMC.setPins(SD_CLK_PIN, SD_CMD_PIN, SD_D0_PIN);
  if (!SD_MMC.begin("/sdcard", true)) {
    setMatrixColor(255, 0, 0);
    while (1) delay(100);
  }

  if (!SD_MMC.exists("/saved_notes")) SD_MMC.mkdir("/saved_notes");
  checkAndUpdateU7FromSD();
  initI2S();

  if (readBatteryPercent() >= 0 && readBatteryPercent() < 15.0f) {
    setMatrixColor(255, 40, 0);
    delay(1000);
  }
  setMatrixColor(0, 180, 255);
}

void loop() {
  if (digitalRead(BTN_ASK_PIN) == LOW) {
    delay(30);
    if (currentMode == MODE_TUTOR) {
      setMatrixColor(0, 255, 120);
      while (digitalRead(BTN_ASK_PIN) == LOW) {
        int32_t samples[64];
        size_t bytesRead;
        i2s_read(I2S_NUM_0, samples, sizeof(samples), &bytesRead, 10);
      }
      runKssmTopic("bio_cell_structure");
    } else if (currentMode == MODE_NOTES) {
      if (savedNoteIndex < totalSavedNotes) savedNoteIndex++;
      loadSavedNote(savedNoteIndex);
      while (digitalRead(BTN_ASK_PIN) == LOW) delay(10);
    }
  }

  if (digitalRead(BTN_SAVE_PIN) == LOW) {
    delay(30);
    while (digitalRead(BTN_SAVE_PIN) == LOW) delay(10);
    unsigned long now = millis();
    if (waitingForDoubleClick && (now - lastSaveClickTime < 400)) {
      waitingForDoubleClick = false;
      currentMode = (currentMode == MODE_NOTES) ? MODE_TUTOR : MODE_NOTES;
      if (currentMode == MODE_NOTES && totalSavedNotes > 0) {
        setMatrixColor(255, 160, 0);
        loadSavedNote(savedNoteIndex);
      } else {
        currentMode = MODE_TUTOR;
        setMatrixColor(0, 180, 255);
        Serial1.println("CLEAR");
      }
    } else {
      waitingForDoubleClick = true;
      lastSaveClickTime = now;
    }
  }

  if (waitingForDoubleClick && (millis() - lastSaveClickTime >= 400)) {
    waitingForDoubleClick = false;
    if (currentMode == MODE_TUTOR) {
      totalSavedNotes++;
      saveCurrentNote(totalSavedNotes);
      setMatrixColor(0, 255, 0);
      delay(300);
      setMatrixColor(0, 180, 255);
    }
  }

  if (digitalRead(BTN_QUIZ_PIN) == LOW) {
    delay(30);
    while (digitalRead(BTN_QUIZ_PIN) == LOW) delay(10);
    if (currentMode == MODE_NOTES) {
      if (savedNoteIndex > 1) savedNoteIndex--;
      loadSavedNote(savedNoteIndex);
    } else {
      currentMode = (currentMode == MODE_QUIZ) ? MODE_TUTOR : MODE_QUIZ;
      if (currentMode == MODE_QUIZ) {
        setMatrixColor(180, 0, 255);
        Serial1.println("WRITE:QUIZ: Name the organelle that makes ATP energy.");
      } else {
        setMatrixColor(0, 180, 255);
      }
    }
  }
}
