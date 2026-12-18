| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-13 | Guía de seguridad de INFIMO | 0.2 (borrador) | 18/12/2026 | EXXN | Pendiente: pull request con la plantilla `documentacion.md` (apartado 8) |

**Producto:** INFIMO · **Versión del producto a la que se refiere:** firmware 4.0, hardware revisión 1.2 · **Fin de soporte:** 5 años desde la comercialización de la versión (fecha exacta al publicar la versión 1.0)

| Versión | Fecha | Cambio |
| --- | --- | --- |
| 0.1 | 16/12/2026 | Primer borrador |
| 0.2 | 18/12/2026 | Alineada con la solución de ciberseguridad descrita en la propuesta para CIRCE v1.0: roles, cuentas, arranque, consola y limitaciones declaradas. Ordenada según los capítulos de PSG-01 §2 |

## 0. Objeto, alcance y soporte

Esta guía explica cómo instalar, configurar, operar y retirar INFIMO de forma segura. Está dirigida al instalador, al administrador de la subestación y al proveedor de servicios del cliente, y cumple SG-1 a SG-6 de IEC 62443-4-1 según PSG-01.

INFIMO es un equipo de protección y maniobra IEC 61850. La solución de ciberseguridad comprende el equipo, la aplicación de gestión y el colector del registro de auditoría (en el ordenador de gestión de la subestación), el servidor de autorización (en la red de gestión del propietario) y las herramientas del propietario. Esta guía se entrega con cada versión y se publica en la web de soporte [URL].

**Periodo de soporte.** EXXN da soporte de seguridad a cada versión de INFIMO durante 5 años desde su fecha de comercialización: la de la versión 1.0 es [dd/mm/aaaa] y su fin de soporte, [dd/mm/aaaa]. Durante ese tiempo EXXN recibe y trata las vulnerabilidades y publica actualizaciones de seguridad (apartado 7). EXXN avisa del fin de soporte con al menos 12 meses de antelación (PSM-01 §9).

## 1. Defensa en profundidad del producto (SG-1)

**a) Capacidades de seguridad y su papel.**

| Capa | Capacidad de seguridad de INFIMO | Amenaza que cubre |
| --- | --- | --- |
| Comunicaciones | Canal de gestión seguro: autenticación mutua del equipo y de cada cliente, cifrado y autenticación de cada mensaje (AES-128-GCM) y rechazo de mensajes repetidos | Suplantación, escucha y manipulación de la gestión en la red IEC 61850 |
| Control de acceso | Login de cada persona en el servidor de autorización; el equipo solo concede a cada sesión los derechos que el servidor firma para su usuario, y comprueba el derecho de cada operación | Uso no autorizado de la gestión |
| Propiedad | Solo el propietario, con su clave, da de alta, traslada o libera sus equipos, con documentos firmados de un solo uso | Toma de control del equipo por un tercero |
| Firmware | Actualización solo con paquetes firmados por EXXN para el modelo, cuya firma verifica el elemento seguro antes de escribir nada | Firmware alterado o no autorizado instalado por la red |
| Claves | La clave privada de cada equipo nace en su elemento seguro (ATECC608C) y no se puede leer; las de la aplicación, el colector y el servidor, en el TPM de su ordenador | Robo de claves |
| Registro | Registro de auditoría en el equipo, que recoge el colector y lleva al SIEM; auditoría del servidor de autorización | Actividad no detectada |
| Funciones esenciales | La protección y las salidas van en la lógica programable, separadas de la gestión; durante el arranque el hardware mantiene el equipo en modo aislado | Que un ataque a la gestión afecte a la protección |

**b) Amenazas que quedan sin cubrir** (modelo de amenazas INFIMO-03):

- El acceso físico al interior del equipo: la consola de servicio (UART) no pide autenticación y el JTAG permite programar un firmware que el arranque no verifica. Lo cubre el entorno (apartado 2).
- GOOSE viaja sin protección criptográfica. Lo cubre el entorno (apartado 2).
- El equipo acepta cualquier paquete de firmware firmado por EXXN para su modelo, también de una versión anterior. El usuario debe instalar solo la versión indicada en el aviso de actualización (apartado 7).
- Un emisor en la red IEC 61850, sin ninguna clave, puede retrasar las sesiones nuevas y la escritura del registro de auditoría. No afecta a las sesiones establecidas, a la protección ni a GOOSE.
- El registro de auditoría del equipo no lleva hora de calendario (número de arranque y tiempo desde el arranque) y su integridad se comprueba con un CRC, que no detecta una modificación deliberada.

**c) Medidas que debe aplicar el usuario:** no conectar la red IEC 61850 a otras redes; aplicar las actualizaciones de seguridad dentro del plazo del aviso; revisar los registros del colector y del servidor de autorización; custodiar la clave del propietario.

**d) Medidas compensatorias** (CCSC 2 de IEC 62443-4-2): [ninguna declarada en esta versión, o la lista con el requisito que cumple cada una, según INFIMO-05 apartado 4.1, punto 8].

## 2. Medidas esperadas en el entorno (SG-2)

La seguridad de INFIMO supone que la instalación proporciona lo siguiente. Si alguna falta, el riesgo recae en el usuario.

| Medida del entorno | Motivo |
| --- | --- |
| Acceso físico restringido a armarios y salas, y equipos con la carcasa cerrada y precintada | INFIMO no protege frente a quien accede a su interior (consola UART y JTAG) |
| Red IEC 61850 cerrada, sin conexión con Internet ni con redes corporativas | GOOSE viaja en claro y la red admite a cualquier emisor que esté conectado |
| Red de gestión separada de la red IEC 61850, con cortafuegos hacia el exterior y solo los flujos necesarios | Limita quién alcanza el servidor de autorización y el SIEM |
| Ordenador de gestión de la subestación con TPM 2.0, bastionado, con acceso restringido y bloqueo de pantalla | Mientras hay un login, sus sesiones tienen los derechos de la persona |
| Servidor de autorización con TPM 2.0, bastionado, con acceso de administrador restringido y copia de seguridad de usuarios y roles | Quien lo controla puede firmar cualquier derecho |
| Fuente de hora fiable para el ordenador de gestión y el servidor de autorización | Los registros necesitan fechas fiables para correlacionarse |
| Custodia de la clave del propietario en un puesto con acceso restringido | Decide en qué instalación y con qué clientes sirve cada equipo |

Si la gestión de defectos de EXXN descubre una medida adicional, se añade a esta tabla en la siguiente versión de la guía (PDM-01 §5).

## 3. Endurecimiento (SG-3)

**a) Integración en su contexto.** Conecta LAN A y LAN B solo a la red IEC 61850 prevista y sigue el apartado 2. INFIMO no tiene pila IP: en la red solo atiende su protocolo de gestión.

**b) Integración de APIs y protocolos.** El protocolo de gestión solo lo usan la aplicación de gestión y el colector de la instalación, que fija la asignación del propietario. El colector entrega los registros al SIEM por syslog sobre TLS. [Confirmar la referencia del manual de integración IEC 61850 y del colector.]

**c) Defensa en profundidad.** Mantén las medidas del apartado 2 y no desactives ninguna capa del apartado 1.

**d) Opciones de seguridad:**

| Opción | Papel en la defensa en profundidad | Valores y valor por defecto; efecto | Cómo fijarla, cambiarla o borrarla |
| --- | --- | --- | --- |
| Verificación de la firma de las actualizaciones | Firmware | Siempre activa; no configurable | — |
| Canal seguro de gestión | Comunicaciones | Siempre activo; no configurable | — |
| Propietario del equipo | Control de acceso | Sin propietario al salir de fábrica | Voucher de EXXN; liberación firmada por el propietario |
| Clientes de la instalación y clave del servidor | Control de acceso | Sin instalación al salir de fábrica | Asignación firmada por el propietario; baja |
| Roles y derechos | Control de acceso | Instalación nueva: `viewer`, `operator` y `engineer` (apartado 6) | En el servidor de autorización |
| Usuarios | Control de acceso | Ninguno en el equipo; en el servidor, [confirmar la cuenta inicial del administrador de la instalación] | En el servidor de autorización |
| Envío al SIEM | Registro | [Confirmar valor por defecto] | Configuración del colector |

**e) Herramientas.** Aplicación de gestión (administración e inventario), colector (supervisión y gestión de incidentes), servidor de autorización (usuarios, roles y su auditoría), herramientas del propietario (`infimoadmin`: claves del propietario y documentos de propiedad) y verificación de la firma o del hash de cada entrega (apartado 7).

**f) Mantenimiento periódico.** Revisar los registros del colector y del servidor; aplicar las actualizaciones según el apartado 7; revisar usuarios y roles; confirmar que siguen las medidas del apartado 2. Recomendado: cada trimestre [confirmar].

**g) Notificar incidentes o vulnerabilidades a EXXN.** Envía un correo a [buzón de seguridad] indicando la versión de firmware y de la aplicación, qué observaste, los pasos para reproducirlo y su efecto. Puedes cifrarlo con la clave pública publicada en [URL]. EXXN acusa recibo en 5 días laborables y te informa del resultado de su revisión en 10 días laborables (PDM-01 §2).

**h) Buenas prácticas.** Una cuenta nominal por persona; mínimo privilegio (rol `viewer` salvo que se necesite más); no compartir contraseñas; cerrar la sesión de la aplicación al terminar; conservar los registros el tiempo que exija la política del cliente.

## 4. Retirada segura (SG-4)

1. **Retirar del entorno.** Desconecta el equipo de la red y de la instalación según el manual de instalación.
2. **Quitar las referencias del entorno.** Da de baja el equipo desde la aplicación de gestión (borra del equipo las claves de su instalación) y quítalo del inventario de la aplicación, del colector, del SIEM y de cualquier regla de red que lo mencione.
3. **Borrar los datos del equipo.** Borra el CID (derecho FILEMNGT) y libera el equipo con un documento de liberación firmado por el propietario, que borra el propietario. El registro de auditoría se conserva siempre en el equipo [confirmar si la versión 1.0 incluye el borrado completo, previsto].
4. **Comprobar el borrado.** Comprueba en el estado firmado del equipo que no tiene propietario ni instalación.
5. **Desechar.** Si el equipo no se puede liberar o contiene datos que no se pudieron borrar, destrúyelo físicamente o devuélvelo a EXXN. Entrega los residuos electrónicos a un gestor autorizado.

## 5. Operación segura (SG-5)

**a) Responsabilidades.** El administrador de la instalación: gestiona usuarios, roles y contraseñas en el servidor de autorización; custodia el servidor y el ordenador de gestión; hace copia de usuarios y roles y del CID; revisa los registros y responde a los incidentes, notificándolos a EXXN (apartado 3 g). El propietario: custodia su clave y firma las asignaciones y liberaciones.

**b) Suposiciones.** La seguridad depende de que los administradores sean de confianza y estén formados, de que no compartan credenciales, de que no dejen el ordenador de gestión desatendido con un login abierto y de que no desactiven las medidas del entorno (apartado 2).

## 6. Gestión de cuentas (SG-6)

**a) Permisos necesarios.** El equipo no tiene cuentas: concede a cada sesión los derechos que el servidor firma para el usuario. El servidor de autorización requiere una cuenta de sistema operativo con los permisos que indique su manual de instalación [confirmar]. No hay bases de datos de terceros [confirmar].

**b) Cuentas por defecto.** No se entrega ninguna cuenta con contraseña genérica. [Confirmar cómo se crea la primera cuenta de administrador del servidor y cómo cambiar su nombre y contraseña.]

**c) Roles y derechos de una instalación nueva:**

| Cuenta o rol | Para qué sirve | Derechos IEC 62351-8 | Valor por defecto | Cómo cambiarlo |
| --- | --- | --- | --- | --- |
| `viewer` | Consultar | VIEW, READ, REPORTING | Rol de una instalación nueva | Servidor de autorización |
| `operator` | Operar | VIEW, READ, REPORTING, CONTROL | Rol de una instalación nueva | Servidor de autorización |
| `engineer` | Configurar y mantener (CID, ficheros, firmware) | VIEW, READ, REPORTING, FILEREAD, FILEWRITE, FILEMNGT, CONTROL, CONFIG | Rol de una instalación nueva | Servidor de autorización |
| Sin login | Sesión de la aplicación sin usuario | VIEW | Fijo | No configurable |
| Colector | Recoger logs y registro de auditoría | VIEW; los logs, por su clave | Fijo | Asignación del propietario |
| Consola de servicio (UART) | Mantenimiento de EXXN con acceso físico | Ver estado y cambiar el nivel de log, sin autenticación | Presente en la versión 4.0 | Solo con acceso físico; [prevista su eliminación en producción] |

## 7. Actualizaciones de seguridad

EXXN publica actualizaciones de seguridad durante el periodo de soporte. Cada aviso indica el problema que corrige, su gravedad CVSS 4.0, las versiones afectadas, cómo instalarla, si hay que reiniciar, cómo comprobar que se ha aplicado y qué hacer si no se instala (PSUM-01). El plazo máximo de entrega depende de la gravedad: 30 días (9,0 a 10, o si se explota activamente), 60 días (7,0 a 8,9), 90 días (4,0 a 6,9) y la siguiente versión (menos de 4,0).

Las actualizaciones se publican en [web de soporte] y se avisa por correo a los clientes registrados. Antes de instalar un paquete, comprueba su hash, que se comunica por un canal distinto del fichero; el equipo además verifica su firma. Instala solo la versión que indica el aviso: el equipo no rechaza una versión anterior firmada.

## 8. Revisión de esta guía (SG-7)

Se revisa en una pull request con la plantilla `.github/PULL_REQUEST_TEMPLATE/documentacion.md` (PSG-01 §4): cobertura, integración y prácticas seguras. Cada error u omisión se abre como Issue con la plantilla «Error de documentación» y se cierra con su corrección. Pull request: [#] · Issues: [números].
