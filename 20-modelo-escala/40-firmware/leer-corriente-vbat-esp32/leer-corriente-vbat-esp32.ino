/*
  leer-corriente-vbat-esp32.ino — corriente de tracción y tensión de batería con el ADC del ESP32
  estado: borrador, sin probar en placa
  fecha: 2026-12-09
  núcleo: Arduino-ESP32 3.x

  Qué hace: cada medio segundo lee dos pines analógicos del ESP32 e imprime
    IO33  salida del sensor de corriente TMCS1126  -> corriente en A
    IO32  divisor de la batería                    -> tensión de batería en V
  Pines: fuente única en 20-modelo-escala/40-firmware/mapa-gpio.md.

  Monitor serie a 115200 baudios. Qué se espera ver, sin motores andando y batería cargada:
    IO33 = 1.648 V   I = 0.02 A   |   IO32 = 2.250 V   Vbat = 12.48 V

  Pasa si:  IO33 está cerca de 1,65 V sin corriente, y Vbat coincide con el multímetro
            (diferencias de 0,1 a 0,3 V son normales en el ADC del ESP32).
  Falla si: IO33 da ~0 V (sensor sin alimentación) o ~3,3 V (nodo en corto a 3,3 V).
            Vbat da ~0 V con la batería puesta: el divisor está DESPUÉS del relé,
            así que con la seta apretada lee cero. Soltar la seta.
*/

// Pines (ver mapa-gpio.md)
const int PIN_CORRIENTE = 33;  // red Vout_CS
const int PIN_VBAT = 32;       // red V_bat

// Lecturas que se promedian: el ADC del ESP32 tiene ruido, promediar lo baja.
const int MUESTRAS = 64;

// Sensor TMCS1126B4: sin corriente da 1,65 V y cambia 100 mV por cada ampere.
const float CERO_V = 1.65;
const float SENSIBILIDAD_V_POR_A = 0.100;

// Divisor de batería 10 k / 2,2 k: el pin ve 2,2 / 12,2 de la batería.
// Para volver a la tensión de batería se multiplica por 12,2 / 2,2 = 5,545.
const float FACTOR_DIVISOR = 12.2 / 2.2;

// Devuelve la tensión del pin en voltios, promediando MUESTRAS lecturas.
// analogReadMilliVolts() ya corrige con la calibración de fábrica del chip,
// por eso es mejor que analogRead() * 3,3 / 4095.
float leerVoltiosPin(int pin) {
  long sumaMilivoltios = 0;
  for (int i = 0; i < MUESTRAS; i++) {
    sumaMilivoltios = sumaMilivoltios + analogReadMilliVolts(pin);
  }
  return sumaMilivoltios / (float)MUESTRAS / 1000.0;
}

void setup() {
  Serial.begin(115200);
  delay(500);  // tiempo para abrir el monitor serie

  // 11 dB: el pin puede medir hasta ~3,1 V. Hace falta para los dos pines.
  analogSetAttenuation(ADC_11db);

  Serial.println("=== Corriente y Vbat por el ADC del ESP32 (IO33 e IO32) ===");
}

void loop() {
  // Corriente. El sensor está conectado al revés, así que cuando la batería
  // entrega corriente la tensión BAJA desde 1,65 V:  I = (1,65 - V) / 0,1
  // Ejemplo: 1,45 V -> (1,65 - 1,45) / 0,1 = 2,0 A
  float voltiosCorriente = leerVoltiosPin(PIN_CORRIENTE);
  float corrienteA = (CERO_V - voltiosCorriente) / SENSIBILIDAD_V_POR_A;

  // Batería. Ejemplo: 2,25 V en el pin -> 2,25 * 5,545 = 12,48 V
  float voltiosPinBat = leerVoltiosPin(PIN_VBAT);
  float vbat = voltiosPinBat * FACTOR_DIVISOR;

  Serial.print("IO33 = ");
  Serial.print(voltiosCorriente, 3);
  Serial.print(" V   I = ");
  Serial.print(corrienteA, 2);
  Serial.print(" A   |   IO32 = ");
  Serial.print(voltiosPinBat, 3);
  Serial.print(" V   Vbat = ");
  Serial.print(vbat, 2);
  Serial.println(" V");

  delay(500);
}
