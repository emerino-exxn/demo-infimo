| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-09 | Plan de pruebas de seguridad de INFIMO | 0.1 | 18/12/2026 | EXXN y CIRCE | Pendiente: responsable de pruebas (CIRCE) y responsable de producto (PSM-02 §3.1) |

Procedimiento: PSVV-01 (SVV-1 a SVV-5) y PSM-01 §7 (pruebas repetibles). Los casos concretos y sus ejecuciones los aporta CIRCE (apartado 1). Los fallos se abren como Issues con la etiqueta «seguridad» y se tratan según PDM-01.

**Producto:** INFIMO · **Versión probada:** firmware `4.0.0-dev.218+ff7771f`, hardware revisión 1.2, unidad nº de serie `0123485F3BB6240201` ([PC] 1.2). Para la versión 1.0 se repiten las pruebas sobre la versión que se entrega, identificada por su hash (PSM-03 §3.5).

## 1. Reparto entre EXXN y CIRCE, y trazabilidad

CIRCE es el responsable de pruebas nombrado para INFIMO y es una organización independiente de EXXN (SVV-5). Saber qué debe cumplir el producto no resta independencia: la independencia está en que quien diseña, ejecuta y firma las pruebas no ha diseñado ni programado el producto (PSVV-01 §6). Por eso:

| Qué | Quién | Cómo |
| --- | --- | --- |
| Requisitos de seguridad que hay que comprobar | EXXN | Entrega a CIRCE la especificación INFIMO-05 (con el SL-C 2 por FR), el modelo de amenazas INFIMO-03 y la guía de seguridad INFIMO-13. CIRCE participa en su revisión como «probadores» (SR-5) |
| Diseño de los casos de prueba y elección de herramientas | CIRCE | Cada caso lleva un identificador propio de CIRCE y el requisito (RQ-nnn o CR/EDR) o la amenaza (T-nn) que comprueba |
| Ataques y pruebas de penetración | CIRCE u otra organización independiente | EXXN no les da herramientas ni ataques: solo el comportamiento esperado ([PC] cap. 12) |
| Ejecución, informe y firma | CIRCE | Informes con versión probada, equipo, herramientas, fecha, persona y resultado (PSM-01 §7) |
| Matriz de trazabilidad | EXXN | El responsable de producto copia en la columna «Prueba» de INFIMO-06 el identificador del caso de CIRCE y, con su informe, pasa el requisito a «probado» |
| Fallos | EXXN | Cada fallo del informe se abre como Issue «seguridad» y sigue PDM-01 |

ALTER no forma parte de este plan: su evaluación según IEC 62443-4-2 es la de la certificación, no una prueba del proceso de EXXN, y la hace sobre la documentación y el producto que EXXN le entrega.

## 2. Cuándo y dónde se prueba

| Punto | Contenido |
| --- | --- |
| Pruebas que exige la ficha de alcance (INFIMO-02) | SVV-1, SVV-2, SVV-3 y SVV-4 |
| Entorno de pruebas | Banco de CIRCE ([PC] 9.2): la unidad, un ordenador de gestión con la aplicación y el colector, el servidor de autorización y la red IEC 61850, que reproduce el contexto de INFIMO-03 |
| Diferencias con el contexto de seguridad | [CIRCE las anota en cada informe; por ejemplo, red de laboratorio en lugar de subestación] |
| Versión probada | La del encabezado, identificada por su hash: [SHA-256 del paquete de firmware] |

## 3. Pruebas y herramientas

Todo requisito de seguridad tiene al menos una prueba y toda mitigación del modelo de amenazas, dos: que funciona y un intento de saltársela (PSVV-01 §3).

| Prueba | Qué se hace | Herramienta o método | Interfaces o elementos cubiertos |
| --- | --- | --- | --- |
| SVV-1 a) Funcionales | Al menos una por requisito de INFIMO-05 | [CIRCE] | Todos los RQ |
| SVV-1 b) Rendimiento y escalabilidad | Funciones de seguridad con la carga máxima: 4 slots de sesión, un handshake y un documento por segundo, ritmo del registro | [CIRCE] | IF-01 |
| SVV-1 c) Límites, estrés y entradas mal formadas | Tramas truncadas, tamaños límite, ráfagas | [CIRCE] | IF-01, IF-07 |
| SVV-2 Mitigaciones | Funcionamiento e intento de saltarse cada mitigación de INFIMO-03 | [CIRCE] | T-01 a T-26 |
| SVV-3 a) Casos de abuso y fuzzing | Fuzzing del protocolo de gestión y del servidor | [CIRCE; por ejemplo, boofuzz o un dissector Wireshark propio (`tools/wireshark`)] | IF-01, IF-07 |
| SVV-3 b) Superficie de ataque | Vías de entrada y salida, permisos y servicios | Revisión con las fichas de interfaz de INFIMO-07 | IF-01 a IF-09 |
| SVV-3 c) Escaneo de vulnerabilidades conocidas | Desde fuera, en las interfaces de red | [CIRCE; el equipo no tiene IP: el escaneo aplica al servidor y al ordenador de gestión] | IF-07, IF-08 |
| SVV-3 d) Composición de los binarios | Firmware, aplicación, colector y servidor | Apartado 4 | Todos los binarios entregados |
| SVV-3 e) Gestión de recursos | Pruebas de larga duración con vigilancia de memoria y pila en el equipo; AddressSanitizer o Valgrind en PC | [CIRCE o EXXN con persona independiente] | Equipo y software de PC |

**Fuente de vulnerabilidades (SVV-3):** NVD, consultada el mismo día de la prueba; la fecha se anota en cada informe.

## 4. Composición de los binarios (SVV-3 d)

| Debe detectar | Binario | Herramienta o método | Aprobado por el asesor |
| --- | --- | --- | --- |
| 1) Vulnerabilidades conocidas en los componentes | Firmware y software de PC | cve-bin-tool sobre los binarios y sobre la SBOM (INFIMO-08) | |
| 2) Enlace con bibliotecas vulnerables | Firmware y software de PC | cve-bin-tool y SBOM | |
| 3) Incumplimiento de reglas de seguridad (PSI-01) | Firmware (ELF) | Búsqueda de funciones prohibidas con `nm` o `readelf` | [JO, si es método alternativo] |
| 4) Ajustes de compilación peligrosos | Firmware (ELF) | `readelf` sobre un ELF compilado con `-frecord-gccswitches` | [JO, si es método alternativo] |

## 5. Pruebas de penetración (SVV-4)

| Punto | Contenido |
| --- | --- |
| ¿Se hace? | Sí |
| Quién | [CIRCE, si su contrato lo incluye, u otra organización independiente con conocimiento de equipos IEC 61850] |
| Alcance | Equipo, solución completa, interfaces, defensa en profundidad y guía de seguridad |
| Método | Manual y con herramientas, a criterio del probador |
| Informe | Método, hallazgos, cómo reproducirlos y gravedad. Confidencial: se guarda con acceso restringido (PSM-03 §3.6) |

## 6. Independencia de quien prueba (SVV-5)

| Prueba | Independencia exigida | Quién la hace | Cumple |
| --- | --- | --- | --- |
| SVV-1 y SVV-2 | Departamento independiente | CIRCE | Sí: organización externa |
| SVV-3 | Persona independiente | CIRCE | Sí |
| SVV-4 | Departamento u organización independiente | [CIRCE u otra organización] | Sí |

La comprobación detallada está en los nombramientos de INFIMO (repositorio de la empresa). Los asistentes de inteligencia artificial no aportan independencia.

## 7. Registros

| Registro | Dónde |
| --- | --- |
| Plan y casos de prueba de CIRCE, con su requisito o amenaza | `registros/pruebas/` (INFIMO-10) |
| Informes de CIRCE, salidas de herramientas y fecha de consulta de la NVD | `registros/pruebas/` |
| Informe de penetración | `registros/pruebas/` con acceso restringido |
| Fallos, decisiones y nueva comprobación | Issues «seguridad» |
