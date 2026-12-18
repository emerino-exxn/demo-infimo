| Código | Título | Versión | Fecha | Autor | Aprobado por |
| --- | --- | --- | --- | --- | --- |
| INFIMO-08 | Componentes externos y SBOM de INFIMO | 0.1 | 18/12/2026 | EXXN | Responsable de producto (PSM-04 §2); el asesor de seguridad revisa las evaluaciones con medidas compensatorias o vulnerabilidades de CVSS 4,0 o más |

Procedimiento: PSM-04 (SM-9, SM-10) y PSUM-01 §4 (SUM-3). Cada versión publicada lleva esta lista y su SBOM en formato CycloneDX o SPDX, en `registros/sbom/<versión>/`, de modo que la etiqueta de la versión la incluye.

## 1. SBOM de la versión

| Componente | Versión | Origen | Licencia | Función | Soporte hasta | Vulnerabilidades abiertas |
| --- | --- | --- | --- | --- | --- | --- |
| SoC Zynq-7010 (AMD), incluida su BootROM | [revisión de silicio] | AMD | Propietaria | Procesador y lógica programable | [Rellenar] | [Consulta NVD y avisos de AMD, fecha] |
| Elemento seguro ATECC608C-TFLXTLS (Microchip) | [revisión] | Microchip | Propietaria | Clave del equipo, firmas, verificaciones y ECDH | [Rellenar] | [Rellenar] |
| Biblioteca de acceso al ATECC608C [confirmar: CryptoAuthLib] | [versión] | Microchip | [licencia] | Controlador del elemento seguro | [Rellenar] | [Rellenar] |
| Sistema operativo o RTOS del procesador [confirmar] | [versión] | [origen] | [licencia] | [Rellenar] | [Rellenar] | [Rellenar] |
| Biblioteca criptográfica del firmware [confirmar] | [versión] | [origen] | [licencia] | AES-GCM, HKDF, SHA-256 | [Rellenar] | [Rellenar] |
| Pila IEC 61850 / GOOSE / PRP-HSR [confirmar si es propia o de terceros] | [versión] | [origen] | [licencia] | Comunicaciones de proceso | [Rellenar] | [Rellenar] |
| Bibliotecas de la aplicación de gestión, el colector, el servidor de autorización y las herramientas (TLS, TPM, Python) [confirmar] | [versión] | [origen] | [licencia] | [Rellenar] | [Rellenar] | [Rellenar] |

**Cómo se genera la evidencia:** el fichero CycloneDX se genera en la compilación de la versión (por ejemplo, con `cyclonedx-py` para el software Python y a partir de la lista fijada de dependencias del firmware), se guarda junto a la etiqueta y se contrasta con el análisis de composición de los binarios (INFIMO-09, apartado 4).

## 2. Evaluación de cada componente (SM-9)

Una ficha por componente, con los puntos de PSM-04 §3. Está iniciada la del elemento seguro; las demás se completan igual.

| Aspecto | ATECC608C |
| --- | --- |
| a) Contexto y defensa en profundidad | Capa «datos y claves»: guarda la clave del equipo, que no deja leer, y el estado de propiedad; hace las firmas, verificaciones y ECDH (INFIMO-07, apartado 3) |
| b) Rigor de implementación | [Certificaciones o evaluaciones del fabricante del componente] |
| c) Verificación y validación | [Pruebas del fabricante; las de EXXN: las de INFIMO-09 que lo ejercitan] |
| d) Avisos y parches | Suscripción a los avisos de seguridad de Microchip [confirmar canal] |
| e) Documentación de seguridad | Hoja de datos y guía de configuración TrustFLEX |
| f) Soporte | Microchip, [hasta cuándo] |
| Desarrollo a medida (SM-10) | No: componente de catálogo |
| Riesgo y decisión | [Se acepta / con medidas / se rechaza], [fecha], [quién] |

## 3. Vigilancia de vulnerabilidades

| Fecha | Alcance (SBOM completa o aviso) | Fuente | Resultado | Issues | Persona |
| --- | --- | --- | --- | --- | --- |
| [dd/mm/aaaa] | SBOM completa | NVD | [Sin vulnerabilidades / lista] | [#] | [Rellenar] |

Se repite al menos una vez al trimestre y siempre antes de publicar una versión o un parche (PSM-04 §3).
