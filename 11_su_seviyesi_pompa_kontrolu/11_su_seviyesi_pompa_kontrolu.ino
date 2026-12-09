#include <Arduino.h>

int seviye_1 = A0;
int röle_1 = D0;

void setup() {
    Serial.begin(115200);

    pinMode(röle_1, OUTPUT);

    // Başlangıçta pompayı kapalı tutuyoruz
    digitalWrite(röle_1, LOW); 
}
 
void loop() {  
  
    int su_seviyesi_1 = analogRead(seviye_1);

    Serial.println(su_seviyesi_1);
    
 	  if (su_seviyesi_1 <= 700)
    {
      digitalWrite(röle_1, LOW); 
      Serial.println("Musluk 1 Acik");
    }
  
  	else
    {
      digitalWrite(röle_1, HIGH); 
      Serial.println("Musluk 1 Kapali");
    }
    
    delay(500);
}
