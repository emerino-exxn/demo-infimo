# demo-infimo

> **REPOSITORIO DE ENSAYO (DEMO).** Contiene datos de ejemplo. No es evidencia real de EXXN Engineering, AI And Telecom, S.L. y no debe presentarse al auditor como tal. Sirve para ensayar la presentación de las evidencias de SM-1 de IEC 62443-4-1 y para probar la configuración de GitHub.

Producto de ejemplo: INFIMO, dispositivo de protección y maniobra IEC 61850.

## Estructura

| Carpeta | Contenido | Punto de SM-1 |
| --- | --- | --- |
| `firmware/` | Código fuente y scripts de compilación | a) |
| `fpga/` | Descripciones del diseño, restricciones y proyecto de síntesis | a) |
| `hardware/` | Esquemáticos y diseño de la placa | a) |
| `bom/` | Lista de materiales | a) |
| `herramientas/` | Herramientas de desarrollo con su versión | a) |
| `docs/` | Especificación, diseño y reglas de codificación | b), c) |
| `registros/` | Matriz de trazabilidad, plan e informes de pruebas, aprobaciones | b), d), e) |
| `.github/` | Plantillas de Issue y de pull request | a), e) |

Cada versión publicada se fija con una etiqueta (por ejemplo `v0.1.0-demo`). Todo cambio parte de una Issue, va en una rama propia y se integra con una pull request revisada por otra persona (PSM-01 §4 y §8).
