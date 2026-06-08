
#include <ESP32Servo.h>

Servo servo1;
const int trigPin = 5;  
const int echoPin = 18; 
const int soilPin = 34; // Pin Analog untuk Soil Moisture Sensor

long duration;
int distance = 0;
int soilValue = 0;
int humidity = 0;

// Batas toleransi kelembapan (Persentase). 
// Jika kelembapan di atas 10%, maka dianggap BASAH.
int batasBasah = 10; 

void setup() {
  Serial.begin(115200); 
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Alokasi timer untuk Servo di ESP32
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  
  servo1.setPeriodHertz(50);   
  servo1.attach(13, 500, 2400); 
  
  // Posisi awal Netral
  servo1.write(83);
}

void loop() {
  // 1. Membaca data dari Sensor Ultrasonik
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Timeout 30ms agar tidak hang
  duration = pulseIn(echoPin, HIGH, 30000); 
  if (duration == 0) {
    distance = 100;
  } else {
    distance = duration * 0.034 / 2; 
  }

  // 2. Logika Utama Sistem
  if (distance > 0 && distance <= 15) {
    Serial.print("Sampah terdeteksi di jarak ");
    Serial.print(distance);
    Serial.println(" cm. Silakan letakkan di sensor!");
    
    // Memberikan waktu 3 detik agar sampah diletakkan dengan stabil
    for (int i = 3; i > 0; i--) {
      Serial.print("Mengukur dalam ");
      Serial.print(i);
      Serial.println("...");
      delay(1000); 
    }
    
    Serial.println("--> MEMBACA KELEMBAPAN SEKARANG <--");

    // 3. Membaca Sensor Kelembapan (Soil Moisture)
    soilValue = analogRead(soilPin);
    soilValue = constrain(soilValue, 1500, 4095);
    humidity = map(soilValue, 4095, 1500, 0, 100);

    Serial.print("Data ADC: ");
    Serial.print(soilValue);
    Serial.print(" | Kelembapan: ");
    Serial.print(humidity);
    Serial.println("%");

    // 4. Proses Pemilahan Sampah
    if (humidity > batasBasah) {
      Serial.println("==> Kategori: SAMPAH BASAH");
      servo1.write(50); 
      Serial.println("    [Membuka Wadah Basah] - Sudut 50 derajat\n");
    } 
    else {
      Serial.println("==> Kategori: SAMPAH KERING");
      servo1.write(130);
      Serial.println("    [Membuka Wadah Kering] - Sudut 130 derajat\n");
    }

    // Menahan pintu terbuka selama 3 detik
    delay(3000);
    
    // Kembalikan ke posisi standby
    servo1.write(83);
    Serial.println("Servo KEMBALI ke Netral (83 derajat). Menunggu sampah...\n");
  }
  else {
    // Pastikan servo diam di tempat jika tidak ada sampah
    servo1.write(83);
  }

  yield(); // Menjaga kestabilan ESP32
  delay(500); 
}
