/*
  Rover_Ensayos_Lazo.ino - Rover_Ensayos + lazo cerrado de velocidad por rueda
  ==============================================================================

  Version del 22-dic-2026. Es una COPIA de Rover_Ensayos (version del 17-dic),
  que queda como estaba. Lo nuevo es el punto 13. Con el lazo apagado, el rover
  se maneja igual que con Rover_Ensayos.

  13. LAZO DE VELOCIDAD (boton "LAZO DE VELOCIDAD" en la pagina)
     Sin lazo, el deslizador elige el PWM: con el mismo PWM, una rueda con mas
     carga o un motor distinto gira a otra velocidad. Con el lazo, el
     deslizador elige las RPM (1 % = 1 rpm) y cada rueda ajusta sola su PWM
     hasta girar a esas rpm. Cada 50 ms, para cada rueda:
       error = rpm pedidas - rpm medidas con el encoder
       duty  = base + Kp * error + correccion acumulada
         base: el PWM que haria falta sin carga (regla de tres con RPM_SIN_CARGA).
         Kp * error: reacciona enseguida al error de ahora.
         correccion acumulada (integral): suma el error en el tiempo. Es la que
         termina de llevar el error a 0 cuando hay carga o la bateria baja.
     - Al prender el ESP32 el lazo arranca APAGADO. Se puede prender y apagar
       tambien andando: el PWM sigue desde donde estaba.
     - No se puede prender ni apagar durante la rampa lenta.
     - Queda EN PAUSA (manda el PWM, como siempre) en dos casos:
         rampa lenta de duty (ver punto 11). En la rampa de rpm sigue trabajando.
         4WS: en curva las ruedas de adentro y de afuera tienen que girar a
         distinta velocidad; con las mismas rpm se pelearian entre si.
     - Protecciones: frena, apaga el lazo y avisa en la pagina si
         una rueda gira al reves de lo pedido (signo de encoder equivocado), o
         una rueda no gira con mucho PWM (trabada, o encoder desconectado).
     - NO mantiene el rumbo del rover: solo iguala la velocidad de las ruedas.
     - Kp y Ki se cambian desde la pagina (tarjeta "AJUSTE DEL PI"), tambien
       andando. Quedan en la RAM: al apagar o reiniciar vuelven a KP_INICIAL y
       KI_INICIAL. Cuando se encuentren buenos valores, copiarlos ahi.
     - KP_INICIAL, KI_INICIAL y RPM_SIN_CARGA son valores de partida, sin medir
       en el rover. Se ajustan con el CSV: columnas consignaN contra rpmN.

  14. COLUMNAS CALCULADAS DEL CSV (se calculan al bajarlo, no ocupan RAM)
     Imotor_A: SUMA de las corrientes de los motores que andan = I_A / D.
       El sensor esta del lado de la bateria, que solo entrega corriente la
       fraccion D de cada periodo del PWM. Por eso se divide.
     estado_Imotor: que D se uso.
       D_IGUAL:    todas las ruedas que andan tienen el mismo duty. Cuenta exacta.
       D_PROMEDIO: los duty difieren (lo normal con el lazo) y se uso el
                   promedio. Es exacto solo si los motores llevan la misma
                   corriente; si no, es una aproximacion.
       D_BAJO:     D menor a 15 %. Imotor_A queda vacia: al dividir por un
                   numero tan chico, el error del sensor se agranda demasiado.
       PARADO:     ningun motor con PWM. Imotor_A queda vacia.
     v_ms: velocidad de las RUEDAS, en m/s (promedio de las 4, o la elegida en
       el selector). Si patinan, NO es la velocidad del rover.
     dist_m: metros rodados desde la primera fila, con las mismas ruedas.
       Signo de las dos: el de los encoders, positivo = adelante. En el giro
       sobre el eje dan ~0, porque adelante y atras se compensan.

  SIGNO DE LAS RPM Y LAS CUENTAS (cambia respecto de Rover_Ensayos)
     Positivo = la rueda empuja al rover hacia ADELANTE (con rumbo 0). El
     encoder de M1 cuenta al reves y se invierte en SIGNO_ENCODER. En
     Rover_Ensayos el signo no estaba corregido: ojo al comparar CSV viejos.
     El duty (D1..D4) sigue con su signo de siempre: positivo = R_PWM.

  ==============================================================================
  Lo que sigue viene de Rover_Ensayos: Rover_Swerve_Circular + lo que hace falta
  para los ensayos de traccion (encoders, inclinacion, registro y rampa lenta)
  ==============================================================================

  Version del 11-dic-2026. Es una COPIA de Rover_Swerve_Circular (version del
  10-dic), que queda como estaba. Todo lo de las secciones 1 a 7 funciona igual.
  Lo nuevo esta en las secciones 8 a 11 y en la tarjeta "ENSAYO" de la pagina.
  Plan de ensayos: Claude outputs/Ensayos_Traccion_Modelo_ERC_rev3.pdf

  Cambios del 17-dic-2026, traidos de Rover_Swerve_Circular:
    - Compensacion del juego del servo al volver a rumbo 0 desde la izquierda
      (ver punto 12).
    - Deslizador de velocidad con ajuste fino: de 1 a 25 % va de a 1 %, y de
      ahi a 100 % de a 5 % (ver punto 7). La rampa lenta no lo usa.

  8. ENCODERS (PCNT)
     Configuracion tomada de Motores_Teclado.ino, que anda bien. El PCNT es un
     contador por hardware del ESP32: cuenta los flancos del encoder solo, sin
     que el programa tenga que mirar cada pulso. Cada 10 ms el loop() lee cuanto
     avanzo el contador y lo suma a un acumulado (el contador del PCNT es de 16
     bits y da la vuelta cada ~2,8 s a velocidad maxima; el acumulado no).
     5760 cuentas = 1 vuelta de rueda (64 x 90). Cada 100 ms se calculan las rpm.
     Signo: cuenta positiva = rueda girando hacia adelante (ver "SIGNO DE LAS
     RPM Y LAS CUENTAS"). Si una rueda cuenta al reves, SIGNO_ENCODER.

  9. INCLINACION (MPU6050, solo el acelerometro)
     Quieto, el acelerometro mide la gravedad. El angulo entre la gravedad de
     ahora y la de referencia (boton "CERO INCLINACION", con el rover en el
     piso plano) es cuanto se inclino el rover, sin importar como este montado
     el MPU. Promedio de 10 lecturas cada 100 ms. Con el rover acelerando o
     vibrando el valor no sirve: se lee con el rover quieto o casi.

  10. REGISTRO (para bajar a la compu)
     Con "EMPEZAR REGISTRO" se guarda en la memoria RAM una fila cada 40 ms
     (25 por segundo), hasta 1500 filas = 60 s. Cada fila: tiempo, duty de cada
     rueda, cuentas de cada encoder, corriente, bateria, inclinacion y marca.
     "BAJAR CSV" (con los motores parados) descarga corrida_N.csv: separador
     coma y punto decimal. El rpm de cada rueda se calcula al bajarlo.
     La RAM se borra al apagar: bajar el CSV antes de apagar.

  11. RAMPA LENTA
     Sube sola, de 0 hasta el OBJETIVO FINAL que se escribe en la pagina (1 a
     100), con el rumbo elegido y "hacia el rumbo". Al llegar se queda ahi hasta
     apretar PARAR. Arranca el registro si no estaba (se llena a los 60 s).
     El boton del lazo elige que es lo que sube:
       LAZO APAGADO (o con 4WS): sube el DUTY. Objetivo en % de PWM.
         1 cuenta cada 200 ms = 1,96 %/s: a 100 % en ~51 s, a 50 % en ~25 s.
         Es la del tiro en barra, con el rover ANCLADO.
       LAZO PRENDIDO: suben las RPM. Objetivo en rpm.
         1 rpm cada 500 ms: a 100 rpm en 50 s, a 50 rpm en 25 s.
         Es para el rover LIBRE. NO usarla para el tiro en barra: con la rueda
         clavada el lazo sube el PWM rapido, no parejo, y la proteccion de
         rueda trabada corta.
     Patinamiento, en los dos modos: solo se MARCA en el registro. La rampa NO
     frena, sigue subiendo hasta el objetivo.
       - Cuando la PRIMERA rueda pasa de RPM_PATINA: marca 1.
       - Cuando TODAS las que andan pasan de RPM_PATINA a la vez: marca 2.
       Cada marca se pone una sola vez por rampa. El codigo mide giro, no
       deslizamiento: con el rover ANCLADO, girar es patinar; con el rover LIBRE
       las marcas solo dicen que las ruedas empezaron a girar.
     OJO: con el rover anclado las ruedas quedan patinando (o los motores
     trabados, con corriente alta) hasta apretar PARAR.
     Selector "RUEDAS": todas o una sola (para el Ensayo A' y pruebas de una
     rueda). Se aplica a la traccion, al giro y a la rampa.

  Version del 10-dic-2026 (Rover_Swerve_Circular). Cambios respecto de la anterior:
    - Nueva calibracion (hoja del 10-dic): la rueda recta adelante esta en 90
      grados de tabla. Se corrigio el choque de los motores con el chasis.
    - Las ruedas se pueden girar con el rover andando.
    - Alineacion: un desplazamiento en grados por servo, ajustable desde la
      pagina y guardado en la memoria permanente.
    - Modo 4WS: las ruedas de atras giran al reves que las de adelante.
    - Vbat con correccion de -0,33 V.

  1. SELECTOR CIRCULAR DE RUMBO
     En la pagina hay un circulo con una perilla. El rumbo se mide en grados,
     en sentido horario desde el frente: 0 = adelante, 90 = derecha,
     180 = atras, 270 = izquierda. La perilla va de a 5 grados.
     Como se calcula cada rueda: ver "DE RUMBO A ANGULO Y POLARIDAD".

  2. GIRAR EN MARCHA
     El rumbo se divide en dos mitades:
       - mitad delantera: de 270 a 90 pasando por 0 (incluye 90 y 270)
       - mitad trasera:   de 90 a 270 pasando por 180 (sin 90 ni 270)
     Si el rumbo nuevo queda en la misma mitad, los servos van de a poco hasta
     su angulo y los motores siguen andando. Si cambia de mitad (cruza la
     costura de derecha-izquierda, o pasa de ir adelante a ir atras), los
     motores frenan y la traccion queda bloqueada hasta que las ruedas llegan.
     Mientras se arrastra la perilla con la traccion apretada, la pagina manda
     el rumbo cada 200 ms, no solo al soltarla.
     OJO: sin 4WS las 4 ruedas quedan paralelas. Cambiar el rumbo en marcha
     cambia hacia donde avanza el rover, pero el rover NO gira sobre si mismo
     (sigue mirando para el mismo lado). Para doblar de verdad: modo 4WS.

  3. MODO 4WS (boton en la pagina)
     Las de adelante giran un angulo d y las de atras -d. Asi el rover dobla
     con la mitad del radio que girando solo las de adelante.
     Con 4WS el circulo pasa a ser el angulo de direccion, limitado a 45 grados
     de cada lado del frente. "AL REVES" sirve para retroceder.
     Las 4 ruedas reciben el mismo PWM: en curva las de adentro patinan un poco.
     Prender o apagar el 4WS frena los motores.
     Con 4WS no se puede usar el giro sobre el eje.

  4. GIRO SOBRE SU PROPIO EJE
     Solo con rumbo 90 o 270 (ruedas de costado) y sin 4WS. Dos botones que se
     mantienen apretados. Las ruedas de adelante empujan para un lado y las de
     atras para el otro. Las ruedas arrastran un poco de costado.

  5. ALINEACION (desplazamiento por servo)
     No todas las ruedas quedan rectas con el mismo angulo. En la pagina, cada
     rueda tiene botones -1 y +1 grado. El desplazamiento se suma al angulo de
     la tabla ANTES de espejar el servo, asi "+" gira para el mismo lado en las
     4 ruedas. Limite +-20 grados. Se guarda en la memoria permanente.
     Como alinear: rumbo 0, una regla o un hilo a lo largo del chasis, y
     ajustar cada rueda hasta que quede paralela.
     Ojo: en los extremos (rumbo 90 o 270) el angulo con desplazamiento puede
     pasar de 180 o bajar de 0; ahi se recorta y esa rueda queda unos grados corta.

  6. CORRIENTE DE TRACCION Y TENSION DE BATERIA (ADS1115)
     - Al arrancar, con los motores parados, toma 10 lecturas de AIN0 (sensor
       TMCS1126) y las promedia: la TARA, el cero real del sensor.
     - Cada 500 ms lee AIN0 (corriente) y AIN1 (bateria). Las muestra en la
       pagina y, mientras algun motor anda, tambien en el monitor serie.
     - Vbat = AIN1 * 5,545 - 0,33 V (correccion medida contra el multimetro).
     - Cada lectura frena el loop() unos 20 ms: no se nota.
     - La tara se puede rehacer con el boton de la pagina, con motores parados.
     Sensor y cuentas: 20-modelo-escala/20-electronica/sensado-corriente.md.

  LA COSTURA (limitacion del servo, no del codigo)
    El servo recorre 180 grados: alcanzan justo para todas las orientaciones de
    la rueda una sola vez. Con la calibracion nueva, el salto queda en el eje
    DERECHA-IZQUIERDA: pasar de rumbo 85 a 95 lleva al servo de 175 a 5 grados
    (~6 s). En el circulo esta marcado en rojo. Ir de adelante a atras ya no
    mueve los servos: solo invierte los motores.

  7. ARRANQUE Y FRENADO DE LOS MOTORES
     - Al apretar un boton, la velocidad sube de a poco: 0 a 100 % en 1,28 s.
     - Al soltarlo, baja mas rapido: 100 % a 0 en 0,51 s.
     - Al invertir el sentido, primero frena hasta 0 y despues arranca.
     - STOP es freno de emergencia: motores a 0 de golpe, sin rampa.
     Valores en MOTOR_PASO_ARRANQUE y MOTOR_PASO_FRENADO.
     - Velocidad: el deslizador de la pagina va de 1 a 25 % de a 1 % (ajuste
       fino para andar despacio) y de 30 a 100 % de a 5 %. Vale para la
       traccion y para el giro. 1 % = 2 cuentas de duty (1 * 255 / 100):
       por debajo de cierto valor el motor no vence el rozamiento y no gira.

  12. COMPENSACION DEL JUEGO AL VOLVER A RUMBO 0 (igual que Rover_Swerve_Circular)
     Lo que se vio (17-dic): con el mismo pulso, la rueda no queda en el mismo
     lugar segun de que lado llegue. Volviendo de un rumbo de la derecha (el
     servo baja hacia 90) queda recta; volviendo de uno de la izquierda (el
     servo sube hacia 90) queda corta, un poco hacia la izquierda.
     Por que: el servo deja de corregir apenas el error es mas chico que su
     banda muerta, y los engranajes y el acople tienen juego. Entonces frena
     un poco antes del destino, del lado del que viene. Es histeresis: depende
     del ultimo sentido de llegada, no del pulso.
     Que hace el codigo: si una rueda va a rumbo 0 y su servo tiene que SUBIR
     para llegar, el destino se corre COMPENSACION_LLEGADA_GRADOS (1 grado del
     servo) en el mismo sentido en que viene. Si llega bajando, no se toca.
     Solo en rumbo 0. Se decide una vez, cuando cambia el rumbo de la rueda, y
     se mantiene aunque se reenvie el mismo rumbo o se toque la alineacion.
     Ojo al alinear: hacerlo llegando a rumbo 0 desde la derecha (rumbo 45 y
     despues 0). Si no, el desplazamiento guardado incluye la compensacion.
     En la pagina, una rueda compensada muestra "tabla 91" en vez de 90.

  MEMORIA PERMANENTE (Preferences)
    El ESP32 guarda datos que sobreviven al apagado en una parte de su flash
    (NVS). La libreria Preferences, que viene con el nucleo, la usa como una
    EEPROM: se guarda un numero con un nombre ("duty1") y se lee con el mismo.
    - Se guarda el duty de cada servo (lo que realmente se le mando) cada vez
      que se escribe, y el desplazamiento de alineacion de cada servo.
    - Si se corta la luz mientras se guarda, la NVS conserva el valor anterior.
    - Subir un sketch nuevo NO borra la memoria (salvo "Erase All Flash").
    - Si un servo no tiene posicion guardada, va a 90 grados de a uno.
    - Si alguien gira una rueda a mano con el rover apagado, al prender ese
      servo vuelve de golpe a la posicion guardada.
    - El rumbo y el modo 4WS NO se guardan: al prender hay que elegir un rumbo.

  COMO SE MUEVEN LOS SERVOS (y por que asi)
    Cada 100 ms, desde el loop(), cada servo avanza 100 cuentas (2,75 grados)
    hacia su objetivo: 27,5 grados por segundo. La frecuencia queda en 50 Hz.
    Por que de a poco: un servo que recibe un angulo lejano va a velocidad
    maxima y consume cerca de su corriente de bloqueo. Los 4 juntos hacen
    saltar el PTC F2 (ver V13).
    Por que cada 100 ms y no mas seguido: en el ESP32, ledcWrite() espera a que
    termine de aplicarse el valor anterior (hasta 40 ms a 50 Hz). Si se escribe
    el mismo servo antes, la logica del PWM se traba. Lo advierte el fabricante
    en hal/esp32/ledc_ll.h. Por eso TODO movimiento de servo (rumbo, 4WS,
    alineacion) pasa por pasoServos(), que escribe como mucho cada 100 ms.
    Como la rampa corre en el loop() y no bloquea, mientras las ruedas giran
    se sigue atendiendo la pagina: STOP y el watchdog andan siempre.

  HARDWARE
    Placa del modelo a escala con ESP32 DevKit de 38 pines, 4 servos MG996R,
    4 BTS7960 con sus motores y el ADS1115 en el bus I2C.
    Pines: 20-modelo-escala/40-firmware/mapa-gpio.md (fuente unica).
    Numeracion: M1 = adelante derecha (FR), M2 = adelante izquierda (FL),
                M3 = atras izquierda (RL),  M4 = atras derecha (RR).
    El servo N y el motor N son de la misma rueda.

  NUCLEO
    Arduino-ESP32 3.x (usa ledcAttach con el pin). WiFi, WebServer, Wire y
    Preferences vienen con el nucleo.

  QUE SE ESPERA VER EN EL MONITOR SERIE (115200)
    - La causa del ultimo reinicio y la tabla de calibracion.
    - "Memoria permanente: OK" y el desplazamiento de alineacion de cada servo.
    - Pines, frecuencias y OK / FALLA de cada servo, motor, del ADS1115 y del WiFi.
    - La tara: "cero medido = 1.6xxx V".
    - Al cambiar el rumbo: una linea con el angulo de tabla de cada rueda y si
      giro en marcha o freno.
    - Con motores andando, cada 500 ms: I = x.xxx A y Vbat = xx.xx V, las rpm
      de cada rueda y la inclinacion.
    - "Encoder 1 (FR) IO36/IO39: OK" para los 4 y "MPU6050 en 0x68: OK".
    - En la rampa: "PRIMERA RUEDA PATINA" y "TODAS PATINAN" con el duty y la
      corriente de ese momento.

  COMO SE SABE SI PASA EL LAZO (primero con las ruedas en el aire)
    - Lazo prendido, 30 %: las 4 ruedas llegan a 30 rpm (+-2) en ~2 s.
    - Al frenar un poco una rueda con la mano, su "motor %" sube y las rpm vuelven.
    - Al prender o apagar el lazo andando, no hay tirones.

  COMO SE SABE SI PASA (lo nuevo de Rover_Ensayos)
    - Girando una rueda a mano 10 vueltas, sus cuentas cambian 57600 +-20.
    - Con rumbo 0 y "HACIA EL RUMBO", las cuentas de las 4 ruedas crecen.
    - Con el rover en el piso, "CERO INCLINACION" deja 0,0 grados; apoyado en
      una cuna de angulo conocido, la inclinacion coincide con el inclinometro.
    - Un registro de 10 s baja como CSV de ~250 filas.

  COMO SE SABE SI PASA
    - Todas las inicializaciones dicen OK y en el navegador aparece "Conectado".
    - Rumbo 0: las 4 ruedas rectas (con la alineacion hecha) y "HACIA EL RUMBO"
      lleva al rover hacia adelante.
    - Con la traccion apretada, mover la perilla entre 300 y 60 grados: las
      ruedas giran sin que frenen los motores.
    - Cruzar 90 o 270, o pasar de adelante a atras: los motores frenan y la
      pagina avisa "FRENADO".
    - 4WS con direccion +20: las de adelante a 110, las de atras a 70, y el
      rover dobla a la derecha avanzando.
    - Con rumbo 90 o 270 y sin 4WS, GIRO ANTIHORARIO gira antihorario visto
      desde arriba, y GIRO HORARIO al reves.
    - Si se cierra la pestana con los motores andando, frenan solos en 1,5 s.
    - Rumbo 315 y despues 0: el monitor dice "+1 por juego" en las 4 ruedas, la
      pagina muestra tabla 91 y las ruedas quedan rectas. Rumbo 45 y despues 0:
      sin compensacion, tabla 90, rectas.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>   // memoria permanente (NVS), viene con el nucleo
#include <esp_wifi.h>      // para fijar el ancho de canal del AP (esp_wifi_set_bandwidth)
#include <Wire.h>          // I2C para el ADS1115 y el MPU6050, viene con el nucleo
#include "driver/pulse_cnt.h"   // PCNT (contador de pulsos de los encoders), viene con el nucleo

// ============================================================================
// INTERRUPTORES: poner en 0 para apagar una parte entera si algo falla.
// Con una parte apagada no se manda nada a ese hardware, pero la pagina y el
// monitor serie funcionan igual. Asi se prueba la pagina sin mover nada.
// ============================================================================
#define USAR_SERVOS   1
#define USAR_MOTORES  1
#define USAR_ENCODERS 1   // 0: rpm y cuentas quedan en 0, la rampa no marca el patinamiento
#define USAR_MPU      1   // 0: la inclinacion queda en 0
#define USAR_REGISTRO 1   // 0: no se guarda nada en RAM
#define USAR_LAZO_VELOCIDAD 1   // 0: el boton del lazo no hace nada, siempre manda el PWM

// ============================================================================
// TABLA DE CALIBRACION  <-- LO QUE SE EDITA DESPUES DE CADA CALIBRACION
// ============================================================================
// Sale de la hoja de la calibracion manual del 10-dic-2026 (despues de
// corregir el choque de los motores con el chasis). Las ruedas 3 y 4 copian
// a la 2 y a la 1.
//
// Polaridad del motor, como esta escrita en la hoja:
//   ADELANTE = PWM por R_PWM.   ATRAS = PWM por L_PWM.
// Si una rueda gira al reves de lo esperado, se cambia su ADELANTE/ATRAS aca.
const int ADELANTE = +1;
const int ATRAS    = -1;

// Las 8 direcciones calibradas: sentido horario desde el frente, de a 45
// grados. Fila = rumbo / 45.
const int CANTIDAD_FLECHAS = 8;

const char* NOMBRE_FLECHA[CANTIDAD_FLECHAS] = {
  "ARRIBA", "ARRIBA-DERECHA", "DERECHA", "ABAJO-DERECHA",
  "ABAJO", "ABAJO-IZQUIERDA", "IZQUIERDA", "ARRIBA-IZQUIERDA"
};

// Angulo de cada servo, en grados de tabla (0 a 180), para cada direccion.
const int ANGULO_SERVO_GRADOS[CANTIDAD_FLECHAS][4] = {
  //  M1    M2    M3    M4
  {   90,   90,   90,   90 },   // rumbo   0  ARRIBA
  {  135,  135,  135,  135 },   // rumbo  45  ARRIBA-DERECHA
  {  180,  180,  180,  180 },   // rumbo  90  DERECHA
  {   45,   45,   45,   45 },   // rumbo 135  ABAJO-DERECHA
  {   90,   90,   90,   90 },   // rumbo 180  ABAJO
  {  135,  135,  135,  135 },   // rumbo 225  ABAJO-IZQUIERDA
  {    0,    0,    0,    0 },   // rumbo 270  IZQUIERDA
  {   45,   45,   45,   45 },   // rumbo 315  ARRIBA-IZQUIERDA
};

// Sentido de giro de cada motor para cada direccion, con "HACIA EL RUMBO".
// "AL REVES" usa exactamente lo contrario.
const int POLARIDAD_MOTOR[CANTIDAD_FLECHAS][4] = {
  //   M1        M2        M3        M4
  { ADELANTE, ATRAS,    ATRAS,    ADELANTE },   // rumbo   0
  { ADELANTE, ATRAS,    ATRAS,    ADELANTE },   // rumbo  45
  { ADELANTE, ATRAS,    ATRAS,    ADELANTE },   // rumbo  90
  { ATRAS,    ADELANTE, ADELANTE, ATRAS    },   // rumbo 135
  { ATRAS,    ADELANTE, ADELANTE, ATRAS    },   // rumbo 180
  { ATRAS,    ADELANTE, ADELANTE, ATRAS    },   // rumbo 225
  { ADELANTE, ATRAS,    ATRAS,    ADELANTE },   // rumbo 270
  { ADELANTE, ATRAS,    ATRAS,    ADELANTE },   // rumbo 315
};

const int GIRO_ANTIHORARIO = +1;
const int GIRO_HORARIO     = -1;

// 4WS: angulo de direccion maximo, en grados de cada lado del frente.
const int DIRECCION_4WS_MAX_GRADOS = 45;

// Alineacion: desplazamiento maximo por servo, en grados de tabla.
const int DESPLAZAMIENTO_MAX_GRADOS = 20;

// ============================================================================
// WIFI
// ============================================================================
const char* AP_SSID = "ERC-Rover";
const char* AP_PASS = "rover1234";   // minimo 8 caracteres, si no softAP() falla

// Canal del AP. Si no se indica, softAP() usa el canal 1, el mas saturado en
// un evento. El 13 suele estar mas libre. Si el celular no ve la red, probar
// el 11. Antes de elegir, mirar con una app tipo WiFi Analyzer cual esta libre.
const int AP_CANAL = 13;

// Potencia maxima de transmision (19,5 dBm). Tira picos de ~300 mA del riel
// del ESP32: si se reinicia solo y el monitor dice BROWNOUT, bajar a
// WIFI_POWER_15dBm o mejorar la alimentacion y el desacople del ESP32.
const wifi_power_t AP_POTENCIA = WIFI_POWER_19_5dBm;

// ============================================================================
// SERVOS (direccion). Base validada: Test_Servos.ino
// ============================================================================
// Servo1 (FR) via U4, Servo2 (FL), Servo3 (RL) via U5, Servo4 (RR). Ver mapa-gpio.md
const int SERVO_PIN[4] = {0, 2, 15, 12};

const int SERVO_FRECUENCIA_HZ = 50;   // periodo de 20 ms, el estandar de servos RC
const int SERVO_RESOLUCION    = 16;   // bits: el duty va de 0 a 65535

// Ancho de pulso -> cuentas: pulso / 20 ms * 65536
const int DUTY_MIN    = 1638;   // 0,5 ms / 20 ms * 65536 = 1638  ->   0 grados
const int DUTY_CENTRO = 4915;   // 1,5 ms / 20 ms * 65536 = 4915  ->  90 grados
const int DUTY_MAX    = 8192;   // 2,5 ms / 20 ms * 65536 = 8192  -> 180 grados

// Espejado de cada servo: con true, el angulo de la tabla se espeja antes de
// mandarlo al servo (angulo del servo = 180 - angulo de la tabla).
// 06-dic-2026: true en los 4 (servos montados al reves).
// 10-dic-2026: false en los 4. La hoja del 10-dic esta en angulos del servo:
// con true, rumbo 45 (adelante-derecha) dejaba las ruedas apuntando
// adelante-izquierda. Rumbo 0 no lo mostraba porque 90 espejado sigue siendo 90.
const bool SERVO_AL_REVES[4] = {false, false, false, false};   // M1, M2, M3, M4

// Rampa de servos: 100 cuentas cada 100 ms.
// 1 grado = (8192 - 1638) / 180 = 36,4 cuentas -> 100 cuentas = 2,75 grados.
// 2,75 grados cada 100 ms = 27,5 grados por segundo.
// Para que vayan mas rapido, subir SERVO_PASO. PERIODO_SERVOS_MS NO se baja
// de 100 ms (ver encabezado: mas seguido traba el PWM).
const int SERVO_PASO                  = 100;   // cuentas por paso
const unsigned long PERIODO_SERVOS_MS = 100;   // ms entre pasos (5 periodos de 20 ms)

// Al arrancar, cada servo recibe su posicion guardada, de a uno y con 300 ms
// entre servos (si alguno no tiene posicion guardada va a 90 a velocidad maxima).
const int SERVO_ESPERA_ARRANQUE_MS = 300;

// Compensacion del juego al llegar a rumbo 0 con el servo subiendo (ver punto 12
// del encabezado). En grados del servo: 1 grado = 36,4 cuentas de duty.
// Si con 1 grado la rueda sigue corta, subir a 2; si se pasa a la derecha, 0 la apaga.
const int COMPENSACION_LLEGADA_GRADOS = 1;

// Memoria permanente: nombre del espacio y nombre de cada dato (maximo 15 letras).
const char* ESPACIO_MEMORIA     = "rover";
const char* CLAVE_SERVO[4]      = {"duty1", "duty2", "duty3", "duty4"};   // posicion, M1 .. M4
const char* CLAVE_ALINEACION[4] = {"ofs1", "ofs2", "ofs3", "ofs4"};       // desplazamiento, M1 .. M4
const int   SIN_DATO_GUARDADO   = -1;

// ============================================================================
// MOTORES (traccion, BTS7960). Base validada: Test_Motors.ino
// ============================================================================
// Driver 1 (FR), 2 (FL), 3 (RL), 4 (RR). R_PWM_4 sale por U1. Ver mapa-gpio.md
const int R_PWM_PIN[4] = {25, 27, 13, 5};    // R_PWM_1 .. R_PWM_4
const int L_PWM_PIN[4] = {26, 14, 4, 23};    // L_PWM_1 .. L_PWM_4

const int MOTOR_FRECUENCIA_HZ = 5000;   // 5 kHz
const int MOTOR_RESOLUCION    = 8;      // bits: el duty va de 0 a 255
const int MOTOR_DUTY_MAX      = 255;

// Rampas de motores, en cuentas de duty por paso de 10 ms. Dos rampas distintas:
//   Arrancar (alejarse de 0): suave, para no forzar ejes y engranajes.
//     2 cuentas cada 10 ms -> de 0 a 100 %: 255 / 2 = 128 pasos * 10 ms = 1,28 s
//                             de 0 a  40 %: 102 / 2 =  51 pasos * 10 ms = 0,51 s
//   Frenar (acercarse a 0): mas corta, para que el rover pare enseguida al soltar.
//     5 cuentas cada 10 ms -> de 100 % a 0: 255 / 5 = 51 pasos * 10 ms = 0,51 s
//                             de  40 % a 0: 102 / 5 = 21 pasos * 10 ms = 0,21 s
// Para un arranque mas suave, bajar MOTOR_PASO_ARRANQUE (1 = 2,55 s a 100 %).
// El boton STOP no usa rampa: es freno de emergencia (ver frenoDeEmergencia()).
const int MOTOR_PASO_ARRANQUE = 2;   // cuentas por paso al acelerar
const int MOTOR_PASO_FRENADO  = 5;   // cuentas por paso al frenar

const char* NOMBRE_RUEDA[4] = {"FR", "FL", "RL", "RR"};

// ============================================================================
// MEDICION: corriente de traccion y bateria por el ADS1115.
// Base: leer-corriente-vbat-ads1115.ino
// ============================================================================
// I2C (ver mapa-gpio.md)
const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int DIRECCION_ADS = 0x48;

// Rango ±4,096 V con 16 bits: cada cuenta vale 4,096 / 32768 = 0,125 mV.
const float VOLTIOS_POR_CUENTA = 4.096 / 32768.0;

// Sensor TMCS1126B4: sin corriente da 1,65 V (teorico) y cambia 100 mV por cada ampere.
const float CERO_TEORICO_V = 1.65;
const float SENSIBILIDAD_V_POR_A = 0.100;

// Divisor de bateria 10 k / 2,2 k: se multiplica por 12,2 / 2,2 = 5,545.
const float FACTOR_DIVISOR = 12.2 / 2.2;

// Correccion de Vbat contra el multimetro: se resta al valor calculado.
// Si a otra tension de bateria el error cambia, el problema es el factor del
// divisor (tolerancia de las resistencias), no un desplazamiento fijo.
const float VBAT_DESPLAZAMIENTO_V = 0.33;

// Tara: 10 lecturas, una cada 100 ms (~1 s en total), con los motores parados.
const int MUESTRAS_TARA = 10;
const int PERIODO_TARA_MS = 100;

const unsigned long PERIODO_MEDICION_MS = 500;   // una lectura de corriente y bateria cada 500 ms

// ============================================================================
// ENCODERS (PCNT). Base validada: Motores_Teclado.ino. Pines: mapa-gpio.md
// ============================================================================
// Encoder 1 (FR) J9, 2 (FL) J16, 3 (RL) J18, 4 (RR) J8. Canales A y B.
const int ENCODER_PIN_A[4] = {36, 34, 16, 18};
const int ENCODER_PIN_B[4] = {39, 35, 17, 19};

// Con este signo, las cuentas crecen cuando la rueda gira hacia ADELANTE.
// Observado en el rover (22-dic): M2, M3 y M4 ya cuentan positivo hacia
// adelante; M1 cuenta negativo, por eso lleva -1.
const int SIGNO_ENCODER[4] = {-1, +1, +1, +1};

// 64 cuentas por vuelta del eje del motor (x4) * reduccion 90 = 5760 por vuelta de rueda
const long CUENTAS_POR_VUELTA = 5760;

// El contador del PCNT es de 16 bits: llega hasta +-32767 y vuelve a 0.
const int LIMITE_PCNT = 32767;

// Filtro de ruido del PCNT: ignora pulsos de menos de 1250 ns (100 ciclos del
// reloj de 80 MHz). A 120 rpm el encoder da un flanco cada ~87 us: sobra.
const int FILTRO_PCNT_NS = 1250;

const unsigned long PERIODO_ENCODERS_MS = 10;    // lectura del contador
const unsigned long PERIODO_RPM_MS      = 100;   // calculo de rpm (y de la inclinacion)
// rpm = cuentas / 5760 / minutos que pasaron. En 100 ms, 1 cuenta = 0,104 rpm.

// ============================================================================
// LAZO DE VELOCIDAD (ver punto 13 del encabezado)
// ============================================================================
const unsigned long PERIODO_LAZO_MS = 50;   // en 50 ms, 1 cuenta de encoder = 0,21 rpm

// Rpm con el deslizador en 100 %. Menos que las 120 rpm nominales del motor a
// 12 V: el lazo necesita PWM de sobra para compensar la carga.
const int RPM_AL_100 = 100;

// Rpm de la rueda sin carga con duty 255. Dato nominal del motor, SIN MEDIR.
const float RPM_SIN_CARGA = 120.0;

// Ganancias con las que arranca. Se cambian desde la pagina (quedan en RAM):
//   Kp: cuentas de duty por cada rpm de error. Muy alta: la rueda vibra.
//   Ki: cuentas de duty por segundo, por cada rpm de error. Muy alta: la
//            velocidad se pasa y oscila. Muy baja: tarda en llegar.
const float KP_INICIAL = 1.2;
const float KI_INICIAL = 5.5;
// Maximos que acepta la pagina, para que un error de tipeo (50 en vez de 5,0)
// no llegue a los motores. No son valores recomendados.
const float KP_MAXIMO = 10.0;
const float KI_MAXIMO = 50.0;

// Rampa de las rpm pedidas, por paso de 50 ms. Parecida a la rampa del PWM:
//   arrancar: 100 rpm / 4 = 25 pasos * 50 ms = 1,25 s
//   frenar:   100 rpm / 10 = 10 pasos * 50 ms = 0,5 s
const int RPM_PASO_ARRANQUE = 4;
const int RPM_PASO_FRENADO  = 10;

// Proteccion 1: la rueda gira al reves de lo pedido, a mas de 5 rpm, por 300 ms.
const float RPM_AL_REVES = 5.0;
const unsigned long TIEMPO_AL_REVES_MS = 300;
// Proteccion 2: la rueda gira a menos de 3 rpm con 50 % de duty o mas, por 1 s.
const float RPM_TRABADA  = 3.0;
const int   DUTY_TRABADA = 128;
const unsigned long TIEMPO_TRABADA_MS = 1000;

// ============================================================================
// MPU6050 (inclinacion). Base validada: mpu6050_simple.ino
// ============================================================================
const int DIRECCION_MPU = 0x68;
const int MUESTRAS_INCLINACION = 10;   // lecturas promediadas cada 100 ms (~4 ms en total)

// ============================================================================
// REGISTRO Y RAMPA LENTA
// ============================================================================
// 1500 filas * 40 ms = 60 s (alcanza para la rampa lenta, que tarda 51 s como mucho).
// Cada fila ocupa 45 bytes: ~68 kB de RAM. Con 2000 filas el programa no
// entra en la RAM fija del ESP32 (el WiFi y el servidor web ocupan su parte).
const int FILAS_REGISTRO = 1500;

// Columnas calculadas del CSV (ver punto 14 del encabezado)
const float DIAMETRO_RUEDA_M = 0.150;     // medido en las ruedas del modelo
const float DUTY_MINIMO_IMOTOR = 0.15;    // con menos de 15 % no se calcula Imotor_A
const unsigned long PERIODO_REGISTRO_MS = 40;    // 25 filas por segundo

// Rampa lenta (ver punto 11). El objetivo final se elige en la pagina. Con un
// objetivo mas bajo la rampa sube igual de lento, pero termina antes.
//   Lazo apagado:  1 cuenta de duty (de 255) cada 200 ms -> 255 * 0,2 s = 51 s de 0 a 100 %.
//   Lazo prendido: 1 % (= 1 rpm) cada 500 ms             -> 100 * 0,5 s = 50 s de 0 a 100 rpm.
const unsigned long PERIODO_RAMPA_DUTY_MS = 200;
const unsigned long PERIODO_RAMPA_RPM_MS  = 500;

// Una rueda "patina" (gira) si pasa de esta velocidad. 5 rpm con rueda de
// 150 mm son ~4 cm/s: con el rover anclado, eso ya es la rueda girando en el lugar.
const float RPM_PATINA = 5.0;

// Marcas en la columna "marca" del CSV
const int MARCA_NADA          = 0;
const int MARCA_PRIMERA_RUEDA = 1;   // la primera rueda paso de RPM_PATINA
const int MARCA_TODAS         = 2;   // todas las ruedas que andan pasaron de RPM_PATINA
const int MARCA_MANUAL        = 3;   // boton MARCA de la pagina

// ============================================================================
// TIEMPOS Y SEGURIDAD
// ============================================================================
const unsigned long PERIODO_CONTROL_MS = 10;     // un paso de rampa de motores cada 10 ms
const unsigned long WATCHDOG_MS        = 1500;   // sin senal de la pagina por 1,5 s -> frena

// ============================================================================
// ESTADO DEL PROGRAMA
// ============================================================================
WebServer server(80);
Preferences memoria;          // la memoria permanente
bool memoriaOK = false;       // false si no se pudo abrir: el rover anda igual, pero no recuerda

const int SIN_RUMBO = -1;     // todavia no se eligio ninguno
int  rumboActual     = SIN_RUMBO;   // 0 .. 359 grados (con 4WS: la direccion, 315 .. 45)
bool modo4WS         = false;       // true = las de atras giran al reves que las de adelante
int  sentidoTraccion = 0;           // +1 = hacia el rumbo, -1 = al reves, 0 = parado
int  sentidoGiro     = 0;           // GIRO_ANTIHORARIO, GIRO_HORARIO o 0 = sin giro
int  dutyPedido      = 0;           // 0 .. 255, sale del control de velocidad de la pagina
int  velocidadPedida_pct = 0;       // 0 .. 100, lo mismo pero en %: de aca salen las rpm del lazo

// Servos
int servoDuty[4]     = {DUTY_CENTRO, DUTY_CENTRO, DUTY_CENTRO, DUTY_CENTRO};   // lo ultimo escrito
int servoObjetivo[4] = {DUTY_CENTRO, DUTY_CENTRO, DUTY_CENTRO, DUTY_CENTRO};   // a donde va (rampa)
int desplazamientoGrados[4] = {0, 0, 0, 0};   // alineacion de cada servo, grados de tabla
// Compensacion del juego (punto 12): 0 o COMPENSACION_LLEGADA_GRADOS, en grados del servo.
int compensacionGrados[4] = {0, 0, 0, 0};
// Ultimo rumbo de cada rueda para el que se decidio la compensacion.
// Sirve para decidirla solo cuando el rumbo cambia.
int rumboCompensadoRueda[4] = {SIN_RUMBO, SIN_RUMBO, SIN_RUMBO, SIN_RUMBO};
// true = el ultimo cambio de rumbo fue en la misma mitad: los servos se mueven
// aunque los motores anden. false = hubo que frenar: los servos esperan a que
// los motores paren, y la traccion espera a que los servos lleguen.
bool girarEnMarchaPermitido = false;

// Motores. Duty con signo: positivo = R_PWM (ADELANTE), negativo = L_PWM (ATRAS).
int motorObjetivo[4] = {0, 0, 0, 0};   // -255 .. +255, a donde tiene que llegar
int motorDuty[4]     = {0, 0, 0, 0};   // -255 .. +255, lo que se escribe (sigue al objetivo en rampa)

unsigned long ultimaSenalWeb_ms    = 0;       // ultimo comando o ping recibido de la pagina
bool          watchdogDisparado    = false;   // la pagina lo muestra como "Corte WiFi"
unsigned long ultimoPasoControl_ms = 0;
unsigned long ultimoPasoServos_ms  = 0;

// Medicion
bool  adsOK       = false;            // false si el ADS1115 no contesto al arrancar: no se lee
float ceroMedidoV = CERO_TEORICO_V;   // la tara; se pisa en medirTara()
float corrienteA  = 0;                // ultima corriente de traccion medida
float vbatV       = 0;                // ultima tension de bateria medida (ya corregida)
float ain0V       = 0;                // ultima tension cruda en AIN0 (salida del sensor)
float ain1V       = 0;                // ultima tension cruda en AIN1 (divisor de bateria)
unsigned long ultimaMedicion_ms = 0;

// Encoders
pcnt_unit_handle_t unidadPCNT[4];          // "manejador" de cada unidad PCNT: la identifica en las funciones del PCNT
bool encoderOK[4]          = {false, false, false, false};
int  ultimaLecturaPCNT[4]  = {0, 0, 0, 0};   // lo que marcaba el contador de 16 bits la vez anterior
long cuentasAcumuladas[4]  = {0, 0, 0, 0};   // cuentas desde el arranque (o desde CERO ENCODERS)
long cuentasHace100ms[4]   = {0, 0, 0, 0};   // para calcular las rpm
unsigned long instanteRpm_us = 0;            // cuando se calcularon las rpm por ultima vez
float rpmRueda[4]          = {0, 0, 0, 0};   // con signo, como las cuentas
unsigned long ultimaLecturaEncoders_ms = 0;
unsigned long ultimoCalculoRpm_ms      = 0;

// Lazo de velocidad. Todo en el sentido del MOTOR, como el duty: positivo = R_PWM.
float kpLazo = KP_INICIAL;                // ganancias en uso; las cambia la pagina
float kiLazo = KI_INICIAL;
bool  lazoPrendido        = false;        // el boton de la pagina. Al arrancar, apagado
bool  lazoTrabajaba       = false;        // si en el paso anterior el lazo manejaba los motores
int   rpmConsigna[4]      = {0, 0, 0, 0}; // rpm pedidas ahora (suben en rampa)
float correccionLazo[4]   = {0, 0, 0, 0}; // correccion acumulada (integral), en cuentas de duty
long  cuentasLazo[4]      = {0, 0, 0, 0}; // cuentas en el paso anterior del lazo
unsigned long instanteLazo_us   = 0;      // cuando fue el paso anterior
unsigned long ultimoPasoLazo_ms = 0;
unsigned long tiempoAlReves_ms[4] = {0, 0, 0, 0};   // cuanto hace que gira al reves
unsigned long tiempoTrabada_ms[4] = {0, 0, 0, 0};   // cuanto hace que no gira con mucho duty
char  avisoLazo[100] = "";                // por que se corto el lazo; vacio = ningun corte

// MPU6050
bool  mpuOK = false;
float refX = 0, refY = 0, refZ = 1;   // gravedad de referencia (CERO INCLINACION), en g
float inclinacionGrados = 0;          // angulo entre la gravedad de ahora y la de referencia

// Registro (arreglos en RAM, una posicion por fila)
unsigned long regTiempo_ms[FILAS_REGISTRO];   // ms desde EMPEZAR REGISTRO
int16_t regDuty[FILAS_REGISTRO][4];           // -255 .. +255 (int16_t = entero de 2 bytes: ahorra RAM)
long    regCuentas[FILAS_REGISTRO][4];
float   regCorriente_A[FILAS_REGISTRO];
float   regVbat_V[FILAS_REGISTRO];
float   regInclinacion[FILAS_REGISTRO];
int8_t  regConsigna[FILAS_REGISTRO][4];       // rpm pedidas, + = adelante. 0 si el lazo no trabaja
uint8_t regMarca[FILAS_REGISTRO];             // MARCA_NADA, MARCA_PRIMERA_RUEDA, ...
int  filasRegistradas = 0;
bool registrando = false;
int  numeroCorrida = 0;                       // se guarda en la memoria permanente
int  regRuedaUnica = 0;                       // el selector de ruedas al empezar el registro
int  marcaPendiente = MARCA_NADA;             // se escribe en la proxima fila
unsigned long inicioRegistro_ms = 0;
unsigned long ultimaFila_ms = 0;

// Rampa lenta y selector de ruedas
bool rampaLenta = false;              // true desde que arranca la rampa hasta que se frena
bool rampaConLazo = false;            // true = la rampa sube las rpm; false = sube el duty
int  objetivoRampa_pct = 100;         // hasta donde sube: % de PWM, o rpm con el lazo
bool yaPatinoPrimera = false;         // para poner la marca 1 una sola vez por rampa
bool yaPatinaronTodas = false;        // lo mismo para la marca 2
unsigned long ultimoPasoRampaLenta_ms = 0;
int  ruedaUnica = 0;                  // 0 = andan las 4; 1..4 = solo esa rueda

// ============================================================================
// ESCRITURA DE PWM (nucleo 3.x: ledcWrite recibe el pin, no el canal)
// ============================================================================

// Guarda en la memoria permanente el duty que se le acaba de mandar al servo i.
void guardarPosicionServo(int i, int duty) {
  if (!memoriaOK) {
    return;
  }
  size_t bytesGuardados = memoria.putInt(CLAVE_SERVO[i], duty);
  if (bytesGuardados == 0) {
    Serial.printf("FALLA al guardar la posicion del servo %d en la memoria\n", i + 1);
  }
}

// Unico lugar del programa que escribe un servo. Lo llaman solo
// ponerServosEnPosicionInicial() (300 ms entre escrituras) y pasoServos()
// (100 ms entre escrituras). Cada vez que escribe, guarda la posicion.
void escribirServo(int i, int duty) {
  if (USAR_SERVOS) {
    bool ok = ledcWrite(SERVO_PIN[i], duty);
    if (!ok) {
      Serial.printf("FALLA ledcWrite en servo %d (IO%d)\n", i + 1, SERVO_PIN[i]);
    }
    // Se guarda solo si el servo de verdad recibio el pulso.
    guardarPosicionServo(i, duty);
  }
  servoDuty[i] = duty;
}

// Un BTS7960 tiene dos entradas: R_PWM hace girar para un lado y L_PWM para el
// otro. Nunca se ponen las dos con PWM a la vez: con duty positivo va solo R,
// con negativo solo L, con 0 las dos en bajo (motor frenado).
void escribirMotor(int i, int dutyConSigno) {
  if (!USAR_MOTORES) {
    return;
  }
  int dutyR = 0;
  int dutyL = 0;
  if (dutyConSigno > 0) {
    dutyR = dutyConSigno;
  }
  if (dutyConSigno < 0) {
    dutyL = -dutyConSigno;
  }
  ledcWrite(R_PWM_PIN[i], dutyR);
  ledcWrite(L_PWM_PIN[i], dutyL);
}

// 0 grados -> 1638, 90 -> 4915, 180 -> 8192
int gradosADuty(int grados) {
  return map(grados, 0, 180, DUTY_MIN, DUTY_MAX);
}

// La inversa, solo para mostrar en la pagina y en el monitor.
int dutyAGrados(int duty) {
  return map(duty, DUTY_MIN, DUTY_MAX, 0, 180);
}

// Pasa de angulo de la tabla a angulo del servo i (ver SERVO_AL_REVES).
// Espejar dos veces deja el angulo como estaba, asi que la misma funcion sirve
// para volver de angulo del servo a angulo de la tabla.
int espejarSiHaceFalta(int i, int grados) {
  if (SERVO_AL_REVES[i]) {
    return 180 - grados;
  }
  return grados;
}

// Angulo de la tabla en el que esta ahora el servo i. Para la pagina.
int gradosTablaActual(int i) {
  return espejarSiHaceFalta(i, dutyAGrados(servoDuty[i]));
}

const char* textoPolaridad(int polaridad) {
  if (polaridad == ADELANTE) {
    return "adelante";
  }
  return "atras";
}

// ============================================================================
// DE RUMBO A ANGULO Y POLARIDAD
// ============================================================================
// Rumbo: 0 .. 359 grados, sentido horario desde el frente.
//
// En los 8 rumbos calibrados (multiplos de 45) manda la tabla, tal cual.
// Para los intermedios se usa la regla que sale de la misma tabla:
//
//   Mitad delantera, rumbo de 0 a 90:     angulo = 90 + rumbo
//     tabla: 0 -> 90, 45 -> 135, 90 -> 180
//   Mitad delantera, rumbo de 270 a 359:  angulo = rumbo - 270
//     tabla: 270 -> 0, 315 -> 45
//   Mitad trasera, rumbo de 91 a 269:     angulo = rumbo - 90
//     tabla: 135 -> 45, 180 -> 90, 225 -> 135
//   Polaridad: en la mitad delantera, la de la fila ARRIBA (M1 y M4
//   adelante, M2 y M3 atras). En la trasera, la contraria.
//
// Ejemplos: rumbo 20 -> 110 grados; rumbo 340 -> 70 grados; rumbo 200 -> 110
// grados con la polaridad invertida (es el mismo angulo que 20, al reves).
//
// Ojo: si se recalibra la tabla (una rueda a 48 en vez de 45), los rumbos
// intermedios siguen usando la regla. Para ajustes finos esta la alineacion.

bool esRumboDeTabla(int rumbo) {
  return (rumbo % 45) == 0;
}

bool esMitadDelantera(int rumbo) {
  return rumbo <= 90 || rumbo >= 270;
}

int gradosTablaParaRumbo(int rumbo, int i) {
  if (esRumboDeTabla(rumbo)) {
    return ANGULO_SERVO_GRADOS[rumbo / 45][i];
  }
  if (rumbo < 90) {
    return 90 + rumbo;    // mitad delantera, lado derecho
  }
  if (rumbo > 270) {
    return rumbo - 270;   // mitad delantera, lado izquierdo
  }
  return rumbo - 90;      // mitad trasera
}

int polaridadParaRumbo(int rumbo, int i) {
  if (esRumboDeTabla(rumbo)) {
    return POLARIDAD_MOTOR[rumbo / 45][i];
  }
  if (esMitadDelantera(rumbo)) {
    return POLARIDAD_MOTOR[0][i];    // como ARRIBA
  }
  return -POLARIDAD_MOTOR[0][i];     // al reves que ARRIBA
}

// Con 4WS el rumbo es el angulo de direccion: se recorta a +-45 del frente.
// Ej.: 60 -> 45, 300 -> 315, 200 -> 315 (lo mas cerca del lado izquierdo).
int limitarRumbo4WS(int rumbo) {
  if (rumbo > DIRECCION_4WS_MAX_GRADOS && rumbo <= 180) {
    return DIRECCION_4WS_MAX_GRADOS;
  }
  if (rumbo > 180 && rumbo < 360 - DIRECCION_4WS_MAX_GRADOS) {
    return 360 - DIRECCION_4WS_MAX_GRADOS;
  }
  return rumbo;
}

bool esRuedaTrasera(int i) {
  return i == 2 || i == 3;   // M3 (RL) y M4 (RR)
}

// Rumbo que le toca a la rueda i. Sin 4WS, el mismo para las 4.
// Con 4WS, las de atras usan el rumbo espejado respecto del frente:
// direccion +20 (rumbo 20) -> las de atras van a rumbo 340 = -20.
int rumboDeRueda(int i) {
  if (modo4WS && esRuedaTrasera(i)) {
    return (360 - rumboActual) % 360;
  }
  return rumboActual;
}

// El giro sobre el eje solo tiene sentido con las 4 ruedas de costado
// (rumbo 90 o 270) y sin 4WS.
bool giroPermitido() {
  if (modo4WS) {
    return false;
  }
  return rumboActual == 90 || rumboActual == 270;
}

// Polaridad de la rueda i para girar ANTIHORARIO (el horario es la contraria).
// Antihorario visto desde arriba: las de adelante empujan hacia la izquierda y
// las de atras hacia la derecha. "polaridadParaRumbo" empuja hacia el rumbo:
// con rumbo 90 empuja a la derecha, con 270 a la izquierda. Si la rueda tiene
// que empujar hacia el mismo lado que el rumbo, se usa tal cual; si no, al reves.
// Hace falta porque con la calibracion nueva 90 y 270 son angulos distintos
// del servo (180 y 0): con la misma polaridad, en 270 giraria al reves.
int polaridadGiroAntihorario(int i) {
  int polaridad = polaridadParaRumbo(rumboActual, i);
  bool empujaAIzquierda = !esRuedaTrasera(i);     // las de adelante
  bool rumboEsIzquierda = (rumboActual == 270);
  if (empujaAIzquierda == rumboEsIzquierda) {
    return polaridad;
  }
  return -polaridad;
}

// ============================================================================
// ARRANQUE
// ============================================================================
void imprimirCausaReinicio() {
  esp_reset_reason_t causa = esp_reset_reason();
  Serial.printf("Causa del ultimo reinicio: %d\n", (int)causa);
  if (causa == ESP_RST_POWERON) {
    Serial.println("  encendido normal");
  }
  if (causa == ESP_RST_BROWNOUT) {
    Serial.println("  BROWNOUT: cayo la tension del ESP32. Revisar el riel de 5 V y el pico de servos y WiFi al arrancar.");
  }
  if (causa == ESP_RST_PANIC) {
    Serial.println("  PANIC: error del programa. Leer el mensaje que quedo arriba en el monitor.");
  }
  if (causa == ESP_RST_TASK_WDT || causa == ESP_RST_INT_WDT) {
    Serial.println("  WATCHDOG DEL SISTEMA: algo bloqueo el programa demasiado tiempo.");
  }
}

// Imprime la tabla tal como quedo compilada. Si el rover no hace lo que dice
// la hoja, lo primero es comparar esto contra la hoja.
void imprimirTablaCalibracion() {
  Serial.println("Tabla de calibracion (angulo de tabla y polaridad del motor):");
  for (int f = 0; f < CANTIDAD_FLECHAS; f++) {
    Serial.printf("  rumbo %3d %-17s", f * 45, NOMBRE_FLECHA[f]);
    for (int i = 0; i < 4; i++) {
      Serial.printf(" M%d %3d grados %-8s |", i + 1, ANGULO_SERVO_GRADOS[f][i],
                    textoPolaridad(POLARIDAD_MOTOR[f][i]));
    }
    Serial.println();
  }
}

// Se conectan los 4 servos al LEDC pero sin pulso (duty 0): el servo no se mueve
// hasta que reciba un pulso valido.
void configurarServos() {
  for (int i = 0; i < 4; i++) {
    bool ok = ledcAttach(SERVO_PIN[i], SERVO_FRECUENCIA_HZ, SERVO_RESOLUCION);
    Serial.printf("Servo %d (%s) IO%d, %d Hz, %d bits: ", i + 1, NOMBRE_RUEDA[i], SERVO_PIN[i],
                  SERVO_FRECUENCIA_HZ, SERVO_RESOLUCION);
    if (ok) {
      Serial.println("OK");
    } else {
      Serial.println("FALLA en ledcAttach: revisar que no queden canales LEDC ocupados");
    }
  }
}

void configurarMotores() {
  for (int i = 0; i < 4; i++) {
    bool okR = ledcAttach(R_PWM_PIN[i], MOTOR_FRECUENCIA_HZ, MOTOR_RESOLUCION);
    bool okL = ledcAttach(L_PWM_PIN[i], MOTOR_FRECUENCIA_HZ, MOTOR_RESOLUCION);
    escribirMotor(i, 0);   // arrancan frenados
    Serial.printf("Motor %d (%s) R=IO%d L=IO%d, %d Hz, %d bits: ", i + 1, NOMBRE_RUEDA[i],
                  R_PWM_PIN[i], L_PWM_PIN[i], MOTOR_FRECUENCIA_HZ, MOTOR_RESOLUCION);
    if (okR && okL) {
      Serial.println("OK");
    } else {
      Serial.println("FALLA en ledcAttach: revisar que no queden canales LEDC ocupados");
    }
  }
}

// Abre la memoria permanente. Si falla, el rover anda igual pero al prender
// los servos van a 90 grados y sin alineacion.
void abrirMemoria() {
  memoriaOK = memoria.begin(ESPACIO_MEMORIA, false);   // false = para leer y escribir
  if (memoriaOK) {
    Serial.println("Memoria permanente: OK");
  } else {
    Serial.println("Memoria permanente: FALLA al abrirla. Los servos no van a recordar posicion ni alineacion.");
  }
}

// Lee el desplazamiento de alineacion de cada servo. Si no hay o no tiene
// sentido, queda en 0.
void leerAlineacion() {
  for (int i = 0; i < 4; i++) {
    int grados = 0;
    if (memoriaOK) {
      grados = memoria.getInt(CLAVE_ALINEACION[i], 0);   // 0 si nunca se guardo
    }
    if (grados < -DESPLAZAMIENTO_MAX_GRADOS || grados > DESPLAZAMIENTO_MAX_GRADOS) {
      Serial.printf("  Servo %d: alineacion guardada %d fuera de rango, se usa 0\n", i + 1, grados);
      grados = 0;
    }
    desplazamientoGrados[i] = grados;
    Serial.printf("Alineacion servo %d (%s): %+d grados\n", i + 1, NOMBRE_RUEDA[i], grados);
  }
}

// Devuelve el duty guardado del servo i, o SIN_DATO_GUARDADO si no hay
// (primera vez) o si el valor guardado no tiene sentido.
int leerPosicionGuardada(int i) {
  if (!memoriaOK) {
    return SIN_DATO_GUARDADO;
  }
  if (!memoria.isKey(CLAVE_SERVO[i])) {
    return SIN_DATO_GUARDADO;   // nunca se guardo nada para este servo
  }
  int duty = memoria.getInt(CLAVE_SERVO[i], SIN_DATO_GUARDADO);
  if (duty < DUTY_MIN || duty > DUTY_MAX) {
    Serial.printf("  Servo %d: valor guardado %d fuera de rango (%d a %d), se descarta\n",
                  i + 1, duty, DUTY_MIN, DUTY_MAX);
    return SIN_DATO_GUARDADO;
  }
  return duty;
}

// Al prender, cada servo recibe como primer pulso la posicion en la que quedo.
// Como el servo ya esta ahi, no se mueve. De a uno y con 300 ms entre servos,
// por si alguno no tiene posicion guardada y tiene que ir a 90 grados.
void ponerServosEnPosicionInicial() {
  for (int i = 0; i < 4; i++) {
    int duty = leerPosicionGuardada(i);
    if (duty == SIN_DATO_GUARDADO) {
      duty = DUTY_CENTRO;
      Serial.printf("Servo %d: SIN POSICION GUARDADA -> va a 90 grados (duty %d) a velocidad maxima\n",
                    i + 1, duty);
    } else {
      Serial.printf("Servo %d: posicion guardada duty %d = %d grados del servo (%d de la tabla). Se queda ahi.\n",
                    i + 1, duty, dutyAGrados(duty), espejarSiHaceFalta(i, dutyAGrados(duty)));
    }
    escribirServo(i, duty);
    servoObjetivo[i] = duty;   // ya llego: la rampa no tiene nada que hacer
    delay(SERVO_ESPERA_ARRANQUE_MS);
  }
}

// ============================================================================
// MOTORES: rampa, traccion y giro
// ============================================================================

// True si ir de "actual" a "objetivo" es acelerar: alejarse de 0 sin cambiar
// de sentido. Ej.: 0 -> 100 si, 50 -> 100 si, 100 -> 50 no, 100 -> -100 no.
bool esAceleracion(int actual, int objetivo) {
  if (actual >= 0 && objetivo > actual) {
    return true;
  }
  if (actual <= 0 && objetivo < actual) {
    return true;
  }
  return false;
}

// Cada 10 ms. Rampa: el duty se acerca al objetivo de a MOTOR_PASO_ARRANQUE
// cuentas si acelera, o de a MOTOR_PASO_FRENADO si frena.
// Si hay que invertir el sentido (ej. de +100 a -100), primero frena hasta 0
// con la rampa de frenado y despues arranca con la de arranque.
// Solo se escribe si el valor cambio.
// Con el lazo trabajando no hace nada: el duty lo pone pasoLazo().
void pasoMotores() {
  if (lazoTrabaja()) {
    return;
  }
  for (int i = 0; i < 4; i++) {
    int actual = motorDuty[i];
    int paso = MOTOR_PASO_FRENADO;
    if (esAceleracion(actual, motorObjetivo[i])) {
      paso = MOTOR_PASO_ARRANQUE;
    }
    int nuevoDuty = acercar(actual, motorObjetivo[i], paso);

    // Al invertir el sentido, se para en 0: el proximo paso ya es aceleracion.
    if (actual > 0 && nuevoDuty < 0) {
      nuevoDuty = 0;
    }
    if (actual < 0 && nuevoDuty > 0) {
      nuevoDuty = 0;
    }

    if (nuevoDuty != motorDuty[i]) {
      motorDuty[i] = nuevoDuty;
      escribirMotor(i, nuevoDuty);
    }
  }
}

// Calcula a donde tiene que ir cada motor. pasoMotores() lo alcanza de a poco.
//   Girando:  motorObjetivo = sentido de giro (+1 / -1) * polaridad de giro * duty
//   Si no:    motorObjetivo = sentido (+1 / -1 / 0) * polaridad del rumbo de la rueda * duty
// Nunca hay traccion y giro a la vez: al pedir uno se pone el otro en 0.
void actualizarObjetivoMotores() {
  for (int i = 0; i < 4; i++) {
    if (sentidoGiro != 0) {
      motorObjetivo[i] = sentidoGiro * polaridadGiroAntihorario(i) * dutyPedido;
    } else if (rumboActual == SIN_RUMBO) {
      motorObjetivo[i] = 0;
    } else {
      motorObjetivo[i] = sentidoTraccion * polaridadParaRumbo(rumboDeRueda(i), i) * dutyPedido;
    }
    // Selector de ruedas: con una sola elegida, las otras quedan frenadas.
    if (!ruedaAnda(i)) {
      motorObjetivo[i] = 0;
    }
  }
}

// True si la rueda i tiene permitido andar segun el selector de la pagina.
bool ruedaAnda(int i) {
  if (ruedaUnica == 0) {
    return true;          // andan las 4
  }
  return i == ruedaUnica - 1;
}

bool motoresParados() {
  for (int i = 0; i < 4; i++) {
    if (motorDuty[i] != 0) {
      return false;
    }
  }
  return true;
}

// Frena todo con la rampa de frenado (no espera: pasoMotores() lo lleva a 0 en
// como mucho 0,51 s). Se usa al soltar un boton, al cambiar de mitad, en el
// 4WS y en el watchdog.
void pararTodo() {
  if (sentidoTraccion != 0 || sentidoGiro != 0) {
    Serial.println("Parar");
  }
  sentidoTraccion = 0;
  sentidoGiro = 0;
  rampaLenta = false;
  actualizarObjetivoMotores();
}

// FRENO DE EMERGENCIA (boton STOP): los 4 motores a 0 ya, sin rampa.
// Con R_PWM y L_PWM en bajo y los enables activos, el BTS7960 prende las dos
// llaves de abajo: los bornes del motor quedan en cortocircuito a masa y el
// motor frena con su propia fuerza contraelectromotriz (freno dinamico).
// Es el frenado mas fuerte posible: golpea ejes y engranajes, por eso es solo
// para emergencias. No reemplaza a la seta: si el ESP32 se cuelga, no sirve.
void frenoDeEmergencia() {
  Serial.println("STOP: FRENO DE EMERGENCIA");
  sentidoTraccion = 0;
  sentidoGiro = 0;
  rampaLenta = false;
  for (int i = 0; i < 4; i++) {
    motorObjetivo[i] = 0;
    motorDuty[i] = 0;
    escribirMotor(i, 0);
    // Sin esto, el lazo seguiria la rampa de frenado y volveria a dar PWM.
    rpmConsigna[i] = 0;
    correccionLazo[i] = 0;
  }
}

// ============================================================================
// MEDICION: corriente de traccion y bateria (ADS1115)
// ============================================================================

// Le pide al ADS1115 una medicion del canal 0 o 1 y devuelve la tension en voltios.
// Devuelve NAN si el ADS no contesto con los 2 bytes.
float leerCanalADS(int canal) {
  // Palabra de configuracion: le dice al ADS que medir y como.
  //   0xC383 = medir AIN0 contra masa, rango ±4,096 V, una sola medicion, 128 por segundo
  //   0xD383 = lo mismo pero en AIN1
  // (El detalle bit por bit esta en la hoja de datos del ADS1115, registro Config.)
  int configuracion = 0xC383;
  if (canal == 1) {
    configuracion = 0xD383;
  }

  // 1. Mandar la configuracion al registro 1 (Config): eso arranca la medicion.
  Wire.beginTransmission(DIRECCION_ADS);
  Wire.write(1);
  Wire.write(configuracion >> 8);    // byte alto
  Wire.write(configuracion & 0xFF);  // byte bajo
  Wire.endTransmission();

  // 2. Esperar a que termine: a 128 mediciones por segundo tarda 7,8 ms.
  delay(10);

  // 3. Leer el resultado del registro 0 (Conversion): son 2 bytes.
  Wire.beginTransmission(DIRECCION_ADS);
  Wire.write(0);
  Wire.endTransmission();
  int recibidos = Wire.requestFrom(DIRECCION_ADS, 2);
  if (recibidos != 2) {
    return NAN;
  }
  int byteAlto = Wire.read();
  int byteBajo = Wire.read();

  // Se juntan los dos bytes en un numero con signo de 16 bits (cuentas).
  int16_t cuentas = (byteAlto << 8) | byteBajo;

  return cuentas * VOLTIOS_POR_CUENTA;
}

// Arranca el I2C y se fija si el ADS1115 contesta.
void configurarADS() {
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(DIRECCION_ADS);
  adsOK = (Wire.endTransmission() == 0);   // endTransmission() devuelve 0 si respondio
  if (adsOK) {
    Serial.println("ADS1115 en 0x48: OK");
  } else {
    Serial.println("ADS1115 en 0x48: FALLA, no responde. Revisar SDA, SCL y alimentacion del modulo. El rover anda igual, sin medir.");
  }
}

// Mide el cero real del sensor con los motores parados: promedio de MUESTRAS_TARA
// lecturas de AIN0. Las lecturas fallidas (NAN) se descartan.
void medirTara() {
  if (!adsOK) {
    return;
  }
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
  Serial.printf("Tara: %d lecturas validas, cero medido = %.4f V (teorico 1.6500 V, diferencia %.3f A)\n",
                validas, ceroMedidoV, (CERO_TEORICO_V - ceroMedidoV) / SENSIBILIDAD_V_POR_A);
}

// Lee la corriente de traccion una vez (AIN0, tarda ~10 ms) y la guarda.
// Se llama cada 500 ms, y cada 40 ms mientras se registra.
// Se sigue usando la medicion de 128 por segundo de Rover_Swerve_Circular:
// cada lectura promedia 7,8 ms, unos 39 periodos del PWM de 5 kHz.
void medirCorriente() {
  if (!adsOK) {
    return;
  }
  float voltiosCorriente = leerCanalADS(0);
  // Si la lectura fallo (ruido de los motores en SDA/SCL), se queda el valor
  // anterior: un NAN en el JSON romperia la pagina.
  if (isnan(voltiosCorriente)) {
    Serial.println("Medicion: FALLA en la lectura I2C de AIN0, se mantiene el valor anterior");
    return;
  }
  ain0V = voltiosCorriente;
  // El sensor esta conectado al reves: cuando la bateria entrega corriente la
  // tension BAJA desde el cero.  I = (cero medido - V) / 0,1
  corrienteA = (ceroMedidoV - voltiosCorriente) / SENSIBILIDAD_V_POR_A;
}

// Lee la bateria una vez (AIN1, tarda ~10 ms) y la guarda. Cada 500 ms.
void medirBateria() {
  if (!adsOK) {
    return;
  }
  float voltiosBat = leerCanalADS(1);
  if (isnan(voltiosBat)) {
    Serial.println("Medicion: FALLA en la lectura I2C de AIN1, se mantiene el valor anterior");
    return;
  }
  ain1V = voltiosBat;
  // Ejemplo: 2,25 V en AIN1 -> 2,25 * 5,545 - 0,33 = 12,15 V
  vbatV = voltiosBat * FACTOR_DIVISOR - VBAT_DESPLAZAMIENTO_V;
}

// Cada 500 ms, con algun motor andando: una linea con todo lo medido.
void imprimirMediciones() {
  if (motoresParados()) {
    return;
  }
  Serial.printf("AIN0 = %.4f V  I = %.3f A | Vbat = %.2f V | rpm %.1f %.1f %.1f %.1f | incl = %.1f grados\n",
                ain0V, corrienteA, vbatV, rpmRueda[0], rpmRueda[1], rpmRueda[2], rpmRueda[3],
                inclinacionGrados);
  if (lazoTrabaja()) {
    // Crudo del lazo, con el signo del motor (+ = R_PWM): rpm pedidas y duty.
    Serial.printf("LAZO: pedido %d %d %d %d rpm | duty %d %d %d %d de 255\n",
                  rpmConsigna[0], rpmConsigna[1], rpmConsigna[2], rpmConsigna[3],
                  motorDuty[0], motorDuty[1], motorDuty[2], motorDuty[3]);
  }
}

// ============================================================================
// ENCODERS (PCNT)
// ============================================================================
// Configura la unidad PCNT de la rueda i para leer su encoder en cuadratura x4.
// Es la misma configuracion de Motores_Teclado.ino, pasada a una funcion simple.
// Devuelve false si algun paso falla, e imprime cual.
bool revisarPaso(esp_err_t resultado, int i, const char* paso) {
  if (resultado != ESP_OK) {
    Serial.printf("  Encoder %d: FALLA en %s (%s)\n", i + 1, paso, esp_err_to_name(resultado));
    return false;
  }
  return true;
}

bool configurarEncoder(int i) {
  // 1. La unidad: un contador de 16 bits que va de -32767 a +32767.
  pcnt_unit_config_t configUnidad = {};
  configUnidad.high_limit = LIMITE_PCNT;
  configUnidad.low_limit  = -LIMITE_PCNT;
  if (!revisarPaso(pcnt_new_unit(&configUnidad, &unidadPCNT[i]), i, "crear la unidad")) {
    return false;
  }

  // 2. Filtro: ignora pulsos mas cortos que FILTRO_PCNT_NS (ruido de los motores).
  pcnt_glitch_filter_config_t configFiltro = {};
  configFiltro.max_glitch_ns = FILTRO_PCNT_NS;
  if (!revisarPaso(pcnt_unit_set_glitch_filter(unidadPCNT[i], &configFiltro), i, "el filtro")) {
    return false;
  }

  // 3. Dos canales: uno cuenta los flancos de A mirando el nivel de B, el otro
  //    los de B mirando A. Asi cuenta los 4 flancos de cada ciclo (x4) y sabe
  //    para que lado gira.
  pcnt_channel_handle_t canalA = NULL;
  pcnt_channel_handle_t canalB = NULL;
  pcnt_chan_config_t configCanal = {};
  configCanal.edge_gpio_num  = ENCODER_PIN_A[i];
  configCanal.level_gpio_num = ENCODER_PIN_B[i];
  if (!revisarPaso(pcnt_new_channel(unidadPCNT[i], &configCanal, &canalA), i, "el canal A")) {
    return false;
  }
  configCanal.edge_gpio_num  = ENCODER_PIN_B[i];
  configCanal.level_gpio_num = ENCODER_PIN_A[i];
  if (!revisarPaso(pcnt_new_channel(unidadPCNT[i], &configCanal, &canalB), i, "el canal B")) {
    return false;
  }

  // 4. Que hacer en cada flanco segun el nivel del otro canal (cuadratura).
  pcnt_channel_set_edge_action(canalA, PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE);
  pcnt_channel_set_level_action(canalA, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);
  pcnt_channel_set_edge_action(canalB, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE);
  pcnt_channel_set_level_action(canalB, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

  // 5. Puntos de vigilancia en +-32767: hacen que al llegar al limite el
  //    contador vuelva a 0 de forma prolija. No hay interrupcion: nadie la usa.
  if (!revisarPaso(pcnt_unit_add_watch_point(unidadPCNT[i], LIMITE_PCNT), i, "el limite +")) {
    return false;
  }
  if (!revisarPaso(pcnt_unit_add_watch_point(unidadPCNT[i], -LIMITE_PCNT), i, "el limite -")) {
    return false;
  }

  // 6. Prender y arrancar desde 0.
  if (!revisarPaso(pcnt_unit_enable(unidadPCNT[i]), i, "prender la unidad")) {
    return false;
  }
  pcnt_unit_clear_count(unidadPCNT[i]);
  pcnt_unit_start(unidadPCNT[i]);
  ultimaLecturaPCNT[i] = 0;
  return true;
}

void configurarEncoders() {
  for (int i = 0; i < 4; i++) {
    encoderOK[i] = configurarEncoder(i);
    Serial.printf("Encoder %d (%s) IO%d/IO%d, filtro %d ns: %s\n", i + 1, NOMBRE_RUEDA[i],
                  ENCODER_PIN_A[i], ENCODER_PIN_B[i], FILTRO_PCNT_NS, encoderOK[i] ? "OK" : "FALLA");
  }
}

// Cada 10 ms. Lee cuanto avanzo cada contador desde la vez anterior y lo suma
// al acumulado. Si el contador dio la vuelta (paso de 32767 a 0), la
// diferencia sale enorme; se corrige sumando o restando 32767.
// Ej.: antes 32700, ahora 50 -> diferencia -32650 -> +32767 = +117 cuentas.
void leerEncoders() {
  for (int i = 0; i < 4; i++) {
    if (!encoderOK[i]) {
      continue;
    }
    int lectura = 0;
    pcnt_unit_get_count(unidadPCNT[i], &lectura);
    int diferencia = lectura - ultimaLecturaPCNT[i];
    ultimaLecturaPCNT[i] = lectura;
    if (diferencia > LIMITE_PCNT / 2) {
      diferencia = diferencia - LIMITE_PCNT;
    }
    if (diferencia < -LIMITE_PCNT / 2) {
      diferencia = diferencia + LIMITE_PCNT;
    }
    cuentasAcumuladas[i] = cuentasAcumuladas[i] + diferencia * SIGNO_ENCODER[i];
  }
}

// Cada ~100 ms: rpm = vueltas / minutos. El tiempo se mide, no se supone de
// 100 ms: las lecturas del ADS1115 atrasan el loop() hasta 20 ms (20 % de error).
void calcularRpm() {
  leerEncoders();   // cuentas de este instante, no las de hace hasta 10 ms
  unsigned long ahora_us = micros();
  float minutos = (ahora_us - instanteRpm_us) / 60000000.0;   // 60 millones de us = 1 minuto
  instanteRpm_us = ahora_us;
  for (int i = 0; i < 4; i++) {
    long cuentasEnElTramo = cuentasAcumuladas[i] - cuentasHace100ms[i];
    cuentasHace100ms[i] = cuentasAcumuladas[i];
    rpmRueda[i] = cuentasEnElTramo / (float)CUENTAS_POR_VUELTA / minutos;
  }
}

// Boton CERO ENCODERS: las cuentas vuelven a 0 (para contar 10 vueltas, o
// medir el radio efectivo). No toca el PCNT, solo el acumulado.
void ponerEncodersEnCero() {
  for (int i = 0; i < 4; i++) {
    cuentasAcumuladas[i] = 0;
    cuentasHace100ms[i] = 0;
    cuentasLazo[i] = 0;   // si no, el lazo veria un salto enorme de velocidad
  }
  Serial.println("Encoders en cero");
}

// ============================================================================
// LAZO DE VELOCIDAD (ver punto 13 del encabezado)
// ============================================================================
// True si el lazo maneja los motores ahora. Prendido pero en pausa = false.
bool lazoTrabaja() {
  if (rampaLenta && !rampaConLazo) {
    return false;   // la rampa de duty necesita que el PWM suba parejo
  }
  return lazoPrendido && !modo4WS;
}

// PWM que haria falta sin carga. Ej.: 40 rpm -> 40 * 255 / 120 = 85 cuentas.
float dutyBase(int rpm) {
  return rpm * MOTOR_DUTY_MAX / RPM_SIN_CARGA;
}

// Rpm a las que tiene que llegar el motor i, con el signo del motor.
// El sentido se copia de motorObjetivo, que ya tiene en cuenta el rumbo, el
// giro sobre el eje, el selector de ruedas y las paradas.
int rpmObjetivo(int i) {
  int rpm = velocidadPedida_pct * RPM_AL_100 / 100;
  if (motorObjetivo[i] > 0) {
    return rpm;
  }
  if (motorObjetivo[i] < 0) {
    return -rpm;
  }
  return 0;
}

// Primer paso despues de prender el lazo o de salir de una pausa. Arranca con
// las rpm y el PWM que la rueda ya tiene, para que no haya un tiron.
void engancharLazo(int i, float rpmMotor) {
  int rpm = round(rpmMotor);
  bool mismoSentido = (rpm > 0 && motorDuty[i] > 0) || (rpm < 0 && motorDuty[i] < 0);
  if (!mismoSentido) {
    rpm = 0;
  }
  rpmConsigna[i] = constrain(rpm, -RPM_AL_100, RPM_AL_100);
  correccionLazo[i] = motorDuty[i] - dutyBase(rpmConsigna[i]);
  tiempoAlReves_ms[i] = 0;
  tiempoTrabada_ms[i] = 0;
}

// Frena todo, apaga el lazo y deja escrito el motivo (lo muestra la pagina).
void cortarLazo(int i, const char* motivo) {
  snprintf(avisoLazo, sizeof(avisoLazo), "LAZO CORTADO: M%d %s", i + 1, motivo);
  Serial.println(avisoLazo);
  pararTodo();
  lazoPrendido = false;   // desde aca pasoMotores() baja el PWM con su rampa
}

// Acerca las rpm pedidas a su objetivo, con la misma logica que pasoMotores():
// sube de a poco, baja mas rapido y al invertir pasa por 0.
void pasoConsigna(int i) {
  int actual = rpmConsigna[i];
  int objetivo = rpmObjetivo(i);
  int paso = RPM_PASO_FRENADO;
  if (esAceleracion(actual, objetivo)) {
    paso = RPM_PASO_ARRANQUE;
  }
  int nueva = acercar(actual, objetivo, paso);
  if ((actual > 0 && nueva < 0) || (actual < 0 && nueva > 0)) {
    nueva = 0;
  }
  if (nueva == 0 || actual == 0) {
    // Al arrancar y al parar se olvida la correccion vieja: puede ser del otro
    // sentido. Se conserva solo si ya empuja para el lado al que se va.
    bool empujaBien = (correccionLazo[i] > 0 && nueva > 0) || (correccionLazo[i] < 0 && nueva < 0);
    if (!empujaBien) {
      correccionLazo[i] = 0;
    }
  }
  rpmConsigna[i] = nueva;
}

// La cuenta del lazo: devuelve el duty para que el motor i siga a rpmConsigna.
int calcularDutyLazo(int i, float rpmMotor, float segundos) {
  int consigna = rpmConsigna[i];
  if (consigna == 0) {
    // Parado: el duty baja a 0 en rampa (5 cuentas cada 10 ms = 25 cada 50 ms).
    return acercar(motorDuty[i], 0, MOTOR_PASO_FRENADO * PERIODO_LAZO_MS / PERIODO_CONTROL_MS);
  }

  float error = consigna - rpmMotor;
  float correccionNueva = correccionLazo[i] + kiLazo * error * segundos;
  float duty = dutyBase(consigna) + kpLazo * error + correccionNueva;

  // El duty queda del lado del sentido pedido: para frenar baja hasta 0 (el
  // BTS7960 frena solo), nunca empuja al reves.
  float minimo = 0;
  float maximo = MOTOR_DUTY_MAX;
  if (consigna < 0) {
    minimo = -MOTOR_DUTY_MAX;
    maximo = 0;
  }

  // Si el duty ya esta en un limite, no se sigue acumulando hacia ese lado. Si
  // no, al destrabarse la rueda saldria disparada hasta descontar lo acumulado.
  bool empujaContraMaximo = (duty > maximo && error > 0);
  bool empujaContraMinimo = (duty < minimo && error < 0);
  if (!empujaContraMaximo && !empujaContraMinimo) {
    correccionLazo[i] = correccionNueva;
  }
  return round(constrain(duty, minimo, maximo));
}

// Revisa las dos protecciones de la rueda i. Devuelve true si corto el lazo.
bool revisarProteccionLazo(int i, float rpmMotor, unsigned long transcurrido_ms) {
  int consigna = rpmConsigna[i];

  bool alReves = (consigna > 0 && rpmMotor < -RPM_AL_REVES) || (consigna < 0 && rpmMotor > RPM_AL_REVES);
  if (alReves) {
    tiempoAlReves_ms[i] = tiempoAlReves_ms[i] + transcurrido_ms;
  } else {
    tiempoAlReves_ms[i] = 0;
  }
  if (tiempoAlReves_ms[i] >= TIEMPO_AL_REVES_MS) {
    cortarLazo(i, "gira al reves de lo pedido. Revisar SIGNO_ENCODER.");
    return true;
  }

  bool trabada = (abs(motorDuty[i]) >= DUTY_TRABADA && abs(rpmMotor) < RPM_TRABADA);
  if (trabada) {
    tiempoTrabada_ms[i] = tiempoTrabada_ms[i] + transcurrido_ms;
  } else {
    tiempoTrabada_ms[i] = 0;
  }
  if (tiempoTrabada_ms[i] >= TIEMPO_TRABADA_MS) {
    cortarLazo(i, "no gira con mucho PWM. Rueda trabada o encoder suelto.");
    return true;
  }
  return false;
}

// Cada 50 ms: mide las rpm de cada rueda y corrige su PWM.
void pasoLazo() {
  // 1. Medir, siempre, aunque el lazo no trabaje: asi al prenderlo ya hay un dato.
  leerEncoders();
  unsigned long ahora_us = micros();
  unsigned long transcurrido_us = ahora_us - instanteLazo_us;
  instanteLazo_us = ahora_us;
  float segundos = transcurrido_us / 1000000.0;
  float rpmMotor[4];
  for (int i = 0; i < 4; i++) {
    float vueltas = (cuentasAcumuladas[i] - cuentasLazo[i]) / (float)CUENTAS_POR_VUELTA;
    cuentasLazo[i] = cuentasAcumuladas[i];
    // Los encoders son + hacia adelante y el duty es + por R_PWM. La fila de
    // rumbo 0 de la tabla dice cual va con cual: M2 y M3 avanzan con duty negativo.
    rpmMotor[i] = vueltas / segundos * 60.0 * POLARIDAD_MOTOR[0][i];
  }

  // 2. Si no trabaja (apagado o en pausa), manda pasoMotores().
  if (!lazoTrabaja()) {
    lazoTrabajaba = false;
    for (int i = 0; i < 4; i++) {
      rpmConsigna[i] = 0;
    }
    return;
  }
  if (!lazoTrabajaba) {
    for (int i = 0; i < 4; i++) {
      engancharLazo(i, rpmMotor[i]);
    }
    lazoTrabajaba = true;
  }

  // 3. Controlar cada rueda.
  for (int i = 0; i < 4; i++) {
    if (revisarProteccionLazo(i, rpmMotor[i], transcurrido_us / 1000)) {
      return;
    }
    pasoConsigna(i);
    int nuevoDuty = calcularDutyLazo(i, rpmMotor[i], segundos);
    if (nuevoDuty != motorDuty[i]) {
      motorDuty[i] = nuevoDuty;
      escribirMotor(i, nuevoDuty);
    }
  }
}

// ============================================================================
// INCLINACION (MPU6050, acelerometro)
// ============================================================================
bool escribirRegistroMPU(int registro, int valor) {
  Wire.beginTransmission(DIRECCION_MPU);
  Wire.write(registro);
  Wire.write(valor);
  return Wire.endTransmission() == 0;
}

// Lee la aceleracion en los 3 ejes, en g. Devuelve false si el MPU no contesto.
bool leerAceleracion(float &ax, float &ay, float &az) {
  // El "&" deja que la funcion devuelva los 3 valores en las variables de quien la llama.
  Wire.beginTransmission(DIRECCION_MPU);
  Wire.write(0x3B);   // primer registro de aceleracion (ACCEL_XOUT_H)
  if (Wire.endTransmission(false) != 0) {
    return false;
  }
  if (Wire.requestFrom(DIRECCION_MPU, 6) != 6) {
    return false;
  }
  int16_t crudoX = (Wire.read() << 8) | Wire.read();
  int16_t crudoY = (Wire.read() << 8) | Wire.read();
  int16_t crudoZ = (Wire.read() << 8) | Wire.read();
  // Rango de +-2 g: 16384 cuentas por g
  ax = crudoX / 16384.0;
  ay = crudoY / 16384.0;
  az = crudoZ / 16384.0;
  return true;
}

// Promedio de MUESTRAS_INCLINACION lecturas. Devuelve false si fallo alguna.
bool leerAceleracionPromedio(float &ax, float &ay, float &az) {
  float sumaX = 0, sumaY = 0, sumaZ = 0;
  for (int k = 0; k < MUESTRAS_INCLINACION; k++) {
    float x, y, z;
    if (!leerAceleracion(x, y, z)) {
      return false;
    }
    sumaX = sumaX + x;
    sumaY = sumaY + y;
    sumaZ = sumaZ + z;
  }
  ax = sumaX / MUESTRAS_INCLINACION;
  ay = sumaY / MUESTRAS_INCLINACION;
  az = sumaZ / MUESTRAS_INCLINACION;
  return true;
}

void configurarMPU() {
  // Despertar el MPU y fijar los rangos (igual que mpu6050_simple.ino).
  bool ok = escribirRegistroMPU(0x6B, 0x01);   // PWR_MGMT_1: sale de sleep
  delay(100);
  ok = ok && escribirRegistroMPU(0x1A, 0x03);  // CONFIG: filtro interno de 44 Hz
  ok = ok && escribirRegistroMPU(0x1C, 0x00);  // ACCEL_CONFIG: +-2 g
  mpuOK = ok;
  if (!mpuOK) {
    Serial.println("MPU6050 en 0x68: FALLA, no responde. Revisar el modulo GY-521 y el bus I2C. La inclinacion queda en 0.");
    return;
  }
  Serial.println("MPU6050 en 0x68: OK");
  ponerInclinacionEnCero();   // referencia inicial: como este apoyado al prender
}

// Boton CERO INCLINACION: la gravedad de ahora pasa a ser la referencia.
// Hacerlo con el rover quieto sobre el piso plano (o la rampa en 0 grados).
void ponerInclinacionEnCero() {
  if (!mpuOK) {
    return;
  }
  float ax, ay, az;
  if (!leerAceleracionPromedio(ax, ay, az)) {
    Serial.println("Cero de inclinacion: FALLA de lectura, se deja la referencia anterior");
    return;
  }
  refX = ax;
  refY = ay;
  refZ = az;
  Serial.printf("Cero de inclinacion: referencia = (%.3f, %.3f, %.3f) g\n", refX, refY, refZ);
}

// Cada 100 ms. El angulo entre dos vectores sale del producto escalar:
//   cos(angulo) = (a . ref) / (|a| * |ref|)
// Con el rover quieto, a es la gravedad: el angulo es cuanto se inclino.
void medirInclinacion() {
  if (!mpuOK) {
    return;
  }
  float ax, ay, az;
  if (!leerAceleracionPromedio(ax, ay, az)) {
    return;   // se queda el valor anterior
  }
  float productoEscalar = ax * refX + ay * refY + az * refZ;
  float largoA   = sqrt(ax * ax + ay * ay + az * az);
  float largoRef = sqrt(refX * refX + refY * refY + refZ * refZ);
  if (largoA < 0.5 || largoRef < 0.5) {
    return;   // lectura sin sentido (deberia ser ~1 g)
  }
  float coseno = constrain(productoEscalar / (largoA * largoRef), -1.0, 1.0);
  inclinacionGrados = acos(coseno) * 180.0 / PI;
}

// ============================================================================
// REGISTRO
// ============================================================================
void empezarRegistro() {
  filasRegistradas = 0;
  marcaPendiente = MARCA_NADA;
  regRuedaUnica = ruedaUnica;
  inicioRegistro_ms = millis();
  ultimaFila_ms = 0;
  numeroCorrida = numeroCorrida + 1;
  if (memoriaOK) {
    memoria.putInt("corrida", numeroCorrida);   // asi no se repite el numero despues de apagar
  }
  registrando = true;
  Serial.printf("REGISTRO: empieza la corrida %d (tara = %.4f V, Kp = %.2f, Ki = %.2f)\n",
                numeroCorrida, ceroMedidoV, kpLazo, kiLazo);
}

void pararRegistro() {
  if (!registrando) {
    return;
  }
  registrando = false;
  Serial.printf("REGISTRO: corrida %d terminada, %d filas (%.1f s)\n", numeroCorrida, filasRegistradas,
                filasRegistradas * PERIODO_REGISTRO_MS / 1000.0);
}

// Cada 40 ms mientras se registra: mide la corriente y guarda una fila.
void guardarFila() {
  if (filasRegistradas >= FILAS_REGISTRO) {
    Serial.println("REGISTRO: memoria llena (60 s). Se para el registro.");
    pararRegistro();
    return;
  }
  medirCorriente();   // corriente fresca en cada fila; bateria e inclinacion, la ultima medida
  int f = filasRegistradas;
  regTiempo_ms[f] = millis() - inicioRegistro_ms;
  for (int i = 0; i < 4; i++) {
    regDuty[f][i] = motorDuty[i];
    regCuentas[f][i] = cuentasAcumuladas[i];
    regConsigna[f][i] = rpmConsigna[i] * POLARIDAD_MOTOR[0][i];   // + = adelante, como las rpm
  }
  regCorriente_A[f] = corrienteA;
  regVbat_V[f] = vbatV;
  regInclinacion[f] = inclinacionGrados;
  regMarca[f] = marcaPendiente;
  marcaPendiente = MARCA_NADA;
  filasRegistradas = filasRegistradas + 1;
}

// ============================================================================
// RAMPA LENTA (ver punto 11 del encabezado)
// ============================================================================
// objetivo_pct: hasta donde sube (1 a 100). Son % de PWM con el lazo apagado,
// o rpm con el lazo prendido. Devuelve el texto de respuesta para la pagina.
const char* empezarRampaLenta(int objetivo_pct) {
  if (objetivo_pct < 1 || objetivo_pct > 100) {
    return "Objetivo de la rampa fuera de rango: de 1 a 100";
  }
  if (rumboActual == SIN_RUMBO) {
    return "Primero elegir un rumbo en el circulo";
  }
  if (!motoresParados() || sentidoGiro != 0) {
    return "Primero parar los motores";
  }
  if (!servosLlegaron()) {
    return "Esperando que las ruedas lleguen. Volver a apretar en un momento.";
  }
  if (USAR_REGISTRO && !registrando) {
    empezarRegistro();
  }
  objetivoRampa_pct = objetivo_pct;
  rampaConLazo = lazoPrendido && !modo4WS;   // queda fijo hasta que termine la rampa
  dutyPedido = 0;
  velocidadPedida_pct = 0;
  sentidoTraccion = 1;        // hacia el rumbo
  rampaLenta = true;
  yaPatinoPrimera = false;
  yaPatinaronTodas = false;
  ultimoPasoRampaLenta_ms = millis();
  watchdogDisparado = false;
  actualizarObjetivoMotores();
  if (rampaConLazo) {
    Serial.printf("RAMPA LENTA de rpm: arranca, objetivo %d rpm\n", objetivoRampa_pct * RPM_AL_100 / 100);
  } else {
    Serial.printf("RAMPA LENTA de duty: arranca, objetivo %d %% de PWM\n", objetivoRampa_pct);
  }
  return "OK";
}

// Rampa de duty, cada 200 ms: sube una cuenta hasta el objetivo y ahi se queda.
void pasoRampaDuty() {
  int dutyObjetivo = objetivoRampa_pct * MOTOR_DUTY_MAX / 100;   // ej. 60 % -> 153 cuentas
  if (dutyPedido >= dutyObjetivo) {
    return;
  }
  dutyPedido = dutyPedido + 1;
  actualizarObjetivoMotores();
  if (dutyPedido == dutyObjetivo) {
    Serial.println("RAMPA LENTA: llego al objetivo. Se mantiene hasta PARAR.");
  }
}

// Rampa de rpm, cada 500 ms: sube 1 % (1 rpm) hasta el objetivo y ahi se queda.
void pasoRampaRpm() {
  if (velocidadPedida_pct >= objetivoRampa_pct) {
    return;
  }
  velocidadPedida_pct = velocidadPedida_pct + 1;
  // El lazo no usa el valor de dutyPedido, pero si el signo de motorObjetivo,
  // que sale de el (ver rpmObjetivo()): con dutyPedido en 0 no arrancaria.
  dutyPedido = velocidadPedida_pct * MOTOR_DUTY_MAX / 100;
  actualizarObjetivoMotores();
  if (velocidadPedida_pct == objetivoRampa_pct) {
    Serial.println("RAMPA LENTA: llego al objetivo. Se mantiene hasta PARAR.");
  }
}

// Cada 100 ms durante la rampa, despues de calcular las rpm: se fija si patino
// alguna rueda y deja la marca. No frena: la rampa sigue hasta el objetivo.
// Solo cuentan las ruedas que andan (selector).
void revisarPatinamiento() {
  int ruedasQueAndan = 0;
  int ruedasQuePatinan = 0;
  for (int i = 0; i < 4; i++) {
    if (ruedaAnda(i)) {
      ruedasQueAndan = ruedasQueAndan + 1;
      if (abs(rpmRueda[i]) > RPM_PATINA) {
        ruedasQuePatinan = ruedasQuePatinan + 1;
      }
    }
  }
  // El pedido de la rampa: rpm con el lazo, % de PWM sin el lazo.
  int pedido = dutyPedido * 100 / MOTOR_DUTY_MAX;
  const char* unidad = "% de PWM";
  if (rampaConLazo) {
    pedido = velocidadPedida_pct * RPM_AL_100 / 100;
    unidad = "rpm";
  }
  if (ruedasQuePatinan >= 1 && !yaPatinoPrimera) {
    yaPatinoPrimera = true;
    marcaPendiente = MARCA_PRIMERA_RUEDA;
    Serial.printf("RAMPA LENTA: PRIMERA RUEDA PATINA con %d %s, I = %.3f A\n", pedido, unidad, corrienteA);
  }
  if (ruedasQueAndan > 0 && ruedasQuePatinan == ruedasQueAndan && !yaPatinaronTodas) {
    yaPatinaronTodas = true;
    marcaPendiente = MARCA_TODAS;
    Serial.printf("RAMPA LENTA: TODAS PATINAN con %d %s, I = %.3f A. Sigue hasta el objetivo.\n", pedido, unidad, corrienteA);
  }
}

// ============================================================================
// DIRECCION: servos con rampa, desde el loop()
// ============================================================================
// Acerca un valor a su objetivo, como mucho "paso" cuentas.
// Ej.: actual 4915, objetivo 1638, paso 100 -> 4815.
int acercar(int actual, int objetivo, int paso) {
  if (actual < objetivo) {
    return min(actual + paso, objetivo);
  }
  if (actual > objetivo) {
    return max(actual - paso, objetivo);
  }
  return actual;
}

bool servosLlegaron() {
  for (int i = 0; i < 4; i++) {
    if (servoDuty[i] != servoObjetivo[i]) {
      return false;
    }
  }
  return true;
}

// Angulo del servo i para el rumbo actual, con la alineacion y SIN la
// compensacion del juego.
//   angulo de tabla = angulo del rumbo de la rueda + desplazamiento de alineacion
//   angulo del servo = espejado si el servo esta al reves
int gradosServoSinCompensar(int i) {
  int gradosTabla = gradosTablaParaRumbo(rumboDeRueda(i), i) + desplazamientoGrados[i];
  gradosTabla = constrain(gradosTabla, 0, 180);   // el servo no va mas alla
  return espejarSiHaceFalta(i, gradosTabla);
}

// Decide si cada rueda suma la compensacion del juego (punto 12 del encabezado).
// Solo cuando cambia el rumbo de la rueda: si se reenvia el mismo rumbo o se
// toca la alineacion, se mantiene lo decidido. Si no, al reenviar el mismo
// rumbo la rueda ya compensada "llegaria bajando" y se perderia la compensacion.
// Va ANTES de que se mueva nada: servoDuty todavia es la posicion de partida.
void decidirCompensacionJuego() {
  for (int i = 0; i < 4; i++) {
    int rumboRueda = rumboDeRueda(i);
    if (rumboRueda != rumboCompensadoRueda[i]) {
      rumboCompensadoRueda[i] = rumboRueda;
      compensacionGrados[i] = 0;
      // El servo tiene que SUBIR para llegar: viene de un rumbo de la izquierda.
      int dutyDestino = gradosADuty(gradosServoSinCompensar(i));
      if (rumboRueda == 0 && servoDuty[i] < dutyDestino) {
        compensacionGrados[i] = COMPENSACION_LLEGADA_GRADOS;
      }
    }
  }
}

// Calcula a donde tiene que ir cada servo segun el rumbo, el 4WS, la
// alineacion y la compensacion del juego. No mueve nada: lo hace
// pasoServos(), de a poco.
// La compensacion se suma en grados del servo, despues de espejar: corre el
// destino en el mismo sentido en que viene el servo.
void calcularObjetivoServos() {
  if (rumboActual == SIN_RUMBO) {
    return;   // sin rumbo, las ruedas se quedan donde estan
  }
  for (int i = 0; i < 4; i++) {
    int gradosServo = gradosServoSinCompensar(i) + compensacionGrados[i];
    gradosServo = constrain(gradosServo, 0, 180);   // el servo no va mas alla
    servoObjetivo[i] = gradosADuty(gradosServo);
  }
}

// Cada 100 ms. Cada servo avanza SERVO_PASO cuentas hacia su objetivo.
// Si el ultimo cambio de rumbo obligo a frenar, espera a que los motores
// esten en 0 antes de mover las ruedas (si no, arrastrarian de costado).
void pasoServos() {
  if (!girarEnMarchaPermitido && !motoresParados()) {
    return;
  }
  for (int i = 0; i < 4; i++) {
    int nuevoDuty = acercar(servoDuty[i], servoObjetivo[i], SERVO_PASO);
    if (nuevoDuty != servoDuty[i]) {
      escribirServo(i, nuevoDuty);
    }
  }
}

// Cambia el rumbo. Devuelve true si tuvo que frenar los motores.
//   - Misma mitad que antes y forzarFreno en false: gira en marcha.
//   - Cambio de mitad (o forzarFreno, o giro sobre el eje activo): frena.
bool orientarRuedas(int rumbo, bool forzarFreno) {
  bool habiaMovimiento = (sentidoTraccion != 0 || sentidoGiro != 0);

  bool enMarcha = true;
  if (forzarFreno) {
    enMarcha = false;
  }
  if (rumboActual == SIN_RUMBO) {
    enMarcha = false;
  } else if (esMitadDelantera(rumboActual) != esMitadDelantera(rumbo)) {
    enMarcha = false;   // cruza la costura o invierte el sentido de los motores
  }
  if (sentidoGiro != 0) {
    enMarcha = false;   // el giro sobre el eje solo vale con rumbo 90 o 270
  }

  if (!enMarcha) {
    pararTodo();
  }
  girarEnMarchaPermitido = enMarcha;
  rumboActual = rumbo;
  decidirCompensacionJuego();   // antes de calcular el objetivo: usa la posicion de partida
  calcularObjetivoServos();
  actualizarObjetivoMotores();   // si sigue en marcha, aplica la polaridad del rumbo nuevo

  // Angulo de tabla al que va cada rueda (con la alineacion incluida).
  int destinoTabla[4];
  for (int i = 0; i < 4; i++) {
    destinoTabla[i] = espejarSiHaceFalta(i, dutyAGrados(servoObjetivo[i]));
  }
  Serial.printf("Rumbo %d", rumbo);
  if (modo4WS) {
    Serial.print(" (4WS)");
  }
  Serial.printf(": tabla M1 %d, M2 %d, M3 %d, M4 %d grados",
                destinoTabla[0], destinoTabla[1], destinoTabla[2], destinoTabla[3]);
  for (int i = 0; i < 4; i++) {
    if (compensacionGrados[i] != 0) {
      Serial.printf(" [M%d %+d por juego]", i + 1, compensacionGrados[i]);
    }
  }
  if (habiaMovimiento && enMarcha) {
    Serial.println(" -> gira en marcha");
  } else if (habiaMovimiento) {
    Serial.println(" -> FRENA (cambio de mitad)");
  } else {
    Serial.println();
  }
  return habiaMovimiento && !enMarcha;
}

// ============================================================================
// SEGURIDAD
// ============================================================================
// Si un boton de traccion o de giro esta apretado y la pagina dejo de mandar
// comandos o pings por 1,5 s (WiFi caido, pestana cerrada, celular bloqueado),
// se frena.
void revisarWatchdog(unsigned long ahora) {
  if (sentidoTraccion == 0 && sentidoGiro == 0) {
    return;
  }
  if (ahora - ultimaSenalWeb_ms > WATCHDOG_MS) {
    Serial.println("WATCHDOG: 1.5 s sin senal de la pagina. Motores a 0.");
    watchdogDisparado = true;
    sentidoTraccion = 0;
    sentidoGiro = 0;
    rampaLenta = false;
    actualizarObjetivoMotores();
  }
}

// ============================================================================
// PAGINA WEB
// ============================================================================
const char HTML_INDEX[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>ERC Rover - ensayos</title>
<style>
  * { box-sizing: border-box; font-family: system-ui, sans-serif; }
  body { margin: 0; padding: 14px; background: #12151c; color: #e8edf5; text-align: center; }
  h2 { margin: 0 0 8px; font-size: 1rem; color: #9fb3c8; }
  .card { background: #1c222e; border-radius: 12px; padding: 12px; max-width: 360px; margin: 0 auto 12px; }
  button { border: none; border-radius: 12px; color: #fff; background: #2c374b;
           touch-action: none; user-select: none; -webkit-user-select: none; }
  #dial { width: 100%; max-width: 300px; touch-action: none; user-select: none; -webkit-user-select: none; }
  .fila { display: flex; gap: 8px; margin-bottom: 8px; }
  .fila button { flex: 1; padding: 20px 6px; font-size: 0.95rem; font-weight: 700; }
  .btn-ir { background: #1f8a5b; }
  .btn-rev { background: #2a66b8; }
  .btn-giro { background: #6c4bb5; }
  .fila button.apretado { filter: brightness(1.4); }
  .btn-stop { width: 100%; padding: 14px; font-size: 1rem; font-weight: 700; background: #d63031; }
  .btn-4ws { width: 100%; padding: 12px; font-size: 0.95rem; font-weight: 700; margin-bottom: 8px; }
  .btn-4ws.activo { background: #d68910; }
  input[type=range] { width: 100%; height: 34px; accent-color: #38a1ff; }
  .ruedas { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; font-size: 0.85rem; }
  .rueda { background: #141922; border-radius: 8px; padding: 6px; line-height: 1.5; }
  .alin { display: flex; align-items: center; gap: 6px; margin-bottom: 6px; }
  .alin span { flex: 1; text-align: left; font-size: 0.9rem; }
  .alin button { width: 52px; padding: 10px 0; font-size: 1rem; font-weight: 700; }
  .badge { font-size: 0.8rem; padding: 2px 8px; border-radius: 999px; background: #1f8a5b; }
  .badge.mal { background: #d63031; }
  .avisos { min-height: 1.2em; font-size: 0.85rem; color: #fdcb6e; margin: 6px 0 0; }
</style>
</head>
<body>
  <div class="card">
    <h2 id="tituloDial">Rumbo (arrastrar y soltar)</h2>
    <svg id="dial" viewBox="0 0 300 300">
      <circle cx="150" cy="150" r="110" fill="none" stroke="#2c374b" stroke-width="16"/>
      <g id="marcas"></g>
      <text x="150" y="18" fill="#9fb3c8" font-size="13" text-anchor="middle">frente</text>
      <text x="150" y="294" fill="#9fb3c8" font-size="13" text-anchor="middle">atras</text>
      <line id="aguja" x1="150" y1="150" x2="150" y2="40" stroke="#38a1ff" stroke-width="3"/>
      <circle id="perilla" cx="150" cy="40" r="13" fill="#38a1ff"/>
      <text id="rumboTxt" x="150" y="150" fill="#ffffff" font-size="30" font-weight="700" text-anchor="middle">--</text>
      <text id="rumboSub" x="150" y="174" fill="#9fb3c8" font-size="12" text-anchor="middle">sin elegir</text>
    </svg>
    <button id="btn4ws" class="btn-4ws">4WS: APAGADO</button>
  </div>

  <div class="card">
    <h2>Traccion (mantener apretado)</h2>
    <div class="fila">
      <button id="btnIr" class="btn-ir">HACIA EL RUMBO</button>
      <button id="btnRev" class="btn-rev">AL REVES</button>
    </div>
    <h2>Giro sobre su eje (rumbo 90 o 270, sin 4WS)</h2>
    <div class="fila">
      <button id="btnAnti" class="btn-giro">&#8634; ANTIHORARIO</button>
      <button id="btnHor" class="btn-giro">HORARIO &#8635;</button>
    </div>
    <button id="btnStop" class="btn-stop">STOP</button>
    <button id="btnLazo" class="btn-4ws" style="margin: 10px 0 0;">LAZO DE VELOCIDAD: APAGADO</button>
    <p id="avisoLazo" class="avisos"></p>
    <div style="margin-top: 10px;">
      Velocidad: <b id="velTxt">40</b> <span id="velUnidad">% de PWM</span>
      <input id="vel" type="range" min="0" max="39" step="1" value="27">
      <div style="font-size: 0.75rem; color: #9fb3c8;">1 a 25 % de a 1, despues de a 5</div>
    </div>
    <p id="aviso" class="avisos"></p>
  </div>

  <div class="card">
    <h2>AJUSTE DEL PI (lazo de velocidad)</h2>
    <div class="fila" style="justify-content: center; align-items: center;">
      <label>Kp <input id="inKp" type="number" min="0" max="10" step="0.1" inputmode="decimal" style="width: 80px; font-size: 1.1rem; padding: 8px;"></label>
      <label>Ki <input id="inKi" type="number" min="0" max="50" step="0.1" inputmode="decimal" style="width: 80px; font-size: 1.1rem; padding: 8px;"></label>
    </div>
    <button id="btnPI" class="btn-4ws">APLICAR</button>
    <p style="margin: 4px 0; font-size: 0.85rem;">En uso: Kp <b id="kpUso">--</b>, Ki <b id="kiUso">--</b><br>Al apagar el rover se pierden.</p>
    <p id="avisoPI" class="avisos"></p>
  </div>

  <div class="card">
    <h2>ENSAYO</h2>
    <div class="ruedas">
      <div class="rueda">M2 FL<br><b id="rpm2">--</b> rpm<br><span id="cta2">--</span></div>
      <div class="rueda">M1 FR<br><b id="rpm1">--</b> rpm<br><span id="cta1">--</span></div>
      <div class="rueda">M3 RL<br><b id="rpm3">--</b> rpm<br><span id="cta3">--</span></div>
      <div class="rueda">M4 RR<br><b id="rpm4">--</b> rpm<br><span id="cta4">--</span></div>
    </div>
    <p style="margin: 8px 0;">Inclinacion: <b id="incl" style="font-size: 1.3rem;">--</b> grados</p>
    <div class="fila">
      <button id="btnCeroEnc" style="padding: 12px 4px;">CERO ENCODERS</button>
      <button id="btnCeroIncl" style="padding: 12px 4px;">CERO INCLINACION</button>
    </div>
    <div style="margin: 8px 0;">
      Ruedas:
      <select id="selRuedas" style="font-size: 1rem; padding: 6px;">
        <option value="0">las 4</option>
        <option value="1">solo M1 FR</option>
        <option value="2">solo M2 FL</option>
        <option value="3">solo M3 RL</option>
        <option value="4">solo M4 RR</option>
      </select>
    </div>
    <div class="fila">
      <button id="btnRampa" class="btn-ir">RAMPA LENTA</button>
      <button id="btnPararRampa" class="btn-rev">PARAR</button>
    </div>
    <div style="margin: 8px 0;">
      Objetivo final de la rampa:
      <input id="inRampa" type="number" min="1" max="100" step="1" value="100" inputmode="numeric" style="width: 80px; font-size: 1.1rem; padding: 8px;">
      <span id="rampaUnidad">% de PWM</span>
      <div id="rampaAyuda" style="font-size: 0.75rem; color: #9fb3c8;"></div>
    </div>
    <p style="margin: 4px 0;">Pedido ahora: <b id="pedidoPct">--</b> <span id="pedidoUnidad">% de PWM</span></p>
    <h2>Registro</h2>
    <p style="margin: 4px 0;" id="regTxt">--</p>
    <div class="fila">
      <button id="btnRegEmpezar" class="btn-ir" style="padding: 14px 4px;">EMPEZAR</button>
      <button id="btnRegParar" class="btn-rev" style="padding: 14px 4px;">PARAR</button>
      <button id="btnRegMarca" class="btn-giro" style="padding: 14px 4px;">MARCA</button>
    </div>
    <button id="btnCsv" class="btn-stop" style="background: #2c374b;">BAJAR CSV</button>
    <p id="avisoEnsayo" class="avisos"></p>
  </div>

  <div class="card">
    <h2>Medicion (ADS1115, cada 500 ms)</h2>
    <div class="ruedas">
      <div class="rueda">Traccion<br><b id="mI" style="font-size: 1.3rem;">--</b> A</div>
      <div class="rueda">Bateria<br><b id="mV" style="font-size: 1.3rem;">--</b> V</div>
      <div class="rueda">AIN0 (sensor)<br><span id="mA0">--</span> V</div>
      <div class="rueda">AIN1 (divisor)<br><span id="mA1">--</span> V</div>
    </div>
    <p style="margin: 8px 0; font-size: 0.85rem;">Tara (cero del sensor): <b id="mCero">--</b> V</p>
    <button id="btnTara" class="btn-stop" style="background: #8a6d1f;">HACER TARA (motores parados)</button>
    <p id="avisoTara" class="avisos"></p>
  </div>

  <div class="card">
    <div style="margin-bottom: 8px;"><span id="badge" class="badge">Conectando</span></div>
    <div class="ruedas">
      <div class="rueda" id="r2">M2</div>
      <div class="rueda" id="r1">M1</div>
      <div class="rueda" id="r3">M3</div>
      <div class="rueda" id="r4">M4</div>
    </div>
  </div>

  <div class="card">
    <h2>Alineacion (con rumbo 0, ruedas rectas)</h2>
    <div class="alin"><button data-r="1" data-d="-1">-1</button><span>M1 FR: <b id="o1">--</b>&deg;</span><button data-r="1" data-d="1">+1</button></div>
    <div class="alin"><button data-r="2" data-d="-1">-1</button><span>M2 FL: <b id="o2">--</b>&deg;</span><button data-r="2" data-d="1">+1</button></div>
    <div class="alin"><button data-r="3" data-d="-1">-1</button><span>M3 RL: <b id="o3">--</b>&deg;</span><button data-r="3" data-d="1">+1</button></div>
    <div class="alin"><button data-r="4" data-d="-1">-1</button><span>M4 RR: <b id="o4">--</b>&deg;</span><button data-r="4" data-d="1">+1</button></div>
    <p id="avisoAlin" class="avisos"></p>
  </div>

<script>
  var vel = document.getElementById('vel');

  // El deslizador no da el porcentaje directo: da una posicion de 0 a 39, y
  // esta funcion la pasa a porcentaje en dos tramos, para tener ajuste fino
  // abajo, donde el rover arranca y se mueve despacio:
  //   posiciones  0 a 24 ->   1 a  25 %, de a 1 %
  //   posiciones 25 a 39 ->  30 a 100 %, de a 5 %  (25 + (p - 24) * 5)
  // Ej.: posicion 27 -> 40 %, el valor con el que arranca la pagina.
  // Al ESP32 se le manda el porcentaje, no la posicion.
  function porcentajeVel() {
    var posicion = parseInt(vel.value);
    if (posicion <= 24) return posicion + 1;
    return 25 + (posicion - 24) * 5;
  }
  var aviso = document.getElementById('aviso');
  var modo4ws = false;   // lo actualiza el estado que manda el ESP32

  // ================= CIRCULO DE RUMBO =================
  // Rumbo en grados, horario desde el frente (0 arriba, 90 derecha).
  var dial = document.getElementById('dial');
  var arrastrando = false;
  var rumboPerilla = -1;
  var ultimoEnvio_ms = 0;
  var ultimoRumboEnviado = -1;

  // Marcas cada 15 grados: largas en los 8 rumbos de la tabla, rojas en la
  // costura (derecha e izquierda).
  var marcas = document.getElementById('marcas');
  for (var g = 0; g < 360; g += 15) {
    var r = g * Math.PI / 180;
    var larga = (g % 45 === 0);
    var costura = (g % 180 === 90);
    var r1 = larga ? 96 : 102;
    var r2 = larga ? 124 : 118;
    var linea = document.createElementNS('http://www.w3.org/2000/svg', 'line');
    linea.setAttribute('x1', 150 + r1 * Math.sin(r));
    linea.setAttribute('y1', 150 - r1 * Math.cos(r));
    linea.setAttribute('x2', 150 + r2 * Math.sin(r));
    linea.setAttribute('y2', 150 - r2 * Math.cos(r));
    linea.setAttribute('stroke', costura ? '#e24b4a' : '#9fb3c8');
    linea.setAttribute('stroke-width', costura ? 4 : (larga ? 2.5 : 1));
    marcas.appendChild(linea);
  }

  // Texto grande del centro: el rumbo, o con 4WS la direccion con signo (+20, -15).
  function textoRumbo(rumbo) {
    if (!modo4ws) return rumbo + '°';
    var d = rumbo;
    if (d > 180) d = d - 360;
    if (d > 0) return '+' + d + '°';
    return d + '°';
  }

  function dibujarPerilla(rumbo, texto) {
    var r = rumbo * Math.PI / 180;
    var x = 150 + 110 * Math.sin(r);
    var y = 150 - 110 * Math.cos(r);
    document.getElementById('perilla').setAttribute('cx', x);
    document.getElementById('perilla').setAttribute('cy', y);
    document.getElementById('aguja').setAttribute('x2', x);
    document.getElementById('aguja').setAttribute('y2', y);
    document.getElementById('rumboTxt').textContent = textoRumbo(rumbo);
    document.getElementById('rumboSub').textContent = texto;
  }

  // Con 4WS el rumbo se limita a 45 grados de cada lado del frente (igual que en el ESP32).
  function limitar4ws(rumbo) {
    if (!modo4ws) return rumbo;
    if (rumbo > 45 && rumbo <= 180) return 45;
    if (rumbo > 180 && rumbo < 315) return 315;
    return rumbo;
  }

  // Convierte la posicion del dedo en un rumbo, redondeado de a 5 grados.
  function rumboDesdeDedo(e) {
    var caja = dial.getBoundingClientRect();
    var x = (e.clientX - caja.left) * 300 / caja.width - 150;
    var y = (e.clientY - caja.top) * 300 / caja.height - 150;
    var rumbo = Math.atan2(x, -y) * 180 / Math.PI;
    if (rumbo < 0) rumbo = rumbo + 360;
    return limitar4ws(Math.round(rumbo / 5) * 5 % 360);
  }

  // Manda el rumbo. Si el ESP32 contesta "FRENADO" (cambio de mitad), la
  // traccion se corto: se deja de mandar ping y hay que volver a apretar.
  function enviarRumbo(rumbo) {
    ultimoEnvio_ms = Date.now();
    ultimoRumboEnviado = rumbo;
    fetch('/api/rumbo?grados=' + rumbo)
      .then(function (r) { return r.text(); })
      .then(function (t) {
        if (t === 'OK') {
          aviso.textContent = '';
        } else {
          aviso.textContent = t;
          if (t.indexOf('FRENADO') === 0) olvidarMovimiento();
        }
      })
      .catch(function () {});
  }

  dial.addEventListener('pointerdown', function (e) {
    e.preventDefault();
    arrastrando = true;
    try { dial.setPointerCapture(e.pointerId); } catch (err) {}
    rumboPerilla = rumboDesdeDedo(e);
    dibujarPerilla(rumboPerilla, 'soltar para enviar');
  });
  dial.addEventListener('pointermove', function (e) {
    if (!arrastrando) return;
    rumboPerilla = rumboDesdeDedo(e);
    dibujarPerilla(rumboPerilla, 'soltar para enviar');
    // Con la traccion apretada, el rumbo se manda mientras se arrastra
    // (como mucho cada 200 ms) para poder doblar en marcha.
    if (sentidoActivo !== 0 && Date.now() - ultimoEnvio_ms > 200 && rumboPerilla !== ultimoRumboEnviado) {
      enviarRumbo(rumboPerilla);
    }
  });
  function soltarPerilla() {
    if (!arrastrando) return;
    arrastrando = false;
    enviarRumbo(rumboPerilla);
  }
  dial.addEventListener('pointerup', soltarPerilla);
  dial.addEventListener('pointercancel', soltarPerilla);

  // ================= 4WS =================
  document.getElementById('btn4ws').addEventListener('click', function () {
    var pedido = modo4ws ? 0 : 1;
    fetch('/api/4ws?on=' + pedido)
      .then(function (r) { return r.text(); })
      .then(function (t) { aviso.textContent = t; olvidarMovimiento(); })
      .catch(function () {});
  });

  // ================= LAZO DE VELOCIDAD =================
  // El boton pide lo contrario de lo que hay. El texto y el color no cambian
  // aca: los pone el estado que manda el ESP32, asi muestran lo que es de verdad.
  var lazoPrendido = false;
  document.getElementById('btnLazo').addEventListener('click', function () {
    var pedido = lazoPrendido ? 0 : 1;
    fetch('/api/lazo?on=' + pedido)
      .then(function (r) { return r.text(); })
      .then(function (t) { aviso.textContent = t; })
      .catch(function () { aviso.textContent = 'Sin respuesta del rover'; });
  });

  // ================= AJUSTE DEL PI =================
  var inKp = document.getElementById('inKp');
  var inKi = document.getElementById('inKi');
  var avisoPI = document.getElementById('avisoPI');
  var camposPICargados = false;   // los campos se llenan una sola vez, para no pisar lo que se escribe
  document.getElementById('btnPI').addEventListener('click', function () {
    // Un campo vacio o mal escrito llega como texto vacio.
    if (inKp.value === '' || inKi.value === '') {
      avisoPI.textContent = 'Escribir un numero en los dos campos';
      return;
    }
    fetch('/api/pi?kp=' + inKp.value + '&ki=' + inKi.value)
      .then(function (r) { return r.text(); })
      .then(function (t) { avisoPI.textContent = t; })
      .catch(function () { avisoPI.textContent = 'Sin respuesta del rover'; });
  });

  // ================= TRACCION Y GIRO =================
  // rutaActiva: '/api/traccion' o '/api/giro'. sentidoActivo: +1, -1 o 0.
  var rutaActiva = '';
  var sentidoActivo = 0;
  var timerPing = null;

  // Deja de mandar ping y olvida el movimiento (el ESP32 ya freno).
  function olvidarMovimiento() {
    sentidoActivo = 0;
    if (timerPing !== null) {
      clearInterval(timerPing);
      timerPing = null;
    }
  }

  function enviarMovimiento(ruta, s) {
    rutaActiva = ruta;
    sentidoActivo = s;
    fetch(ruta + '?sentido=' + s + '&vel=' + porcentajeVel())
      .then(function (r) { return r.text(); })
      .then(function (t) {
        if (t !== 'OK') {
          aviso.textContent = t;
          olvidarMovimiento();   // el ESP32 no lo acepto
        } else {
          aviso.textContent = '';
        }
      })
      .catch(function () {});
    // Mientras se mueve se manda un ping cada 400 ms: si el ESP32 deja de
    // recibirlo 1,5 s, frena solo.
    if (s !== 0 && timerPing === null) {
      timerPing = setInterval(function () { fetch('/api/ping').catch(function () {}); }, 400);
    }
    if (s === 0) olvidarMovimiento();
  }

  // En el ESP32, un 0 por cualquiera de las dos rutas frena todo.
  function pararMovimiento() {
    enviarMovimiento('/api/traccion', 0);
  }

  function botonMantener(id, ruta, s) {
    var boton = document.getElementById(id);
    boton.addEventListener('pointerdown', function (e) {
      e.preventDefault();
      try { boton.setPointerCapture(e.pointerId); } catch (err) {}
      boton.classList.add('apretado');
      enviarMovimiento(ruta, s);
    });
    function soltar() {
      if (!boton.classList.contains('apretado')) return;
      boton.classList.remove('apretado');
      if (rutaActiva === ruta && sentidoActivo === s) pararMovimiento();
    }
    boton.addEventListener('pointerup', soltar);
    boton.addEventListener('pointercancel', soltar);
  }
  botonMantener('btnIr', '/api/traccion', 1);
  botonMantener('btnRev', '/api/traccion', -1);
  botonMantener('btnAnti', '/api/giro', 1);    // +1 = antihorario
  botonMantener('btnHor', '/api/giro', -1);    // -1 = horario

  // STOP = freno de emergencia: el ESP32 pone los motores en 0 sin rampa.
  document.getElementById('btnStop').addEventListener('pointerdown', function (e) {
    e.preventDefault();
    olvidarMovimiento();
    fetch('/api/stop').catch(function () {});
    aviso.textContent = 'STOP: freno de emergencia';
  });

  vel.addEventListener('input', function () {
    document.getElementById('velTxt').textContent = porcentajeVel();
    // Durante la rampa lenta el duty lo maneja el ESP32: la barra no se manda.
    if (sentidoActivo !== 0 && rutaActiva !== 'rampa') enviarMovimiento(rutaActiva, sentidoActivo);
  });

  // Si la pestana se va a segundo plano (bloqueo del celular), se frena.
  document.addEventListener('visibilitychange', function () {
    if (document.hidden && sentidoActivo !== 0) pararMovimiento();
  });

  // ================= TARA =================
  // Pide al ESP32 que rehaga la tara. El ESP32 la rechaza si hay motores andando.
  var btnTara = document.getElementById('btnTara');
  var avisoTara = document.getElementById('avisoTara');
  btnTara.addEventListener('click', function () {
    btnTara.disabled = true;
    avisoTara.textContent = 'Midiendo tara...';
    fetch('/api/tara')
      .then(function (r) { return r.text(); })
      .then(function (t) { avisoTara.textContent = t; btnTara.disabled = false; })
      .catch(function () { avisoTara.textContent = 'Sin respuesta del rover'; btnTara.disabled = false; });
  });

  // ================= ENSAYO =================
  var avisoEnsayo = document.getElementById('avisoEnsayo');

  // Manda un pedido y muestra la respuesta del ESP32 en la tarjeta de ensayo.
  function pedirEnsayo(ruta) {
    fetch(ruta)
      .then(function (r) { return r.text(); })
      .then(function (t) { avisoEnsayo.textContent = t; })
      .catch(function () { avisoEnsayo.textContent = 'Sin respuesta del rover'; });
  }

  document.getElementById('btnCeroEnc').addEventListener('click', function () { pedirEnsayo('/api/cero?que=encoders'); });
  document.getElementById('btnCeroIncl').addEventListener('click', function () { pedirEnsayo('/api/cero?que=inclinacion'); });
  document.getElementById('selRuedas').addEventListener('change', function () { pedirEnsayo('/api/ruedas?n=' + this.value); });
  document.getElementById('btnRegEmpezar').addEventListener('click', function () { pedirEnsayo('/api/registro?accion=empezar'); });
  document.getElementById('btnRegParar').addEventListener('click', function () { pedirEnsayo('/api/registro?accion=parar'); });
  document.getElementById('btnRegMarca').addEventListener('click', function () { pedirEnsayo('/api/registro?accion=marca'); });

  // El CSV se baja abriendo la direccion: el navegador lo guarda como archivo.
  document.getElementById('btnCsv').addEventListener('click', function () {
    window.location.href = '/api/csv';
  });

  // Rampa lenta: mientras sube, la pagina manda ping (si no, el watchdog frena).
  document.getElementById('btnRampa').addEventListener('click', function () {
    // Solo enteros de 1 a 100. Un campo vacio da 0 y tampoco pasa.
    var objetivo = Number(document.getElementById('inRampa').value);
    if (!Number.isInteger(objetivo) || objetivo < 1 || objetivo > 100) {
      avisoEnsayo.textContent = 'Objetivo de la rampa: un numero entero de 1 a 100';
      return;
    }
    fetch('/api/ensayo?accion=rampa&objetivo=' + objetivo)
      .then(function (r) { return r.text(); })
      .then(function (t) {
        if (t !== 'OK') {
          avisoEnsayo.textContent = t;
          return;
        }
        avisoEnsayo.textContent = 'Rampa lenta en marcha, objetivo ' + objetivo;
        rutaActiva = 'rampa';
        sentidoActivo = 1;
        if (timerPing === null) {
          timerPing = setInterval(function () { fetch('/api/ping').catch(function () {}); }, 400);
        }
      })
      .catch(function () {});
  });
  document.getElementById('btnPararRampa').addEventListener('click', function () {
    pararMovimiento();   // sentido 0 frena todo, tambien la rampa
    avisoEnsayo.textContent = 'Parado';
  });

  // ================= ALINEACION =================
  // Cada boton tiene su rueda (data-r) y cuanto suma (data-d, en grados).
  var botonesAlin = document.querySelectorAll('.alin button');
  for (var k = 0; k < botonesAlin.length; k++) {
    botonesAlin[k].addEventListener('click', function () {
      var rueda = this.getAttribute('data-r');
      var delta = this.getAttribute('data-d');
      fetch('/api/alinear?rueda=' + rueda + '&delta=' + delta)
        .then(function (r) { return r.text(); })
        .then(function (t) { document.getElementById('avisoAlin').textContent = t; })
        .catch(function () {});
    });
  }

  // ================= ESTADO =================
  // Cada 500 ms se pide al ESP32 el rumbo, el estado de cada rueda y la medicion.
  setInterval(function () {
    var badge = document.getElementById('badge');
    fetch('/api/estado').then(function (r) { return r.json(); }).then(function (d) {
      if (d.wd) {
        badge.textContent = 'Corte WiFi';
        badge.className = 'badge mal';
      } else {
        badge.textContent = 'Conectado';
        badge.className = 'badge';
      }

      // 4WS
      modo4ws = d.ws4;
      var btn4ws = document.getElementById('btn4ws');
      btn4ws.textContent = modo4ws ? '4WS: PRENDIDO' : '4WS: APAGADO';
      btn4ws.className = modo4ws ? 'btn-4ws activo' : 'btn-4ws';
      document.getElementById('tituloDial').textContent =
        modo4ws ? 'Direccion 4WS (45 grados de cada lado)' : 'Rumbo (arrastrar y soltar)';

      // Lazo de velocidad: apagado, prendido o en pausa (con 4WS o rampa de duty).
      lazoPrendido = d.lazo;
      var textoLazo = 'APAGADO';
      if (d.lazo) textoLazo = d.lazoAnda ? 'PRENDIDO' : 'EN PAUSA (4WS o rampa de PWM)';
      var btnLazo = document.getElementById('btnLazo');
      btnLazo.textContent = 'LAZO DE VELOCIDAD: ' + textoLazo;
      btnLazo.className = d.lazo ? 'btn-4ws activo' : 'btn-4ws';
      document.getElementById('velUnidad').textContent = d.lazoAnda ? '% = rpm' : '% de PWM';
      document.getElementById('pedidoUnidad').textContent = d.lazoAnda ? 'rpm' : '% de PWM';
      // Que sube la rampa si se aprieta ahora: rpm con el lazo, PWM sin el lazo o con 4WS.
      var rampaDeRpm = d.lazo && !modo4ws;
      document.getElementById('rampaUnidad').textContent = rampaDeRpm ? 'rpm' : '% de PWM';
      document.getElementById('rampaAyuda').textContent = rampaDeRpm
        ? 'Lazo prendido: para el rover libre. Si patina marca y sigue.'
        : 'Lazo apagado o 4WS: para el rover anclado. Si patina marca y sigue: frenar con PARAR.';
      // Si una proteccion corto el lazo, el ESP32 ya freno: se deja de mandar ping.
      var avisoLazo = document.getElementById('avisoLazo');
      if (d.avisoLazo !== '' && avisoLazo.textContent === '') olvidarMovimiento();
      avisoLazo.textContent = d.avisoLazo;

      // Ganancias que esta usando el ESP32.
      document.getElementById('kpUso').textContent = d.kp.toFixed(2);
      document.getElementById('kiUso').textContent = d.ki.toFixed(2);
      if (!camposPICargados) {
        inKp.value = d.kp;
        inKi.value = d.ki;
        camposPICargados = true;
      }

      // La perilla muestra el rumbo real, salvo mientras se arrastra.
      if (!arrastrando && d.rumbo >= 0) {
        var texto = 'intermedio';
        if (d.rumbo % 45 === 0) texto = 'de la tabla';
        if (!modo4ws && (d.rumbo === 90 || d.rumbo === 270)) texto = 'de la tabla - giro disponible';
        if (modo4ws) texto = 'atras al reves';
        if (!d.llegaron) texto = 'ruedas moviendose...';
        dibujarPerilla(d.rumbo, texto);
      }

      // Medicion (ADS1115): convertido arriba, crudo abajo, y la tara.
      if (d.ads) {
        document.getElementById('mI').textContent = d.i.toFixed(3);
        document.getElementById('mV').textContent = d.vbat.toFixed(2);
        document.getElementById('mA0').textContent = d.ain0.toFixed(4);
        document.getElementById('mA1').textContent = d.ain1.toFixed(4);
        document.getElementById('mCero').textContent = d.cero.toFixed(4);
      } else {
        avisoTara.textContent = 'Sin medicion: el ADS1115 no contesto al arrancar';
      }

      // Ensayo: rpm, cuentas, inclinacion, registro y rampa.
      for (var e = 0; e < 4; e++) {
        document.getElementById('rpm' + (e + 1)).textContent = d.rpm[e].toFixed(1);
        document.getElementById('cta' + (e + 1)).textContent = d.cta[e] + ' cuentas';
      }
      document.getElementById('incl').textContent = d.mpu ? d.incl.toFixed(1) : 'sin MPU';
      document.getElementById('pedidoPct').textContent = d.pedidoPct;
      document.getElementById('selRuedas').value = d.unica;
      var reg = 'Corrida ' + d.corrida + ': ' + d.filas + ' de ' + d.filasMax + ' filas';
      document.getElementById('regTxt').textContent = d.reg ? 'REGISTRANDO - ' + reg : reg;
      // Si el ESP32 freno la rampa (STOP, watchdog o corte del lazo), se
      // dejan de mandar pings.
      if (rutaActiva === 'rampa' && !d.rampa) {
        olvidarMovimiento();
        rutaActiva = '';   // para avisar una sola vez
        avisoEnsayo.textContent = 'Rampa terminada';
      }

      for (var i = 0; i < 4; i++) {
        document.getElementById('r' + (i + 1)).innerHTML =
          '<b>M' + (i + 1) + '</b><br>tabla ' + d.servo[i] + '&deg;<br>motor ' + d.motor[i] + ' %';
        var o = d.ofs[i];
        document.getElementById('o' + (i + 1)).textContent = (o > 0 ? '+' : '') + o;
      }
    }).catch(function () {
      badge.textContent = 'Sin conexion';
      badge.className = 'badge mal';
    });
  }, 500);
</script>
</body>
</html>
)rawliteral";

// ============================================================================
// RESPUESTAS A LA PAGINA
//   /              -> la pagina
//   /api/rumbo     -> grados (0..359). Orienta las ruedas (con 4WS: direccion).
//   /api/4ws       -> on (1 prende, 0 apaga). Frena los motores.
//   /api/lazo      -> on (1 prende, 0 apaga) el lazo de velocidad. No frena.
//   /api/pi        -> kp y ki: ganancias del lazo. Quedan en RAM.
//   /api/traccion  -> sentido (+1 hacia el rumbo, -1 al reves, 0 parar) y vel (%)
//   /api/giro      -> sentido (+1 antihorario, -1 horario, 0 parar) y vel (%)
//   /api/alinear   -> rueda (1..4) y delta (+1 / -1 grado). Lo guarda en memoria.
//   /api/stop      -> freno de emergencia: motores a 0 sin rampa
//   /api/ping      -> "sigo aca": la pagina lo manda cada 400 ms mientras hay movimiento
//   /api/estado    -> rumbo, ruedas, alineacion y mediciones en JSON, cada 500 ms
//   /api/tara      -> rehace la tara del sensor de corriente (solo con motores parados)
//   /api/ensayo    -> accion=rampa y objetivo (1..100): arranca la rampa lenta
//   /api/registro  -> accion=empezar, parar o marca
//   /api/csv       -> descarga el registro (con registro y motores parados)
//   /api/ruedas    -> n = 0 (las 4) o 1..4 (solo esa rueda)
//   /api/cero      -> que=encoders o que=inclinacion
// Un sentido 0 por /api/traccion o por /api/giro frena todo (tambien la rampa lenta).
// ============================================================================
void atenderPagina() {
  server.send(200, "text/html", HTML_INDEX);
}

void atenderRumbo() {
  int rumbo = server.arg("grados").toInt();
  rumbo = ((rumbo % 360) + 360) % 360;   // cualquier numero queda entre 0 y 359
  if (modo4WS) {
    rumbo = limitarRumbo4WS(rumbo);
  }
  bool frenado = orientarRuedas(rumbo, false);
  ultimaSenalWeb_ms = millis();
  if (frenado) {
    server.send(200, "text/plain", "FRENADO: cambio de mitad (cruza 90/270 o invierte). Soltar y volver a apretar la traccion.");
  } else {
    server.send(200, "text/plain", "OK");
  }
}

void atender4WS() {
  bool pedido = (server.arg("on").toInt() == 1);
  if (pedido == modo4WS) {
    server.send(200, "text/plain", "Sin cambios");
    return;
  }
  // Cambia la geometria de las ruedas de atras: se frena siempre.
  pararTodo();
  modo4WS = pedido;
  Serial.printf("4WS %s\n", modo4WS ? "PRENDIDO" : "APAGADO");
  if (rumboActual != SIN_RUMBO) {
    int rumbo = rumboActual;
    if (modo4WS) {
      rumbo = limitarRumbo4WS(rumbo);
    }
    orientarRuedas(rumbo, true);
  }
  if (modo4WS) {
    server.send(200, "text/plain", "4WS prendido: el circulo es la direccion (45 grados de cada lado)");
  } else {
    server.send(200, "text/plain", "4WS apagado");
  }
}

// /api/lazo?on=1 | 0. Se puede usar con el rover andando, salvo en la rampa lenta.
void atenderLazo() {
  // Cambiarlo a mitad de la rampa mezclaria la rampa de duty con la de rpm.
  if (rampaLenta) {
    server.send(200, "text/plain", "Primero parar la rampa lenta");
    return;
  }
  bool pedido = (server.arg("on").toInt() == 1);
  if (!pedido) {
    lazoPrendido = false;   // pasoMotores() sigue desde el duty que haya
    Serial.println("Lazo de velocidad APAGADO");
    server.send(200, "text/plain", "Lazo apagado: el deslizador es % de PWM");
    return;
  }
  if (!USAR_LAZO_VELOCIDAD) {
    server.send(200, "text/plain", "Lazo deshabilitado (USAR_LAZO_VELOCIDAD en 0)");
    return;
  }
  // Sin encoder, el lazo veria 0 rpm y mandaria el PWM al maximo.
  for (int i = 0; i < 4; i++) {
    if (!encoderOK[i]) {
      Serial.printf("Lazo no se prende: el encoder %d no arranco\n", i + 1);
      server.send(200, "text/plain", "No se puede prender: fallo un encoder al arrancar. Ver el monitor serie.");
      return;
    }
  }
  avisoLazo[0] = '\0';   // borra el aviso del corte anterior
  lazoPrendido = true;
  Serial.println("Lazo de velocidad PRENDIDO");
  server.send(200, "text/plain", "Lazo prendido: el deslizador es rpm");
}

// /api/pi?kp=1.0&ki=5.0 -> cambia las ganancias, tambien con el rover andando.
// Si algun valor esta fuera de rango no se cambia ninguno.
void atenderPI() {
  // toFloat() devuelve 0 si falta el dato: sin esta revision se apagaria el PI.
  if (server.arg("kp").length() == 0 || server.arg("ki").length() == 0) {
    server.send(200, "text/plain", "Faltan Kp o Ki: no se cambio nada");
    return;
  }
  float kpNuevo = server.arg("kp").toFloat();
  float kiNuevo = server.arg("ki").toFloat();
  bool kpValido = (kpNuevo >= 0 && kpNuevo <= KP_MAXIMO);
  bool kiValido = (kiNuevo >= 0 && kiNuevo <= KI_MAXIMO);
  char texto[100];
  if (!kpValido || !kiValido) {
    snprintf(texto, sizeof(texto), "Fuera de rango: Kp de 0 a %.0f, Ki de 0 a %.0f. No se cambio nada.",
             KP_MAXIMO, KI_MAXIMO);
    server.send(200, "text/plain", texto);
    return;
  }
  kpLazo = kpNuevo;
  kiLazo = kiNuevo;
  snprintf(texto, sizeof(texto), "Aplicado: Kp = %.2f, Ki = %.2f", kpLazo, kiLazo);
  Serial.println(texto);
  server.send(200, "text/plain", texto);
}

void atenderTraccion() {
  int sentido       = constrain(server.arg("sentido").toInt(), -1, 1);
  int velocidad_pct = constrain(server.arg("vel").toInt(), 0, 100);
  ultimaSenalWeb_ms = millis();
  watchdogDisparado = false;
  rampaLenta = false;   // la traccion manual reemplaza a la rampa lenta
  velocidadPedida_pct = velocidad_pct;
  dutyPedido = velocidad_pct * MOTOR_DUTY_MAX / 100;   // ej. 40 % -> 102 cuentas

  if (sentido == 0) {
    pararTodo();
    server.send(200, "text/plain", "OK");
    return;
  }
  if (rumboActual == SIN_RUMBO) {
    Serial.println("Traccion ignorada: primero elegir un rumbo en el circulo.");
    server.send(200, "text/plain", "Primero elegir un rumbo en el circulo");
    return;
  }
  if (!girarEnMarchaPermitido && !servosLlegaron()) {
    server.send(200, "text/plain", "Esperando que las ruedas lleguen. Volver a apretar en un momento.");
    return;
  }
  if (sentido != sentidoTraccion) {
    Serial.printf("Traccion: %d (1 = hacia el rumbo, -1 = al reves), %d %%\n", sentido, velocidad_pct);
  }
  sentidoGiro = 0;
  sentidoTraccion = sentido;
  actualizarObjetivoMotores();
  server.send(200, "text/plain", "OK");
}

void atenderGiro() {
  int sentido       = constrain(server.arg("sentido").toInt(), -1, 1);
  int velocidad_pct = constrain(server.arg("vel").toInt(), 0, 100);
  ultimaSenalWeb_ms = millis();
  watchdogDisparado = false;
  rampaLenta = false;
  velocidadPedida_pct = velocidad_pct;
  dutyPedido = velocidad_pct * MOTOR_DUTY_MAX / 100;

  if (sentido == 0) {
    pararTodo();
    server.send(200, "text/plain", "OK");
    return;
  }
  if (!giroPermitido()) {
    Serial.println("Giro ignorado: solo con rumbo 90 o 270 y sin 4WS.");
    server.send(200, "text/plain", "El giro solo funciona con rumbo 90 o 270 y sin 4WS");
    return;
  }
  if (!servosLlegaron()) {
    server.send(200, "text/plain", "Esperando que las ruedas lleguen. Volver a apretar en un momento.");
    return;
  }
  if (sentido != sentidoGiro) {
    if (sentido == GIRO_ANTIHORARIO) {
      Serial.printf("Giro ANTIHORARIO, %d %%\n", velocidad_pct);
    } else {
      Serial.printf("Giro HORARIO, %d %%\n", velocidad_pct);
    }
  }
  sentidoTraccion = 0;
  sentidoGiro = sentido;
  actualizarObjetivoMotores();
  server.send(200, "text/plain", "OK");
}

// Suma o resta 1 grado de alineacion a una rueda y lo guarda.
// El servo se mueve en el proximo paso de pasoServos(), no aca: asi nunca se
// escribe un servo mas seguido que cada 100 ms.
void atenderAlinear() {
  int rueda = server.arg("rueda").toInt();   // 1 .. 4
  int delta = constrain(server.arg("delta").toInt(), -1, 1);
  if (rueda < 1 || rueda > 4) {
    server.send(200, "text/plain", "Rueda invalida");
    return;
  }
  int i = rueda - 1;
  desplazamientoGrados[i] = constrain(desplazamientoGrados[i] + delta,
                                      -DESPLAZAMIENTO_MAX_GRADOS, DESPLAZAMIENTO_MAX_GRADOS);
  if (memoriaOK) {
    memoria.putInt(CLAVE_ALINEACION[i], desplazamientoGrados[i]);
  }
  Serial.printf("Alineacion servo %d (%s): %+d grados\n", rueda, NOMBRE_RUEDA[i], desplazamientoGrados[i]);

  if (rumboActual == SIN_RUMBO) {
    orientarRuedas(0, true);   // sin rumbo elegido: se ponen rectas para alinear
  } else {
    calcularObjetivoServos();
  }

  char texto[64];
  snprintf(texto, sizeof(texto), "M%d: %+d grados (guardado)", rueda, desplazamientoGrados[i]);
  server.send(200, "text/plain", texto);
}

// Rehace la tara desde la pagina. Solo con los motores parados: si no, el
// "cero" incluiria la corriente de los motores y todas las mediciones quedarian corridas.
// Tarda ~1 s (10 lecturas de 100 ms); mientras tanto la pagina no se atiende.
void atenderTara() {
  if (!adsOK) {
    server.send(200, "text/plain", "Tara imposible: el ADS1115 no contesto al arrancar");
    return;
  }
  if (sentidoTraccion != 0 || sentidoGiro != 0 || !motoresParados()) {
    Serial.println("Tara ignorada: hay motores andando.");
    server.send(200, "text/plain", "Tara ignorada: primero parar los motores");
    return;
  }
  Serial.println("Tara pedida desde la pagina");
  medirTara();
  char texto[64];
  snprintf(texto, sizeof(texto), "Tara OK: cero = %.4f V", ceroMedidoV);
  server.send(200, "text/plain", texto);
}

void atenderStop() {
  frenoDeEmergencia();
  server.send(200, "text/plain", "OK");
}

// /api/ensayo?accion=rampa&objetivo=60 -> arranca la rampa lenta hasta 60 (% de
// PWM, o rpm con el lazo). Para pararla: /api/traccion con sentido 0, o STOP.
void atenderEnsayo() {
  ultimaSenalWeb_ms = millis();
  String accion = server.arg("accion");
  if (accion == "rampa") {
    server.send(200, "text/plain", empezarRampaLenta(server.arg("objetivo").toInt()));
    return;
  }
  server.send(200, "text/plain", "Accion desconocida");
}

// /api/registro?accion=empezar | parar | marca
void atenderRegistro() {
  String accion = server.arg("accion");
  if (!USAR_REGISTRO) {
    server.send(200, "text/plain", "Registro apagado (USAR_REGISTRO en 0)");
    return;
  }
  if (accion == "empezar") {
    empezarRegistro();
    server.send(200, "text/plain", "Registrando");
    return;
  }
  if (accion == "parar") {
    pararRegistro();
    server.send(200, "text/plain", "Registro parado. Ya se puede bajar el CSV.");
    return;
  }
  if (accion == "marca") {
    marcaPendiente = MARCA_MANUAL;
    Serial.println("REGISTRO: marca manual");
    server.send(200, "text/plain", "Marca puesta");
    return;
  }
  server.send(200, "text/plain", "Accion desconocida");
}

// True si la rueda i andaba en la fila f: tenia PWM, o el lazo le pedia rpm.
// (Con el lazo, una rueda que anda puede tener duty 0 un instante.)
bool andabaEnFila(int f, int i) {
  return regDuty[f][i] != 0 || regConsigna[f][i] != 0;
}

// Promedio del duty, sin signo y de 0 a 1, de las ruedas que andaban en la
// fila f. Con las 4 andando es el promedio de los 4. 0 = no andaba ninguna.
float dutyPromedioFila(int f) {
  int suma = 0;
  int ruedas = 0;
  for (int i = 0; i < 4; i++) {
    if (andabaEnFila(f, i)) {
      suma = suma + abs(regDuty[f][i]);
      ruedas = ruedas + 1;
    }
  }
  if (ruedas == 0) {
    return 0;
  }
  return suma / (float)ruedas / MOTOR_DUTY_MAX;
}

// Texto de la columna estado_Imotor (ver punto 14 del encabezado).
const char* estadoImotorFila(int f) {
  float promedio = dutyPromedioFila(f);
  if (promedio == 0) {
    return "PARADO";
  }
  if (promedio < DUTY_MINIMO_IMOTOR) {
    return "D_BAJO";
  }
  int menor = MOTOR_DUTY_MAX;
  int mayor = 0;
  for (int i = 0; i < 4; i++) {
    if (andabaEnFila(f, i)) {
      menor = min(menor, abs(regDuty[f][i]));
      mayor = max(mayor, abs(regDuty[f][i]));
    }
  }
  if (menor == mayor) {
    return "D_IGUAL";
  }
  return "D_PROMEDIO";
}

// Metros que rodaron las ruedas entre dos filas: vueltas * PI * diametro.
// Promedia las 4, o usa solo la elegida en el selector.
float metrosEntreFilas(int desde, int hasta) {
  float vueltas = 0;
  for (int i = 0; i < 4; i++) {
    float vueltasRueda = (regCuentas[hasta][i] - regCuentas[desde][i]) / (float)CUENTAS_POR_VUELTA;
    if (regRuedaUnica == 0) {
      vueltas = vueltas + vueltasRueda / 4;
    } else if (i == regRuedaUnica - 1) {
      vueltas = vueltasRueda;
    }
  }
  return vueltas * PI * DIAMETRO_RUEDA_M;
}

// /api/csv -> descarga el registro como archivo corrida_N.csv.
// Se arma y se manda de a bloques de ~1,5 kB, porque el archivo entero
// (1500 filas, ~150 kB) no entra de una vez en la RAM libre.
// Mientras se manda, el loop() no corre: por eso se pide motores parados.
void atenderCsv() {
  if (registrando || !motoresParados()) {
    server.send(200, "text/plain", "Primero parar el registro y los motores");
    return;
  }
  if (filasRegistradas == 0) {
    server.send(200, "text/plain", "No hay nada registrado");
    return;
  }
  char nombreArchivo[64];
  snprintf(nombreArchivo, sizeof(nombreArchivo), "attachment; filename=\"corrida_%d.csv\"", numeroCorrida);
  server.sendHeader("Content-Disposition", nombreArchivo);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);   // largo desconocido: se manda en partes
  server.send(200, "text/csv", "");

  String bloque = "t_ms,D1_pct,D2_pct,D3_pct,D4_pct,cuentas1,cuentas2,cuentas3,cuentas4,"
                  "rpm1,rpm2,rpm3,rpm4,I_A,Vbat_V,incl_grados,marca,"
                  "consigna1,consigna2,consigna3,consigna4,"
                  "Imotor_A,estado_Imotor,v_ms,dist_m\n";
  for (int f = 0; f < filasRegistradas; f++) {
    // rpm de cada rueda entre esta fila y la anterior (en la primera, 0)
    float rpm[4] = {0, 0, 0, 0};
    if (f > 0) {
      float minutos = (regTiempo_ms[f] - regTiempo_ms[f - 1]) / 60000.0;
      for (int i = 0; i < 4; i++) {
        float vueltas = (regCuentas[f][i] - regCuentas[f - 1][i]) / (float)CUENTAS_POR_VUELTA;
        rpm[i] = vueltas / minutos;
      }
    }

    // Columnas calculadas. Imotor_A queda vacia si no se puede calcular.
    float promedioD = dutyPromedioFila(f);
    char textoImotor[16] = "";
    if (promedioD >= DUTY_MINIMO_IMOTOR) {
      snprintf(textoImotor, sizeof(textoImotor), "%.3f", regCorriente_A[f] / promedioD);
    }
    float velocidad_ms = 0;   // en la primera fila no hay anterior: 0
    if (f > 0) {
      float segundos = (regTiempo_ms[f] - regTiempo_ms[f - 1]) / 1000.0;
      velocidad_ms = metrosEntreFilas(f - 1, f) / segundos;
    }

    char linea[320];
    snprintf(linea, sizeof(linea),
             "%lu,%.1f,%.1f,%.1f,%.1f,%ld,%ld,%ld,%ld,%.1f,%.1f,%.1f,%.1f,%.3f,%.2f,%.1f,%d,%d,%d,%d,%d,%s,%s,%.3f,%.3f\n",
             regTiempo_ms[f],
             regDuty[f][0] * 100.0 / MOTOR_DUTY_MAX, regDuty[f][1] * 100.0 / MOTOR_DUTY_MAX,
             regDuty[f][2] * 100.0 / MOTOR_DUTY_MAX, regDuty[f][3] * 100.0 / MOTOR_DUTY_MAX,
             regCuentas[f][0], regCuentas[f][1], regCuentas[f][2], regCuentas[f][3],
             rpm[0], rpm[1], rpm[2], rpm[3],
             regCorriente_A[f], regVbat_V[f], regInclinacion[f], regMarca[f],
             regConsigna[f][0], regConsigna[f][1], regConsigna[f][2], regConsigna[f][3],
             textoImotor, estadoImotorFila(f), velocidad_ms, metrosEntreFilas(0, f));
    bloque += linea;
    if (bloque.length() > 1500) {
      server.sendContent(bloque);
      bloque = "";
    }
  }
  server.sendContent(bloque);
  server.sendContent("");   // parte vacia = fin del archivo
  Serial.printf("CSV de la corrida %d enviado (%d filas)\n", numeroCorrida, filasRegistradas);
}

// /api/ruedas?n=0..4 -> 0 = andan las 4; 1..4 = solo esa rueda. Con motores parados.
void atenderRuedas() {
  int n = server.arg("n").toInt();
  if (n < 0 || n > 4) {
    server.send(200, "text/plain", "Valor invalido");
    return;
  }
  if (!motoresParados() || rampaLenta) {
    server.send(200, "text/plain", "Primero parar los motores");
    return;
  }
  ruedaUnica = n;
  if (n == 0) {
    Serial.println("Ruedas: andan las 4");
    server.send(200, "text/plain", "Andan las 4 ruedas");
  } else {
    Serial.printf("Ruedas: solo M%d (%s)\n", n, NOMBRE_RUEDA[n - 1]);
    server.send(200, "text/plain", "Anda una sola rueda");
  }
}

// /api/cero?que=encoders | inclinacion
void atenderCero() {
  String que = server.arg("que");
  if (que == "encoders") {
    ponerEncodersEnCero();
    server.send(200, "text/plain", "Encoders en cero");
    return;
  }
  if (que == "inclinacion") {
    if (!mpuOK) {
      server.send(200, "text/plain", "El MPU6050 no contesto al arrancar");
      return;
    }
    ponerInclinacionEnCero();
    server.send(200, "text/plain", "Inclinacion en cero");
    return;
  }
  server.send(200, "text/plain", "Valor invalido");
}

void atenderPing() {
  ultimaSenalWeb_ms = millis();
  server.send(200, "text/plain", "OK");
}

void atenderEstado() {
  const char* textoWatchdog = "false";
  if (watchdogDisparado) {
    textoWatchdog = "true";
  }
  const char* textoADS = "false";
  if (adsOK) {
    textoADS = "true";
  }
  const char* texto4WS = "false";
  if (modo4WS) {
    texto4WS = "true";
  }
  const char* textoLlegaron = "false";
  if (servosLlegaron()) {
    textoLlegaron = "true";
  }

  // Porcentaje con signo: positivo = ADELANTE, negativo = ATRAS
  int motorPct[4];
  for (int i = 0; i < 4; i++) {
    motorPct[i] = motorDuty[i] * 100 / MOTOR_DUTY_MAX;
  }

  const char* textoMPU = "false";
  if (mpuOK) {
    textoMPU = "true";
  }
  const char* textoRegistro = "false";
  if (registrando) {
    textoRegistro = "true";
  }
  const char* textoRampa = "false";
  if (rampaLenta) {
    textoRampa = "true";
  }

  const char* textoLazo = "false";
  if (lazoPrendido) {
    textoLazo = "true";
  }
  const char* textoLazoAnda = "false";
  if (lazoTrabaja()) {
    textoLazoAnda = "true";
  }

  // Lo que se pide ahora: rpm si el lazo trabaja (1 % = 1 rpm), si no % de PWM.
  int pedidoPct = dutyPedido * 100 / MOTOR_DUTY_MAX;
  if (lazoTrabaja()) {
    pedidoPct = velocidadPedida_pct * RPM_AL_100 / 100;
  }

  // Medicion: valores convertidos (i, vbat), crudos (ain0, ain1) y la tara (cero), en V o A.
  // Ensayo: rpm y cuentas de cada rueda, inclinacion, registro, rampa y selector de ruedas.
  char json[1200];
  snprintf(json, sizeof(json),
    "{\"wd\":%s,\"rumbo\":%d,\"ws4\":%s,\"llegaron\":%s,"
    "\"servo\":[%d,%d,%d,%d],"
    "\"ofs\":[%d,%d,%d,%d],"
    "\"motor\":[%d,%d,%d,%d],"
    "\"ads\":%s,\"i\":%.3f,\"vbat\":%.2f,"
    "\"ain0\":%.4f,\"ain1\":%.4f,\"cero\":%.4f,"
    "\"rpm\":[%.1f,%.1f,%.1f,%.1f],\"cta\":[%ld,%ld,%ld,%ld],"
    "\"mpu\":%s,\"incl\":%.1f,"
    "\"reg\":%s,\"filas\":%d,\"filasMax\":%d,\"corrida\":%d,"
    "\"rampa\":%s,\"pedidoPct\":%d,\"unica\":%d,"
    "\"lazo\":%s,\"lazoAnda\":%s,\"avisoLazo\":\"%s\","
    "\"kp\":%.2f,\"ki\":%.2f}",
    textoWatchdog, rumboActual, texto4WS, textoLlegaron,
    gradosTablaActual(0), gradosTablaActual(1), gradosTablaActual(2), gradosTablaActual(3),
    desplazamientoGrados[0], desplazamientoGrados[1], desplazamientoGrados[2], desplazamientoGrados[3],
    motorPct[0], motorPct[1], motorPct[2], motorPct[3],
    textoADS, corrienteA, vbatV,
    ain0V, ain1V, ceroMedidoV,
    rpmRueda[0], rpmRueda[1], rpmRueda[2], rpmRueda[3],
    cuentasAcumuladas[0], cuentasAcumuladas[1], cuentasAcumuladas[2], cuentasAcumuladas[3],
    textoMPU, inclinacionGrados,
    textoRegistro, filasRegistradas, FILAS_REGISTRO, numeroCorrida,
    textoRampa, pedidoPct, ruedaUnica,
    textoLazo, textoLazoAnda, avisoLazo,
    kpLazo, kiLazo);
  server.send(200, "application/json", json);
}

// Ajustes de radio para una banda de 2,4 GHz saturada. Van despues de softAP():
// antes de eso la radio todavia no esta arrancada y los ajustes no se aplican.
void ajustarRadio() {
  // Sin ahorro de energia: la radio no se duerme entre paquetes y baja la latencia.
  WiFi.setSleep(false);
  Serial.println("WiFi: ahorro de energia apagado");

  bool okPotencia = WiFi.setTxPower(AP_POTENCIA);
  if (okPotencia) {
    Serial.printf("WiFi: potencia de transmision %.1f dBm OK\n", WiFi.getTxPower() / 4.0);   // getTxPower() da cuartos de dBm
  } else {
    Serial.println("WiFi: FALLA al fijar la potencia de transmision");
  }

  // Canal de 20 MHz en vez de 40: ocupa la mitad del espectro, choca con menos
  // redes vecinas. Para mandar comandos de control sobra.
  esp_err_t resultado = esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT20);
  if (resultado == ESP_OK) {
    Serial.println("WiFi: ancho de canal 20 MHz OK");
  } else {
    Serial.printf("WiFi: FALLA al fijar el ancho de canal en 20 MHz (error %d)\n", (int)resultado);
  }
}

void configurarWiFi() {
  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP(AP_SSID, AP_PASS, AP_CANAL);   // 3er parametro = canal
  if (ok) {
    Serial.printf("WiFi AP: OK -> red %s, clave %s, canal %d, entrar a http://%s\n", AP_SSID, AP_PASS,
                  AP_CANAL, WiFi.softAPIP().toString().c_str());
  } else {
    Serial.println("WiFi AP: FALLA en softAP. Revisar que la clave tenga al menos 8 caracteres.");
  }
  ajustarRadio();

  server.on("/", atenderPagina);
  server.on("/api/rumbo", atenderRumbo);
  server.on("/api/4ws", atender4WS);
  server.on("/api/lazo", atenderLazo);
  server.on("/api/pi", atenderPI);
  server.on("/api/traccion", atenderTraccion);
  server.on("/api/giro", atenderGiro);
  server.on("/api/alinear", atenderAlinear);
  server.on("/api/stop", atenderStop);
  server.on("/api/ping", atenderPing);
  server.on("/api/estado", atenderEstado);
  server.on("/api/tara", atenderTara);
  server.on("/api/ensayo", atenderEnsayo);
  server.on("/api/registro", atenderRegistro);
  server.on("/api/csv", atenderCsv);
  server.on("/api/ruedas", atenderRuedas);
  server.on("/api/cero", atenderCero);
  server.begin();
  Serial.println("Servidor web: OK en el puerto 80");
}

// ============================================================================
// SETUP Y LOOP
// ============================================================================
void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("==============================================");
  Serial.println("  ERC Rover - ENSAYOS CON LAZO DE VELOCIDAD");
  Serial.println("==============================================");
  imprimirCausaReinicio();
  imprimirTablaCalibracion();
  abrirMemoria();     // antes que los servos: hay que saber donde quedaron
  leerAlineacion();
  Serial.printf("Compensacion del juego: %+d grados del servo al llegar a rumbo 0 subiendo (desde la izquierda)\n",
                COMPENSACION_LLEGADA_GRADOS);
  if (memoriaOK) {
    numeroCorrida = memoria.getInt("corrida", 0);   // 0 si nunca se registro nada
  }
  Serial.printf("Ultima corrida registrada: %d\n", numeroCorrida);

  // Orden: primero servos sin pulso y motores frenados, despues cada servo
  // recibe su posicion guardada (de a uno), y recien al final el WiFi (su
  // arranque es otro pico de corriente).
  if (USAR_SERVOS) {
    configurarServos();
  }
  if (USAR_MOTORES) {
    configurarMotores();
  }
  ponerServosEnPosicionInicial();

  // Tara con los motores todavia parados, y antes del WiFi para que el pico
  // de corriente de su arranque no caiga en medio.
  configurarADS();    // tambien arranca el bus I2C, que usa el MPU
  medirTara();
  medirBateria();

  if (USAR_MPU) {
    configurarMPU();
  }
  if (USAR_ENCODERS) {
    configurarEncoders();
  }
  if (USAR_REGISTRO) {
    Serial.printf("Registro: %d filas cada %lu ms (%lu s como maximo)\n", FILAS_REGISTRO,
                  PERIODO_REGISTRO_MS, FILAS_REGISTRO * PERIODO_REGISTRO_MS / 1000);
  }

  Serial.printf("Lazo de velocidad: APAGADO al arrancar. Kp = %.2f, Ki = %.2f, 100 %% = %d rpm, cada %lu ms\n",
                kpLazo, kiLazo, RPM_AL_100, PERIODO_LAZO_MS);

  configurarWiFi();

  ultimoPasoLazo_ms = millis();
  instanteLazo_us = micros();
  instanteRpm_us = micros();
  ultimoPasoControl_ms = millis();
  ultimoPasoServos_ms = millis();
  ultimaMedicion_ms = millis();
  ultimoCalculoRpm_ms = millis();
  Serial.println("Listo. Elegir un rumbo en el circulo antes de usar la traccion.");
}

void loop() {
  // 1. Atender la pagina. Si no hay pedidos vuelve enseguida.
  server.handleClient();

  unsigned long ahora = millis();

  // 2. Cada 10 ms: watchdog, un paso de rampa de motores y lectura de encoders.
  if (ahora - ultimoPasoControl_ms >= PERIODO_CONTROL_MS) {
    ultimoPasoControl_ms = ahora;
    revisarWatchdog(ahora);
    pasoMotores();
    leerEncoders();   // si USAR_ENCODERS esta en 0, no hace nada (encoderOK en false)
  }

  // 2b. Cada 50 ms: un paso del lazo de velocidad (si esta apagado, solo mide).
  if (ahora - ultimoPasoLazo_ms >= PERIODO_LAZO_MS) {
    ultimoPasoLazo_ms = ahora;
    pasoLazo();
  }

  // 3. Cada 100 ms: un paso de rampa de servos.
  if (ahora - ultimoPasoServos_ms >= PERIODO_SERVOS_MS) {
    ultimoPasoServos_ms = ahora;
    pasoServos();
  }

  // 4. Cada 100 ms: rpm, inclinacion (~4 ms) y, en la rampa lenta, si patino alguna rueda.
  if (ahora - ultimoCalculoRpm_ms >= PERIODO_RPM_MS) {
    ultimoCalculoRpm_ms = ahora;
    calcularRpm();
    medirInclinacion();   // si el MPU no contesto, no hace nada
    if (rampaLenta) {
      revisarPatinamiento();
    }
  }

  // 5. Durante la rampa lenta: un paso de duty cada 200 ms, o de rpm cada 500 ms.
  if (rampaLenta && !rampaConLazo && ahora - ultimoPasoRampaLenta_ms >= PERIODO_RAMPA_DUTY_MS) {
    ultimoPasoRampaLenta_ms = ahora;
    pasoRampaDuty();
  }
  if (rampaLenta && rampaConLazo && ahora - ultimoPasoRampaLenta_ms >= PERIODO_RAMPA_RPM_MS) {
    ultimoPasoRampaLenta_ms = ahora;
    pasoRampaRpm();
  }

  // 6. Cada 40 ms, mientras se registra: una fila (mide la corriente, ~10 ms).
  if (registrando && ahora - ultimaFila_ms >= PERIODO_REGISTRO_MS) {
    ultimaFila_ms = ahora;
    guardarFila();
  }

  // 7. Cada 500 ms: bateria, y corriente si no se esta registrando (~10 ms cada una).
  if (ahora - ultimaMedicion_ms >= PERIODO_MEDICION_MS) {
    ultimaMedicion_ms = ahora;
    if (!registrando) {
      medirCorriente();
    }
    medirBateria();
    imprimirMediciones();
  }

  delay(1);   // cede el procesador un instante; no afecta los pasos
}
