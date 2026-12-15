# Especificación de INFIMO (DEMO)

| Campo | Valor |
| --- | --- |
| Versión del documento | 0.1 (ejemplo) |
| Fecha de fin de soporte | Cinco años desde la comercialización (ejemplo) |

## Descripción y uso previsto
INFIMO es un dispositivo de protección y maniobra para subestaciones eléctricas, con interfaz IEC 61850, que se administra con una aplicación de gestión por Ethernet.

## Requisitos
| Identificador | Tipo | Requisito |
| --- | --- | --- |
| REQ-001 | Funcional | El dispositivo abre el interruptor cuando la corriente supera el umbral configurado |
| REQ-002 | Seguridad | El dispositivo solo acepta comandos de gestión de un usuario autenticado |
| REQ-003 | Seguridad | El firmware solo se instala si su firma es válida |
| REQ-004 | Seguridad | Los eventos de seguridad se anotan en un registro de auditoría |
