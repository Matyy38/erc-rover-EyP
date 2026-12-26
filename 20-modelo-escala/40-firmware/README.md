---
titulo: Qué es cada sketch del modelo a escala
estado: vigente
fecha: 2026-12-26
fuente: encabezados y código de cada .ino; estado reportado por el equipo el 26-dic-2026
---

# Sketches del modelo a escala

**Para manejar el rover y para los ensayos se usa uno solo:
[Rover_Ensayos_Lazo](Rover_Ensayos_Lazo/Rover_Ensayos_Lazo.ino).** Es la versión más nueva (22-dic) y
anda bien. Los demás son pruebas de una sola parte: sirven para diagnosticar.

Pines: [mapa-gpio.md](mapa-gpio.md). Antes de escribir o cambiar código:
[reglas-de-codigo.md](reglas-de-codigo.md).

---

## Rover completo

| Sketch | Qué hace | Estado |
|---|---|---|
| [Rover_Ensayos_Lazo](Rover_Ensayos_Lazo/Rover_Ensayos_Lazo.ino) | Manejo por WiFi con página propia, dirección en las 4 ruedas, encoders, corriente, batería, inclinación, registro a CSV, rampa lenta y lazo de velocidad por rueda | **el vigente** |
| [Rover_Ensayos](Rover_Ensayos/Rover_Ensayos.ino) | Lo mismo, sin lazo de velocidad (17-dic) | versión anterior, de respaldo |

**Cómo se usa:** conectarse a la red `ERC-Rover` y abrir `http://192.168.4.1`. La clave está en el
sketch, en `AP_PASS`. Si la página deja de responder 1,5 s, el rover frena solo.

**Diferencias que importan entre los dos:**

| | `Rover_Ensayos_Lazo` | `Rover_Ensayos` |
|---|---|---|
| Rampa lenta, cuando patinan todas las ruedas | **no frena: hay que apretar PARAR** | frena sola |
| Signo de rpm y cuentas de la rueda 1 | corregido | al revés |
| Columnas `Imotor_A` y `estado_Imotor` en el CSV | sí | no |

- **En los ensayos de torque el lazo va apagado** (así arranca). El motivo está en el
  [plan de ensayos](../50-ensayos/plan-de-ensayos.md).
- Los CSV de los dos no se comparan directo, por el signo.
- El registro vive en RAM y dura 60 s: bajar el CSV antes de apagar.

---

## Pruebas de una parte

| Sketch | Qué prueba | Cuidado |
|---|---|---|
| [Motores_Teclado](Motores_Teclado/Motores_Teclado.ino) | Los 4 motores desde el monitor serie, con lectura de los 4 encoders. Con este se validaron motores y encoders | ruedas en el aire. Para solo a los 5 s sin comandos |
| [Servos_Teclado](Servos_Teclado/Servos_Teclado.ino) | Los 4 servos desde el monitor serie, de a 10° | al arrancar los lleva a 90°, y pueden moverse de golpe |
| [Test_Servos](Test_Servos/Test_Servos/Test_Servos.ino) | Barrido automático de los 4 servos juntos, de 0 a 180° | recorre todo el rango: con el modelo armado, mirar que nada toque el chasis |
| [leer-corriente-vbat-ads1115](leer-corriente-vbat-ads1115/leer-corriente-vbat-ads1115.ino) | Corriente de tracción y batería por el ADS1115, con los motores a 30, 60 y 90 % | **arranca los motores solo, a los 3 s:** ruedas en el aire |
| [leer-corriente-vbat-esp32](leer-corriente-vbat-esp32/leer-corriente-vbat-esp32.ino) | Las mismas dos señales con el ADC del ESP32 | solo para comparar: ese ADC da mucho error y no se usa |
| [test-ads1115](test-ads1115/test-ads1115.ino) | Que el ADS1115 responda, y la tensión de sus 4 canales | su encabezado nombra canales viejos. Los reales están en [instrumentacion.md](../50-ensayos/instrumentacion.md) |
| [mpu6050_simple](mpu6050_simple/mpu6050_simple.ino) | Lectura mínima del MPU6050. **Es la que anda en la placa** | – |
| [test-mpu6050](test-mpu6050/test-mpu6050.ino) | MPU6050 con prueba estática (pasa / no pasa) y ángulos a 100 Hz | sin probar en placa, según su encabezado |
| [mpu6050_prueba](mpu6050_prueba/mpu6050_prueba.ino) | MPU6050 con salida CSV a 100 Hz | sin probar en placa. Monitor serie a **921600** |
| [prueba1_acs](prueba1_acs/prueba1_acs.ino) | Primer intento de leer el ACS712 | **no sirve:** lee el IO18, que no tiene ADC, y el ACS712 está descartado |

## Ejemplos de encoders (`pcnt/`)

Para entender el contador de pulsos del ESP32 (PCNT), en orden. Acompañan a la
[guía de PCNT](../../pdf/PCNT_ESP32_Guia_Rover.pdf). **Los pines son de ejemplo:** cambiarlos por los de
[mapa-gpio.md](mapa-gpio.md).

| Archivo | Qué muestra |
|---|---|
| [Ej0_Interrupciones](pcnt/Ej0_Interrupciones.ino) | Contar por interrupciones, solo para comparar |
| [Ej1_PCNT_Minimo](pcnt/Ej1_PCNT_Minimo.ino) | Un encoder con PCNT |
| [Ej2_PCNT_Acumulado](pcnt/Ej2_PCNT_Acumulado.ino) | Lo mismo, sin perder la cuenta al desbordar |
| [Ej3_CuatroRuedas](pcnt/Ej3_CuatroRuedas.ino) | Los 4 encoders, con posición y rpm |
| [Ej4_DiagnosticoCanales](pcnt/Ej4_DiagnosticoCanales.ino) | Revisa los 8 cables por separado |
| [Ej5_SimuladorLoopback](pcnt/Ej5_SimuladorLoopback.ino) | Prueba el código sin motor: el ESP32 simula el encoder |

---

## Para compilar

- Arduino IDE con el núcleo **Arduino-ESP32 3.x**. No hace falta instalar bibliotecas.
- Monitor serie a 115200, salvo donde se aclara.
- El IDE pide que cada `.ino` esté en una carpeta con su mismo nombre. Los de `pcnt/` están sueltos: al
  abrir uno, ofrece moverlo. Conviene copiarlo afuera del repo y abrir la copia.

## Descontinuados, ya borrados

| Sketch | Reemplazado por |
|---|---|
| `Rover_WebControl`, `Rover_Swerve8`, `Rover_Swerve8_Memoria`, `Rover_Swerve_Circular` | `Rover_Ensayos_Lazo`, que es la última versión de esa misma línea |
| `Motores_Adelante`, `Test_Motors` | `Motores_Teclado` |
| `C2b_ACS712_ADS1115` | nada: el ACS712 está descartado por ahora |

Algunos encabezados todavía los nombran, y los dos `Rover_Ensayos` citan el PDF del plan en su carpeta
anterior: ahora está en [`pdf/`](../../pdf/).
