---
titulo: Instrumentación de ensayos del modelo a escala
estado: vigente
fecha: 2026-12-26
fuente: metodologia-modelo-escala-y-presupuesto-pdb.md §2, §3.3, §3.4 y riesgos de medición de §5; decisiones del 27-sep-2026 (ADS1115 comprado, ACS712 a bordo); plan de ensayos rev. 3.0 (11-dic-2026) y mediciones de dic-2026
---

# Instrumentación de ensayos

**El sensor de corriente por motor no es necesario para la extrapolación.** Alcanza con el sensor
general (TMCS), corregido por ciclo de trabajo, y con un multímetro como referencia común: con él se
mide K en el Ensayo A y contra él se comprobó el TMCS.

El ACS712 en la pata de una rueda, sumado el 27-sep como respaldo, está **descartado por ahora**
(dic-2026): se quemó en noviembre y el multímetro en serie cubre el Ensayo A'.

El montaje del sensor de a bordo, qué mide exactamente y el diseño del ACS712 están en
[20-electronica/sensado-corriente.md](../20-electronica/sensado-corriente.md).

---

## Cadena adoptada (27-sep-2026, actualizada al 26-dic)

Todo se lee por I2C con un solo ADS1115 a bordo. No hay instrumento externo con un segundo
microcontrolador.

| Instrumento | Dónde | Qué mide | Rol |
|---|---|---|---|
| TMCS1126B4 (placa) | entre relé y fusibles de drivers | corriente de batería de los 4 drivers | canal principal del Ensayo D. **Andando, con tara:** ~20 mA contra el tester (10-dic) |
| ADS1115 (a bordo) | fijo a la placa, cables soldados (8-oct); mismo bus I2C que el MPU6050 | convierte el TMCS y V_bat a 16 bits | reemplaza al ADC del ESP32 |
| Balanza de gancho | entre modelo y anclaje | fuerza de tracción | método primario en piso duro. **La presta la facultad** |
| Multímetro 10 A | en serie con el motor (Ensayos A, A' y B) | corriente real del motor | referencia; comprueba la corrección por D |
| Brazo + balanza de cocina | eje de salida | torque en bloqueo | Ensayo A |

**Canales del ADS1115** (dirección 0x48; el MPU6050 está en 0x68). Asignación real desde el
13-nov-2026:

| Canal | Señal | PGA | Resolución |
|---|---|---|---|
| AIN0 | Vout_CS del TMCS (el mismo nodo que IO33) | ±4,096 V | 1,25 mA por cuenta |
| AIN1 | V_bat: nodo del divisor 10 k / 2,2 k (el mismo que IO32), cableado directo, sin resistencia serie: la de 10 k del divisor ya limita la corriente. Reemplaza al ACS712 del diseño | ±4,096 V | 0,69 mV de batería por cuenta |
| AIN2 | libre | — | — |
| AIN3 | libre. Uso posible, sin decidir: VREF del TMCS, para restarle el error de referencia. Ver [sensado-corriente](../20-electronica/sensado-corriente.md) | — | — |

Conversión de AIN1, corregida contra el multímetro (dic): V_bat = AIN1 × 5,545 − 0,33 V.

> **Cambio del 13-nov-2026.** AIN1 pasó a leer V_bat, para comparar el ADC del ESP32 contra el
> ADS1115 sobre la misma tensión y detectar falta de linealidad. **Resultado (dic):** el ADC del ESP32
> da mucho error y no se usa, ni por IO33 ni por IO32. AIN0 pasó de ±2,048 V a ±4,096 V: con
> ±2,048 V satura a unos −4 A de regeneración (salida por encima de 2,048 V), que aparece justo en las
> pruebas de inversión y de frenado. A 1,25 mA por cuenta sigue sobrando para medir en amperes. AIN1 necesita ±4,096 V: con
> la batería cargada (14,4 V) el nodo llega a 2,6 V.
>
> Diseño original, superado: AIN0 TMCS a ±2,048 V; AIN1 ACS712 con 10 k en serie; AIN2 alimentación
> del ACS712 dividida por 2; AIN3 reservado para el IS del BTS7960 de esa rueda.

- **ADS1115 a 3,3 V.** A 5 V no reconoce el alto de 3,3 V del ESP32. Ninguna entrada puede pasar de
  3,3 V.
- **Muestreo:** 128 muestras/s, de a una conversión, como lo configuran los sketches. Cada conversión
  integra 7,8 ms, unos 39 períodos del PWM de 5 kHz: el ADS1115 promedia la modulación por sí solo,
  cosa que el ADC del ESP32 no hace. `Rover_Ensayos_Lazo` guarda una fila cada 40 ms, con la corriente
  medida en cada fila.
- **Qué se sacrifica: los picos cortos no se ven.** A 25 filas por segundo y 7,8 ms de promedio, un
  arranque de pocos ms sale recortado. Para régimen, que es lo que pide la extrapolación, alcanza.
  Subir a 860 muestras/s es un cambio de firmware, con menos promedio por lectura (unos 6 períodos de
  PWM a 5 kHz).
- **Sin GPIO libre para ALERT/RDY:** se lee por sondeo.

### Corrección por ciclo de trabajo

Con PWM, cada driver toma de la batería aproximadamente `D · I_motor`: en el tiempo de apagado la
corriente del motor recircula por el puente sin pasar por la batería. El TMCS está del lado de la
batería, así que lee

$$I_{TMCS} \approx \sum_i D_i \cdot I_{motor,i} \quad\Rightarrow\quad \bar I_{motor} \approx \frac{I_{TMCS}}{4\,D}\ \text{(mismo D en las 4)}$$

Sin corregir, con D ≈ 0,9 hay ~10 % de sesgo, y **no se cancela con K**, porque K se mide en
continua pura. El firmware registra el D comandado de cada rueda en cada muestra. El Ensayo A'
comprueba la corrección contra el multímetro en serie con el motor. La cuenta necesita el mismo D en
las cuatro ruedas: el lazo de velocidad va apagado.

> **Corrección (27-sep-2026).** La versión anterior de este archivo decía que en el Ensayo D "el
> total dividido cuatro es el promedio, que es lo que pide la extrapolación". Es el promedio de la
> corriente de batería, no de motor: falta dividir por D.

### El TMCS no puede estar en el Ensayo A

El Ensayo A alimenta el motor desde la fuente de banco entre 1 y 8 V. Con esa tensión en el bus no
arrancan ni el LM2596 ni la bobina del relé: el TMCS no ve el motor. El TMCS se calibra aparte, con
carga resistiva a tensión nominal contra el multímetro. El argumento de cancelación del error de
ganancia (2.2) solo aplicaría a un sensor en la pata del motor, presente en el A y en el D, y hoy no
hay ninguno. Para el TMCS, la trazabilidad pasa por el multímetro, que es la misma referencia con la
que se mide K. El 10-dic dio ~20 mA de diferencia: alcanza.

---

## Medición de corriente sin el INA226

### 2.1 Qué necesita realmente cada ensayo

| Ensayo | Qué mide | ¿Con qué se mide? | Por qué |
|---|---|---|---|
| A (constante K) | corriente de un motor bloqueado | multímetro en serie | se ensaya de a un motor, en continua pura, fuera de la placa |
| A' (corrección por D) | corriente de un motor bloqueado, con PWM | multímetro en serie y TMCS | compara I_TMCS / D contra la corriente real |
| B (verificación por fcem) | corriente en vacío | multímetro en serie | también de a un motor |
| C (encoder) | no usa corriente | — | — |
| D (tracción) | corriente de los cuatro | TMCS | el total dividido cuatro es el promedio de corriente **de batería**; dividido además por D da el de motor, que es lo que pide la extrapolación |

El sensor por motor nunca fue necesario para la calibración: en el Ensayo A no hay otro motor conectado.

### 2.2 El argumento fuerte: el error de ganancia se cancela

> **Hoy no aplica de forma directa:** pide el mismo sensor en el Ensayo A y en el D, y ese era el
> ACS712. Sin él, el error de ganancia del TMCS (chico de fábrica, aunque el grado de precisión no se
> registró) y el del multímetro entran en la cuenta. Queda por si se retoma un sensor en la pata del motor.

En el Ensayo A, K sale como la pendiente de torque contra corriente, donde la corriente es **lo que lee la cadena de medición**, no la corriente verdadera. Si el sensor tiene 4% de error de ganancia, K sale con 4% de error en sentido contrario. En el Ensayo D se convierte corriente a torque con esa misma K, leyendo con el mismo sensor: los dos errores se cancelan exactamente.

$$\tau = K_{medido}\cdot(I_{medido} - I_0), \qquad K_{medido} = \frac{\tau_{real}}{I_{medido} - I_0}$$

Lo que **no** se cancela:

- **La linealidad.** Si el sensor no es lineal, la pendiente no es constante. Los Hall aislados como el TMCS son buenos en esto.
- **El offset de cero.** Deriva con temperatura y es la fuente de error dominante en un Hall. Solución: tarar el cero al empezar cada sesión, con el bus energizado y los motores parados.
- **El punto de operación.** Calibrar en el rango donde después se va a medir.

### 2.3 El eslabón débil es el conversor, no el sensor

El TMCS1126 entrega tensión analógica. Leerlo con el conversor interno del ESP32 mete el peor eslabón de la cadena: 2 a 3% de error, y **no lineal**, que es justamente lo único que no se cancela.

| Opción | Costo aprox. (USD) | Resolución a 100 mV/A | Nota |
|---|---|---|---|
| ADC interno ESP32, 12 bits | 0 | 8 mA por cuenta | no lineal, eslabón débil |
| ADS1115, 16 bits, I2C | 3 | 1,25 mA por cuenta | **adoptado** |
| ADS1015, 12 bits, I2C | 2 | 20 mA por cuenta | lineal, alcanza si se promedia |

**Decisión: se adopta el ADS1115.** Con él, la limitación de precisión pasa a ser el montaje mecánico del brazo de calibración, que es lo correcto.

### 2.4 Verificar el fondo de escala

Con 100 mV/A y alimentación de 3,3 V con referencia en la mitad, el rango lineal queda en ±15,5 A. El bloqueo simultáneo de los cuatro motores son 22 A: **el sensor satura ahí**. Para los ensayos no molesta: a 30° en piso duro los cuatro motores suman 7 a 8,6 A (10 a 12,5 kg), y el mayor valor registrado en arena fue de 10,1 A. Pero implica que no sirve para caracterizar el bloqueo ni como base de protección por sobrecorriente.

Según la hoja de datos (SBOSAF3D, rev. mayo 2026, en
[20-electronica/tmcs1126-datasheet.pdf](../20-electronica/tmcs1126-datasheet.pdf)), la familia va de
9,9 a 150 mV/A y el código B4 es 100 mV/A con cero en 1,65 V: rango lineal ±15,5 A con VS = 3,3 V.
**Confirmado el 8-oct-2026 por la marca del chip: es B4.** El grado de precisión no se registró; no
cambia nada práctico, porque la calibración contra multímetro absorbe el error de ganancia.

### 2.5 Instrumentos externos, por relación valor-costo

| Instrumento | Costo (USD) | Para qué | Veredicto |
|---|---|---|---|
| Lectura de corriente de la fuente de banco | 0 | Ensayo A, referencia independiente | hacerlo, es gratis |
| Multímetro en serie, escala 10 A | 0 | Ensayo A, referencia de calibración | hacerlo |
| Balanza de gancho digital | 0 (la presta la facultad) | tiro en barra (ver 2.6) | conseguida |
| Pinza amperométrica de continua | 40 a 70 | diagnosticar un motor sin desarmar | útil, no imprescindible |
| Shunt 0,1 Ω + osciloscopio | ya disponible | ver la forma de onda real bajo modulación | mejor diagnóstico, solo banco |
| Sensor por motor (ACS758, INA226) | 15 | corriente individual continua | no necesario |
| ACS712-30A en una rueda | a reponer | respaldo y validación de la corrección por D | **descartado por ahora (dic)**: se quemó en noviembre y lo cubre el multímetro en el Ensayo A' |

Durante el Ensayo A, anotar el multímetro en serie y la lectura de la fuente a la vez: si difieren, se detecta en el momento. El TMCS no puede estar en ese ensayo, ver arriba.

### 2.6 Alternativa sin corriente: tiro en barra

Método estándar en terramecánica. Se ata el modelo a un punto fijo a través de una balanza de gancho, se comandan los motores y se mide la fuerza hasta que las ruedas patinan:

$$T_{total} = F_{medida} \cdot R_{rueda}$$

Ventajas: mide fuerza, no un proxy. Cero cadena de conversión, cero K, cero I₀, cero rendimiento de reductora. No le afecta la modulación, ni la temperatura del bobinado, ni la dispersión entre motores.

Desventajas: es un ensayo estático, no captura comportamiento dinámico ni trepado con impulso. Requiere anclaje rígido y alineado con el eje de avance.

**Recomendación: tiro en barra como método primario y corriente como canal redundante, medidos en simultáneo.** Si coinciden dentro del 15%, se obtiene una validación cruzada que ningún ensayo individual da. Además el tiro en barra calibra el método por corriente en condiciones reales de tracción, no en banco bloqueado.

En rampa, con el anclaje abajo: $T_{total} = (F_{medida} + m\,g\,\sin\theta)\cdot R_{rueda}$.

**El criterio del 15% vale en piso duro, no en arena** (aclaración del 27-sep). La balanza mide la
fuerza que sobra después de vencer la resistencia de compactación; la corriente mide el torque total
que entregan las ruedas. En piso duro la diferencia es la resistencia a la rodadura, chica. En arena
la diferencia **es** la resistencia de compactación, y es un dato, no un error:

$$F_{compactación} \approx \frac{T_{corriente}}{R} - F_{barra} - m\,g\,\sin\theta$$

---

## Instrumento externo: de corrección obligatoria a mejora opcional

> **Cambio de estado (16-sep-2026).** El instrumento externo nació como corrección obligatoria, para
> salvar el Ensayo D de una contaminación que se creía existente: se pensaba que el sensor de a bordo
> medía el consumo total de la PDB y que los servos ensuciaban la medición. **Eso quedó descartado:**
> el TMCS1126 mide solo la rama de tracción y el Ensayo D es válido con el sensor de a bordo. Ver
> [90-archivo/analisis-sensado-superado.md](../../90-archivo/analisis-sensado-superado.md).
>
> El instrumento externo **pasa a ser una mejora de calidad de ensayo**, no una corrección. Las
> razones que lo justifican por sí mismas, abajo, siguen todas en pie.
>
> **Decisión (27-sep-2026): no se construye por ahora.** Se adoptó la alternativa barata (ADS1115 a
> bordo). Si el D0 muestra muestras
> perdidas o degradación del lazo de control, se retoma esta sección.

### 3.3 Por qué el instrumento externo es buena idea más allá de la limitación

No es un parche. Separar la instrumentación del control es buena práctica y tiene ventajas propias:

- **Aísla el muestreo del lazo de control.** El ESP32 principal está ocupado con cuatro canales de conteo de encoder, la modulación por ancho de pulso y el lazo de velocidad. Meterle además el muestreo promediado del ADS1115 compite por el mismo bus I2C y por tiempo de CPU, justo en el momento del ensayo.
- **Es reutilizable.** El mismo instrumento sirve después para caracterizar la PDB del rover real, para medir consumo de servos por separado, o para cualquier rama que se quiera instrumentar. Es equipo de banco, no parte del rover.
- **Se puede intercalar donde haga falta** sin tocar la placa: basta con abrir el mazo con conectores XT en el punto de interés.
- **No compromete la placa del modelo**, que ya está fabricada y soldada, y cuyos puntos de verificación de banco todavía no se terminaron.

### 3.4 Requisitos del instrumento externo

| Ítem | Especificación | Nota |
|---|---|---|
| Sensor | Hall aislado (TMCS1126 o ACS758-50B) | el ACS758 no satura en bloqueo, el TMCS sí |
| Conversor | ADS1115, 16 bits, I2C | promediado por configuración interna |
| Microcontrolador | RP2040 (Pico) o segundo ESP32 | el Pico alcanza y sobra, y sale menos |
| Registro | tarjeta SD o USB serie a la notebook | USB es más simple para ensayos de banco |
| Conectores | XT30 o XT60 en línea | prohibido DuPont, misma regla que el resto del proyecto |
| Frecuencia de muestreo | 100 a 500 muestras por segundo | suficiente: la constante mecánica es de decenas de ms |
| Sincronización con encoders | **línea digital compartida de arranque** | ver abajo |

**La sincronización es el único punto no trivial.** El Ensayo D identifica el torque umbral como el torque en el instante en que el deslizamiento supera el 20%, o sea que hay que correlacionar la corriente (instrumento externo) con las cuentas de encoder (ESP32 principal). Si los dos registros tienen relojes independientes, esa correlación no se puede hacer con precisión.

Solución mínima: una línea digital común entre los dos microcontroladores que marque el arranque del ensayo. Ambos ponen su marca de tiempo a cero en ese flanco y después se alinean los dos archivos por tiempo transcurrido. Con eventos de decenas de milisegundos y muestreo de 100 por segundo, la deriva de reloj entre dos cristales en un ensayo de treinta segundos es despreciable.

### La alternativa barata

Si lo único que preocupa es la contención de recursos en el ESP32, hay una salida de 3 USD en lugar
de 15 a 20: **mantener el sensor de a bordo y subir solo el conversor a ADS1115**, aceptando que el
muestreo comparta CPU y bus I2C con el lazo de control.

Para un ensayo de treinta segundos a 100 muestras por segundo probablemente alcance. Conviene
medirlo —registrar y ver si se pierden muestras o si el lazo se degrada— antes de gastar en el
instrumento externo completo.

| Opción | Costo | Qué resuelve | Qué no resuelve |
|---|---|---|---|
| Sensor de a bordo + ADC del ESP32 | 0 | Nada nuevo | No linealidad del ADC, contención de CPU |
| Sensor de a bordo + ADS1115 | 3 USD | La no linealidad del conversor | La contención de CPU y de bus I2C |
| Instrumento externo completo | 15 a 20 USD | Contención, reutilización, no tocar la placa | Agrega el problema de sincronización |

---

## Riesgos de medición

- **El sensor satura en bloqueo** (22 A contra ±15,5 A de rango lineal). No sirve como protección
  por sobrecorriente. Son dos funciones distintas y el sensor solo cubre una.
- **El ensayo de arena necesita repetibilidad del terreno.** El estado de compactación de la arena
  varía más entre corridas que cualquier error de instrumentación: rastrillar y nivelar con el mismo
  procedimiento antes de cada corrida importa más que la precisión del sensor.
- **Si el instrumento externo se hace con un segundo microcontrolador**, la sincronización con los
  encoders es el único punto que puede arruinar el ensayo. Resolverlo con la línea digital compartida
  antes de la primera corrida, no después.

Los riesgos de escala están en
[10-metodologia-similitud.md](../10-metodologia-similitud.md). El orden en que se usan estos
instrumentos está en [plan-de-ensayos.md](plan-de-ensayos.md).
