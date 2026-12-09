#include <Arduino.h>
#include <Deneyap_Servo.h> // Deneyap Servo Kütüphanesi

// PIN TANIMLAMALARI (Deneyap Kart 1A)
#define NEM_SENSOR_PIN   D0   // Dijital nem okuması için D0 pini

#define SERVO_SAG_PIN    D8
#define SERVO_SOL_PIN    D9

#define TRIG1_PIN        D12  // Sol Kutu Mesafe Sensörü (Kuru)
#define ECHO1_PIN        D13

#define TRIG2_PIN        D14  // Sağ Kutu Mesafe Sensörü (Islak)
#define ECHO2_PIN        D15

#define BUZZER_PIN       D4

// SABİTLER
const int DOLULUK_MESAFESI_CM = 7; // Kutu doldu sayılması için maksimum uzaklık (cm)

// NESNELER (Deneyap Servo Kütüphanesi)
Servo servoSag;
Servo servoSol;

// Fonksiyon: HC-SR04 Mesafe Ölçümü
long mesafeOluc(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long sure = pulseIn(echoPin, HIGH, 10000); // 10ms zaman aşımı (optimize edildi)
  if (sure == 0) return 999; 
  return sure * 0.034 / 2;
}

void setup() {
  Serial.begin(115200);

  // Pin Modları
  pinMode(NEM_SENSOR_PIN, INPUT); // D0 Dijital Giriş
  pinMode(TRIG1_PIN, OUTPUT);
  pinMode(ECHO1_PIN, INPUT);
  pinMode(TRIG2_PIN, OUTPUT);
  pinMode(ECHO2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Deneyap Servo Kurulumu
  servoSag.attach(SERVO_SAG_PIN);
  servoSol.attach(SERVO_SOL_PIN);
  
  // Başlangıç konumu (Kapalı / Nötr)
  servoSag.write(0);
  servoSol.write(0);

  Serial.println("Deneyap Geri Donusum Sistemi Hazir");
}

void loop() {
  // 1. DİJİTAL NEM SENSÖRÜ İLE ÇÖP AYRIŞTIRMA (D0 Okuması)
  // Dijital nem kartları üzerindeki trimpot ile ayarlanan eşiğe göre:
  // Islak/Nemli -> LOW (0)
  // Kuru/Temas Yok -> HIGH (1)
  
  int nemDurumu = digitalRead(NEM_SENSOR_PIN);

  // Sensör üzerine bir nesne değdiğinde veya nem algılandığında (LOW olduğunda)
  if (nemDurumu == LOW) {
    Serial.println("Tur: ISLAK COP -> Sag Kutuya Attiriliyor");
    
    servoSag.write(90);
    delay(1500);
    servoSag.write(0);
    
    delay(1000); // Tekrar okuma yapmadan önce bekleme
  } 
  // NOT: D0 dijital pini "Sadece Kuru Çöp" algılayamaz, sadece "Islaklık Var/Yok" durumunu bildirir.
  // Çöpün nem sensörüne geldiğini anlayan bir kızılötesi/optik sensörünüz yoksa, 
  // sistem nem algılamadığı sürece varsayılan olarak bekler.

  // 2. KUTU DOLULUK KONTROLÜ
  long solMesafe = mesafeOluc(TRIG1_PIN, ECHO1_PIN);
  delay(10); // Sensör parazitini önleme süresi
  long sagMesafe = mesafeOluc(TRIG2_PIN, ECHO2_PIN);

  bool solDolu = (solMesafe <= DOLULUK_MESAFESI_CM);
  bool sagDolu = (sagMesafe <= DOLULUK_MESAFESI_CM);

  if (solDolu || sagDolu) {
    // Uyarı Bip Sesi
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);

    if (solDolu && sagDolu) {
      Serial.println("UYARI: Iki kutu da dolu!");
    } else if (solDolu) {
      Serial.println("UYARI: Sol Kutu (Kuru) dolu!");
    } else if (sagDolu) {
      Serial.println("UYARI: Sag Kutu (Islak) dolu!");
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(200);
}
