// --- НЕОБХОДИМЫЕ БИБЛИОТЕКИ ---
#include <string.h>         // Для работы со строками (strcmp)
#include <avr/pgmspace.h>   // Для работы с PROGMEM
#include "GyverButton.h"

// --- НАСТРОЙКА ПИНОВ ---
const int PADLOCK_REED_PIN = A5;    // Пин геркона "навесной замок" (D12)
const int CAPSULE_REED_PIN = 11;    // Пин геркона "капсула" на двери (D11)
const int DOOR_LOCK_PIN = 10;       // Пин управления реле замка "дверь" (D10)
const int LIGHTING_LED_PIN = 9;     // Пин светодиода "освещение" (D9) // PWM пин для плавного включения
const int KNIGHT_REED_PIN = 11;     // Пин геркона "рыцарь" (D13)
const int CAGE_REED_PIN = A0;       // Пин геркона "клетка" (A0)
const int VIBRO_MOTOR_PIN = 6;      // Пин управления реле вибромотора (D6)
const int END_REED_PIN = A1;        // Пин геркона "end" (A1)
const int CAGE_LOCK_PIN = 5;        // Пин управления реле замка "клетка" (D5)
const int LED_STRIP_PIN = 4;        // Пин для 12V светодиодной ленты через реле (D4)

// Новые пины
const int CRYSTAL_REED_PIN = A2;    // Пин геркона "кристалл" (A2)
const int CRYSTAL_LIGHT_PIN = 3;    // Пин освещения "кристалла" (D3) // PWM пин для плавного включения/выключения

// Добавленные пины
const int ROSE_REED_PIN = A3;       // Пин геркона "роза" (A3)
const int FLAG_IR_SENSOR_PIN = 7;  // Пин ИК датчика "флаг" (A4)
const int ROOF_LIGHTING_PIN = 2;    // Пин освещения крыши (D2)

// --- НАСТРОЙКА АППАРАТНОГО UART ДЛЯ АУДИО-МОДУЛЯ (D0/RX, D1/TX) ---
// Пины 0 (RX) и 1 (TX) используются для связи с аудио-модулем/компьютером.

// --- НАСТРОЙКА UART СООБЩЕНИЙ ДЛЯ АУДИО-МОДУЛЯ ---
const char MSG_CHAIN_FALL[] PROGMEM = "door_dog";
const char MSG_STORY_19[] PROGMEM = "play_story_19";
const char MSG_DOBBY[] PROGMEM = "play_dobby"; // Изменено на один файл dobby.mp3

const char MSG_GROWL[] PROGMEM = "play_growl";
const char MSG_SLEEP[] PROGMEM = "play_sleep";
const char MSG_STORY_20A[] PROGMEM = "story_20_a";
const char MSG_ST0RY_20B[] PROGMEM = "story_20_b";
const char MSG_STORY_20C[] PROGMEM = "story_20_c";

const char MSG_LOCK_CLICK[] PROGMEM = "dog_lock";

// Новые UART сообщения
const char MSG_PART_CRYSTAL[] PROGMEM = "part_crystal";
const char MSG_START[] PROGMEM = "start";
const char MSG_MAP_KEY[] PROGMEM = "key";
const char MSG_MAP_FISH[] PROGMEM = "fish";
const char MSG_MAP_OWL[] PROGMEM = "owl";
const char MSG_MAP_TRAIN[] PROGMEM = "train";
const char MSG_MAP_OUT[] PROGMEM = "out";
const char MSG_RESTART[] PROGMEM = "restart";
const char MSG_SKIP_DOG[] PROGMEM = "skip_dog";
const char MSG_SKIP_PADLOCK[] PROGMEM = "skip_padlock";
const char MSG_STOP_CRYSTAL[] PROGMEM = "stop_crystal";
const char MSG_READY[] PROGMEM = "ready"; // Новое сообщение ready
const char MSG_DOG_NRD[] PROGMEM = "dog_nrd"; // Новое сообщение dog_nrd

// Добавленные UART сообщения
const char MSG_ROSE[] PROGMEM = "rose";
const char MSG_NROSE[] PROGMEM = "nrose";
const char MSG_FLAG2[] PROGMEM = "flag2";
const char MSG_NFLAG2[] PROGMEM = "nflag2";
const char MSG_OWL_DWARF[] PROGMEM = "owl_dwarf";
const char MSG_NOWL_DWARF[] PROGMEM = "nowl_dwarf";


const char* const STORY_SOUNDS[] PROGMEM = {
  MSG_STORY_20A,
  MSG_ST0RY_20B,
  MSG_STORY_20C
};
const int NUM_STORY_SOUNDS = 3;

// --- СОСТОЯНИЯ КВЕСТА ---
enum QuestState {
  STATE_WAITING_FOR_START,
  STATE_IN_PROGRESS,
  STATE_GAME_FINISHED,
  STATE_RESTARTING // Промежуточное состояние для сброса
};

QuestState currentQuestState = STATE_WAITING_FOR_START;

// --- СИСТЕМНЫЕ ПЕРЕМЕННЫЕ (ФЛАГИ СОСТОЯНИЯ) ---
bool isPadlockActivated = false;
bool isDoorOpened = false;
bool isDoorClosedAfterOpen = false;
unsigned long doorCloseTime = 0;
const long DOOR_REOPEN_DELAY = 5000;
unsigned long doorLockActiveTime = 0;
bool doorLockEngaged = false; // Флаг, что замок двери открыт
unsigned long timer1;
unsigned long timer2;

// Для геркона "рыцарь"
bool lastKnightReedState = HIGH;

// Для геркона "клетка" и колеса
bool lastCageReedState = HIGH;
unsigned long lastCageReedActivationTime = 0;
bool isCageReedInitialized = false;
bool isFastSpinning = false; // Флаг, указывающий на активное быстрое вращение
unsigned long lastFastSpinEffectTime = 0; // Время последнего обнаружения быстрого вращения
bool wasFastSpinningActive = false; // Флаг, указывающий, было ли быстрое вращение хоть раз в текущей фазе игры

int initialCageReedState = -1;

unsigned long lastCageReedUnactivatedTime = 0; // Время, когда геркон "клетка" стал разомкнут (HIGH)
unsigned long lastStorySoundPlayTime = 0; // Для периодических звуков при неактивности
bool periodicStorySoundActive = false;

unsigned long lastFastSpinStorySoundTime = 0; // Переменная для таймера периодического звука во время быстрого вращения
bool periodicFastSpinSoundActive = false; // Флаг для активации периодических звуков во время быстрого вращения

unsigned long lastBlinkTime_LEDStrip = 0;
const long BLINK_INTERVAL_FAST = 100;

#define MAX_UART_MESSAGE_LENGTH 32
char receivedUartMessageBuffer[MAX_UART_MESSAGE_LENGTH];
byte receivedUartMessageIndex = 0;

unsigned long cageReedLowStartTime = 0; // Время, когда геркон "клетка" стал замкнут (LOW)
bool cageReedWasLow = false; // Флаг, что геркон "клетка" был замкнут

unsigned long lastVibroPulseTime = 0;
bool vibroPulseState = false; // Управляет одновременно вибро и освещением (для пульсации)

const int VIBRO_ON_DURATIONS[] = {100, 150, 200, 620};
const int VIBRO_OFF_DURATIONS[] = {300, 600, 450, 380};
const int NUM_VIBRO_PATTERNS = 4;
int currentVibroOnDuration = 0;
int currentVibroOffDuration = 0;

// Для неблокирующего открытия локера "клетка" при старте квеста
unsigned long cageLockInitialOpenTime = 0;
bool cageLockInitialOpenActive = false;
const long CAGE_LOCK_INITIAL_OPEN_DURATION = 500; // 0.5 секунды

// Для неблокирующего открытия локера "клетка" при "end"
unsigned long cageLockEndOpenTime = 0;
bool cageLockEndOpenActive = false;
const long CAGE_LOCK_END_OPEN_DURATION = 500; // 0.5 секунды
bool endReedTriggeredWithFastSpin = false; // Новый флаг для отслеживания срабатывания "end" при активном быстром вращении


// Для неблокирующего открытия локеров при restart
unsigned long doorLockRestartTime = 0;
bool doorLockRestartActive = false;
unsigned long cageLockRestartTime = 0;
bool cageLockRestartActive = false;
const long RESTART_LOCK_DURATION = 500; // 0.5 секунды

// Для геркона "кристалл"
bool lastCrystalReedState = HIGH; 

// Для геркона "end"
bool lastEndReedState = HIGH; 

// Для плавного включения светодиода освещения
const int LIGHTING_FADE_INTERVAL = 10; // Интервал между шагами диммирования в мс
const int LIGHTING_FADE_STEP = 5;      // Шаг изменения яркости (0-255)
int currentLightingBrightness = 0;
unsigned long lastLightingFadeTime = 0;
bool lightingFadingIn = false;

// Для плавного включения/выключения освещения CRYSTAL_LIGHT_PIN
const int CRYSTAL_FADE_INTERVAL = 5; // Интервал между шагами диммирования в мс (5мс для 255 шагов)
const int CRYSTAL_FADE_STEP = 5;      // Шаг изменения яркости (0-255)
int currentCrystalBrightness = 0;
unsigned long lastCrystalFadeTime = 0;
bool crystalFadingIn = false;
bool crystalFadingOut = false;


// Для моргания освещения при dog_nrd
unsigned long lastBlinkLightingTime = 0;
const long BLINK_LIGHTING_INTERVAL = 250; // Интервал моргания в мс
bool lightingBlinkActive = false;
bool currentLightingBlinkState = false; // Флаг для отслеживания текущего состояния моргания (ВКЛ/ВЫКЛ)

// Новые флаги для пинов A3 и A4
bool lastRoseReedState = HIGH;
bool lastFlagSensorState = HIGH;

GButton galetButton(ROSE_REED_PIN);
GButton flagButton(FLAG_IR_SENSOR_PIN);

bool isActive;

// --- ФУНКЦИИ УПРАВЛЕНИЯ СОСТОЯНИЕМ ---

// Функция для полного отключения всех эффектов колеса и сброса его состояния в "спящее"
void putWheelToSleep() {
    // Проверяем, действительно ли что-то активно, прежде чем "усыплять"
    if (isFastSpinning || wasFastSpinningActive || digitalRead(VIBRO_MOTOR_PIN) == HIGH || digitalRead(LED_STRIP_PIN) == HIGH || periodicStorySoundActive || periodicFastSpinSoundActive) {
        Serial.println((__FlashStringHelper*)MSG_SLEEP);

        isFastSpinning = false;
        wasFastSpinningActive = false;
        periodicFastSpinSoundActive = false;
        digitalWrite(VIBRO_MOTOR_PIN, LOW);
        analogWrite(LIGHTING_LED_PIN, 255); // Включаем освещение постоянно
        currentLightingBrightness = 255;
        lightingFadingIn = false; // Отключаем плавное включение
        vibroPulseState = false; // Сброс состояния пульсации для вибро и света

        digitalWrite(LED_STRIP_PIN, LOW);

        periodicStorySoundActive = false; // Отключаем периодические звуки неактивности
        
        lastCageReedUnactivatedTime = 0; // Сброс таймеров для спячки
        cageReedLowStartTime = 0;
        cageReedWasLow = false;
    } else {
    }
}


void resetQuestState() {
  isPadlockActivated = false;
  isDoorOpened = false;
  isDoorClosedAfterOpen = false;
  doorCloseTime = 0;
  doorLockActiveTime = 0;
  doorLockEngaged = false;

  lastKnightReedState = HIGH;

  lastCageReedState = HIGH;
  lastCageReedActivationTime = 0;
  isCageReedInitialized = false;
  
  // При сбросе квеста, колесо должно быть "спящим"
  isFastSpinning = false;
  lastFastSpinEffectTime = 0;
  wasFastSpinningActive = false; 

  initialCageReedState = -1;
  lastCageReedUnactivatedTime = 0;
  lastStorySoundPlayTime = 0;
  periodicStorySoundActive = false;
  lastFastSpinStorySoundTime = 0; 
  periodicFastSpinSoundActive = false;
  lastBlinkTime_LEDStrip = 0;

  cageReedLowStartTime = 0;
  cageReedWasLow = false;

  lastVibroPulseTime = 0;
  vibroPulseState = false;

  cageLockInitialOpenTime = 0;
  cageLockInitialOpenActive = false;
  cageLockEndOpenTime = 0;
  cageLockEndOpenActive = false;
  endReedTriggeredWithFastSpin = false; 
  
  doorLockRestartActive = false; 
  cageLockRestartActive = false;

  lastCrystalReedState = HIGH; 
  
  // Обновляем lastEndReedState до текущего фактического состояния END_REED_PIN при сбросе
  lastEndReedState = digitalRead(END_REED_PIN);     


  // Отключаем все выходы, включая LIGHTING_LED_PIN и CRYSTAL_LIGHT_PIN
  digitalWrite(DOOR_LOCK_PIN, LOW);
  digitalWrite(VIBRO_MOTOR_PIN, LOW);
  digitalWrite(CAGE_LOCK_PIN, LOW);
  digitalWrite(LED_STRIP_PIN, LOW);
  
  analogWrite(LIGHTING_LED_PIN, 0); 
  currentLightingBrightness = 0;
  lightingFadingIn = false;
  lightingBlinkActive = false; 
  currentLightingBlinkState = false; 

  analogWrite(CRYSTAL_LIGHT_PIN, 0);
  currentCrystalBrightness = 0;
  crystalFadingIn = false;
  crystalFadingOut = false;

  // Отключаем освещение крыши при сбросе
  digitalWrite(ROOF_LIGHTING_PIN, LOW);
}


void activateEndStage() {
    if (currentQuestState == STATE_IN_PROGRESS) { 

        Serial.println((__FlashStringHelper*)MSG_LOCK_CLICK);

        // Условие для открытия локера 'клетка': Быстрое вращение активно И условия для спящего состояния НЕ выполнены (дверь открыта).
        // Это условие теперь использует isFastSpinning, так как оно отражает текущую активность
        if (isFastSpinning && digitalRead(CAPSULE_REED_PIN) == HIGH) { 
            digitalWrite(CAGE_LOCK_PIN, HIGH);
            cageLockEndOpenTime = millis();
            cageLockEndOpenActive = true;
            endReedTriggeredWithFastSpin = true; 
            
            // НЕ устанавливаем currentQuestState = STATE_GAME_FINISHED здесь!

        } else {
            // Если быстрого вращения не было или условия для спящего режима выполнены (дверь закрыта)
            //Serial.print(isFastSpinning); 
            
            // Завершаем игру немедленно
            currentQuestState = STATE_GAME_FINISHED; 
            
            putWheelToSleep(); // Принудительно переводим колесо в спящее состояние, выключая все эффекты
            endReedTriggeredWithFastSpin = false; 
        }
    } else {
        switch(currentQuestState) {
            case STATE_WAITING_FOR_START: Serial.println(F("STATE_WAITING_FOR_START")); break;
            case STATE_GAME_FINISHED: Serial.println(F("STATE_GAME_FINISHED")); break;
            case STATE_RESTARTING: Serial.println(F("STATE_RESTARTING")); break;
            default: Serial.println(F("UNKNOWN")); break;
        }
    }
}

// Функция плавного включения светодиода освещения
void smoothTurnOnLighting() {
  lightingFadingIn = true;
  lastLightingFadeTime = millis();
}

// Функция для запуска плавного включения света кристалла
void smoothTurnOnCrystal() {
  crystalFadingOut = false; 
  crystalFadingIn = true;
  lastCrystalFadeTime = millis();
}

// Функция для запуска плавного выключения света кристалла
void smoothTurnOffCrystal() {
  crystalFadingIn = false; 
  crystalFadingOut = true;
  lastCrystalFadeTime = millis();
}


void setup() {
  Serial.begin(9600);

  pinMode(PADLOCK_REED_PIN, INPUT_PULLUP);
  pinMode(CAPSULE_REED_PIN, INPUT_PULLUP);
  pinMode(KNIGHT_REED_PIN, INPUT_PULLUP);
  pinMode(CAGE_REED_PIN, INPUT_PULLUP);
  pinMode(END_REED_PIN, INPUT_PULLUP);
  pinMode(CRYSTAL_REED_PIN, INPUT_PULLUP); 
  
  // Настройка новых пинов как INPUT_PULLUP
  //pinMode(ROSE_REED_PIN, INPUT_PULLUP);
  //pinMode(FLAG_IR_SENSOR_PIN, INPUT_PULLUP);

  galetButton.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  galetButton.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  galetButton.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  galetButton.setType(HIGH_PULL);
  galetButton.setDirection(NORM_OPEN);

  flagButton.setDebounce(50);        // настройка антидребезга (по умолчанию 80 мс)
  flagButton.setTimeout(300);        // настройка таймаута на удержание (по умолчанию 500 мс)
  flagButton.setClickTimeout(600);   // настройка таймаута между кликами (по умолчанию 300 мс)
  flagButton.setType(LOW_PULL);
  flagButton.setDirection(NORM_OPEN);

  pinMode(DOOR_LOCK_PIN, OUTPUT);
  pinMode(LIGHTING_LED_PIN, OUTPUT); 
  pinMode(VIBRO_MOTOR_PIN, OUTPUT);
  pinMode(CAGE_LOCK_PIN, OUTPUT);
  pinMode(LED_STRIP_PIN, OUTPUT);
  pinMode(CRYSTAL_LIGHT_PIN, OUTPUT); 

  // Настройка нового пина как OUTPUT
  pinMode(ROOF_LIGHTING_PIN, OUTPUT);

  // Изначально все выходы выключены.
  digitalWrite(DOOR_LOCK_PIN, LOW);
  analogWrite(LIGHTING_LED_PIN, 0); 
  digitalWrite(VIBRO_MOTOR_PIN, LOW);
  digitalWrite(CAGE_LOCK_PIN, LOW);
  digitalWrite(LED_STRIP_PIN, LOW);
  analogWrite(CRYSTAL_LIGHT_PIN, 0);
  digitalWrite(ROOF_LIGHTING_PIN, LOW); // Убедимся, что освещение крыши выключено

  memset(receivedUartMessageBuffer, 0, MAX_UART_MESSAGE_LENGTH);
  receivedUartMessageIndex = 0;

  randomSeed(analogRead(A0));

  // Инициализация lastEndReedState реальным текущим состоянием
  lastEndReedState = digitalRead(END_REED_PIN); 

  // Инициализация состояний новых датчиков
  lastRoseReedState = digitalRead(ROSE_REED_PIN);
  lastFlagSensorState = digitalRead(FLAG_IR_SENSOR_PIN);
}

void loop() {
  unsigned long currentMillis = millis();

  // --- Обработка входящих сообщений по UART (всегда активна) ---
  while (Serial.available()) {
    char inChar = (char)Serial.read();

    if (inChar == '\n') {
      receivedUartMessageBuffer[receivedUartMessageIndex] = '\0';
      Serial.println(receivedUartMessageBuffer);
      if (strcmp_P(receivedUartMessageBuffer, MSG_MAP_KEY) == 0) {
        isActive = 1;
      }
      if (strcmp_P(receivedUartMessageBuffer, MSG_MAP_OWL) == 0) {
        isActive = 0;
      }
      if (strcmp_P(receivedUartMessageBuffer, MSG_MAP_FISH) == 0) {
        isActive = 0;
      }
      if (strcmp_P(receivedUartMessageBuffer, MSG_MAP_TRAIN) == 0) {
        isActive = 0;
      }
      if (strcmp_P(receivedUartMessageBuffer, MSG_MAP_OUT) == 0) {
        isActive = 0;
      }

      if (strcmp_P(receivedUartMessageBuffer, MSG_START) == 0) {
        if (currentQuestState == STATE_WAITING_FOR_START || currentQuestState == STATE_RESTARTING) {
          resetQuestState(); 
          currentQuestState = STATE_IN_PROGRESS;
          
          if (digitalRead(CAPSULE_REED_PIN) == HIGH) { 
            Serial.println((__FlashStringHelper*)MSG_DOG_NRD); 
            lightingBlinkActive = true; 
            currentLightingBlinkState = true; 
            analogWrite(LIGHTING_LED_PIN, 255); 
            lastBlinkLightingTime = currentMillis; 
          } else { 
            digitalWrite(CAGE_LOCK_PIN, HIGH);
            cageLockInitialOpenTime = currentMillis;
            cageLockInitialOpenActive = true;

            lightingBlinkActive = false; 
            currentLightingBlinkState = false; 
            analogWrite(LIGHTING_LED_PIN, 0); 
            currentLightingBrightness = 0;
            lightingFadingIn = false; 
          }
        }
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_RESTART) == 0) {
        currentQuestState = STATE_RESTARTING; 
        resetQuestState(); 

        digitalWrite(DOOR_LOCK_PIN, HIGH);
        doorLockRestartTime = currentMillis;
        doorLockRestartActive = true;

        digitalWrite(CAGE_LOCK_PIN, HIGH);
        cageLockRestartTime = currentMillis;
        cageLockRestartActive = true;
        
        analogWrite(LIGHTING_LED_PIN, 255); 
        currentLightingBrightness = 255;
        lightingFadingIn = false;
        lightingBlinkActive = false; 
        currentLightingBlinkState = false; 
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_SKIP_DOG) == 0) {
        if (currentQuestState == STATE_IN_PROGRESS) {
          wasFastSpinningActive = false; 
          activateEndStage(); 
        } else {
        }
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_SKIP_PADLOCK) == 0) {
        if (!isPadlockActivated) {
          isPadlockActivated = true;
          Serial.println((__FlashStringHelper*)MSG_CHAIN_FALL);
          digitalWrite(DOOR_LOCK_PIN, HIGH);
          doorLockActiveTime = currentMillis;
          doorLockEngaged = true;
          initialCageReedState = digitalRead(CAGE_REED_PIN);

          if (currentQuestState == STATE_WAITING_FOR_START) {
            currentQuestState = STATE_IN_PROGRESS;
          }
        } else {
        }
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_STOP_CRYSTAL) == 0) {
        if (currentQuestState == STATE_GAME_FINISHED) {
          smoothTurnOffCrystal(); 
        }
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_READY) == 0) {
        resetQuestState(); 
        currentQuestState = STATE_WAITING_FOR_START;
        
        if (digitalRead(CAPSULE_REED_PIN) == HIGH) { 
          Serial.println((__FlashStringHelper*)MSG_DOG_NRD); 
          lightingBlinkActive = true; 
          currentLightingBlinkState = true; 
          analogWrite(LIGHTING_LED_PIN, 255); 
          lastBlinkLightingTime = currentMillis; 
        } else {
          lightingBlinkActive = false; 
          currentLightingBlinkState = false; 
          analogWrite(LIGHTING_LED_PIN, 255); 
          currentLightingBrightness = 255;
        }
      }
      // Обработка новых UART сообщений для освещения крыши
      else if (strcmp_P(receivedUartMessageBuffer, MSG_OWL_DWARF) == 0) {
        digitalWrite(ROOF_LIGHTING_PIN, HIGH);
      } else if (strcmp_P(receivedUartMessageBuffer, MSG_NOWL_DWARF) == 0) {
        digitalWrite(ROOF_LIGHTING_PIN, LOW);
      }
      
      receivedUartMessageIndex = 0;
      memset(receivedUartMessageBuffer, 0, MAX_UART_MESSAGE_LENGTH);
    } else {
      if (receivedUartMessageIndex < (MAX_UART_MESSAGE_LENGTH - 1)) {
        receivedUartMessageBuffer[receivedUartMessageIndex] = inChar;
        receivedUartMessageIndex++;
      }
    }
  }

  // --- ГЛАВНЫЙ КОНТРОЛЬ СОСТОЯНИЯ КВЕСТА ---
  // Логика моргания для STATE_WAITING_FOR_START и STATE_RESTARTING
  if (currentQuestState == STATE_WAITING_FOR_START || currentQuestState == STATE_RESTARTING) {
    // Неблокирующее управление локерами при restart
    if (doorLockRestartActive && (currentMillis - doorLockRestartTime >= RESTART_LOCK_DURATION)) {
      digitalWrite(DOOR_LOCK_PIN, LOW);
      doorLockRestartActive = false;
    }
    if (cageLockRestartActive && (currentMillis - cageLockRestartTime >= RESTART_LOCK_DURATION)) {
      digitalWrite(CAGE_LOCK_PIN, LOW);
      cageLockRestartActive = false;
    }

    // Моргание освещения, если активно (когда капсула НЕ замкнута)
    if (lightingBlinkActive) {
      if (digitalRead(CAPSULE_REED_PIN) == LOW) { 
        lightingBlinkActive = false; 
        currentLightingBlinkState = false; 
        analogWrite(LIGHTING_LED_PIN, 255); 
        currentLightingBrightness = 255;
      } else { 
        if (currentMillis - lastBlinkLightingTime >= BLINK_LIGHTING_INTERVAL) {
          lastBlinkLightingTime = currentMillis;
          currentLightingBlinkState = !currentLightingBlinkState; 
          analogWrite(LIGHTING_LED_PIN, currentLightingBlinkState ? 255 : 0); 
        }
      }
    }


    if (currentQuestState == STATE_IN_PROGRESS || currentQuestState == STATE_WAITING_FOR_START) {
      galetButton.tick();
      if(galetButton.isPress()){
        Serial.println("galet_on");
      }
      if(galetButton.isRelease()){
        Serial.println("galet_off");
      }
      flagButton.tick();
      if(flagButton.isPress()){
        Serial.println("flag4_on");
      }
      if(flagButton.isRelease()){
        Serial.println("flag4_off");
      }
    }
    return;
  }

  // --- Моргание освещения, если активно (в STATE_IN_PROGRESS, если дверь открыта) ---
  if (currentQuestState == STATE_IN_PROGRESS && lightingBlinkActive && digitalRead(CAPSULE_REED_PIN) == HIGH) {
    if (currentMillis - lastBlinkLightingTime >= BLINK_LIGHTING_INTERVAL) {
      lastBlinkLightingTime = currentMillis;
      currentLightingBlinkState = !currentLightingBlinkState; 
      analogWrite(LIGHTING_LED_PIN, currentLightingBlinkState ? 255 : 0); 
    }
  } else if (currentQuestState == STATE_IN_PROGRESS && lightingBlinkActive && digitalRead(CAPSULE_REED_PIN) == LOW) {
      lightingBlinkActive = false; 
      currentLightingBlinkState = false; 
      analogWrite(LIGHTING_LED_PIN, 255); 
      currentLightingBrightness = 255;
  }

  // --- Независимая логика новых датчиков: роза и флаг (активна после start) ---
  // Эта логика будет выполняться в STATE_IN_PROGRESS и STATE_GAME_FINISHED
  if (currentQuestState == STATE_IN_PROGRESS || currentQuestState == STATE_GAME_FINISHED) {
      int currentRoseReedState = digitalRead(ROSE_REED_PIN);
      if (lastRoseReedState == HIGH && currentRoseReedState == LOW) {
          Serial.println((__FlashStringHelper*)MSG_ROSE);
      } else if (lastRoseReedState == LOW && currentRoseReedState == HIGH) {
          Serial.println((__FlashStringHelper*)MSG_NROSE);
      }
      lastRoseReedState = currentRoseReedState;

      int currentFlagSensorState = digitalRead(FLAG_IR_SENSOR_PIN);
      if (lastFlagSensorState == LOW && currentFlagSensorState == HIGH) {
          // ИК-датчик обычно LOW когда что-то есть, HIGH когда свободно.
          // Если он "замкнут" (обнаружено что-то) и стал HIGH (свободно) - это размыкание
          Serial.println((__FlashStringHelper*)MSG_NFLAG2);
      } else if (lastFlagSensorState == HIGH && currentFlagSensorState == LOW) {
          // Если он "разомкнут" (свободно) и стал LOW (обнаружено что-то) - это замыкание
          Serial.println((__FlashStringHelper*)MSG_FLAG2);
      }
      lastFlagSensorState = currentFlagSensorState;
  }

  // --- Неблокирующее управление локером "клетка" при старте квеста ---
  if (cageLockInitialOpenActive && (currentMillis - cageLockInitialOpenTime >= CAGE_LOCK_INITIAL_OPEN_DURATION)) {
    digitalWrite(CAGE_LOCK_PIN, LOW);
    cageLockInitialOpenActive = false;
  }

  // --- Неблокирующее управление локером "клетка" при "end" ---
  if (cageLockEndOpenActive && (currentMillis - cageLockEndOpenTime >= CAGE_LOCK_END_OPEN_DURATION)) {
    digitalWrite(CAGE_LOCK_PIN, LOW);
    cageLockEndOpenActive = false;
    
    if (endReedTriggeredWithFastSpin) {
    }
  }

  // --- Неблокирующее управление замком "дверь" ---
  if (doorLockEngaged && (currentMillis - doorLockActiveTime >= 500)) { 
    digitalWrite(DOOR_LOCK_PIN, LOW);
    doorLockEngaged = false;
  }

  // --- ЭТАП 1: Проверка геркона "навесной замок" ---
  if (!isPadlockActivated && digitalRead(PADLOCK_REED_PIN) == LOW && isActive) {
    isPadlockActivated = true;
    Serial.println((__FlashStringHelper*)MSG_CHAIN_FALL);
    digitalWrite(DOOR_LOCK_PIN, HIGH);
    doorLockActiveTime = currentMillis; 
    doorLockEngaged = true;

    initialCageReedState = digitalRead(CAGE_REED_PIN);
  }

  // --- ЭТАП 2: Проверка геркона "капсула" на двери (открытие) ---
  if (isPadlockActivated && !isDoorOpened && digitalRead(CAPSULE_REED_PIN) == HIGH) {
    isDoorOpened = true;
    isDoorClosedAfterOpen = false;
    smoothTurnOnLighting(); 
    
    // При открытии двери колесо должно "уснуть"
    if (!endReedTriggeredWithFastSpin) { 
        putWheelToSleep(); // Вызываем функцию для принудительного "усыпления"
    } else {
        // Если endReedTriggeredWithFastSpin истинно, то эффекты выключатся только когда колесо успокоится (см. ниже).
        // Здесь мы просто убедимся, что периодические звуки при неактивности (если были) выключатся.
        periodicStorySoundActive = false;
        lastCageReedUnactivatedTime = 0;
    }
  }

  // --- Плавное включение освещения (LIGHTING_LED_PIN) ---
  if (lightingFadingIn && currentLightingBrightness < 255) {
    if (currentMillis - lastLightingFadeTime >= LIGHTING_FADE_INTERVAL) {
      currentLightingBrightness += LIGHTING_FADE_STEP;
      if (currentLightingBrightness > 255) currentLightingBrightness = 255;
      analogWrite(LIGHTING_LED_PIN, currentLightingBrightness);
      lastLightingFadeTime = currentMillis;
      if (currentLightingBrightness == 255) {
        lightingFadingIn = false;
      }
    }
  }


  // --- ЭТАП 3: Проверка закрытия двери и повторное открытие локера ---
  if (isDoorOpened && !isDoorClosedAfterOpen && digitalRead(CAPSULE_REED_PIN) == LOW) {
    isDoorClosedAfterOpen = true;
    doorCloseTime = currentMillis;
    
    // При закрытии двери колесо должно "уснуть"
    if (!endReedTriggeredWithFastSpin) { 
        putWheelToSleep(); // Вызываем функцию для принудительного "усыпления"
    } else {
        // Если endReedTriggeredWithFastSpin истинно, то эффекты выключатся только когда колесо успокоится (см. ниже).
        // Здесь мы просто убедимся, что периодические звуки при неактивности (если были) выключатся.
        periodicStorySoundActive = false;
        lastCageReedUnactivatedTime = 0;
    }
  }

  if (isDoorClosedAfterOpen && (currentMillis - doorCloseTime >= DOOR_REOPEN_DELAY)) {
    digitalWrite(DOOR_LOCK_PIN, HIGH);
    doorLockActiveTime = currentMillis; 
    doorLockEngaged = true;
    isDoorClosedAfterOpen = false;
  }

  // --- ЭТАП 4: Проверка геркона "рыцарь" и воспроизведение звуков Добби ---
  if (currentQuestState != STATE_GAME_FINISHED) { 
    int currentKnightReedState = digitalRead(KNIGHT_REED_PIN);
    if (lastKnightReedState == HIGH && currentKnightReedState == LOW) {
      //Serial.println((__FlashStringHelper*)MSG_DOBBY); 
    }
    lastKnightReedState = currentKnightReedState;
  }

  // --- ЭТАП 6: Логика геркона "клетка" (колесо) ---
  int currentCageReedState = digitalRead(CAGE_REED_PIN);

  if (isPadlockActivated && currentQuestState != STATE_GAME_FINISHED) { 
    if (!isCageReedInitialized && initialCageReedState != -1) {
        // Инициализация геркона "клетка" после первого изменения состояния
        if ((initialCageReedState == LOW && currentCageReedState == HIGH) ||
            (initialCageReedState == HIGH && currentCageReedState == LOW)) {
            
            isCageReedInitialized = true;
            
            lastCageReedActivationTime = currentMillis;
        }
    }

    if (isCageReedInitialized) {
      // Обнаружение быстрого вращения
      if (lastCageReedState == HIGH && currentCageReedState == LOW) {
        unsigned long pulseDuration = currentMillis - lastCageReedActivationTime;
        lastCageReedActivationTime = currentMillis; 
        

        if (pulseDuration < 2000 && pulseDuration > 0) { // Если быстрое вращение
          if (!isFastSpinning) { // Если только что вошли в режим быстрого вращения
            isFastSpinning = true;
            wasFastSpinningActive = true; 
            periodicFastSpinSoundActive = true;
            lastFastSpinStorySoundTime = currentMillis; 
            
            Serial.println((__FlashStringHelper*)MSG_GROWL);

            int randomIndex = random(NUM_STORY_SOUNDS);
            char buffer[MAX_UART_MESSAGE_LENGTH];
            strcpy_P(buffer, (PGM_P)pgm_read_word(&(STORY_SOUNDS[randomIndex])));

            vibroPulseState = true; 
            digitalWrite(VIBRO_MOTOR_PIN, HIGH); // Начальный импульс вибро
            analogWrite(LIGHTING_LED_PIN, 255); // Начальный импульс света
            lastVibroPulseTime = currentMillis;
            int patternIndex = random(NUM_VIBRO_PATTERNS);
            currentVibroOnDuration = VIBRO_ON_DURATIONS[patternIndex];
            currentVibroOffDuration = VIBRO_OFF_DURATIONS[patternIndex];

            digitalWrite(LED_STRIP_PIN, HIGH); 

            lastFastSpinEffectTime = currentMillis;
          }
          // Сбрасываем таймеры "спячки" и неактивности, если быстрое вращение активно
          periodicStorySoundActive = false;
          lastCageReedUnactivatedTime = 0;
          cageReedLowStartTime = 0; // Сбрасываем, если был LOW-отсчет, но теперь быстрое вращение
          cageReedWasLow = false;
        }
      }
      
      lastCageReedState = currentCageReedState;

      // Управление эффектами при быстром вращении (если isFastSpinning или endReedTriggeredWithFastSpin активно)
      if (isFastSpinning || (endReedTriggeredWithFastSpin && (digitalRead(VIBRO_MOTOR_PIN) == HIGH || digitalRead(LED_STRIP_PIN) == HIGH))) { // Уточнено условие для endReedTriggeredWithFastSpin
        // Пульсирующая вибрация вибромотора И светодиода освещения
        if (vibroPulseState) {
          if (currentMillis - lastVibroPulseTime >= currentVibroOnDuration) {
            digitalWrite(VIBRO_MOTOR_PIN, LOW);
            analogWrite(LIGHTING_LED_PIN, 0); 
            vibroPulseState = false;
            lastVibroPulseTime = currentMillis;
            int patternIndex = random(NUM_VIBRO_PATTERNS);
            currentVibroOnDuration = VIBRO_ON_DURATIONS[patternIndex];
            currentVibroOffDuration = VIBRO_OFF_DURATIONS[patternIndex];
          }
        } else {
          if (currentMillis - lastVibroPulseTime >= currentVibroOffDuration) {
            digitalWrite(VIBRO_MOTOR_PIN, HIGH);
            analogWrite(LIGHTING_LED_PIN, 255); 
            vibroPulseState = true;
            lastVibroPulseTime = currentMillis;
            int patternIndex = random(NUM_VIBRO_PATTERNS);
            currentVibroOnDuration = VIBRO_ON_DURATIONS[patternIndex];
            currentVibroOffDuration = VIBRO_OFF_DURATIONS[patternIndex];
          }
        }

        // Моргание 12V LED ленты
        if (currentMillis - lastBlinkTime_LEDStrip >= BLINK_INTERVAL_FAST) {
          lastBlinkTime_LEDStrip = currentMillis;
          digitalWrite(LED_STRIP_PIN, !digitalRead(LED_STRIP_PIN));
        }

        // Периодический запуск звуков во время быстрого вращения
        if (periodicFastSpinSoundActive && (currentMillis - lastFastSpinStorySoundTime >= 5000)) { 
          int randomIndex = random(NUM_STORY_SOUNDS);
          char buffer[MAX_UART_MESSAGE_LENGTH];
          strcpy_P(buffer, (PGM_P)pgm_read_word(&(STORY_SOUNDS[randomIndex])));
          Serial.println(buffer);
          lastFastSpinStorySoundTime = currentMillis; 
        }

      } 

      // 7.4. Проверка состояния геркона "капсула" И "клетка" для периодического звука неактивности
      // Этот блок работает только если isFastSpinning == false (нет быстрого вращения)
      if (!isFastSpinning) { 
        if (digitalRead(CAPSULE_REED_PIN) == HIGH) { // Если дверь открыта
          if (currentCageReedState == HIGH) { // И колесо не вращается (геркон разомкнут)
            if (lastCageReedUnactivatedTime == 0) { // Начало отсчета неактивности
              lastCageReedUnactivatedTime = currentMillis;
            }

            if (currentMillis - lastCageReedUnactivatedTime >= 12000 && !periodicStorySoundActive) {
                periodicStorySoundActive = true;
                lastStorySoundPlayTime = currentMillis;
            }
          } else { // Если геркон "клетка" замкнут (но не быстро, иначе isFastSpinning было бы true)
            lastCageReedUnactivatedTime = 0; // Сбрасываем таймер неактивности
            if (periodicStorySoundActive) {
              periodicStorySoundActive = false;
            }
          }
        } else { // Если дверь закрыта
            lastCageReedUnactivatedTime = 0;
            if (periodicStorySoundActive) {
              periodicStorySoundActive = false;
            }
        }

        // Воспроизведение периодических звуков неактивности
        if (periodicStorySoundActive && (currentMillis - lastStorySoundPlayTime >= 5000)) {
          int randomIndex = random(NUM_STORY_SOUNDS);
          char buffer[MAX_UART_MESSAGE_LENGTH];
          strcpy_P(buffer, (PGM_P)pgm_read_word(&(STORY_SOUNDS[randomIndex])));
          lastStorySoundPlayTime = currentMillis;
        }
      }


      // 7.5. Проверка условий для "спящего" состояния колеса И ВЫЗОВ ФУНКЦИИ putWheelToSleep()
      bool shouldGoToSleepCheck = false;

      // Условие 1: Геркон "клетка" замкнут более 12 секунд
      // Это условие для случая, когда колесо ЗАМЕРЛО в замкнутом положении на 12 секунд.
      if (currentCageReedState == LOW) { // Если геркон замкнут
        if (!cageReedWasLow) { // Первый раз стал LOW
          cageReedLowStartTime = currentMillis;
          cageReedWasLow = true;
        }
        if (currentMillis - cageReedLowStartTime >= 12000) {
          shouldGoToSleepCheck = true;
        }
      } else { // Если геркон разомкнут
        cageReedWasLow = false;
        cageReedLowStartTime = 0;
      }

      // Условие 2: Геркон "капсула" замкнут (дверь закрыта)
      if (digitalRead(CAPSULE_REED_PIN) == LOW) {
        shouldGoToSleepCheck = true;
      }
      
      // Если хотя бы одно условие спячки выполнено, вызываем функцию
      // Важно: putWheelToSleep() уже содержит проверку на активность, чтобы избежать лишних вызовов
      if (shouldGoToSleepCheck) {
        putWheelToSleep(); 
      }
    }
  }

  // --- ЭТАП 8: Логика геркона "end" (завершение игры) ---
  int currentEndReedState = digitalRead(END_REED_PIN);

  // Срабатывание геркона "end"
  if (lastEndReedState == HIGH && currentEndReedState == LOW) {
    if (currentQuestState == STATE_IN_PROGRESS) {
        // Если локер 'клетка' уже открывался из-за END и быстрого вращения,
        // и теперь колесо "спит" (isFastSpinning == false), то завершаем игру.
        if (endReedTriggeredWithFastSpin && !isFastSpinning) {
            currentQuestState = STATE_GAME_FINISHED;
            
            putWheelToSleep(); // Принудительно выключаем все эффекты колеса
            endReedTriggeredWithFastSpin = false; // Сброс флага после полного завершения
        } else {
            // Первое срабатывание END или срабатывание, когда колесо не "спит"
            activateEndStage(); 
        }
    }
  }
  lastEndReedState = currentEndReedState;


  // --- ЭТАП 9: Геркон "кристалл" (только после завершения игры) ---
  if (currentQuestState == STATE_GAME_FINISHED) {
    int currentCrystalReedState = digitalRead(CRYSTAL_REED_PIN);
    if (lastCrystalReedState == HIGH && currentCrystalReedState == LOW) {
      Serial.println((__FlashStringHelper*)MSG_PART_CRYSTAL);
      smoothTurnOnCrystal(); 
    }
    lastCrystalReedState = currentCrystalReedState;
  }

  // --- Плавное включение/выключение освещения кристалла (CRYSTAL_LIGHT_PIN) ---
  if (crystalFadingIn && currentCrystalBrightness < 255) {
    if (currentMillis - lastCrystalFadeTime >= CRYSTAL_FADE_INTERVAL) {
      currentCrystalBrightness += CRYSTAL_FADE_STEP;
      if (currentCrystalBrightness > 255) currentCrystalBrightness = 255;
      analogWrite(CRYSTAL_LIGHT_PIN, currentCrystalBrightness);
      lastCrystalFadeTime = currentMillis;
      if (currentCrystalBrightness == 255) {
        crystalFadingIn = false;
      }
    }
  } else if (crystalFadingOut && currentCrystalBrightness > 0) {
    if (currentMillis - lastCrystalFadeTime >= CRYSTAL_FADE_INTERVAL) {
      currentCrystalBrightness -= CRYSTAL_FADE_STEP;
      if (currentCrystalBrightness < 0) currentCrystalBrightness = 0;
      analogWrite(CRYSTAL_LIGHT_PIN, currentCrystalBrightness);
      lastCrystalFadeTime = currentMillis;
      if (currentCrystalBrightness == 0) {
        crystalFadingOut = false;
      }
    }
  }
}