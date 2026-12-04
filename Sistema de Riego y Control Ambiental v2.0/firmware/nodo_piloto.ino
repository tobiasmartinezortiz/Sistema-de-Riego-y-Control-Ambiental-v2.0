#include <Arduino.h>
#define PIN_HUM_SUELO 34
#define PIN_VALVULA 26
#define PIN_CORTE_EMERG 27 // normal-cerrado, interrumpe la bobina del rele
const float HUM_MIN = 55.0; // % humedad de suelo, umbral de riego
const float HUM_MAX = 75.0; // % humedad de suelo, corte de riego
unsigned long ultima_lectura_valida_ms = 0;
const unsigned long TIMEOUT_SENSOR_MS = 2UL * 60UL * 1000UL; // 2 minutos
float leer_humedad_suelo() {
int raw = analogRead(PIN_HUM_SUELO);
float pct = map(raw, 4095, 1200, 0, 100); // calibrar segun sensor real
return constrain(pct, -5, 105); // rango fisico esperado
}
void setup() {
pinMode(PIN_VALVULA, OUTPUT);
pinMode(PIN_CORTE_EMERG, INPUT_PULLUP);
digitalWrite(PIN_VALVULA, LOW); // arranca cerrado, estado seguro por defecto
Serial.begin(115200);
}
void loop() {
float hum = leer_humedad_suelo();
bool lectura_valida = (hum >= 0 && hum <= 100);
bool corte_manual = (digitalRead(PIN_CORTE_EMERG) == LOW);
if (lectura_valida) ultima_lectura_valida_ms = millis();
bool sensor_caido = (millis() - ultima_lectura_valida_ms) > TIMEOUT_SENSOR_MS;
if (corte_manual || sensor_caido) {
digitalWrite(PIN_VALVULA, LOW); // estado seguro: valvula cerrada
} else if (hum < HUM_MIN) {
digitalWrite(PIN_VALVULA, HIGH); // abrir riego
} else if (hum >= HUM_MAX) {
digitalWrite(PIN_VALVULA, LOW); // cerrar riego
}
Serial.printf("hum=%.1f valvula=%d sensor_caido=%d corte_manual=%d\n",
hum, digitalRead(PIN_VALVULA), sensor_caido, corte_manual);
delay(5000);
}