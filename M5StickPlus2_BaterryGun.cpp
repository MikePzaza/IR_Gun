#include <M5StickCPlus2.h>

void drawBattery(int x, int y, int percent) {
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, GREEN);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 10);
  StickCP2.Lcd.printf("%d%%", percent);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
  drawBattery(200, 37, 100);
}

void loop() {
  StickCP2.update();
}

------------------------------แบต + เสียงปืนถ้าต่ำกว่า 15 %-------------------------------------------------

#include <M5StickCPlus2.h>

void drawBattery(int x, int y, int percent) {
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);

  uint16_t color = percent <= 15 ? RED : GREEN;
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, color);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 10);
  StickCP2.Lcd.setTextColor(color, BLACK);
  StickCP2.Lcd.printf("%d%%", percent);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);

  int battery = 16; // ทดสอบด้วย 20%

  drawBattery(200, 37, battery);

  if (battery <= 15) {
    StickCP2.Speaker.setVolume(255);
    for (int i = 0; i < 3; i++) {
      StickCP2.Speaker.tone(1000, 200);
      delay(400);
    }
  }
}

void loop() {
  StickCP2.update();
}

----------------------------- ต่อ แบต อัฟเดต -------------------
#include <M5StickCPlus2.h>

void drawBattery(int x, int y, int percent) {
  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);

  uint16_t color = percent <= 25 ? RED : GREEN;
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, color);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 10);
  StickCP2.Lcd.setTextColor(color, BLACK);
  StickCP2.Lcd.printf("%d%%", percent);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
}

void loop() {
  StickCP2.update();

  int battery = StickCP2.Power.getBatteryLevel(); // อ่านค่าแบตจริง

  drawBattery(200, 37, battery);

  if (battery <= 25) {
    StickCP2.Speaker.setVolume(255);
    for (int i = 0; i < 3; i++) {
      StickCP2.Speaker.tone(1000, 200);
      delay(400);
    }
  }

  delay(5000); // อัปเดตทุก 5 วินาที
}









=============== แสดงV
#include <M5StickCPlus2.h>

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
  StickCP2.Lcd.setTextSize(3);
}

void loop() {
  StickCP2.update();

  float voltage = StickCP2.Power.getBatteryVoltage() / 1000.0;

  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.setCursor(10, 50);
  StickCP2.Lcd.printf("%.2f V", voltage);

  delay(8000);
}

================ แสดงV V2 max 8 v

#include <M5StickCPlus2.h>

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
  StickCP2.Lcd.setTextSize(3);
}

void loop() {
  StickCP2.update();

  float voltage = 0;
  for (int i = 0; i < 10; i++) {
    voltage += StickCP2.Power.getBatteryVoltage() / 1000.0;
    delay(10);
  }
  voltage /= 10.0;
  voltage *= 2.0; // คูณกลับเพราะวงจรหารแรงดันครึ่งนึง

  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.setCursor(10, 50);
  StickCP2.Lcd.printf("%.2f V", voltage);

  delay(1000);
}

===========================================================
#include <M5StickCPlus2.h>

#define VBATT_PIN 0

int voltageToPercent(float v) {
  if (v >= 8.4)  return 100;
  if (v <= 6.55) return 0;

  float vTable[] = {6.55, 7.22, 7.37, 7.41, 7.45, 7.49, 7.53, 7.57, 7.59, 7.63, 7.67, 7.71, 7.75, 7.83, 7.91, 7.97, 8.05, 8.16, 8.22, 8.3, 8.4};
  int pTable[]   = {0,    5,    10,   15,   20,   25,   30,   35,   40,   45,   50,   55,   60,   65,   70,   75,   80,   85,   90,   95,  100};

  for (int i = 0; i < 20; i++) {
    if (v >= vTable[i] && v < vTable[i + 1]) {
      float ratio = (v - vTable[i]) / (vTable[i + 1] - vTable[i]);
      int percent = pTable[i] + ratio * (pTable[i + 1] - pTable[i]);
      return constrain(percent, 0, 100);
    }
  }
  return 0;
}

void drawBattery(int x, int y, int percent, float voltage) {
  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);

  uint16_t color = percent <= 25 ? RED : GREEN;
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, color);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 5);
  StickCP2.Lcd.setTextColor(color, BLACK);
  StickCP2.Lcd.printf("%d%%", percent);

  StickCP2.Lcd.setTextSize(2);
  StickCP2.Lcd.setCursor(x - 155, y + 65);
  StickCP2.Lcd.setTextColor(WHITE, BLACK);
  StickCP2.Lcd.printf("%.2f V", voltage);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
}

void loop() {
  StickCP2.update();

  float raw = 0;
  for (int i = 0; i < 10; i++) {
    raw += analogRead(VBATT_PIN);
    delay(10);
  }
  raw /= 10.0;
  float adcVoltage = (raw / 4095.0) * 3.3;  // แรงดันที่ขา G0
  float voltage = adcVoltage / 0.24;          // แปลงกลับเป็นแรงดันแบตจริง

  int percent = voltageToPercent(voltage);

  drawBattery(200, 37, percent, voltage);

  if (percent <= 25) {
    StickCP2.Speaker.setVolume(255);
    for (int i = 0; i < 3; i++) {
      StickCP2.Speaker.tone(1000, 200);
      delay(400);
    }
  }

  delay(5000);
}


================ วัดแบตขาG0 ค่าดิป RAW ============
#include <M5StickCPlus2.h>

#define VBATT_PIN 0

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
  StickCP2.Lcd.setTextSize(2);
}

void loop() {
  StickCP2.update();

  float raw = 0;
  for (int i = 0; i < 10; i++) {
    raw += analogRead(VBATT_PIN);
    delay(10);
  }
  raw /= 10.0;
  float adcVoltage = (raw / 4095.0) * 3.3;

  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.setCursor(10, 30);
  StickCP2.Lcd.printf("Raw: %.0f", raw);
  StickCP2.Lcd.setCursor(10, 70);
  StickCP2.Lcd.printf("ADC: %.3f V", adcVoltage);

  delay(1000);
}



=================  พอใช้ได้  ===========================
#include <M5StickCPlus2.h>

#define VBATT_PIN 0

float rawToVoltage(float raw) {
  if (raw >= 3610) return 8.46;
  if (raw <= 3480) return 7.55;

  float rTable[] = {3480, 3490, 3544, 3610};
  float vTable[] = {7.55, 7.64, 8.01, 8.46};

  for (int i = 0; i < 3; i++) {
    if (raw >= rTable[i] && raw < rTable[i + 1]) {
      float ratio = (raw - rTable[i]) / (rTable[i + 1] - rTable[i]);
      return vTable[i] + ratio * (vTable[i + 1] - vTable[i]);
    }
  }
  return 7.55;
}

int voltageToPercent(float v) {
  if (v >= 8.4)  return 100;
  if (v <= 6.55) return 0;

  float vTable[] = {6.55, 7.22, 7.37, 7.41, 7.45, 7.49, 7.53, 7.57, 7.59, 7.63, 7.67, 7.71, 7.75, 7.83, 7.91, 7.97, 8.05, 8.16, 8.22, 8.3, 8.4};
  int pTable[]   = {0,    5,    10,   15,   20,   25,   30,   35,   40,   45,   50,   55,   60,   65,   70,   75,   80,   85,   90,   95,  100};

  for (int i = 0; i < 20; i++) {
    if (v >= vTable[i] && v < vTable[i + 1]) {
      float ratio = (v - vTable[i]) / (vTable[i + 1] - vTable[i]);
      int percent = pTable[i] + ratio * (pTable[i + 1] - pTable[i]);
      return constrain(percent, 0, 100);
    }
  }
  return 0;
}

void drawBattery(int x, int y, int percent, float voltage) {
  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);

  uint16_t color = percent <= 25 ? RED : GREEN;
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, color);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 5);
  StickCP2.Lcd.setTextColor(color, BLACK);
  StickCP2.Lcd.printf("%d%%", percent);

  StickCP2.Lcd.setTextSize(2);
  StickCP2.Lcd.setCursor(x - 155, y + 65);
  StickCP2.Lcd.setTextColor(WHITE, BLACK);
  StickCP2.Lcd.printf("%.2f V", voltage);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
}

void loop() {
  StickCP2.update();

  float raw = 0;
  for (int i = 0; i < 10; i++) {
    raw += analogRead(VBATT_PIN);
    delay(10);
  }
  raw /= 10.0;
  float voltage = rawToVoltage(raw);

  int percent = voltageToPercent(voltage);

  drawBattery(200, 37, percent, voltage);

  if (percent <= 25) {
    StickCP2.Speaker.setVolume(255);
    for (int i = 0; i < 3; i++) {
      StickCP2.Speaker.tone(1000, 200);
      delay(400);
    }
  }

  delay(5000);
}

====  backup ====
#include <M5StickCPlus2.h>

#define VBATT_PIN 0

float rawToVoltage(float raw) {
  if (raw >= 3610) return 8.46;
  if (raw <= 3480) return 7.55;

  float rTable[] = {3480, 3490, 3544, 3610};
  float vTable[] = {7.55, 7.64, 8.01, 8.46};

  for (int i = 0; i < 3; i++) {
    if (raw >= rTable[i] && raw < rTable[i + 1]) {
      float ratio = (raw - rTable[i]) / (rTable[i + 1] - rTable[i]);
      return vTable[i] + ratio * (vTable[i + 1] - vTable[i]);
    }
  }
  return 7.55;
}

int voltageToPercent(float v) {
  if (v >= 8.4)  return 100;
  if (v <= 6.55) return 0;

  float vTable[] = {6.55, 7.22, 7.37, 7.41, 7.45, 7.49, 7.53, 7.57, 7.59, 7.63, 7.67, 7.71, 7.75, 7.83, 7.91, 7.97, 8.05, 8.16, 8.22, 8.3, 8.4};
  int pTable[]   = {0,    5,    10,   15,   20,   25,   30,   35,   40,   45,   50,   55,   60,   65,   70,   75,   80,   85,   90,   95,  100};

  for (int i = 0; i < 20; i++) {
    if (v >= vTable[i] && v < vTable[i + 1]) {
      float ratio = (v - vTable[i]) / (vTable[i + 1] - vTable[i]);
      int percent = pTable[i] + ratio * (pTable[i + 1] - pTable[i]);
      return constrain(percent, 0, 100);
    }
  }
  return 0;
}

void drawBattery(int x, int y, int percent, float voltage) {
  StickCP2.Lcd.fillScreen(BLACK);
  StickCP2.Lcd.drawRect(x, y, 30, 60, WHITE);
  StickCP2.Lcd.fillRect(x + 8, y - 6, 14, 6, WHITE);
  int fill = map(percent, 0, 100, 0, 56);

  uint16_t color = percent <= 25 ? RED : GREEN;
  StickCP2.Lcd.fillRect(x + 2, y + 2 + (56 - fill), 26, fill, color);

  StickCP2.Lcd.setTextSize(6);
  StickCP2.Lcd.setCursor(x - 165, y + 5);
  StickCP2.Lcd.setTextColor(color, BLACK);
  StickCP2.Lcd.printf("%d%%", percent);

  StickCP2.Lcd.setTextSize(2);
  StickCP2.Lcd.setCursor(x - 155, y + 65);
  StickCP2.Lcd.setTextColor(WHITE, BLACK);
  StickCP2.Lcd.printf("%.2f V", voltage);
}

void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Lcd.setRotation(1);
}

void loop() {
  StickCP2.update();

  float raw = 0;
  for (int i = 0; i < 10; i++) {
    raw += analogRead(VBATT_PIN);
    delay(10);
  }
  raw /= 10.0;
  float voltage = rawToVoltage(raw);

  int percent = voltageToPercent(voltage);

  drawBattery(200, 37, percent, voltage);

  if (percent <= 25) {
    StickCP2.Speaker.setVolume(255);
    for (int i = 0; i < 3; i++) {
      StickCP2.Speaker.tone(1000, 200);
      delay(400);
    }
  }

  delay(5000);
}