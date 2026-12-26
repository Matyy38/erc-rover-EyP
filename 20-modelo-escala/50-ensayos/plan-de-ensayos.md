---
titulo: Plan de ensayos del modelo a escala
estado: vigente
fecha: 2026-12-26
fuente: plan de ensayos rev. 3.0 (11-dic-2026), más lo aprendido en las corridas de arena del 26-dic-2026
---

# Plan de ensayos (rev. 3.0)

**Objetivo:** saber cuánto torque tiene que dar cada motor del rover real para subir 30° sostenidos y
moverse en arena. Se mide en el modelo y se pasa al rover real con λ = 0,5:

$$T_{real} = 8\cdot T_{duro} + 4\cdot(T_{arena} - T_{duro})$$

**Versión para imprimir, con planillas de registro:**
[Ensayos_Traccion_Modelo_ERC_rev3.pdf](../../pdf/Ensayos_Traccion_Modelo_ERC_rev3.pdf).
Si el PDF y este archivo no coinciden, **manda este archivo**. Reemplaza al
[plan rev. 2.0](../../90-archivo/plan-de-ensayos-rev2.md).

| Qué buscás | Dónde |
|---|---|
| Escala, masa objetivo, lastre y corrientes esperadas | [10-metodologia-similitud.md](../10-metodologia-similitud.md) |
| Instrumentos y cadena de medición | [instrumentacion.md](instrumentacion.md) |
| Lo que ya se midió | [resultados-ensayos.md](resultados-ensayos.md) |

---

## Secuencia

| # | Ensayo | Qué entrega | Qué hace falta | Depende de | Estado al 26-dic |
|---|---|---|---|---|---|
| 0 | Preparación y seguridad | Rover seguro para energizar | firmware de ensayo | – | parcial |
| 1 | **Ensayo 0: ángulo de deslizamiento** | μ real; fija el ángulo del Ensayo D | tabla como rampa, ruedas trabadas | 0 | sin correr |
| 2 | Ensayo CM: carga por eje y centro de masa | Dónde va el lastre y qué ruedas patinan primero | balanza de baño, tacos | – | sin correr |
| 3 | Ensayo C: encoders y radio efectivo | Cuentas confiables y R con carga | cinta métrica | 0 | sin correr |
| 4 | **Ensayo A: constante del motor** | K, I₀ y R de cada motor | fuente de banco, brazo, balanza de cocina, multímetro | – | sin correr |
| 5 | Ensayo A': corrección por ciclo de trabajo | Comprueba I_motor = I_TMCS / D | multímetro en serie | 4 | sin correr |
| 6 | Ensayo B (opcional) | K por un segundo camino | fuente, multímetro | 4 | sin correr |
| 7 | D0: ensayo de método | Procedimiento depurado. **No se extrapola** | anclaje, balanza de gancho | 1, 3, 4, 5 | sin correr |
| 8 | **D: ensayo definitivo** | Torque del rover real | lastre, rampa, superficies | 7 | sin correr |

Las tres corridas en arena de diciembre son preliminares y no reemplazan a ninguno.

**Qué dejó de hacer falta respecto de la rev. 2.0:**

- La calibración formal del TMCS: el 10-dic dio ~20 mA de diferencia contra el tester, que alcanza.
- El ACS712 en la pata de un motor: el Ensayo A' se hace con el multímetro en serie. Se sacrifica la
  comparación continua en marcha; se gana no depender de un sensor que hay que reponer.
- Reimprimir ruedas: las de 150 mm son las correctas.

**Seguridad en todos los ensayos.** Una persona con la mano en la seta. Nadie con las manos cerca de
las ruedas al energizar. Corridas de pocos segundos con pausa: desde ~25° cada motor pasa su límite
térmico continuo. Batería en reposo ≥ 12,6 V al empezar cada serie.

## Firmware

**Se usa `Rover_Ensayos_Lazo`, con el lazo apagado** (así arranca). `Rover_Ensayos` queda de respaldo.
Las diferencias entre los dos están en el [README de firmware](../40-firmware/README.md).

> **Cuidado: con `Rover_Ensayos_Lazo` la rampa lenta no frena sola.** Cuando patinan todas las ruedas
> solo pone la marca 2 y sigue subiendo hasta el objetivo. Una persona tiene que apretar **PARAR**; si
> no, las ruedas siguen patinando o los motores quedan trabados con corriente alta. **El PDF para
> imprimir dice que frena sola: eso vale solo para `Rover_Ensayos`.**

**El lazo de velocidad va apagado en los ensayos de torque.** Con lazo, cada rueda tiene su propio D y
la cuenta I_motor = I_TMCS / D deja de ser exacta, porque necesita el mismo D en las cuatro. En el CSV,
usar solo las filas con `estado_Imotor` = `D_IGUAL`.

El sketch registra una fila cada 40 ms en RAM, hasta 60 s, y se baja por WiFi. **La RAM se borra al
apagar.** Con el lazo apagado, la rampa lenta sube el duty ~2 % por segundo hasta el objetivo que se
escribe en la página, marca 1 cuando patina la primera rueda (más de 5 rpm) y marca 2 cuando patinan
todas. Para el tiro en barra, solo con el rover anclado.

---

## Fase 0 — preparación y seguridad

Si algo de esta lista falla, no se corre:

- Seta probada: corta los drivers (V7).
- Fusibles F3..F6 y general colocados. Falta asentar el tipo (V14) y el valor del general: ver
  [BOM](../30-pcb/bom.md).
- Al encender, el motor 4 no se mueve (V1).
- **Prisioneros de los cuatro piñones ajustados y marcados con pintura.** En arena el motor 4 giró en
  falso.
- Batería en reposo ≥ 12,6 V, y **caída de tensión entre batería y placa revisada con carga**.
- Brazo trabado y lastre firme.
- Encoders, MPU y ADS1115 en OK en el monitor serie; signo de cada encoder verificado.
- Tara hecha con los motores parados y, en rampa, con el rover ya en el ángulo.
- CERO INCLINACIÓN con el rover en plano, y **MPU contrastado contra un inclinómetro**: en arena marcó
  24,7° en una pendiente medida de 40°, sin causa confirmada
  ([resultados-ensayos.md](resultados-ensayos.md) §1.4).

Pendientes de la placa que no frenan los ensayos pero ensucian la medición: desacople local en cada
BTS7960 ([drivers-bts7960](../20-electronica/drivers-bts7960.md)) y 3 × 100 nF en cada motor.

## Ensayo 0 — ángulo de deslizamiento, primero y gratis

Cierra el conflicto 2 de
[03-conflictos-abiertos.md](../../00-contexto/03-conflictos-abiertos.md): μ = 0,4 contra 30°.

$$\mu = \tan\theta_{deslizamiento}$$

μ no escala: vale tal cual para el rover real si rueda y superficie son del mismo material.

1. Trabar las cuatro ruedas contra la horquilla con precintos (el motor en cortocircuito solo frena en
   movimiento). Servos rectos.
2. CERO ENCODERS y empezar el registro.
3. Subir la tabla a ~1° por segundo y anotar el ángulo al empezar a resbalar, con inclinómetro y MPU.
4. Cinco repeticiones trompa arriba y cinco cola arriba, a 10,0 y a 12,5 kg.

**Pasa si** las cinco repeticiones quedan dentro de ±1,5°. Si un encoder contó, la rueda giró y la
corrida no vale. ±1° de error da ±4 a 6 % en μ.

**Lectura:** por debajo de 21,8° el μ es peor que el declarado; entre 21,8° y 30° el rover no sube 30°
con ningún motor; desde 30° la pendiente es posible. **Fija el ángulo del Ensayo D:** unos 5° menos que
el de deslizamiento (criterio empírico).

Sobre madera sirve para el método y para la rampa, no para el μ de la competencia.

## Ensayo CM — carga por eje y altura del centro de masa

1. Ruedas delanteras sobre la balanza, traseras sobre tacos de la misma altura: anotar W_del.
2. Masa total W y distancia entre ejes L. El centro de masa queda a b = L · W_del / W del eje trasero.
3. Levantar el eje trasero una altura H de 10 a 15 cm y anotar W_del2. Con sen α = H / L y r = 75 mm:

$$h_{CM} = r + \frac{L\,(W_{del2} - W_{del})}{W\,\tan\alpha}$$

Repetir con el brazo y con cada configuración de lastre. **Pasa si** dos mediciones con H distinta
difieren menos de 1 cm. Cuidado con ruedas que giran al levantar.

## Ensayo C — encoders y radio efectivo

- **Cuentas:** 10 vueltas a mano = 57 600 ±20 en los cuatro canales, y repetir con el motor girando
  con carga. Si aparecen cuentas de más: primero el filtro del PCNT, después pull-ups de 2,2 k.
  **No usar 10 nF** ([encoders-pcnt.md](../20-electronica/encoders-pcnt.md)).
- **Radio efectivo:** 3 m en línea recta al 30 %, con la masa de ensayo. R = d / (2π · vueltas). Tres
  corridas dentro de ±1 %. **Hace falta sí o sí con las ruedas nuevas**, que se deforman bastante.
- **Desvío:** con el rover levantado y el mismo duty en las cuatro, anotar las rpm.

## Ensayo A — constante del motor, fuera de la PDB

Es el que más incertidumbre saca: hoy K = 0,592 N·m/A sale de la hoja, con ±20 %.

El motor se alimenta **directo de la fuente de banco**, porque hace falta continua pura: así la
corriente del multímetro es exactamente la del motor. Eje trabado con un brazo de ~100 mm apoyado en
una balanza de cocina.

1. Brazo horizontal; tarar la balanza con el brazo apoyado y el motor sin tensión.
2. Pulsos de 3 s como máximo a 1, 2, 4, 6 y 8 V, con 60 s de pausa. Anotar corriente y gramos.
3. Repetir en el otro sentido y en los cuatro motores.

$$\tau = K\,(I - I_0) \qquad \tau = \frac{gramos}{1000}\cdot 9{,}81\cdot d$$

| Tensión | Corriente esperada | Torque esperado | Balanza, brazo de 100 mm | Calor en el motor |
|---|---|---|---|---|
| 1 V | 0,46 A | 0,15 N·m | 156 g | 0,5 W |
| 2 V | 0,92 A | 0,43 N·m | 433 g | 1,8 W |
| 4 V | 1,83 A | 0,97 N·m | 987 g | 7,3 W |
| 6 V | 2,75 A | 1,51 N·m | 1540 g | 16,5 W |
| 8 V | 3,67 A | 2,05 N·m | 2094 g | 29,4 W |

**Pasa si** los puntos quedan alineados (R² > 0,99), K = 0,592 N·m/A ±20 %, I₀ entre 0,2 y 0,5 A,
R = 2,18 Ω ±20 %, y K entre motores difiere menos del 15 %. Un motor caliente corre K y R: respetar
las pausas.

## Ensayo A' — corrección por ciclo de trabajo

Con PWM, el TMCS mide corriente de batería, D · I_motor. Este ensayo comprueba que dividir por D da
la del motor.

Motor bloqueado, conectado a su driver y con la batería. Selector RUEDAS en esa sola rueda y
multímetro en serie con el motor. A 10, 20, 30 y 40 % durante 3 s, anotar multímetro, I de la página
y D.

**Pasa si** I_TMCS / D coincide con el multímetro dentro del 5 %. Si falla, el torque por corriente
queda solo para piso duro con la balanza como referencia, y se revisa antes de ir a arena.

## Ensayo B (opcional) — fuerza contraelectromotriz

Motor libre a 6, 9 y 12 V; E = V − I·R con **la R medida en el Ensayo A**, no la de hoja. Un
rendimiento despejado entre 0,55 y 0,70 da la K por buena.

## D0 — ensayo de método en piso duro

El rover, en plano, tira de una soga atada a un anclaje a través de la balanza de gancho. La rampa
lenta sube el PWM hasta que patina.

1. Soga paralela al piso y alineada con el rover. Rumbo 0, tara, CERO ENCODERS.
2. Filmar juntas la balanza y la página.
3. RAMPA LENTA, con el lazo apagado. Cuando patinan las cuatro ruedas, apretar PARAR: no frena sola.
   Después parar el registro y bajar el CSV.
4. Tres corridas por masa (10,0 y 12,5 kg).

**Torque umbral (definición propuesta, a confirmar con Mecánica):** se informan dos puntos, cuando
patina la primera rueda (marca 1) y cuando patinan todas (marca 2).

- Por balanza: T = F · R_efectivo (total de las cuatro).
- Por corriente: T = 4 · K · (I_TMCS / D − I₀).

**Pasa si** los dos métodos coinciden dentro del 15 %, la dispersión de tres corridas es menor al 10 %
y no hay reinicios ni filas perdidas en el CSV.

Fuerza máxima esperada con el rover en plano (F = μ·m·g):

| Masa | μ = 0,4 | μ = 0,6 | μ = 0,8 | Corriente por motor con μ = 0,8 |
|---|---|---|---|---|
| 10,0 kg | 39 N | 59 N | 78 N | 2,7 A |
| 12,5 kg | 49 N | 74 N | 98 N | 3,3 A |

Balanza de gancho de 20 kg o más, si puede con retención del máximo.

## Ensayo D definitivo

Igual que el D0, en piso duro y en arena, en plano y en rampa al ángulo θ_D, a 10,0 y 12,5 kg:
2 superficies × 2 ángulos × 2 masas × 3 corridas = **24 corridas**. Duro y arena el mismo día y con la
misma batería.

- En rampa, anclaje abajo: T = (F + m·g·sen θ) · R_efectivo.
- **Arena:** lecho de al menos tres largos del modelo y ~10 cm de profundidad (criterio empírico),
  rastrillado y nivelado igual antes de cada corrida. Eso importa más que la precisión del sensor.
- En arena, barra y corriente **no** tienen que coincidir: la diferencia es la resistencia de
  compactación ([instrumentacion.md](instrumentacion.md)).
- Piedra partida, aparte y solo cualitativa: las piedras no se achican con la escala.

**Condiciones previas:** masa objetivo alcanzada con lastre, radio efectivo medido, y Ensayos 0, CM,
C, A, A' y D0 aprobados.

---

## Si el rover se desvía al avanzar

| Paso | Qué hacer | Qué se sacrifica |
|---|---|---|
| 1. Diagnosticar | Rover levantado, mismo duty (40 %), comparar rpm en la página | nada |
| 2. Alinear | Rumbo 0, hilo a lo largo del chasis, botones ±1° por rueda | nada |
| 3. Guiar | En rampa, un listón lateral. En tiro, la soga ya lo mantiene derecho | algo de rozamiento con el listón |
| 4. Solo si las rpm difieren más de 5 % | Factor fijo por rueda, medido en el aire | un error chico en I_TMCS / D |

No usar el lazo de velocidad para esto durante los ensayos de torque.

## Qué falta de Mecánica

La lista única está en
[03-conflictos-abiertos.md](../../00-contexto/03-conflictos-abiertos.md) §4. Para el plan pesan sobre
todo la definición de torque umbral, una superficie más parecida al terreno que la madera y el ancho
de la rueda real. También hace falta coordinar el lecho de arena para el Ensayo D.

## Próximos pasos

1. Arreglar lo que apareció en arena: piñón del motor 4 y caída de tensión
   ([resultados-ensayos.md](resultados-ensayos.md) §1.6).
2. **Ensayo A** en los cuatro motores.
3. **Ensayo 0**, Ensayo CM y Ensayo C, ya con 10,0 kg.
4. Ensayo A' y D0.
5. Ensayo D.

El orden completo del subsistema está en el
[contexto maestro](../../00-contexto/00-contexto-maestro.md) §7.
