#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// ===== JOYSTICK PINLER =====
#define JOY1_X   A0   // araba
#define JOY1_Y   A1

#define JOY2_X   A2   // robot kol
#define JOY2_Y   A3

#define JOY_SW   D4  // gripper

// ===== ARABA (SLAVE) BT MAC =====
uint8_t carMac[6] = {0x44, 0x17, 0x93, 0x4C, 0xB8, 0xDA};
//44:17:93:4C:B8:DA


// ===== PARAMETRELER =====
const int ADC_MID = 2048;
const int DEAD_CAR = 180;
const int DEAD_ARM = 240;

// ===== FILTRE =====
int analogReadAvg(int pin) {
  long s = 0;
  for (int i = 0; i < 5; i++) {
    s += analogRead(pin);
    delayMicroseconds(800);
  }
  return s / 5;
}

int dz(int raw, int dead) {
  int d = raw - ADC_MID;
  if (abs(d) < dead) return 0;
  return d;
}

void setup() {
  Serial.begin(115200);
  pinMode(JOY_SW, INPUT_PULLUP);

  SerialBT.begin("DeneyapController", true); // MASTER
  Serial.println("MASTER baslatildi");

  SerialBT.connect(carMac);
}

void loop() {
  if (!SerialBT.connected()) {
    Serial.println("Baglanti yok, tekrar deniyorum...");
    SerialBT.connect(carMac);
    delay(500);
    return;
  }

  int dx = dz(analogReadAvg(JOY1_X), DEAD_CAR);
  int dy = dz(analogReadAvg(JOY1_Y), DEAD_CAR);
  int jx = dz(analogReadAvg(JOY2_X), DEAD_ARM);
  int jy = dz(analogReadAvg(JOY2_Y), DEAD_ARM);
  int sw = (digitalRead(JOY_SW) == LOW) ? 1 : 0;

  // dx,dy,jx,jy,sw\n
  SerialBT.print(dx); SerialBT.print(",");
  SerialBT.print(dy); SerialBT.print(",");
  SerialBT.print(jx); SerialBT.print(",");
  SerialBT.print(jy); SerialBT.print(",");
  SerialBT.print(sw);
  SerialBT.print("\n");

  delay(30);
}
