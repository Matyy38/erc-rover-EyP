#include <Arduino.h>

// Mapeo de pines según mapa-gpio.md
// Servo 1: IO0  (Conmutador U4.S)
// Servo 2: IO2  (Directo con pull-down R21)
// Servo 3: IO15 (Conmutador U5.S)
// Servo 4: IO12 (Directo con pull-down R22)
const uint8_t SERVO_PINS[4] = { 0, 2, 15, 12 };

// Configuración PWM de Servos RC estándar
const uint32_t PWM_FREQ = 50;  // 50 Hz (período de 20 ms)
const uint8_t PWM_RES = 16;    // Resolución de 16 bits (0 a 65535)

// Modulación de ancho de pulso para 16 bits a 50 Hz (período de 20.000 µs):
// 0,5 ms  (0°)   -> (0.5 / 20) * 65535 = 1638
// 1,5 ms  (90°)  -> (1.5 / 20) * 65535 = 4915
// 2,5 ms  (180°) -> (2.5 / 20) * 65535 = 8192
const uint32_t DUTY_MIN = 1638;     // ~0.5 ms
const uint32_t DUTY_CENTER = 4915;  // ~1.5 ms (posición neutra)
const uint32_t DUTY_MAX = 8192;     // ~2.5 ms

void moverServo(uint8_t indiceServo, uint32_t duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(SERVO_PINS[indiceServo], duty);
#else
  ledcWrite(indiceServo, duty);
#endif
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n==========================================");
  Serial.println("   TEST DE CANALES DE SERVOS - ERC ROVER   ");
  Serial.println("==========================================");

  // Inicialización del periférico LEDC en los 4 pines
  for (int i = 0; i < 4; i++) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(SERVO_PINS[i], PWM_FREQ, PWM_RES);
#else
    ledcSetup(i, PWM_FREQ, PWM_RES);
    ledcAttachPin(SERVO_PINS[i], i);
#endif

    // Seteo inicial a posición central (90°)
    moverServo(i, DUTY_CENTER);
  }

  Serial.println("Inicialización completa. Todos en CENTRO (90°).");
  Serial.println("Iniciando secuencia de prueba en 3 segundos...\n");
  delay(3000);
}

void loop() {
  for (int i = DUTY_MIN; i <= DUTY_CENTER; i += 100) {
    Serial.println("   [0°] Mínimo");
    moverServo(0, i);
    Serial.println("   [0°] Mínimo");
    moverServo(1, i);
    Serial.println("   [0°] Mínimo");
    moverServo(2, i);
    Serial.println("   [0°] Mínimo");
    moverServo(3, i);
    delay(120);
  }
  delay(1200);

  for (int i = DUTY_CENTER; i <= DUTY_MAX; i += 100) {
    Serial.println("   [0°] Mínimo");
    moverServo(0, i);
    Serial.println("   [0°] Mínimo");
    moverServo(1, i);
    Serial.println("   [0°] Mínimo");
    moverServo(2, i);
    Serial.println("   [0°] Mínimo");
    moverServo(3, i);
    delay(120);
  }
  delay(1200);  

  for (int i = DUTY_MAX; i >= DUTY_CENTER; i -= 100) {
    Serial.println("   [0°] Mínimo");
    moverServo(0, i);
    Serial.println("   [0°] Mínimo");
    moverServo(1, i);
    Serial.println("   [0°] Mínimo");
    moverServo(2, i);
    Serial.println("   [0°] Mínimo");
    moverServo(3, i);
    delay(120);
  }
  delay(1200);

    for (int i = DUTY_CENTER; i >= DUTY_MIN; i -= 100) {
    Serial.println("   [0°] Mínimo");
    moverServo(0, i);
    Serial.println("   [0°] Mínimo");
    moverServo(1, i);
    Serial.println("   [0°] Mínimo");
    moverServo(2, i);
    Serial.println("   [0°] Mínimo");
    moverServo(3, i);
    delay(120);
  }
  delay(1200);   

  Serial.println("Secuencia finalizada. Reiniciando barrido en 5 segundos...\n");
  delay(1000);
}
