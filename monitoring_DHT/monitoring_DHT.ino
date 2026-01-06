#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "Imron";
const char* password = "imron123";


void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Memulai Koneksi Wifi....");

  WiFi.begin(ssid, password);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
    attempts++;
    if (attempts > 20){
      Serial.println("\nX Gagal Koneksi Wifi. Cek SSID/Password anda");
      return;
    }
  }

  Serial.println("\n Wifi Terkoneksi");
  Serial.print(" IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    float suhu = random(200,401)/10.0;
    float kelembaban = random(700,901)/10.0;

    //Buat JSON menggunakan ArduinoJson
    StaticJsonDocument<128> doc;
    doc["esp_suhu"] = suhu;
    doc["esp_kelembaban"] = kelembaban;

    String jsonString;
    serializeJson(doc,jsonString);

    String server = "http://10.10.9.124/iot-dashboard/insert.php";
    http.begin(server);
    http.addHeader("Content-Type", "application/json");

    Serial.print("Kirim POST ke : ");
    Serial.println(server);
    Serial.println(jsonString);
    int httpCode = http.POST(jsonString);

    if (httpCode >0) {
      Serial.print("HTTP Response : ");
      Serial.println(httpCode);
      String response = http.getString();
      Serial.print("Server Response : ");
      Serial.println(response);
    }else {
      Serial.print("X Gagal Kirim. Error : ");
      Serial.println(http.errorToString(httpCode));
    }
    http.end();
  }else{
    Serial.println("Wifi terputus, Mencoba reconnect...");
    WiFi.reconnect();
  }
  delay(1000);
}
