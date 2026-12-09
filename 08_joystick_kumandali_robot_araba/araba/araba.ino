#include "BluetoothSerial.h"
#include <Deneyap_Servo.h>

BluetoothSerial SerialBT;

// ===== MOTOR PINLER =====
#define R_IN1  D12
#define R_IN2  D13
#define R_ENA  D1

#define L_IN3  D14
#define L_IN4  D15
#define L_ENB  D0

// ===== SERVO PINLER =====
#define SERVO1_PIN D8
#define SERVO2_PIN D9
#define SERVO3_PIN D4   // gripper

Servo s1, s2, s3;

// ===== SERVO LIMITLER =====
int S1_MIN = 10,  S1_MAX = 170;
int S2_MIN = 10,  S2_MAX = 170;
int S3_OPEN  = 30;
int S3_CLOSE = 110;

float s1_pos = 90;
float s2_pos = 90;
bool s3Closed = false;

// ===== ARM PARAMETRE =====
const int ARM_DEAD = 240;
const float ARM_GAIN = 0.020f;
const float MAX_STEP = 1.2f;

String line = "";
unsigned long lastPacketMs = 0;
unsigned long lastToggleMs = 0;

// ===== YARDIMCI =====
int clampi(int v, int mn, int mx) {
  if (v < mn) return mn;
  if (v > mx) return mx;
  return v;
}
float clampf(float v, float mn, float mx) {
  if (v < mn) return mn;
  if (v > mx) return mx;
  return v;
}

// ===== MOTOR =====
void stopMotors() {
  digitalWrite(R_IN1, LOW);
  digitalWrite(R_IN2, LOW);
  digitalWrite(L_IN3, LOW);
  digitalWrite(L_IN4, LOW);
  analogWrite(R_ENA, 0);
  analogWrite(L_ENB, 0);
}

void setMotor(int pwmR, int pwmL) {
  if (pwmR > 0) { digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW); }
  else if (pwmR < 0) { digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, HIGH); pwmR = -pwmR; }
  else { digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, LOW); }

  if (pwmL > 0) { digitalWrite(L_IN3, HIGH); digitalWrite(L_IN4, LOW); }
  else if (pwmL < 0) { digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, HIGH); pwmL = -pwmL; }
  else { digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, LOW); }

  analogWrite(R_ENA, clampi(pwmR, 0, 200));
  analogWrite(L_ENB, clampi(pwmL, 0, 200));
}

// ===== SERVO UPDATE =====
void updateArm(int jx, int jy) {
  float vx = 0, vy = 0;

  if (abs(jx) > ARM_DEAD) vx = jx * ARM_GAIN;
  if (abs(jy) > ARM_DEAD) vy = jy * ARM_GAIN;

  vx = clampf(vx, -MAX_STEP, MAX_STEP);
  vy = clampf(vy, -MAX_STEP, MAX_STEP);

  s1_pos = clampf(s1_pos + vx, S1_MIN, S1_MAX);
  s2_pos = clampf(s2_pos + vy, S2_MIN, S2_MAX);

  s1.write((int)s1_pos);
  s2.write((int)s2_pos);
}

void toggleGripper(int sw) {
  static int lastSw = 0;
  if (sw == 1 && lastSw == 0 && millis() - lastToggleMs > 250) {
    lastToggleMs = millis();
    s3Closed = !s3Closed;
    s3.write(s3Closed ? S3_CLOSE : S3_OPEN);
  }
  lastSw = sw;
}

void setup() {
  Serial.begin(115200);

  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);
  pinMode(L_IN3, OUTPUT);
  pinMode(L_IN4, OUTPUT);
  pinMode(R_ENA, OUTPUT);
  pinMode(L_ENB, OUTPUT);

  stopMotors();

  s1.attach(SERVO1_PIN);
  s2.attach(SERVO2_PIN, 1);
  s3.attach(SERVO3_PIN, 2);

  s1.write(90);
  s2.write(90);
  s3.write(S3_OPEN);

  SerialBT.begin("DeneyapCar"); // SLAVE
  Serial.println("SLAVE hazir");
}

void loop() {
  if (!SerialBT.hasClient()) {
    stopMotors();
    return;
  }

  if (millis() - lastPacketMs > 300) stopMotors();

  while (SerialBT.available()) {
    char c = SerialBT.read();

    if (c == '\n') {
      int dx, dy, jx, jy, sw;
      sscanf(line.c_str(), "%d,%d,%d,%d,%d", &dx, &dy, &jx, &jy, &sw);
      line = "";
      lastPacketMs = millis();

      float fx = dx / 2048.0f;
      float fy = dy / 2048.0f;

      int pwmL = (int)((fy + fx) * 255);
      int pwmR = (int)((fy - fx) * 255);
      setMotor(pwmR, pwmL);

      updateArm(jx, jy);
      toggleGripper(sw);
    } else {
      line += c;
      if (line.length() > 100) line = "";
    }
  }
}
