| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-11 | Integridad de ficheros y registro de entregas de INFIMO | 0.1 | 18/12/2026 | EXXN | Responsable de producto (PSM-05 §2) |

Procedimiento: PSM-05 §4 (SM-6). El registro de compilación y el de grabación por número de serie están en el repositorio de la empresa (PSM-03 §5).

## 1. Inventario de ficheros y mecanismo de integridad

| Fichero | Tipo | Mecanismo de integridad | Dónde se verifica |
| --- | --- | --- | --- |
| Paquete de firmware del equipo (imagen y modelo) | Firmware | Firma ECDSA P-256 de EXXN con la clave de firmware ([PC] 7.2) | En el equipo, en el elemento seguro, antes de escribir nada |
| Configuración de la lógica programable (bitstream) | Lógica programable | [confirmar: va dentro del paquete de firmware firmado] | En el equipo, con el paquete |
| CID | Configuración | Validación antes de guardarlo y CRC en cada arranque; SHA-256 previsto | En el equipo |
| Instalador de la aplicación de gestión y del colector | Software de PC | [Firma de código o hash SHA-256] | Por quien instala, antes de instalar |
| Paquete del servidor de autorización | Software de servidor | [Firma de código o hash SHA-256] | Por quien instala |
| Herramientas del propietario (`infimoadmin`) | Software de PC | Hash SHA-256 | Por quien instala |
| Guía de seguridad y manuales | Documentos | Hash SHA-256 | Por quien los recibe |

El hash se comunica por un canal distinto del que lleva el fichero. La firma de firmware y software sigue PSM-06.

## 2. Registro de entregas

| Fecha | Nombre | Versión | Hash SHA-256 | Destinatario | Responsable |
| --- | --- | --- | --- | --- | --- |
| [dd/mm/aaaa] | Unidad INFIMO-I nº de serie 0123485F3BB6240201 | Firmware 4.0.0-dev.218+ff7771f, hardware rev. 1.2 | [hash del firmware de entrega] | CIRCE (evaluación) | [Rellenar] |
| 17/11/2026 | Propuesta de ciberseguridad para CIRCE, edición de la solución (PDF) | 1.0 | [hash del PDF enviado] | CIRCE | [Rellenar] |
| [dd/mm/aaaa] | Paquete de firmware de la solución (actualización P5), herramientas y CID de pruebas `CIRCE-EVAL.CID` | [versiones] | [hashes] | CIRCE | [Rellenar] |
