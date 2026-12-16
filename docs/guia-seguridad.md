# Guía de seguridad de INFIMO (DEMO)

> **Documento de ejemplo.** Es un modelo para las evidencias de SM-1 (captura P7a). Los datos técnicos de INFIMO son supuestos marcados con «[confirmar]» y el equipo de producto debe sustituirlos antes de usarlo como guía real.

| Campo | Valor |
| --- | --- |
| Procedimiento | PSG-01 |
| Producto y versión | INFIMO, firmware v1.0 [confirmar] |
| Versión del documento | 0.1 (borrador) |
| Fecha | 16/12/2026 |
| Autor | EXXN |
| Aprobado por | Pendiente |

## 1. Objeto, alcance y soporte
Esta guía explica cómo instalar, configurar, operar y retirar INFIMO de forma segura. Está dirigida al instalador, al administrador de la subestación y al proveedor de servicios del cliente. Cumple los requisitos SG-1 a SG-7 de IEC 62443-4-1 según el procedimiento PSG-01.

INFIMO es un equipo de protección y maniobra IEC 61850. Incluye el equipo, su aplicación de gestión, el colector y el servidor de autorización. La guía se refiere a la versión de firmware indicada en la cabecera y se entrega con cada versión.

**Periodo de soporte.** EXXN da soporte de seguridad a INFIMO durante 5 años desde la fecha de comercialización de cada versión [confirmar fecha de inicio]. El mismo periodo figura en la especificación del producto. Durante ese tiempo se publican actualizaciones de seguridad según el apartado 6. Al terminar, EXXN avisa a los clientes con antelación y deja de publicar parches.

## 2. Defensa en profundidad del producto (SG-1)
INFIMO no depende de una sola medida. Cada capa reduce el daño si la anterior falla:

| Capa | Capacidad de seguridad | Amenaza que cubre |
| --- | --- | --- |
| Arranque | Arranque seguro: el equipo solo ejecuta firmware con firma válida; la clave de verificación está en el elemento seguro ATECC608C | Firmware alterado o no autorizado |
| Gestión | Autenticación de cada sesión del protocolo de gestión y autorización por rol en el servidor de autorización | Suplantación y uso no autorizado de la gestión |
| Comunicaciones | Control de los mensajes aceptados en cada interfaz Ethernet | Mensajes mal formados o repetidos |
| Registro | Registro de eventos de seguridad, enviado al colector | Actividad no detectada |
| Protección | Lógica de protección en la lógica programable, aislada de la gestión | Un fallo de la gestión que afecte a la protección |

**Amenazas que quedan sin cubrir** (del modelo de amenazas) [confirmar con el modelo de amenazas de PSR-01]:

- El acceso físico al equipo. INFIMO no protege contra quien tiene el equipo en la mano; lo cubre el entorno (apartado 3).
- La denegación de servicio por saturación de la red. Se limita, pero no se elimina.

**Medidas que debe aplicar el usuario** ante los riesgos conocidos: no exponer la gestión a redes no confiables, aplicar las actualizaciones de seguridad dentro del plazo del apartado 6 y revisar los registros de seguridad del colector.

## 3. Medidas esperadas en el entorno (SG-2)
La seguridad de INFIMO supone que la instalación proporciona lo siguiente. Si alguna falta, el riesgo recae en el usuario.

| Medida del entorno | Motivo |
| --- | --- |
| Acceso físico restringido a armarios y salas de equipos | INFIMO no cubre el acceso físico (apartado 2) |
| Red de gestión separada de la red de procesos y de las redes corporativas | Limita quién puede alcanzar el protocolo de gestión |
| Cortafuegos entre la subestación y el exterior, con solo los flujos necesarios | Evita el acceso remoto no controlado |
| Puertos de depuración tapados o desactivados en equipos instalados | Un puerto de consola o depuración abierto permite saltarse la gestión [confirmar] |
| Sincronización de hora de una fuente confiable | Los registros de seguridad necesitan fechas fiables |
| Copia y custodia de las claves y certificados de la organización | Una clave perdida o robada obliga a emitir otra |

Si la gestión de defectos de EXXN descubre una medida adicional, se añade a esta tabla en la siguiente versión de la guía.

## 4. Guía de fortificación (SG-3)
Este capítulo da las instrucciones para instalar y mantener INFIMO de forma segura.

**Instalación e integración.** Conecta cada interfaz Ethernet solo a la red prevista y sigue el apartado 3. El protocolo de gestión, la aplicación de gestión, el colector y el servidor de autorización se integran con las aplicaciones del cliente por las interfaces que describe el manual de integración [confirmar]. Si se usan componentes de terceros en la instalación, deben cumplir el mismo contexto de seguridad.

**Opciones de seguridad.** Para cada una se indica su papel, sus valores y cómo cambiarla:

| Opción | Papel en la defensa en profundidad | Valor por defecto | Cómo cambiarla |
| --- | --- | --- | --- |
| Verificación de la firma del firmware | Capa de arranque | Activada, no se puede desactivar | No configurable |
| Autenticación de sesiones de gestión | Capa de gestión | Activada | No configurable |
| Roles y permisos | Capa de gestión | Rol de solo lectura para cuentas nuevas | Aplicación de gestión o servidor de autorización |
| Envío de registros al colector | Capa de registro | Desactivado [confirmar] | Aplicación de gestión |
| Consola de depuración | Solo mantenimiento | Desactivada en equipos entregados [confirmar] | Solo con acceso físico y procedimiento de EXXN |

**Herramientas.** La aplicación de gestión sirve para administrar el equipo, el colector para supervisar eventos y detectar incidentes, y las herramientas de verificación de firma de PSM-05 para comprobar las actualizaciones recibidas.

**Mantenimiento periódico.** Revisar los registros del colector, aplicar las actualizaciones según el apartado 6, revisar las cuentas y los roles (apartado 5) y confirmar que las medidas del entorno (apartado 3) siguen vigentes. Se recomienda hacerlo cada trimestre [confirmar].

**Notificar incidentes.** Si detectas un incidente o una vulnerabilidad en INFIMO, notifícalo a EXXN por el canal de PDM-01 §2.2 [indicar dirección o formulario]. Indica la versión, qué observaste y cuándo. EXXN acusa recibo en el plazo que fija PDM-01.

**Buenas prácticas.** Usa cuentas nominales, aplica el mínimo privilegio, no compartas credenciales y conserva los registros el tiempo que exija tu política.

## 5. Operación segura (SG-5) y gestión de cuentas (SG-6)
**Qué debe hacer el usuario.** El administrador es responsable de:

- gestionar los certificados y las contraseñas de las cuentas, y renovarlos antes de que caduquen;
- hacer copia de la configuración y custodiarla con acceso restringido;
- revisar los registros del colector y actuar ante los eventos de seguridad;
- responder a los incidentes y notificarlos a EXXN (apartado 4).

**Suposiciones.** La seguridad de INFIMO depende de que los administradores sean de confianza y estén formados, de que no compartan credenciales y de que no desactiven las medidas del entorno (apartado 3).

**Ficha de cuentas.** INFIMO tiene estas cuentas y accesos [confirmar todas con el equipo de producto]:

| Cuenta o acceso | Para qué sirve | Permisos | Valor por defecto | Cómo cambiarlo |
| --- | --- | --- | --- | --- |
| Administrador de la aplicación de gestión | Configurar el equipo y los usuarios | Todos | Sin cuenta por defecto; se crea en la instalación | Aplicación de gestión |
| Operador | Consultar estado y registros | Solo lectura | Se crea por el administrador | Servidor de autorización |
| Cuenta de servicio del colector | Recibir los registros del equipo | Solo envío de registros | Credencial única por instalación | Servidor de autorización |
| Cuenta del servidor de autorización | Administrar roles | Gestión de roles | Credencial única por instalación | Servidor de autorización |
| Consola de depuración | Mantenimiento de EXXN | Total | Desactivada [confirmar] | Solo con acceso físico y procedimiento de EXXN |

No se entrega ninguna cuenta con contraseña genérica. Si una instalación crea una cuenta de servicio, debe cambiar su nombre y su credencial al instalarla.

## 6. Actualizaciones y notificación de vulnerabilidades
EXXN publica actualizaciones de seguridad durante el periodo de soporte (apartado 1). Cada aviso de actualización indica qué problema corrige, su gravedad CVSS 4.0, las versiones afectadas y cómo instalarla.

**Plazos.** EXXN entrega la corrección dentro del plazo de PSUM-01 según la gravedad del problema [confirmar plazos con PSUM-01]. Si una vulnerabilidad se explota activamente, el plazo es de 30 días.

**Cómo recibir y verificar.** Las actualizaciones se publican en la web de soporte [confirmar dirección] y se avisa a los clientes registrados. Antes de instalar, comprueba la firma del paquete con la herramienta de verificación indicada en el aviso. INFIMO solo ejecuta firmware con firma válida, pero comprobarlo antes evita instalar el paquete equivocado.

**Compatibilidad.** El aviso indica con qué sistemas operativos y componentes de terceros se ha cualificado la actualización. No instales una actualización en un entorno no cualificado sin consultar a EXXN.

**Notificar una vulnerabilidad.** Sigue el apartado 4. EXXN la analiza, la valora y la divulga según PDM-01.

## 7. Retirada segura (SG-4)
Antes de retirar o desechar un INFIMO, sigue estos pasos [confirmar el procedimiento de borrado con el equipo de producto]:

1. **Desconectar.** Retira el equipo de la red y de la instalación según el manual de instalación.
2. **Quitar las referencias del entorno.** Elimina el equipo de la aplicación de gestión, del colector, del servidor de autorización y de las listas de acceso o reglas de cortafuegos que lo mencionen. Revoca sus certificados y credenciales.
3. **Borrar los datos del equipo.** Ejecuta el borrado seguro, que elimina la configuración, los registros, las credenciales y las claves guardadas en el equipo, incluidas las del elemento seguro.
4. **Comprobar el borrado.** Verifica que el equipo vuelve al estado de fábrica y que no conserva datos del cliente.
5. **Desechar.** Si el borrado no se pudo completar, destruye el equipo físicamente o devuélvelo a EXXN, de modo que no se puedan recuperar los datos que no se borraron. Entrega los residuos electrónicos a un gestor autorizado.
