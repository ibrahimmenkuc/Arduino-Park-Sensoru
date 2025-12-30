#include <LiquidCrystal.h> // LCD kütüphanesi

// LCD Pinleri: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int trigPin = 9;
const int echoPin = 10;

long sure;      // Yankı süresini tutacak değişken
int mesafe;     // Hesaplanan mesafeyi tutacak değişken

void setup() {
  // Pin modları
  pinMode(trigPin, OUTPUT); // Ses dalgası gönderen pin
  pinMode(echoPin, INPUT);  // Yankıyı alan pin
  
  // LCD Başlatma (16 sütun, 2 satır)
  lcd.begin(16, 2);
  
  // Seri Haberleşme Başlatma (9600 baud)
  Serial.begin(9600);
  
  // CSV Başlığı (Seri port açıldığında bir kez yazılır)
  Serial.println("Yanki_Suresi(us),Mesafe(cm)");
  
  lcd.print("Park Sensoru");
  delay(2000);
  lcd.clear();
}

void loop() {
  // 1. Ultrasonik sensör ile mesafe ölçümü
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Yankı süresini oku (mikrosaniye cinsinden)
  sure = pulseIn(echoPin, HIGH);
  
  // 2. Mesafe Hesaplama (Ses hızı 0.034 cm/us)
  // Süreyi ikiye bölüyoruz çünkü ses gidip geliyor.
  mesafe = sure * 0.034 / 2;
  
  // 3. LCD Ekrana Yazdırma
  lcd.setCursor(0, 0); // Üst satır
  lcd.print("Mesafe: ");
  lcd.print(mesafe);
  lcd.print(" cm    "); // Önceki rakamlardan kalanları temizlemek için boşluk
  
  // 4. CSV Formatında Seri Porta Yazdırma
  // CSV formatı verilerin arasına virgül koymaktır.
  Serial.print(sure);
  Serial.print(",");
  Serial.println(mesafe);
  
  delay(500); // Her yarım saniyede bir güncelle
}