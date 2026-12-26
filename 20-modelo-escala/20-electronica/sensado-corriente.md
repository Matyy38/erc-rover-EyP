---
titulo: Sensado de corriente — TMCS1126B4 (y ACS712, descartado por ahora)
estado: vigente
fecha: 2026-12-26
fuente: pcb-modelo-escala.md, sección sensado-corriente; decisiones del 27-sep-2026 (ADS1115 y ACS712); reunión de laboratorio del 8-oct-2026; análisis de precisión del reemplazo del ACS712 (1-dic-2026, hoja de datos Allegro ACS712); mediciones y sketches de dic-2026
---

# Sensado de corriente

### Qué se eligió y por qué

El ACS712-30A del PDF quedó cancelado **como sensor de placa**. En su lugar hay **un TMCS1126B4**
(Texas Instruments), sensor Hall con aislación reforzada, en encapsulado SOIC-10 ancho.

> **Al 26-dic-2026:**
>
> - **El TMCS anda**, leído por AIN0 del ADS1115 con tara: ~20 mA de diferencia contra el tester
>   (10-dic). La lectura por IO33, con el ADC del ESP32, no se usa: mucho error.
> - **El ACS712 está descartado por ahora.** Había vuelto el 27-sep como segundo sensor, en la pata de
>   motor de una rueda. Se quemó en noviembre en una prueba fuera del rover, con una fuente externa de
>   5 V; causa probable, un cortocircuito de la señal con los 5 V en una entrada. Su tarea, comprobar
>   la corrección por ciclo de trabajo, la hace el multímetro en serie (Ensayo A' del
>   [plan-de-ensayos](../50-ensayos/plan-de-ensayos.md)). La sección
>   [ACS712 de respaldo](#acs712-de-respaldo-27-sep-2026) queda como diseño, por si se retoma.

> **8-oct-2026:** se confirmó por la marca del chip que la variante montada es la **B4**: 100 mV/A,
> cero en 1,65 V. Queda cerrada la duda de sensibilidad. Hoja de datos en
> [tmcs1126-datasheet.pdf](tmcs1126-datasheet.pdf) (SBOSAF3D). El ADS1115 quedó fijo a la placa.

| Parámetro | Valor |
|---|---|
| Sensibilidad | **100 mV/A** |
| Tensión de salida a corriente cero (VREF interno) | **1,65 V** (variante B, bidireccional) |
| Rango lineal con VS = 3,3 V | **±15,5 A** |
| Resistencia del conductor interno | 0,7 mΩ (a 10 A disipa 70 mW) |
| Ancho de banda | 500 kHz |
| Consumo | 11 a 14,5 mA |
| Tiempo de encendido hasta salida válida | 34 ms |
| Aislación | reforzada, 8 mm de línea de fuga y de aire |

La ventaja frente a un shunt es doble: no hay modo común (la salida ya está referida a masa lógica)
y el aislamiento galvánico lo hace inmune a los flancos del bus conmutado, que es exactamente el
problema que tiene un shunt en el lado alto con un puente H al lado.

### Dónde está conectado

`contacto NO del relé (K1.14) -> U3.IN- -> [conductor interno] -> U3.IN+ -> riel +12 V -> F3..F6 -> drivers`

Tres consecuencias:

1. **Mide únicamente la rama de tracción.** Los dos LM2596 (el del ESP32 y el de los servos)
   cuelgan del nodo A, aguas arriba del relé y del sensor. Lo que se lee es la suma de los cuatro motores más el
   consumo lógico de los cuatro drivers. Para el modelo a escala eso es incluso mejor que medir el
   total: el número que sale es directamente la corriente de tracción.
2. **El signo queda invertido.** La corriente entra por IN- y sale por IN+. La función de
   transferencia es `VOUT = IIN·S + VREF` con IIN positiva de IN+ a IN-. Con este cableado,
   descargar la batería hace **bajar** la salida desde 1,65 V:
   `I_traccion = (1,65 - Vout) / 0,1`
   Conviene confirmarlo con una carga conocida en el primer ensayo. Dar vuelta IN+/IN- no gana
   rango, porque el dispositivo es simétrico alrededor de 1,65 V.
3. **No hay medición por rama en la placa.** Con los pines IS de los BTS7960 sin usar, no se puede
   estimar el torque rueda por rueda desde el rover. Para el ensayo de caracterización `τ = K·(I - I0)` no
   molesta (ese ensayo va en banco con un motor por vez), pero sí impide validar el reparto de carga
   entre ruedas durante una trepada.

> **Nota de trazabilidad (16-sep-2026).** Hubo una contradicción entre documentos:
> `metodologia-modelo-escala` §3 afirmaba que el sensor medía el **consumo total de la PDB** y que
> por eso el Ensayo D quedaba invalidado por la contaminación de los servos. **Se resolvió a favor de
> este documento:** el TMCS1126 está en la rama conmutada, aguas abajo del relé, y los servos y el
> ESP32 cuelgan del nodo A, aguas arriba. Lo confirma la consecuencia arquitectónica ya documentada:
> al apretar la seta muere el bus de los drivers pero los servos y el ESP32 siguen alimentados; si
> los servos estuvieran en la rama medida, caerían con la seta. El análisis superado quedó archivado
> en [90-archivo/analisis-sensado-superado.md](../../90-archivo/analisis-sensado-superado.md).
>
> **Consecuencia práctica:** el Ensayo D es válido con el sensor de a bordo. El instrumento externo
> pasó de corrección obligatoria a mejora opcional, y el puente sobre la placa (cortar pista y
> reinsertar el sensor) es innecesario: ya está donde corresponde. Ver
> [50-ensayos/instrumentacion.md](../50-ensayos/instrumentacion.md).

Estado de cada afirmación del análisis superado:

| Afirmación de `metodologia` §3 | Estado |
|---|---|
| El sensor mide el total de la PDB | **Incorrecta.** Mide solo tracción |
| El Ensayo D queda invalidado | **No.** El Ensayo D es válido con el sensor de a bordo |
| Opción B: cortar pista y reinsertar el sensor | **Innecesaria.** Ya está donde corresponde |
| Opción C: instrumento externo obligatorio | **Degradada a opcional** |
| Opción A: Ensayo A fuera de la PDB | **Sigue vigente**, por su propio motivo: el motor se alimenta directo desde la fuente en continua pura |

**El único término parásito real** es el VCC lógico de los cuatro BTS7960, estimado en **10 a 30 mA**
(ver el presupuesto del riel de 3,3 V en
[arquitectura-electrica.md](arquitectura-electrica.md)). Es constante, así que se resta como línea de
base: se lee con el bus energizado y los motores parados, en el mismo tarado de cero que ya hay que
hacer al empezar cada sesión por la deriva térmica del Hall. No hay ningún otro consumo en la rama
medida.

### Rango de medición contra corriente de bloqueo (V8)

| Escenario | Corriente | Salida del sensor | ¿Entra en rango? |
|---|---|---|---|
| Marcha normal, 4 motores | 2 a 6 A | 1,45 a 1,05 V | Sí |
| Arena, mayor valor registrado en las corridas preliminares (dic) | 10,1 A | 0,64 V | Sí |
| Un motor bloqueado, tres girando | ~8 A | 0,85 V | Sí |
| Cuatro motores bloqueados | 22 A | saturaría a los 15,5 A | No |

El sensor satura alrededor de 15,5 A. Más que un error, es una decisión de diseño que conviene
asumir explícitamente: **el canal analógico cubre la operación normal y el canal digital OC cubre la
zona de falla**. Para eso hay que ajustar el umbral (V9). Alimentar el sensor con 5 V no ayuda,
porque el techo real lo pone la entrada del ADC del ESP32 en 3,3 V.

Resolución alcanzable con el ADC interno (ya reemplazado por el ADS1115 para ensayos: 1,25 mA por
cuenta con el PGA de ±4,096 V que se usa desde el 13-nov): el ADC de 12 bits sobre 3,3 V da 0,806 mV por escalón, o sea **8 mA por
escalón**. El ruido de entrada del sensor (150 uA/√Hz) filtrado a 1,6 kHz da unos 6 mA rms, del
mismo orden. El límite práctico va a ser la no linealidad conocida del ADC del ESP32, que hay que
calibrar por puntos.

> **Nota (actualizada al 13-nov-2026):** el canal del TMCS usa **±4,096 V a propósito**, no por
> simplicidad: con ±2,048 V satura a unos −4 A de regeneración, que aparece en las pruebas de
> inversión y frenado. Queda en 1,25 mA por cuenta. Asignación por canal en
> [instrumentacion.md](../50-ensayos/instrumentacion.md).

### Cadena de acondicionamiento

| Bloque | Componentes | Función |
|---|---|---|
| Alimentación del sensor | +3,3 V -> C4 100 n -> FB1 (ferrita) -> C3 100 n -> VS | filtro en pi, aísla el sensor del ruido del riel lógico. Es la topología que recomienda el fabricante |
| Umbral de sobrecorriente | R3 4,7 k (de VS a VOC) + R4 47 k (de VOC a GND) + C5 1 u | divisor que fija el umbral |
| Salida al ADC | R15 1 k serie + C8 100 n a masa -> IO33 | pasabajos de **1,59 kHz** (τ = 100 us). Atenúa 22 dB a 20 kHz, pero solo ~10 dB a 5 kHz, que es el PWM de los sketches de rover (ver nota) |
| VREF (pin 7) | libre, solo con una etiqueta local `Vref_CS` | ver nota |
| OC (pin 3) | R2 4,7 k a masa | ver V9 |

Sobre el PWM de 5 kHz: lo que el filtro deja pasar lo promedia el ADS1115. A 128 muestras/s, como lo
configuran los sketches, cada conversión integra 7,8 ms, unos 39 períodos de PWM. Por eso el filtro
alcanza para leer por AIN0, pero no para muestrear IO33 crudo.

Sobre el R15 de 1 k: además de filtrar, aísla el capacitor de 100 nF de la salida del sensor. El
TMCS1126 admite como máximo 4,7 nF directamente en VOUT; sin esa resistencia serie el amplificador
de salida podría oscilar. Está bien resuelto.

Sobre VREF libre: es una **salida**, no una entrada, así que dejarla al aire es legal. Es una
oportunidad disponible: llevándola a un segundo canal de ADC y midiendo `Vout - Vref` en vez de
`Vout - 1,65 V` se cancelan el error de referencia, su deriva térmica y buena parte de la deriva del
propio ADC. No hay ningún ADC1 libre, pero desde el 13-nov **AIN3 del ADS1115 está libre**: un cable
desde el pin 7 a AIN3 permite leer en diferencial AIN0 − AIN3 (es uno de los pares que admite el
ADS1115; AIN0 − AIN2 no). Mejora opcional, sin cortes, no decidida.

### Umbral de sobrecorriente y pin OC (V9)

**Umbral.** La ecuación del fabricante es `VOC = S · IOC / 2,5`. Con el divisor actual:
`VOC = 3,3 × 47 / (47 + 4,7) = 3,0 V`, lo que da

`IOC = 2,5 × VOC / S = 2,5 × 3,0 / 0,1 = 75 A`

75 A no los alcanza este sistema, así que la protección no llegaría a dispararse nunca. Además el
fabricante pide que la resistencia inferior del divisor sea **menor a 10 k** (la impedancia de
entrada del pin VOC es 120 k y carga el divisor); R4 = 47 k queda fuera de esa guía y agrega un
error de umbral del orden del 30 %. Conviene medir la tensión real en VOC antes de dar el cálculo
por válido.

Ajuste propuesto, para un umbral de 25 A (por encima del bloqueo de 22 A, así no hay falsos
positivos):

`VOC = 0,1 × 25 / 2,5 = 1,0 V`

| Componente | Actual | Propuesto |
|---|---|---|
| R3 (VS a VOC) | 4,7 k | 11 k |
| R4 (VOC a GND) | 47 k | 4,7 k |
| VOC resultante | 3,0 V | 0,987 V |
| IOC resultante | 75 A | 24,7 A |

La histéresis de la variante de 100 mV/A es de 1,4 A, así que rearmaría a los 23,3 A. También
conviene subir C5 de 1 uF a 10 uF: el fabricante lo pide para estabilizar el umbral del comparador
en ambientes con flancos de modo común rápidos, que es justo el caso de un puente H.

**Pin OC.** Es una salida de colector abierto activa en bajo, conectada a masa a través de R2 =
4,7 k. Con un pull-down no puede subir nunca, así que la señal queda siempre baja y no va a ningún
lado. El fabricante dice que si no se usa se conecte a masa, así que no rompe nada.

**Mejora de alto valor:** hoy los `R_EN`/`L_EN` de los cuatro BTS7960 están atados permanentemente a
+3,3 V. Si en vez de eso ese nodo de enables se lleva a 3,3 V a través de una resistencia de pull-up
de 4,7 k y se le conecta el pin OC del TMCS1126, se obtiene:

- Corte de los cuatro puentes en 100 ns ante sobrecorriente, sin intervención del firmware.
- Rearme automático con histéresis.
- Cero GPIO consumidos.
- Y si además ese nodo se lleva a una entrada del ESP32 (cuando se libere una), se puede contar
  cuántas veces disparó.

Es una resistencia y una pista, y convierte una protección inactiva en la más rápida de la placa.
**Descartada por ahora (15-nov):** el pin OC sigue a masa por R2.

### Calibración

**Estado (dic):** con tara y ADS1115 dio ~20 mA de diferencia contra el tester (10-dic). Para los
ensayos alcanza: la rev. 3.0 del [plan-de-ensayos](../50-ensayos/plan-de-ensayos.md) no pide
calibración formal. Los pasos 2 a 4 de abajo no tienen resultado registrado y quedan como mejora.

El TMCS1126 viene calibrado de fábrica (error de sensibilidad de 0,3 % en grado B), así que el error
dominante no es el sensor sino el conversor y el cero. Procedimiento completo:

1. Con el bus energizado y sin carga, leer `Vout` y guardarlo como cero real. No asumir 1,65 V.
2. Poner una carga conocida (lámpara de auto, resistor de potencia) medida con pinza amperométrica
   en 3 o 4 puntos entre 1 y 10 A, y ajustar una recta.
3. Repetir con los motores girando y PWM activo, para ver cuánto ripple queda después del filtro y
   decidir el promediado por software.
4. Verificar el cero a distintas temperaturas: la deriva de offset de esta variante son 30 uV/°C
   típicos, o sea 0,3 mA/°C referido a la entrada. Despreciable.

---

## ACS712 de respaldo (27-sep-2026)

> **Descartado por ahora (dic-2026).** El sensor se quemó y no se repone. Es el diseño para retomarlo
> si el Ensayo A' con multímetro no alcanza. Lo que se sacrifica sin él: la comparación continua en
> marcha y una rueda medida por separado.

Con el ADS1115 comprado quedan canales libres, y se suma el ACS712-30A que ya estaba disponible. Va
**a bordo**, no como instrumento externo, y se lee por el mismo bus I2C.

### Dónde va

En la **pata de motor de una rueda delantera**, entre la salida del BTS7960 y el motor. Ahí mide la
corriente real del motor, con signo, que es la que produce torque. Las dos razones:

1. El TMCS está del lado de la batería y con PWM lee `D · I_motor`, no `I_motor`. El ACS712 en la
   pata del motor valida la corrección por ciclo de trabajo. Ver
   [50-ensayos/instrumentacion.md](../50-ensayos/instrumentacion.md).
2. Puede quedar en la misma posición en el Ensayo A (pata del motor alimentada desde la fuente de
   banco) y en el Ensayo D, así su error de ganancia se cancela para esa rueda. El TMCS no puede
   estar en el Ensayo A.

Delantera porque en subida pierde carga normal y desliza primero. La alternativa, en la entrada de
batería, daba respaldo del total y consumo de servos por diferencia (útil para V3), pero con el mismo
sesgo por D que el TMCS.

### Conexión

> **Actualizado el 1-dic-2026** para el reemplazo: canales según la asignación del 13-nov (AIN1 ya
> lee V_bat) y alimentación en 5,4 V, que es donde está U2 desde el 23-oct. La versión anterior
> suponía 5 V, cero en 2,5 V y salida a AIN1.

| Punto | Detalle |
|---|---|
| Alimentación | Riel del buck (U2, LM2596) que alimenta al ESP32. **Sin regulador propio** (corrección del 15-nov: el 78L05 o AMS1117-5.0 que figuraba acá nunca se colocó, y además no regularían con 5 V de entrada). U2 está en **5,4 V**: dentro del rango de 4,5 a 5,5 V de la hoja de datos, con 0,1 V de margen. Si se toma después del Schottky queda en ~5,1 V. **Falta asentar de qué nodo se alimenta** |
| Salida | a **AIN2** del ADS1115 (libre desde el 13-nov), con 10 k en serie (limita la corriente si el ACS712 queda alimentado antes que el ADS) |
| Referencia de alimentación | **propuesta (1-dic):** divisor 1:2 de su Vcc (por ejemplo 10 k / 10 k) a **AIN3**, para corregir cero y ganancia por ratiometría. Compite por AIN3 con la lectura opcional de VREF del TMCS (ver arriba); sin decidir |
| Rango útil | con Vcc = 5,4 V el cero queda en 2,7 V y el techo de 3,3 V del ADS deja **+8,4 A** en un sentido; en el otro, el límite es el del sensor (30 A). En la pata de un motor (±5,5 A en bloqueo) la salida va de 2,31 a 3,09 V; con la batería recién cargada (±6,6 A), de 2,23 a 3,17 V |
| Sensibilidad | 66 mV/A a 5 V; **~71 mV/A a 5,4 V** (ratiométrica). Cero en Vcc/2 |

El canal del TMCS va a AIN0 con un **cable desde el nodo Vout_CS**: es un agregado sin cortes, y el
ESP32 sigue leyendo por IO33. **Montado (13-nov):** cablecito por debajo de la placa desde el pin
IO33. Mapa completo de canales en
[50-ensayos/instrumentacion.md](../50-ensayos/instrumentacion.md). El ADS1115 comparte el bus I2C
con el MPU6050 ([40-firmware/mapa-gpio.md](../40-firmware/mapa-gpio.md)).

**Montaje real:** el ADS1115 quedó **fijo a la placa, con los cables soldados** (8-oct). La
asignación real de canales quedó fijada el 13-nov: AIN0 TMCS, AIN1 V_bat, AIN2 y AIN3 libres.

### Qué versión comprar (1-dic-2026)

**Si se retoma: el ACS712-30A, no el de 5 A.** El límite lo pone el
techo de 3,3 V del ADS1115 con el cero corrido a 2,7 V por la alimentación de 5,4 V:

| Versión | Sensibilidad a 5,4 V | Corriente positiva antes de pasar 3,3 V | Ruido en A (pico a pico, típico) |
|---|---|---|---|
| 05B (5 A) | ~200 mV/A | **~3 A** | 21 mV / 185 mV/A ≈ 0,11 A |
| 20A | ~108 mV/A | ~5,6 A | 11 mV / 100 mV/A ≈ 0,11 A |
| 30A | ~71 mV/A | **~8,4 A** | 7 mV / 66 mV/A ≈ 0,11 A |

- El de 5 A se recorta en ~3 A: una rueda a 30° pide 1,75 a 2,14 A de promedio con el modelo de 10 a
  12,5 kg ([10-metodologia-similitud.md](../10-metodologia-similitud.md) §2), una trasera más, y los
  arranques y las inversiones pasan de largo. En un bloqueo (5,5 a 6,6 A) además supera el máximo
  absoluto de la entrada del ADS.
- El de 5 A **no da más resolución real**: el ruido de los tres, medido en amperes, es el mismo (la
  hoja de datos lo explica: el piso de ruido del Hall es de ≈1 G, y dividido por la sensibilidad da
  la mínima corriente que se resuelve).
- Si el de 5 A ya estuviera comprado, se puede usar con un divisor de 10 k / 20 k en la salida (la
  hoja pide al menos 4,7 kΩ de carga), a cambio de más soldadura y de otro término de error.

### Precisión esperada con el ACS712-30A (análisis del 1-dic-2026)

Datos de la hoja de datos de Allegro (tabla x30A y características comunes). Lo marcado como
estimado es cuenta propia y se confirma con las mediciones del final.

**Sensibilidad real en este montaje.** La salida es proporcional a Vcc:

$$S = 66\ \text{mV/A}\cdot\frac{5{,}4}{5}\approx 71\ \text{mV/A},\qquad V_{cero}=\frac{V_{cc}}{2}\approx 2{,}7\ \text{V}$$

Con el ADS en ±4,096 V, una cuenta vale 125 µV: **1,75 mA por cuenta**. La cuantización no pesa.

**Presupuesto de error, fuente por fuente:**

| Fuente | Dato | En amperes | Se elimina con | Lo que queda |
|---|---|---|---|---|
| Ganancia de fábrica | 63 a 69 mV/A a 25 °C (hoja) | ±4,5 % | calibración contra multímetro | el error del multímetro (~1 a 2 %, según su manual). Para K se cancela: mismo sensor en el Ensayo A y en el D |
| Simetría | 98 a 102 % (hoja) | hasta 2 % de diferencia entre sentidos | calibrar en **los dos sentidos** | ~0 |
| No linealidad | 1,5 %, definida como compresión de ganancia cerca de los 30 A por saturación del concentrador de flujo (hoja) | en ±6 A (20 % de la escala), despreciable (estimado) | los 5 puntos de calibración la muestran | < 0,5 % (estimado) |
| Cero inicial | la hoja no da mínimo ni máximo, solo "Vcc × 0,5" típico | desconocido | tara | ~ruido |
| **Tensión de alimentación** | el cero es Vcc/2 (ratiometría, hoja) | **7 mA por cada mV que se mueve Vcc**: 20 mV de deriva del LM2596 son 140 mA | medir Vcc en AIN3 y corregir, o tarar seguido | ~10 mA (estimado) |
| Deriva térmica del cero | −0,35 mV/°C por debajo de 25 °C; −0,08 mV/°C por encima (hoja) | 5 mA/°C y 1,2 mA/°C | tara en cada corrida | < 10 mA |
| Deriva térmica de la ganancia | 0,007 mV/A/°C (hoja) | 0,01 %/°C | — | despreciable |
| **Campo magnético externo** | acople de 12 G/A (hoja) | campo terrestre (~0,5 G): ~40 mA. Cable con 5 A a 1 cm (~1 G): ~80 mA (estimado) | tara en la posición final; cables de potencia lejos del módulo | 10 a 40 mA |
| Ruido | 7 mV pico a pico, 2 kHz de ancho de banda (hoja) | ~6 mA eficaces por conversión del ADS a 860 muestras/s; ~2 mA a 128, que es lo que usan los sketches (estimado) | promediar N conversiones (÷√N) | ~1 mA |
| Acople por dV/dt de la pata del motor | la hoja no lo especifica | desconocido | medirlo | ? |
| Carga del ADS con la R de 10 k en serie | impedancia de entrada del orden de MΩ | décimas de % de ganancia | la calibración lo absorbe | ~0 |

**Suma.** Con tara, calibración en los dos sentidos y corrección por Vcc quedan ~±1 a 2 % de
ganancia (multímetro) y ~±20 a 50 mA de cero (campo externo, deriva, alimentación):

| Corriente | Error de cero relativo | Total aproximado |
|---|---|---|
| 5,5 A (bloqueo) | ~1 % | ±2 % |
| 1,75 a 2,14 A (una rueda a 30°, promedio) | ~1 a 3 % | **±2 a 5 %** |
| 0,5 A (vacío, I₀ del Ensayo B) | ~5 a 10 % | **±5 a 10 %** |

A corriente baja manda el cero, y eso pega en I₀ y en τ = K·(I − I₀). Sin las tres correcciones,
el cero puede irse a ±100 a 200 mA (5 a 11 % a esas corrientes). **¿Alcanza?** El ACS712 tendría que
validar en marcha una corrección por ciclo de trabajo del orden del 10 % (D ≈ 0,9): con ±2 a 5 % se
ve; con el cero sin corregir, no. Es coherente con el criterio del 5 % del Ensayo A' en
[plan-de-ensayos](../50-ensayos/plan-de-ensayos.md).

**Verificación del ruido por dos caminos** (es la única fuente que no sale directo de la tabla):

- Por ancho de banda: 7 mV / 66 mV/A = 0,106 A pico a pico con el filtro de 2 kHz de un polo, cuyo
  ancho de banda de ruido es de ~3,1 kHz. El ADS1115 a 860 muestras/s integra ~1,16 ms,
  que equivalen a ~430 Hz de ancho de banda de ruido. Factor √(430/3100) ≈ 0,37: ~39 mA pico a pico, o sea **~6 mA eficaces**.
- Por densidad: ~1,1 mV eficaces en 3,1 kHz son ~20 µV/√Hz; en 430 Hz, 0,41 mV, que son **~6 mA
  eficaces**. Coinciden.

Consecuencia: como el ADS integra cada conversión, **el capacitor de filtro del módulo casi no
cambia el resultado**. Los módulos genéricos suelen traer 1 nF (a verificar en el que se compre):
con 1 nF el ruido instantáneo es varias veces mayor, pero la integración lo baja igual. Solo
importaría si la salida se leyera cruda con el ADC del ESP32.

**Riesgos en el uso:**

- **Rampa (Ensayo 0 y D):** al inclinar el modelo cambia la componente del campo terrestre que ve el
  sensor (~40 mA). Tarar con el modelo ya en el ángulo de ensayo.
- **Cableado:** el campo de los cables cercanos entra como cero falso. Geometría fija: mazo
  precintado y módulo a unos centímetros del bus y de los otros motores.
- **Nodo que conmuta:** la pata del motor salta entre 0 y 12–14 V a 5 kHz, y Allegro no especifica
  cuánto se acopla a la salida. Es la incógnita más grande de la tabla.
- **5,4 V contra 5,5 V máximos:** si U2 se desajusta hacia arriba, el sensor queda fuera de
  especificación.

**Mediciones para confirmar el análisis** (si se retoma el sensor):

1. **Ruido y tara:** bus energizado y motores parados, 1000 conversiones en AIN2: media y desvío.
   Esperado: desvío de ~5 a 10 mA. Mucho más es ruido de la instalación, no del sensor.
2. **Acople por dV/dt:** motor de esa rueda desconectado (la pata conmuta pero no circula corriente);
   comparar la lectura con PWM al 50 % contra PWM apagado. Cualquier diferencia es acople.
3. **Campo externo:** con la tara hecha, girar el modelo 90° e inclinarlo; anotar cuánto se corre el
   cero.
4. **Alimentación:** registrar Vcc del sensor por AIN3 durante una corrida para ver cuánto se mueve
   y si vale la corrección en firmware.
5. **Calibración:** 5 puntos de 0 a 5 A **en cada sentido** contra el multímetro. El residuo del
   ajuste lineal da la no linealidad real.

### Qué no hace

- No mide el total: es una rueda. La extrapolación usa el total del TMCS corregido por D.
- No reemplaza a la protección por sobrecorriente.
- Su cero deriva más que el del TMCS y depende de Vcc: tarar al inicio de cada corrida y leer su
  Vcc (ver la precisión esperada, arriba).

---

Los puntos V8, V9 y V11 y sus mediciones están resumidos en [30-pcb/pendientes-de-verificacion.md](../30-pcb/pendientes-de-verificacion.md). El uso de este sensor en los ensayos está en [50-ensayos/instrumentacion.md](../50-ensayos/instrumentacion.md).
