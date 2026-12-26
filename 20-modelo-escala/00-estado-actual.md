---
titulo: Modelo a escala — estado actual de la placa
estado: vigente
fecha: 2026-12-26
fuente: pcb-modelo-escala.md (encabezado, estado de validación y cambios respecto del PDF); reuniones de laboratorio del 8-oct y del 23-oct-2026; avances reportados al 15-nov-2026; plan de ensayos rev. 3.0 (11-dic-2026), sketches y ensayos en arena de dic-2026
---

# PCB del modelo a escala (PDB + control) — estado actual

Documentación derivada del esquemático de KiCad, que es la fuente de verdad. Donde el PDF de
planificación del 17-ago-2026 dice otra cosa, manda el `.sch` y se aclara la diferencia.

- Fuente primaria: `PCB_modelo.kicad_sch` (KiCad 9.0, hoja A3).
- Fuente secundaria: `Modelo_a_escala_ROVER.pdf` (17-ago-2026) — **obsoleto donde contradiga al
  `.sch`**.
- Los archivos de KiCad están en [`pcb_V1/`](../pcb_V1/) para descargar. Lo que salió de analizarlos
  está en estos markdown.

---

## Estado de validación

**Al 26-dic-2026: el modelo anda completo.** Se maneja por WiFi, orienta las cuatro ruedas, mide
corriente de tracción y tensión de batería, y registra a CSV. Ya hizo tres corridas preliminares en
arena ([resultados-ensayos.md](50-ensayos/resultados-ensayos.md)).

**Problemas abiertos:**

1. **Motor 4 (RR) en falso** en buena parte de las corridas. Hipótesis: prisionero del piñón flojo,
   sin confirmar.
2. **La tensión cae demasiado con carga:** 0,3 a 0,5 Ω entre batería y placa. Falta ubicar dónde.
3. **La inclinación del MPU no es confiable todavía:** marcó 24,7° en una pendiente medida de 40°. Causa
   sin confirmar.
4. **K, I₀ y R de los motores sin medir** (Ensayo A).

**Sin registrar, a completar:** si F2 se cambió por el PTC de 3 A, qué devkit ESP32 quedó montado y
por qué se quemó el anterior.

| Bloque | Estado | Detalle |
|---|---|---|
| Arquitectura eléctrica y rieles | dos LM2596 desde el 8-oct (U2 en 5,4 V para la lógica, ~7,15 V para los servos, medidos al 15-nov). **Schottky entre U2 y VIN colocado y funcionando (al 15-nov)**: resuelta la retroalimentación desde el USB. Batería: Hemmel BSL-012-007, AGM 12 V / 7 Ah; **cae demasiado con carga (dic)**. Rieles sin medir con osciloscopio | [20-electronica/arquitectura-electrica.md](20-electronica/arquitectura-electrica.md) |
| Encoders y PCNT | **los 4 validados (al 15-nov)**: motores andando con realimentación de posición por PCNT. El de la rueda 1 cuenta al revés: `Rover_Ensayos_Lazo` lo corrige con `SIGNO_ENCODER`. Falta el conteo de 10 vueltas (Ensayo C) | [20-electronica/encoders-pcnt.md](20-electronica/encoders-pcnt.md) |
| Drivers BTS7960 | **los 4 canales de la placa validados** (8-oct). El módulo que había fallado (pin mal soldado de fábrica) quedó en condiciones (al 15-nov) | [20-electronica/drivers-bts7960.md](20-electronica/drivers-bts7960.md) |
| Dirección swerve y servos | **andando (dic)**: las 4 ruedas se orientan, con giro gradual de los servos. Riel propio desde el 8-oct (V3 mitigado; se cierra con el barrido con el PTC de 3 A). F2 era un X50 (~0,5 A), mal dimensionado (V13): **sin registrar si ya se cambió** | [20-electronica/direccion-swerve-servos.md](20-electronica/direccion-swerve-servos.md) |
| Sensado de corriente | **TMCS (B4) andando por el ADS1115 (AIN0), con tara:** ~20 mA de diferencia contra el tester (10-dic). La lectura por IO33 e IO32 no se usa: mucho error. **ACS712 quemado y descartado por ahora**; AIN2 y AIN3 libres | [20-electronica/sensado-corriente.md](20-electronica/sensado-corriente.md) |
| MPU6050 | **andando en la placa (al 15-nov)** | [40-firmware/mpu6050_simple/](40-firmware/mpu6050_simple/mpu6050_simple.ino) |
| Protecciones y desacople | montado, Q1 puenteado; V5 y V6 abiertos | [20-electronica/protecciones-desacople.md](20-electronica/protecciones-desacople.md) |
| Conectores de potencia | J1 y J4..J7 reemplazados por cable soldado; batería por XT60 con fusible. **Todos los cables terminados (al 15-nov)**, salvo el del ACS712. F3..F6 de 5 A colocados. La seta se probó y corta (V7) | [30-pcb/mapa-conectores.md](30-pcb/mapa-conectores.md) |
| Mapa de GPIO y arranque seguro | documentado, V1 mitigado con pull-up y sin verificar | [40-firmware/mapa-gpio.md](40-firmware/mapa-gpio.md) |

---

## Cambios ya confirmados respecto del PDF

- El **ACS712-30A quedó cancelado como sensor de placa** (vuelve como respaldo a bordo desde el
  27-sep, ver abajo). Se reemplaza por un **TMCS1126B4** que mide **solo la rama de tracción**: la
  suma de los cuatro drivers, no cada rueda por separado ni el total de la PDB.
- **No se usa el sensado de corriente de los módulos BTS7960** (los pines `IS` quedan sin cablear).
- El **pinout del ESP32 cambió** respecto de la tabla del PDF (ver
  [40-firmware/mapa-gpio.md](40-firmware/mapa-gpio.md)).
- Los **pull-down de 10 k en las 8 líneas PWM no existen** en la placa. Se reemplazaron por una
  estrategia distinta con conmutadores analógicos NLAS4157.
- Los **4 PTC individuales de servo** se redujeron a **un solo PTC** para todo el riel.
- El MOSFET de polaridad inversa es **IRF9540N**, no IRF4905. **Desde el 27-sep está puenteado**: la
  polaridad se protege con un conector de un solo sentido.

## Cambios del 27-sep-2026, posteriores al `.sch`

- **Pull-up en L_PWM_4** (V1): componente agregado. Falta verificar con osciloscopio.
- **Q1 puenteado** (V2 no aplica).
- **ACS712-30A vuelve**, no como sensor de placa sino como segundo sensor a bordo en la pata de motor
  de una rueda delantera, leído por un **ADS1115** en el bus I2C junto al TMCS.
- **Ruedas del modelo: 150 mm de diámetro**, no 102 mm. La escala que abría este dato quedó cerrada
  el 11-dic en λ = 0,5: [10-metodologia-similitud.md](10-metodologia-similitud.md).

## Cambios del 8-oct-2026 (reunión de laboratorio)

| Cambio | Tipo | Estado |
|---|---|---|
| Segundo LM2596 en 7,2 V solo para los servos; U2 a 5 V solo para el ESP32 (V3 mitigado; V10 no aplica) | corte y puente + módulo | hecho |
| J1 (batería) reemplazado por cable de silicona soldado | conector sacado | hecho |
| J4..J7 (alimentación de drivers) reemplazados por cable soldado; puntera del lado del driver (V4 no aplica) | conector sacado | terminado al 15-nov |
| ADS1115 fijo a la placa, cables soldados (sin mazo en Y por J3) | componente agregado | hecho; responde en el bus (29-oct) |
| ACS712 cableado | agregado fuera de placa | quemado al 15-nov, ver abajo |
| TMCS1126 confirmado como B4 por la marca | verificación | cerrado |

El segundo LM2596 toma la entrada del nodo A, igual que U2: con la seta apretada, servos y ESP32
siguen alimentados. Ver [20-electronica/arquitectura-electrica.md](20-electronica/arquitectura-electrica.md).

## Reunión del 23-oct-2026

**Hecho:** mazos de señal y potencia con conectores con traba, casi completos. Cable de ~1,5 mm en
la mayoría de los tramos; la entrada de batería, con XT60 y fusible, en un cable más grueso. Ver
[30-pcb/mapa-conectores.md](30-pcb/mapa-conectores.md).

**Sin hacer, por falta de tiempo:** módulo BTS7960 que falló, medición de rieles, seta, V1,
sensores de corriente y PCNT.

**Bloqueado por Mecánica:** cables a los motores y la correspondencia driver ↔ rueda ↔ servo ↔
encoder. Los motores no están todos disponibles.

**Problema encontrado:** al conectar el USB del ESP32 con la batería desconectada, los LM2596
calientan mucho. Se cree que calentaron los dos, pero no está confirmado. El ESP32 sobrevivió y los
módulos **no quedaron dañados** (confirmado al 15-nov: son los mismos que siguen andando). Causa probable y corrección en
[20-electronica/arquitectura-electrica.md](20-electronica/arquitectura-electrica.md).

| Cambio | Tipo | Estado |
|---|---|---|
| Schottky en serie entre la salida de U2 y VIN del ESP32 | corte y puente + diodo | hecho (al 15-nov) |
| U2 de 5 V a 5,4 V, para compensar la caída del diodo | ajuste | hecho y medido (al 15-nov) |
| LM2596 de repuesto | compra | ya no urgente: los módulos no se dañaron |

Los motivos de cada descarte están en
[00-contexto/04-decisiones-descartadas.md](../00-contexto/04-decisiones-descartadas.md).

---

## Al 15-nov-2026

**Registro histórico:** lo vigente está arriba y en la sección del 26-dic. Avances reportados después
de la reunión del 23-oct (labos del 29-oct al 13-nov):

| Tema | Resultado | Tipo |
|---|---|---|
| Schottky entre U2 y VIN | colocado (baja caída, ~0,3 V); U2 en 5,4 V medido; todo anda bien. Cierra la retroalimentación desde el USB | corte y puente + diodo, hecho |
| Motores y encoders | los 4 CQR37D12V64EN-I andan con realimentación de posición por PCNT | validación |
| Correspondencia por rueda | 1 = FR, 2 = FL, 3 = RL, 4 = RR (driver, servo y encoder). Asentada en [mapa-gpio](40-firmware/mapa-gpio.md); falta el mazo y el firmware | definición |
| Módulo BTS7960 que había fallado | venía de fábrica con un pin mal soldado; resoldado y en condiciones | reparado |
| Riel de servos | LM2596 dedicado medido en ~7,15 V; servos confirmados MG996R | medición |
| Desacople local de los BTS7960 y 3 × 100 nF en los motores | sin montar. Los Dupont de fábrica de los motores sí se reemplazaron | pendiente |
| MPU6050 | anda en la placa | validación |
| Seta | probada: corta el bus de drivers (V7) | validación |
| F3..F6 | 5 A colocados; tipo a asentar (V14) | fusibles |
| Cables | todos terminados, salvo el del ACS712 | mazos |
| Batería | comprada: Hemmel BSL-012-007, plomo AGM 12 V / 7 Ah | compra |
| Posicionamiento de la electrónica en el modelo | definido | mecánica de montaje |
| Servos | F2 es un X50 (~0,5 A), mal dimensionado: probable causa de V13. A reemplazar por PTC de 3 A y volver a probar | componente a reemplazar |
| TMCS1126 | cableado a AIN0 del ADS1115 y a IO33; falta probarlo | sin probar |
| ACS712 | **se quemó** en una prueba fuera del rover, con fuente externa de 5 V; causa probable, un corto de la señal con los 5 V. **Reemplazo a definir** | a decidir |
| Servos | PTC de 3 A todavía sin comprar. V3 se cierra con el barrido nuevo | a comprar |
| Devkit ESP32 (ESP1) | **se quemó**; causa sin registrar. Va en zócalo: se reemplaza sin tocar la PCB. Hasta que llegue el nuevo no se puede probar nada en la placa | componente a reemplazar, a comprar |

Sin novedades: medición de rieles con osciloscopio, V1 y revisión de los LM2596 en vacío y con carga.

## Diciembre de 2026

| Tema | Resultado | Tipo |
|---|---|---|
| ESP32 | la placa volvió a andar con un ESP32 en el zócalo. Modelo y origen sin registrar | componente reemplazado |
| Manejo por WiFi | rumbo por selector circular, giro en marcha, 4WS, alineación por servo guardada en memoria. Hoy está en `Rover_Ensayos_Lazo`; las versiones anteriores se borraron | firmware |
| Firmware de ensayo | **`Rover_Ensayos_Lazo` (22-dic) es el vigente y anda bien:** encoders, inclinación, registro a CSV, rampa lenta y lazo de velocidad por rueda, apagado al encender. `Rover_Ensayos` queda de respaldo. Detalle en el [README de firmware](40-firmware/README.md) | firmware |
| TMCS1126 | leído por ADS1115 con tara; ~20 mA contra el tester (10-dic) | validación |
| Tensión de batería | AIN1 × 5,545 − 0,33 V, corregida contra el multímetro | calibración |
| PWM de motores | 5 kHz en los sketches de rover; los documentos de sensado suponían 20 kHz | configuración |
| Peso del modelo | 8,21 kg sin brazo y 9,045 kg con brazo (10 y 11-dic) | medición |
| Ruedas | geometría nueva, mismo diámetro (150 mm): más dientes y más deformables | cambio mecánico |
| Ensayos en arena | tres corridas preliminares a 8,7 kg, con batería baja | [resultados](50-ensayos/resultados-ensayos.md) |

**Sin novedades registradas:** V1, tipo F o T de F3..F6 (V14), valor del fusible general, desacople
local de los BTS7960, capacitores en los motores y rieles con osciloscopio.

## Los puntos V1 a V14

A lo largo de la documentación hay referencias del tipo (V1), (V2)... Son puntos de análisis de
escritorio que **quedan pendientes de confirmar midiendo, no defectos verificados**. Varios pueden
descartarse con una medición de dos minutos y algunos ya podrían estar descartados por las pruebas
hechas.

Están resumidos, con su método de confirmación y su sección de discusión, en
[30-pcb/pendientes-de-verificacion.md](30-pcb/pendientes-de-verificacion.md).

**Cualquier propuesta de cambio sobre esta placa tiene que decir si es un corte y un puente, un
componente a reemplazar o un rediseño.** La placa ya está fabricada y soldada: el costo de la
corrección importa tanto como su corrección técnica.
