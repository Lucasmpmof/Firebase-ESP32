/*
===========================================================
 TEMPLATE DE ESTUDOS
 ESP32 + FirebaseClient v2.2.11 (Mobizt)
===========================================================

Objetivo:
    Este template será utilizado durante todo o curso.

    A infraestrutura (WiFi, autenticação, Firebase,
    SSL e tratamento de respostas) permanece sempre igual.

    Apenas a função lesson() será modificada
    durante cada aula.

===========================================================
*/
//DHT Sensor
#include <DHT.h>

#define DHTPIN 33    // Pino onde o pino DATA do sensor está conectado
#define DHTTYPE DHT22   // Definição do modelo do sensor (DHT22 ou AM2302)

DHT dht(DHTPIN, DHTTYPE);

#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <ArduinoJson.h>

//===========================================================
// Wi-Fi
//===========================================================

#define WIFI_SSID      "Wokwi-GUEST"
#define WIFI_PASSWORD  ""

//===========================================================
// Firebase
//===========================================================

#define API_KEY "AIzaSyCJF5H7i5yjnVqppRniozw1BdmB3xR4sFI"

#define DATABASE_URL "https://estudos-firebase-d23ed-default-rtdb.firebaseio.com/"


//===========================================================
// Objetos de Rede
//===========================================================

WiFiClientSecure ssl;

//===========================================================
// Objetos de Autenticação
//===========================================================

UserAccount user(API_KEY);

FirebaseApp app;

//===========================================================
// Objetos do Firebase
//===========================================================

AsyncClientClass client(ssl);

RealtimeDatabase Database;

AsyncResult result;
AsyncResult sensor_A;
AsyncResult getAlerta;


void connectWiFi();

void configureSSL();

void configureFirebase();

void authHandler(AsyncResult &aResult);

void processResult();

void lesson();

void firebaseCallback(AsyncResult &aResult);

float temperature();

void printResult();

void AlertaCallBack();




void setup()
{
    Serial.begin(115200);
    dht.begin();

    connectWiFi();

    configureSSL();

    configureFirebase();

}

//===========================================================
// Loop
//===========================================================

void loop()
{
    // Mantém a biblioteca funcionando.
    app.loop();


    // Processa respostas do Firebase.
    processResult();

    // Aguarda autenticação.
    if (!app.ready())
        return;

    // Código da aula.
    lesson();

}

//===========================================================
// Wi-Fi
//===========================================================

void connectWiFi()
{
    Serial.println();
    Serial.println("Conectando ao WiFi...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(300);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi conectado.");
}

//===========================================================
// SSL
//===========================================================

void configureSSL()
{
    ssl.setInsecure();
}

//===========================================================
// Firebase
//===========================================================

void configureFirebase()
{
    signup(
        client,
        app,
        getAuth(user),
        authHandler,
        "auth"
    );

    app.getApp<RealtimeDatabase>(Database);

    Database.url(DATABASE_URL);
}

//===========================================================
// Callback de autenticação
//===========================================================

void authHandler(AsyncResult &aResult)
{
    if (aResult.isError())
    {
        Serial.print("[AUTH ERROR] ");

        Serial.println(aResult.error().message());
    }
}

//===========================================================
// Processamento das respostas
//===========================================================
void AlertaCallBack(AsyncResult &getAlerta){
    if (getAlerta.available())
    {
        RealtimeDatabaseResult &RTDB = getAlerta.to<RealtimeDatabaseResult>();;
        if (getAlerta.uid() == "Alerta_1"){
            String alerta_1 = RTDB.to<String>();
            Serial.print("ALerta ACIONADO: ");
            Serial.println(alerta_1);
            
        }
           
    }
    
}
void printResult(AsyncResult &result) {
    if (result.isError())
    {
        // Se a internet cair ou o token do Firebase expirar, cai aqui
        Serial.printf("Erro ao enviar para o Firebase: %s (Código: %d)\n", 
                      result.error().message().c_str(), result.error().code());
    }
    if (result.available())
    {
        Serial.println("Valor enviado com sucesso!");
    }

}


void processResult()
{
    
    if (sensor_A.available())
    {
        if (sensor_A.isError())
    {
        Serial.print("Erro ao ler Firebase: ");
        Serial.println(sensor_A.error().message());
        return;
    }
        RealtimeDatabaseResult &RTDB = sensor_A.to<RealtimeDatabaseResult>();
        String Jsonrecebido = RTDB.to<String>();
        
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, Jsonrecebido);
        if(!err){
            bool presenca = doc["presenca"];
            float peso = doc["peso"];
            float temperatura = doc["temp"];

            Serial.printf("presenca: %s, peso: %.2f, temperatura: %.2f\n",
              presenca ? "true" : "false", peso, temperatura);
        }
        else {
            Serial.print("Falha ao decodificar o JSON recebido: ");
            Serial.println(err.c_str());
        }
    }
}

//===========================================================
// Laboratório
//===========================================================

void lesson()
{
    static unsigned int tempoAnterior = 0;
    const unsigned long intervalo = 5000;
    unsigned long agora = millis();


    if (agora - tempoAnterior >= 8000)
    {
        tempoAnterior = agora;
        Database.get(client, "/sistemas/alertas/alerta_1", AlertaCallBack, false, "Alerta_1");
    }
}


void firebaseCallback(AsyncResult &aResult)
{ 
    if (!aResult.available())
        return;

    RealtimeDatabaseResult &RTDB = aResult.to<RealtimeDatabaseResult>();
    if(aResult .uid() == "numero"){
        int numero = RTDB.to<int>();
        Serial.print("NUmero vindo de callback");
        Serial.print(numero);
    }
}

