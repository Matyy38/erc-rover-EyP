/*
  leer-corriente-vbat-ads1115.ino — corriente de tracción y tensión de batería con el ADS1115,
  mientras los 4 motores avanzan en 4 estados de 5 segundos.
  estado: borrador, sin probar en placa
  fecha: 2026-12-10
  núcleo: Arduino-ESP32 3.x

  Qué hace: después de 3 s mide la tara (cero del sensor con los motores parados: promedio de
  10 lecturas de AIN0). Luego mueve los motores hacia adelante en cuatro estados, 5 s cada uno:
    30 %  ->  60 %  ->  90 %  ->  0 %  (el estado 0 % sirve de línea de base)
  Durante cada estado lee el ADS1115 (por I2C) cada medio segundo e imprime
    AIN0  salida del sensor de corriente TMCS1126  -> corriente en A
    AIN1  divisor de la batería                    -> tensión de batería en V
  Son los MISMOS nodos que lee el ESP32 por IO33 e IO32: sirve para comparar los dos ADC.
  Pines del I2C y de los PWM: fuente única en 20-modelo-escala/40-firmware/mapa-gpio.md.
  Canales del ADS1115: 20-modelo-escala/50-ensayos/instrumentacion.md.

  Monitor serie a 115200 baudios. Se espera ver, por ejemplo:
    ADS1115 en 0x48: OK
    Motores: velocidad 30%
    AIN0 = 1.4800 V   I = 1.700 A   |   AIN1 = 2.2000 V   Vbat = 12.20 V
    (10 líneas por estado)

  Pasa si:  aparece "OK", la corriente sube con la velocidad y Vbat baja un poco con la carga.
  Falla si: "FALLA" al arrancar: revisar SDA, SCL y la alimentación del módulo.
            Aparece "nan": falló una lectura I2C (ruido de los motores en SDA/SCL).
            Vbat da ~0 V: el divisor está DESPUÉS del relé; con la seta apretada lee cero.
  Probar con las ruedas en el aire. Para parar: RESET o E-Stop.
  Sin librerías externas: solo Wire.
*/

#include <Wire.h>

// Rueda 1 (FR)
const int PIN_R_PWM_1 = 25;
const int PIN_L_PWM_1 = 26;
// Rueda 2 (FL)
const int PIN_R_PWM_2 = 27;
const int PIN_L_PWM_2 = 14;
// Rueda 3 (RL)
const int PIN_R_PWM_3 = 13;
const int PIN_L_PWM_3 = 4;
// Rueda 4 (RR)
const int PIN_R_PWM_4 = 5;
const int PIN_L_PWM_4 = 23;

const int FRECUENCIA_HZ = 20000;  // 20 kHz: inaudible
const int RESOLUCION_BITS = 10;   // duty de 0 a 1023
const int DUTY = 307;             // 30 % de 1023. El 60 % es DUTY*2 y el 90 % es DUTY*3

// Cada estado dura 10 lecturas * 500 ms = 5 s (las lecturas tardan ~20 ms más, ~5,2 s en total)
const int LECTURAS_POR_ESTADO = 10;
const int PERIODO_LECTURA_MS = 500;

// I2C (ver mapa-gpio.md)
const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int DIRECCION_ADS = 0x48;

// Rango ±4,096 V con 16 bits: cada cuenta vale 4,096 / 32768 = 0,125 mV.
const float VOLTIOS_POR_CUENTA = 4.096 / 32768.0;

// Sensor TMCS1126B4: sin corriente da 1,65 V (teórico) y cambia 100 mV por cada ampere.
const float CERO_TEORICO_V = 1.65;
const float SENSIBILIDAD_V_POR_A = 0.100;

// Tara: con los motores parados se promedian 10 lecturas de AIN0. Ese promedio es el cero
// real del sensor (incluye el consumo de los 4 drivers y la deriva del Hall) y reemplaza
// al 1,65 V teórico en todas las cuentas de corriente.
const int MUESTRAS_TARA = 10;
const int PERIODO_TARA_MS = 100;
float ceroMedidoV = CERO_TEORICO_V;  // se pisa en medirTara()

// Divisor de batería 10 k / 2,2 k: se multiplica por 12,2 / 2,2 = 5,545.
const float FACTOR_DIVISOR = 12.2 / 2.2;

// Le pide al ADS1115 una medición del canal 0 o 1 y devuelve la tensión en voltios.
// Devuelve NAN si el ADS no contestó con los 2 bytes.
float leerCanalADS(int canal) {
  // Palabra de configuración: le dice al ADS qué medir y cómo.
  //   0xC383 = medir AIN0 contra masa, rango ±4,096 V, una sola medición, 128 por segundo
  //   0xD383 = lo mismo pero en AIN1
  // (Lo único que cambia es qué entrada se mide. El detalle bit por bit está en la
  //  hoja de datos del ADS1115, registro Config, y en test-ads1115.ino.)
  int configuracion = 0xC383;
  if (canal == 1) {
    configuracion = 0xD383;
  }

  // 1. Mandar la configuración al registro 1 (Config): eso arranca la medición.
  Wire.beginTransmission(DIRECCION_ADS);
  Wire.write(1);
  Wire.write(configuracion >> 8);    // byte alto
  Wire.write(configuracion & 0xFF);  // byte bajo
  Wire.endTransmission();

  // 2. Esperar a que termine: a 128 mediciones por segundo tarda 7,8 ms.
  delay(10);

  // 3. Leer el resultado del registro 0 (Conversión): son 2 bytes.
  Wire.beginTransmission(DIRECCION_ADS);
  Wire.write(0);
  Wire.endTransmission();
  int recibidos = Wire.requestFrom(DIRECCION_ADS, 2);
  if (recibidos != 2) {
    return NAN;
  }
  int byteAlto = Wire.read();
  int byteBajo = Wire.read();

  // Se juntan los dos bytes en un número con signo de 16 bits (cuentas).
  int16_t cuentas = (byteAlto << 8) | byteBajo;

  return cuentas * VOLTIOS_POR_CUENTA;
}

// Pone el mismo duty en los 4 motores, todos hacia adelante.
// Lado derecho (ruedas 1 y 4): adelante por R_PWM, L_PWM en 0.
// Lado izquierdo (ruedas 2 y 3): giran al revés que el derecho, adelante por L_PWM.
void moverAdelante(int duty) {
  ledcWrite(PIN_R_PWM_1, duty);
  ledcWrite(PIN_L_PWM_1, 0);
  ledcWrite(PIN_R_PWM_4, duty);
  ledcWrite(PIN_L_PWM_4, 0);

  ledcWrite(PIN_R_PWM_2, 0);
  ledcWrite(PIN_L_PWM_2, duty);
  ledcWrite(PIN_R_PWM_3, 0);
  ledcWrite(PIN_L_PWM_3, duty);
}

// Mide el cero real del sensor con los motores parados: promedio de MUESTRAS_TARA lecturas.
// Las lecturas fallidas (NAN) se descartan, para no contaminar el promedio.
void medirTara() {
  moverAdelante(0);  // por si acaso: motores parados
  float suma = 0;
  int validas = 0;
  for (int i = 0; i < MUESTRAS_TARA; i++) {
    float v = leerCanalADS(0);
    if (!isnan(v)) {
      suma = suma + v;
      validas = validas + 1;
    }
    delay(PERIODO_TARA_MS);
  }

  if (validas == 0) {
    Serial.println("Tara: FALLA, ninguna lectura valida. Se usa 1.65 V teorico. Revisar I2C");
    return;
  }

  ceroMedidoV = suma / validas;
  Serial.print("Tara: ");
  Serial.print(validas);
  Serial.print(" lecturas validas, cero medido = ");
  Serial.print(ceroMedidoV, 4);
  Serial.print(" V (teorico 1.6500 V, diferencia ");
  Serial.print((CERO_TEORICO_V - ceroMedidoV) / SENSIBILIDAD_V_POR_A, 3);
  Serial.println(" A)");
}

// Lee corriente y batería una vez e imprime una línea.
void leerEImprimir() {
  // Corriente. El sensor está conectado al revés, así que cuando la batería
  // entrega corriente la tensión BAJA desde el cero:  I = (cero medido - V) / 0,1
  float voltiosCorriente = leerCanalADS(0);
  float corrienteA = (ceroMedidoV - voltiosCorriente) / SENSIBILIDAD_V_POR_A;

  // Batería. Ejemplo: 2,25 V en AIN1 -> 2,25 * 5,545 = 12,48 V
  float voltiosBat = leerCanalADS(1);
  float vbat = voltiosBat * FACTOR_DIVISOR;

  Serial.print("AIN0 = ");
  Serial.print(voltiosCorriente, 4);
  Serial.print(" V   I = ");
  Serial.print(corrienteA, 3);
  Serial.print(" A   |   AIN1 = ");
  Serial.print(voltiosBat, 4);
  Serial.print(" V   Vbat = ");
  Serial.print(vbat, 2);
  Serial.println(" V");
}

// Mantiene un estado de motores durante unos 5 s y lee mientras tanto.
void correrEstado(const char* nombre, int duty) {
  Serial.println(nombre);
  moverAdelante(duty);
  for (int i = 0; i < LECTURAS_POR_ESTADO; i++) {
    leerEImprimir();
    delay(PERIODO_LECTURA_MS);
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);  // tiempo para abrir el monitor serie

  Wire.begin(PIN_SDA, PIN_SCL);

  Serial.println("=== Corriente y Vbat por el ADS1115 (AIN0 y AIN1) con motores ===");

  // Ver si el ADS1115 contesta: endTransmission() devuelve 0 si respondió.
  Wire.beginTransmission(DIRECCION_ADS);
  int resultado = Wire.endTransmission();
  if (resultado == 0) {
    Serial.println("ADS1115 en 0x48: OK");
  } else {
    Serial.println("ADS1115 en 0x48: FALLA, no responde. Revisar SDA, SCL y alimentacion del modulo");
  }

  ledcAttach(PIN_R_PWM_1, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_1, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_2, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_2, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_3, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_3, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_4, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_4, FRECUENCIA_HZ, RESOLUCION_BITS);

  Serial.println("Arranca en 3 s. Manos lejos de las ruedas.");
  delay(3000);  // tiempo para alejar las manos

  // Tara con los motores parados (10 lecturas, ~1 s). Las corrientes siguientes la descuentan.
  medirTara();

  // Los cuatro estados, 5 s cada uno, leyendo todo el tiempo.
  correrEstado("Motores: velocidad 30%", DUTY);
  correrEstado("Motores: velocidad 60%", DUTY * 2);
  correrEstado("Motores: velocidad 90%", DUTY * 3);
  correrEstado("Motores: velocidad 0%", 0);

  Serial.println("Fin de la secuencia. Motores parados.");
}

// La secuencia corre una sola vez, en setup(): loop() no hace nada.
void loop() {
}
