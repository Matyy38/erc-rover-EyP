---
titulo: Pendientes de verificación de la PCB (V1 a V14)
estado: vigente
fecha: 2026-11-15
fuente: pcb-modelo-escala.md, sección pendientes-de-verificacion; reunión de laboratorio del 8-oct-2026
---

# Pendientes de verificación (V1 a V14)

Puntos surgidos del análisis del esquemático que **quedan por confirmar en el banco**. No son fallas
comprobadas: varios pueden descartarse con una medición de dos minutos, y algunos ya podrían estar
descartados por las pruebas hechas.

**Cómo se cierra un punto:** se hace la medición de la columna del medio, se actualiza la fila con el
resultado y se lo mueve a resuelto. Un punto sin medición no se cierra por argumento.

Por consecuencia, los que conviene atacar primero son **V1** (si el análisis es correcto, el motor 4
gira solo hasta que el firmware toma el control) y **V3** (cuatro servos trabados pueden resetear el
ESP32 por brownout). Estado al 15-nov: V1 tiene una mitigación aplicada que falta verificar, V3 quedó
mitigado por hardware y se cierra con el barrido de servos con el PTC de 3 A, V7 quedó verificado, y
V2, V4 y V10 dejaron de aplicar. V5, V6, V8, V9, V11 y V12 no se midieron todavía.

| # | Qué revisar | Cómo se confirma o descarta | Sección |
|---|---|---|---|
| V1 | Nivel de R_PWM_4 durante el arranque del ESP32 (U1 con B1 a 3,3 V). **Mitigado el 27-sep** con un pull-up en L_PWM_4: las dos entradas arrancan en alto y el motor queda frenado. **Falta verificarlo** | osciloscopio disparado en EN, mirando R_PWM_4 y L_PWM_4, con el driver 4 sin potencia; confirmar que L_PWM_4 supera el umbral alto. Después, con el motor conectado, confirmar que no se mueve al encender | [drivers-bts7960](../20-electronica/drivers-bts7960.md) |
| V3 | Brownout del ESP32 cuando los servos piden corriente. Era un riesgo del diseño original, con un solo LM2596 para servos y ESP32. **Mitigado por hardware el 8-oct:** hoy son dos convertidores separados, U2 en 5,4 V solo para el ESP32 y un LM2596 propio en ~7,15 V para los servos (corte y puente). **Falta verificar** que no haya reinicios por brownout. El barrido del 13-nov no lo verifica: con F2 de ~0,5 A el riel nunca pidió corriente alta | **Se cierra (decidido al 15-nov) con el barrido de los 4 servos con el PTC de 3 A**, registrando la causa de cada reinicio del ESP32. Si aparecen reinicios por brownout: trabar los 4 servos y mirar el riel y 3V3 con osciloscopio; shunt de 0,1 Ω en el riel de servos, arranque simultáneo contra escalonado | [direccion-swerve-servos](../20-electronica/direccion-swerve-servos.md) |
| V5 | Fuga del TVS SM6T15A con la batería recién cargada (13,8-14,4 V). La batería se carga siempre fuera del rover (decidido al 15-nov), así que la carga en ciclo a 14,5-14,9 V no llega a D1 | medir corriente o temperatura de D1 con el rover encendido | [protecciones-desacople](../20-electronica/protecciones-desacople.md) |
| V6 | Pico en el riel conmutado al abrir la seta a plena marcha | osciloscopio en el bus +12 V conmutado durante el corte | [protecciones-desacople](../20-electronica/protecciones-desacople.md) |
| V8 | Saturación del sensor por encima de 15,5 A | cargar la tracción y ver dónde se aplana la lectura | [sensado-corriente](../20-electronica/sensado-corriente.md) |
| V9 | Tensión real en VOC y utilidad del pin OC | medir VOC con el multímetro y comparar con el cálculo (3,0 V esperados) | [sensado-corriente](../20-electronica/sensado-corriente.md) |
| V11 | Signo de la lectura de corriente (IN- a IN+) | carga conocida y ver si Vout sube o baja desde 1,65 V | [sensado-corriente](../20-electronica/sensado-corriente.md) |
| V12 | Lectura de V_bat con la seta apretada (el divisor está post-relé) | apretar la seta y leer el ADC | [arquitectura-electrica](../20-electronica/arquitectura-electrica.md) |
| V13 | F2 (PTC del riel de servos) entrando en disparo con los 4 servos moviéndose juntos. Observado el 13-nov: con un barrido que mueve los 4 servos a la vez y de golpe, andan bien al principio y después van más lento y con menos fuerza; F2 caliente al tacto. **Causa probable (al 15-nov):** F2 está rotulado **X50**, ~0,5 A de mantenimiento, contra 2 a 3,6 A de los 4 servos moviéndose. Se reemplaza por un PTC de 3 A (ver [BOM](bom.md)); **todavía no se pudo comprar (al 15-nov)**. Con 3 A, el límite pasa a ser el LM2596 de servos (1,5 a 2 A continuos) | con el PTC nuevo, repetir el mismo barrido: caída sobre F2 al arrancar y a los 3 min (decenas de mV es normal; volts y subiendo es disparo) y salida del LM2596 de servos antes de F2. Si los servos sostienen velocidad y fuerza, se cierra. Repetir también con consigna en rampa y arranque escalonado | [direccion-swerve-servos](../20-electronica/direccion-swerve-servos.md) |
| V14 | Tipo de F3..F6 (5 A colocados al 15-nov, en los portafusibles 5x20 a clip de la placa) y si cortan en un bloqueo de ensayo. Un bloqueo es 5,5 A a 12 V y ~6,6 A con la batería recién cargada: 1,1 a 1,3 veces la nominal | leer el rótulo del vidrio (F rápido o T retardado) y asentarlo en el [BOM](bom.md). En el Ensayo A, cronometrar cuánto aguanta el fusible un bloqueo de 5 s: si corta, pasar a retardado del mismo valor, no subir el valor | [mapa-conectores](mapa-conectores.md) |

## Resueltos

| # | Qué era | Resultado |
|---|---|---|
| V7 | Estado de los contactos de K1: que la seta corte | **Verificado al 15-nov-2026:** la seta se probó y corta el bus de drivers. La medición de continuidad con la seta apretada queda como control periódico, por la erosión de contactos. Ver [protecciones-desacople](../20-electronica/protecciones-desacople.md) |
| V2 | Disipación de Q1 (IRF9540N, 117 mΩ) sin disipador | **No aplica (27-sep-2026).** Q1 quedó puenteado y no se usa. La polaridad inversa se protege con un conector que solo entra en un sentido. Ver [protecciones-desacople](../20-electronica/protecciones-desacople.md) |
| V4 | Márgenes de J1 (12 A nominal) y J4..J7 (3-4 A nominal) | **No aplica (8-oct-2026).** Se sacaron los conectores: batería y drivers van con cable de silicona soldado a la placa. El límite pasa a ser el cable, y lo cubre el fusible. Calibres y fusibles en [mapa-conectores](mapa-conectores.md) |
| V10 | Temperatura del AMS1117 del devkit con el LM2596 en 7,2 V | **No aplica (8-oct-2026).** U2 quedó en 5 V, solo para el ESP32; los servos tienen su propio LM2596 en 7,2 V. El AMS1117 pasa a disipar ~0,45 W (con U2 en 5,4 V y el Schottky, al 15-nov) en lugar de ~0,98 W. Ver [arquitectura-electrica](../20-electronica/arquitectura-electrica.md) |

Fuentes de error posibles en este análisis, que conviene tener presentes al revisar cada punto:

- U1, U4 y U5 usan el símbolo `RF_Switch:MASWSS0136` renombrado a NLAS4157. La numeración de pines
  del símbolo coincide con la del NLAS4157 en SC-88A, pero **hay que verificar que la huella
  `SOT-363_SC-70-6` esté con la misma numeración**. Si no lo estuviera, todo el razonamiento sobre
  B0/B1 cambia.
- La asignación de pines de K1 (símbolo `Relay:RAYEX-L90S`; el relé montado es un SONGLE SLA-12VDC-SL-C) se dedujo resolviendo el espejado del símbolo en
  el esquemático. Conviene confirmar con el multímetro cuál par es la bobina y cuál el contacto NO.
- Los valores nominales de corriente de los conectores son de catálogo genérico; el fabricante real
  que se haya comprado puede diferir.

La advertencia de numeración de pines del símbolo del ESP32 —otro caso del mismo problema— está en
[40-firmware/mapa-gpio.md](../40-firmware/mapa-gpio.md).
