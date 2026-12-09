#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD adresi (bazı ekranlarda 0x3F olabilir)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int gasPin = A0;     // Gaz sensörünün bağlı olduğu pin
const int buzzerPin = D1;  // Buzzer pin

int gazDegeri = 0;
int esikDegeri = 300;      // Bu değeri sensörüne göre ayarlayabilirsin

void setup() {
  pinMode(gasPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();              // LCD başlat
  lcd.backlight();         // Arka ışığı aç
  lcd.setCursor(0, 0);
  lcd.print("Gaz Sensörü");
  delay(1500);
  lcd.clear();

  Serial.begin(9600);      // Serial iletişimi başlat
  Serial.println("Gaz Sensörü Basladi");
}

void loop() {
  gazDegeri = analogRead(gasPin);

  lcd.setCursor(0, 0);
  lcd.print("Gaz: ");
  lcd.print(gazDegeri);
  lcd.print("   "); // Eski rakamları temizlemek için birkaç boşluk

  // Serial Monitör'e yazdır
  Serial.print("Gaz Degeri: ");
  Serial.println(gazDegeri);

  if (gazDegeri > esikDegeri) {
    digitalWrite(buzzerPin, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Gaz Kacagi Var!  ");
    Serial.println("Durum: Gaz kacagi tespit edildi!");
  } else {
    digitalWrite(buzzerPin, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Durum: Normal    ");
    Serial.println("Durum: Normal");
  }

  delay(500);
}
