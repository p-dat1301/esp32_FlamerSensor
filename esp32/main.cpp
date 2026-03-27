#include <Arduino.h>

#define FLAME_ADC_PIN 34   // D34, D35, D32... ADC input
#define FIRE_THRESHOLD 1200  // 0..4095 (hệ 12-bit), chỉnh sao vừa

bool fireDetected = false;
uint32_t lastFireMillis = 0;
const uint32_t fireHoldTime = 600;

void setup() {
  Serial.begin(115200);
  pinMode(FLAME_ADC_PIN, INPUT);
  Serial.println("🔥 Flame raw sensor (no LM393) starting");
}

void loop() {
  int raw = analogRead(FLAME_ADC_PIN);   // 0..4095
  bool flame = raw > FIRE_THRESHOLD;     // cao = nhiều ánh sáng hồng ngoại

  Serial.print("ADC=");
  Serial.print(raw);
  Serial.print(" => ");
  Serial.println(flame ? "FIRE" : "NO FIRE");

  if (flame) {
    if (!fireDetected) {
      Serial.println("🔥🔥 PHÁT HIỆN LỬA!");
      fireDetected = true;
    }
    lastFireMillis = millis();
  } else if (fireDetected && millis() - lastFireMillis > fireHoldTime) {
    Serial.println("✅ ĐÃ HẾT LỬA");
    fireDetected = false;
  }

  delay(200);
}