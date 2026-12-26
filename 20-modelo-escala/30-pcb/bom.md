---
titulo: BOM de la PCB del modelo
estado: vigente
fecha: 2026-12-26
fuente: pcb-modelo-escala.md, sección bom; reuniones de laboratorio del 8-oct y del 23-oct-2026; estado de dic-2026
---

# BOM

### Lista completa por referencia

| Ref | Valor | Huella | Función |
|---|---|---|---|
| ESP1 | ESP32-DEVKITC (38 pines) | zócalo | control, PCNT, PWM, ADC, I2C |
| U1 | NLAS4157 | SOT-363 / SC-70-6 | conmutador de R_PWM_4, aísla el strapping IO5 |
| U2 | LM2596 (módulo step-down) | módulo | 12 V a 5,4 V (15-nov, con el Schottky), solo para el ESP32. Los servos tienen un LM2596 aparte, ver agregados del 8-oct |
| U3 | **TMCS1126B4** | SOIC-10 DVG | sensor de corriente total de tracción, 100 mV/A |
| U4 | NLAS4157 | SOT-363 | conmutador de Servo1, aísla IO0 |
| U5 | NLAS4157 | SOT-363 | conmutador de Servo3, aísla IO15 |
| Q1 | IRF9540N | TO-220 vertical | polaridad inversa. **Puenteado desde el 27-sep, no se usa** |
| K1 | **SONGLE SLA-12VDC-SL-C** (bobina de 12 V, contacto de 30 A según su rótulo). El `.sch` usa el símbolo RAYEX-L90S | THT SPDT | corte de la rama de tracción |
| D1 | SM6T15A | SMB | TVS en el nodo A (ver V5) |
| D2 | BAT54S | SOT-23 | clamp doble Schottky en la entrada de ADC de batería |
| D3 | diodo estándar | SMA | antirretorno de la bobina del relé |
| D4 | zener 16 V | MiniMELF | protección de compuerta de Q1 |
| D5 | LED | 3 mm THT | indicación de bus energizado (~4,5 mA) |
| F2 | PTC rearmable, rotulado **X50** (~0,5 A de mantenimiento) | huella de disco 9 mm (corregir) | protección del riel de servos. **Mal dimensionado: a reemplazar por uno de 3 A** (V13) |
| F3, F4, F5, F6 | fusible 5x20 mm a clip, **5 A** (al 15-nov); F o T sin asentar (V14) | FuseClip 5x20 | uno por driver |
| FB1 | ferrita (1 k a 100 MHz) | 0805 | filtro de alimentación del sensor |
| C1 | 1000 uF | radial D10, P5 | reserva del riel de servos |
| C2 | 1000 uF | radial D10, P5 | reserva del bus +12 V conmutado |
| C7 | 1000 uF | radial D10, P5 | entrada del LM2596 |
| C9, C15 | 100 uF | radial D6,3 | salida de 5 V y riel de 3,3 V |
| C10, C11 | 1 uF | 0805 | acompañan a los de 100 uF |
| C5 | 1 uF | 0805 | estabilidad de VOC (sugerido 10 uF) |
| C3, C4 | 100 nF | 0805 | filtro en pi de la alimentación del sensor |
| C6 | 100 nF | 0805 | filtro del divisor de batería |
| C8 | 100 nF | 0805 | filtro de la salida del sensor |
| C12, C13, C14 | 100 nF | 0603 | desacople de los NLAS4157 |
| R1, R7, R8, R9, R10, R11, R12, R13 | 4,7 k | 0805 | pull-ups de los 8 canales de encoder |
| R2 | 4,7 k | 0805 | pin OC del sensor a masa (ver V9) |
| R3 | 4,7 k | 0805 | divisor de VOC, rama superior (ver V9) |
| R4 | 47 k | 0805 | divisor de VOC, rama inferior (ver V9) |
| R5 | 2,2 k | 0805 | divisor de batería, rama inferior |
| R6 | 10 k | 0805 | divisor de batería, rama superior |
| R14 | 10 k | 0805 | pull-down de compuerta de Q1 |
| R15 | 1 k | 0805 | serie del filtro de salida del sensor |
| R16 | 2,2 k | 0805 | limitadora del LED |
| R21, R22 | 10 k | 0805 | pull-down de IO2 e IO12 (strapping) |
| J1..J19 | ver [mapa-conectores.md](mapa-conectores.md) | — | — |
| JP1 | puente de 2 pads | TestPoint 2,54 mm | habilita la rama permanente |
| H1..H4 | agujero M3 | MountingHole 3,2 mm | fijación al chasis |

Referencias no usadas en el esquemático: R17 a R20 (saltadas en la numeración).

### Ítems sin valor definido

| Ref | Falta | Propuesta |
|---|---|---|
| F3..F6 | tipo | **5 A colocados (al 15-nov)** en los portafusibles 5x20 de la placa. Falta asentar si son F (rápido) o T (retardado) (V14). Ver [mapa-conectores.md](mapa-conectores.md) |
| F2 | reemplazo | el montado es un X50 (~0,5 A de mantenimiento), muy por debajo de los 2 a 3,6 A de los 4 servos moviéndose. Reemplazar por un PTC de **3 A de mantenimiento**, en línea con la capacidad del LM2596 dedicado. Componente a reemplazar, sin cortes. **Sin comprar al 15-nov** |
| Fusible general | valor | en la entrada de batería, junto al XT60 (23-oct). **Valor colocado sin relevar al 15-nov.** Criterio: 20 A retardado si el cable es de 14 AWG o más grueso; 15 A con 16 AWG. Ver [mapa-conectores.md](mapa-conectores.md) |
| D3 | número de parte | cualquier rectificador de 1 A / 100 V (1N4007, S1M) |
| D4 | número de parte | zener 16 V / 500 mW |

### Compras adicionales que no están en el BOM de la placa

Parte del diseño aunque se monten fuera de la PCB. Estado al 15-nov:

| Ítem | Para qué | Estado |
|---|---|---|
| 8 x capacitor 470 uF / 25 V / 105 °C de bajo ESR (2 por driver BTS7960) | desacople local de cada driver | **sin montar** |
| 4 x capacitor 100 nF cerámico (uno por driver) | ídem, en los bornes del driver | **sin montar** |
| 12 x capacitor 100 nF cerámico, X7R, 50 V o más (3 por motor) | ruido de escobillas: uno entre bornes y uno de cada borne a la carcasa | **sin soldar** |
| 4 x resistencia 10 k para pull-down de PWM, del lado del driver | mejora opcional del arranque (ver [drivers-bts7960](../20-electronica/drivers-bts7960.md)) | sin hacer |
| 8 x resistencia 220 Ω de terminación serie | opcional, en los conectores de señal | sin hacer |
| 1 x portafusible aéreo + fusible general | entrada de batería | colocado junto al XT60; valor sin relevar |
| 1 x seta de emergencia NC con retención | E-Stop | colocada y probada (V7) |
| Punteras tubulares | cables de potencia multifilares | cables terminados al 15-nov |
| Cables Dupont de fábrica de los motores | reemplazo por conector con traba | **reemplazados** |

### Agregados del 27-sep-2026

| Ítem | Tipo de cambio | Estado |
|---|---|---|
| Resistencia de pull-up en L_PWM_4 (V1) | componente agregado, sin cortes | soldada; **valor a asentar** |
| Puente sobre Q1 | puente | hecho |
| Módulo ADS1115 (16 bits, I2C, 0x48) | fijo a la placa, cables soldados | **montado (8-oct) y en uso (dic)**: lee el TMCS y V_bat |
| Módulo ACS712-30A | en la pata de motor de una rueda delantera | cableado (8-oct). **Se quemó en una prueba fuera del rover (al 15-nov). Descartado por ahora (dic)**: no se repone |
| ~~Regulador lineal de 5 V para el ACS712 (78L05 o AMS1117-5.0)~~ | — | **descartado (15-nov):** nunca se colocó. El ACS712 se alimenta del riel de 5 V del buck que alimenta al ESP32 |
| Mazo en Y para J3 (Molex KK-254, 4 vías) | mazo | **no hace falta**: el ADS1115 quedó fijo a la placa |
| Cable desde Vout_CS a AIN0 | agregado de cable, sin cortes | **hecho (13-nov):** cablecito por debajo de la placa desde el pin IO33 |
| Cable desde el nodo del divisor de V_bat (IO32) a AIN1 | agregado de cable, sin cortes | **hecho (13-nov)**, sin resistencia serie: el divisor ya limita la corriente |
| ~~2 × 10 k serie en AIN1 y AIN3; divisor 1:2 para AIN2~~ | — | superado el 13-nov: era para el ACS712, que se quemó |

### Agregados del 8-oct-2026

| Ítem | Tipo de cambio | Estado |
|---|---|---|
| Segundo módulo LM2596 en 7,2 V, solo para el riel de servos (entrada del mismo punto que U2; salida a F2) | corte y puente en la placa | hecho |
| U2 reajustado a 5 V | ajuste | hecho |
| Cable de silicona soldado en lugar de J1 (batería) | conector reemplazado por cable | hecho; cable grueso que ya había, con XT60 y fusible (23-oct) |
| Cable de silicona soldado en lugar de J4..J7 (drivers), con puntera en la bornera del driver | conector reemplazado por cable | cable de ~1,5 mm (23-oct); **terminado al 15-nov** |
| Módulo BTS7960 de repuesto | compra | ya no urgente: el módulo que falló quedó en condiciones (al 15-nov) |

### Agregados del 23-oct-2026

| Ítem | Tipo de cambio | Estado |
|---|---|---|
| Schottky de baja caída (~0,3 V) entre la salida de U2 y VIN del ESP32 | corte y puente + diodo | **hecho (al 15-nov)**; número de parte sin registrar |
| U2 reajustado a 5,4 V | ajuste | **hecho y medido (al 15-nov)** |
| LM2596 de repuesto | compra | ya no urgente: los dos módulos que calentaron no se dañaron |
| BTS7960 de repuesto | compra | ya no urgente: el módulo que falló tenía un pin mal soldado y se arregló |

---

Valores de fusible y pendientes de especificación en [especificacion.md](especificacion.md); conectores en [mapa-conectores.md](mapa-conectores.md).

### Al 15-nov-2026, con novedades de diciembre

| Ítem | Tipo de cambio | Estado |
|---|---|---|
| Batería Hemmel BSL-012-007, plomo AGM 12 V / 7 Ah | compra | **comprada** |
| Schottky en serie entre U2 y VIN del ESP32 | corte y puente + diodo | **colocado y funcionando** |
| F3..F6 de 5 A | fusibles | **colocados**; tipo a asentar (V14) |
| PTC de 3 A para F2 | componente a reemplazar | **a comprar** al 15-nov; en diciembre no quedó registrado si se cambió |
| Sensor que reemplace al ACS712 quemado | compra | **no se compra por ahora (dic).** El Ensayo A' se hace con el multímetro en serie. Si se retoma: ACS712-30A, no el de 5 A, que se recorta en ~3 A. Análisis en [sensado-corriente](../20-electronica/sensado-corriente.md) |
| Devkit ESP32 (ESP1) de reemplazo, ESP32-DEVKITC de 38 pines | componente a reemplazar (va en zócalo) | **reemplazado (dic)**: la placa volvió a andar con un ESP32 en el zócalo. Modelo, origen y causa de la quema del anterior, sin registrar |
