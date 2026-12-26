---
titulo: Metodología de similitud y escala del modelo
estado: vigente
fecha: 2026-12-26
fuente: plan de ensayos rev. 3.0 (11-dic-2026) §2 y §3; metodologia-modelo-escala-y-presupuesto-pdb.md §4 y §5
---

# Escala del modelo: λ = 0,5

**La escala está cerrada: rueda del modelo 150 mm, rueda del rover real 300 mm, λ = 0,5.** No se
cambia el diámetro de las ruedas. Lo que se ajusta es la masa: el modelo tiene que pesar la cuarta
parte del rover real, **10,0 a 12,5 kg**, y se llega con lastre.

> La versión anterior (5,5 kg sin pesar, λ = 0,371, reimprimir ruedas) quedó superada:
> [metodologia-similitud-5-5-kg.md](../90-archivo/metodologia-similitud-5-5-kg.md).

---

## 0. Masa objetivo y lastre

La arena no se achica: el modelo pisa la misma arena que el rover real. Para hundirse lo mismo tiene
que apoyar con la misma presión. La presión es peso sobre área, y el área escala con λ²; entonces la
masa también:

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

Cómo poner el lastre:

- Brazo puesto y trabado en posición de transporte. Si hay riesgo de golpearlo, se reemplaza por
  0,835 kg en el mismo lugar.
- Lastre cerca del centro de masa y firme (atornillado o precintado). Si el centro de masa queda
  adelantado por el brazo, parte del lastre va atrás, donde iría el perforador.

## 1. El número

$$\lambda = \frac{D_{modelo}}{D_{real}} = \frac{150}{300} = 0{,}5$$

| Magnitud | Del modelo al rover real | Comentario |
|---|---|---|
| μ (fricción) | × 1 | No escala, si rueda y superficie son del mismo material |
| Torque en piso duro (término de peso) | × 8 (1/λ³) | Peso (λ²) por radio (λ) |
| Torque extra por hundirse en arena | × 4 (1/λ²) | Depende de la presión, que es la misma |
| Velocidad | × 1,41 (1/√λ) | 1 m/s del rover real = 0,71 m/s del modelo = 90 rpm de rueda |
| Corriente, tensión, temperatura | no escalan | Ver §9 |

$$T_{real} = 8\cdot T_{duro} + 4\cdot(T_{arena} - T_{duro})$$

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

También falta el **ancho** de la rueda real: el del modelo debería ser la mitad.

## 4. Opciones descartadas

| Opción | Por qué no |
|---|---|
| Reimprimir ruedas a 104–130 mm | Era para un modelo de 5,5 kg. Pesado da 8,2 a 9,0 kg y el rover real quedó en 300 mm: el diámetro correcto es 150 mm |
| Ensayar sin lastre y corregir a mano | Sirve en piso duro. En arena no: el hundimiento sigue un exponente que depende del suelo (modelo de Bekker) |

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

Regla práctica: **si la magnitud tiene unidades eléctricas o térmicas, el modelo no la dice.** El
detalle de por qué cada magnitud eléctrica o térmica no escala está en
[10-rover-final/20-potencia/presupuesto-corriente.md](../10-rover-final/20-potencia/presupuesto-corriente.md) §6.
