| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-06 | Matriz de trazabilidad de los requisitos de seguridad de INFIMO | 0.1 | 18/12/2026 | EXXN | Se revisa con INFIMO-05 (SR-5) y en cada versión (PSM-05 §5) |

Procedimiento: PSM-01 §5 (SM-1 b), PSD-01 §3, PSVV-01 §2. La crea el responsable de producto y la actualizan los demás roles. Antes de publicar una versión, ningún requisito aplicable puede quedar sin elemento de diseño, implementación y prueba.

- **Requisito y origen:** de la especificación INFIMO-05. Norma = IEC 62443-4-2; Cliente = pliego de REE.
- **Elemento de diseño:** sección de «INFIMO. Propuesta de ciberseguridad para CIRCE» v1.0 ([PC]) o de la guía de seguridad (INFIMO-13).
- **Implementación:** componente y versión. En el repositorio de INFIMO se sustituye por el fichero o la pull request que lo introdujo.
- **Prueba:** identificador del caso de prueba de CIRCE que comprueba el requisito. Lo anota EXXN al recibir el plan y los informes de CIRCE (INFIMO-09, apartado 1).
- **Estado:** pendiente, diseñado, implementado, probado o no aplicable (PSM-01 §5). «Implementado» indica que está en el firmware 4.0.0-dev.218+ff7771f entregado a CIRCE según [PC] cap. 8; pasa a «probado» con el informe de CIRCE.

| Requisito | Origen | Elemento de diseño | Implementación | Prueba | Estado | Observaciones |
| --- | --- | --- | --- | --- | --- | --- |
| RQ-001 | Norma CR 1.5 | [PC] 2.4, 6.5 | — | | pendiente | Revisar el requisito: el equipo no tiene credenciales por defecto y la consola UART no autentica (INFIMO-05 §4.1, punto 2) |
| RQ-002 | Norma CR 7.6 | INFIMO-13 §3 d | Guía 0.2 | Revisión SG-7 | diseñado | Guía en borrador |
| RQ-003 | Norma CR 2.1 · Cliente CiB.1.4 | [PC] 5.5, 6.5 | Firmware 4.0; servidor | | implementado | Falta la tabla de roles en INFIMO-05 (punto 1) |
| RQ-004 | Norma CR 2.1, EDR 3.10 | [PC] 5.5, 7.2 | Firmware 4.0; servidor | | implementado | FILEWRITE solo en el rol `engineer` |
| RQ-005 | Norma CR 4.2 | INFIMO-13 §4 | Guía 0.2 | Revisión SG-7 | diseñado | |
| RQ-006 | Cliente CiB.1.3 | INFIMO-13 §6 | Guía 0.2 | Revisión SG-7 | diseñado | Falta confirmar la cuenta inicial del servidor |
| RQ-007 | Cliente CiB.5.2, CiB.5.3 | INFIMO-08 | — | Revisión | pendiente | SBOM por completar |
| RQ-008 | Cliente CiB.5.1 | PSVV-01 §4 | — | SVV-3 | pendiente | |
| RQ-009 | Cliente CiB.6.1 | PDM-01, PSUM-01, INFIMO-14 | — | Revisión | diseñado | |
| RQ-101 | Norma CR 1.1 · Cliente CiB.1.1 | [PC] 6.3, 5.5 | Servidor; aplicación | | implementado | Cuentas locales de la consola: punto 2 |
| RQ-102 | Norma CR 1.1 RE(1) | [PC] 6.5 | Servidor | | implementado | Confirmar que el servidor no admite cuentas compartidas |
| RQ-103 | Norma CR 1.2 · Cliente CiB.1.1 | [PC] 5.2, 3.2, 6.2 | Firmware 4.0; aplicación; colector | | implementado | |
| RQ-104 | Norma CR 1.3 · Cliente CiB.1.2 | [PC] 6.5 | Servidor | | pendiente | Parcial: falta deshabilitar y habilitar cuentas sin borrarlas |
| RQ-105 | Norma CR 1.4 | [PC] 6.5, 3.1 | Servidor; asignación | | implementado | |
| RQ-106 | Norma CR 1.5 · Cliente CiB.1.1, CiB.1.6 | [PC] cap. 3 | Firmware 4.0; servidor | | pendiente | Parcial: la clave del propietario está en un fichero sin contraseña |
| RQ-107 | Norma CR 1.7 · Cliente CiB.1.5 | [PC] 6.5 | — | | pendiente | No cubierto: el servidor solo rechaza la contraseña vacía |
| RQ-108 | Norma CR 1.8 · Cliente CiB.1.1 | [PC] 3.2, 6.2 | Firmware 4.0; aplicación | | pendiente | Parcial: faltan caducidad y revocación de certificados |
| RQ-109 | Norma CR 1.9 · Cliente CiB.1.1 | [PC] 5.2 | Firmware 4.0; aplicación | | pendiente | Parcial: falta la comprobación de revocación |
| RQ-110 | Norma CR 1.10 | [PC] 6.3 | Servidor; aplicación | | implementado | |
| RQ-111 | Norma CR 1.11 | [PC] 6.3 | Servidor | | pendiente | Parcial: intentos y periodo no configurables |
| RQ-112 | Norma CR 1.12 | — | — | | pendiente | No cubierto |
| RQ-113 | Norma CR 1.14 | [PC] 5.2, 5.3 | Firmware 4.0 | | implementado | |
| RQ-114 | Cliente CiB.1.8, CiB.9.2 | [PC] 2.4 | — | | pendiente | La consola UART no autentica (punto 2) |
| RQ-201 | Norma CR 2.1 · Cliente CiB.1.1 | [PC] 5.5 | Firmware 4.0 | | implementado | |
| RQ-202 | Norma CR 2.1 RE(1) | [PC] 3.1, 5.5 | Firmware 4.0 | | implementado | El colector solo tiene VIEW |
| RQ-203 | Norma CR 2.1 RE(2) · Cliente CiB.1.4 | [PC] 6.5 | Servidor | | pendiente | Confirmar que los derechos de cada rol son configurables |
| RQ-204 | Norma CR 2.2 | — | — | — | no aplicable | INFIMO no tiene interfaces inalámbricas |
| RQ-205 | Norma EDR 2.4 | [PC] 7.2 | Firmware 4.0 | | implementado | |
| RQ-206 | Norma EDR 2.4 RE(1) | [PC] 7.2 | Firmware 4.0 | | implementado | Firma de EXXN |
| RQ-207 | Norma CR 2.5 · Cliente CiB.1.7 | — | — | | pendiente | Parcial: la aplicación no tiene bloqueo propio |
| RQ-208 | Norma CR 2.6 · Cliente CiB.1.7 | [PC] 5.4, 6.4 | Firmware 4.0; aplicación | | implementado | Plazo fijo de 60 s: confirmar que basta frente a «configurable» |
| RQ-209 | Norma CR 2.8 · Cliente CiB.3.1, CiB.3.2 | [PC] 7.1, 6.6 | Firmware 4.0; servidor | | pendiente | CR 2.8 cubierto; revisar los eventos que añade REE (USB, cambio de hora, puertos) |
| RQ-210 | Norma CR 2.9 · Cliente CiB.3.5 | [PC] 7.1 | Firmware 4.0 | | pendiente | Sobrescribe los registros más antiguos, no solo los enviados (C-7) |
| RQ-211 | Norma CR 2.10 | [PC] 7.1 | Firmware 4.0 | | pendiente | Falta la alarma |
| RQ-212 | Norma CR 2.11 · Cliente CiB.3.2 | [PC] 7.1 | Firmware 4.0 | | pendiente | Sin hora de calendario |
| RQ-213 | Norma CR 2.11 RE(1) | — | — | | pendiente | No cubierto |
| RQ-214 | Norma CR 2.12 · Cliente CiB.3.2 | [PC] 7.1, 6.6 | Firmware 4.0; servidor | | pendiente | Parcial |
| RQ-215 | Norma EDR 2.13 · Cliente CiB.9.1 | [PC] 2.4 | — | | pendiente | Previsto: firmware de producción sin consola |
| RQ-216 | Cliente CiB.1.1 | [PC] 5.5, 6.4 | Firmware 4.0 | | implementado | |
| RQ-301 | Norma CR 3.1 | [PC] cap. 5, 6.2 | Firmware 4.0; servidor | | implementado | GOOSE fuera de alcance; el texto del requisito lo incluye: revisar |
| RQ-302 | Norma CR 3.1 RE(1) · Cliente CiB.2.1 | [PC] 5.3 | Firmware 4.0 | | implementado | Igual que RQ-301 |
| RQ-303 | Norma EDR 3.2 · Cliente CiB.5.4 | [PC] 7.2 | Firmware 4.0 | | implementado | |
| RQ-304 | Norma CR 3.3 | [PC] 7.1 | Firmware 4.0 | | pendiente | Parcial: el autotest solo comprueba la interfaz de campo |
| RQ-305 | Norma CR 3.4 | [PC] 7.2 | Firmware 4.0 | | pendiente | Parcial: el CID se comprueba por CRC; la imagen no se comprueba al arrancar |
| RQ-306 | Norma CR 3.4 RE(1) · Cliente CiB.5.4 | [PC] 7.2 | Firmware 4.0 | | pendiente | Falta la autenticidad del CID |
| RQ-307 | Norma CR 3.5 | [PC] 2.3, 4.2 | Firmware 4.0 | | implementado | Confirmar las entradas por USB y consola que cita el requisito |
| RQ-308 | Norma CR 3.6 · Cliente CiB.8.1 | [PC] cap. 8 | Firmware 4.0; lógica programable | | implementado | |
| RQ-309 | Norma CR 3.7 | [PC] 2.3 | Firmware 4.0 | | implementado | |
| RQ-310 | Norma CR 3.8 · Cliente CiB.1.1 | [PC] 5.3, 5.5 | Firmware 4.0 | | implementado | |
| RQ-311 | Norma CR 3.9 · Cliente CiB.3.5 | [PC] 7.1 | Firmware 4.0 | | pendiente | Parcial: solo CRC |
| RQ-312 | Norma EDR 3.10 · Cliente CiB.8.3 | [PC] 7.2 | Firmware 4.0 | | implementado | |
| RQ-313 | Norma EDR 3.10 RE(1) · Cliente CiB.8.3, CiB.10.4 | [PC] 7.2 | Firmware 4.0 | | pendiente | Falta la recuperación ante una actualización interrumpida |
| RQ-314 | Norma EDR 3.11 | — | — | | pendiente | Fuera de alcance de la solución (punto 8) |
| RQ-315 | Norma EDR 3.12 | [PC] cap. 3, 3.2 | Firmware 4.0; fabricación | | implementado | |
| RQ-316 | Norma EDR 3.13 | [PC] 4.2 | Firmware 4.0; ATECC608C | | implementado | |
| RQ-317 | Norma EDR 3.14 · Cliente CiB.8.1, CiB.10.3 | — | — | | pendiente | Previsto: arranque seguro del Zynq |
| RQ-318 | Norma EDR 3.14 RE(1) · Cliente CiB.8.1, CiB.10.3 | — | — | | pendiente | Previsto |
| RQ-319 | Cliente CiB.3.4 | — | — | | pendiente | No cubierto |
| RQ-320 | Cliente CiB.8.2, CiB.10.2 | — | — | | pendiente | No cubierto: el equipo acepta versiones anteriores |
| RQ-401 | Norma CR 4.1 · Cliente CiB.1.1, CiB.2.1 | [PC] 2.2, 5.3, 6.2 | Firmware 4.0; servidor | | implementado | |
| RQ-402 | Norma CR 4.2 | [PC] 4.4 | Firmware 4.0 | | pendiente | Parcial: borrado completo previsto |
| RQ-403 | Norma CR 4.3 · Cliente CiB.1.1 | [PC] 5.1 | Firmware 4.0; servidor; aplicación | | implementado | |
| RQ-404 | Cliente CiB.10.1 | [PC] cap. 3 | ATECC608C; TPM | | implementado | |
| RQ-501 | Norma CR 5.1 | [PC] cap. 2 | Firmware 4.0 | | implementado | La segmentación la aporta la instalación |
| RQ-601 | Norma CR 6.1 | [PC] 7.1 | Firmware 4.0; colector | | implementado | Lee el colector; revisar «usuarios con permiso de lectura» del requisito |
| RQ-602 | Norma CR 6.2 · Cliente CiB.3.3 | [PC] 7.1 | Colector | | implementado | Ajustar el texto del requisito (punto 7) |
| RQ-701 | Norma CR 7.1 | [PC] 2.4 | Firmware 4.0; lógica programable | | implementado | Pendiente de medir en placa |
| RQ-702 | Norma CR 7.1 RE(1) | [PC] 5.4 | Firmware 4.0 | | implementado | Pendiente de medir en placa |
| RQ-703 | Norma CR 7.2 | [PC] 5.4, 7.1 | Firmware 4.0; servidor | | pendiente | Parcial: falta el límite de conexiones del servidor |
| RQ-704 | Norma CR 7.3 · Cliente CiB.7.1 | [PC] 6.1 | Aplicación; colector; servidor | | pendiente | Parcial: copias programadas y remotas no descritas |
| RQ-705 | Norma CR 7.3 RE(1) | — | — | | pendiente | Sin evaluar en [PC] |
| RQ-706 | Norma CR 7.4 · Cliente CiB.8.3, CiB.10.4 | [PC] 4.1 | Firmware 4.0 | | pendiente | Parcial: falta imagen de respaldo |
| RQ-707 | Norma CR 7.6 | [PC] 4.3 | Firmware 4.0 | | implementado | |
| RQ-708 | Norma CR 7.7 · Cliente CiB.4.1, CiB.4.2 | [PC] 2.2, 5.5 | Firmware 4.0 | | pendiente | Parcial: consola y operaciones de prueba |
| RQ-709 | Norma CR 7.8 | [PC] 2.3, 3.2 | Firmware 4.0; aplicación | | implementado | |

Resumen a 18/12/2026: 75 requisitos; 1 no aplicable; 34 implementados; 4 diseñados (documentación); 36 pendientes. Ninguno probado: las pruebas las hace CIRCE. Los pendientes se abren como Issues y se cierran antes de publicar la versión 1.0 (SM-11).
