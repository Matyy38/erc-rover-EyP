---
titulo: Electrónica de dirección — driver de los NEMA 23 del rover real
estado: en evaluacion
fecha: 2026-12-22
fuente: conversaciones con Claude del 2026-12-22 (ingeniería inversa del MKS SERVO57D, chat lateral sobre el TMC5160 y chat sobre ATtiny85, CAN y AS5600), esquemático oficial de Makerbase y hojas de datos citadas en §12
---

# Electrónica de dirección del rover real

Qué driver usar para el motor NEMA 23 que orienta cada rueda (uno por rueda, cuatro en total).
Reúne el análisis del módulo comercial MKS SERVO57D, la viabilidad de fabricar uno propio con
ESP32-C3, el papel del TMC5160, el nodo CAN por rueda y el sensor de ángulo AS5600.

**No hay decisión tomada.** Lo de §1 es una recomendación. Este archivo no cubre el motor de tracción,
que está en [requisitos-motor.md](../10-locomocion/requisitos-motor.md).

**Etiquetas:**

| Etiqueta | Significado |
|---|---|
| [V] | Visto en las fotos del módulo |
| [E] | Esquemático oficial de Makerbase. No prueba qué se soldó en cada unidad |
| [D] | Hoja de datos o manual del fabricante |
| [I] | Inferido |
| [?] | Desconocido |

---

## 1. Recomendación

1. **Para el rover: comprar el MKS SERVO57D en versión CAN.** Ya trae driver, codificador y lazo
   cerrado. Cumple la regla de COTS primero.
2. **En paralelo, como desarrollo propio: ESP32-C3 + TMC5160 + CAN.** Se prueba con módulos antes de
   diseñar una placa.
3. **En cualquier caso, medir el ángulo en el eje de salida de la rueda** si hay reducción: AS5600 o
   final de carrera (§9).
4. **No copiar el módulo tal cual.** Un micro nuevo viene vacío y no se encontró el código fuente.

Qué se sacrifica: con el módulo comprado, el firmware es cerrado y el margen de tensión es poco. Con
el propio, hay más trabajo, más calor en reposo y no se espera ahorro.

---

## 2. El módulo MKS SERVO57D

Makerbase publica los esquemáticos en la carpeta `Hardware` de su
[repositorio](https://github.com/makerbase-motor/MKS-SERVO42D-57D/tree/master/Hardware): V1.0_001 y
V1.1_001, esta última en versiones RS485 y CAN. El PDF de la V1.0 trae la lista de conexiones embebida.

| Dato | Valor | Fuente |
|---|---|---|
| Alimentación | 12 a 24 V | Imagen de interfaz del fabricante |
| Corriente configurable | 0 a 5,2 A (3,2 A de fábrica) | [D] manual CAN |
| Velocidad máxima en modo FOC | 3000 RPM | [D] manual CAN |
| Micropasos | 1 a 256 | [D] manual CAN |
| Resistencia del motor | menor a 10 Ω | [D] manual CAN |
| Precio de la placa | US$ 26 a 30 | Electropeak y Newegg, dic-2026 |

### 2.1 Diagrama de bloques [E]

```
V+ ─ F1 ─ D1 ─┬─ VM (200 µF + TVS) ──────────► 2 puentes H ─► bobinas A y B
              ├─ divisor 15,4k/1k ─► ADC            ▲    │
              └─ MD8942 ─ 5 V ─┬─ EG3013 x4 ────────┘    └ 20 mΩ x2
                               └─ CL9195 ─ 3,3 V            │
                                                   GS8632 (x6,65, centro 1,65 V)
imán ─► MT6816 ─ SPI ─► N32L406 ◄── ADC ────────────────────┘
                         │  └─ 4 PWM ─► EG3013
       CAN o RS485 ◄─────┤
 STP/DIR/EN, IN, OUT ◄───┴─ optoacopladores
```

### 2.2 Cómo controla el motor

1. Dos shunts de 20 mΩ miden la corriente de cada bobina [E].
2. El GS8632 la amplifica 6,65 veces y la centra en 1,65 V [E].
3. El N32L406 la lee con su ADC y lee el ángulo del MT6816 por SPI [E].
4. El firmware calcula el FOC y saca 4 PWM. El FOC lo declara el fabricante; no se puede ver cómo está
   programado.
5. Los 4 EG3013 manejan los 8 MOSFET [E].

HIN y LIN de cada EG3013 están unidos [E]. Por su tabla lógica (§8.2) alcanza con un PWM por medio
puente, y el tiempo muerto lo pone el chip: 120 ns típico [D].

### 2.3 Inventario

| Ref. | Encapsulado | Marca leída | Parte | Función | Etiqueta | Confianza |
|---|---|---|---|---|---|---|
| U13 | LQFP-48 | Nation N32L406 CBL7 | N32L406CBL7 | Microcontrolador Cortex-M4 | [V][E] | alta |
| Q1, Q3, Q4, Q6, Q7, Q9, Q10, Q11 | DFN-8 | "A…", resto ilegible | AP050N03Q | Dos puentes H | [E] | media |
| U4, U7, U8, U10 | SOP-8 | EG3013S | EG3013S | Driver de medio puente | [V][E][D] | alta |
| R10, R22 | 2512 [I] | R020 | 20 mΩ | Medición de corriente A y B | [V][E] | alta |
| U6 | SOP-8 | GS8632 | GS8632 | Amplificador de corriente doble | [V][E] | alta |
| U12 | SOT23-5 | ilegible | LM321 | Referencia de 1,65 V | [E], ubicación [I] | media |
| U11 | SOP-8 | …6816 144 | MT6816CT-ACD | Codificador magnético, SPI | [V][E] | alta |
| U2 | SOT23-6 | "…942" parcial | MD8942 | Reductor a 5 V | [E] | media |
| U1 | SOT23-5 | ilegible | CL9195A33L5M | Regulador de 3,3 V | [E], ubicación [I] | media |
| D1 | SMB [I] | "SS5…" parcial | SS54F | Diodo serie de entrada | [V][E] | media |
| D2 | SOD-123F | CE | SMF26A | TVS de entrada | [E], código sin verificar | media |
| D3 | SOD-123F | parcial | SMF5.0A | TVS de 5 V | [E] | media |
| F1 | 1206 [I] | T | 32 V, 5 A | Fusible | [E], código sin verificar | media |
| U3 | SOP-8 | EL 0631 | EL0631 | Optoacoplador de STP y DIR | [V][E] | alta |
| U5 | SOP-4 | EL 3?7N | EL357N(C) | Optoacoplador de EN | [V][E] | alta |
| U21 | SOP-16 | EL ?Q3H7 | ELQ3H7 | Entradas y salidas aisladas | [V][E] | alta |
| U17 | SOP-8 | MAX1348? EESA | MAX13487E (candidatas: 13485E, 13486E, 13488E) | RS485 | [V][E] | alta |
| U18 | SOT-23 | "6A8…" parcial | MMBZ6V8AL (ESDA6V1L en CAN) | Protección del bus | [V][E] | media |
| U15 | SO-8 | vacío | TJA1051T/3 | CAN | [V][E] | alta |
| U20, U19, R50 | SO-8, SOT-23, R | vacíos | Segundo RS485 | Reserva | [V][E] | alta |
| X1 | 3 terminales | ilegible | 8 MHz | Reloj | [E], ubicación [I] | media |
| C1, C2 | bloque amarillo | ilegible | 100 µF | Reserva del bus | [E] | media |
| SW1 | DIP de 3 | 1-2-3 | – | 120 Ω y alimentación de EVCC | [V][E] | alta |
| Cerámicos | – | sin marca | valores en el esquemático | Desacople | [E]; montado [?] | – |

### 2.4 Conflictos y puntos débiles

- **La foto analizada es de la versión RS485, no la CAN.** Está soldado el MAX13487 y la huella del
  TJA1051 está vacía [V][E]. El resto del circuito es casi común. Al comprar, pedir la versión CAN.
- **Los EG3013 se alimentan con 5 V [E].** Su hoja (V1.0, §8.1) recomienda 10 a 15 V, aunque la tabla
  7.2 admite desde 4,5 V [D].
- **El TVS no protege a los MOSFET.** El SMF26A recorta a 42,1 V (dato de distribuidor) y los MOSFET
  son de 30 V.
- **El diodo serie D1 impide devolver energía a la batería.** Al frenar sube la tensión de VM [I]. Sin
  calcular.
- **Borneras a tornillo, sin traba.** No cumplen la regla de conectores del proyecto.
- **Diferencias de la V1.1:** cambia sobre todo la alimentación (MP1584 y AMS1117). El puente, los
  drivers y la medición de corriente siguen iguales [E].

---

## 3. Límite de tensión del bus

El TVS de entrada admite 26 V en reposo. La batería del rover final no está definida más allá de los
24 V nominales, y su química decide si el módulo comercial sirve:

| Batería | Tensión a plena carga | ¿Entra en el SERVO57D? |
|---|---|---|
| 6S LiPo | 25,2 V | Sí, justo |
| 7S Li-ion | 29,4 V | No |
| 8S LiFePO4 | 29,2 V | No |

---

## 4. ¿Sirve el ESP32-C3?

| Necesidad | ESP32-C3 (hoja v2.5) | Resultado |
|---|---|---|
| CAN | TWAI, CAN 2.0 (§4.2.1.6) [D] | Sirve, con transceptor externo |
| 4 PWM | 6 canales LEDC; no figura una unidad para motores [D] | Alcanza en cantidad; sincronizar con el ADC es el riesgo [I] |
| Corriente | ±35 mV en 0 a 2,5 V (tabla 5-6) [D] | ±0,26 A con la ganancia de Makerbase |
| Cálculo de FOC | RV32IMC, sin punto flotante (§4.1.1.1) [D] | Obliga a punto fijo [I] |
| Pines | 22, menos 6 de la memoria flash [D] | 16 contra 13 mínimos: justo, sin pantalla |

Es la peor opción para cerrar el lazo de corriente por software. Sirve bien si esa tarea la hace otro
chip. Para programar el FOC propio conviene un STM32G431.

**Cambiar el micro no baja el costo.** Por unidad en LCSC, el N32L406CBL7 está a US$ 1,46 y el
ESP32-C3FH4 entre US$ 1,65 y 2,33 (dic-2026).

---

## 5. Caminos posibles

| Camino | Qué se programa | Dificultad | Qué se sacrifica |
|---|---|---|---|
| **A. Comprar SERVO57D CAN** | Mensajes CAN desde el ESP32 | baja | Firmware cerrado, poco margen de tensión |
| **B. C3 + TMC5160** | SPI, posición y CAN | media | Chip más caro, menos par a alta velocidad que con FOC |
| **C. C3 + potencia Makerbase, sin FOC** | Micropasos por tensión y corrección con codificador | media-alta | Corriente sin regular, más calor |
| **D. C3 + potencia Makerbase, con FOC** | Todo, en punto fijo | muy alta | Mucho tiempo de desarrollo |
| **E. Copia exacta** | Todo, en un micro nuevo | muy alta | Lo anterior, sin mejorar la placa |
| **F. C3 + driver STEP/DIR comercial + AS5600** (§8) | Pasos con rampa, posición y CAN | media | 4 o 5 placas por rueda, más conexiones |

**Por qué no la copia exacta:**

- El binario publicado parece una actualización que necesita un cargador previo [I]. Habría que
  escribir todo el firmware.
- Se heredan los puntos débiles de §2.4.
- No se vio licencia en el repositorio. Usarlo para aprender no es lo mismo que replicarlo.

Que el equipo nunca haya programado el N32 pesa menos de lo que parece: lo difícil es el control del
motor, y eso no cambia con el micro.

**Sacar el FOC es razonable.** La dirección gira lento y casi siempre sostiene posición. En el camino
C la corriente queda fijada por V/R y sube si la tensión aplicada es excesiva: sirve para aprender,
no para competir.

---

## 6. El TMC5160

Chip de Trinamic (hoy Analog Devices) que controla motores paso a paso bipolares. Recibe por SPI la
posición, la velocidad y la corriente, y regula la corriente por hardware.

| Bloque interno | Función | Qué reemplaza de la placa Makerbase |
|---|---|---|
| Drivers de compuerta | Manejan 8 MOSFET externos (dos puentes H) | Los 4 EG3013 |
| Regulación de corriente | Mide con dos shunts y ajusta el PWM solo | GS8632, LM321 y el lazo de corriente del micro |
| Generador de micropasos | Hasta 256 por paso | Parte del firmware |
| Generador de rampas | Acelera, viaja y frena hasta la posición pedida | Parte del firmware |
| Entrada de codificador ABN | Compara la posición real con la pedida | Parte del firmware |
| Diagnóstico | Cortocircuito, sobretemperatura, bobina abierta | Sin equivalente dedicado a la vista en el esquemático |

Trabaja de 8 a 60 V. La corriente máxima la fijan los MOSFET, los shunts y la disipación, no el chip.
Un TMC2209, con los MOSFET integrados, queda corto para un NEMA 23.

**Qué no hace:**

- **No es FOC.** Si la carga supera el par disponible, pierde pasos. El codificador permite detectarlo
  y corregirlo, no evitarlo.
- **Calienta más en reposo**, porque mantiene corriente aunque no haya carga. Se atenúa bajando la
  corriente de retención.
- **No tiene CAN.** Lo pone el C3 con su transceptor.
- **No lee el MT6816 por SPI.** Lo lee el C3, o se usa la salida ABN del codificador.

> **Alcance de la verificación:** se confirmaron la tensión, los MOSFET externos, el SPI y la entrada
> ABN. El resto es conocimiento general del chip. Falta leer la hoja de datos completa antes de diseñar.

### 6.1 Comparación con la solución de Makerbase

| | Makerbase | C3 + TMC5160 |
|---|---|---|
| Quién regula la corriente | El firmware | El chip |
| Si el programa se cuelga | Los PWM pueden quedar en un valor fijo, sin regulación | El chip sigue limitando la corriente |
| Corriente en reposo | Solo la necesaria para la carga | Fija, calienta más |
| Ante una sobrecarga | Mantiene el control y corrige | Puede perder pasos; el C3 los detecta y corrige |
| Costo de componentes | Bajo | Más alto |
| Trabajo de firmware | Muy alto | Medio |

Makerbase fabrica en volumen: desarrolla el FOC una vez y cada placa sale más barata [I]. Con unas
cinco unidades, el ahorro en componentes no compensa el tiempo de desarrollo.

**Cuándo no elegir el TMC5160:**

- Si el objetivo es aprender FOC: STM32G431 con potencia discreta.
- Si la dirección necesita velocidad alta o mínimo consumo en reposo: FOC.
- Si solo hace falta que el rover funcione: SERVO57D comprado.

---

## 7. Qué reutilizar de Makerbase en el camino B

| Bloque | Decisión propuesta |
|---|---|
| MT6816, TJA1051 y su protección | Mantener |
| Reductor y 3,3 V | Tomar la V1.1 como base y revisar la corriente: el C3 con Wi-Fi consume más |
| EG3013, GS8632 y LM321 | Sacar: los reemplaza el TMC5160 |
| MOSFET y TVS | Cambiar; MOSFET de 60 V como punto de partida |
| Pantalla, botones, RS485 y STP/DIR | Sacar |
| Entrada de fin de carrera | Mantener |

---

## 8. Nodo con módulos comerciales y AS5600 (camino F)

Un nodo por rueda, sin diseñar la etapa de potencia:

```
24 V ─ fusible ─┬─ Driver paso a paso (DM542 o similar) ── NEMA 23
                │        ↑ STEP / DIR / EN (adaptados a 5 V)
                └─ Buck 5 V ─ ESP32-C3 ─ I2C ─ AS5600 (imán en eje de salida)
                                 │ TX / RX
                            SN65HVD230 ── CANH / CANL ── bus
```

| Bloque | Función | Detalle crítico |
|---|---|---|
| ESP32-C3 | Recibe el ángulo, genera pasos con rampa, corrige y reporta | CAN 2.0 integrado, no CAN FD |
| SN65HVD230 | Convierte TX/RX en CANH/CANL | Va a 3,3 V. Muchos módulos traen 120 Ω: sacarlos en los nodos intermedios |
| AS5600 | Ángulo absoluto, 12 bits (0,088° por cuenta) | A 3,3 V, imán centrado y fijado mecánicamente; el error real ronda 1° |
| Driver | Maneja la corriente de fase | Muchas entradas optoacopladas piden 5 V: usar un 74HCT |

**Pines propuestos del C3, a validar en banco:** CAN en 4 y 5, I2C en 6 y 7, STEP en 10, DIR en 3, EN
en 1. Evitar 2, 8 y 9, que definen el arranque; 4 a 7 son también los de JTAG [D]. EN necesita una
resistencia que deje el driver deshabilitado mientras el micro arranca.

**Contra el SERVO57D:** son 4 o 5 placas por rueda en lugar de una, con más conexiones que pueden
fallar por vibración. A favor: firmware propio, ángulo absoluto de la rueda y reparación por módulo.

**AS5600:** la dirección I2C es siempre 0x36, así que no entran cuatro en un mismo bus sin multiplexor;
un nodo por rueda lo resuelve. Cable I2C corto, menos de 10 a 20 cm (convención empírica). El descarte
de "NEMA 17 + AS5600" del modelo no aplica acá: era porque la corriente dejaba de estimar torque.

### 8.1 Bus CAN

- **Topología:** maestro y cuatro nodos en línea, no en estrella. Par trenzado, con 120 Ω solo en los
  dos extremos y una referencia de masa por la que no vuelva corriente de motor.
- **Ocupación:** 4 nodos, 100 consignas/s y 100 estados/s por nodo, con unos 135 bits por trama, son
  108 kbps: 22 % a 500 kbps y 86 % a 125 kbps. **Usar 500 kbps.**
- **Pérdida de comunicación:** sin consignas por unos 200 ms, frenar y **mantener la posición**.
  Cortar la corriente dejaría la rueda suelta. El E-Stop corta la potencia por hardware, sin
  depender del CAN.

### 8.2 ATtiny85 como nodo: no conviene

El ATtiny85 no es controlador CAN ni transceptor: necesita un MCP2515 más un transceptor.

| Recurso | ATtiny85 | Qué implica |
|---|---|---|
| Pines | 5 útiles (6 sin RESET) | MCP2515 (4) + I2C (2) = 6, sin contar INT ni STEP/DIR |
| Serie | Un solo USI | SPI e I2C se turnan sobre los mismos pines |
| Memoria | 8 KB flash, 512 B RAM | Justo, con poco lugar para diagnóstico |
| Depuración | Sin UART por hardware | Va contra la regla de diagnosticar por monitor serie |

CAN por software a 125 kbps deja 128 ciclos por bit a 16 MHz: sirve como demostración de banco, no para
el rover. Contra un ESP32-C3 + SN65HVD230 (US$ 4 a 7 por rueda, contra US$ 4 a 6) el ahorro no
justifica la limitación. Son precios estimados de origen, sin cotizar.

---

## 9. Riesgos

| Riesgo | Consecuencia | Mitigación |
|---|---|---|
| Error en la etapa de potencia | MOSFET quemados | Fuente con límite de corriente y fusible por módulo |
| Mal layout | Ruido en CAN y codificador, reinicios | 4 capas, lazos de potencia cortos, revisión externa |
| Frenado brusco | Sube la tensión del bus | Capacitores, TVS adecuado, rampas |
| Rueda trabada | Calienta el motor | Límite de corriente y aviso por error de posición |
| Se corta el CAN | Rueda en un ángulo viejo | Tiempo límite de unos 200 ms y mantener la posición (§8.1) |
| Reinicio del C3 | Salidas en estado indefinido | Resistencias que fuercen el apagado |
| Vibración | Falsos contactos | Conectores con traba |

**Ángulo de la rueda al encender: afecta también al módulo comprado.** El codificador mide el eje del
motor, no la rueda. Si hay reducción, al apagar se pierde la posición absoluta, y tampoco se detecta
juego ni un acople que patina. Hace falta un final de carrera o un segundo codificador en el eje de
salida; un AS5600 con el imán girando 1:1 con la rueda da el ángulo apenas enciende.

**Costo:** cinco SERVO57D (uno de repuesto) a US$ 30 son US$ 150, unos US$ 225 con 50% de aranceles,
más envío. Un chat previo estimaba US$ 35 a 50 por unidad, sin cotizar. El módulo propio no está cotizado. Se justificaría por aprendizaje, tamaño, conectores y
margen de tensión, no por ahorro.

---

## 10. Proyectos de código abierto

| Proyecto | Potencia | Control | Archivos | Problema |
|---|---|---|---|---|
| [CLN234](https://github.com/creapunk/CLN-ClosedLoopNemaDriver) | 8 a 75 V, 10 A RMS, NEMA 23 | STM32G431, CAN-FD | Solo especificación | En pruebas, sin esquemático |
| CLN17 V3.0 (mismo repo) | 8 a 48 V, 3 A RMS | STM32G431, CAN-FD | Esquemático en PDF | Para NEMA 17 |
| CLN17 V2.5 (mismo repo) | MAX22208 integrado | STM32G431, CAN | KiCad, BOM, gerbers | Fallas conocidas en la medición de corriente |
| [StepperServoCAN](https://github.com/dzid26/StepperServoCAN) | A4950, hasta 3,3 A | STM32F103, CAN | [KiCad, GPL-3.0](https://github.com/dzid26/StepperServo-hardware) | Corriente baja |
| [jointmodule](https://github.com/RahmanMdSazzadur/jointmodule-closed-loop-stepper) | TMC2209, 1,1 A RMS | ESP32-C3, CAN | KiCad 10 | Nunca se fabricó |

Los CLN tienen licencia CC BY-NC-SA (sin uso comercial).

---

## 11. Pendiente

**Datos que faltan:**

- Motor NEMA 23 de dirección: modelo, o corriente por fase, R, L y torque.
- Batería del rover final: química y cantidad de celdas (§3).
- Reducción entre el motor y la rueda, y si entra un imán o un final de carrera en el eje de salida.
  Se pregunta a Mecánica junto con el modelo de motor:
  [03-conflictos-abiertos.md](../../00-contexto/03-conflictos-abiertos.md) §4.
- Hojas sin consultar: TMC5160 completa, AP050N03Q, MT6816, GS8632, MD8942, CL9195, N32L406,
  MAX13487E, TJA1051 y optoacopladores.
- Fotos de cerca de los MOSFET, U1, U2 y U12, y de la versión CAN.

**Próximos pasos propuestos:**

1. Comprar **un** SERVO57D CAN y moverlo desde un ESP32 con un SN65HVD230. Queda como referencia y
   plan de respaldo, y el transceptor sirve igual para un nodo propio.
2. Probar el camino B sin diseñar placa: placa C3, módulo TMC5160, transceptor CAN y MT6816. El
   [TMC5160T Plus](https://global.bttwiki.com/TMC5160TPlus.html) declara 8 a 56 V y 10,6 A RMS, y
   cuesta unos US$ 36.
3. Medir el calor en reposo: motor sosteniendo posición con la corriente de retención elegida, hasta
   que la temperatura de la carcasa se estabilice.
4. Probar el nodo a 500 kbps contra otro ESP32, con el NEMA 23 en marcha, y registrar errores de CAN
   y saltos de ángulo. Compararlo con el SERVO57D antes de comprar los cuatro.
5. Pasar a PCB solo si sostiene el par en caliente, sobrevive a una rueda trabada y se recupera de un
   corte de CAN.

**De la ingeniería inversa:** está hecha la Etapa 1 (inventario). Faltan la reconstrucción de
conexiones, el análisis con cuentas y el cierre. Solo tienen sentido si se elige el camino C o D, o
para calcular los límites del módulo comprado.

---

## 12. Fuentes

- [Repositorio de Makerbase](https://github.com/makerbase-motor/MKS-SERVO42D-57D): esquemáticos y manual CAN (archivo V1.0.6)
- [EG3013](https://dosya.motorobit.com/pdf/EG3013.pdf), hoja de datos V1.0
- [ESP32-C3](https://documentation.espressif.com/esp32-c3_datasheet_en.pdf), hoja de datos v2.5
- [TMC5160](https://www.analog.com/en/products/tmc5160.html), página del fabricante
- [SMF26A](https://www.digikey.com.br/en/products/detail/evvo/SMF26A/21407229), datos de distribuidor
- ATtiny85, AS5600, SN65HVD230, MCP2515 y DM542: conocimiento general, sin contrastar con sus hojas
- Precios: [N32L406CBL7](https://www.lcsc.com/product-detail/C2981444.html), [ESP32-C3FH4](https://www.lcsc.com/product-detail/C2858491.html), SERVO57D en [Electropeak](https://electropeak.com/makerbase-mks-servo-57d-nema23-closed-loop-stepper-motor) y [Newegg](https://www.newegg.com/p/2TP-005J-00FJ3), [TMC5160T Plus](https://biqu.equipment/products/bigtreetech-tmc5160-v1-0-driver-spi-mode-silent-high-precision-stepstick-stepper-motor-driver-with-heatsink-for-skr-v1-3-gen-v1-4-reprap)
