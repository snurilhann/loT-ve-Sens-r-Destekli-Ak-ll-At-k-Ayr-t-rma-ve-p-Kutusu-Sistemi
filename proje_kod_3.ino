#include <Servo.h>

// --- Pin bağlantılarıff (kendi devrene göre değiştirebilirsin) ---
const int TRIG_PIN  = 5;    // HC-SR04 Trig
const int ECHO_PIN  = 6;    // HC-SR04 Echo
const int SU_PIN    = A0;   // Su seviyesi sensörü (S ucu)
const int SERVO_PIN = 9;    // Servo sinyal ucu

// --- Eşik değerleri ve servo açıları ---
const int EL_MESAFESI  = 10;   // cm
const int ISLAK_ESIK   = 300;
const int KURU_ESIK    = 100;

const int ACI_ISLAK    = 150;
const int ACI_KURU     = 30;
const int ACI_BEKLEME  = 90;

Servo servo;

// Mesafeyi cm olarak okur. Yankı gelmezse 0 döndürür.
long mesafeOku() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long sure = pulseIn(ECHO_PIN, HIGH, 30000);  // en fazla 30 ms bekle
  return sure / 58;                            // mikrosaniye -> cm
}

// Servoyu istenen açıya götürür, 1 saniye bekler ve geri döndürür.
void kapagiHareketEttir(int aci) {
  servo.write(aci);
  delay(1000);
  servo.write(ACI_BEKLEME);
  delay(1000);  // servonun geri dönmesi için süre
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(ACI_BEKLEME);

  Serial.begin(9600);
}

void loop() {
  long mesafe = mesafeOku();

  // Sadece yakında el varsa çalış
  if (mesafe > 0 && mesafe < EL_MESAFESI) {
    int su = analogRead(SU_PIN);

    Serial.print("Mesafe: ");
    Serial.print(mesafe);
    Serial.print(" cm  |  Su sensoru: ");
    Serial.println(su);

    if (su > ISLAK_ESIK) {          // Islak olma durumu
      kapagiHareketEttir(ACI_ISLAK);
    } else if (su < KURU_ESIK) {    // Kuru olma durumu
      kapagiHareketEttir(ACI_KURU);
    }
  }

  delay(100);
}
