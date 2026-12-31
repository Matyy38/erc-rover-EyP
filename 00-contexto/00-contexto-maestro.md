---
titulo: Contexto maestro — Rover ERC, subsistema de Electrónica y Potencia
owner: Matías Bélico
version: 2.8
estado: vigente
fecha: 2026-12-30
fuente: 00-contexto-maestro.md (fuente original en 90-archivo/fuentes-originales/), reducido a índice de estado
alcance: subsistema de potencia y electrónica
proposito: documento raíz del repo. Estado, conflictos abiertos y próximos pasos. El detalle técnico vive en los archivos que este índice referencia.
---

# Contexto maestro — Rover ERC

Este es el documento raíz. **No tiene datos técnicos propios, salvo los próximos pasos (§7).** Si un
número aparece acá y en un archivo de detalle, manda el detalle. Acá está el estado, lo que todavía no
cierra y dónde buscar.

---

## 1. Qué es el proyecto

**Competencia:** European Rover Challenge (ERC).
**Equipo:** IEEE ITBA I+D.
**Subsistema:** Electrónica y Potencia.

Dos frentes en paralelo:

| Frente | Propósito | Estado |
|---|---|---|
| **Rover final** | El vehículo que compite. 40 a 50 kg, bus de 24 V, swerve de 4 ruedas de 0,30 m. | Arquitectura mecánica cerrada. Sin motor elegido. |
| **Modelo a escala** | Instrumento de medición, no maqueta. Mide torque real en piso duro y arena y extrapola al rover final. | **Anda completo (dic-2026):** se maneja por WiFi, mide corriente y registra a CSV. Tres corridas preliminares en arena. Los ensayos del plan, sin correr. |

El modelo existe para cerrar la especificación de motores sin comprar motores de tamaño real a
ciegas. Esa es su única razón de ser, y todo lo que se decide sobre él se juzga contra eso.

---

## 2. Marco

| Tema | Resumen | Detalle |
|---|---|---|
| Alcance | Batería, potencia, control de motores, protecciones, sensado, firmware y telemetría. Mecánica entra solo como interfaz; λ entra como dato | [01-alcance-y-fronteras.md](01-alcance-y-fronteras.md) |
| Reglas no negociables | COTS primero, star grounding, silicona AWG, conectores con traba, E-Stop y fusibles | [02-filosofia-de-diseno.md](02-filosofia-de-diseno.md) |
| Descartados | Qué se evaluó y no quedó, con el motivo | [04-decisiones-descartadas.md](04-decisiones-descartadas.md) |
| Principios transversales | Catorce reglas ganadas que aplican más allá de su caso | [05-principios-transversales.md](05-principios-transversales.md) |
| **Reglas de código** (13-nov) | Todo código nuevo o modificado: bien comentado y detallado; simple antes que corto, sin estructuras difíciles de leer; sin sobreingeniería; escrito para el nivel del equipo (Arduino básico); modular y fácil de diagnosticar por el monitor serie | [reglas-de-codigo.md](../20-modelo-escala/40-firmware/reglas-de-codigo.md) |

---

## 3. Conflictos abiertos

Dos puntos bloquean decisiones hoy. Ninguno se resuelve escribiendo: se resuelven midiendo o
preguntando.

> **Resuelto (11-dic): diámetro de rueda y tipo de pendiente.** Mecánica confirmó rueda de 0,30 m y
> 30° sostenidos. La escala del modelo queda cerrada en λ = 0,5.

> **Resuelto (16-sep): qué mide el TMCS1126.** Mide **solo la rama de tracción**. La afirmación de
> que medía el total de la PDB quedó superada. El Ensayo D es válido con el sensor de a bordo.

| # | Conflicto | Qué bloquea | Cómo se cierra |
|---|---|---|---|
| 2 | μ / pendiente: el μ declarado (0,4) no alcanza para 30° sostenidos | Elección del motor grande | Ensayo 0, ángulo de deslizamiento |
| 3 | Torque pedido contra techo de tracción: la hoja de Mecánica está hecha con otra rueda y otra masa | Dimensionamiento continuo contra transitorio | Mecánica rehace su hoja; Ensayo D |

El 1 (diámetro) está cerrado; se conserva la numeración.

Desarrollo y consulta consolidada a Mecánica en
[03-conflictos-abiertos.md](03-conflictos-abiertos.md).

---

## 4. Rover final — estado

| Tema | Estado | Detalle |
|---|---|---|
| Parámetros y requisitos de motor | Actualizados con las respuestas del 11-dic; sujetos a los conflictos 2 y 3 | [requisitos-motor.md](../10-rover-final/10-locomocion/requisitos-motor.md) |
| Motor | **Sin candidato.** El último quedó descartado | [candidatos-motores.md](../10-rover-final/10-locomocion/candidatos-motores.md) |
| Electrónica de dirección (22-dic) | **En evaluación, sin decisión.** Driver de los NEMA 23: propuesta de comprar el MKS SERVO57D CAN y desarrollar en paralelo un nodo propio con ESP32-C3. Bloqueado por el modelo de motor, la reducción y la batería | [electronica-direccion.md](../10-rover-final/20-potencia/electronica-direccion.md) |
| Presupuesto de corriente | Tracción recalculada para 30° sostenidos: subió respecto de la versión anterior. Falta dirección, brazo, cómputo, comunicaciones y ciencia | [presupuesto-corriente.md](../10-rover-final/20-potencia/presupuesto-corriente.md) |
| Cableado y protecciones | Preliminar, bloqueado por la elección del motor. **Sin rehacer con la corriente nueva** | [cableado-y-protecciones.md](../10-rover-final/20-potencia/cableado-y-protecciones.md) |

---

## 5. Modelo a escala — estado

| Tema | Estado | Detalle |
|---|---|---|
| Escala, motor y qué valida el modelo | **Cerrada (11-dic): λ = 0,5**, ruedas de 150 mm. Se ajusta la masa con lastre, la misma en arena y en piso rígido. **Abierto (30-dic):** el factor de arena, que no es fijo, y que la rueda real sea el doble en todo | [10-metodologia-similitud.md](../20-modelo-escala/10-metodologia-similitud.md) |
| Placa y electrónica | El modelo anda completo. **Abierto:** motor 4 en falso, caída de tensión con carga, inclinación del MPU, y registrar si F2 ya se cambió | [00-estado-actual.md](../20-modelo-escala/00-estado-actual.md) |
| Puntos V1 a V14 | Hipótesis de escritorio pendientes de medir, no defectos. V7 verificado (seta). V1 mitigado sin verificar. V3 mitigado con convertidores separados; se cierra con el barrido de servos con el PTC de 3 A. V2, V4 y V10 no aplican. V13: F2 era un X50 (~0,5 A), causa probable; sin registrar si ya se cambió por uno de 3 A. V14: F o T en F3..F6. El resto, sin medir | [pendientes-de-verificacion.md](../20-modelo-escala/30-pcb/pendientes-de-verificacion.md) |
| Ensayos: plan | Rev. 3.0, con los ensayos de rueda, arrastre y dientes sumados el 30-dic. Ninguno de los ensayos del plan corrido | [plan-de-ensayos.md](../20-modelo-escala/50-ensayos/plan-de-ensayos.md) |
| Ensayos: resultados | Preliminares en arena (26-dic). Dan un orden de magnitud, no un valor de diseño | [resultados-ensayos.md](../20-modelo-escala/50-ensayos/resultados-ensayos.md) |
| Pinout | Fuente única de verdad | [mapa-gpio.md](../20-modelo-escala/40-firmware/mapa-gpio.md) |

---

## 6. Instrumentación de ensayos — decisiones cerradas

- **ADS1115** para leer el TMCS1126 (B4) y la tensión de batería: el conversor interno del ESP32 es el
  eslabón débil. **Andando, con tara en cada sesión.**
- **ACS712: descartado por ahora.** Se quemó en noviembre. La corrección por D se valida con el
  multímetro en serie (Ensayo A').
- **Corrección por ciclo de trabajo:** con PWM el TMCS mide corriente de batería (≈ D · I_motor). Se
  registra D por rueda y se corrige.
- **Tiro en barra como método primario**, corriente como canal redundante, en simultáneo. Coinciden
  en piso duro; en arena la diferencia es la resistencia de compactación. Balanza de gancho: la presta
  la facultad.
- **Instrumento externo:** no se construye por ahora.
- **Sin convertidor regulado:** batería de plomo directo al bus, con registro de tensión y D en cada
  muestra. **El lazo de velocidad va apagado en los ensayos de torque:** la corrección necesita el mismo
  D en las cuatro ruedas.

Detalle en [instrumentacion.md](../20-modelo-escala/50-ensayos/instrumentacion.md) y
[sensado-corriente.md](../20-modelo-escala/20-electronica/sensado-corriente.md).

---

## 7. Próximos pasos

**Prioridad actual (26-dic-2026): dejar el modelo en condiciones y medir.** El orden sale del plan
rev. 3.0 y de lo que falló en arena.

### 7.1 Próxima reunión de laboratorio

| # | Acción | Cómo | Cierra o desbloquea |
|---|---|---|---|
| 1 | **Piñón del motor 4** | Ajustar el prisionero, marcarlo con pintura y revisar los otros tres | Que tiren las cuatro ruedas |
| 2 | **Caída de tensión** | Batería cargada (≥ 12,6 V en reposo) y ~8 A de carga: medir la caída en batería, XT60, fusible, empalmes y placa | Repetir arena sin que limite la alimentación |
| 3 | **Inclinación del MPU** | Cero en plano y comparar contra un inclinómetro en el chasis y otro en la pendiente | Ángulo confiable para los Ensayos 0 y D |
| 4 | **Ensayo A** en los 4 motores | Fuente de banco, brazo y balanza de cocina | K, I₀ y R: hoy K tiene ±20 % |
| 5 | **Completar el registro** | F2 (¿X50 o PTC de 3 A?), devkit ESP32 montado y causa de la quema, tipo de F3..F6 (F o T), valor del fusible general | V13, V14, V3 |
| 6 | **V1** | Osciloscopio disparado en EN, R_PWM_4 y L_PWM_4 en J19 sin potencia en el driver | V1 |
| 7 | **Rieles con motores y servos andando** | Osciloscopio con masa de resorte corta y disparo en el arranque: bus de 12 V, riel de servos, 5 V y 3,3 V | Validación de rieles; complementa V3 |
| 8 | **Desacople local y capacitores de motor** | 2 × 470 µF + 100 nF en cada BTS7960; 3 × 100 nF en cada motor, si no están | Menos ruido en la medición |

### 7.2 Ensayos, después de 7.1 #1 a #4

| # | Acción | Desbloquea | Bloqueado por |
|---|---|---|---|
| 1 | **Lastrar a 10,0 kg** (después 12,5 kg) | Presión de contacto correcta | – |
| 2 | **Ensayo 0: ángulo de deslizamiento** | μ real y ángulo del Ensayo D | rampa |
| 3 | Ensayos CM y C | Reparto de carga y radio efectivo | #1 |
| 4 | Ensayo A' | Corrección por D | 7.1 #4 |
| 5 | **D0**, ensayo de método en piso duro | Método del Ensayo D | #2 a #4 |
| 6 | **Ensayo D**, en piso duro y arena | Torque del rover real | #5 y lecho de arena |
| 7 | **Ensayo R**, deformación y huella: ya con la rueda del modelo, después con la real | Que la rueda final sea equivalente; probar el código de Mecánica | la parte real, dos ruedas de Mecánica |
| 8 | **Ensayo F**, arrastre en arena | Factor de arena, hoy un rango | dos ruedas reales |
| 9 | Ensayo de dientes | Diente de la rueda final | #5 y variantes de Mecánica |

### 7.3 Rover final

| # | Acción | Desbloquea | Bloqueado por |
|---|---|---|---|
| 1 | **Consulta única a Mecánica**: hoja de torque rehecha, velocidad en pendiente, medidas de las ruedas, dirección ([lista](03-conflictos-abiertos.md), §4) | Requisitos de motor y driver de dirección | conviene llevar el Ensayo 0 |
| 2 | Rehacer cableado y protecciones con la corriente nueva | Calibres y fusibles | #1 |
| 3 | Motor de reemplazo del 42RBL04A | Rover final | #1 y Ensayo D |
| 4 | Presupuesto de corriente de los otros subsistemas | Batería y PDB | otros subsistemas |
| 5 | **Elegir el driver de dirección**: comprar un MKS SERVO57D CAN de prueba (propuesto, sin confirmar). Ver [electronica-direccion.md](../10-rover-final/20-potencia/electronica-direccion.md) §11 | Driver de los NEMA 23 y arquitectura CAN | #1 y química de la batería |

Hecho en diciembre: ESP32 repuesto, TMCS midiendo por el ADS1115, servos orientando las cuatro ruedas,
firmware de ensayo con registro a CSV, modelo pesado, respuestas de Mecánica y primeras corridas en
arena. Detalle en [00-estado-actual.md](../20-modelo-escala/00-estado-actual.md).

---

## 8. Mapa del repositorio

| Carpeta | Qué contiene |
|---|---|
| `00-contexto/` | Este documento, alcance, filosofía, conflictos, descartados, principios |
| `10-rover-final/` | Requisitos de motor, candidatos, presupuesto de corriente, cableado, electrónica de dirección |
| `20-modelo-escala/` | Escala, electrónica, PCB, firmware, ensayos |
| `30-componentes/` | Ficha por componente y enlaces a hojas de datos |
| `40-proveedores-costos/` | Proveedores y costos de importación |
| `pdf/` | Informes, guías y planillas para leer o imprimir. Si no coinciden con los `.md`, mandan los `.md` |
| `90-archivo/` | Versiones superadas y ramas muertas. **No usar como fuente** |

Índice archivo por archivo y convenciones en el [README del repo](../README.md).
