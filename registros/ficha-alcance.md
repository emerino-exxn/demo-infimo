| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-02 | Ficha de alcance de INFIMO, versión 1.0 | 0.1 | 18/12/2026 | EXXN | Pendiente: asesor de seguridad (JO) y responsable de producto (EM) |

Procedimiento: PSM-05 §3.2 (SM-3, SM-5).

| Dato | Valor |
| --- | --- |
| Producto | INFIMO: equipo, aplicación de gestión, colector, servidor de autorización y herramientas del propietario |
| Versión | 1.0 (firmware 4.x, hardware revisión 1.2) |
| Componentes afectados | Todos |
| Tipo de trabajo | Producto nuevo: aplican todas las prácticas (PSM-05 §3.2) |
| Análisis de seguridad | Contexto y modelo de amenazas, INFIMO-03 (`docs/contexto-y-modelo-amenazas.md`) |

## Decisión sobre cada requisito de IEC 62443-4-1

| Requisito | Aplica / No aplica | Justificación y referencia al análisis |
| --- | --- | --- |
| SM-1 a SM-9 | Aplica | Producto nuevo |
| SM-10 | [Aplica / No aplica] | [Confirmar si algún componente lo ha desarrollado un tercero específicamente para EXXN (diseño de placa, lógica programable, software). Si no hay ninguno: «No aplica: todos los componentes de terceros son productos de catálogo, tratados por SM-9»] |
| SM-11 a SM-13 | Aplica | Producto nuevo |
| SR-1 a SR-5 | Aplica | Producto nuevo; requisitos en INFIMO-05 |
| SD-1 a SD-4 | Aplica | Producto nuevo; diseño en INFIMO-07 |
| SI-1, SI-2 | Aplica | Firmware, lógica programable y software propios |
| SVV-1 a SVV-3 | Aplica | Producto nuevo; las hace CIRCE como responsable de pruebas (INFIMO-09) |
| SVV-4 | Aplica | Producto nuevo con interfaces de red; la hace una organización independiente (INFIMO-09) |
| SVV-5 | Aplica | CIRCE es una organización externa (nombramientos de INFIMO, repositorio de la empresa) |
| DM-1 a DM-6 | Aplica | Producto que se comercializa y recibe soporte (INFIMO-14) |
| SUM-1 a SUM-5 | Aplica | El firmware y el software se actualizan en campo |
| SG-1 a SG-7 | Aplica | Guía de seguridad INFIMO-13 |

No se excluye ninguna práctica entera ni la prueba de penetración, por lo que no hace falta la aprobación del CEO (PSM-05 §3.2, paso 5).

| Rol | Nombre | Fecha |
| --- | --- | --- |
| Aprobado por (asesor de seguridad) | JO | [dd/mm/aaaa] |
| Responsable de producto | EM | [dd/mm/aaaa] |
| CEO (solo en el caso del paso 5) | No aplica | |
