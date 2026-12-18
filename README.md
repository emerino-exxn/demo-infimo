# INFIMO · Documentación de ciberseguridad (IEC 62443-4-1, IEC 62443-4-2 y CRA)

INFIMO es un dispositivo de protección y maniobra IEC 61850 de EXXN Engineering, AI And Telecom, S.L. Este contenido se integra en el repositorio de desarrollo de INFIMO y recoge los registros que el proceso de desarrollo seguro de la empresa (SDLP y procedimientos de la serie, en el repositorio de la empresa) exige por producto. Es la evidencia de aplicación del proceso que se presenta en la certificación IEC 62443-4-1 y la documentación de producto para IEC 62443-4-2.

El código, la lógica programable, el diseño de hardware, la lista de materiales y las herramientas con su versión están en las carpetas del repositorio de desarrollo (PSM-01 §4).

## Estructura

| Ruta | Registro | Código | Procedimiento | Requisito 4-1 |
| --- | --- | --- | --- | --- |
| `docs/especificacion-requisitos.md` | Especificación de requisitos de seguridad, alcance, SL-C y periodo de soporte | INFIMO-05 | PSR-01 §4, PSM-01 §9 | SR-3, SR-4, SM-1 b, SM-1 f |
| `docs/contexto-y-modelo-amenazas.md` | Contexto de seguridad, modelo y registro de amenazas | INFIMO-03 | PSR-01 §2, §3 | SR-1, SR-2 |
| `docs/diseno-seguro.md` | Diagrama, interfaces, defensa en profundidad y buenas prácticas | INFIMO-07 | PSD-01 | SD-1, SD-2, SD-4 |
| `docs/propuesta-circe/` | Diseño detallado de la solución de ciberseguridad (documento para CIRCE, v1.0) | [PC] | PSD-01 | SD-1, SD-2 |
| `docs/reglas-codificacion.md` | Lenguajes, normas y análisis estático aplicables | | PSI-01 | SI-1, SI-2 |
| `docs/guia-seguridad.md` | Guía de seguridad | INFIMO-13 | PSG-01 | SG-1 a SG-6, SM-1 f |
| `docs/gestion-vulnerabilidades.md` | Buzón, instrucciones para notificar, avisos, CRA art. 14 y compatibilidad | INFIMO-14 | PDM-01, PSUM-01 §4 | DM-1, DM-5, SUM-3 |
| `registros/ficha-alcance.md` | Ficha de alcance | INFIMO-02 | PSM-05 §3.2 | SM-3, SM-5 |
| `registros/matriz-trazabilidad.md` | Requisitos, diseño, implementación y prueba | INFIMO-06 | PSM-01 §5 | SM-1 b |
| `registros/componentes-sbom.md` | SBOM y evaluación de componentes | INFIMO-08 | PSM-04 | SM-9, SM-10 |
| `registros/plan-pruebas.md` | Plan de pruebas de seguridad y reparto con CIRCE | INFIMO-09 | PSVV-01 | SVV-1 a SVV-5 |
| `registros/pruebas/` | Casos, informes de CIRCE e informe de penetración (acceso restringido) | INFIMO-10 | PSVV-01 §7 | SVV-1 a SVV-4 |
| `registros/integridad-entregas.md` | Inventario de ficheros con su mecanismo de integridad y registro de entregas | INFIMO-11 | PSM-05 §4 | SM-6 |
| `registros/aprobaciones.md` | Resumen de las aprobaciones de cada registro | | PSM-01 §8 | SM-1 e |
| `.github/` | Plantillas de Issue y de pull request de cada revisión | | PSM-01 §4, PSR-01, PSD-01, PSI-01, PSG-01, PDM-01 | SM-1 a, SR-5, SD-3, SI-1, SG-7, DM-1 |

Los registros de INFIMO que contienen datos personales, claves o información del entorno (nombramientos, claves de firma, registros de compilación y grabación) están en el repositorio de la empresa.

## Reglas

- Todo cambio parte de una Issue, va en una rama propia y se integra con una pull request revisada por otra persona (PSM-01 §4). Las revisiones de requisitos, modelo de amenazas, diseño, código y documentación usan su plantilla de `.github/PULL_REQUEST_TEMPLATE/`.
- Cada problema de seguridad es una Issue privada con la etiqueta «seguridad» (PDM-01).
- Cada versión publicada se fija con una etiqueta que incluye estos registros.
- Las remisiones entre documentos se hacen por código y apartado (SDLP §6).
