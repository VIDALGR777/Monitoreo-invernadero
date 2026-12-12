# Montaje y conexiones

El sketch utiliza el pin **GPIO 4** para la señal DATA del DHT22 (`DHTPIN 4`). Registra aquí el cableado que usaste realmente y agrega una foto nítida antes de publicar.

| Señal del DHT22 | Conexión ESP32 | Nota |
|---|---|---|
| DATA | GPIO 4 | Definido en el código |
| VCC | Pendiente de confirmar | Depende del módulo/sensor concreto |
| GND | GND | Tierra común |

**Pendiente:** identificar si se usó un módulo DHT22 o el sensor desnudo; completar alimentación y cualquier resistencia externa según el componente real. No asumir el pinout solo por el color de los cables.
