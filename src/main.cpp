#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pines del RFID
#define SS_PIN 5        // Pin SS conectado al GPIO 5 del ESP32
#define RST_PIN 22      // Pin RST conectado al GPIO 22 del ESP32
#define BUZZER_PIN 21 

#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523

int melody[] = {
  NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5, // Subida de tono
  NOTE_C5, NOTE_G4, NOTE_E4, NOTE_C4, // Bajada de tono
  NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, // Final descendente
};

int noteDurations[] = {
  400, 400, 400, 800, // Duraciones de la primera parte
  400, 400, 400, 800, // Duraciones de la segunda parte
  400, 400, 400, 400, 800 // Duraciones del final
};

MFRC522 rfid(SS_PIN, RST_PIN); // Crear objeto para el módulo RFID
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Configuración WiFi y MQTT
const char* ssid = "MEGACABLE-B540"; // Nombre de la red WiFi
const char* password = "F7TMRVC114V3"; // Contraseña de tu red WiFi
//const char* ssid = "CONTROL ESCOLAR"; // Nombre de la red WiFi
//const char* password = "edificioc@1"; // Contraseña de tu red WiFi
//const char* ssid = "Botete"; // Nombre de la red WiFi
//const char* password = "12345678"; // Contraseña de tu red WiFi
//const char* ssid = "MEGACABLE_2.4G_69EC"; // Nombre de la red WiFi
String x = "MEGACABLE-B540";
//const char* password = "Z8X6e3s2e4D8C7N5a2a2"; // Contraseña de tu red WiFi
const char* mqtt_server = "d5e57d2e51ce444ea8dd953e6f0ef5a6.s1.eu.hivemq.cloud"; // URL del broker
const int mqtt_port = 8883; // Puerto MQTT con TLS
const char* mqtt_user = "sergio"; // Usuario de HiveMQ Cloud
const char* mqtt_password = ""; // Contraseña de HiveMQ Cloud

WiFiClientSecure espClient;
PubSubClient client(espClient);

// Función que se ejecuta al recibir un mensaje del broker
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Mensaje recibido en el tópico: ");
  Serial.println(topic);

  lcd.clear(); // Limpia la pantalla LCD antes de mostrar el mensaje
  lcd.setCursor(0, 0); // Comienza en la primera línea

  int currentLine = 0;
  String message = ""; 

  Serial.print("Mensaje: ");
 for (int i = 0; i < length; i++) {
    char character = (char)payload[i];
    message += (char)payload[i];
    if (character == ',') {
      // Si se detecta una coma, cambiar a la siguiente línea
      currentLine = 1; // Cambiar a la línea 1
      lcd.setCursor(0, 1); // Mover el cursor a la segunda línea
    } else {
      // Imprimir el carácter actual en la línea correspondiente
      lcd.print(character);
    }
  }
  if(message == "RFID Registrado")
  {
      //digitalWrite(BUZZER_PIN, HIGH);
      //delay(300);
      //digitalWrite(BUZZER_PIN, LOW);
      //delay(200);
      //digitalWrite(BUZZER_PIN, HIGH);
      //delay(300);
      //digitalWrite(BUZZER_PIN, LOW);
     int delayTime = 500; // Tiempo inicial entre los "pim" (en ms)

  // Contador de "pim" que acelera
  for (int i = 0; i < 10; i++) { // Repetir 10 veces
    tone(BUZZER_PIN, 1000, 100); // Sonido "pim" con frecuencia de 1000 Hz y duración de 100 ms
    delay(delayTime);            // Esperar antes del siguiente "pim"
    delayTime -= 50;             // Reducir el tiempo entre sonidos para acelerar
    if (delayTime < 50) delayTime = 50; // Asegurar que no sea demasiado corto
  }
       digitalWrite(BUZZER_PIN, HIGH);
      delay(1000);
      digitalWrite(BUZZER_PIN, LOW);
  // Simulación de explosión al final
  for (int freq = 2000; freq > 100; freq -= 100) { // Frecuencias decrecientes
    tone(BUZZER_PIN, freq, 50); // Reproducir la frecuencia con una duración corta
    delay(50);                  // Breve pausa entre frecuencias
  }

  }
  Serial.println();
  delay(5000);
  lcd.clear();
}
void imp(String mensaje)
{
  Serial.begin(9600);
  Wire.begin(16, 17);
  lcd.init();           // Inicia la pantalla LCD
  lcd.backlight();      // Enciende la retroiluminación
  lcd.setCursor(0, 0);  
  lcd.print(mensaje);
  
  if (mensaje.length() <= 16) {
    // Si el mensaje es corto, imprimirlo directamente en la primera línea
    lcd.setCursor(0, 0);
    lcd.print(mensaje);
  } else {
    // Si el mensaje es largo, dividirlo en dos partes
    String linea1 = mensaje.substring(0, 16);             // Primeros 16 caracteres
    String linea2 = mensaje.substring(16, mensaje.length()); // Restante

    lcd.setCursor(0, 0); // Imprimir la primera línea
    lcd.print(linea1);

    lcd.setCursor(0, 1); // Imprimir la segunda línea
    lcd.print(linea2);
  }
  delay(3000);
  lcd.clear();
}
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);
  imp("Conectando a    " + x);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado");
  imp("WiFi conectado");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conexión al broker...");
    imp("Intentando conexion al broker...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_password)) {
      Serial.println("Conectado al broker MQTT");
      imp("Conectado al broker MQTT");
      // Suscribirse al tópico "/topic/datos"
      digitalWrite(BUZZER_PIN, HIGH);
      delay(500);
      digitalWrite(BUZZER_PIN, LOW);
      client.subscribe("/topic/datos"); // Sin configuración de QoS explícita
      Serial.println("Suscrito a /topic/datos");
    } else {
      Serial.print("Fallo, rc=");
      imp("Fallo, rc=");
      digitalWrite(BUZZER_PIN, HIGH);
      delay(300);
      digitalWrite(BUZZER_PIN, LOW);
      delay(200);
      digitalWrite(BUZZER_PIN, HIGH);
      delay(300);
      digitalWrite(BUZZER_PIN, LOW);
      Serial.print(client.state());
      Serial.println(" Intentando de nuevo en 5 segundos...");
      imp("Intentando de nuevo en 5 segundos...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  setup_wifi();
  Wire.begin(16, 17);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.init();           // Inicia la pantalla LCD
  lcd.backlight();      // Enciende la retroiluminación
  lcd.setCursor(0, 0);  
  espClient.setInsecure(); // Ignora certificados (solo para pruebas)
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback); // Establece la función callback

  // Inicializar SPI y el lector RFID
  SPI.begin();
  rfid.PCD_Init(); // Inicializar el módulo RFID

  // Verificar si el lector RFID está conectado correctamente
  Serial.print("Versión del Firmware: ");
  byte firmwareVersion = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print("0x");
  Serial.print(firmwareVersion, HEX);
  Serial.println();

  if (firmwareVersion == 0x00 || firmwareVersion == 0xFF) {
    Serial.println("Error al comunicarse con el lector RFID. Verifica las conexiones.");
    while (true); // Detener ejecución si no se detecta el lector
  }

  Serial.println("Lector RFID inicializado correctamente.");
  Serial.println("Acerque una tarjeta RFID al lector.");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Revisa constantemente si hay una nueva tarjeta presente
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    // Mostrar UID de la tarjeta
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      uid += String(rfid.uid.uidByte[i], HEX);
      uid += " ";
    }

    Serial.print("UID de la tarjeta: ");
    Serial.println(uid);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1000);
    digitalWrite(BUZZER_PIN, LOW);
    // Publicar el UID de la tarjeta en el tópico "/topic/rfid"
    bool success = client.publish("/topic/rfid", uid.c_str()); // Sin configuración de QoS
    if (success) {
      Serial.print("UID enviado: ");
      Serial.println(uid);
    } else {
      Serial.println("Error al enviar UID");
    }

    // Detener la comunicación con la tarjeta actual
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  // Asegúrate de seguir verificando si llegan mensajes
  delay(500); // Pequeña demora para evitar saturar el bus SPI
}
