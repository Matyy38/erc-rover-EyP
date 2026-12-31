---
titulo: Requisitos de motor de tracción — rover real
estado: en revision
fecha: 2026-12-30
fuente: requisitos-motor-rover-real.md (cálculos manuales del equipo de mecánica, 2 hojas, + informe mecánico jul-2026); respuestas de Mecánica del 11-dic-2026
---

# Requisitos de motor de tracción — rover real

## TL;DR

Por rueda, **a la salida de la caja reductora**, con rueda de 0,30 m y bus de 24 V:

| Requisito | Valor | Estado |
|---|---|---|
| Torque continuo, 30° sostenidos en piso duro | 7,4 N·m (40 kg) a 9,2 N·m (50 kg) de promedio; 10 a 12,6 N·m en las traseras si se reparte según la carga | calculado; exige μ ≥ 0,577 |
| Torque de obstáculo | 11–17 N·m nominal, ≥ 18 N·m máximo | hoja 2 de Mecánica, **a rehacer** con R = 0,15 m y 40 a 50 kg |
| Velocidad | ≥ 63,7 rpm (1 m/s) | calculado |
| Potencia eléctrica por motor, subiendo 30° a 1 m/s | 89 a 111 W de promedio | calculado, rendimiento 0,55 supuesto |

**La arena suma torque a esto** y todavía no tiene un número de diseño. Las corridas preliminares
(~25°, 40 kg) dieron un piso de 7 a 10 N·m de promedio por rueda:
[resultados-ensayos.md](../../20-modelo-escala/50-ensayos/resultados-ensayos.md). No comprar motores
con estos números antes del Ensayo D.

## Parámetros del rover final

| Parámetro | Valor |
|---|---|
| Tracción | Swerve de 4 ruedas. Por rueda: un NEMA 23 para la dirección y un motor de tracción a definir (el que especifica este documento). El driver de dirección está en [electronica-direccion.md](../20-potencia/electronica-direccion.md) |
| Masa | 40 a 50 kg (estimada por Mecánica, 11-dic) |
| Chasis | 0,8 × 0,4 m |
| Diámetro de rueda | **0,30 m** (cerrado por Mecánica, 11-dic) |
| Pendiente máxima | **30° sostenidos** (Mecánica, 11-dic), **en conflicto** con μ |
| μ | 0,4 declarado, pendiente de medición |
| Velocidad de rueda | 63,7 rpm (1 m/s) con R = 0,15 m |
| Bus | 24 V DC |
| Presupuesto por motor | < 100 USD |

6WD y rocker-bogie descartados definitivamente.

## Torque continuo: 30° sostenidos

Torque promedio por rueda para sostener el peso en la pendiente, sin rodadura ni hundimiento:

$$\tau = \frac{M\,g\,\sin\theta\,R}{4}$$

| Masa | Promedio por rueda | Ruedas traseras (× 1,37) |
|---|---|---|
| 40 kg | 7,4 N·m | 10,1 N·m |
| 45 kg | 8,3 N·m | 11,3 N·m |
| 50 kg | 9,2 N·m | 12,6 N·m |

El 1,37 sale del reparto de carga del modelo a 30°
([10-metodologia-similitud.md](../../20-modelo-escala/10-metodologia-similitud.md) §6). Vale para el
rover real solo si guarda la misma proporción entre altura del centro de masa y distancia entre ejes,
que está sin diseñar.

Consecuencia para elegir el motor: **el torque nominal continuo pasa a ser un requisito tan exigente
como el pico.** Un motor que da 11 N·m solo por segundos no sirve para esta pendiente.

## Requisitos de Mecánica (hoja 2, sin rehacer)

| Magnitud | Requisito | Origen |
|---|---|---|
| Velocidad angular nominal | ≥ 68,21 RPM | 1 m/s con D = 0,28 m. Con 0,30 m son 63,7 |
| Torque nominal | ≥ 11–17 N·m | trepado de obstáculo, con R = 0,14 m |
| Torque máximo | ≥ 18 N·m | margen sobre nominal |
| Potencia mecánica | 78,57 W | T·ω con T = 11 N·m |
| Potencia eléctrica | 83–120 W | según η asumido (0,95 a 0,65) |

Son valores **por rueda**, en el eje de salida. Ningún motor DC o BLDC de catálogo entrega 11 N·m
directo: se compra motorreductor o motor + reductora (relación típica 1/50 a 1/100).

## Cálculos de respaldo (hoja 1 de mecánica, con R = 0,175 m)

- Tracción máxima disponible: F = μ·M·g = 0,4 · 40 kg · 9,81 m/s² = 156,96 N (repartida en 4 ruedas).
- Torque de deslizamiento en plano: 6,867 N·m por rueda con R = 0,175 m; con R = 0,15 m son
  5,89 N·m. **No es requisito**: es el techo útil en plano, más torque que eso solo hace patinar la
  rueda.
- Torque para trepar obstáculo: ~11,4 N·m (calculado sin bielas ni suspensión, probablemente algo
  menor en la práctica).
- ω máxima: 5,7 rad/s para 1 m/s con R = 0,175 m; con R = 0,15 m son 6,67 rad/s.

## Conflicto de torque μ / pendiente

No deslizar en pendiente exige μ ≥ tan(θ). Para 30° hace falta μ ≥ 0,577, pero el informe declara
μ = 0,4, que topea la pendiente trepable en arctan(0,4) ≈ 21,8°. Es un conflicto estructural, no un
error de cuenta: **más torque de motor no lo resuelve**.

Los requisitos de torque continuo de arriba **valen solo si el μ real alcanza**. Con μ = 0,4 el
máximo aprovechable es 5,5 a 6,8 N·m por rueda. El tratamiento completo, con las preguntas para
Mecánica y el ensayo que lo cierra, está en
[00-contexto/03-conflictos-abiertos.md](../../00-contexto/03-conflictos-abiertos.md).

## Implicancias eléctricas

Subir 30° a 1 m/s pide **357 a 446 W eléctricos en total (14,9 a 18,6 A en 24 V)**. La cuenta, los
supuestos y los números anteriores (480 W y 247 W) están en
[20-potencia/presupuesto-corriente.md](../20-potencia/presupuesto-corriente.md) §5.

El resto de las implicancias eléctricas (corriente nominal y picos a 24 V, dato que define el driver,
calibres y fusibles) está en
[20-potencia/cableado-y-protecciones.md](../20-potencia/cableado-y-protecciones.md).

## Estado de candidatos

Ningún candidato vigente. El estado por motor evaluado, el criterio de reducción y el criterio de
búsqueda del reemplazo están en [candidatos-motores.md](candidatos-motores.md).

## Próximos pasos

1. Que Mecánica rehaga la hoja de torque con R = 0,15 m y 40 a 50 kg, y diga qué velocidad pide en
   pendiente ([consulta pendiente](../../00-contexto/03-conflictos-abiertos.md), §4).
2. Medir μ (Ensayo 0) y el torque en arena (Ensayo D).
3. Buscar candidato de motor de reemplazo, priorizando proveedores con respuesta comprobada y hoja de
   datos que declare corriente de stall **y torque nominal continuo**.
