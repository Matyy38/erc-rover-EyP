---
titulo: Resultados de ensayos del modelo a escala
estado: preliminar
fecha: 2026-12-30
fuente: arena_piso_recto.csv, arena_25_gr_patina_lowbat.csv y arena_40_gr_patina_lowbat.csv (esta carpeta); condiciones reportadas por Matías el 26-dic-2026
---

# Resultados de ensayos

## 1. Ensayos preliminares en arena (cargados el 26-dic-2026)

**Orden de magnitud para el rover real de 40 kg: 7 a 10 N·m por rueda en promedio, en arena a 25°.
Es un piso, no un valor de diseño:** la batería estaba baja, el motor 4 giró en falso en buena parte
de las corridas y K sigue sin medirse. En la pendiente de 40° el torque no alcanzó ni para el peso.

No son el Ensayo D: no hubo balanza de gancho, ni referencia en piso duro, ni la masa objetivo. Ver
[plan-de-ensayos.md](plan-de-ensayos.md).

> **Corrección (30-dic-2026).** Antes decía 7 a 9 N·m, con el factor de arena fijo en 4. Ese factor va de
> 4 a 6,3 según cuánto se aplaste la rueda ([metodología](../10-metodologia-similitud.md) §11). **El PDF
> y la planilla de abajo siguen con 4.**

Versión para Mecánica, con las columnas del CSV explicadas y los tres archivos adjuntos:
[Ensayos_Arena_Preliminares_para_Mecanica.pdf](../../pdf/Ensayos_Arena_Preliminares_para_Mecanica.pdf).
Planilla con los datos, gráficos y cuentas con fórmulas:
[Ensayos_Arena_Modelo_Rover.xlsx](../../pdf/Ensayos_Arena_Modelo_Rover.xlsx).

### 1.1 Condiciones

| Dato | Valor |
|---|---|
| Masa | 8,7 kg, sin lastre (objetivo: 10 kg). Con λ = 0,5 equivale a un rover de 34,8 kg |
| Ruedas | 150 mm, geometría nueva: más dientes y mucho más deformables. Mejor agarre que las anteriores. Radio cargado sin medir |
| Pendientes | 25° y 40°. La de 40° se midió antes de la prueba (confirmado por Matías) |
| Transmisión | cadena 1:1, confirmado por Matías: el torque del motor es el de la rueda |
| Velocidad buscada | 90 rpm = 0,7 m/s, que equivale a 1 m/s en el rover real |
| Control | PWM fijo, lazo de velocidad apagado (`consignaN` = 0 en todas las filas) |
| PWM registrado | piso recto: 80 %. «25 gr»: 100 %. «40 gr»: 50, 75 y 80 % |
| Batería | baja: 12,2 a 12,3 V en reposo |
| Firmware | el CSV tiene las columnas de `Rover_Ensayos_Lazo` |
| K, I₀, R | 0,592 N·m/A ±20 %, 0,2 A y 2,18 Ω. De la hoja de CQRobot (32 kg·cm, 5,5 A, 0,2 A a 12 V), sin medir |

### 1.2 Resultados por tramo

Tramos con PWM constante. T = 0,592 · (Imotor_A − 4 · 0,2), suma de las 4 ruedas. La corriente por
rueda **no está medida**: es una estimación, (D · Vbat − Ke · rpm) / R, con Ke = 0,0964 V/rpm. La
inclinación es la que marcó el sensor; en C2 y C3 la pendiente real era de 40° (§1.4, punto 4).

| Tramo | Archivo | Tiempo (s) | D (%) | Vbat (V) | Incl. sensor (°) | rpm 1 / 2 / 3 / 4 | Imotor (A) | T total (N·m) | T / 4 (N·m) | I estimada 1 / 2 / 3 / 4 (A) |
|---|---|---|---|---|---|---|---|---|---|---|
| A1 | piso recto | 4,6–8,0 | 80 | 11,1 | 10 | 56 / 68 / 57 / 90 | 4,30 | 2,07 | 0,52 | 1,6 / 1,1 / 1,6 / 0,1 |
| A2 | piso recto | 19,6–22,0 | 80 | 10,9 | 7 | 58 / 58 / 47 / 88 | 4,83 | 2,39 | 0,60 | 1,4 / 1,4 / 1,9 / 0,1 |
| A3 | piso recto | 31,9–35,0 | 80 | 10,1 | 10 | 44 / 48 / 33 / 50 | 7,39 | 3,90 | 0,97 | 1,8 / 1,6 / 2,3 / 1,5 |
| A4 | piso recto | 38,7–41,3 | 80 | 10,8 | 13 | 67 / 63 / 69 / 59 | 4,59 | 2,24 | 0,56 | 1,0 / 1,2 / 0,9 / 1,4 |
| B1 | 25 gr | 8,1–11,3 | 100 | 7,9 | 27 | 57 / 56 / 22 / 13 | 8,75 | 4,71 | 1,18 | 1,1 / 1,2 / 2,7 / 3,0 |
| B2 | 25 gr | 20,9–24,8 | 100 | 9,0 | 26 | 57 / 69 / 19 / 93 | 5,89 | 3,01 | 0,75 | 1,6 / 1,1 / 3,3 / 0,0 |
| C1 | 40 gr | 3,0–5,1 | 50 | 11,9 | 3 | 55 / 55 / 54 / 60 | 1,30 | 0,30 | 0,07 | 0,3 / 0,3 / 0,3 / 0,1 |
| C2 | 40 gr | 7,0–8,7 | 75 | 10,6 | 27 | 51 / 63 / 14 / 79 | 5,30 | 2,66 | 0,67 | 1,4 / 0,8 / 3,0 / 0,1 |
| C3 | 40 gr | 11,1–13,7 | 76 | 10,1 | 25 | 41 / 56 / 0 / 78 | 6,45 | 3,34 | 0,84 | 1,8 / 1,1 / 3,5 / 0,1 |

**Verificación por segundo método.** La suma de las corrientes estimadas da entre −10 % y +2 % de la
medida en los ocho tramos con carga (en C1, con poca corriente, −24 %). Las dos cuentas usan datos
distintos: una el TMCS y el D, la otra la tensión y los encoders. Respalda la corrección
I_batería / D y la R de hoja. **No valida K**, que sigue dependiendo del Ensayo A.

### 1.3 Del modelo al rover real

T_real = (8 · T_peso + f · T_arena) · 40 / 34,8, por rueda, con f entre 4 y 6,3. No hay medición en
piso duro, así que T_peso se calcula (m·g·sen θ·R / 4) y T_arena es lo que sobra. θ es el del sensor con el rover quieto
en B1 y B2, y los 40° medidos antes de la prueba en C3.

| Tramo | θ | T rueda | T peso | T arena | T real, 40 kg, f = 4 | T real, 40 kg, f = 6,3 | Con K ±20 % y los dos f |
|---|---|---|---|---|---|---|---|
| B1 | 26,3° | 1,18 | 0,71 | 0,47 | **8,7 N·m** | **9,9 N·m** | 7,6 a 11,6 |
| B2 | 26,3° | 0,75 | 0,71 | 0,04 | 6,7 N·m | 6,8 N·m | 6,0 a 7,9 |
| C3 | 40° | 0,84 | 1,03 | no alcanzó | más de 9,5 N·m | más de 9,5 N·m | solo el peso, no depende de K ni de f |

- B1 es el tramo más representativo: es el único en pendiente con las 4 ruedas tirando.
- **En 40° no alcanzó.** El torque medido en C3 queda por debajo del que pide solo el peso, incluso con
  K +20 % (1,00 contra 1,03 N·m). No sirve para escalar. Los 9,5 N·m del rover real salen de
  40 · 9,81 · sen 40° · 0,15 / 4, sin contar la arena.
- Es promedio por rueda. En 25° las traseras llevan ~65 % del peso, así que necesitan ~1,3 veces:
  ~11 a 13 N·m en el caso B1.
- El factor 40 / 34,8 es una corrección lineal. En la parte de arena es una aproximación: con 8,7 kg
  el modelo se hunde menos de lo que corresponde y T_arena queda baja.
- En piso recto no se puede separar el peso, porque el terreno no era plano. Si todo fuera
  hundimiento, da 2,4 a 4,5 N·m por rueda (A1 a A4) con f = 4, y hasta 7,0 con f = 6,3.

### 1.4 Qué se observó

1. **Motor 4 (RR) en falso en A1, A2, B2, C2 y C3.** Gira a la velocidad de vacío para esa tensión y
   su corriente estimada es ~0,1 A o menos. En A3, A4 y B1 sí hizo fuerza. Es compatible con la
   hipótesis de Matías, el prisionero del piñón de la cadena flojo. **Falta confirmarlo mirando el
   piñón.** El torque total sigue valiendo; `v_ms` y `dist_m` quedan inflados.
2. **La rueda 3 (RL) se frenó en B1, B2, C2 y C3**, y la 4 también en B1. Con el motor 4 en falso, la
   3 carga sola con el eje trasero. En B1 hubo ~3 A por motor trasero, contra ~1,1 A en los delanteros.
3. **La alimentación cae demasiado.** De 12,1 a 6,7 V con 9,9 A en B1. El ajuste de V contra I da 0,3
   a 0,5 Ω entre batería y placa. Una AGM de 7 Ah sana está típicamente en decenas de mΩ, así que
   conviene revisar también XT60, fusible y empalmes, no solo cargar la batería.
4. **El sensor marcó 24,7° en la pendiente de 40°**, con el rover quieto (en la de 25° marcó 26,3°, que
   coincide). Vale la medición previa: 40°. Causa probable: el cero de inclinación. **Sin confirmar:**
   un cero corrido 15° también correría el tramo C1, que marcó 3°, y a 18° el peso pediría 2,0 N·m en
   total contra los 0,30 medidos. La otra posibilidad es que el chasis no haya quedado paralelo a la
   pendiente, por ruedas hundidas.
5. **El «piso recto» tenía desniveles:** con el rover quieto, entre 3° y 15° según el lugar. El
   sensor no distingue cabeceo de rolido ni da signo.
6. **No se llegó a 90 rpm con carga:** las ruedas que tiraban anduvieron entre 40 y 70 rpm, y las
   frenadas terminaron en 0.

### 1.5 Hipótesis abierta: 25° en arena con buena batería

Es la lectura de Matías, **sin comprobar**.

- **A favor:** en B1 las traseras se frenaron con ~7 V. Con 12 V y la misma corriente (~3 A) el motor
  todavía giraría a ~55 rpm. El límite de ese tramo fue la alimentación, no el motor.
- **En duda:** el agarre. Las corridas están rotuladas como «patina», y subir 26,3° pide un
  coeficiente de tracción neto de 0,49 como mínimo. Si la arena no lo da, más batería no lo resuelve.
- **Riesgo:** ~3 A por motor es más del doble de lo que la hoja recomienda en continuo (25 % de la
  corriente de bloqueo, ~1,4 A). Corridas de pocos segundos y con pausa.

### 1.6 Pendiente para repetir

| # | Acción | Para qué |
|---|---|---|
| 1 | Ajustar el prisionero del piñón del motor 4 y marcarlo con pintura | Que tiren las 4 ruedas; la marca muestra si se corre |
| 2 | Batería cargada (≥ 12,6 V en reposo) y medir la caída en batería, fusible y placa con ~8 A | Ubicar los 0,3 a 0,5 Ω |
| 3 | Lastrar a 10 kg | Presión de contacto correcta para 40 kg |
| 4 | Medir también la corriente de los servos (el TMCS no la ve) | Consumo de la dirección |
| 5 | CERO INCLINACIÓN con el rover en plano, comparar el sensor contra un inclinómetro apoyado en el chasis y otro en la pendiente, y anotar cuánto avanzó el rover | Saber de dónde salieron los 15° de diferencia. Separar peso de arena, y avance de patinaje |
| 6 | Repetir en piso duro, con el mismo PWM | Tener T_duro medido en lugar de calculado |
| 7 | Ensayo A (K, I₀ y R) | Hoy ±20 % en K son ±50 % en la parte de arena de B1 |
