#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// CONFIGURACION DEL SENSOR 
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// RED WIFI DEL INVERNADERO
const char* ssid = "INVERNADERO_ESP32";
const char* password = "CAMBIA_ESTA_CLAVE"; // Usa una clave propia de al menos 8 caracteres

// SERVIDOR WEB
WebServer server(80);

// VARIABLES DEL SENSOR
float temperatura = NAN;
float humedad = NAN;

bool sensorOK = false;

unsigned long tiempoAnterior = 0;
const unsigned long intervalo = 2500;

// PAGINA WEB
const char pagina[] PROGMEM = R"rawliteral(
<!DOCTYPE html>    
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Invernadero Inteligente</title>

  <style>
    body {
      font-family: Arial;
      text-align: center;
      background: #e8f5e9;
      margin: 0;
      padding: 20px;
    }

    h1 { color: #2e7d32; }

    .contenedor {
      background: white;
      padding: 20px;
      margin: 15px auto;
      max-width: 350px;
      border-radius: 15px;
      box-shadow: 0 3px 10px #aaa;
    }

    .dato {
      font-size: 35px;
      color: #1565c0;
      font-weight: bold;
    }

    p { font-size: 18px; }
  </style>
</head>

<body>

  <h1>Invernadero Inteligente</h1>
  <p>Monitoreo de temperatura y humedad</p>

  <div class="contenedor">
    <p>Temperatura</p>
    <div class="dato" id="temp">-- °C</div>
  </div>

  <div class="contenedor">
    <p>Humedad</p>
    <div class="dato" id="hum">-- %</div>
  </div>

  <p id="estado">Conectando con el sensor...</p>

  <script>
    function actualizarDatos() {
      fetch('/datos')
        .then(response => response.json())
        .then(data => {

          if (data.error) {
            document.getElementById('estado').innerHTML =
              'Error al leer el sensor DHT22';
          } else {
            document.getElementById('temp').innerHTML =
              data.temperatura + ' °C';

            document.getElementById('hum').innerHTML =
              data.humedad + ' %';

            document.getElementById('estado').innerHTML =
              'Datos actualizados correctamente';
          }
        })
        .catch(() => {
          document.getElementById('estado').innerHTML =
            'Error de conexion';
        });
    }

    actualizarDatos();
    setInterval(actualizarDatos, 5000);
  </script>

</body>
</html>
)rawliteral";

// PAGINA PRINCIPAL
void paginaPrincipal() {
  server.send(200, "text/html", pagina);
}

// DATOS DEL SENSOR
void obtenerDatos() {

  if (!sensorOK) {
    server.send(200, "application/json",
                "{\"error\":true}");
    return;
  }

  String respuesta = "{";

  respuesta += "\"temperatura\":";
  respuesta += String(temperatura, 1);

  respuesta += ",\"humedad\":";
  respuesta += String(humedad, 1);

  respuesta += ",\"error\":false";
  respuesta += "}";

  server.send(200, "application/json", respuesta);
}

// CONFIGURACION INICIAL
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("Iniciando invernadero inteligente...");

  // INICIAR SENSOR
  dht.begin();

  // CONFIGURAR WIFI
  WiFi.mode(WIFI_AP);

  WiFi.setSleep(false);

  WiFi.setTxPower(WIFI_POWER_19_5dBm);

  // CREAR RED WIFI
  bool resultado = WiFi.softAP(
    ssid,
    password
  );

  if (resultado) {

    Serial.println("WIFI INICIADO CORRECTAMENTE");

    Serial.print("Nombre de red: ");
    Serial.println(ssid);

    Serial.print("Direccion IP: ");
    Serial.println(WiFi.softAPIP());

  } else {

    Serial.println("ERROR AL INICIAR WIFI");

  }

  // CONFIGURAR SERVIDOR
  server.on("/", paginaPrincipal);
  server.on("/datos", obtenerDatos);

  server.begin();

  Serial.println("Servidor web iniciado");

}

// BUCLE PRINCIPAL
void loop() {

  // ATENDER SOLICITUDES WEB
  server.handleClient();

  // LEER SENSOR CADA 2.5 SEGUNDOS
  if (millis() - tiempoAnterior >= intervalo) {

    tiempoAnterior = millis();

    float nuevaTemperatura = dht.readTemperature();
    float nuevaHumedad = dht.readHumidity();

    if (!isnan(nuevaTemperatura) &&
        !isnan(nuevaHumedad)) {

      temperatura = nuevaTemperatura;
      humedad = nuevaHumedad;

      sensorOK = true;

      Serial.print("Temperatura: ");
      Serial.print(temperatura);
      Serial.println(" °C");

      Serial.print("Humedad: ");
      Serial.print(humedad);
      Serial.println(" %");

    } else {

      sensorOK = false;

      Serial.println("ERROR: No se pudo leer el DHT22");

    }
  }
}