/*
=========================================================
 PROJETO: ESP32 Web Server + OLED + Controle de LEDs
 AUTOR: Willys Tecnologia IoT
 VERSÃO COMENTADA PROFISSIONAL
=========================================================
*/

// ------------------------------------------------------
// BIBLIOTECAS UTILIZADAS
// ------------------------------------------------------
#include <WiFi.h>              // Controle Wi-Fi do ESP32
#include <Wire.h>              // Comunicação I2C
#include <Adafruit_GFX.h>      // Funções gráficas do display
#include <Adafruit_SSD1306.h>  // Driver do OLED SSD1306

// ------------------------------------------------------
// CONFIGURAÇÃO DISPLAY OLED
// ------------------------------------------------------
#define SCREEN_WIDTH 128       // Largura em pixels
#define SCREEN_HEIGHT 64       // Altura em pixels

// Cria objeto do display OLED via I2C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ------------------------------------------------------
// DEFINIÇÃO DOS PINOS GPIO
// ------------------------------------------------------
#define LED_VERMELHO 15        // LED vermelho no GPIO15
#define LED_AMARELO  4         // LED amarelo no GPIO4
#define LED_VERDE    2         // LED verde no GPIO2
#define LAMPADA      0         // Relé / lâmpada no GPIO0

// ------------------------------------------------------
// CONFIGURAÇÃO WI-FI (ACCESS POINT)
// ------------------------------------------------------
const char* ssid = "ESP32_Wifi";     // Nome da rede criada
const char* password = "12345678";   // Senha da rede

// Cria servidor WEB na porta 80
WiFiServer server(80);

// ------------------------------------------------------
// FUNÇÃO: ATUALIZA DISPLAY OLED
// ------------------------------------------------------
void atualizarDisplay() {

  display.clearDisplay();      // Limpa toda tela
  display.setTextColor(WHITE); // Cor do texto branca

  // ---------- TÍTULO ----------
  display.setTextSize(1);      // Fonte pequena
  display.setCursor(5, 0);     // Posição X=5 Y=0
  display.println("WILLYS TECNOLOGIA");

  // Linha separadora
  display.drawLine(0, 10, 128, 10, WHITE);

  // ---------- TEXTO STATUS ----------
  display.setCursor(0, 20);
  display.print("LED ATIVO:");

  display.setTextSize(2);      // Fonte maior

  // Verifica qual saída está ligada
  if (digitalRead(LED_VERMELHO)) {
    display.setCursor(0, 35);
    display.println("VERMELHO");
  }
  else if (digitalRead(LED_AMARELO)) {
    display.setCursor(0, 35);
    display.println("AMARELO");
  }
  else if (digitalRead(LED_VERDE)) {
    display.setCursor(0, 35);
    display.println("VERDE");
  }
  else if (digitalRead(LAMPADA)) {
    display.setCursor(0, 35);
    display.println("LAMPADA");
  }
  else {
    display.setCursor(0, 35);
    display.println("OFF");
  }

  // ---------- LINHA INFERIOR ----------
  display.setTextSize(1);
  display.setCursor(0, 56);

  display.print("R:");
  display.print(digitalRead(LED_VERMELHO) ? "ON " : "OFF ");

  display.print("Y:");
  display.print(digitalRead(LED_AMARELO) ? "ON " : "OFF ");

  display.print("G:");
  display.print(digitalRead(LED_VERDE) ? "ON " : "OFF ");

  display.print("L:");
  display.print(digitalRead(LAMPADA) ? "ON" : "OFF");

  // Envia conteúdo para tela
  display.display();
}

// ------------------------------------------------------
// FUNÇÃO SETUP (EXECUTA UMA VEZ)
// ------------------------------------------------------
void setup() {

  Serial.begin(115200); // Inicializa monitor serial

  // Configura pinos como saída digital
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LAMPADA, OUTPUT);

  // Inicializa I2C
  // SDA = GPIO21
  // SCL = GPIO22
  Wire.begin(21, 22);

  // Inicializa display no endereço 0x3C
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("Erro ao iniciar OLED");

    while (true); // Trava se erro
  }

  // ---------- TELA INICIAL ----------
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("Iniciando...");
  display.display();

  delay(1000); // Aguarda 1 segundo

  // ---------- CONFIGURA ACCESS POINT ----------
  WiFi.mode(WIFI_AP);             // Modo roteador
  WiFi.softAP(ssid, password);   // Cria rede Wi-Fi

  Serial.println("WiFi OK");
  Serial.println(WiFi.softAPIP()); // Mostra IP

  // Inicia servidor WEB
  server.begin();

  // Atualiza display
  atualizarDisplay();
}

// ------------------------------------------------------
// LOOP PRINCIPAL
// ------------------------------------------------------
void loop() {

  // Verifica se há cliente conectado
  WiFiClient client = server.available();

  // Se alguém acessou página web
  if (client) {

    // Lê requisição HTTP
    String request = client.readStringUntil('\r');

    client.flush(); // Limpa buffer

    // --------------------------------------------------
    // CONTROLE DAS SAÍDAS
    // --------------------------------------------------

    // LED vermelho
    if (request.indexOf("/vermelho_on") != -1)
      digitalWrite(LED_VERMELHO, HIGH);

    if (request.indexOf("/vermelho_off") != -1)
      digitalWrite(LED_VERMELHO, LOW);

    // LED amarelo
    if (request.indexOf("/amarelo_on") != -1)
      digitalWrite(LED_AMARELO, HIGH);

    if (request.indexOf("/amarelo_off") != -1)
      digitalWrite(LED_AMARELO, LOW);

    // LED verde
    if (request.indexOf("/verde_on") != -1)
      digitalWrite(LED_VERDE, HIGH);

    if (request.indexOf("/verde_off") != -1)
      digitalWrite(LED_VERDE, LOW);

    // Lâmpada / relé
    if (request.indexOf("/lampada_on") != -1)
      digitalWrite(LAMPADA, HIGH);

    if (request.indexOf("/lampada_off") != -1)
      digitalWrite(LAMPADA, LOW);

    // Atualiza OLED
    atualizarDisplay();

    // --------------------------------------------------
    // RESPOSTA HTML
    // --------------------------------------------------
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println();

    // Início HTML
    client.println("<!DOCTYPE html><html>");
    client.println("<head>");
    client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    client.println("<title>ESP32 Painel</title>");

    // ---------- CSS ----------
    client.println("<style>");
    client.println("body{font-family:Arial;text-align:center;background:#f5f5f5;}");
    client.println(".button{padding:15px 30px;font-size:18px;border:none;border-radius:8px;color:white;}");
    client.println(".red{background:red;}");
    client.println(".yellow{background:gold;color:black;}");
    client.println(".green{background:green;}");
    client.println(".gray{background:gray;}");
    client.println(".off{background:#555;}");
    client.println("</style>");

    client.println("</head><body>");

    // ---------- TÍTULO ----------
    client.println("<h2>Willys Tecnologia</h2>");
    client.println("<h3>Painel ESP32</h3><hr>");

    // ---------- LED VERMELHO ----------
    client.println("<p>LED Vermelho</p>");
    client.println("<a href='/vermelho_on'><button class='button red'>LIGAR</button></a>");
    client.println("<a href='/vermelho_off'><button class='button off'>DESLIGAR</button></a><br><br>");

    // ---------- LED AMARELO ----------
    client.println("<p>LED Amarelo</p>");
    client.println("<a href='/amarelo_on'><button class='button yellow'>LIGAR</button></a>");
    client.println("<a href='/amarelo_off'><button class='button off'>DESLIGAR</button></a><br><br>");

    // ---------- LED VERDE ----------
    client.println("<p>LED Verde</p>");
    client.println("<a href='/verde_on'><button class='button green'>LIGAR</button></a>");
    client.println("<a href='/verde_off'><button class='button off'>DESLIGAR</button></a><br><br>");

    // ---------- LÂMPADA ----------
    client.println("<p>Lampada</p>");
    client.println("<a href='/lampada_on'><button class='button gray'>LIGAR</button></a>");
    client.println("<a href='/lampada_off'><button class='button off'>DESLIGAR</button></a>");

    // Rodapé
    client.println("<hr>");
    client.println("<p>Desenvolvido por Willys Tecnologia IoT</p>");

    client.println("</body></html>");

    // Fecha conexão
    client.stop();
  }

  // Atualiza display constantemente
  atualizarDisplay();

  delay(300); // Pequena pausa
}