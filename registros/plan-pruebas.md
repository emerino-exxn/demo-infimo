# Plan de pruebas (DEMO)

| Prueba | Requisito | Pasos | Datos | Resultado esperado |
| --- | --- | --- | --- | --- |
| PT-001 | REQ-001 | 1. Inyectar corriente por encima del umbral. 2. Observar el interruptor | 120 % del umbral | El interruptor se abre |
| PT-002 | REQ-002 | 1. Enviar una orden de gestión sin autenticar | Orden sin credenciales | La orden se rechaza y se anota el evento |
| PT-003 | REQ-003 | 1. Cargar un firmware con firma alterada | Fichero modificado | La instalación se rechaza |
| PT-004 | REQ-004 | 1. Provocar un intento de acceso fallido. 2. Leer el registro | Usuario inexistente | El registro contiene el evento |
