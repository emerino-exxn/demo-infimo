| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-05 | Especificación de requisitos de seguridad de INFIMO | 0.2 | 18/12/2026 | EXXN | Pendiente: revisión SR-5 en pull request (apartado 4) |

Procedimiento: PSR-01 §4 y §5 (SR-3, SR-4, SR-5). Los requisitos uno a uno, con su diseño, implementación y prueba, se siguen en la matriz de trazabilidad (`registros/matriz-trazabilidad.md`, PSM-01 §5).

| Versión | Fecha | Cambio |
| --- | --- | --- |
| 0.1 | 17/12/2026 | Tablas de requisitos de IEC 62443-4-2 y del pliego de REE |
| 0.2 | 18/12/2026 | Alcance y límites, SL-C por FR, requisitos por momento del ciclo de vida, periodo de soporte y puntos abiertos para la revisión. RQ-204 pasa a «no aplicable» |

## 0. Producto, alcance y nivel de seguridad

### 0.1. Descripción y uso previsto
INFIMO es un dispositivo de protección y maniobra para subestaciones eléctricas, con interfaz IEC 61850. Se gestiona por la red IEC 61850 (LAN A y LAN B, con PRP o HSR) mediante un protocolo de gestión propio sobre Ethernet, sin pila IP, desde la aplicación de gestión del ordenador de gestión de la subestación. El diseño de la solución de ciberseguridad está en el documento «INFIMO. Propuesta de ciberseguridad para CIRCE», versión 1.0 de 17/11/2026 (`docs/propuesta-circe/`, en adelante [PC]).

### 0.2. Alcance y límites (SR-4)

| Alcance | Contenido |
| --- | --- |
| Físico | Equipo INFIMO-I (hardware revisión 1.2): placa con SoC Zynq-7010 (procesador y lógica programable) y elemento seguro ATECC608C; puertos Ethernet LAN A y LAN B; consola UART (puente USB-UART de la placa) y JTAG, accesibles solo abriendo el equipo [confirmar el resto de puertos físicos: entradas y salidas de campo, alimentación] |
| Lógico | Firmware del equipo (gestión, ciberseguridad, registro de auditoría, actualización), lógica programable de protección, protocolo de gestión, y los componentes de software de la solución que suministra EXXN: aplicación de gestión, colector del registro de auditoría, servidor de autorización y herramientas del propietario ([PC] cap. 1 y 2) |
| Fuera de alcance, con motivo | GOOSE y la supervisión de PRP/HSR viajan sin protección criptográfica: la solución protege la gestión y el firmware ([PC] 2.4). El sistema operativo y el TPM de los ordenadores del cliente (ordenador de gestión y servidor de autorización), el SIEM y la segmentación de las redes, que aporta la instalación. La herramienta `tools/infimoadmin/update_unit.py`, de uso único en la evaluación, que no forma parte de la solución |

### 0.3. Nivel de seguridad de capacidad (SL-C)
Tipo de componente según IEC 62443-4-2: **dispositivo embebido** (CR y EDR). La aplicación de gestión, el colector y el servidor de autorización son aplicaciones de software (SAR) que completan la solución [confirmar con ALTER si entran en el componente que se certifica o se tratan como componentes de apoyo].

| Requisito fundamental (FR) | SL-C objetivo | Justificación |
| --- | --- | --- |
| FR 1 Control de identificación y autenticación | 2 | Subestación de transporte: atacante intencionado con medios simples (pliego de REE e IEC 62443-3-3 de la instalación) |
| FR 2 Control de uso | 2 | Igual que FR 1 |
| FR 3 Integridad del sistema | 2 | Igual que FR 1. La integridad de la protección y del firmware es la propiedad principal del equipo |
| FR 4 Confidencialidad de los datos | 2 | Igual que FR 1 |
| FR 5 Flujo de datos restringido | 2 | Igual que FR 1 |
| FR 6 Respuesta oportuna a eventos | 2 | Igual que FR 1 |
| FR 7 Disponibilidad de recursos | 2 | Igual que FR 1. Las funciones esenciales (protección, GOOSE, salidas) no deben verse afectadas (CCSC 1) |

Con SL-C 2 en todos los FR, todos los requisitos de los apartados 1 y 2 son exigibles, incluidos los marcados «No» en la columna «Aplica en SL-C 1», que son mejoras (RE) exigidas a partir de SL 2.

### 0.4. Requisitos por momento del ciclo de vida (SR-3)

| Momento | Mínimo que se define (PSR-01 §4) | Requisitos |
| --- | --- | --- |
| Instalación | Privilegios necesarios, opciones de seguridad y eliminación de contraseñas por defecto | RQ-001, RQ-002, RQ-006, RQ-104, RQ-106, RQ-316, RQ-708 |
| Operación | Privilegios necesarios y opciones de seguridad | RQ-003, RQ-101 a RQ-113, RQ-201 a RQ-216, RQ-301 a RQ-311, RQ-401, RQ-501, RQ-601, RQ-602, RQ-701 a RQ-703, RQ-707, RQ-709 |
| Mantenimiento | Privilegios necesarios, opciones de seguridad y actualizaciones | RQ-004, RQ-007, RQ-008, RQ-009, RQ-312, RQ-313, RQ-317, RQ-318, RQ-320, RQ-704 a RQ-706 |
| Retirada | Borrar datos sensibles y claves | RQ-005, RQ-402 |

### 0.5. Periodo de soporte (SM-1 f, PSM-01 §9)

| Dato | Contenido |
| --- | --- |
| Periodo de soporte | 5 años desde la fecha de comercialización de cada versión (mínimo de PSM-01 §9 y del Reglamento (UE) 2024/2847) |
| Fecha de comercialización de la versión 1.0 | Pendiente: se fija al publicar la versión 1.0 |
| Fecha de fin de soporte de la versión 1.0 | Pendiente: fecha de comercialización + 5 años |
| Justificación si es menor de 5 años | No aplica |

El mismo periodo figura en la guía de seguridad (`docs/guia-seguridad.md`, apartado 1).

# Tablas de requisitos

- **Aplica en SL-C 1:** informativa. «Sí»: el requisito se exige ya en SL 1; «No»: es una mejora (RE) que se exige a partir de SL 2. «—»: requisito que solo procede del pliego de REE (se exige siempre para REE).
- **Origen:** CR/EDR = IEC 62443-4-2 (norma); CiB = pliego de REE v1.0 (cliente).
- **[C-n]:** requisito en conflicto; ver apartado 3.

## 1. Requisitos del ciclo de vida y de documentación (SR-3)

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-001 | Sí | **Instalación.** La puesta en marcha la realiza el rol administrador de seguridad. El equipo no habilita la operación ni la consola de servicio hasta que se sustituyen todas las credenciales por defecto | CR 1.5 | Producto | Prueba |
| RQ-002 | Sí | **Instalación.** Las opciones de seguridad que se fijan en la instalación (cuentas, roles, servicios activos, sincronización horaria, envío de registros, copias programadas, claves del propietario) se describen en la guía de seguridad con su valor recomendado | CR 7.6 | Producto | Revisión |
| RQ-003 | Sí | **Operación.** Cada función disponible en operación exige el permiso del rol correspondiente según la tabla de roles del apartado 4.1 | CR 2.1 · CiB.1.4 | Producto | Prueba |
| RQ-004 | Sí | **Mantenimiento.** La actualización del firmware, la copia y restauración de la configuración y el diagnóstico solo los puede realizar el rol mantenedor o el administrador de seguridad, según la tabla de roles | CR 2.1, EDR 3.10 | Producto | Prueba |
| RQ-005 | Sí | **Retirada.** La guía de seguridad describe las acciones para retirar el equipo: eliminación de credenciales, claves y configuración, y su comprobación | CR 4.2 | Producto | Revisión |
| RQ-006 | — | **Documentación.** La guía de seguridad incluye la lista de todas las cuentas locales y sus contraseñas por defecto, indicando cuáles son por defecto y si están disponibles públicamente | CiB.1.3 | Documento | Revisión |
| RQ-007 | — | **Documentación.** Con cada versión se entrega la lista de todo el software del equipo (sistema operativo, firmware, aplicaciones, servicios y bibliotecas) y, para cada elemento, su función, los protocolos de comunicación y puertos lógicos que usa y su impacto en caso de fallo | CiB.5.2, CiB.5.3 | Documento | Revisión |
| RQ-008 [C-5] | — | **Entrega.** Cada versión se entrega sin vulnerabilidades conocidas en su software, incluido el de terceros, según el análisis de PSVV-01 (SVV-3) realizado antes de publicar | CiB.5.1 | Proceso | Revisión |
| RQ-009 | — | **Mantenimiento.** Las vulnerabilidades que afecten al equipo o a su software de terceros se comunican a REE con su descripción y los productos afectados (PDM-01), y la actualización se entrega firmada y cualificada para comprobar que no reduce la funcionalidad del equipo (PSUM-01) | CiB.6.1 | Proceso | Revisión |

## 2. Requisitos técnicos del equipo

Cada requisito se cumple en el propio producto. En esta versión no se declaran medidas compensatorias del entorno. Las restricciones comunes de IEC 62443-4-2 se cumplen así:

| ID | Restricción | Cómo se cumple en INFIMO |
| --- | --- | --- |
| CCSC 1 | Soporte de las funciones esenciales | Ningún requisito de seguridad impide la mensajería GOOSE ni el control de las salidas; se comprueba en la revisión del diseño (PSD-01 §5). Los requisitos RQ-111, RQ-211 y RQ-701 lo recogen expresamente |
| CCSC 2 | Medidas compensatorias | No se declaran en esta versión. Si se declara alguna, se explica en la guía de seguridad (PSG-01 §2.1) |
| CCSC 3 | Mínimo privilegio | Roles y permisos del apartado 4.1 y requisitos RQ-201 a RQ-203 |
| CCSC 4 | Proceso de desarrollo | INFIMO se desarrolla y mantiene con el SDLP de la empresa, conforme a IEC 62443-4-1 |

### 2.1. FR 1 · Control de identificación y autenticación

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-101 [C-6] | Sí | El equipo identifica y autentica a toda persona antes de darle acceso, en todas las interfaces de acceso humano. En la interfaz de gestión, la autenticación se realiza con el servidor de autorización centralizado, integrado con la gestión de identidades del cliente. Las cuentas locales solo dan acceso por la consola de servicio (UART) | CR 1.1 · CiB.1.1 | Producto | Prueba |
| RQ-102 | No | Cada persona accede con una cuenta propia. El equipo no ofrece cuentas compartidas ni genéricas para acceso humano | CR 1.1 RE(1) | Producto | Prueba |
| RQ-103 | No | El equipo se identifica y autentica con credenciales propias de cada unidad ante la aplicación de gestión, el colector, el servidor de autorización y los equipos con los que intercambia mensajes. Verifica la identidad de los equipos que le solicitan acceso con certificados emitidos por una autoridad de certificación de confianza, comprobando su validez y la posesión de la clave privada (autenticación mutua) | CR 1.2 · CiB.1.1 | Producto | Prueba |
| RQ-104 [C-6] | Sí | El administrador de seguridad puede crear, activar, modificar, desactivar y eliminar cuentas, en el equipo o a través del servidor de autorización. Las cuentas locales por defecto se pueden renombrar, deshabilitar o borrar | CR 1.3 · CiB.1.2 | Producto | Prueba |
| RQ-105 | Sí | El equipo permite gestionar los identificadores de usuarios, roles y dispositivos, directamente o a través del servidor de autorización | CR 1.4 | Producto | Prueba |
| RQ-106 [C-1] | Sí | El equipo: a) admite la carga de un autenticador inicial; b) detecta si las credenciales por defecto siguen sin cambiar (RQ-001); c) sigue funcionando con normalidad cuando se cambian o renuevan los autenticadores; d) protege los autenticadores frente a lectura y modificación no autorizadas al guardarlos, usarlos y transmitirlos. Las contraseñas se guardan con una función resumen (hash) con sal y nunca se transmiten ni se registran en claro | CR 1.5 · CiB.1.1, CiB.1.6 | Producto | Prueba |
| RQ-107 [C-2] | Sí | El equipo impone una robustez de contraseña configurable conforme a una guía de contraseñas reconocida internacionalmente. La configuración admite, como mínimo, 8 caracteres con mayúsculas, minúsculas, dígitos y caracteres especiales | CR 1.7 · CiB.1.5 | Producto | Prueba |
| RQ-108 | No | El equipo opera con la infraestructura de clave pública del cliente conforme a IEC 62443-3-3 SR 1.8 | CR 1.8 · CiB.1.1 | Producto | Prueba |
| RQ-109 | No | En la autenticación por clave pública, el equipo: a) valida la firma del certificado; b) valida la cadena hasta una autoridad de certificación de confianza; c) comprueba el estado de revocación; d) exige prueba de posesión de la clave privada; e) asocia la identidad autenticada a un usuario o equipo; f) usa algoritmos y claves conformes a RQ-403 | CR 1.9 · CiB.1.1 | Producto | Prueba |
| RQ-110 | Sí | Durante la autenticación, el equipo no muestra la contraseña introducida y sus mensajes de fallo no indican la causa (usuario inexistente o contraseña errónea) | CR 1.10 | Producto | Prueba |
| RQ-111 | Sí | El equipo limita a un número configurable los intentos fallidos consecutivos de acceso de cualquier usuario en un periodo configurable. Al alcanzarlo, deniega el acceso durante un tiempo configurable o hasta que lo desbloquee el administrador de seguridad. El bloqueo no afecta a las funciones esenciales | CR 1.11 | Producto | Prueba |
| RQ-112 | Sí | La consola de servicio muestra, antes de la autenticación, un aviso de uso del sistema configurable por el administrador de seguridad | CR 1.12 | Producto | Prueba |
| RQ-113 | No | En la autenticación por clave simétrica, el equipo: a) establece la confianza mutua con la clave compartida; b) guarda el secreto de forma protegida; c) restringe el acceso al secreto a los procesos que lo necesitan; d) usa algoritmos y claves conformes a RQ-403 | CR 1.14 | Producto | Prueba |
| RQ-114 | — | Ninguna interfaz, incluidas las de mantenimiento, permite eludir la autenticación, la autorización, la verificación del firmware ni la protección de la información sensible. El equipo no tiene mecanismos para saltarse el control de usuario y contraseña; si existiera alguno, se declara en la guía de seguridad | CiB.1.8, CiB.9.2 | Producto | Prueba y revisión |

### 2.2. FR 2 · Control de uso

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-201 | Sí | El equipo autoriza cada operación de una persona autenticada según los permisos de su rol antes de ejecutarla | CR 2.1 · CiB.1.1 | Producto | Prueba |
| RQ-202 | No | El equipo aplica también la autorización a procesos y dispositivos (aplicación de gestión, colector, otros equipos), que solo pueden realizar las operaciones que necesitan | CR 2.1 RE(1) | Producto | Prueba |
| RQ-203 [C-3] | No | El administrador de seguridad puede definir y modificar los permisos asignados a cada rol. Los roles no están limitados a una jerarquía fija | CR 2.1 RE(2) · CiB.1.4 | Producto | Prueba |
| RQ-204 | Sí | Las interfaces inalámbricas que incorpore el equipo se integran en el sistema que autoriza, supervisa y restringe su uso conforme a prácticas reconocidas | CR 2.2 | No aplicable: INFIMO no tiene interfaces inalámbricas ([PC] cap. 8) | Revisión |
| RQ-205 | Sí | El equipo aplica una política de código móvil que controla: a) su ejecución; b) qué usuarios pueden cargarlo; c) su ejecución según una comprobación de integridad previa | EDR 2.4 | Producto | Prueba |
| RQ-206 | No | La política de código móvil permite condicionar su ejecución a una comprobación de autenticidad previa | EDR 2.4 RE(1) | Producto | Prueba |
| RQ-207 | Sí | La consola de servicio y la interfaz de gestión bloquean la sesión tras un tiempo de inactividad configurable o a petición del usuario. La sesión solo se recupera con una nueva autenticación de su titular o de otro usuario autorizado | CR 2.5 · CiB.1.7 | Producto | Prueba |
| RQ-208 | No | Las sesiones remotas de gestión terminan por inactividad durante un tiempo configurable, por decisión del administrador de seguridad en el equipo o a petición del usuario que la inició | CR 2.6 · CiB.1.7 | Producto | Prueba |
| RQ-209 [C-1] | Sí | El equipo genera registros de auditoría de: control de acceso, errores de petición, eventos del sistema de control, copia y restauración, cambios de configuración y eventos del propio registro. Incluyen, al menos: accesos autorizados y no autorizados, inicio y cierre de sesión, cambio de contraseña, cambio de roles o perfiles, activación y desactivación de puertos, acceso al puerto USB, carga y descarga del fichero de configuración, actualizaciones de firmware, cambio de hora y reinicio del equipo. Cada registro incluye marca de tiempo, origen (equipo, proceso o cuenta), categoría, tipo, identificador del evento, descripción y resultado. Ningún registro contiene contraseñas | CR 2.8 · CiB.3.1, CiB.3.2 | Producto | Prueba |
| RQ-210 [C-7] | Sí | El equipo reserva capacidad de almacenamiento para los registros de auditoría conforme a recomendaciones reconocidas de gestión de registros, controla su tamaño y, al agotarse, no falla: solo sobrescribe registros ya enviados al servidor remoto (RQ-602) y lo registra | CR 2.9 · CiB.3.5 | Producto | Prueba |
| RQ-211 | Sí | Si falla el procesamiento de la auditoría, el equipo mantiene sus funciones esenciales y genera una alarma | CR 2.10 | Producto | Prueba |
| RQ-212 | Sí | Cada registro de auditoría lleva fecha y hora | CR 2.11 · CiB.3.2 | Producto | Prueba |
| RQ-213 | No | El equipo sincroniza su reloj con una fuente de tiempo del sistema configurable | CR 2.11 RE(1) | Producto | Prueba |
| RQ-214 | Sí | Cada acción realizada por una persona queda registrada con la cuenta y el perfil que la realizaron. Los elementos de control que no lo permitan se listan en la guía de seguridad | CR 2.12 · CiB.3.2 | Producto | Prueba y revisión |
| RQ-215 | No | Las interfaces físicas de diagnóstico, programación y mantenimiento (JTAG/SWD y UART) están deshabilitadas o protegidas frente al uso no autorizado durante la operación normal. Su uso requiere el procedimiento de acceso controlado que describe la guía de seguridad | EDR 2.13 · CiB.9.1 | Producto | Prueba |
| RQ-216 | — | El equipo verifica la autenticidad, la integridad y la vinculación con la sesión de las autorizaciones emitidas por el servidor de autorización, y aplica los permisos que contienen. No acepta una autorización en una sesión distinta de aquella para la que se emitió | CiB.1.1 | Producto | Prueba |

### 2.3. FR 3 · Integridad del sistema

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-301 | Sí | El equipo protege la integridad de la información que transmite por todas sus interfaces de comunicación: gestión, GOOSE, puerto serie, envío de registros y servidor de autorización | CR 3.1 | Producto | Prueba |
| RQ-302 | No | El equipo verifica la autenticidad de la información que recibe por esas interfaces y descarta la que no es auténtica | CR 3.1 RE(1) · CiB.2.1 | Producto | Prueba |
| RQ-303 | Sí | El equipo impide instalar y ejecutar software no autorizado: solo acepta firmware firmado por EXXN | EDR 3.2 · CiB.5.4 | Producto | Prueba |
| RQ-304 | Sí | El equipo permite verificar que sus funciones de seguridad operan como se espera, conforme a IEC 62443-3-3 SR 3.3. La guía de seguridad describe la verificación | CR 3.3 | Producto | Prueba y revisión |
| RQ-305 | Sí | El equipo comprueba la integridad del firmware y de la configuración, y registra y comunica el resultado | CR 3.4 | Producto | Prueba |
| RQ-306 | No | El equipo comprueba la autenticidad del firmware y de la configuración, y registra y comunica el resultado | CR 3.4 RE(1) · CiB.5.4 | Producto | Prueba |
| RQ-307 | Sí | El equipo valida la sintaxis, la longitud y el contenido de toda entrada usada para el control del proceso o recibida por interfaces externas (GOOSE, gestión, puerto serie, USB, consola) | CR 3.5 | Producto | Prueba |
| RQ-308 | Sí | Si no puede mantener la operación normal, el equipo lleva sus salidas al estado predeterminado que define el diseño | CR 3.6 · CiB.8.1 | Producto | Prueba |
| RQ-309 | Sí | El equipo trata los errores sin dar información útil para un atacante (detalles internos, direcciones de memoria, versiones de componentes) | CR 3.7 | Producto | Prueba |
| RQ-310 | No | El equipo protege la integridad de las sesiones de gestión: se establecen con autenticación mutua (RQ-103), generan un identificador único por sesión con una fuente de aleatoriedad reconocida, solo aceptan los identificadores que genera el propio equipo y los invalidan al cerrar la sesión | CR 3.8 · CiB.1.1 | Producto | Prueba |
| RQ-311 [C-4] | No | El equipo protege la información y los registros de auditoría frente a acceso, modificación y borrado no autorizados. Ningún usuario, incluidos los administradores, puede modificarlos ni borrarlos, y su lectura requiere el permiso específico del apartado 4.1 | CR 3.9 · CiB.3.5 | Producto | Prueba |
| RQ-312 | Sí | El firmware del equipo se puede actualizar en campo | EDR 3.10 · CiB.8.3 | Producto | Prueba |
| RQ-313 [C-8] | No | El equipo valida la autenticidad y la integridad de cada actualización (firma de EXXN) antes de instalarla. Rechaza y registra las que no son válidas. Si la actualización se interrumpe o falla, el equipo se recupera de forma controlada (RQ-706) | EDR 3.10 RE(1) · CiB.8.3, CiB.10.4 | Producto | Prueba |
| RQ-314 | No | El equipo dispone de mecanismos de resistencia y detección de la manipulación física frente al acceso no autorizado a su interior | EDR 3.11 | Producto | Prueba |
| RQ-315 | No | En fabricación se graban en el equipo las raíces de confianza de EXXN (claves y datos para verificar el firmware), protegidas en confidencialidad, integridad y autenticidad | EDR 3.12 | Producto | Prueba y revisión |
| RQ-316 | No | El propietario puede cargar sus propias raíces de confianza (claves y certificados), protegidas en confidencialidad, integridad y autenticidad, sin depender de componentes fuera de la zona de seguridad del equipo | EDR 3.13 | Producto | Prueba |
| RQ-317 | Sí | El equipo verifica la integridad del firmware, el software y los datos de configuración necesarios para el arranque y la ejecución antes de usarlos | EDR 3.14 · CiB.8.1, CiB.10.3 | Producto | Prueba |
| RQ-318 | No | El equipo verifica la autenticidad del firmware, el software y los datos de configuración del arranque con las raíces de confianza de EXXN (RQ-315) antes de usarlos (arranque seguro). Si la verificación falla, no ejecuta el firmware y adopta el estado seguro definido (RQ-308) | EDR 3.14 RE(1) · CiB.8.1, CiB.10.3 | Producto | Prueba |
| RQ-319 [C-7] | — | Cada registro de auditoría lleva un mecanismo que permite comprobar su integridad e impide modificarlo o borrarlo sin que se detecte (por ejemplo, firma de cada registro). Se aplica a los registros cronológico, de eventos del sistema, de estadísticas y de ciberseguridad | CiB.3.4 | Producto | Prueba |
| RQ-320 [C-8] | — | El equipo impide instalar y ejecutar versiones de firmware anteriores a la versión mínima autorizada. La versión mínima autorizada se guarda protegida y solo puede aumentar | CiB.8.2, CiB.10.2 | Producto | Prueba |

### 2.4. FR 4 · Confidencialidad de los datos

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-401 | Sí | El equipo protege la confidencialidad de la información de lectura restringida que almacena (apartado 4.2) y la de las comunicaciones de gestión, autenticación y autorización. No usa protocolos en texto plano para la gestión ni transmite credenciales en claro | CR 4.1 · CiB.1.1, CiB.2.1 | Producto | Prueba |
| RQ-402 | No | El equipo dispone de una función para borrar toda la información de lectura restringida antes de retirarlo del servicio | CR 4.2 | Producto | Prueba |
| RQ-403 | Sí | La criptografía del equipo sigue prácticas y recomendaciones reconocidas internacionalmente. El diseño fija los algoritmos y las longitudes de clave | CR 4.3 · CiB.1.1 | Producto | Revisión |
| RQ-404 [C-9] | — | Las claves privadas que identifican y autentican al equipo se guardan de forma que no se puedan extraer, copiar ni usar sin autorización | CiB.10.1 | Producto | Prueba y revisión |

### 2.5. FR 5 · Flujo de datos restringido

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-501 | Sí | El equipo funciona en una red segmentada en zonas y conductos, de modo que el tráfico de proceso y el de gestión puedan ir por conductos distintos | CR 5.1 | Producto | Prueba |

### 2.6. FR 6 · Respuesta oportuna a eventos

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-601 [C-4] | Sí | Los usuarios con permiso de lectura de registros y las herramientas autorizadas pueden leer los registros de auditoría en modo de solo lectura | CR 6.1 | Producto | Prueba |
| RQ-602 | No | El equipo envía de forma continua sus eventos de seguridad a un servidor remoto de recogida de registros (por ejemplo, syslog), para detectar y comunicar incidentes a tiempo | CR 6.2 · CiB.3.3 | Producto | Prueba |

### 2.7. FR 7 · Disponibilidad de recursos

| ID | Aplica en SL-C 1 | Requisito | Origen | Cómo se cumple | Verificación |
| --- | --- | --- | --- | --- | --- |
| RQ-701 | Sí | Ante una denegación de servicio, el equipo mantiene sus funciones esenciales en modo degradado | CR 7.1 | Producto | Prueba |
| RQ-702 | No | El equipo mitiga la inundación de mensajes en cada interfaz de comunicación | CR 7.1 RE(1) | Producto | Prueba |
| RQ-703 | Sí | El equipo limita los recursos que consumen sus funciones de seguridad para que no agoten CPU ni memoria | CR 7.2 | Producto | Prueba |
| RQ-704 [C-9] | Sí | El equipo permite copiar su estado (configuración, cuentas y parámetros de seguridad) sin afectar a la operación normal, con copias programadas y que se pueden realizar de forma remota. Las copias se protegen en confidencialidad e integridad y no incluyen las claves privadas no extraíbles (RQ-404) | CR 7.3 · CiB.7.1 | Producto | Prueba |
| RQ-705 | No | El equipo comprueba la integridad de una copia antes de restaurarla | CR 7.3 RE(1) | Producto | Prueba |
| RQ-706 [C-8] | Sí | Tras una interrupción o un fallo, incluido el de una actualización, el equipo se recupera a un estado seguro conocido. La recuperación nunca lleva a una versión de firmware anterior a la mínima autorizada (RQ-320) | CR 7.4 · CiB.8.3, CiB.10.4 | Producto | Prueba |
| RQ-707 | Sí | El equipo se puede configurar según las recomendaciones de red y seguridad de la guía de seguridad, y permite consultar la configuración de red y seguridad desplegada | CR 7.6 | Producto | Prueba y revisión |
| RQ-708 | Sí | El equipo se entrega bastionado: de fábrica solo están habilitados los puertos, protocolos, servicios y aplicaciones necesarios, y cualquiera de ellos se puede deshabilitar. La guía de seguridad indica cuáles son necesarios y su tráfico habitual o esperado | CR 7.7 · CiB.4.1, CiB.4.2 | Producto | Prueba y revisión |
| RQ-709 | No | El equipo informa de su identificación, modelo y versiones de hardware y firmware para el inventario del sistema de control | CR 7.8 | Producto | Prueba |

## 3. Requisitos en conflicto

Requisitos que, tal como se formulan en su origen, se contradicen entre sí o con otro requisito o procedimiento. Para cada uno se indica cómo lo resuelve esta especificación y si la resolución debe confirmarla REE.

| Conflicto | Requisitos | Contradicción | Resolución en esta especificación | Confirmar con REE |
| --- | --- | --- | --- | --- |
| C-1 | RQ-106, RQ-209 | CiB.3.1 pide registrar «usuario, contraseña, fecha y hora» de cada acceso, mientras que CiB.1.6 y CR 1.5 exigen proteger las contraseñas | Se registran el usuario, la fecha, la hora, el tipo de evento y el resultado; nunca la contraseña | Sí |
| C-2 | RQ-107 | CiB.1.5 exige combinar mayúsculas, minúsculas, dígitos y caracteres especiales «siguiendo las recomendaciones del NIST», y la guía vigente del NIST (SP 800-63B) desaconseja imponer reglas de composición | La política es configurable y admite la composición que pide REE, que se aplica como valor por defecto para REE | Sí |
| C-3 | RQ-203, apartado 4.1 | CiB.1.4 propone un perfil de administrador «con todos los permisos y privilegios», mientras que la separación de funciones (CCSC 3) no da por defecto al administrador los permisos de operación | Por defecto, los roles están separados. Como los permisos de cada rol son configurables (RQ-203), REE puede configurar un perfil con todos los permisos | Sí |
| C-4 | RQ-311, RQ-601, apartado 4.1 | CiB.3.5 exige proteger los registros del acceso de usuarios no autorizados, «incluidos los administradores», mientras que la gestión de cuentas y roles corresponde al administrador de seguridad | La lectura de registros es un permiso propio que se asigna por separado; ningún rol, tampoco el administrador, puede modificar ni borrar registros | No |
| C-5 | RQ-008 | CiB.5.1 exige software sin vulnerabilidades conocidas, mientras que PSM-05 §5.1 permite publicar con vulnerabilidades por debajo de un umbral de gravedad o con decisión del CEO | Para REE se aplica RQ-008: ninguna versión se entrega con vulnerabilidades conocidas. El umbral de PSM-05 §5.1 no se usa en las entregas a REE | No |
| C-6 | RQ-101, RQ-104 | CiB.1.1 exige que los usuarios se autentiquen en el servidor centralizado, mientras que CiB.1.2 mantiene cuentas locales, que no pasan por ese servidor | Las cuentas locales solo dan acceso por la consola de servicio (acceso local); el acceso de gestión se autentica siempre en el servidor centralizado | No |
| C-7 | RQ-210, RQ-319 | CiB.3.4 exige impedir el borrado de los registros, y CiB.3.5 y CR 2.9 exigen que el almacenamiento no se agote, lo que obliga a descartar registros antiguos | Solo se sobrescriben registros ya enviados al servidor remoto (RQ-602), y la sobrescritura se registra | No |
| C-8 | RQ-313, RQ-320, RQ-706 | CiB.8.2 impide volver a versiones anteriores de firmware, mientras que la recuperación ante una actualización fallida (CiB.8.3, CR 7.4) suele volver a la versión previa | La recuperación vuelve a una versión previa solo si no es inferior a la mínima autorizada | No |
| C-9 | RQ-404, RQ-704 | CiB.7.1 pide copias remotas del estado del equipo (CR 7.3 incluye la información del sistema), y CiB.10.1 exige que las claves privadas del equipo no se puedan extraer ni copiar | Las copias no incluyen las claves privadas no extraíbles; tras una restauración en otro equipo, se usan las claves propias de ese equipo | No |

## 4. Revisión de los requisitos (SR-5)

La revisión se hace en una pull request de este documento con la plantilla `.github/PULL_REQUEST_TEMPLATE/requisitos.md` (PSR-01 §5). La pull request aprobada es el registro. Participan las cuatro disciplinas; una persona puede cubrir varias, excepto quien prueba:

| Disciplina | Quién | 
| --- | --- |
| a) Arquitectos y desarrolladores | HF (ingeniero HW) y MA (ingeniero SW/FW) |
| b) Probadores | CIRCE, responsable de pruebas nombrado (persona de contacto: [Rellenar]) |
| c) Defensor del cliente | [Rellenar: persona de EXXN que representa al cliente, REE] |
| d) Asesor de seguridad | JO |

Pull request: [#] · Aprobación: la que indica PSM-02 §3.1 para SR-5.

### 4.1. Puntos abiertos para la revisión

Al comparar esta especificación con la solución descrita en [PC] (cap. 8) aparecen los puntos siguientes. Cada uno se abre como Issue con la etiqueta «seguridad» (PSR-01 §3.2, PDM-01) y se resuelve, antes de publicar la versión 1.0, cambiando el requisito o el diseño:

| Punto | Requisitos | Qué hay que decidir |
| --- | --- | --- |
| 1 | RQ-003, RQ-311, RQ-401 | Citan una «tabla de roles del apartado 4.1» y una «información de lectura restringida del apartado 4.2» que este documento no contiene. Añadirlas: roles `viewer`, `operator` y `engineer` del servidor de autorización y sus derechos IEC 62351-8 ([PC] 5.5 y 6.5) |
| 2 | RQ-001, RQ-101, RQ-104, RQ-106, RQ-112, RQ-207 | Hablan de cuentas locales y de una consola de servicio con autenticación. En la solución el equipo no guarda cuentas y la consola UART no autentica y queda fuera de alcance ([PC] 2.4). Decidir: consola autenticada o eliminada en la versión de producción (prevista en [PC] cap. 8, EDR 2.13) |
| 3 | RQ-107, RQ-111, RQ-112 | Política de contraseñas, intentos configurables y aviso de uso: no cubiertos o cubiertos en parte en el servidor de autorización ([PC] cap. 8, CR 1.7, CR 1.11, CR 1.12) |
| 4 | RQ-213, RQ-212, RQ-214 | El equipo no tiene hora de calendario ni sincronización ([PC] cap. 8, CR 2.11) |
| 5 | RQ-317, RQ-318, RQ-320, RQ-706 | El arranque no verifica la imagen y el equipo acepta firmware anterior ([PC] 2.4 y 7.2). Arranque seguro previsto (EDR 3.14) |
| 6 | RQ-319, RQ-311 | El registro de auditoría lleva un CRC, que no detecta una modificación deliberada (CR 3.9) |
| 7 | RQ-602 | El requisito dice que el equipo envía sus eventos a un servidor remoto; en la solución el colector los recoge y los lleva al SIEM por syslog sobre TLS. Ajustar el texto (cumple CR 6.2 a nivel de solución) |
| 8 | RQ-314 | EDR 3.11 (detección de manipulación física) es exigible en SL 2 y queda fuera del alcance de la solución. Decidir si se cumple con una medida compensatoria del entorno (CCSC 2), que se declara en la guía de seguridad |
| 9 | Todos | El cap. 8 de [PC] solo trata los requisitos base. Con SL-C 2 hay que añadir el estado de las mejoras RE(1) exigidas (requisitos marcados «No» en la columna «Aplica en SL-C 1») |
