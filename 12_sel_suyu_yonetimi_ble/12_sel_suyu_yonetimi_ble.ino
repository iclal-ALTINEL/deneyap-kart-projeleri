
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ---- NUS UUID'leri — uygulamadaki "Deneyap Kart 1A / ESP32 (NUS)" profiliyle birebir ----
#define NUS_SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_RX_UUID      "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"  // telefon → kart (write)
#define NUS_TX_UUID      "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"  // kart → telefon (notify)
#define DEVICE_NAME      "SelSav-ALFA"

// ---- pinler ----
int seviye_1 = A0;   // Sensör 1 — taşkın noktası
int role_1   = D0;   // Musluk 1 — uygulamada "valf" (V)
int seviye_2 = A2;   // Sensör 2 — rezervuar
int role_2   = D4;   // Musluk 2 — uygulamada "pompa/tahliye" (P)

const int ESIK = 700;              // ALFA kodundaki eşik (12-bit ham)
const unsigned long DONGU_MS = 500; // ALFA kodundaki delay(500)

// ---- durum ----
bool otonom = true;     // CMD:MODE:MANUAL ile kapatılır
bool musluk1 = false;   // V
bool musluk2 = false;   // P
int durum = 0;          // ST: 0 normal, 1 uyarı, 2 taşkın, 3 tahliye
unsigned long sonTelemetri = 0;

BLEServer* server = nullptr;
BLECharacteristic* txChar = nullptr;
volatile bool bagli = false;
String gelen;

void satirGonder(const String& satir);
void komutIsle(const String& ham);

// ---------------------------------------------------------------------
// BLE geri çağrıları
// ---------------------------------------------------------------------
class SunucuCb : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { bagli = true; }
  void onDisconnect(BLEServer* s) override {
    bagli = false;
    s->startAdvertising();  // telefon kopunca yeniden görünür ol
  }
};

class RxCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* c) override {
    String v = c->getValue().c_str();
    // Komut 20 byte'lık parçalar hâlinde gelebilir; '\n' görünce tamamdır.
    for (size_t i = 0; i < v.length(); i++) {
      char ch = v[i];
      if (ch == '\n') {
        komutIsle(gelen);
        gelen = "";
      } else if (ch != '\r' && gelen.length() < 31) {
        gelen += ch;
      }
    }
  }
};

void satirGonder(const String& satir) {
  if (!bagli || txChar == nullptr) return;
  String out = satir + "\n";
  const size_t parca = 20;  // BLE MTU güvenli alt sınır
  for (size_t i = 0; i < out.length(); i += parca) {
    String p = out.substring(i, min(i + parca, (size_t)out.length()));
    txChar->setValue((uint8_t*)p.c_str(), p.length());
    txChar->notify();
    delay(5);
  }
}

// ---------------------------------------------------------------------
// Kontrol
// ---------------------------------------------------------------------
void cikislariUygula() {
  digitalWrite(role_1, musluk1 ? HIGH : LOW);
  digitalWrite(role_2, musluk2 ? HIGH : LOW);
}

// ALFA kodunun otonom mantığı: her sensör kendi musluğunu 700 eşiğiyle sürer.
void otonomAdim(int s1, int s2) {
  musluk1 = s1 > ESIK;
  musluk2 = s2 > ESIK;
  // Uygulamanın "sistem durumu" alanı için özet:
  if (musluk1)      durum = 2;  // taşkın: su rezervuara yönlendiriliyor
  else if (musluk2) durum = 3;  // tahliye: rezervuar boşaltılıyor
  else              durum = 0;
}

void komutIsle(const String& ham) {
  String cmd = ham;
  cmd.trim();
  cmd.toUpperCase();
  if (cmd == "CMD:PING") {
    satirGonder("PONG");
  } else if (cmd == "CMD:MODE:AUTO") {
    otonom = true;
    satirGonder("ACK:MODE:AUTO");
  } else if (cmd == "CMD:MODE:MANUAL") {
    otonom = false;
    satirGonder("ACK:MODE:MANUAL");
  } else if (cmd.startsWith("CMD:VALVE:") || cmd.startsWith("CMD:PUMP:")) {
    if (otonom) {
      satirGonder("ERR:AUTO");  // otonomdayken manuel komut yok sayılır
      return;
    }
    bool ac = cmd.endsWith(":1");
    if (cmd.startsWith("CMD:VALVE:")) {
      musluk1 = ac;
      satirGonder(String("ACK:VALVE:") + (ac ? "1" : "0"));
    } else {
      musluk2 = ac;
      satirGonder(String("ACK:PUMP:") + (ac ? "1" : "0"));
    }
    cikislariUygula();
  } else {
    satirGonder("ERR:UNKNOWN");
  }
}

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(role_1, OUTPUT);
  pinMode(role_2, OUTPUT);
  digitalWrite(role_1, LOW);  // başlangıçta kapalı (ALFA kodu)
  digitalWrite(role_2, LOW);
  gelen.reserve(32);

  BLEDevice::init(DEVICE_NAME);
  server = BLEDevice::createServer();
  server->setCallbacks(new SunucuCb());

  BLEService* servis = server->createService(NUS_SERVICE_UUID);
  txChar = servis->createCharacteristic(NUS_TX_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  txChar->addDescriptor(new BLE2902());  // notify aboneliği için şart
  BLECharacteristic* rxChar = servis->createCharacteristic(
      NUS_RX_UUID, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rxChar->setCallbacks(new RxCb());
  servis->start();

  BLEAdvertising* adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(NUS_SERVICE_UUID);
  adv->setScanResponse(true);
  adv->setMinPreferred(0x06);
  adv->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
  Serial.println("SelSav-ALFA BLE hazir");
}

void loop() {
  unsigned long simdi = millis();
  if (simdi - sonTelemetri >= DONGU_MS) {
    sonTelemetri = simdi;
    int su_seviyesi_1 = analogRead(seviye_1);
    int su_seviyesi_2 = analogRead(seviye_2);

    if (otonom) {
      otonomAdim(su_seviyesi_1, su_seviyesi_2);
      cikislariUygula();
    }

    // Protokol satırı — uygulama bunu okur
    String satir = "S1:" + String(su_seviyesi_1) + ";S2:" + String(su_seviyesi_2) +
                   ";ST:" + String(durum) + ";V:" + String(musluk1 ? 1 : 0) +
                   ";P:" + String(musluk2 ? 1 : 0) + ";T:" + String(simdi);
    satirGonder(satir);

    // USB seri monitör — eski okunabilir çıktı korunur
    Serial.println(satir);
    Serial.print(su_seviyesi_1); Serial.print(" /// "); Serial.println(su_seviyesi_2);
    Serial.println(musluk1 ? "Musluk 1 Acik" : "Musluk 1 Kapali");
    Serial.println(musluk2 ? "Musluk 2 Acik" : "Musluk 2 Kapali");
  }
  delay(10);  // delay(500) yerine: BLE komutlarına gecikmesiz cevap
}
