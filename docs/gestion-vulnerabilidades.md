| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-14 | Gestión de vulnerabilidades de INFIMO | 0.1 | 18/12/2026 | EXXN | Pendiente: responsable de producto (PSM-02 §3.1, DM-1) |

Recoge solo los datos de INFIMO. Plazos, criterios y pasos son los de PDM-01 y PSUM-01. Cada problema se registra como Issue privada con la etiqueta «seguridad» y la plantilla `.github/ISSUE_TEMPLATE/problema_seguridad.md`.

**Producto:** INFIMO · **Versión del producto:** firmware 4.0

## 1. Recepción de notificaciones (DM-1)

| Punto | Valor |
| --- | --- |
| Buzón de seguridad (en 5 días laborables: Issue y acuse de recibo) | [dirección del alias de seguridad de la empresa] |
| Personas que lo atienden, al menos dos | EM · JO |
| Clave pública para cifrar | [huella OpenPGP o certificado S/MIME y URL donde se publica] |
| Personas con acceso a las Issues de seguridad (las que PSM-02 asigna a DM-1 a DM-6) | EM, JO, MA, HF y el responsable de pruebas de CIRCE para los problemas que notifique |
| Dónde se publican las instrucciones para notificar | Guía de seguridad (INFIMO-13, apartado 3 g) y web de soporte: [URL] |

Las Issues de seguridad son privadas porque el repositorio de INFIMO es privado. Para notificaciones externas se puede usar además el aviso privado de seguridad de GitHub (Security > Advisories), si se habilita.

## 2. Instrucciones para notificar (PDM-01 §2.2)

Se publican junto al buzón, en la guía de seguridad y en la web, y se entregan a cada persona del equipo al nombrarla.

| Punto | Contenido |
| --- | --- |
| a) Información que facilitar | Versión de firmware y de la aplicación, descripción, pasos para reproducir y efecto observado |
| b) Confidencialidad | Issues privadas; intercambio cifrado con la clave pública si se pide |
| c) Comunicación con quien notifica | Acuse de recibo en 5 días laborables, resultado de la revisión en 10 días laborables y el aviso antes de publicarlo |
| d) Plazo de notificación interna de un problema en una versión publicada | El mismo día laborable en que se detecta, abriendo la Issue |
| e) Vulnerabilidades de componentes de terceros halladas internamente | Se notifican al proveedor (por ejemplo, Microchip o AMD) y no se divulgan antes que él, salvo que ya sean públicas |

## 3. Versiones con soporte

| Versión | Fecha de publicación | Fin de soporte | Observaciones |
| --- | --- | --- | --- |
| 1.0 | [dd/mm/aaaa] | [publicación + 5 años] | Primera versión comercial. La 4.0.0-dev entregada a CIRCE es una versión de evaluación, no comercializada |

## 4. Avisos a los usuarios (DM-5)

| Punto | Valor |
| --- | --- |
| Lista de correo de clientes, integradores y propietarios | [referencia; al menos REE] |
| Web de soporte | [URL] |

## 5. Notificación a las autoridades (CRA, artículo 14; PDM-01 §7)

| Punto | Valor |
| --- | --- |
| ¿Se comercializa en la UE? | Sí |
| Estados miembros donde está disponible (para la alerta temprana) | España [ampliar si se suministra en otros] |
| Suplente del responsable de producto, designado por escrito | [nombre y fecha de designación] |
| Cuenta en la plataforma única de notificación de ENISA | [referencia de la cuenta de EXXN] |

## 6. Componentes de los que depende (SUM-3)

Tabla de compatibilidad con las actualizaciones de seguridad de los componentes y plataformas de los que depende la solución (PSUM-01 §4). Se revisa en la vigilancia de vulnerabilidades de PSM-04.

| Componente | Producto afectado | Actualización | Compatible | Medidas si no se aprueba |
| --- | --- | --- | --- | --- |
| Sistema operativo del ordenador de gestión [confirmar: Windows o Linux y versión] | Aplicación de gestión y colector | [Cada actualización de seguridad] | [Sí / No / No probada] | [Rellenar] |
| Sistema operativo del servidor de autorización [confirmar distribución Linux y versión] | Servidor de autorización | [Rellenar] | [Rellenar] | [Rellenar] |
| Biblioteca TLS del servidor y de la aplicación [confirmar] | Servidor y aplicación | [Rellenar] | [Rellenar] | [Rellenar] |
