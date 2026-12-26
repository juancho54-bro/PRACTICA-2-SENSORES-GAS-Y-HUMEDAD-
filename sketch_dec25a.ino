#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const int pinMQ4     = A0;   // Salida OUT del MQ-4 GAS SENSOR
const int ledNormal  = 7;    // LED-GREEN (estado normal)
const int ledAlerta  = 8;    // LED-RED (alerta)
const int buzzer     = 10;   // BUZZER

// Umbrales de referencia para la simulación en Proteus
const int umbralGas  = 400;   // Lectura analógica (0-1023)
const float humMin   = 30.0;  // % humedad mínima
const float humMax   = 85.0;  // % humedad máxima

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(ledNormal, OUTPUT);
  pinMode(ledAlerta, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(ledNormal, LOW);
  digitalWrite(ledAlerta, LOW);
  digitalWrite(buzzer, LOW);
}

void loop() {
  int lecturaGas = analogRead(pinMQ4);
  float humedad  = dht.readHumidity();

  bool alertaGas = (lecturaGas >= umbralGas);
  bool alertaHum = (!isnan(humedad) && (humedad < humMin || humedad > humMax));
  bool hayAlerta = (alertaGas || alertaHum);

  digitalWrite(ledNormal, hayAlerta ? LOW : HIGH);
  digitalWrite(ledAlerta, hayAlerta ? HIGH : LOW);
  digitalWrite(buzzer, hayAlerta ? HIGH : LOW);

  Serial.print("MQ-4 (A0): ");
  Serial.print(lecturaGas);
  Serial.print(" | Humedad (%): ");
  if (isnan(humedad)) {
    Serial.print("Error");
  } else {
    Serial.print(humedad, 1);
  }
  Serial.print(" | Estado: ");
  Serial.println(hayAlerta ? "ALERTA" : "NORMAL");

  delay(500);
}