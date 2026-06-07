#include<WiFi.h>
#include<HTTPClient.h>
#include<DHTesp.h>

#define SSID "Wokwi-GUEST"
#define PASS ""
String HOME_URL = "https://api.thingspeak.com/update?api_key=4RRN9WWSP73FPON3&field1=0";

DHTesp dhtsensor;
TempAndHumidity data;

void setup() {
  Serial.begin(115200);
  WiFi.begin(SSID, PASS);
  Serial.println("WiFi is connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(2000);
    Serial.print(".");
  }
  Serial.println("WiFi has connected");

  dhtsensor.setup(15, DHTesp::DHT22);
}

void loop() {
  data = dhtsensor.getTempAndHumidity();
  Serial.println("Humidity: " + String(data.humidity));
  Serial.println("Temperature: " + String(data.temperature));

  HTTPClient http;
  http.begin(HOME_URL + String(data.temperature) + "&field2=" + String(data.humidity));
  int httpResponseCode = http.GET();

  if (httpResponseCode > 0){
    String response = http.getString();
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    Serial.println(response);
  }
  else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  http.end();
  delay(10000);
}
