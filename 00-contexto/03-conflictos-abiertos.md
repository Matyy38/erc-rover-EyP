---
titulo: Conflictos abiertos con Mecánica
estado: vigente
fecha: 2026-12-30
fuente: 00-contexto-maestro.md §4 + requisitos-motor-rover-real.md (conflicto μ/pendiente); respuestas de Mecánica del 11-dic-2026 (plan de ensayos rev. 3.0)
---

# Conflictos abiertos

Quedan **dos: el 2 (μ contra 30°) y el 3 (torque pedido contra techo de tracción)**. El 1 se cerró el
11-dic-2026. La numeración se mantiene porque otros archivos la citan.

> **Resuelto (16-sep): qué mide el TMCS1126.** Hubo una contradicción entre documentos. Vale
> `pcb-modelo-escala`: el sensor mide **solo la rama de tracción**. La afirmación de
> `metodologia-modelo-escala` §3 de que medía el consumo total de la PDB es incorrecta y queda
> superada. El análisis superado está en
> [90-archivo/analisis-sensado-superado.md](../90-archivo/analisis-sensado-superado.md) y el montaje
> real en
> [sensado-corriente.md](../20-modelo-escala/20-electronica/sensado-corriente.md).

## Respuestas de Mecánica (11-dic-2026)

| Pregunta | Respuesta | Firmeza |
|---|---|---|
| Diámetro de rueda del rover real | 300 mm; la del modelo, 150 mm, misma forma | **cerrado** |
| ¿Los 30° son sostenidos? | Sí, pendiente sostenida | **cerrado** |
| Masa del rover final | 40 a 50 kg | estimada: motores y baterías sin elegir |
| Brazo real | Sin datos. El del modelo pesa ~0,8 kg y está incompleto | abierto |
| Perforador (*drilling*) | Sin diseño. Va atrás, del lado opuesto al brazo | abierto |
| Centro de masa | El del modelo, a 15 cm del piso. El del rover final, sin diseñar | abierto |
| Torque umbral | Sin respuesta. Electrónica propone una definición en el [plan de ensayos](../20-modelo-escala/50-ensayos/plan-de-ensayos.md) | a confirmar |

---

## 1. Diámetro de rueda del rover real — cerrado: 300 mm

Circulaban 0,28 m (hoja 2), 0,30 m (informe jul-2026) y 0,35 m (hoja 1). **Vale 0,30 m.**

- λ = 150 / 300 = **0,5**. Ver [10-metodologia-similitud.md](../20-modelo-escala/10-metodologia-similitud.md).
- Las ruedas de 150 mm del modelo tienen el diámetro correcto. Lo que se ajusta es la masa.
- Las hojas 1 y 2 de Mecánica siguen calculadas con R = 0,175 y 0,14 m: **falta rehacerlas con
  R = 0,15 m** (conflicto 3).

---

## 2. Conflicto μ / pendiente

No deslizar en pendiente exige μ ≥ tan(θ). Para 30° hace falta μ ≥ 0,577; el informe declara μ = 0,4,
que topea la pendiente trepable en arctan(0,4) ≈ 21,8°.

Es estructural, no un error de cuenta: más torque de motor no lo resuelve.

**Desde el 11-dic pesa más que antes:** al ser los 30° sostenidos, ya no se pueden pasar con inercia.
O el μ real llega a 0,577, o el requisito de 30° no se cumple con ningún motor.

Además, 0,577 es el promedio de las cuatro ruedas. En subida las delanteras pierden carga: con el
mismo torque en las cuatro, a 30° necesitarían μ ≈ 0,91 (reparto de carga en
[10-metodologia-similitud.md](../20-modelo-escala/10-metodologia-similitud.md) §6).

**Se cierra empíricamente y gratis:** ensayo de ángulo de deslizamiento con el modelo. Se sube la
rampa hasta que desliza, y μ = tan(θ_deslizamiento). El coeficiente es adimensional: no escala, no
tiene λ, no tiene error de extrapolación. El valor medido en el modelo es directamente el del rover
real, con la condición de que rueda y superficie sean del mismo material. Hoy la única superficie
disponible es una tabla de madera: sirve para el método, no para dar el μ de la competencia.

**Estado: abierto, sin medir.** Las corridas en arena de diciembre no lo cierran: ver
[resultados-ensayos.md](../20-modelo-escala/50-ensayos/resultados-ensayos.md) §1.5. Procedimiento en
[plan-de-ensayos.md](../20-modelo-escala/50-ensayos/plan-de-ensayos.md) (Ensayo 0).

---

## 3. Torque pedido contra techo de tracción

Mecánica pide 11–17 N·m nominales por rueda, para trepar un obstáculo (hoja 2, con R = 0,14 m y 40 kg).

**Cambió la lectura.** Hasta diciembre el continuo parecía menos de la mitad de lo pedido (5,1 N·m),
porque se calculaba con μ = 0,4. Con 30° sostenidos el continuo sube a 7,4–9,2 N·m de promedio por
rueda, y a 10–12,6 N·m en las traseras si el torque se reparte según la carga. Los dos requisitos
ahora se tocan.

Siguen siendo cosas distintas y se dimensionan por separado:

| Requisito | Régimen | Qué define |
|---|---|---|
| 30° sostenidos | continuo, minutos | torque nominal y térmica del motor, corriente continua de la PDB |
| Trepado de obstáculo | segundos, velocidad baja | torque máximo del motor y corriente pico |

El techo no desapareció: ese continuo solo se puede transmitir si el conflicto 2 se resuelve a favor.
Con μ = 0,4 el motor grande sobra, porque la rueda patina antes.

**Se cierra** cuando Mecánica rehaga su hoja con R = 0,15 m y 40 a 50 kg, y con el Ensayo D. El
requisito está en [requisitos-motor.md](../10-rover-final/10-locomocion/requisitos-motor.md) y la
cuenta de corriente en
[presupuesto-corriente.md](../10-rover-final/20-potencia/presupuesto-corriente.md).

---

## 4. Consulta pendiente a Mecánica

Lista única: los demás archivos enlazan acá.

| # | Pregunta | Para qué |
|---|---|---|
| 1 | Rehacer la hoja de torque con R = 0,15 m y 40 a 50 kg, separando pendiente sostenida de obstáculo | Conflicto 3 |
| 2 | ¿Qué velocidad se pide subiendo 30°? Los cálculos suponen 1 m/s | Potencia y corriente: bajan en proporción |
| 3 | ¿El μ = 0,4 está medido o asumido, y para qué terreno? | Conflicto 2 |
| 4 | ¿Hay una superficie más parecida al terreno de la ERC que la madera para el Ensayo 0? | Que el μ medido valga para la competencia |
| 5 | ¿Los 47 y 29 cm son la distancia entre ejes y la trocha del modelo? A escala dan 94 y 58 cm, y el chasis declarado es de 0,8 × 0,4 m | Reparto de carga y vuelco |
| 6 | De las dos ruedas (modelo y real): ancho, material, relleno y espesores de rayos, banda y dientes. La real tiene que ser el doble en todo | Que la deformación y el hundimiento sean comparables ([metodología](../20-modelo-escala/10-metodologia-similitud.md) §10) |
| 7 | Masa y centro de masa del brazo real; masa y posición del perforador | Lastre representativo |
| 8 | Altura del centro de masa y distancia entre ejes del rover real | Torque de las ruedas traseras en 30° |
| 9 | ¿Aceptan la definición de torque umbral propuesta en el plan de ensayos? | Criterio del Ensayo D |
| 10 | NEMA 23 de dirección: modelo o corriente por fase, reducción hasta la rueda, y si entra un imán o un final de carrera en el eje de salida | Driver de dirección: [electronica-direccion.md](../10-rover-final/20-potencia/electronica-direccion.md) |
| 11 | ¿Con qué carga se calculó el ~8 % de deformación de la rueda final, y es sobre el diámetro o el radio? Correr el mismo código con la rueda del modelo a 2,5 y 3,1 kg | Comprobar el código contra una medición (Ensayo R) |
| 12 | ¿Pueden fabricar dos ruedas reales antes que las cuatro? | Ensayos R y F: factor de arena y equivalencia de los dientes |
| 13 | Dos o tres variantes de diente en escala modelo | Ensayo de dientes |

Las preguntas 6 y 11 a 13 van en el
[PDF de masa, rueda y dientes](../pdf/Masa_Rueda_y_Dientes_Modelo_para_Mecanica.pdf) del 30-dic.

Conviene hacer primero el Ensayo 0 y llevar ese número junto con las preguntas 3 y 4.
