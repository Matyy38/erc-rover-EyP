---
titulo: Decisiones descartadas
estado: vigente
fecha: 2026-12-30
fuente: consolidado de los cuatro documentos (contexto maestro, pcb-modelo-escala, metodologia-modelo-escala, requisitos-motor); plan de ensayos rev. 3.0 (11-dic-2026)
---

# Decisiones descartadas

Registro de lo que se evaluó y no quedó, con el motivo. Sirve para no volver a proponer lo mismo
dentro de tres meses. No son ADR formales: es una tabla.

Dos filas tienen el motivo pendiente de registrar. Están marcadas como tales y no se inventa la
razón.

| Qué | Motivo |
|---|---|
| 6WD | (motivo pendiente de registrar) |
| Rocker-bogie | (motivo pendiente de registrar) |
| Skid-steer en el modelo | Se pasó a swerve, con un servo de dirección por rueda |
| N20 100 rpm | RPM y torque insuficientes |
| GA25-370 1/46.8 | Hoja de datos inconsistente, ventana de masa vacía |
| NEMA 17 + AS5600 | Corriente de fase constante: la corriente deja de ser proxy de torque. **No alcanza a la dirección del rover final**, donde el AS5600 sigue en evaluación |
| GoBILDA Saturn 5304-8002-0188 | Térmicamente válido pero sobredimensionado |
| 42RBL04A | El proveedor nunca respondió; interfaz del controlador nunca confirmada |
| Reducción 1/49 | 98% del torque nominal en continuo, sin margen térmico |
| λ = 0,34 / 4,6 kg y λ = 0,371 / 5,5 kg | Superados: salían de la masa estimada del modelo. Pesado da 8,2 kg sin brazo y 9,0 kg con brazo (dic), y λ quedó en 0,5 por las ruedas (11-dic) |
| Reimprimir las ruedas del modelo a 104–130 mm | Era para un modelo de 5,5 kg. Con la rueda real en 300 mm, las de 150 mm son las correctas |
| Segunda condición de ensayo con el modelo a 5–6,25 kg (masa × λ³) | La rueda se aplastaría la mitad que la real y el rebote no quedaría a escala. Con 10 a 12,5 kg se cumplen los dos, en arena y en piso rígido. Además el modelo pesa 8,2 kg sin brazo ni lastre. Ver [metodología](../20-modelo-escala/10-metodologia-similitud.md) §10 |
| INA226 | No cubre el pico de 5,5 A; no se consiguen módulos de más de 5 A en Argentina |
| ACS712-30A como sensor de placa | Reemplazado por TMCS1126B4 (Hall aislado). **27-sep: vuelve con otro rol**, como segundo sensor a bordo en la pata de motor de una rueda, leído por ADS1115: respaldo y validación de la corrección por ciclo de trabajo. **Dic: descartado también en ese rol, por ahora.** Se quemó en noviembre y el multímetro en serie cubre el Ensayo A'. Se sacrifica la comparación continua en marcha |
| Sensor de corriente por motor | El error de ganancia se cancela con un solo sensor |
| Pines IS de los BTS7960 | Sin cablear: sin medición por rueda. **En revisión (27-sep):** a lo sumo un canal experimental |
| 4 PTC de servo | Reducidos a uno solo para todo el riel |
| IRF4905 | Reemplazado por IRF9540N en la placa |
| Protección de polaridad con MOSFET (Q1) | Puenteado el 27-sep: se usa un conector de un solo sentido. Elimina calor y caída; pierde protección contra conectar con cables sueltos |
| Convertidor a 12,0 V regulados para el modelo | El modelo usa plomo 12 V directo al bus; se compensa registrando tensión y D. El lazo de velocidad existe, pero va apagado en los ensayos de torque |
| Instrumento externo con segundo microcontrolador | No se construye por ahora: alcanza con el ADS1115 a bordo |
| Capacitor de 10 nF en encoder | Destruye el flanco con esas impedancias |
| TVS de 12,8 V de standoff | Avalancha continua con la batería a 13,8–14,4 V |
| Bajar el modelo a 4,6 kg | Superado: con λ = 0,5 el modelo tiene que pesar más, no menos (10,0 a 12,5 kg), y se ajusta con lastre |
| Corregir el desfasaje de λ a mano | El término de compactación no tiene corrección exacta sin caracterizar la arena |
| Cable USB solo de datos para evitar la retroalimentación | Descartado el 26-oct: depende de que nadie use otro cable. Se corrige en la placa con un Schottky en VIN |

---

## Dónde se discute cada descarte

| Fila | Discusión completa |
|---|---|
| Motores del rover final (42RBL04A, reducciones, candidatos) | [candidatos-motores.md](../10-rover-final/10-locomocion/candidatos-motores.md) |
| NEMA 17 + AS5600, alcance del descarte | [electronica-direccion.md](../10-rover-final/20-potencia/electronica-direccion.md) §8 |
| Escala (λ = 0,34 y 0,371, reimprimir ruedas, bajar a 4,6 kg, corregir a mano) | [10-metodologia-similitud.md](../20-modelo-escala/10-metodologia-similitud.md) |
| Cadena de medición (INA226, sensor por motor, ACS712) | [instrumentacion.md](../20-modelo-escala/50-ensayos/instrumentacion.md) y [sensado-corriente.md](../20-modelo-escala/20-electronica/sensado-corriente.md) |
| Pines IS, pull-down de PWM | [drivers-bts7960.md](../20-modelo-escala/20-electronica/drivers-bts7960.md) |
| 4 PTC de servo | [direccion-swerve-servos.md](../20-modelo-escala/20-electronica/direccion-swerve-servos.md) |
| IRF4905, Q1 puenteado y TVS de 12,8 V | [protecciones-desacople.md](../20-modelo-escala/20-electronica/protecciones-desacople.md) |
| Convertidor regulado e instrumento externo | [plan-de-ensayos.md](../20-modelo-escala/50-ensayos/plan-de-ensayos.md) y [instrumentacion.md](../20-modelo-escala/50-ensayos/instrumentacion.md) |
| Capacitor de 10 nF en encoder | [encoders-pcnt.md](../20-modelo-escala/20-electronica/encoders-pcnt.md) |
| Skid-steer en el modelo | [10-metodologia-similitud.md](../20-modelo-escala/10-metodologia-similitud.md) §8 |
| Cable USB solo de datos | [arquitectura-electrica.md](../20-modelo-escala/20-electronica/arquitectura-electrica.md) |
