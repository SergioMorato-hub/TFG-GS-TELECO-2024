#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <ENS160.h>
#include <AHT21.h>

//Configuración Wifi
const char* ssid = "xxxxxx";
const char* password = "xxxxx";
//Configuración del servidor de MQTT
const char* mqtt_server = "172.20.10.4";
const int mqtt_port = 1883;
//login del usuario en HA
const char* mqtt_user = "sergio";
const char* mqtt_password = "sergio"; 

WiFiClient espClient;
PubSubClient client(espClient);
long lastMsg = 0;
char msg[50];
int value = 0;

// DHT22 sensor setup
#define DHTPIN 23
#define DHTPIN2 19 // Nuevo sensor
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE); // Nuevo sensor

// Configura los sensores
ENS160 ens160;
AHT21 aht21;

// Definición del pin LED
#define ledPin 2

void setup() {
  Serial.begin(115200);
  dht.begin();
  dht2.begin(); // Iniciar el nuevo sensor
  // Inicia los sensores
  ens160.begin();
  aht21.begin();
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  pinMode(ledPin, OUTPUT);
}

void setup_wifi() {
  delay(10);
  // We start by connecting to a WiFi network
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("Mensaje recibido en el tema: ");
  Serial.println(topic);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conectar al servidor MQTT...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_password)) {
      Serial.println("conectado");
    } else {
      Serial.print("falló, rc=");
      Serial.print(client.state());
      Serial.println(" intentando de nuevo en 5 segundos");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;

    // Read temperature and humidity from DHT22
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    Serial.print("La temperatura es: ");
    Serial.println(temperature);
    Serial.print(" La humedad es: ");
    Serial.println(humidity);

    // Convert the values to char arrays
    char tempString[8];
    dtostrf(temperature, 1, 2, tempString);
    char humString[8];
    dtostrf(humidity, 1, 2, humString);

    // Publish temperature and humidity to MQTT topics
    client.publish("esp32/temperatura/garaje", tempString);
    client.publish("esp32/humedad/garaje", humString);

    // Read temperature and humidity from the new DHT22 sensor
    float temperature2 = dht2.readTemperature();
    float humidity2 = dht2.readHumidity();
    Serial.print("La temperatura en el dormitorio es: ");
    Serial.println(temperature2);
    Serial.print(" La humedad en el dormitorio es: ");
    Serial.println(humidity2);

    // Convert the values to char arrays
    char tempString2[8];
    dtostrf(temperature2, 1, 2, tempString2);
    char humString2[8];
    dtostrf(humidity2, 1, 2, humString2);

    // Publish temperature and humidity from the new sensor to MQTT topics
    client.publish("esp32/temperatura/dormitorio", tempString2);
    client.publish("esp32/humedad/dormitorio", humString2);

    // Lee la calidad del aire del sensor ENS160
    float calidad_aire = ens160.readAirQuality();
    Serial.print("La calidad del aire es: ");
    Serial.println(calidad_aire);

    // Convierte el valor a un array de caracteres
    char airQualityString[8];
    dtostrf(calidad_aire, 1, 2, airQualityString);

    // Publica la calidad del aire al tema MQTT
    client.publish("esp32/calidad_aire/garaje", airQualityString);
  }
}
