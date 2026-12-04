#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 4         // Pin para el DHT11
#define LDRPIN 34        // Pin para el Fotoresistor
#define MOISTUREPIN 35   // Pin para el Sensor de humedad de suelo 
#define TOUCHPIN 15      // Pin para el Sensor Touch

// Configuración DHT
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Parametros de la red
char ssid[] = "Galaxy_S25_FE_803C"; // Tec-IoT Mega-2.4G-2AB6
char password[] = "5sy27jfuv6534mp"; // spotless.magnetic.bridge v7R3CT4NvC
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);


// FUNCIONES DE SENSORES

// Temperatura.
float leerTemperatura() {
  float t = dht.readTemperature();
  if (isnan(t)) {
    Serial.println("Error leyendo temperatura DHT11");
    return -1.0; 
  }
  return t;
}

// Humedad en el abiente.
float leerHumedadAmbiente() {
  float h = dht.readHumidity();
  if (isnan(h)) {
    Serial.println("Error leyendo humedad DHT11");
    return -1.0;
  }
  return h;
}

// Fotoresistor.
int leerFotoresistor() {
  // Retorna un valor entre 0 y 4095 en el ESP32
  return analogRead(LDRPIN);
}

// Humedad del suelo.
int leerHumedadSuelo() {
  return analogRead(MOISTUREPIN);
}

int leerSensorTouch() {
  return digitalRead(TOUCHPIN);
}

// FUNCIONES DE CONECTIVIDAD (WIFI Y MQTT)

void setupWiFi() {
  delay(10);
  Serial.print("\nConectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi conectado");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando al broker MQTT...");
    // ID único para el cliente ESP32
    if (client.connect("ESP32_Sensores_EQ7")) {
      Serial.println("conectado.");
    } else {
      Serial.print("falló, rc=");
      Serial.print(client.state());
      Serial.println(" intentando de nuevo en 5 segundos");
      delay(5000);
    }
  }
}

// SETUP Y LOOP PRINCIPAL

void setup() {
  Serial.begin(115200);
  // Inicialización de sensores
  dht.begin();
  pinMode(TOUCHPIN, INPUT);
  setupWiFi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Obtener lecturas usando las funciones
  float tempVal = leerTemperatura();
  float humDHTVal = leerHumedadAmbiente();
  int ldrVal = leerFotoresistor();
  int humSueloVal = leerHumedadSuelo();
  int touchVal = leerSensorTouch();

  // Convertir valores a cadenas para enviar por MQTT
  char tempStr[8];
  char humDHTStr[8];
  char ldrStr[8];
  char humSueloStr[8];
  char touchStr[8];

  // dtostrf para los floats (valor, ancho_minimo, decimales, variable_destino)
  dtostrf(tempVal, 1, 2, tempStr);
  dtostrf(humDHTVal, 1, 2, humDHTStr);
  
  // itoa para los enteros (valor, variable_destino, base_numerica)
  itoa(ldrVal, ldrStr, 10);
  itoa(humSueloVal, humSueloStr, 10);
  itoa(touchVal, touchStr, 10);

  // Publicar en distintos topics para que el Arduino los identifique fácilmente
  client.publish("TC1004B/EQ7/temp", tempStr);
  client.publish("TC1004B/EQ7/humAmbiente", humDHTStr);
  client.publish("TC1004B/EQ7/ldr", ldrStr);
  client.publish("TC1004B/EQ7/humSuelo", humSueloStr);
  client.publish("TC1004B/EQ7/touch", touchStr);

  // Imprimir en el monitor serie para depurar
  Serial.println("Nuevas Lecturas.");
  Serial.print("Temp: "); Serial.println(tempStr);
  Serial.print("Humedad Ambiente: "); Serial.println(humDHTStr);
  Serial.print("Fotoresistor: "); Serial.println(ldrStr);
  Serial.print("Humedad Suelo: "); Serial.println(humSueloStr);
  Serial.print("Touch: "); Serial.println(touchStr);
  delay(2000); 
}