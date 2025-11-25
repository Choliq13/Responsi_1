#include <WiFi.h>           
#include <DHT.h>               

// ===== MACRO UNTUK HEMAT RAM =====
#define PRINT(x) Serial.println(F(x))
#define PRINTF(x) Serial.print(F(x))

// ===== KONFIGURASI WiFi =====
const char* ssid = "Responsi";        
const char* password = "12345678";   

// ===== PIN SENSOR ESP32 =====
#define DHTPIN 32        
#define DHTTYPE DHT11    
#define PIR_PIN 35       

// ===== INISIALISASI =====
DHT dht(DHTPIN, DHTTYPE);

// ===== VARIABEL =====
float temperature = 0;
float humidity = 0;
int motionDetected = 0;
int motionCount = 0;
unsigned long pulseDuration = 0;

// Timing
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 15000;  // Update setiap 15 detik

void setup() {
  Serial.begin(115200);
  delay(100);
  
  PRINT("\n=================================");
  PRINT("IoT Monitoring System - ESP32");
  PRINT("DHT11 + PIR");
  PRINT("=================================");
  
  // Inisialisasi DHT11
  dht.begin();
  PRINT("[OK] DHT11 Sensor initialized");
  PRINT("[i] DATA pin: GPIO32");
  
  // Inisialisasi sensor PIR
  pinMode(PIR_PIN, INPUT);
  PRINT("[OK] PIR Motion Sensor initialized");
  PRINT("[i] Stabilizing PIR (30s)...");
  
  // Menunggu sensor PIR stabil
  for(int i = 30; i > 0; i--) {
    Serial.print(i);
    PRINTF("... ");
    delay(1000);
  }
  PRINT("\n[OK] PIR sensor ready!");
  
  // Koneksi WiFi
  connectWiFi();
  
  PRINT("=================================\n");
}

void loop() {
  // Cek koneksi WiFi
  if (WiFi.status() != WL_CONNECTED) {
    PRINT("[!] WiFi disconnected. Reconnecting...");
    connectWiFi();
  }
  
  // Update data setiap interval tertentu
  if (millis() - lastUpdate >= updateInterval) {
    lastUpdate = millis();
    
    readSensors();
    displayData();
  }
}

// ===== FUNGSI BACA SENSOR =====
void readSensors() {

  int retries = 0;
  bool success = false;
  
  while (retries < 3 && !success) {
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
    
    // Validasi pembacaan DHT11
    if (!isnan(temperature) && !isnan(humidity)) {
      success = true;
    } else {
      retries++;
      if (retries < 3) {
        delay(2000);
      }
    }
  }
  
  if (!success) {
    PRINT("[!] Failed to read DHT11 after 3 attempts!");
    PRINT("[i] Check wiring:");
    PRINT("    VCC -> 3.3V or 5V");
    PRINT("    DATA -> GPIO32");
    PRINT("    GND -> GND");
    temperature = 0;
    humidity = 0;
  }
  
  // Baca sensor PIR
  motionDetected = digitalRead(PIR_PIN);
  
  // Update counter jika ada gerakan
  if (motionDetected == HIGH) {
    motionCount++;
    PRINT("[!] MOTION DETECTED!");
  }
}

// ===== FUNGSI TAMPILKAN DATA =====
void displayData() {
  PRINT("\n--- Data Sensor ---");
  PRINTF("Suhu: ");
  Serial.print(temperature);
  PRINT(" C");
  
  PRINTF("Kelembapan: ");
  Serial.print(humidity);
  PRINT(" %");
  
  PRINTF("Status PIR: ");
  if (motionDetected == HIGH) {
    PRINT("Gerakan Terdeteksi!");
  } else {
    PRINT("Tidak Ada Gerakan");
  }
  
  PRINTF("Total Gerakan: ");
  Serial.println(motionCount);
  PRINT("-------------------");
}

// ===== FUNGSI KONEKSI WiFi =====
void connectWiFi() {
  // Disconnect dulu jika sedang terkoneksi
  if (WiFi.status() == WL_CONNECTED) {
    WiFi.disconnect();
    delay(100);
  }
  
  PRINTF("Connecting to WiFi: ");
  Serial.println(ssid);
  
  // Mode WiFi Station
  WiFi.mode(WIFI_STA);
  delay(100); 
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    PRINTF(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    PRINT("\n[OK] WiFi Connected!");
    PRINTF("IP Address: ");
    Serial.println(WiFi.localIP());
    PRINTF("Signal Strength: ");
    Serial.print(WiFi.RSSI());
    PRINT(" dBm");
  } else {
    PRINT("\n[X] WiFi Connection Failed!");
  }
}