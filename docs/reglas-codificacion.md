# Normas de codificación y análisis estático de INFIMO (SI-1, SI-2)

Las normas de codificación segura son las de PSI-01 §3 (SEI CERT C y C++, construcciones prohibidas y a evitar por lenguaje, validación de entradas y tratamiento de errores). Las herramientas de análisis estático y su ajuste mínimo son las de PSI-01 §4. Este fichero no las repite: dice qué lenguajes usa INFIMO, dónde está la configuración de cada herramienta y cómo se lanza.

| Parte de INFIMO | Lenguaje | Norma (PSI-01 §3) | Herramienta y ajuste (PSI-01 §4) | Configuración en el repositorio | Se lanza en |
| --- | --- | --- | --- | --- | --- |
| Firmware del procesador | C [confirmar C++] | SEI CERT C; tabla 3.1 | Cppcheck y clang-tidy con comprobaciones CERT; avisos del compilador `-Wall -Wextra` | [ruta del fichero de configuración] | Cada pull request, en la máquina de compilación |
| Lógica programable | [confirmar Verilog o VHDL] | Tabla 3.1, descripción de hardware | Verilator `--lint-only -Wall` [o la herramienta equivalente para VHDL, que se añade a PSI-01 §4] | [ruta] | Cada pull request |
| Herramientas (`tools/infimoadmin`, `tools/infimocollect`, `tools/authserver`) | Python | Tabla 3.1, Python | Bandit sobre todo el código Python | [ruta] | Cada pull request |
| Aplicación de gestión | [confirmar lenguaje] | [Si no está en PSI-01 §3, añadir su fila antes de integrar más código] | [Herramienta] | [ruta] | Cada pull request |

## Cómo se obtiene la evidencia

- **De cada cambio (SI-1):** la pull request muestra la lista de revisión de la plantilla `.github/PULL_REQUEST_TEMPLATE/codigo.md` marcada por un revisor distinto del autor, y la comprobación automática del análisis estático en verde. GitHub impide integrar si falla (regla de protección de la rama principal con «Require status checks to pass»).
- **De cada versión (SI-1):** el informe del análisis estático de todo el código de la versión se guarda en `registros/analisis-estatico/<versión>/`, junto a la etiqueta.
- **Problemas:** cada aviso de seguridad no justificado se abre como Issue con la etiqueta «seguridad» (PDM-01).
