#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// ================= KONFIGURASI PIN =================
#define TRIG_DOOR 5
#define ECHO_DOOR 18
#define TRIG_CAP  32
#define ECHO_CAP  33
#define SERVO_PIN 13
#define LED_HIJAU  15 
#define LED_KUNING 2  
#define LED_MERAH  4  
#define BUZZER_PIN 23 

// ================= OBJEK & VARIABEL =================
LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo myServo;

int distDoor; 
int distCap;  
bool isOpen = false; 

unsigned long lastBeepTime = 0;
const long beepInterval = 2000; 

int readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long dur = pulseIn(echoPin, HIGH);
  return dur * 0.034 / 2;
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_DOOR, OUTPUT);
  pinMode(ECHO_DOOR, INPUT);
  pinMode(TRIG_CAP, OUTPUT);
  pinMode(ECHO_CAP, INPUT);
  
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_KUNING, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); 

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, 500, 2400);
  
  // POSISI AWAL: TUTUP (0 Derajat)
  // <--- UBAH DISINI: Start di 0
  myServo.write(0); 

  Wire.begin(21, 22); 
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Trash Bin");
  delay(1000);
  lcd.clear();
}

// ================= LOOP =================
void loop() {
  distDoor = readDistance(TRIG_DOOR, ECHO_DOOR);
  distCap = readDistance(TRIG_CAP, ECHO_CAP);

  // --- LOGIKA LED & BUZZER ---
  if (distCap > 11) {
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_KUNING, LOW);
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(BUZZER_PIN, LOW); 
  } 
  else if (distCap >= 5 && distCap <= 11) {
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_KUNING, HIGH);
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(BUZZER_PIN, LOW); 
  } 
  else if (distCap > 0 && distCap < 5) {
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_KUNING, HIGH);
    digitalWrite(LED_MERAH, HIGH);

    unsigned long currentMillis = millis();
    if (currentMillis - lastBeepTime >= beepInterval) {
      digitalWrite(BUZZER_PIN, HIGH); delay(100);
      digitalWrite(BUZZER_PIN, LOW);  delay(100);
      digitalWrite(BUZZER_PIN, HIGH); delay(100);
      digitalWrite(BUZZER_PIN, LOW);
      lastBeepTime = currentMillis; 
    }
  }

  // --- LOGIKA SERVO (UPDATE 180 DERAJAT) ---

  if (distDoor > 0 && distDoor < 15) {
    if (!isOpen) {
      // BUKA PINTU FULL (Posisi 180)
      // <--- UBAH DISINI: Target ke 180
      myServo.write(180); 
      
      isOpen = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Silakan Buang");
    }
    delay(100); 
  } 
  else {
    if (isOpen) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Terima Kasih!");
      delay(1000); 
      
      // TUTUP KEMBALI KE 0
      // <--- UBAH DISINI: Balik ke 0
      myServo.write(0); 
      
      isOpen = false;
      lcd.clear();
    }

    // Update Status LCD
    static unsigned long lastLCDUpdate = 0;
    if (millis() - lastLCDUpdate > 500) {
      lastLCDUpdate = millis();
      lcd.setCursor(0, 0);
      lcd.print("Status Sampah:");
      lcd.setCursor(0, 1);
      if (distCap > 11) {
        lcd.print("AMAN [OK]       ");
      } else if (distCap >= 5 && distCap <= 11) {
        lcd.print("TERISI SETENGAH ");
      } else if (distCap > 0 && distCap < 5) {
        lcd.print("PENUH! BUANG!   ");
      } else {
        lcd.print("SENSOR ERROR    ");
      }
    }
  }
}