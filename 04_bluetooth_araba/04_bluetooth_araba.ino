#include "deneyap.h"
#include  "BluetoothSerial.h"
BluetoothSerial SerialBT;
/////// deneyap ve Bluetooth kütüphanelerini dahil ettik.
int in4 = D15;
int in3  = D14;
int in2 = D13;
int in1  = D12;
int ena  = D8;
int enb  = D9;



///L298N Motor sürücüye bağlanan pinleri tanımladık
int deger;
///değer olarak tanımlanan parametre bluetooth üzerinden aldığı değer.
void setup() {
  SerialBT.begin("iclal");
  Serial.begin(9600);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);


}

void loop() {
  digitalWrite(ena, HIGH);
  digitalWrite(enb, HIGH);

  if (SerialBT.available()) {
    deger = SerialBT.read();
  }

  if (deger == 'F') { //İleri
    analogWrite(ena, 255);
    analogWrite(enb, 255);

    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3 , HIGH);
    digitalWrite(in4, LOW);
    Serial.println("İleri");
  }

  else if (deger == 'B') { //Geri
    analogWrite(ena, 255);
    analogWrite(enb, 255);

    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3 , LOW);
    digitalWrite(in4, HIGH);
    Serial.println("Geri");
  }

  else if (deger == 'L') { //SOL
    analogWrite(ena, 255);
    analogWrite(enb, 255);

    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3 , HIGH);
    digitalWrite(in4, LOW);
    Serial.println("Sol");
  }

  else if (deger == 'R') { //SAĞ
    analogWrite(ena, 255);
    analogWrite(enb, 255);

    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3 , LOW);
    digitalWrite(in4, HIGH);
    Serial.println("Sağ");

  }

  else if (deger == 'I') { //İleri Sağ
    analogWrite(ena, 83);
    analogWrite(enb, 255);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3 , HIGH);
    digitalWrite(in4, LOW);
    Serial.println("İleri_Sağ");
  }
  else if (deger == 'G') { //İleri Sol
    analogWrite(ena, 255);
    analogWrite(enb, 83);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3 , HIGH);
    digitalWrite(in4, LOW);
    Serial.println("İleri_Sol");
  }
  else if (deger == 'J') { //Geri Sağ
    analogWrite(ena, 83);
    analogWrite(enb, 255);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3 , LOW);
    digitalWrite(in4, HIGH);
    Serial.println("Geri_Sağ");
  }
  else if (deger == 'H') { //Geri Sol
    analogWrite(ena, 255);
    analogWrite(enb, 83);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3 , LOW);
    digitalWrite(in4, HIGH);
    Serial.println("Geri_Sol");
  }

  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3 , LOW);
    digitalWrite(in4, LOW);
    }
}