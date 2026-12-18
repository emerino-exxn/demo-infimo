| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-03 | Contexto de seguridad y modelo de amenazas de INFIMO | 0.1 | 18/12/2026 | EXXN | Pendiente: pull request con la plantilla `modelo_amenazas.md` (apartado 4) |

Procedimiento: PSR-01 §2 (SR-1) y §3 (SR-2). Incluye el registro de amenazas (anexo A de PSR-01). Fuente del diseño: «INFIMO. Propuesta de ciberseguridad para CIRCE», versión 1.0 de 17/11/2026 (`docs/propuesta-circe/`, en adelante [PC]).

**Producto:** INFIMO · **Versión del producto:** firmware 4.0 (versión entregada a CIRCE: `4.0.0-dev.218+ff7771f`), hardware revisión 1.2

## 1. Contexto de seguridad (SR-1)

| Punto | Contenido |
| --- | --- |
| a) Ubicación en la red | Subestación eléctrica. El equipo está solo en la red IEC 61850 de la subestación (LAN A y LAN B, con PRP o HSR), común a GOOSE y a la gestión. Se comunica con otros IED (GOOSE) y con los dos clientes del ordenador de gestión de la subestación: la aplicación de gestión y el colector del registro de auditoría ([PC] 2.1) |
| b) Seguridad del entorno | Armarios y salas de la subestación con acceso físico restringido al personal autorizado. El equipo no protege frente a quien tiene acceso físico a su interior (consola UART y JTAG, [PC] 2.4): la seguridad física es necesaria y la aporta la instalación |
| c) Aislamiento | La red IEC 61850 es una LAN de la subestación sin acceso a Internet ni a nada fuera de ella. El ordenador de gestión tiene una interfaz en la red IEC 61850 y otra en la red de gestión del propietario, donde están el servidor de autorización, el SIEM y el puesto del propietario. El equipo y el servidor de autorización nunca hablan entre sí ([PC] 2.1) |
| d) Impacto potencial | Un fallo o un ataque a la protección puede provocar disparos indebidos o la falta de disparo ante un defecto, con daño a equipos de la subestación, interrupción del suministro y riesgo para las personas. Un ataque a la gestión puede cambiar la configuración (CID) o el firmware, o dejar el equipo sin gestionar |
| Supuestos y reparto | El producto protege la gestión del equipo y su firmware. El entorno aporta: el acceso físico restringido, la segmentación de redes, la protección de GOOSE (que viaja en claro), la seguridad del ordenador de gestión y del servidor de autorización (de confianza mientras hay un login o para quien tiene root, [PC] 2.4) y la custodia de las claves del propietario y de la instalación |
| Lo que el diseño espera del entorno | Acceso físico restringido a los equipos; red IEC 61850 cerrada y separada de la red de gestión; cortafuegos entre la red de gestión y el exterior; ordenador de gestión y servidor de autorización con TPM 2.0, bastionados y con acceso restringido; custodia de la clave del propietario; fuente de hora fiable para el servidor y el colector. La guía de seguridad (`docs/guia-seguridad.md`, apartado 3) recoge estas medidas |

## 2. Modelo de amenazas (SR-2)

Ajustado al alcance de la versión 4.0 del firmware y de la solución de [PC]. Las amenazas se identifican con STRIDE.

| Punto | Contenido |
| --- | --- |
| a) Flujos de información | Órdenes y configuración: aplicación de gestión → equipo, por el canal seguro (records cifrados y autenticados). Credenciales: contraseña de la persona → servidor de autorización por HTTPS (TLS 1.3); autorización firmada servidor → aplicación → equipo. Claves y documentos de propiedad: voucher (EXXN), asignación y liberación (propietario) → equipo, firmados. Firmware: paquete firmado por EXXN → aplicación → equipo. Registros: equipo → colector (canal seguro) → archivo y SIEM (syslog sobre TLS). GOOSE: equipo ↔ otros IED, en claro. Diagrama: [PC] figuras «sistema» y «credenciales» |
| b) Límites de confianza | 1) Equipo / red IEC 61850. 2) Red IEC 61850 / ordenador de gestión. 3) Ordenador de gestión / red de gestión / servidor de autorización. 4) Firmware del procesador / elemento seguro ATECC608C. 5) Procesador (gestión) / lógica programable (protección y salidas). 6) Exterior del equipo / interior (UART, JTAG). 7) EXXN (claves de fábrica) / propietario (claves del propietario y de la instalación) |
| c) Procesos | En el equipo: protocolo de gestión y sesiones, verificación de documentos y autorizaciones, actualización de firmware, registro de auditoría, protección en la lógica programable, GOOSE. Fuera: aplicación de gestión, colector, servidor de autorización (login y firma de autorizaciones), herramientas del propietario |
| d) Almacenes de datos | ATECC608C: clave privada del equipo y estado de propiedad (hash de la clave del propietario, claves de los clientes, clave del servidor). Flash del equipo: firmware, CID, registro de auditoría. TPM del ordenador de gestión: claves de la aplicación y del colector. TPM del servidor: clave del servidor. Base de datos del servidor: usuarios, roles y PBKDF2 de las contraseñas. Almacén del propietario: clave del propietario |
| e) Entidades externas | Personas usuarias (roles `viewer`, `operator`, `engineer`), administrador de la instalación, propietario, EXXN como fabricante, otros IED, SIEM, atacante en la red IEC 61850 o en la red de gestión |
| f) Protocolos | Protocolo de gestión propio sobre Ethernet (sin IP), GOOSE, PRP/HSR, HTTPS con TLS 1.3 (aplicación ↔ servidor), syslog sobre TLS (colector → SIEM) |
| g) Puertos físicos externos | LAN A y LAN B (Ethernet). [Confirmar el resto: entradas y salidas de campo, alimentación y cualquier otro conector accesible sin abrir el equipo] |
| h) Conexiones de la placa | Consola UART mediante el puente USB-UART de la placa; JTAG del Zynq; bus entre el Zynq y el ATECC608C [confirmar el tipo de bus y si hay puntos de prueba accesibles] |
| i) Vectores de ataque | Emisor en la red IEC 61850 sin ninguna clave (ve, inyecta, repite, retiene o altera tramas con cualquier MAC); intermediario en la red de gestión; persona con credenciales robadas; ordenador de gestión o servidor comprometidos; paquete de firmware antiguo o manipulado; acceso físico al interior del equipo; compromiso de las claves de EXXN o del propietario |
| j) Amenazas y gravedad | Apartado 3, columna CVSS |
| k) Mitigación o decisión | Apartado 3 |
| l) Problemas de seguridad | Los puntos abiertos de la especificación (INFIMO-05, apartado 4.1) y las amenazas «abiertas» del apartado 3 se registran como Issues: [números] |
| m) Dependencias externas | Componentes de terceros de la SBOM (`registros/componentes-sbom.md`) |

## 3. Registro de amenazas (anexo A de PSR-01)

Gravedad: CVSS 4.0 (PSM-05 §5.1). La puntuación de cada amenaza la fija el equipo en la revisión del modelo, con la calculadora de FIRST, y se anota con su vector. Estado de la mitigación según [PC] cap. 8: «cubierta», «parcial», «abierta» (no mitigada todavía), «entorno» (la cubre la instalación) o «aceptada».

| ID | Descripción | Elemento afectado y vector | STRIDE | CVSS 4.0 | Mitigación o decisión | Estado | Requisito | Issue |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| T-01 | Un tercero se hace pasar por la aplicación de gestión o el colector ante el equipo | Protocolo de gestión, red IEC 61850 | S | [Rellenar] | Handshake SIGMA de autenticación mutua; el equipo solo acepta las claves de cliente que fija la asignación (SHA-256); claves en TPM ([PC] 5.2, 3.1) | Cubierta | RQ-103, RQ-109 | |
| T-02 | Un tercero se hace pasar por el equipo ante los clientes | Protocolo de gestión | S | [Rellenar] | Certificado de dispositivo firmado con la clave de CA de EXXN; clave del equipo en el ATECC608C ([PC] 3.2) | Cubierta | RQ-103, RQ-404 | |
| T-03 | Uso de la contraseña de una persona robada o adivinada | Login en el servidor de autorización | S | [Rellenar] | PBKDF2-HMAC-SHA256 con salt; 10 s tras cada intento fallido; registro de intentos ([PC] 6.3). Falta política de robustez y bloqueo configurable | Parcial | RQ-106, RQ-107, RQ-111 | |
| T-04 | Intermediario entre la aplicación y el servidor de autorización | Red de gestión, HTTPS | S, T | [Rellenar] | TLS 1.3; la aplicación reconoce el servidor por su clave pública ([PC] 6.2) | Cubierta | RQ-301, RQ-401 | |
| T-05 | Modificación, repetición o inyección de tramas de gestión | Red IEC 61850 | T | [Rellenar] | Records AES-128-GCM con número de secuencia y anti-replay; identificador de sesión fijado en el handshake ([PC] 5.3, 5.4) | Cubierta | RQ-301, RQ-302, RQ-310 | |
| T-06 | Instalación por red de un firmware no autorizado | Actualización de firmware | T, E | [Rellenar] | Paquete firmado por EXXN; firma verificada en el elemento seguro antes de escribir; exige el derecho FILEWRITE ([PC] 7.2) | Cubierta | RQ-303, RQ-313 | |
| T-07 | Instalación de una versión anterior y vulnerable del firmware | Actualización de firmware | T | [Rellenar] | Ninguna en el equipo: acepta cualquier versión firmada para su modelo ([PC] 7.2). Queda en el registro de auditoría | Abierta | RQ-320 | |
| T-08 | Ejecución de un firmware programado por JTAG; manipulación del interior del equipo | JTAG, placa | T, E | [Rellenar] | Fuera de alcance de la solución: el arranque no verifica la imagen. Arranque seguro del Zynq previsto. Medida del entorno: acceso físico restringido | Abierta / entorno | RQ-215, RQ-314, RQ-317, RQ-318 | |
| T-09 | Uso de la consola UART sin autenticación (ver estado, cambiar el nivel de log) | Consola UART | I, E | [Rellenar] | Fuera de alcance; versión de producción sin consola prevista ([PC] cap. 8, EDR 2.13). Medida del entorno: acceso físico | Abierta / entorno | RQ-215, RQ-114 | |
| T-10 | Documentos de propiedad falsos o repetidos (voucher, asignación, liberación) | Gestión de la propiedad | S, T | [Rellenar] | Firmas de EXXN y del propietario; un número de secuencia por documento, mayor que el último aceptado ([PC] 4.2, 4.3) | Cubierta | RQ-315, RQ-316 | |
| T-11 | Una sesión ejecuta operaciones para las que su usuario no tiene derecho | Autorización | E | [Rellenar] | Autorización firmada por el servidor, ligada a la sesión; el equipo comprueba el derecho de cada operación ([PC] 5.5) | Cubierta | RQ-201, RQ-202, RQ-216 | |
| T-12 | Uso de una sesión autorizada en un ordenador de gestión desatendido | Ordenador de gestión | E | [Rellenar] | El equipo cierra la sesión tras 60 s sin peticiones; la aplicación no tiene bloqueo propio y la sesión no tiene duración máxima ([PC] cap. 8, CR 2.5) | Parcial | RQ-207, RQ-208 | |
| T-13 | Una persona niega haber hecho una operación | Auditoría | R | [Rellenar] | Registro del usuario firmado para cada operación; auditoría del servidor. Falta hora de calendario en el equipo ([PC] 7.1) | Parcial | RQ-209, RQ-212, RQ-214 | |
| T-14 | Modificación deliberada del registro de auditoría en la flash | Registro de auditoría | T, R | [Rellenar] | CRC por registro, que solo detecta registros dañados; protección prevista ([PC] cap. 8, CR 3.9) | Abierta | RQ-311, RQ-319 | |
| T-15 | Lectura del tráfico de gestión (configuración, CID, ficheros) | Red IEC 61850 | I | [Rellenar] | Records cifrados; ninguna trama en claro lleva un secreto ([PC] 2.2) | Cubierta | RQ-401 | |
| T-16 | Extracción de la clave privada del equipo | ATECC608C | I | [Rellenar] | La clave nace en el ATECC608C y no se puede leer ([PC] cap. 3) | Cubierta | RQ-404 | |
| T-17 | Datos del cliente que quedan en un equipo retirado | Flash y elemento seguro | I | [Rellenar] | La baja y la liberación borran la instalación y el propietario; el borrado completo está previsto ([PC] cap. 8, CR 4.2) | Parcial | RQ-005, RQ-402 | |
| T-18 | Inundación de tramas de gestión o de handshakes | Red IEC 61850 | D | [Rellenar] | 4 slots de sesión, un handshake y un documento por segundo; la protección y GOOSE van en la lógica programable y no se ven afectados ([PC] 5.4, 2.4). Retraso de sesiones nuevas aceptado en una LAN cerrada. Pendiente de medir en placa | Aceptada (riesgo residual) | RQ-701, RQ-702, RQ-703 | |
| T-19 | Agotamiento del ritmo de escritura del registro de auditoría | Registro de auditoría | D, R | [Rellenar] | Créditos de escritura; los eventos que no se guardan se cuentan ([PC] 7.1) | Parcial | RQ-210, RQ-211 | |
| T-20 | Indisponibilidad del servidor de autorización | Servidor de autorización | D | [Rellenar] | Sin servidor, las sesiones nuevas solo tienen VIEW y la función del equipo no cambia. Mecanismo de emergencia pendiente de acordar ([PC] cap. 6) | Parcial | RQ-701 | |
| T-21 | Mensajes GOOSE falsificados o modificados | Red IEC 61850 | S, T | [Rellenar] | Fuera de alcance: GOOSE viaja en claro. Medida del entorno: red IEC 61850 cerrada y segmentada | Entorno | RQ-501 | |
| T-22 | Compromiso de las claves de EXXN (firmware, fabricante, CA de dispositivos) | Claves de fábrica | S, T | [Rellenar] | Custodia según PSM-06: HSM o token, personas autorizadas, registro de firmas, revocación y nueva clave si se compromete | Proceso (PSM-06) | SM-8 | |
| T-23 | Robo de la clave del propietario | Almacén del propietario | S, E | [Rellenar] | Su custodia es del propietario ([PC] cap. 3); la guía de seguridad le indica cómo protegerla | Entorno | RQ-106 | |
| T-24 | Compromiso del ordenador de gestión con un login activo, o del servidor de autorización | Ordenador de gestión, servidor | E | [Rellenar] | Elementos de confianza ([PC] 2.4); claves en TPM. La guía de seguridad pide bastionarlos y restringir su acceso | Entorno | RQ-216 | |
| T-25 | Configuración (CID) alterada en el equipo | Flash, CID | T | [Rellenar] | El CID se valida antes de guardarlo y por su CRC en cada arranque; comprobación con SHA-256 prevista ([PC] cap. 8, CR 3.4) | Parcial | RQ-305, RQ-306 | |
| T-26 | Mensajes de error que revelan información interna | Protocolo de gestión | I | [Rellenar] | Código de resultado de un byte; el detalle va a los logs, que solo recibe el colector ([PC] 2.3) | Cubierta | RQ-309 | |

## 4. Revisión y mantenimiento

El equipo de desarrollo revisa el modelo y confirma que es correcto y que lo entiende en una pull request con la plantilla `.github/PULL_REQUEST_TEMPLATE/modelo_amenazas.md`; en esa revisión se puntúa cada amenaza con CVSS 4.0. Lo realizan los ingenieros HW y SW/FW y lo aprueba el responsable de producto (PSM-02 §3.1). Una vez publicado el producto, se revisa al menos una vez al año con una pull request que actualiza la fecha siguiente, aunque no haya otros cambios (PSR-01 §3.2).

| Rol | Nombre | Fecha |
| --- | --- | --- |
| Realiza | HF, MA | [dd/mm/aaaa] |
| Aprueba | EM | [dd/mm/aaaa] |
| Última revisión del modelo | — | [dd/mm/aaaa] |
