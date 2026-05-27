#include <WebServer.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include "SPIFFS.h"
#include <ESP32Servo.h>

#define servername "braco" // Define the name to server...
Servo servo_base;
Servo servo_horizontal;
Servo servo_vertical;

// GPIO the servo is attached to
static const int servoPin0 = 25; // base
static const int servoPin1 = 33; // horizontal
static const int servoPin2 = 26; // vertical
// Inicia os pinos dos 3 Servos Motores
void init_braco_robotico()
{
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    servo_base.setPeriodHertz(50);
    servo_horizontal.setPeriodHertz(50);
    servo_vertical.setPeriodHertz(50);
    servo_base.attach(servoPin0, 500, 2500);
    servo_horizontal.attach(servoPin1, 500, 2500);
    servo_vertical.attach(servoPin2, 500, 2500);

    servo_vertical.write(0);
    delay(100);
    servo_base.write(90);
    delay(100);
    servo_horizontal.write(180);
    delay(100);

    // // Mover a Base até o centro
    // for (int pos = 0; pos <= 45; pos += 1)
    // {
    //     // in steps of 1 degree
    //     servo_vertical.write(pos);
    //     delay(15);
    // }
    // delay(500);
    //  // Mover Eixo X horizontal do 0 até 90º maximo 150 º no braço
    //  for (int pos = 45; pos >= 0; pos -= 1)
    //  { // goes from 0 degrees to 180 degrees
    //      // in steps of 1 degree
    //      servo_vertical.write(pos);
    //      delay(15);
    //  }
    //  delay(500);
    //  // Mover a Base até o centro
    // for (int pos = 0; pos <= 90; pos += 1)
    // {
    //     // in steps of 1 degree
    //     servo_vertical.write(pos);
    //     delay(15);
    // }
    // delay(500);
    //   // Mover Eixo X horizontal do 0 até 90º maximo 150 º no braço
    //   for (int pos = 90; pos >= 0; pos -= 1)
    //   { // goes from 0 degrees to 180 degrees
    //       // in steps of 1 degree
    //       servo_vertical.write(pos);
    //       delay(15);
    //   }
    //   delay(500);
    // // Mover a Base até o centro
    // for (int pos = 0; pos <= 180; pos += 1)
    // {
    //     // in steps of 1 degree
    //     servo_vertical.write(pos);
    //     delay(15);
    // }
    // delay(500);
    //   // Mover Eixo X horizontal do 0 até 90º maximo 150 º no braço
    //   for (int pos = 180; pos >= 0; pos -= 1)
    //   { // goes from 0 degrees to 180 degrees
    //       // in steps of 1 degree
    //       servo_vertical.write(pos);
    //       delay(15);
    //   }
    //   delay(500);
}

const char *ssid = "BRACO_ROBOTICO_ESP32";
const char *password = "0123456789";
WebServer server(80);

// Manipulador para páginas não encontradas
void handleNotFound()
{
    server.send(404, "text/plain", "Página não encontrada");
}
void initSPIFFS()
{
    if (!SPIFFS.begin())
    {
        Serial.println("An error has occurred while mounting SPIFFS");
    }
    else
    {
        Serial.println("SPIFFS mounted successfully");
    }
}

// Pegar dados do SPIFFS
bool loadFromSPIFFS(String path, String dataType)
{
    Serial.print("Requested page -> ");
    Serial.println(path);
    if (SPIFFS.exists(path))
    {
        File dataFile = SPIFFS.open(path, "r");
        if (!dataFile)
        {
            handleNotFound();
            return false;
        }

        if (server.streamFile(dataFile, dataType) != dataFile.size())
        {
            Serial.println("Sent less data than expected!");
        }
        else
        {
            Serial.println("Page served!");
        }

        dataFile.close();
    }
    else
    {
        handleNotFound();
        return false;
    }
    return true;
}
// Iniciar Wifi no Modo Acess Point
void init_Wifi_AP()
{
    Serial.println("Configuring access point...");
    delay(1);
    if (!WiFi.softAP(ssid, password))
    {
        log_e("Soft AP creation failed.");
        while (1)
            ;
    }
    // Set your preferred server name, if you use "" the address would be http:///
    if (!MDNS.begin(servername))
    {
        Serial.println(F("Error setting up MDNS responder!"));
        ESP.restart();
    }

    Serial.println("MDNS started");

    IPAddress myIP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(myIP);
}
// Rota da Tela Inicial
void handleRoot()
{
    loadFromSPIFFS("/index.html", "text/html");
}
void jquery()
{
    // loadFromSD(SD, "/", "text/js");
    loadFromSPIFFS("/jquery-3.7.1.min.js", "text/js");
}
void base()
{
    String message = "";

    if (server.arg("value") == "")
    { // Parameter not found

        message = "Argument not found";
    }
    else
    { // Parameter found

        message += server.arg("value"); // Gets the value of the query parameter
        servo_base.write(message.toInt());
        Serial.println("Base ----");
        Serial.println(message);
    }

    server.send(200, "text / plain", "OK"); // Returns the HTTP response
}
void horizontal()
{
    String message = "";

    if (server.arg("value") == "")
    { // Parameter not found

        message = "Argument not found";
    }
    else
    { // Parameter found

        message += server.arg("value"); // Gets the value of the query parameter
        servo_horizontal.write(message.toInt());
        Serial.println("Horizontal ----");
        Serial.println(message);
    }

    server.send(200, "text / plain", "OK"); // Returns the HTTP response
}
void vertical()
{
    String message = "";

    if (server.arg("value") == "")
    { // Parameter not found

        message = "Argument not found";
    }
    else
    { // Parameter found

        message += server.arg("value"); // Gets the value of the query parameter
        int valor = message.toInt();
        servo_vertical.write(valor);
        Serial.println("Vertical ----");
        Serial.println(valor);
    }

    server.send(200, "text / plain", "OK"); // Returns the HTTP response
}
void mexer()
{
    String message = "";

    if (server.arg("value") == "")
    { // Parameter not found

        message = "Argument not found";
    }
    else
    { // Parameter found

        message += server.arg("value"); // Gets the value of the query parameter
        servo_vertical.write(message.toInt());           // normal
        servo_horizontal.write(180 - (message.toInt())); // invertido
        Serial.println("dois ----");
        Serial.println(message);
    }

    server.send(200, "text / plain", "OK"); // Returns the HTTP response
}


// subir o server
void init_Server()
{

    server.on("/", HTTP_GET, handleRoot);
    server.on("/jquery-3.7.1.min.js", HTTP_GET, jquery);
    server.on("/servo_base", HTTP_GET, base);
    server.on("/servo_vertical", HTTP_GET, vertical);
    server.on("/servo_horizontal", HTTP_GET, horizontal);
    server.on("/dois", HTTP_GET, mexer);
    server.onNotFound(handleNotFound);
    // Inicia o servidor
    server.begin();
    Serial.println("Server started");
}