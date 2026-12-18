| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-07 | Diseño seguro de INFIMO | 0.1 | 18/12/2026 | EXXN | Pendiente: pull request con la plantilla `diseno.md` (apartado 5) |

Procedimiento: PSD-01 (SD-1 a SD-4). Entradas: contexto y modelo de amenazas (INFIMO-03) y requisitos (INFIMO-05). El diseño detallado de la solución de ciberseguridad está en «INFIMO. Propuesta de ciberseguridad para CIRCE», versión 1.0 de 17/11/2026 (`docs/propuesta-circe/`, en adelante [PC]) y en el manual técnico de referencia (TRM, capítulos 24, 25 y 27 a 33, en el repositorio de INFIMO). Este documento no lo repite: recoge lo que PSD-01 exige que conste y remite a la sección que lo desarrolla.

**Producto:** INFIMO · **Versión del producto:** firmware 4.0, hardware revisión 1.2

## 1. Diagrama y límites de confianza (SD-1)

Diagrama de bloques con todos los componentes, también los de terceros: [PC] figura «sistema» (cap. 2) y cadena de confianza, figura «credenciales» (cap. 3). Límites de confianza: los siete de INFIMO-03, apartado 2 b).

| Componente | Tipo | Función | De terceros |
| --- | --- | --- | --- |
| Zynq-7010, procesador | Hardware y firmware | Gestión, ciberseguridad, registro de auditoría, actualización, PRP/HSR y GOOSE | SoC de AMD; firmware propio [confirmar sistema operativo o RTOS y bibliotecas: SBOM] |
| Zynq-7010, lógica programable | Lógica programable | Protección, entradas y salidas | SoC de AMD; diseño propio |
| ATECC608C | Elemento seguro | Clave privada del equipo, estado de propiedad, firmas, verificaciones y ECDH | Microchip, configuración TrustFLEX |
| Aplicación de gestión | Software de PC | Gestión de los equipos por las personas | Propia [confirmar bibliotecas: SBOM] |
| Colector | Software de PC (servicio) | Recogida de logs y del registro de auditoría | Propio |
| Servidor de autorización | Software de servidor | Login y firma de autorizaciones | Propio, sobre el sistema operativo del cliente con TPM 2.0 |
| Herramientas del propietario (`infimoadmin`) | Software de PC | Claves del propietario y documentos de propiedad | Propias |

## 2. Interfaces (SD-1)

| Interfaz | Nombre | Externa / interna | Física / lógica |
| --- | --- | --- | --- |
| IF-01 | Protocolo de gestión por LAN A y LAN B | Externa | Lógica (sobre Ethernet física) |
| IF-02 | GOOSE y supervisión de PRP/HSR por LAN A y LAN B | Externa | Lógica |
| IF-03 | Consola UART (puente USB-UART de la placa) | Interna (requiere abrir el equipo) | Física |
| IF-04 | JTAG del Zynq | Interna | Física |
| IF-05 | Bus entre el Zynq y el ATECC608C | Interna | Física |
| IF-06 | Procesador ↔ lógica programable | Interna | Física y lógica |
| IF-07 | Aplicación de gestión ↔ servidor de autorización (HTTPS) | Externa al equipo, de la solución | Lógica |
| IF-08 | Colector → archivo y SIEM (syslog sobre TLS) | Externa al equipo, de la solución | Lógica |
| IF-09 | Entradas y salidas de campo | Externa | Física [confirmar] |

### Ficha de IF-01 · Protocolo de gestión

| Punto | Contenido |
| --- | --- |
| a) Accesibilidad | Externa, desde cualquier puerto de la red IEC 61850 |
| b) Contexto de seguridad | La red es una LAN cerrada de la subestación; cualquiera con un puerto en ella puede emitir tramas (INFIMO-03) |
| c) Usuarios y activos | Aplicación de gestión (personas con su rol) y colector. Da acceso a la configuración (CID), al firmware, al estado de propiedad, al registro de auditoría y a las órdenes |
| d) Límite de confianza | Lo cruza: red IEC 61850 / equipo |
| e) Consideraciones | Emisor sin clave en la red; el descubrimiento va en claro; denegación aceptada en una LAN cerrada ([PC] 2.4) |
| f) Roles y permisos | Sesión con handshake de autenticación mutua; derechos IEC 62351-8 firmados por el servidor para el usuario; el colector solo VIEW ([PC] 5.5) |
| g) Protecciones | Suite única (ECDH P-256, ECDSA P-256, HKDF-SHA256, AES-128-GCM), anti-replay, comprobación de tamaño y formato de cada trama, documento y autorización, código de resultado de un byte, límites de sesiones y de ritmo ([PC] cap. 5 y 2.3) |
| h) Terceros | ATECC608C para las operaciones asimétricas |
| i) Documentación de uso | Guía de seguridad y TRM, capítulo del protocolo de gestión |
| j) Mitigación | T-01, T-02, T-05, T-10, T-11, T-15, T-18, T-26 |

### Ficha de IF-02 · GOOSE y PRP/HSR

| Punto | Contenido |
| --- | --- |
| a) Accesibilidad | Externa |
| b) Contexto de seguridad | La protege el entorno: red IEC 61850 cerrada y segmentada |
| c) Usuarios y activos | Otros IED; da acceso a la lógica de protección y a las salidas |
| d) Límite de confianza | Lo cruza |
| e) Consideraciones | Sin protección criptográfica (fuera de alcance, [PC] 2.4) |
| f) Roles y permisos | No aplica: protocolo de proceso sin autenticación |
| g) Protecciones | Lo trata la lógica programable, separada de la gestión; validación de las tramas [confirmar] |
| h) Terceros | Ninguno [confirmar] |
| i) Documentación de uso | Manual de integración IEC 61850 [confirmar referencia] |
| j) Mitigación | T-21 (entorno) |

### Ficha de IF-03 e IF-04 · Consola UART y JTAG

| Punto | Contenido |
| --- | --- |
| a) Accesibilidad | Interna: exige acceso físico al interior del equipo |
| b) Contexto de seguridad | El entorno restringe el acceso físico |
| c) Usuarios y activos | Personal de EXXN en fabricación y reparación. La consola muestra el estado y cambia el nivel de log; el JTAG da acceso a la memoria y permite programar firmware |
| d) Límite de confianza | Lo cruza: exterior / interior del equipo |
| e) Consideraciones | Fuera de alcance de la solución en la versión 4.0 ([PC] 2.4) |
| f) Roles y permisos | Ninguno: la consola no autentica |
| g) Protecciones | Ninguna en la versión 4.0. Previstas: versión de producción del firmware sin consola y arranque seguro del Zynq con el hash de su clave en los eFuses ([PC] cap. 8) |
| h) Terceros | Puente USB-UART de la placa; JTAG del Zynq (AMD) |
| i) Documentación de uso | No aplica: no son interfaces de uso |
| j) Mitigación | T-08, T-09 (abiertas; entorno) |

### Ficha de IF-05 e IF-06 · Interfaces internas de la placa

| Punto | Contenido |
| --- | --- |
| a) Accesibilidad | Interna |
| b) a f) | Solo accesibles con acceso físico; las usa el firmware |
| g) Protecciones | IF-05: las claves privadas no salen del ATECC608C. IF-06: la lógica programable no toma parte en la gestión; un ataque a la gestión no alcanza la protección ni las salidas ([PC] cap. 8, CR 3.6) |
| h) Terceros | ATECC608C (Microchip); Zynq (AMD) |
| j) Mitigación | T-16, T-18 |

### Ficha de IF-07 e IF-08 · Interfaces de la solución fuera del equipo

| Punto | Contenido |
| --- | --- |
| a) Accesibilidad | Externa, en la red de gestión del propietario |
| b) Contexto de seguridad | Red de gestión con cortafuegos hacia el exterior; ordenadores con TPM 2.0 |
| c) Usuarios y activos | Personas (login), aplicación de gestión, colector, SIEM. Activos: contraseñas, autorizaciones, registros |
| d) Límite de confianza | Lo cruzan: ordenador de gestión / red de gestión / servidor |
| e) Consideraciones | Intermediario en la red de gestión ([PC] 2.4) |
| f) Roles y permisos | Usuarios y roles del servidor; la aplicación se identifica por su clave registrada en el servidor ([PC] 6.5) |
| g) Protecciones | TLS 1.3; la aplicación reconoce al servidor por su clave pública; contraseñas como PBKDF2 con salt; token del login solo en memoria, válido 12 h ([PC] cap. 6) |
| h) Terceros | Biblioteca TLS y sistema operativo [confirmar: SBOM] |
| i) Documentación de uso | Guía de seguridad y manual del servidor de autorización [confirmar referencia] |
| j) Mitigación | T-03, T-04, T-20, T-24 |

## 3. Defensa en profundidad (SD-2)

Cada capa se diseña suponiendo que la anterior puede haber sido superada (PSD-01 §4).

| Capa | Responsabilidad | Mecanismo | Amenazas que cubre |
| --- | --- | --- | --- |
| Entorno de instalación | Limitar el acceso físico y de red | Lo aporta la instalación: armarios cerrados, red IEC 61850 cerrada, red de gestión con cortafuegos (INFIMO-03, apartado 1) | T-08, T-09, T-21, T-24 |
| Acceso físico al equipo | Dificultar la manipulación y la depuración | Ninguno en la versión 4.0: consola UART y JTAG abiertos. Previsto: firmware de producción sin consola y arranque seguro | T-08, T-09 |
| Arranque y firmware | Ejecutar solo software íntegro | Actualización solo con paquetes firmados por EXXN, verificados en el elemento seguro ([PC] 7.2). Pendiente: verificación de la imagen en el arranque y versión mínima | T-06, T-07 |
| Comunicaciones | Proteger los datos y órdenes en tránsito | Canal seguro con autenticación mutua, AES-128-GCM y anti-replay; TLS 1.3 con el servidor | T-01, T-02, T-04, T-05, T-15 |
| Control de acceso | Identificar y autorizar usuarios y equipos | Login en el servidor; autorizaciones firmadas ligadas a la sesión; derechos IEC 62351-8 comprobados en cada operación; documentos de propiedad firmados con número de secuencia | T-03, T-10, T-11, T-12 |
| Datos y claves | Proteger secretos y configuración | Clave del equipo en el ATECC608C; claves de los clientes y del servidor en TPM; validación y CRC del CID | T-16, T-22, T-25 |
| Registro de eventos | Permitir detectar e investigar | Registro de auditoría en la flash, recogido por el colector y llevado al SIEM; auditoría del servidor ([PC] 7.1, 6.6) | T-13, T-14, T-19 |
| Separación de funciones esenciales | Que un ataque a la gestión no afecte a la protección | Protección y salidas en la lógica programable, separadas de la gestión; modo aislado por hardware durante el arranque ([PC] cap. 8, CR 3.6) | T-18 |

## 4. Buenas prácticas de diseño seguro (SD-4)

| Práctica (PSD-01 §2) | Cómo se ha aplicado, o excepción justificada |
| --- | --- |
| Mínimo privilegio | Derechos IEC 62351-8 por rol; el colector solo VIEW; FILEWRITE solo para la aplicación de gestión ([PC] 5.5) |
| Componentes probados | Algoritmos y curvas reconocidos (P-256, AES-GCM, HKDF, TLS 1.3); handshake SIGMA como el de TLS 1.3; ATECC608C y TPM 2.0 para las claves. No se inventa criptografía |
| Simplicidad | Una sola suite criptográfica, sin negociación; el equipo no tiene pila IP |
| Patrones de diseño seguro | Verificar la firma antes de actualizar; denegar por defecto (sin asignación no hay sesiones); claves en un elemento seguro; separación de la protección y la gestión. Excepción: la cadena de confianza en el arranque aún no está (prevista) |
| Reducir la superficie de ataque | Sin pila IP; solo el protocolo de gestión en la red. Pendiente: retirar la consola y revisar las operaciones de prueba (CR 7.7) |
| Límites de confianza documentados | Apartado 1 y INFIMO-03, apartado 2 b) |
| Depuración cerrada | Excepción en la versión 4.0: consola UART y JTAG abiertos, fuera de alcance y protegidos solo por el acceso físico. Se cierra antes de la versión 1.0 de producción (Issue [número]) |

## 5. Revisión del diseño (SD-3)

La revisión se hace en una pull request de este documento y de [PC] con la plantilla `.github/PULL_REQUEST_TEMPLATE/diseno.md` (PSD-01 §5). Cada ingeniero revisa la parte que no ha redactado. Comprueba, entre otras cosas, que las medidas de seguridad no impiden las funciones esenciales (protección, GOOSE y salidas; CCSC 1 de IEC 62443-4-2). Cada problema se abre como Issue y se trata según PDM-01.

Pull request: [#] · Problemas encontrados: Issues [números] · Cada requisito se enlaza con su elemento de diseño en `registros/matriz-trazabilidad.md`.
