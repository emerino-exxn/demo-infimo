/* Módulo de gestión de INFIMO. Código de ejemplo para el repositorio DEMO. */
#include <stddef.h>
#include <string.h>

#define MAX_ORDEN 64

int procesar_orden(const char *orden, size_t longitud, int autenticado)
{
    char copia[MAX_ORDEN];

    if (!autenticado) {
        return -1;              /* REQ-002: orden rechazada */
    }
    if (longitud >= MAX_ORDEN) {
        return -2;              /* regla de codificación 1 */
    }
    memcpy(copia, orden, longitud);
    copia[longitud] = '\0';
    return 0;
}
