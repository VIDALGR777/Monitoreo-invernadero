# Invernadero Inteligente · ITSPe

Proyecto escolar para monitorear temperatura y humedad con un sensor DHT22 y una placa ESP32. El ESP32 crea una red Wi-Fi propia y sirve una página web sencilla con las lecturas.

## Componentes y herramientas

- Placa ESP32 Dev Module (módulo/chip indicado: ESP32-D0WD-V3).
- Sensor DHT22.
- Arduino IDE.
- Paquete de placas **esp32 by Espressif Systems**.
- Biblioteca que proporciona `DHT.h` (anota aquí el nombre exacto que instalaste; por ejemplo, Adafruit DHT sensor library si esa fue la que usaste).

## Conexiones

El programa define el pin de datos del DHT22 como **GPIO 4** (`DHTPIN 4`). Completa la tabla con el cableado real de tu montaje; consulta la etiqueta o ficha de tu módulo/sensor para alimentación y pinout.

| DHT22 | ESP32 |
|---|---|
| DATA | GPIO 4 |
| VCC | Completar según el módulo usado |
| GND | GND |

## Puesta en marcha

1. Instala Arduino IDE y el paquete de placas ESP32 de Espressif Systems.
2. Instala la biblioteca DHT que proporciona `DHT.h`.
3. Abre `src/invernadero_inteligente.ino` y selecciona **ESP32 Dev Module** en el menú de placas.
4. Reemplaza `CAMBIA_ESTA_CLAVE` por una contraseña propia de al menos 8 caracteres. No publiques credenciales reales.
5. Selecciona el puerto correspondiente y carga el programa.
6. Abre el monitor serie a **115200 baudios** para ver el estado y la dirección IP.
7. Conecta el teléfono o computadora a la red `INVERNADERO_ESP32`, luego abre en el navegador la dirección IP que muestra el monitor serie (normalmente la dirección del punto de acceso).

## Cómo funciona

- El ESP32 inicia el DHT22 y crea una red Wi-Fi en modo punto de acceso.
- Cada 2.5 segundos intenta leer temperatura y humedad.
- La ruta `/` muestra la interfaz web.
- La ruta `/datos` responde con las mediciones en JSON.
- La página consulta `/datos` cada 5 segundos y actualiza los valores.

## Estructura

- `src/invernadero_inteligente.ino`: programa para Arduino IDE.
- `docs/conexiones.md`: notas de montaje y datos que faltan documentar.
- `index.html`: página del proyecto, preparada para GitHub Pages, con galería interactiva de fotos.
- `images/`: fotos reales de pruebas, conexiones, panel solar y el invernadero del ITSPe.

## Estado de la documentación

Completa los datos pendientes de la conexión y el nombre exacto de la biblioteca DHT. La galería permite cambiar de foto con las miniaturas, las flechas o el teclado; también puedes ampliar cada imagen.
