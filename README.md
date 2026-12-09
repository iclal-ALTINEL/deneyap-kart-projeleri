# Deneyap Kart Projeleri

Deneyap Kart (ESP32 tabanlı) ile hazırladığım eğitim ve uygulama projeleri. Temel giriş-çıkış örnekleriyle başlıyor; Bluetooth ile araba ve kart-kart haberleşmesi, Wi-Fi üzerinden ThingSpeak ve Firebase bağlantısı, BLE ile telefondan kontrol edilen bir sel suyu yönetim sistemiyle devam ediyor. Kodlar Deneyap atölyesindeki çalışmalar sırasında yazıldı ve buraya derlenip düzenlenerek aktarıldı.

## Donanım ve Araçlar

| | |
|---|---|
| **Kart** | Deneyap Kart, Deneyap Kart 1A |
| **Geliştirme ortamı** | Arduino IDE, Deneyap Geliştirme Kartları çekirdeği 2.1.1 |
| **Kullanılan bileşenler** | Servo motor, joystick, L298N motor sürücü, DC motor, HC-SR04 ultrasonik mesafe sensörü, DHT11, MQ gaz sensörü, 16x2 I2C LCD, nem sensörü, su seviye sensörü, röle, buzzer, LED |

## Projeler

| # | Proje | Konu | Açıklama |
|---|---|---|---|
| 01 | `servo_motor` | PWM, servo | Servo motoru 1 saniye arayla 0° ile 180° arasında döndürme |
| 02 | `joystick_okuma` | Analog giriş | Joystick'in X/Y değerlerini ve buton durumunu seri port ekranına yazdırma |
| 03 | `joystick_servo` | Analog giriş, servo | Joystick ile iki servoyu kontrol etme; açılışta merkez kalibrasyonu, eksen başına ayrı ölü bölge |
| 04 | `bluetooth_araba` | Bluetooth Serial, L298N | Telefondaki Bluetooth uygulamasından gelen harflerle (F, B, L, R, …) 4 yönlü araba sürme |
| 05 | `mac_adresi_bulma` | Wi-Fi | Kartın MAC adresini seri port ekranına yazdırma (kart-kart haberleşmesi için ön adım) |
| 06 | `bluetooth_master_slave` | Bluetooth master/slave | İki kart arasında Bluetooth bağlantısı: 6 servoyu süren master, bağlantı durumunu LED ile gösteren slave ve BT MAC adresi bulma |
| 07 | `wifi_thingspeak` | Wi-Fi, HTTP | DHT11'den okunan sıcaklık ve nemi 15 saniyede bir ThingSpeak'e gönderme |
| 08 | `gaz_sensoru_lcd` | Analog sensör, I2C LCD | Gaz değerini LCD'de gösterme, eşik aşılınca buzzer ile uyarı |
| 09 | `joystick_kumandali_robot_araba` | Bluetooth, servo, L298N | İki joystickli kumanda (master) ile kollu robot arabayı (slave) sürme: bir joystick arabayı, diğeri robot kolu, buton tutucuyu kontrol eder |
| 10 | `firebase_akilli_ev` | Wi-Fi, Firebase RTDB | Firebase üzerinden 4 LED'i ve kapı servosunu kontrol etme, gaz değerini veritabanına yazma |
| 11 | `akilli_geri_donusum_kutusu` | Sensör, servo, HC-SR04 | Nem sensörüyle ıslak atığı ayırma, iki kutunun doluluğunu ultrasonik sensörle ölçüp buzzer ile uyarma |
| 12 | `su_seviyesi_pompa_kontrolu` | Analog sensör, röle | Su seviyesine göre röle ile pompayı/musluğu açıp kapatma |
| 13 | `sel_suyu_yonetimi_ble` | BLE (Nordic UART) | İki su seviye sensörü ve iki röle ile sel suyu yönetimi; telefondan BLE ile izleme, otomatik/elle mod ve komutlar |

## Klasör Yapısı

Arduino IDE, her `.ino` dosyasının kendisiyle aynı adı taşıyan bir klasörde durmasını gerektirir. Birden fazla karttan oluşan projelerde (06, 09) her kartın kodu kendi alt klasöründedir:

```
NN_proje_adi/
└── NN_proje_adi.ino

09_joystick_kumandali_robot_araba/
├── araba/araba.ino
└── kumanda/kumanda.ino
```

## Çalıştırma

1. Arduino IDE'de **Dosya → Tercihler → Ek Kart Yöneticisi URL'leri** alanına Deneyap çekirdeğinin adresini ekle:
   `https://raw.githubusercontent.com/deneyapkart/deneyapkart-arduino-core/master/package_deneyapkart_index.json`
2. **Kart Yöneticisi**'nden **Deneyap Geliştirme Kartları**'nı kur (bu depo 2.1.1 ile denendi).
3. **Araçlar → Kart** menüsünden kullandığın kartı seç (**Deneyap Kart** veya **Deneyap Kart 1A**).
4. Gerekirse **Kütüphane Yöneticisi**'nden şunları kur:
   - `LiquidCrystal I2C` (08)
   - `DHT sensor library for ESPx` (07)
   - `Firebase Arduino Client Library for ESP8266 and ESP32` (10)
5. Wi-Fi kullanan projelerde (07, 10) `AG_ADI`, `AG_SIFRESI` ve API anahtarı yer tutucularını kendi bilgilerinle değiştir.
6. Yükle.


