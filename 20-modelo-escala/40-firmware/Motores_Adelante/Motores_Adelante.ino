// Motores_Adelante.ino
// Mueve los 4 motores hacia adelante con PWM fijo. No mide nada.
// Hardware: placa del modelo + 4 BTS7960 con motores. Núcleo Arduino-ESP32 3.x.
// Pasa: las 4 ruedas giran. Si alguna gira para atrás, invertir sus dos pines R/L abajo.
// Pines: ver mapa-gpio.md. Para parar: RESET o E-Stop.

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

const int FRECUENCIA_HZ = 20000;   // 20 kHz: inaudible
const int RESOLUCION_BITS = 10;    // duty de 0 a 1023
const int DUTY = 307;              // 30 % de 1023: bajo a propósito para la primera prueba

void setup() {
  Serial.begin(115200);

  ledcAttach(PIN_R_PWM_1, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_1, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_2, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_2, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_3, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_3, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_R_PWM_4, FRECUENCIA_HZ, RESOLUCION_BITS);
  ledcAttach(PIN_L_PWM_4, FRECUENCIA_HZ, RESOLUCION_BITS);

  delay(3000);   // tiempo para alejar las manos

  // Lado derecho (ruedas 1 y 4): adelante por R_PWM, L_PWM en 0.
  ledcWrite(PIN_R_PWM_1, DUTY);
  ledcWrite(PIN_L_PWM_1, 0);
  ledcWrite(PIN_R_PWM_4, DUTY);
  ledcWrite(PIN_L_PWM_4, 0);

  // Lado izquierdo (ruedas 2 y 3): giran al revés que el derecho, adelante por L_PWM.
  ledcWrite(PIN_R_PWM_2, 0);
  ledcWrite(PIN_L_PWM_2, DUTY);
  ledcWrite(PIN_R_PWM_3, 0);
  ledcWrite(PIN_L_PWM_3, DUTY);

  Serial.println("Motores: adelante");
}

void loop() {
}
