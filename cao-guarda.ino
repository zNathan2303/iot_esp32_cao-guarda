#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// Credenciais
const char* ssid = "Nathan";
const char* password = "asdfghjk";

// Pinos dos LEDs
const int PINO_LED_SUCESSO = 18;
const int PINO_LED_ERRO = 19;

// URL
const char* serverName = "https://jsonplaceholder.typicode.com/todos/1";

void conectarWiFi() {
  Serial.print("Conectando ao Wi-Fi");

  WiFi.begin(ssid, password);

  int tentativas = 0;

  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi conectado!");
  } else {
    Serial.println("\nFalha ao conectar no Wi-Fi.");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PINO_LED_SUCESSO, OUTPUT);
  pinMode(PINO_LED_ERRO, OUTPUT);

  conectarWiFi();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi desconectado! Tentando reconectar...");

    digitalWrite(PINO_LED_SUCESSO, LOW);
    digitalWrite(PINO_LED_ERRO, HIGH);

    conectarWiFi();
    delay(2000);
    return;
  }

  WiFiClientSecure* client = new WiFiClientSecure;

  if (client) {
    client->setInsecure();

    HTTPClient https;

    Serial.println("[HTTPS] Fazendo requisição...");

    if (https.begin(*client, serverName)) {

      int httpCode = https.GET();

      if (httpCode > 0) {
        Serial.printf("Código HTTP: %d\n", httpCode);

        if (httpCode == HTTP_CODE_OK) {
          digitalWrite(PINO_LED_SUCESSO, HIGH);
          digitalWrite(PINO_LED_ERRO, LOW);

          String payload = https.getString();
          Serial.println(payload);

        } else {
          digitalWrite(PINO_LED_SUCESSO, LOW);
          digitalWrite(PINO_LED_ERRO, HIGH);
        }

      } else {
        Serial.printf("Erro: %s\n", https.errorToString(httpCode).c_str());

        digitalWrite(PINO_LED_SUCESSO, LOW);
        digitalWrite(PINO_LED_ERRO, HIGH);
      }

      https.end();
    } else {
      Serial.println("Falha ao iniciar conexão HTTPS");

      digitalWrite(PINO_LED_SUCESSO, LOW);
      digitalWrite(PINO_LED_ERRO, HIGH);
    }

    delete client;
  }
  delay(15000);
}