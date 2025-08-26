#include <FastLED.h>
#include "HardwareSerial.h"
#include "DFRobotDFPlayerMini.h"
#include <WebServer.h>
#include <HTTPClient.h>
#include "GyverButton.h"
#include <Adafruit_PCF8574.h>
#include <WiFi.h>
#include <Arduino.h>
HardwareSerial mySerial(1); 

Adafruit_PCF8574 OUTPUTS;

CRGB wolfLed[10];
CRGB threeLed[10];

GButton moonGerk(32);
GButton wolfGerk(33);
GButton rightCloud1Gerk(36);
GButton rightCloud2Gerk(39);
GButton rightCloud3Gerk(34);
GButton leftCloudGerk(35);
GButton helpButton(23);

byte moonLed = 7;
byte leftCloudLed = 3;
byte wolfEyeLed = 2;
byte rightCloudLed = 1;

byte three1Led = 4;
byte three2Led = 5;
byte three3Led = 6;

byte SH1 = 0;

uint8_t speed = 20;        // Скорость волны
uint8_t blueIntensity = 150; // Макс. синий
uint8_t flickerAmount = 1; // Уровень мерцания
uint8_t hueShift = 0;      // Сдвиг оттенка (0-255)

unsigned long prevTime = 0;
unsigned long wolfTimer = 0;
unsigned long doorTimer = 0;
const uint16_t updateInterval = 30; // Частота обновления (мс)

int state = 0;
bool lightCircut1;
bool lightCircut2;
bool lightCircut3;
int language=1;

const int TRACK_FON_WOLF = 1;
const int TRACK_WOLF_END = 2;
const int TRACK_CLOUD = 3;

const int TRACK_STORY_9_A_RU = 4;
const int TRACK_STORY_9_A_EN = 4;
const int TRACK_STORY_9_A_FR = 4;
const int TRACK_STORY_9_A_GE = 4;
const int TRACK_STORY_9_A_SP = 4;
const int TRACK_STORY_9_A_CH = 4;

const int TRACK_STORY_9_B_RU = 5;
const int TRACK_STORY_9_B_EN = 5;
const int TRACK_STORY_9_B_FR = 5;
const int TRACK_STORY_9_B_GE = 5;
const int TRACK_STORY_9_B_SP = 5;
const int TRACK_STORY_9_B_CH = 5;

const int TRACK_STORY_9_C_RU = 6;
const int TRACK_STORY_9_C_EN = 6;
const int TRACK_STORY_9_C_FR = 6;
const int TRACK_STORY_9_C_GE = 6;
const int TRACK_STORY_9_C_SP = 6;
const int TRACK_STORY_9_C_CH = 6;

const int TRACK_HINT_1_RU = 8;
const int TRACK_HINT_1_EN = 8;
const int TRACK_HINT_1_FR = 8;
const int TRACK_HINT_1_GE = 8;
const int TRACK_HINT_1_SP = 8;
const int TRACK_HINT_1_CH = 8;

const int TRACK_HINT_2_RU = 9;
const int TRACK_HINT_2_EN = 9;
const int TRACK_HINT_2_FR = 9;
const int TRACK_HINT_2_GE = 9;
const int TRACK_HINT_2_SP = 9;
const int TRACK_HINT_2_CH = 9;

const int TRACK_HINT_3_RU = 10;
const int TRACK_HINT_3_EN = 10;
const int TRACK_HINT_3_FR = 10;
const int TRACK_HINT_3_GE = 10;
const int TRACK_HINT_3_SP = 10;
const int TRACK_HINT_3_CH = 10;

const int TRACK_HINT_0_RU = 7;
const int TRACK_HINT_0_EN = 7;
const int TRACK_HINT_0_FR = 7;
const int TRACK_HINT_0_GE = 7;
const int TRACK_HINT_0_SP = 7;
const int TRACK_HINT_0_CH = 7;

bool storyFlag1;
bool storyFlag2;
bool storyFlag3;

int hint_counter = 0;

const char* ssid = "Redmi 10";
const char* password = "12345678";

// Настройки статического IP
IPAddress local_IP(10, 85, 139, 101);   

const char* externalApi = "http://10.85.139.45:3000/api";

WebServer server(80);

DFRobotDFPlayerMini myMP3;

void setup() {
  delay(2000);
  Serial.begin(115200);
  delay(100);
  if (!OUTPUTS.begin(0x20, &Wire)) {
    Serial.println("Couldn't find PCF8574");
  }
  for (uint8_t p=0; p<8; p++) {
    OUTPUTS.pinMode(p, OUTPUT);
  }

  FastLED.addLeds<WS2812B, 18, GRB>(threeLed, 10);
  FastLED.addLeds<WS2812B, 19, GRB>(wolfLed, 10);
  mySerial.begin(9600, SERIAL_8N1, 16, 17);

  wolfGerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  wolfGerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  wolfGerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  wolfGerk.setType(HIGH_PULL);
  wolfGerk.setDirection(NORM_OPEN);

  moonGerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  moonGerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  moonGerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  moonGerk.setType(HIGH_PULL);
  moonGerk.setDirection(NORM_OPEN);

  rightCloud1Gerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  rightCloud1Gerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  rightCloud1Gerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  rightCloud1Gerk.setType(HIGH_PULL);
  rightCloud1Gerk.setDirection(NORM_OPEN);

  rightCloud2Gerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  rightCloud2Gerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  rightCloud2Gerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  rightCloud2Gerk.setType(HIGH_PULL);
  rightCloud2Gerk.setDirection(NORM_OPEN);

  rightCloud3Gerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  rightCloud3Gerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  rightCloud3Gerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  rightCloud3Gerk.setType(HIGH_PULL);
  rightCloud3Gerk.setDirection(NORM_OPEN);

  leftCloudGerk.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  leftCloudGerk.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  leftCloudGerk.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  leftCloudGerk.setType(HIGH_PULL);
  leftCloudGerk.setDirection(NORM_OPEN);

  helpButton.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  helpButton.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  helpButton.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  helpButton.setType(HIGH_PULL);
  helpButton.setDirection(NORM_OPEN);
  Serial.println("1");
  if (!myMP3.begin(mySerial, true, true)) {
    Serial.println("DFPlayer Mini not detected!");
  }    
  myMP3.volume(30);
  myMP3.stop();

Serial.println("2");
  if (!WiFi.config(local_IP)) {
    Serial.println("STA Failed to configure");
  }
Serial.println("3");
  WiFi.begin(ssid, password);
Serial.println("4");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("\nWiFi connected");
  Serial.println("IP address: " + WiFi.localIP().toString());

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/plain", "ESP32 Server is running");
  });

  server.on("/data", HTTP_POST, []() {
    if (server.hasArg("plain")) {
      String body = server.arg("plain");
      if(body == "\"game\""){
        state = 1;
        myMP3.loop(TRACK_FON_WOLF);
        lightCircut1=0;
        lightCircut2=0;
        lightCircut3=0;
        hint_counter = 0;
      }
      if(body == "\"restart\""){
        state = 6;
        myMP3.stop();
        OUTPUTS.digitalWrite(moonLed, HIGH);
        OUTPUTS.digitalWrite(leftCloudLed, HIGH);
        OUTPUTS.digitalWrite(wolfEyeLed, HIGH);
        OUTPUTS.digitalWrite(rightCloudLed, HIGH);
        OUTPUTS.digitalWrite(three1Led, HIGH);
        OUTPUTS.digitalWrite(three2Led, HIGH);
        OUTPUTS.digitalWrite(three3Led, HIGH);
        fill_solid(wolfLed, 10, CRGB(255, 255, 255));
        fill_solid(threeLed, 10, CRGB(255, 255, 255));
        FastLED.show();
        OpenLock(SH1);
      }
      if(body == "\"start\""){
        state = 0;
      }
      if(body == "\"language_1\""){
        language = 1;
      }
      if(body == "\"language_2\""){
        language = 2;
      }
      if(body == "\"language_3\""){
        language = 3;
      }
      if(body == "\"language_4\""){
        language = 4;
      }
      if(body == "\"language_5\""){
        language = 5;
      }
      if(body == "\"language_6\""){
        language = 6;
      }
      if(body == "\"open_door\""){
        OpenLock(SH1);
        state = 6;
      }
      if(body == "\"skip\""){
        OUTPUTS.digitalWrite(moonLed, HIGH);
        OUTPUTS.digitalWrite(leftCloudLed, HIGH);
        OUTPUTS.digitalWrite(wolfEyeLed, HIGH);
        OUTPUTS.digitalWrite(rightCloudLed, HIGH);
        OUTPUTS.digitalWrite(three1Led, HIGH);
        OUTPUTS.digitalWrite(three2Led, HIGH);
        OUTPUTS.digitalWrite(three3Led, HIGH);
        state = 5;
        fill_solid(wolfLed, 10, CRGB(255, 255, 255));
        fill_solid(threeLed, 10, CRGB(255, 255, 255));
        FastLED.show();
        myMP3.stop();
        myMP3.play(TRACK_CLOUD);
        OpenLock(SH1);
      }
      
      Serial.println("Received POST: " + body);
      server.send(200, "application/json", "{\"status\":\"received\"}");
    } else {
      server.send(400, "text/plain", "Bad Request");
    }
  });
  
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
  }
  handlePlayerQueries();

  helpButton.tick();
  if(helpButton.isPress()){
    if(state == 0){
      myMP3.pause(); // Ставим фоновую музыку на паузу
      delay(50);
      if(language == 1){
        myMP3.play(TRACK_HINT_0_RU);
      }
      if(language == 2){
        myMP3.play(TRACK_HINT_0_EN);
      }
      if(language == 3){
        myMP3.play(TRACK_HINT_0_FR);
      }
      if(language == 4){
        myMP3.play(TRACK_HINT_0_GE);
      }
      if(language == 5){
        myMP3.play(TRACK_HINT_0_SP);
      }
      if(language == 6){
        myMP3.play(TRACK_HINT_0_CH);
      }
    }
    if(state > 0 && state < 3){
      myMP3.pause(); // Ставим фоновую музыку на паузу
      delay(50);
      if(hint_counter == 0) {
          if(language == 1){
            myMP3.play(TRACK_HINT_1_RU);
          }
          if(language == 2){
            myMP3.play(TRACK_HINT_1_EN);
          }
          if(language == 3){
            myMP3.play(TRACK_HINT_1_FR);
          }
          if(language == 4){
            myMP3.play(TRACK_HINT_1_GE);
          }
          if(language == 5){
            myMP3.play(TRACK_HINT_1_SP);
          }
          if(language == 6){
            myMP3.play(TRACK_HINT_1_CH);
          }
      }
      else{
        if(language == 1){
          myMP3.play(TRACK_HINT_2_RU);
        }
        if(language == 2){
          myMP3.play(TRACK_HINT_2_EN);
        }
        if(language == 3){
          myMP3.play(TRACK_HINT_2_FR);
        }
        if(language == 4){
          myMP3.play(TRACK_HINT_2_GE);
        }
        if(language == 5){
          myMP3.play(TRACK_HINT_2_SP);
        }
        if(language == 6){
          myMP3.play(TRACK_HINT_2_CH);
        }
      }
          hint_counter = 1 - hint_counter;
        }
    if(state > 4){
      if(language == 1){
        myMP3.play(TRACK_HINT_3_RU);
      }
      if(language == 2){
        myMP3.play(TRACK_HINT_3_EN);
      }
      if(language == 3){
        myMP3.play(TRACK_HINT_3_FR);
      }
      if(language == 4){
        myMP3.play(TRACK_HINT_3_GE);
      }
      if(language == 5){
        myMP3.play(TRACK_HINT_3_SP);
      }
      if(language == 6){
        myMP3.play(TRACK_HINT_3_CH);
      }
    }
  }

  rightCloud1Gerk.tick();
  rightCloud2Gerk.tick();
  rightCloud3Gerk.tick();
  moonGerk.tick();
  leftCloudGerk.tick();
  wolfGerk.tick();
  switch(state){
    case 0:
      OUTPUTS.digitalWrite(moonLed, LOW);
      OUTPUTS.digitalWrite(leftCloudLed, LOW);
      OUTPUTS.digitalWrite(wolfEyeLed, LOW);
      OUTPUTS.digitalWrite(rightCloudLed, LOW);
      OUTPUTS.digitalWrite(three1Led, LOW);
      OUTPUTS.digitalWrite(three2Led, LOW);
      OUTPUTS.digitalWrite(three3Led, LOW);
      FastLED.clear();
      FastLED.show();
    break;
    case 1:
      MoonGame();
    break;
    case 2:
    CloudGame();
    break;
    case 3:
    LeftCloudGame();
    break;
    case 4:
    WolfGame();
    break;
    case 5:
    OpenDoor();
    break;
    case 6:
      if (millis() - prevTime >= updateInterval) {
      prevTime = millis();
      auroraEffect(); 
      FastLED.show();
    }
    break;
    case 7:
    
    break;
  }
}

void MoonGame(){
  //static bool 
  FastLED.clear();
  FastLED.show();
  OUTPUTS.digitalWrite(moonLed, LOW);
      OUTPUTS.digitalWrite(leftCloudLed, LOW);
      OUTPUTS.digitalWrite(wolfEyeLed, LOW);
      OUTPUTS.digitalWrite(rightCloudLed, LOW);
      OUTPUTS.digitalWrite(three1Led, LOW);
      OUTPUTS.digitalWrite(three2Led, LOW);
      OUTPUTS.digitalWrite(three3Led, LOW);
  OUTPUTS.digitalWrite(wolfEyeLed, LOW);
  if(moonGerk.isHold()){
    OUTPUTS.digitalWrite(moonLed, HIGH);
    OUTPUTS.digitalWrite(rightCloudLed, HIGH);
    if(!storyFlag1){
      //myMP3.pause(); // Ставим фоновую музыку на паузу
      delay(150);
      if(language == 1)
        myMP3.playMp3Folder(TRACK_STORY_9_A_RU);
      if(language == 2)
        myMP3.playMp3Folder(TRACK_STORY_9_A_EN);
      if(language == 3)
        myMP3.playMp3Folder(TRACK_STORY_9_A_FR);
      if(language == 4)
        myMP3.playMp3Folder(TRACK_STORY_9_A_GE);
      if(language == 5)
        myMP3.playMp3Folder(TRACK_STORY_9_A_SP); 
      if(language == 6)
        myMP3.playMp3Folder(TRACK_STORY_9_A_CH);  
      storyFlag1 = 1;
    }
    state++;
  }
  else{
    OUTPUTS.digitalWrite(moonLed, LOW);
    OUTPUTS.digitalWrite(rightCloudLed, LOW);
    OUTPUTS.digitalWrite(leftCloudLed, LOW);
    OUTPUTS.digitalWrite(wolfEyeLed, LOW);
    OUTPUTS.digitalWrite(three1Led, LOW);
    OUTPUTS.digitalWrite(three2Led, LOW);
    OUTPUTS.digitalWrite(three3Led, LOW);
  }
}

void CloudGame(){
  FastLED.clear();
  FastLED.show();
  if(!moonGerk.isHold()){
    OUTPUTS.digitalWrite(moonLed, HIGH);
    OUTPUTS.digitalWrite(rightCloudLed, HIGH);
    state = 1;
  }

  if(rightCloud1Gerk.isHold()){
    OUTPUTS.digitalWrite(three1Led, HIGH);
  }
  else{
    OUTPUTS.digitalWrite(three1Led, LOW);
  }

  if(rightCloud2Gerk.isHold()){
    OUTPUTS.digitalWrite(three2Led, HIGH);
  }
  else{
    OUTPUTS.digitalWrite(three2Led, LOW);
  }

  if(rightCloud3Gerk.isHold()){
    OUTPUTS.digitalWrite(three3Led, HIGH);
    OUTPUTS.digitalWrite(leftCloudLed, HIGH);
    state++;
  }
  else{
    OUTPUTS.digitalWrite(three3Led, LOW);
    OUTPUTS.digitalWrite(leftCloudLed, LOW);
  }
}

void LeftCloudGame(){
  FastLED.clear();
  FastLED.show();
  if(!rightCloud3Gerk.isHold()){
    state = 2;
  }
  if(!moonGerk.isHold()){
    state = 1;
  }

  if(leftCloudGerk.isHold()){
    OUTPUTS.digitalWrite(wolfEyeLed, HIGH);
    myMP3.playMp3Folder(TRACK_CLOUD);
    state++;
  }
}

void WolfGame(){
  if(millis() - wolfTimer >= 3000){
    state = 1;
    OUTPUTS.digitalWrite(wolfEyeLed, LOW);
  }

  lightCircut1 = !rightCloud3Gerk.isHold();
  lightCircut2 = !moonGerk.isHold();
  lightCircut3 = !leftCloudGerk.isHold();

  if(lightCircut1 || lightCircut2 || lightCircut3){
    //Serial.println();
  }
  else
    wolfTimer = millis();

    if(wolfGerk.isHold()){
      myMP3.playMp3Folder(TRACK_WOLF_END);
      state++;
      doorTimer = millis();
    }
}

void OpenDoor(){
  if(wolfGerk.isHold()){
      if (millis() - prevTime >= updateInterval) {
      prevTime = millis();
      auroraEffect(); 
      FastLED.show();
    }
  }
  else{
    doorTimer = millis();
  }
  if(millis()-doorTimer >= 3000){
    OpenLock(SH1);
    state++;
  }
}

void OpenLock(byte num) {
  OUTPUTS.digitalWrite(num, HIGH);
  delay(50);
  OUTPUTS.digitalWrite(num, LOW);
}


void auroraEffect() {
  hueShift++; // Плавный сдвиг оттенка
  
  for (int i = 0; i < 10; i++) {
    // Основа: синий + белый с волнами
    uint8_t wave1 = beatsin8(speed, 50, blueIntensity, 0, i * 10);
    uint8_t wave2 = beatsin8(speed + 5, 50, 200, 0, i * 10 + 128);
    
    // Добавляем мерцание
    wave1 += random8(-flickerAmount, flickerAmount);
    wave2 += random8(-flickerAmount, flickerAmount);
    
    // Ограничиваем и смешиваем цвета
    wave1 = constrain(wave1, 50, 255);
    wave2 = constrain(wave2, 50, 255);
    
    // Создаём цвет (бело-голубой с оттенком)
    wolfLed[i] = CRGB(
      wave2 / 3,                // R (белый)
      wave2 / 3 + wave1 / 4,    // G (лёгкий зелёный оттенок)
      wave1 + wave2 / 2         // B (синий + белый)
    );

    threeLed[i] = CRGB(
      wave2 / 3,                // R (белый)
      wave2 / 3 + wave1 / 4,    // G (лёгкий зелёный оттенок)
      wave1 + wave2 / 2         // B (синий + белый)
    );
    
    // Добавляем динамический оттенок (опционально)
    wolfLed[i] += CHSV(hueShift + i * 2, 100, 20); 
    threeLed[i] += CHSV(hueShift + i * 2, 100, 20); 
  }
}

void handlePlayerQueries() {
  static bool flagTrack;
  static unsigned long trackTimer;
  if(millis() - trackTimer >= 2000){
    flagTrack = 0;
  }
  if (myMP3.available()) {
    uint8_t type = myMP3.readType();
    switch (type) {
      case TimeOut:
        Serial.println("Таймаут");
        break;
      case WrongStack:
        Serial.println("Неправильный стек");
        break;
      case DFPlayerCardInserted:
        Serial.println("Карта вставлена");
        break;
      case DFPlayerCardRemoved:
        Serial.println("Карта извлечена");
        break;
      case DFPlayerError:
        Serial.println("Ошибка: " + String(myMP3.read()));
        break;
      case DFPlayerPlayFinished:
        Serial.println("Трек завершен: " + String(myMP3.read()));
        // Здесь можно запустить следующий трек
        break;
      case DFPlayerFeedBack:
        Serial.println("Команда выполнена: " + String(myMP3.read()));
        break;
      default:
        Serial.println("Неизвестный тип: " + String(type));
        break;
    }
    if (type == 5) {
      int finishedTrack = myMP3.read();
      Serial.print("Завершился трек: ");
      Serial.println(finishedTrack);

      // ИЗМЕНЕНИЕ 3: Эта логика возобновляет фоновую музыку после окончания любого другого трека.
      // Она уже была в коде и должна работать правильно.
      if (state == 1 && finishedTrack != TRACK_FON_WOLF) {
        if(!flagTrack){
          myMP3.loop(TRACK_FON_WOLF);
          trackTimer = millis();
          flagTrack = 1;
        }
        // Возобновляем фоновую музыку с места паузы
      }

      if (finishedTrack == TRACK_CLOUD && !flagTrack && !storyFlag1) {
        Serial.println("1234");
          if(language == 1)
            myMP3.playMp3Folder(TRACK_STORY_9_B_RU);
          if(language == 2)
            myMP3.playMp3Folder(TRACK_STORY_9_B_EN);
          if(language == 3)
            myMP3.playMp3Folder(TRACK_STORY_9_B_FR);
          if(language == 4)
            myMP3.playMp3Folder(TRACK_STORY_9_B_GE);
          if(language == 5)
            myMP3.playMp3Folder(TRACK_STORY_9_B_SP); 
          if(language == 6)
            myMP3.playMp3Folder(TRACK_STORY_9_B_CH);  
          trackTimer = millis();
          flagTrack = 1;
          storyFlag1 = 1;
        }
      
      //if (currentState == GAME_WON) {
        if (finishedTrack == TRACK_WOLF_END && !flagTrack) {
          if(language == 1)
            myMP3.playMp3Folder(TRACK_STORY_9_C_RU);
          if(language == 2)
            myMP3.playMp3Folder(TRACK_STORY_9_C_EN);
          if(language == 3)
            myMP3.playMp3Folder(TRACK_STORY_9_C_FR);
          if(language == 4)
            myMP3.playMp3Folder(TRACK_STORY_9_C_GE);
          if(language == 5)
            myMP3.playMp3Folder(TRACK_STORY_9_C_SP); 
          if(language == 6)
            myMP3.playMp3Folder(TRACK_STORY_9_C_CH); 
          //OpenLock(SH1);    
          trackTimer = millis();
          flagTrack = 1;
        }
    }
  }
}
