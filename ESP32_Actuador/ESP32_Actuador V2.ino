#include <WiFi.h>
#include <PubSubClient.h>

// Configuración Wifi
const char* ssid = "xxxxxxx";
const char* password = "xxxxx";
// Configuración del servidor de MQTT
const char* mqtt_server = "172.20.10.4";
const int mqtt_port = 1883;
const char* mqtt_user = "sergio"; // Añade tu nombre de usuario aquí
const char* mqtt_password = "sergio"; // Añade tu contraseña aquí

WiFiClient espClient;
PubSubClient client(espClient);

// Definición de pines
#define ledPin 2
#define relayPin 23
#define ldrPin 21
#define pirPin 22
#define pirLedPin 4

unsigned long lastPrint = 0;  // Variable para guardar la última vez que se mostró el mensaje

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  pinMode(ledPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(ldrPin, INPUT);
  pinMode(pirPin, INPUT);
  pinMode(pirLedPin, OUTPUT);

  digitalWrite(ledPin, LOW); 
  digitalWrite(relayPin, LOW); 
  digitalWrite(pirLedPin, LOW); 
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

  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)message[i];
  }

  // Convertir 'topic' a String antes de hacer la comparación
  if (String(topic) == "esp32/fan") {
    if (msg == "ON") {
      digitalWrite(ledPin, HIGH);
    } else if (msg == "OFF") {
      digitalWrite(ledPin, LOW);
    }
  }

  if (String(topic) == "esp32/rele") {
    if (msg == "HIGH") {
      digitalWrite(relayPin, HIGH);
    } else if (msg == "LOW") {
      digitalWrite(relayPin, LOW);
    }
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conectar al servidor MQTT...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_password)) {
      // Solo imprime "conectado" si han pasado al menos 5 minutos desde la última vez
      if (millis() - lastPrint > 300000) {  // 300000 ms son 5 minutos
        Serial.println("conectado");
        lastPrint = millis();
      }
      client.subscribe("esp32/fan");
      client.subscribe("esp32/rele");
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

  // Control del PIR sensor
  if (digitalRead(pirPin) == HIGH) {
    digitalWrite(pirLedPin, HIGH);
  } else {
    digitalWrite(pirLedPin, LOW);
  }

  // Lectura del LDR (sin accionar el relé basado en esto)
  int ldrValue = analogRead(ldrPin);
  Serial.print("LDR Value: ");
  Serial.println(ldrValue);
}


