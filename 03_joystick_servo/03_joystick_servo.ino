#include <Deneyap_Servo.h>

#define SERVO1_PIN D4
#define SERVO2_PIN D12

#define JOYSTICK_X A3   // X ekseni
#define JOYSTICK_Y A2   // Y ekseni

Servo servo1;
Servo servo2;

// Joystick merkez değerleri (setup'ta kalibre edilecek)
int xCenter = 0;
int yCenter = 0;

int angle1 = 90;   // Servo 1 başlangıç açısı
int angle2 = 90;   // Servo 2 başlangıç açısı

// Her eksen için ayrı deadzone
const int DEADZONE_X = 20;   // X ekseni daha hassas olsun
const int DEADZONE_Y = 80;   // Y ekseni eskisi gibi kalsın

void setup() {
  Serial.begin(115200);
  delay(500); // Kart toparlansın, joystick ortada dursun

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  // Joystick ortadayken merkez değerleri oku
  xCenter = analogRead(JOYSTICK_X);
  yCenter = analogRead(JOYSTICK_Y);

  Serial.print("X center: "); Serial.println(xCenter);
  Serial.print("Y center: "); Serial.println(yCenter);

  servo1.write(angle1);
  servo2.write(angle2);
}

void loop() {
  int xVal = analogRead(JOYSTICK_X);
  int yVal = analogRead(JOYSTICK_Y);

  int dx = xVal - xCenter; // Ortaya göre fark
  int dy = yVal - yCenter;

  // === X ekseni -> Servo1 ===
  if (dx > DEADZONE_X) {              // Sağ / ileri
    if (angle1 < 180) angle1++;
  } else if (dx < -DEADZONE_X) {      // Sol / geri
    if (angle1 > 0) angle1--;
  }

  // === Y ekseni -> Servo2 ===
  if (dy > DEADZONE_Y) {              // Yukarı
    if (angle2 < 180) angle2++;
  } else if (dy < -DEADZONE_Y) {      // Aşağı
    if (angle2 > 0) angle2--;
  }

  servo1.write(angle1);
  servo2.write(angle2);

  // Debug için:
  Serial.print("X: "); Serial.print(xVal);
  Serial.print(" (dx="); Serial.print(dx);
  Serial.print(")  |  Y: "); Serial.print(yVal);
  Serial.print(" (dy="); Serial.print(dy);
  Serial.print(")  |  A1: "); Serial.print(angle1);
  Serial.print("  A2: "); Serial.println(angle2);

  delay(15);
}
