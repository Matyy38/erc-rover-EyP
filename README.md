---
titulo: Rover ERC — subsistema de Electrónica y Potencia
estado: vigente
fecha: 2026-12-26
fuente: migracion.md (árbol y mapeo de los cuatro documentos fuente)
---

# Rover ERC — Electrónica y Potencia

Documentación del subsistema de Electrónica y Potencia del rover del European Rover Challenge
(IEEE ITBA I+D). Dos frentes: el **rover final** (40 a 50 kg, bus de 24 V, swerve de 4 ruedas) y el
**modelo a escala** (λ = 0,5), que es un instrumento de medición para cerrar la especificación de motores sin comprar
motores de tamaño real a ciegas.

**Empezá por [00-contexto/00-contexto-maestro.md](00-contexto/00-contexto-maestro.md).** Tiene el
estado, los conflictos abiertos y el mapa.

---

## Árbol

```
rover-erc/
├── README.md
├── CLAUDE.md
├── 00-contexto/
│   ├── 00-contexto-maestro.md
│   ├── 01-alcance-y-fronteras.md
│   ├── 02-filosofia-de-diseno.md
│   ├── 03-conflictos-abiertos.md
│   ├── 04-decisiones-descartadas.md
│   └── 05-principios-transversales.md
├── 10-rover-final/
│   ├── 10-locomocion/
│   │   ├── requisitos-motor.md
│   │   └── candidatos-motores.md
│   └── 20-potencia/
│       ├── presupuesto-corriente.md
│       ├── cableado-y-protecciones.md
│       └── electronica-direccion.md
├── 20-modelo-escala/
│   ├── 00-estado-actual.md
│   ├── 10-metodologia-similitud.md
│   ├── 20-electronica/
│   │   ├── arquitectura-electrica.md
│   │   ├── encoders-pcnt.md
│   │   ├── drivers-bts7960.md
│   │   ├── direccion-swerve-servos.md
│   │   ├── sensado-corriente.md
│   │   ├── protecciones-desacople.md
│   │   ├── tmcs1126-datasheet.pdf
│   │   └── PCNT_ESP32_Guia_Rover.pdf
│   ├── 30-pcb/
│   │   ├── especificacion.md
│   │   ├── decisiones-layout.md
│   │   ├── mapa-conectores.md
│   │   ├── bom.md
│   │   └── pendientes-de-verificacion.md
│   ├── 40-firmware/
│   │   ├── mapa-gpio.md
│   │   ├── reglas-de-codigo.md
│   │   ├── Rover_Ensayos/
│   │   ├── Rover_Ensayos_Lazo/
│   │   ├── Rover_Swerve_Circular/
│   │   ├── Motores_Teclado/
│   │   ├── pcnt/
│   │   ├── test-ads1115/
│   │   ├── test-mpu6050/
│   │   ├── mpu6050_simple/
│   │   └── (otros sketches: ver la tabla de abajo)
│   └── 50-ensayos/
│       ├── instrumentacion.md
│       ├── plan-de-ensayos.md
│       ├── resultados-ensayos.md
│       └── arena_*.csv         (registros de las corridas en arena)
├── 30-componentes/
├── 40-proveedores-costos/
├── Datasheet/              (hoja de datos del BTS7960)
├── 90-archivo/
│   ├── analisis-sensado-superado.md
│   ├── metodologia-similitud-5-5-kg.md
│   ├── plan-de-ensayos-rev2.md
│   ├── migracion-2026-09-16.md
│   └── fuentes-originales/
├── audiovisual-presentacion/
└── pcb_V1/
```

---

## Índice

### 00-contexto

| Archivo | Qué tiene |
|---|---|
| [00-contexto-maestro.md](00-contexto/00-contexto-maestro.md) | Documento raíz: estado de los dos frentes, conflictos abiertos, instrumentación, próximos pasos y mapa del repo. |
| [01-alcance-y-fronteras.md](00-contexto/01-alcance-y-fronteras.md) | Qué entra y qué no en el subsistema, con la tabla de interfaces con Mecánica. |
| [02-filosofia-de-diseno.md](00-contexto/02-filosofia-de-diseno.md) | Las reglas no negociables y dónde se aplica cada una. |
| [03-conflictos-abiertos.md](00-contexto/03-conflictos-abiertos.md) | Los dos conflictos que bloquean decisiones, el del diámetro ya cerrado y la lista de preguntas a Mecánica. |
| [04-decisiones-descartadas.md](00-contexto/04-decisiones-descartadas.md) | Tabla única de lo que se evaluó y no quedó, con el motivo. |
| [05-principios-transversales.md](00-contexto/05-principios-transversales.md) | Las catorce reglas ganadas en el proyecto que aplican más allá de su caso. |

### 10-rover-final

| Archivo | Qué tiene |
|---|---|
| [10-locomocion/requisitos-motor.md](10-rover-final/10-locomocion/requisitos-motor.md) | Torque continuo a 30° sostenidos, velocidad y potencia por rueda; choque con el μ; implicancias eléctricas. |
| [10-locomocion/candidatos-motores.md](10-rover-final/10-locomocion/candidatos-motores.md) | Estado por candidato, criterio de reducción y criterio de búsqueda del reemplazo. |
| [20-potencia/presupuesto-corriente.md](10-rover-final/20-potencia/presupuesto-corriente.md) | Del torque medido a la corriente de la PDB: escenarios, techo de tracción, potencia continua. |
| [20-potencia/cableado-y-protecciones.md](10-rover-final/20-potencia/cableado-y-protecciones.md) | Calibres, fusibles y la cadena conector-fusible-cable del rover final. |
| [20-potencia/electronica-direccion.md](10-rover-final/20-potencia/electronica-direccion.md) | Driver de los NEMA 23 de dirección: análisis del MKS SERVO57D, viabilidad de uno propio con ESP32-C3 y TMC5160, nodo CAN por rueda con AS5600, riesgos y pendientes. |

### 20-modelo-escala

| Archivo | Qué tiene |
|---|---|
| [00-estado-actual.md](20-modelo-escala/00-estado-actual.md) | Estado de validación de la placa por bloque y cambios confirmados respecto del PDF. |
| [10-metodologia-similitud.md](20-modelo-escala/10-metodologia-similitud.md) | λ = 0,5, masa objetivo y lastre, centro de masa y reparto de carga, y qué valida el modelo. |
| [20-electronica/arquitectura-electrica.md](20-modelo-escala/20-electronica/arquitectura-electrica.md) | Cadena de potencia, rieles y presupuesto del riel de 3,3 V. |
| [20-electronica/encoders-pcnt.md](20-modelo-escala/20-electronica/encoders-pcnt.md) | Acondicionamiento de los ocho canales y uso del periférico PCNT. |
| [20-electronica/drivers-bts7960.md](20-modelo-escala/20-electronica/drivers-bts7960.md) | Habilitaciones, estado del canal 4 en el arranque (V1) y desacople local. |
| [20-electronica/direccion-swerve-servos.md](20-modelo-escala/20-electronica/direccion-swerve-servos.md) | Margen del riel de servos (V3), el PTC único y el estado en el arranque. |
| [20-electronica/sensado-corriente.md](20-modelo-escala/20-electronica/sensado-corriente.md) | TMCS1126B4: qué mide, rango, acondicionamiento, umbral de OC (V9) y calibración. ACS712, descartado por ahora. |
| [20-electronica/protecciones-desacople.md](20-modelo-escala/20-electronica/protecciones-desacople.md) | Capas de protección, polaridad inversa (V2), TVS (V5, V6), inrush del relé (V7). |
| [20-electronica/tmcs1126-datasheet.pdf](20-modelo-escala/20-electronica/tmcs1126-datasheet.pdf) | Hoja de datos del TMCS1126 (SBOSAF3D). |
| [20-electronica/PCNT_ESP32_Guia_Rover.pdf](20-modelo-escala/20-electronica/PCNT_ESP32_Guia_Rover.pdf) | Guía de uso del periférico PCNT del ESP32 para los encoders. |
| [30-pcb/especificacion.md](20-modelo-escala/30-pcb/especificacion.md) | Datos generales, corrientes de diseño y anchos de pista. |
| [30-pcb/decisiones-layout.md](20-modelo-escala/30-pcb/decisiones-layout.md) | Masas en estrella, ruteo del TMCS1126, potencia, analógico y mecánica. |
| [30-pcb/mapa-conectores.md](20-modelo-escala/30-pcb/mapa-conectores.md) | Tabla completa de J1 a J19, calibre y fusible del cable soldado en J1 y J4..J7, y convenciones de cableado. |
| [30-pcb/bom.md](20-modelo-escala/30-pcb/bom.md) | Lista por referencia, ítems sin valor definido y compras fuera de placa. |
| [30-pcb/pendientes-de-verificacion.md](20-modelo-escala/30-pcb/pendientes-de-verificacion.md) | Los catorce puntos V1 a V14, cómo se confirma cada uno y dónde se discute. |
| [40-firmware/mapa-gpio.md](20-modelo-escala/40-firmware/mapa-gpio.md) | **Fuente única de verdad del pinout**, con la estrategia de arranque seguro. |
| [40-firmware/reglas-de-codigo.md](20-modelo-escala/40-firmware/reglas-de-codigo.md) | **Reglas para todo código nuevo o modificado**: comentado, simple, sin sobreingeniería, para nivel Arduino básico, modular y fácil de diagnosticar. |
| [40-firmware/Rover_Ensayos/](20-modelo-escala/40-firmware/Rover_Ensayos/Rover_Ensayos.ino) | **Firmware de los ensayos** (dic): manejo por WiFi, encoders, inclinación, corriente, registro a CSV y rampa lenta. |
| [40-firmware/Rover_Ensayos_Lazo/](20-modelo-escala/40-firmware/Rover_Ensayos_Lazo/Rover_Ensayos_Lazo.ino) | El anterior más lazo de velocidad por rueda, apagado al encender. En los ensayos de torque va apagado. |
| [40-firmware/Rover_Swerve_Circular/](20-modelo-escala/40-firmware/Rover_Swerve_Circular/Rover_Swerve_Circular.ino) | Manejo por WiFi sin lo de ensayos: rumbo por selector circular, giro en marcha, 4WS y alineación de servos. |
| [40-firmware/test-ads1115/](20-modelo-escala/40-firmware/test-ads1115/test-ads1115.ino) | Prueba simple del ADS1115: escaneo I2C y tensión de los cuatro canales cada 0,5 s. |
| [40-firmware/test-mpu6050/](20-modelo-escala/40-firmware/test-mpu6050/test-mpu6050.ino) | Prueba del MPU6050: escaneo I2C, prueba estática con pasa / no pasa, ángulos a 100 Hz. |
| [40-firmware/mpu6050_simple/](20-modelo-escala/40-firmware/mpu6050_simple/mpu6050_simple.ino) | Prueba mínima del MPU6050; es la que anda en la placa (al 15-nov). |
| [40-firmware/Motores_Teclado/](20-modelo-escala/40-firmware/Motores_Teclado/Motores_Teclado.ino) | Los 4 BTS7960 desde el monitor serie, con telemetría de los 4 encoders por PCNT. Es con la que se validaron los motores (al 15-nov). |
| [40-firmware/pcnt/](20-modelo-escala/40-firmware/pcnt/) | Ejemplos del periférico PCNT, de interrupciones a cuatro ruedas (Ej0 a Ej5). |
| Otros en `40-firmware/` | **Versiones previas del manejo por WiFi:** `Rover_WebControl`, `Rover_Swerve8`, `Rover_Swerve8_Memoria`. **Pruebas sueltas:** `Motores_Adelante` (4 motores a PWM fijo), `Servos_Teclado` y `Test_Servos-20261203T214720Z-1-001` (servos), `leer-corriente-vbat-ads1115` y `leer-corriente-vbat-esp32` (comparación de los dos ADC), `Test_Motors`, `mpu6050_prueba`, `prueba1_acs`. Se dejan como están. |
| [50-ensayos/instrumentacion.md](20-modelo-escala/50-ensayos/instrumentacion.md) | Cadena de medición, tiro en barra, instrumento externo y riesgos de medición. |
| [50-ensayos/plan-de-ensayos.md](20-modelo-escala/50-ensayos/plan-de-ensayos.md) | Plan vigente (rev. 3.0): secuencia, criterios de aprobación, firmware y próximos pasos. |
| [50-ensayos/resultados-ensayos.md](20-modelo-escala/50-ensayos/resultados-ensayos.md) | Resultados medidos. Ensayos preliminares en arena (dic-2026): torque por tramo, estimación para el rover real, fallas observadas y qué repetir. |

### Carpetas por llenar y archivo

| Archivo | Qué tiene |
|---|---|
| [30-componentes/README.md](30-componentes/README.md) | Ficha por componente y enlaces a hojas de datos. Vacía. |
| [40-proveedores-costos/README.md](40-proveedores-costos/README.md) | Proveedores y costos de importación. Vacía. |
| [90-archivo/README.md](90-archivo/README.md) | Versiones superadas y ramas muertas. **No usar como fuente.** |
| [90-archivo/analisis-sensado-superado.md](90-archivo/analisis-sensado-superado.md) | El análisis que suponía que el TMCS1126 medía el total de la PDB, con su nota de trazabilidad. |
| [90-archivo/metodologia-similitud-5-5-kg.md](90-archivo/metodologia-similitud-5-5-kg.md) | Escala con λ = 0,371 y 5,5 kg, superada por λ = 0,5. |
| [90-archivo/plan-de-ensayos-rev2.md](90-archivo/plan-de-ensayos-rev2.md) | Plan de ensayos anterior, superado por la rev. 3.0. |
| [90-archivo/migracion-2026-09-16.md](90-archivo/migracion-2026-09-16.md) | Plan con el que se armó este árbol a partir de los cuatro documentos fuente. |
| [90-archivo/fuentes-originales/README.md](90-archivo/fuentes-originales/README.md) | Los cuatro documentos previos a la migración, sin tocar. |

### Material para el equipo

| Archivo | Qué tiene |
|---|---|
| [audiovisual-presentacion/guia-ingreso-EyP-2026-09.docx](audiovisual-presentacion/guia-ingreso-EyP-2026-09.docx) | Guía de ingreso: resumen del repo para ponerse al día. Corte al 28-sep-2026; si no coincide con el repo, manda el repo. |
| [audiovisual-presentacion/presentacion-ingreso-EyP-2026-09.pptx](audiovisual-presentacion/presentacion-ingreso-EyP-2026-09.pptx) | Presentación de ingreso al subsistema. |
| [pcb_V1/](pcb_V1/) | Proyecto de KiCad de la placa del modelo, para descargar. El análisis está en `20-modelo-escala/`. |

---

## Reglas de trabajo sobre el repo

- **El mapa de GPIO es fuente única de verdad.** Si una tabla de pines aparece en otro archivo, ese
  archivo enlaza al mapa, no lo copia.
- **Los puntos V1 a V14 son hipótesis, no defectos.** Al cerrar uno, se actualiza su fila con el
  resultado de la medición.
- **La placa ya está fabricada y soldada.** Toda propuesta de cambio dice si es un corte y un puente,
  un componente a reemplazar, o un rediseño.
- **Los archivos de KiCad están en `pcb_V1/` para descargar.** Lo que salió de analizarlos está
  asentado en markdown: los datos se buscan ahí.
- **Cada dato técnico tiene un solo dueño.** El contexto maestro es un índice de estado: resume y
  enlaza, no copia números. Si hay diferencia, manda el archivo de detalle.
- **`90-archivo/` es historia.** No se usa como fuente.

## Convenciones

- Contenido en español. Nombres de archivo en minúscula, sin tildes ni espacios, con guiones.
- Carpetas numeradas para forzar orden de lectura.
- Frontmatter YAML con `titulo`, `estado`, `fecha` y `fuente` en cada archivo.
- Enlaces markdown relativos, nunca wikilinks.
- Entre 40 y 400 líneas por archivo de contenido. Por debajo de 40, fusionar con el contiguo.
- **Los archivos de KiCad se versionan en `pcb_V1/` solo para descarga.** Lo que sale de
  analizarlos se documenta en markdown.
- Registro de decisiones = tabla de descartados, no ADR formales.
- Dentro de tablas, decimales en texto plano con coma. LaTeX solo fuera de tablas.
