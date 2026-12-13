#include <Arduino.h>
#include <SPI.h>
#include <esp_partition.h>
#include <ArduinoJson.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeSerifBold18pt7b.h>
#include <Fonts/FreeSans9pt7b.h>

#define EPD_BUSY_PIN    7
#define EPD_RST_PIN     8
#define EPD_DC_PIN      9
#define EPD_CS_PIN      10
#define EPD_MOSI_PIN    11
#define EPD_SCK_PIN     12
#define LED_HB_PIN      21

GxEPD2_BW<GxEPD2_426_GDEQ0426T82, GxEPD2_426_GDEQ0426T82::HEIGHT> display(
  GxEPD2_426_GDEQ0426T82(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN)
);

int8_t* penGptWeights = nullptr;
String uartBuffer = "";

bool loadPenGptWeightsToPSRAM() {
  const esp_partition_t* part = esp_partition_find_first(
    ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_ANY, "weights"
  );
  if (!part) return false;

  penGptWeights = (int8_t*)heap_caps_malloc(part->size, MALLOC_CAP_SPIRAM);
  if (!penGptWeights) return false;

  return (esp_partition_read(part, 0, penGptWeights, part->size) == ESP_OK);
}

void renderPenGptStrokes(String formula) {
  formula.replace("\\n", "\n");

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.drawRect(10, 10, 780, 460, GxEPD_BLACK);
    display.setFont(&FreeSerifBold18pt7b);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(30, 55);
    display.print("LearnSketch KSSM Tutor");
    display.drawLine(30, 70, 770, 70, GxEPD_BLACK);
  } while (display.nextPage());

  int cursorX = 35;
  int cursorY = 135;
  for (unsigned int i = 0; i < formula.length(); i++) {
    char c = formula[i];
    if (c == '\n' || cursorX > 430) {
      cursorX = 35;
      cursorY += 48;
      if (c == '\n') continue;
    }
    display.setPartialWindow(cursorX - 5, cursorY - 35, 45, 50);
    display.firstPage();
    do {
      display.setFont(&FreeSerifBold18pt7b);
      display.setCursor(cursorX, cursorY);
      display.print(c);
    } while (display.nextPage());
    cursorX += 20;
  }

  display.hibernate();
}

void drawVectorDiagram(String jsonStr) {
  JsonDocument doc;
  if (deserializeJson(doc, jsonStr) != DeserializationError::Ok) return;
  JsonArray shapes = doc.as<JsonArray>();

  display.setFont(&FreeSans9pt7b);
  display.setTextColor(GxEPD_BLACK);

  for (JsonObject s : shapes) {
    const char* cmd = s["cmd"] | "";

    display.setPartialWindow(455, 85, 330, 375);
    display.firstPage();
    do {
      if (strcmp(cmd, "rect") == 0) {
        display.drawRect(s["x"], s["y"], s["w"], s["h"], GxEPD_BLACK);
      } else if (strcmp(cmd, "circle") == 0) {
        display.drawCircle(s["x"], s["y"], s["r"], GxEPD_BLACK);
      } else if (strcmp(cmd, "line") == 0) {
        display.drawLine(s["x1"], s["y1"], s["x2"], s["y2"], GxEPD_BLACK);
      } else if (strcmp(cmd, "arrow") == 0) {
        int x1 = s["x1"], y1 = s["y1"], x2 = s["x2"], y2 = s["y2"];
        display.drawLine(x1, y1, x2, y2, GxEPD_BLACK);
        display.fillCircle(x2, y2, 3, GxEPD_BLACK);
      } else if (strcmp(cmd, "label") == 0) {
        display.setCursor(s["x"], s["y"]);
        display.print(s["text"].as<const char*>());
      }
    } while (display.nextPage());
    delay(150);
  }

  display.hibernate();
}

void setup() {
  pinMode(LED_HB_PIN, OUTPUT);
  digitalWrite(LED_HB_PIN, HIGH);
  Serial.begin(115200);

  loadPenGptWeightsToPSRAM();

  SPI.begin(EPD_SCK_PIN, -1, EPD_MOSI_PIN, EPD_CS_PIN);
  display.init(115200, true, 2, false);
  display.setRotation(0);

  renderPenGptStrokes("LearnSketch Ready!\\nHold SW3 to ask KSSM Math/Science.");
}

void loop() {
  static unsigned long lastBlink = 0;
  if (millis() - lastBlink > 1000) {
    lastBlink = millis();
    digitalWrite(LED_HB_PIN, !digitalRead(LED_HB_PIN));
  }

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      uartBuffer.trim();
      if (uartBuffer.startsWith("WRITE:")) {
        renderPenGptStrokes(uartBuffer.substring(6));
      } else if (uartBuffer.startsWith("DRAW:")) {
        drawVectorDiagram(uartBuffer.substring(5));
      } else if (uartBuffer == "CLEAR") {
        renderPenGptStrokes("Ready for next question...");
      }
      uartBuffer = "";
    } else {
      uartBuffer += c;
    }
  }
}
