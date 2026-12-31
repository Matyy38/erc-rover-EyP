---
titulo: Metodología de similitud y escala del modelo
estado: vigente
fecha: 2026-12-30
fuente: plan de ensayos rev. 3.0 (11-dic-2026) §2 y §3; metodologia-modelo-escala-y-presupuesto-pdb.md §4 y §5; consulta de Mecánica del 30-dic-2026 sobre masa, rueda y dientes
---

# Escala del modelo: λ = 0,5

**La escala está cerrada: rueda del modelo 150 mm, rueda del rover real 300 mm, λ = 0,5.** No se
cambia el diámetro de las ruedas. Lo que se ajusta es la masa: el modelo tiene que pesar la cuarta
parte del rover real, **10,0 a 12,5 kg**, y se llega con lastre.

> La versión anterior (5,5 kg sin pesar, λ = 0,371, reimprimir ruedas) quedó superada:
> [metodologia-similitud-5-5-kg.md](../90-archivo/metodologia-similitud-5-5-kg.md).

---

> **Versión para Mecánica, con dibujos** (30-dic):
> [Masa_Rueda_y_Dientes_Modelo_para_Mecanica.pdf](../pdf/Masa_Rueda_y_Dientes_Modelo_para_Mecanica.pdf). Cubre §0, §1, §10 y §11.

---

## 0. Masa objetivo y lastre

La arena no se achica: el modelo pisa la misma arena que el rover real. Para que la carga sobre el
suelo sea comparable, tiene que apoyar con la misma presión. La presión es peso sobre área, y el área
escala con λ²; entonces la masa también:

$$m_{modelo} = m_{real}\cdot\lambda^2 = \frac{m_{real}}{4}$$

| Rover real | Modelo debería pesar | Presión de contacto con los 8,7 kg de las corridas en arena |
|---|---|---|
| 40 kg | 10,0 kg | 87 % de la correcta |
| 45 kg | 11,25 kg | 77 % |
| 50 kg | 12,5 kg | 70 % |

**Si el modelo pesa de menos, el error es peligroso:** se hunde menos y el ensayo subestima el torque
del rover real. Si pesa de más, el error es conservador.

| Pesada | Masa | Fecha |
|---|---|---|
| Sin brazo | 8,21 kg | 10 y 11-dic-2026 |
| Con brazo | 9,045 kg | 10 y 11-dic-2026 |
| En las corridas de arena, con las ruedas nuevas | 8,7 kg; sin registrar si llevaba el brazo | reportada el 26-dic-2026 |

**Recomendación: ensayar a 10,0 y 12,5 kg** (y a 11,25 kg si alcanza el tiempo) e interpolar cuando
Mecánica cierre la masa. Se sacrifica el doble de corridas; se gana no esperar el diseño final y ver
si la arena responde lineal con la carga.

**La misma masa vale en arena y en piso rígido.** No hace falta una segunda condición más liviana
(5 a 6,25 kg, masa × λ³): el porqué está en §10.

Cómo poner el lastre:

- Brazo puesto y trabado en posición de transporte. Si hay riesgo de golpearlo, se reemplaza por
  0,835 kg en el mismo lugar.
- Lastre cerca del centro de masa y firme (atornillado o precintado). Si el centro de masa queda
  adelantado por el brazo, parte del lastre va atrás, donde iría el perforador.
- Repartido, no todo en un punto: si no, la masa es correcta pero el cabeceo y el vuelco no.

## 1. El número

$$\lambda = \frac{D_{modelo}}{D_{real}} = \frac{150}{300} = 0{,}5$$

| Magnitud | Del modelo al rover real | Comentario |
|---|---|---|
| μ (fricción) | × 1 | No escala, si rueda y superficie son del mismo material |
| Torque en piso duro (término de peso) | × 8 (1/λ³) | Peso (λ²) por radio (λ) |
| Torque extra por hundirse en arena | × f, **entre 4 y 6,3**, sin medir | Depende de si la rueda se aplasta o corta la arena. Ver §11 |
| Fuerza en piso duro | × 4 (1/λ²) | Igual que el peso |
| Deformación de la rueda, en % del diámetro | × 1 | Solo si la rueda real es la del modelo al doble en todo. Ver §10 |
| Velocidad | × 1,41 (1/√λ) | 1 m/s del rover real = 0,71 m/s del modelo = 90 rpm de rueda |
| Corriente, tensión, temperatura | no escalan | Ver §9 |

$$T_{real} = 8\cdot T_{duro} + f\cdot(T_{arena} - T_{duro}), \qquad f \approx 4 \text{ a } 6{,}3$$

> **Corrección (30-dic-2026).** Hasta la rev. 3.0 se usaba f = 4 fijo. Ese valor supone una rueda
> bien flexible; si trabaja más rígida, **subestima el torque del rover real**. Hasta medir f
> (Ensayo F), informar el rango.

La fórmula supone que el modelo pesa lo que corresponde. Si no, hace falta una corrección por masa,
que en arena es solo aproximada: el ejemplo con 8,7 kg está en
[resultados-ensayos.md](50-ensayos/resultados-ensayos.md) §1.3.

## 2. El motor alcanza para los ensayos, no para régimen continuo

Torque para sostenerse en rampa (casi estático, sin rodadura, mismo torque en las cuatro ruedas) y
corriente por motor con K = 0,592 N·m/A e I₀ = 0,2 A, valores de hoja sin medir:

| Masa | 15° | 20° | 25° | 30° | Total a 30° |
|---|---|---|---|---|---|
| 10,0 kg | 0,48 N·m · 1,00 A | 0,63 N·m · 1,26 A | 0,78 N·m · 1,51 A | 0,92 N·m · 1,75 A | 7,0 A |
| 11,25 kg | 0,54 N·m · 1,10 A | 0,71 N·m · 1,40 A | 0,87 N·m · 1,68 A | 1,03 N·m · 1,95 A | 7,8 A |
| 12,5 kg | 0,60 N·m · 1,21 A | 0,79 N·m · 1,53 A | 0,97 N·m · 1,84 A | 1,15 N·m · 2,14 A | 8,6 A |

- **Térmica:** el límite continuo es de 1,1 a 1,65 A (20 a 30 % de la corriente de bloqueo, criterio
  empírico). Desde ~25° se pasa: corridas de pocos segundos, con pausa.
- **Velocidad:** a 12 V y 30° quedan 85 rpm (10,0 kg) o 76 rpm (12,5 kg), por debajo de las 90 rpm
  que equivalen a 1 m/s. No invalida el tiro en barra, que es casi estático.
- **En arena hace falta más:** a la rampa se suma el hundimiento.

## 3. Por qué λ se define por la rueda y no por la masa

La resistencia a la compactación depende del ancho de contacto y del hundimiento, que son
geométricos. Por eso λ sale del cociente de diámetros, y la masa se ajusta para acompañarlo (§0).

λ entra al cubo, así que un error chico pesa mucho:

$$\frac{\Delta T}{T} \approx 3\,\frac{\Delta\lambda}{\lambda}$$

Por eso importa el **radio efectivo con carga**, que no es exactamente 75 mm. Las ruedas nuevas de
diciembre se deforman bastante más que las anteriores y su radio cargado está sin medir (Ensayo C).

También falta el **ancho** de la rueda real: el del modelo debería ser la mitad. Lo mismo vale para
espesores y dientes (§10).

## 4. Opciones descartadas

| Opción | Por qué no |
|---|---|
| Reimprimir ruedas a 104–130 mm | Era para un modelo de 5,5 kg. Pesado da 8,2 a 9,0 kg y el rover real quedó en 300 mm: el diámetro correcto es 150 mm |
| Ensayar sin lastre y corregir a mano | Sirve en piso duro. En arena no: el hundimiento sigue un exponente que depende del suelo (modelo de Bekker) |
| Segunda condición con 5 a 6,25 kg (masa × λ³), para la inercia | Con esa masa la rueda se aplasta la mitad que la real y rebota 41 % más rápido de lo que corresponde. Además el modelo pesa 8,2 kg sin brazo ni lastre (§10) |

## 5. Rango de 1 a 5 kg del informe de Mecánica

El modelo quedó fuera de ese rango y no importa: era un criterio de facilidad de construcción, no un
límite físico. Lo que manda es que el motor alcance (§2).

## 6. Centro de masa y reparto de carga

El modelo tiene el centro de masa a **15 cm del piso** (dato de Mecánica del 11-dic, sin medir por
nosotros). El rover final no tiene ese dato: está sin diseñar. El objetivo de 0,346 m que figuraba
antes no tiene origen registrado; no usarlo.

Al subir, las delanteras pierden carga y las traseras la ganan. Con el centro de masa centrado, a
15 cm, y 47 cm entre ejes (a confirmar en el Ensayo CM):

| Ángulo | Carga delanteras | Carga traseras | μ promedio necesario | μ en las delanteras, con igual torque en las 4 | Torque de una trasera / promedio, si se reparte según carga |
|---|---|---|---|---|---|
| 0° | 50 % | 50 % | 0 | 0 | 1,00 |
| 15° | 41 % | 59 % | 0,27 | 0,32 | 1,17 |
| 20° | 38 % | 62 % | 0,36 | 0,47 | 1,23 |
| 25° | 35 % | 65 % | 0,47 | 0,66 | 1,30 |
| 30° | 32 % | 68 % | 0,58 | 0,91 | 1,37 |

- **En el modelo:** con el mismo PWM en las cuatro, las delanteras patinan primero. Por eso el tiro en
  barra registra dos momentos: la primera rueda que patina y todas.
- **En el rover real:** cada trasera puede necesitar ~1,4 veces el torque promedio a 30°. Vale solo si
  el rover final guarda la misma proporción entre altura del centro de masa y distancia entre ejes.
- **Vuelco del modelo:** ~44° lateral y ~57° longitudinal, con esas mismas medidas.

## 7. Riesgos de escala

- **La masa del rover final es una estimación.** Si pasa de 50 kg, el modelo tiene que pesar más de
  12,5 kg y el motor chico queda más exigido.
- **La batería limita.** Es de plomo, directo al bus, sin convertidor. En arena la tensión cayó mucho
  con carga y eso limitó el torque: ver
  [resultados-ensayos.md](50-ensayos/resultados-ensayos.md) §1.4. Arrancar cada serie en reposo
  ≥ 12,6 V y registrar tensión y D en cada muestra.
- **Las piedras no se achican.** Para el modelo son el doble de grandes que para el rover real: la
  piedra partida sirve para ver si se traba, no para extrapolar.

Los riesgos de medición están en [50-ensayos/instrumentacion.md](50-ensayos/instrumentacion.md).

## 8. Motor y configuración del modelo

**Motor:** CQRobot CQR37D12V64EN-I ×4. 37D, 12 V, 90:1, 120 rpm sin carga, τ_stall 3,138 N·m,
I_stall 5,5 A, I₀ 0,2 A, encoder 64 CPR en el eje del motor → 5760 CPR en el eje de salida, ~22 USD.

**Transmisión a la rueda:** cadena y piñón, relación 1:1 (confirmada el 26-dic). El torque del motor es
el de la rueda.

**Configuración:** swerve, con un servo de dirección por rueda. Ya no es skid-steer. Con eso el
modelo sí valida la cinemática swerve, que era su laguna principal.

## 9. Qué valida el modelo y qué no

| Valida | No valida |
|---|---|
| Tracción y torque real en dos superficies | Cualquier magnitud eléctrica o térmica |
| Cinemática swerve | Rendimiento del tren motriz real |
| Control de velocidad por rueda | Constante térmica del motor grande |
| Firmware y telemetría | Corriente de arranque, ondulación, EMI |
| μ real por ángulo de deslizamiento | Cargas de rodamiento del cubo full-scale |
| Comparación entre dientes y altura de obstáculo (§10) | Patinaje para un mismo tiro, arena húmeda, grava |

Regla práctica: **si la magnitud tiene unidades eléctricas o térmicas, el modelo no la dice.** El
detalle de por qué cada magnitud eléctrica o térmica no escala está en
[10-rover-final/20-potencia/presupuesto-corriente.md](../10-rover-final/20-potencia/presupuesto-corriente.md) §6.

## 10. La rueda: deformación, rebote y dientes

**Con 10 a 12,5 kg, la rueda del modelo se deforma el mismo porcentaje que la real**, siempre que la
real sea la del modelo multiplicada por 2 en todo. Responde a la consulta de Mecánica del 30-dic.

### 10.1 Por qué no hace falta un modelo más liviano

Hay dos masas "a escala", según qué se conserve:

| Qué se conserva | Regla | Rover de 40 kg | Rover de 50 kg |
|---|---|---|---|
| **Presión sobre el suelo (la que se usa)** | × λ² | 10 kg | 12,5 kg |
| Densidad del vehículo | × λ³ | 5 kg | 6,25 kg |

La segunda es la de una copia maciza del mismo material. El rover no lo es: conservar su densidad no
aporta nada por sí solo. Agregar masa a un modelo del mismo material es práctica conocida en ensayos
sísmicos de estructuras ([Moncarz y Krawinkler, 1981](https://nehrpsearch.nist.gov/static/files/NSF/PB82122409.pdf)).

- **Deformación.** Una rueda a mitad de tamaño y del mismo material tiene la mitad de rigidez
  (k ∝ E·L):

$$\frac{\delta}{D} = \frac{W}{k\,D} \propto \frac{\lambda^2}{\lambda\cdot\lambda} = 1$$

- **Aceleración.** No depende de la masa: agarre, peso e inercia crecen juntos. Lo que se escala es la
  velocidad.
- **Rebote.** Sí depende, porque la rueda es el resorte. A λ = 0,5 la frecuencia tiene que ser 1,41
  veces la del real.

| Masa del modelo | Deformación | Frecuencia de rebote | Contra lo que corresponde |
|---|---|---|---|
| **12,5 kg** | 8 % | 4,6 Hz | correcta |
| 8,2 kg (sin brazo ni lastre) | 5,2 % | 5,6 Hz | 24 % más rápido |
| 6,25 kg | 4 % | 6,4 Hz | 41 % más rápido |

Ejemplo para un rover de 50 kg con 8 % de deformación (rebote real de 3,2 Hz), suponiendo que lo único
elástico son las ruedas. **El 8 % es un ejemplo:** es lo que dio el código de Mecánica para la rueda
final, sin verificar y sin saber con qué carga ni sobre qué medida (diámetro o radio).

Los arranques bruscos no se trasladan con ninguna masa: el motor no está a escala.

### 10.2 Qué tiene que ser el doble en la rueda real

- Ancho, espesor de rayos y de banda; altura, separación y espesor de los dientes.
- **Igual, sin escalar:** cantidad de dientes y de rayos, ángulos, material y relleno. Las paredes van
  al doble de espesor, no con la misma cantidad de líneas.
- **Lo más sensible es el espesor de los rayos:** si trabajan a flexión, 10 % de error cambia la
  rigidez cerca de 30 %.

### 10.3 Qué se traslada de los dientes

| Comportamiento | ¿Se traslada? | Por qué |
|---|---|---|
| Trepar un obstáculo rígido | sí, con el obstáculo a la mitad | geometría y agarre: 50 mm en el modelo son 100 mm en el real |
| Flexión de los dientes | sí | mismo material y misma presión |
| Agarre máximo en arena seca | sí, aproximado | el empuje del diente depende sobre todo de la presión de la rueda |
| Qué diente es mejor | sí, si la diferencia es clara | todas las variantes tienen el mismo error de escala |
| Separación mínima entre dientes | del lado seguro | el modelo se hunde más en proporción y necesita 10 a 20 % más dientes que el real |
| Patinaje para un mismo tiro | **no** | la arena necesita correrse unos mm para agarrar, y eso no se achica: el modelo patina más |
| Arena húmeda o arcilla entre dientes | **no** | el espacio es la mitad y se tapa antes |
| Grava | **no** | las piedras no se achican |

El 10 a 20 % es cuenta propia con la ecuación de
[Skonieczny y otros, 2012](https://publications.ri.cmu.edu/storage/publications/pub_files/2012/10/SkoniecznyIROS2012.pdf),
que vale para ruedas rígidas. La ecuación se tomó de un artículo posterior que la cita, no del
original.

**El modelo solo no garantiza el comportamiento de la rueda final.** Se comprueba comparando dos ruedas
reales con las del modelo antes de fabricar las cuatro: Ensayos R y F del
[plan](50-ensayos/plan-de-ensayos.md).

## 11. El factor f de la arena

Con la misma presión, el modelo se hunde más **en proporción a su diámetro**. Cuánto pesa eso depende
de cómo trabaje la rueda. Son dos casos límite, y la rueda real va a estar entre los dos:

| Caso | Qué pasa | f |
|---|---|---|
| Rueda flexible | Se aplasta y apoya plana: mismo hundimiento en mm en las dos escalas | 4 |
| Rueda rígida | Corta la arena y la empuja adelante | ≈ 6,3 |

**De dónde salen:** modelo de Bekker, con parámetros típicos de arena seca y no de la nuestra. El
hundimiento de una rueda rígida lleva a

$$f = \lambda^{-\left(2 + \frac{n+1}{2n+1}\right)}$$

que da 6,3 con n = 1,0 a 1,1 y 6,6 con n = 0,7. Se verificó resolviendo los dos casos con números, con
un ancho supuesto de 100 mm en la rueda real y 50 mm en el modelo.

**Se cierra** con el Ensayo F (arrastre), que mide f sin motores ni electrónica. Mientras tanto se
informa el rango.

Para arena seca y ruedas rígidas hay otra ley de escala, con masa × λ³ y torque × 16
([Slonaker y otros, 2017](https://arxiv.org/abs/1604.02490)). Acá no conviene: pediría una rueda con la
mitad de rigidez y un modelo más liviano que el actual.
