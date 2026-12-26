// Servos_Teclado.ino
// Prueba de los 4 servos de direccion desde el monitor serie.
// Base: Test_Servos.ino, que funciona. Su parte de hardware (pines, PWM, moverServo
// y la inicializacion) esta copiada SIN CAMBIOS. Lo nuevo es solo el manejo por teclado.
//
// Hardware: placa del modelo a escala con los 4 servos conectados.
// Pines: ver 40-firmware/mapa-gpio.md
// Nucleo: Arduino-ESP32 3.x
//
// Monitor serie a 115200. Escribir la letra y apretar Enter (se pueden mandar
// varias juntas, por ejemplo "qqq" mueve el servo 1 tres pasos):
//   q / a   servo 1 (FR)  hacia 180 / hacia 0 grados     t / g   los 4 juntos
//   w / s   servo 2 (FL)                                  c       centra los 4 (90 grados)
//   e / d   servo 3 (RL)                                  h o ?   ayuda
//   r / f   servo 4 (RR)
// Cada tecla mueve 10 grados, de a poco (100 cuentas cada 100 ms, como Test_Servos).
//
// Como se sabe si pasa:
//   - Al arrancar, los 4 servos van a 90 grados y se imprime la ayuda.
//   - Cada tecla mueve solo el servo indicado, y despues se imprime su posicion.
//   - En los topes (0 y 180 grados) el servo no sigue y se avisa por el monitor.
// Si la causa de reinicio que se imprime al arrancar es 9 (brownout), el problema
// es de alimentacion, no del codigo.

// =====================================================================
// BASE: Test_Servos.ino (copiado sin cambios)
// =====================================================================
#include <Arduino.h>

// Mapeo de pines según mapa-gpio.md
// Servo 1: IO0  (Conmutador U4.S)
// Servo 2: IO2  (Directo con pull-down R21)
// Servo 3: IO15 (Conmutador U5.S)
// Servo 4: IO12 (Directo con pull-down R22)
const uint8_t SERVO_PINS[4] = {0, 2, 15, 12};

// Configuración PWM de Servos RC estándar
const uint32_t PWM_FREQ = 50;       // 50 Hz (período de 20 ms)
const uint8_t  PWM_RES  = 16;       // Resolución de 16 bits (0 a 65535)

// Modulación de ancho de pulso para 16 bits a 50 Hz (período de 20.000 µs):
// 0,5 ms  (0°)   -> (0.5 / 20) * 65535 = 1638
// 1,5 ms  (90°)  -> (1.5 / 20) * 65535 = 4915
// 2,5 ms  (180°) -> (2.5 / 20) * 65535 = 8192
const uint32_t DUTY_MIN    = 1638;  // ~0.5 ms
const uint32_t DUTY_CENTER = 4915;  // ~1.5 ms (posición neutra)
const uint32_t DUTY_MAX    = 8192;  // ~2.5 ms

void moverServo(uint8_t indiceServo, uint32_t duty) {
    #if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
        ledcWrite(SERVO_PINS[indiceServo], duty);
    #else
        ledcWrite(indiceServo, duty);
    #endif
}

// =====================================================================
// AGREGADO: manejo por teclado
// =====================================================================
const char* NOMBRE_SERVO[4] = {"S1 (FR)", "S2 (FL)", "S3 (RL)", "S4 (RR)"};
const char  TECLA_HACIA_180[4] = {'q', 'w', 'e', 'r'};
const char  TECLA_HACIA_0[4]   = {'a', 's', 'd', 'f'};

// 10 grados en cuentas: (8192 - 1638) / 180 * 10 = 364 cuentas
const int PASO_TECLA = 364;

// Rampa igual a Test_Servos: 100 cuentas cada 100 ms. Ir de a poco evita que el
// servo arranque a velocidad maxima y baja el pico de corriente sobre F2 (V13).
// NO bajar ESPERA_RAMPA_MS de 100: en el ESP32, escribir un servo de 50 Hz mas
// seguido que cada ~40 ms (2 periodos) traba el LEDC y el servo deja de responder.
const int PASO_RAMPA      = 100;   // cuentas por escalon
const int ESPERA_RAMPA_MS = 100;   // ms entre escalones

// Duty que tiene cada servo ahora. Arrancan en el centro porque setup() los centra.
int posicion[4] = {DUTY_CENTER, DUTY_CENTER, DUTY_CENTER, DUTY_CENTER};

// 20 ms = 20000 us de periodo: us = duty / 65535 * 20000
int dutyAMicrosegundos(int duty) {
  return (long)duty * 20000 / 65535;
}

// 1638 -> 0 grados, 4915 -> 90, 8192 -> 180
int dutyAGrados(int duty) {
  return map(duty, DUTY_MIN, DUTY_MAX, 0, 180);
}

void imprimirEstado() {
  for (int i = 0; i < 4; i++) {
    Serial.printf("%s: %3d grados, duty %4d, %4d us | ", NOMBRE_SERVO[i], dutyAGrados(posicion[i]),
                  posicion[i], dutyAMicrosegundos(posicion[i]));
  }
  Serial.println();
}

// Lleva los 4 servos de su posicion actual a la posicion objetivo, todos a la
// vez y de a PASO_RAMPA cuentas, como los for de Test_Servos. Los que ya estan
// en su objetivo no se tocan.
void moverHacia(int objetivo[4]) {
  bool todosLlegaron = false;
  while (!todosLlegaron) {
    todosLlegaron = true;
    for (int i = 0; i < 4; i++) {
      if (posicion[i] < objetivo[i]) {
        posicion[i] = min(posicion[i] + PASO_RAMPA, objetivo[i]);
        moverServo(i, posicion[i]);
        todosLlegaron = false;
      } else if (posicion[i] > objetivo[i]) {
        posicion[i] = max(posicion[i] - PASO_RAMPA, objetivo[i]);
        moverServo(i, posicion[i]);
        todosLlegaron = false;
      }
    }
    if (!todosLlegaron) {
      delay(ESPERA_RAMPA_MS);
    }
  }
}

// Mueve un solo servo. cambio en cuentas: positivo hacia 180, negativo hacia 0.
void moverUnServo(int i, int cambio) {
  int objetivo[4];
  for (int j = 0; j < 4; j++) {
    objetivo[j] = posicion[j];
  }
  objetivo[i] = constrain(posicion[i] + cambio, (int)DUTY_MIN, (int)DUTY_MAX);

  if (objetivo[i] == posicion[i]) {
    Serial.printf(">> %s ya esta en el tope (%d grados)\n", NOMBRE_SERVO[i], dutyAGrados(posicion[i]));
    return;
  }
  Serial.printf(">> %s a %d grados\n", NOMBRE_SERVO[i], dutyAGrados(objetivo[i]));
  moverHacia(objetivo);
  imprimirEstado();
}

void moverLosCuatro(int cambio) {
  int objetivo[4];
  for (int i = 0; i < 4; i++) {
    objetivo[i] = constrain(posicion[i] + cambio, (int)DUTY_MIN, (int)DUTY_MAX);
  }
  Serial.println(">> los 4 servos");
  moverHacia(objetivo);
  imprimirEstado();
}

void centrarLosCuatro() {
  int objetivo[4] = {DUTY_CENTER, DUTY_CENTER, DUTY_CENTER, DUTY_CENTER};
  Serial.println(">> centrando los 4 servos (90 grados)");
  moverHacia(objetivo);
  imprimirEstado();
}

void ayuda() {
  Serial.println();
  Serial.println("Servo     pin   hacia 180  hacia 0");
  for (int i = 0; i < 4; i++) {
    Serial.printf("%-8s  IO%-2d      %c         %c\n", NOMBRE_SERVO[i], SERVO_PINS[i],
                  TECLA_HACIA_180[i], TECLA_HACIA_0[i]);
  }
  Serial.println("t / g: los 4 hacia 180 / hacia 0   c: centra los 4   h: esta ayuda");
  Serial.printf("Cada tecla mueve %d cuentas (10 grados), de a %d cuentas cada %d ms. PWM %lu Hz, %u bits.\n\n",
                PASO_TECLA, PASO_RAMPA, ESPERA_RAMPA_MS, (unsigned long)PWM_FREQ, PWM_RES);
}

void procesarTecla(char tecla) {
  for (int i = 0; i < 4; i++) {
    if (tecla == TECLA_HACIA_180[i]) {
      moverUnServo(i, +PASO_TECLA);
      return;
    }
    if (tecla == TECLA_HACIA_0[i]) {
      moverUnServo(i, -PASO_TECLA);
      return;
    }
  }
  if (tecla == 't') {
    moverLosCuatro(+PASO_TECLA);
  } else if (tecla == 'g') {
    moverLosCuatro(-PASO_TECLA);
  } else if (tecla == 'c') {
    centrarLosCuatro();
  } else if (tecla == 'h' || tecla == '?') {
    ayuda();
  } else {
    Serial.printf(">> tecla '%c' sin uso (h = ayuda)\n", tecla);
  }
}

// =====================================================================
// SETUP Y LOOP
// =====================================================================
void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n==========================================");
    Serial.println("   SERVOS POR TECLADO - ERC ROVER          ");
    Serial.println("==========================================");
    // 1 = encendido normal, 9 = brownout (cayo la alimentacion)
    Serial.printf("Causa del ultimo reinicio: %d\n", (int)esp_reset_reason());

    // Inicialización del periférico LEDC en los 4 pines (igual que Test_Servos)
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
    ayuda();
    imprimirEstado();
}

void loop() {
  // Se leen las teclas una por una. Enter manda '\r' y '\n', que se ignoran.
  while (Serial.available() > 0) {
    char tecla = Serial.read();
    if (tecla == '\r' || tecla == '\n') {
      continue;
    }
    procesarTecla(tolower(tecla));
  }
}
