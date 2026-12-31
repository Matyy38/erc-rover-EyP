---
titulo: Presupuesto de corriente de la PDB — rover real
estado: vigente
fecha: 2026-12-30
fuente: metodologia-modelo-escala-y-presupuesto-pdb.md §1; respuestas de Mecánica del 11-dic-2026 (30° sostenidos, 40 a 50 kg, rueda de 0,30 m)
---

# Del torque medido al presupuesto de corriente de la PDB

El modelo a escala entrega **torque**, no corriente. La corriente de la PDB se calcula después, con
la hoja de datos del motor grande que se termine eligiendo. El modelo aporta el dato de entrada
(torque real por rueda) y el perfil de uso, que hoy están estimados a ojo.

**Número vigente para tracción continua: 357 a 446 W eléctricos, 14,9 a 18,6 A en 24 V** (30°
sostenidos a 1 m/s, 40 a 50 kg, piso duro). La cuenta está en §5.

---

## 1. La cadena completa

El torque es la única magnitud de la cadena que escala con una ley limpia. La corriente depende de la
constante de torque, la tensión de bus y el rendimiento de la reductora del motor real, que no tienen
ninguna relación con los del motor chico.

| Paso | De dónde sale | Resultado |
|---|---|---|
| 1 | Ensayo D en piso duro y arena | T_duro y T_arena del modelo |
| 2 | Reconstrucción con dos factores: 8 para el peso y 4 a 6,3 para la arena ([metodología](../../20-modelo-escala/10-metodologia-similitud.md) §11) | torque por rueda del rover real (N·m) |
| 3 | T × ω_real (6,667 rad/s) | potencia mecánica por rueda (W) |
| 4 | Hoja de datos del motor elegido | corriente por motor (A) |
| 5 | Suma + ciclo de trabajo | presupuesto de corriente de la PDB |

Los pasos 1 y 2 son los que el modelo resuelve. Los pasos 3 a 5 son cálculo de escritorio una vez
elegido el motor.

## 2. Del torque a la corriente

No hace falta conocer la constante de torque del motor grande. Para cualquier motor de continua con
curva torque-velocidad lineal, la corriente sale de tres datos de catálogo:

$$I_{motor} = I_0 + (I_{stall} - I_0)\cdot\frac{\tau}{\tau_{stall}}$$

Es la expresión del anexo del protocolo, usada al revés. Cada escenario de torque que devuelva el
modelo se convierte en corriente sin supuestos adicionales.

## 3. Corriente de motor contra corriente de bus

Con puente completo y modulación por ancho de pulso, la corriente que ve la PDB es aproximadamente el
ciclo de trabajo por la corriente del motor:

$$I_{bus} \approx D \cdot I_{motor}$$

Consecuencia poco intuitiva: **el pico de corriente de la PDB no ocurre trepando el obstáculo.**
Trepar exige mucho torque (mucha corriente de motor) pero a velocidad baja, o sea ciclo de trabajo
bajo, o sea poca corriente de bus. El peor caso de bus es rueda trabada con el lazo pidiendo
velocidad alta, que es condición de falla y la acota el límite de corriente del driver, no el
terreno.

En cambio, **el cableado entre driver y motor sí ve la corriente plena del motor**, sin el factor D.
Son dos dimensionamientos distintos sobre la misma rama. Ver
[cableado-y-protecciones.md](cableado-y-protecciones.md).

## 4. Escenarios a presupuestar

| Escenario | Torque por rueda (N·m) | D aprox. | Duración | Qué dimensiona |
|---|---|---|---|---|
| Plano, crucero | 1,5 a 2 (rodadura) | 0,9 a 1,0 | continuo | autonomía de batería |
| 30° sostenidos, piso duro | 7,4 a 9,2 de promedio; 10 a 12,6 en las traseras | 0,9 a 1,0 | continuo | corriente continua de PDB, fusibles, secciones, térmica del motor |
| Trepado de obstáculo | 11 a 14 | 0,2 a 0,4 | segundos | corriente eficaz, térmica del driver |
| Rueda trabada | torque de bloqueo del motor | según lazo | ms a s | límite del driver, TVS, capacitores locales |

Las filas 1 a 3 son las que el modelo convierte de estimadas a medidas. En arena hay un primer dato
preliminar, que es un piso y no un valor de diseño:
[resultados-ensayos.md](../../20-modelo-escala/50-ensayos/resultados-ensayos.md).

## 5. Tracción continua: la pendiente pide, el suelo limita

**Lo que pide la pendiente** (promedio por rueda, sin rodadura ni hundimiento):

$$\tau = \frac{M\,g}{4}\,\sin\theta \cdot R$$

**Lo que el suelo deja transmitir:**

$$\tau_{max} = \frac{M\,g}{4}\,\cos\theta \cdot \mu \cdot R$$

Las dos se igualan en θ = arctan(μ). Más allá de ese ángulo el rover patina con cualquier motor. Si
el modelo predice un torque mayor a ese techo, no hacen falta motores más grandes: la restricción es
el suelo.

A 1 m/s (6,667 rad/s), con rendimiento de tren motriz 0,55 y bus de 24 V:

| Caso | Masa | Torque promedio por rueda | Potencia mecánica | Potencia eléctrica | Corriente de bus |
|---|---|---|---|---|---|
| 30° sostenidos, con μ ≥ 0,577 | 40 kg | 7,4 N·m | 196 W | **357 W** | **14,9 A** |
| 30° sostenidos, con μ ≥ 0,577 | 50 kg | 9,2 N·m | 245 W | **446 W** | **18,6 A** |
| Si μ fuera 0,4: máximo 21,8° | 40 kg | 5,5 N·m | 146 W | 265 W | 11,0 A |
| Si μ fuera 0,4: máximo 21,8° | 50 kg | 6,8 N·m | 182 W | 331 W | 13,8 A |

**Verificación por segundo método:** la potencia mecánica también es M·g·sen θ·v. Con 40 kg, 30° y
1 m/s da 40 · 9,81 · 0,5 · 1 = 196 W, igual que 4 · 7,36 · 6,667.

Se dimensiona con el caso de 30° y 50 kg. Se sacrifica algo de peso y costo en cable y batería si
después μ no alcanza; la alternativa es quedarse corto en el requisito que Mecánica confirmó.

**Supuestos que mueven el número:**

- **Velocidad en pendiente.** Nadie pidió 1 m/s subiendo 30°. Si alcanza con 0,5 m/s, potencia y
  corriente de bus bajan a la mitad; la corriente de motor no baja.
- **Rendimiento 0,55.** Es supuesto. Sale de la hoja de datos del motor que se elija.
- **Arena.** No está incluida. Con el dato preliminar (7 a 10 N·m a ~25° y 40 kg) serían 14 a 20 A,
  y es un piso.
- **Reparto entre motores.** El promedio por motor es 3,7 a 4,6 A de bus. Una trasera a 30° puede
  llevar ~1,37 veces eso: hasta ~6,4 A.

**Números anteriores, superados:**

| Valor | De dónde salía | Por qué cambió |
|---|---|---|
| 480 W | Hoja 2: torque de obstáculo (11 N·m) por velocidad máxima | Esas dos condiciones no ocurren juntas: el obstáculo se trepa despacio |
| 247 W, 10,3 A | Techo de tracción calculado a 30° con μ = 0,4 y 40 kg | A 30° con μ = 0,4 el rover ya patina. Y desde el 11-dic los 30° son un requisito sostenido |

Que el valor nuevo quede cerca de los 480 W es coincidencia: son otra condición y otra cuenta. El
choque entre los 11–17 N·m pedidos y el techo de tracción es el conflicto 3 de
[00-contexto/03-conflictos-abiertos.md](../../00-contexto/03-conflictos-abiertos.md).

## 6. Lo que el modelo no dice

Regla práctica: **si la magnitud tiene unidades eléctricas o térmicas, el modelo no la dice.**

- Rendimiento del tren motriz real: no escala, sale del fabricante.
- Comportamiento térmico del motor grande: la constante térmica depende de la masa del bobinado y del
  montaje, que no escalan.
- Corriente de arranque, ondulación de conmutación, compatibilidad electromagnética.
- Cargas de rodamiento del cubo full-scale.

## 7. Lo que falta para cerrar la batería

El presupuesto de arriba es solo tracción. Falta el de los cuatro NEMA 23 de dirección, cuyo driver está
en evaluación en [electronica-direccion.md](electronica-direccion.md), y el consumo de brazo, cómputo, comunicaciones y
ciencia. Sin eso no se cierra ni la batería ni el PDB. Sin apuro: depende de otros subsistemas.
