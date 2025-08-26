#include <Arduino.h>
#include <FastLED.h> // Включаем библиотеку FastLED
#include "GyverButton.h"

// --- Пины для устройств ---
const int PIN_HERKON_OWA = 29;     // Геркон "сова"
const int PIN_LOKER_DOOR = 23;     // Локер "дверь" (через реле)
const int PIN_LED_ROOM = 12;       // Светодиод "освещение комнаты" (ШИМ-совместимый)
const int PIN_HERKON_DWARF = 31;   // Геркон "гном"
const int PIN_LED_WINDOW = 21;     // Освещение окна (ШИМ-совместимый для мгновенного включения/выключения)
const int PIN_HERKON_BOAT = 30;    // НОВЫЙ: Геркон "лодка"
const int PIN_IR_FLAG = 27;        // НОВЫЙ: ИК Датчик "Флаг"

// --- Пины для плиток с подсветкой ---
const int PIN_HERKON_TILE1 = A10;  // Геркон плитка 1
const int PIN_HERKON_TILE2 = A8;  // Геркон плитка 2
const int PIN_HERKON_TILE3 = 16;   // Геркон плитка 3
const int PIN_HERKON_TILE4 = A4;   // Геркон плитка 4
const int LED_PIN_TILES = 3;       // АДРЕСНАЯ ЛЕНТА ДЛЯ ПЛИТОК - ПЕРЕНАЗНАЧЕН НА ПИН 3
const int NUM_TILE_LEDS = 4;       // Количество светодиодов на ленте для плиток

CRGB tileLeds[NUM_TILE_LEDS];      // Массив для хранения цветов светодиодов плиток

// --- Пины для левого галетного переключателя ---
// Позиции: D46=2, D44=5, D42=4, D40=3
const int PIN_DIAL_LEFT_POS2 = 46;
const int PIN_DIAL_LEFT_POS3 = 44; // Это 5-я позиция на схеме
const int PIN_DIAL_LEFT_POS4 = 42; // Это 4-я позиция на схеме
const int PIN_DIAL_LEFT_POS5 = 40; // Это 3-я позиция на схеме

// --- Пины для правого галетного переключателя ---
// Позиции: D32=1, D34=2, D36=3, D38=4
const int PIN_DIAL_RIGHT_POS1 = 32;
const int PIN_DIAL_RIGHT_POS2 = 34;
const int PIN_DIAL_RIGHT_POS3 = 36;
const int PIN_DIAL_RIGHT_POS4 = 38;

// --- Состояния квеста (конечный автомат) ---
enum GameState {
  STATE_IDLE,          // Ожидание команд "start", "restart", "ready"
  STATE_STAGE1_GNOME_ACTIVATION, // Этап 1: Активация гнома
  STATE_STAGE2_OWL_GAME, // Этап 2: Отправка сов, игра с гномом (логика позже)
  STATE_STAGE3_ALL_OWLS_SENT // Этап 3: Все совы отправлены (логика позже)
};

GameState currentGameState = STATE_IDLE; // Начальное состояние квеста

// --- Переменные для millis() ---
unsigned long previousMillisLockerDoor = 0;
const long intervalLockerDoorOpen = 500; // Локер открыт 0.5 секунды
const long intervalLockerDoorReopen = 8000; // Повторное открытие двери каждые 8 секунд

unsigned long previousMillisLedRoomFade = 0;
const long intervalLedRoomFade = 20; // Интервал для плавного включения (для analogWrite)
int currentLedRoomBrightness = 0;
const int MAX_LED_ROOM_BRIGHTNESS = 255; // Максимальная яркость светодиода комнаты

const int MAX_LED_WINDOW_BRIGHTNESS = 255; // Максимальная яркость светодиода окна
int currentWindowLightValue = 0; // Переменная для отслеживания текущей яркости окна

// --- Флаги и состояния датчиков ---
bool isDoorLockerOpen = false; // Открыт ли локер двери
bool isRoomLightFadingIn = false; // Флаг, что свет в процессе плавного включения
bool initialOwlHerconTriggered = false; // Флаг для первого срабатывания геркона "сова"

// --- Флаги для решения плиток ---
bool tile1_solved = false; // Флаг, что плитка 1 успешно решена (сова отправлена)
bool tile2_solved = false; // Флаг, что плитка 2 успешно решена
bool tile3_solved = false; // Флаг, что плитка 3 успешно решена
bool tile4_solved = false; // Флаг, что плитка 4 успешно решена

static unsigned long lastGnomeSoundMillis = 0; // Перемещен в глобальную область, чтобы сбрасывать в resetGame
const long gnomeSoundCooldown = 2000; // 2 секунды кулдаун, чтобы звук не спамил

// --- Переменные для Этапа 3 ---
bool stage3Entered = false; // Флаг, чтобы действия при входе в Stage 3 выполнялись только один раз
uint8_t gHue = 0; // Для анимации радуги
unsigned long stage3RainbowStartTime = 0; // Время начала радужной анимации
const long stage3RainbowDuration = 10000; // Длительность радуги перед переходом на оранжевый (10 секунд)
bool stage3OrangeSet = false; // Флаг, чтобы установить оранжевый цвет только один раз

// --- Новые переменные для лодки и флага ---
unsigned long lastBoatTriggerMillis = 0;
const long boatCooldown = 2000; // Кулдаун для лодки 2 секунды
bool boatTriggeredRecently = false; // Флаг для отслеживания недавнего срабатывания

unsigned long lastFlagTriggerMillis = 0;
const long flagCooldown = 2000; // Кулдаун для флага 2 секунды
bool flagTriggeredRecently = false; // Флаг для отслеживания недавнего срабатывания

GButton galetButton(PIN_HERKON_BOAT);
GButton flagButton(PIN_IR_FLAG);

// --- Прототипы функций ---
void setup();
void loop();
void handleSerialCommands();
void resetGame();
void prepareRoom();
void openLockerDoor();
void closeLockerDoor();
void startRoomLightFadeIn();
void controlRoomLightFadeProcess();
void sendAudioCommand(const String& filename);
void handleBoatSensor(); // НОВЫЙ ПРОТОТИП
void handleFlagSensor(); // НОВЫЙ ПРОТОТИП

// Функции для Этапа 2
void setTileLedColor(int tileIndex, CRGB color);
void fadeTileLedToColor(int tileIndex, CRGB targetColor, int fadeSpeed = 5); // Для плавного перехода
void setWindowLight(int brightness); // Новая функция для мгновенного управления окном

int readLeftDialPosition();
int readRightDialPosition();
bool checkAllTilesSolved(); // Проверка, что все плитки решены

// --- Функции для анимации ---
void rainbowAnimation(); // Новая функция для радужной анимации

// --- Функции для этапов квеста ---
void runStageIdle();
void runStage1GnomeActivation();
void runStage2OwlGame();
void runStage3AllOwlsSent();

// =========================================================================
// SETUP - Выполняется один раз при запуске Arduino
// =========================================================================
void setup() {
  Serial.begin(9600); // Инициализация последовательного порта

  // Инициализация FastLED
  // !!! ВАЖНО: Если лента не светится, попробуйте поменять GRB на RGB или BRG !!!
  FastLED.addLeds<WS2812B, LED_PIN_TILES, GRB>(tileLeds, NUM_TILE_LEDS);
  FastLED.setBrightness(100); // Общая яркость для адресных лент (можно настроить)

  // Устанавливаем пины на вход/выход
  pinMode(PIN_HERKON_OWA, INPUT_PULLUP);
  pinMode(PIN_HERKON_DWARF, INPUT_PULLUP);
  pinMode(PIN_HERKON_TILE1, INPUT_PULLUP);
  pinMode(PIN_HERKON_TILE2, INPUT_PULLUP);
  pinMode(PIN_HERKON_TILE3, INPUT_PULLUP);
  pinMode(PIN_HERKON_TILE4, INPUT_PULLUP);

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

  pinMode(PIN_LOKER_DOOR, OUTPUT);
  pinMode(PIN_LED_ROOM, OUTPUT);
  pinMode(PIN_LED_WINDOW, OUTPUT);

  // Пины галетных переключателей
  pinMode(PIN_DIAL_LEFT_POS2, INPUT_PULLUP);
  pinMode(PIN_DIAL_LEFT_POS3, INPUT_PULLUP);
  pinMode(PIN_DIAL_LEFT_POS4, INPUT_PULLUP);
  pinMode(PIN_DIAL_LEFT_POS5, INPUT_PULLUP);
  pinMode(PIN_DIAL_RIGHT_POS1, INPUT_PULLUP);
  pinMode(PIN_DIAL_RIGHT_POS2, INPUT_PULLUP);
  pinMode(PIN_DIAL_RIGHT_POS3, INPUT_PULLUP);
  pinMode(PIN_DIAL_RIGHT_POS4, INPUT_PULLUP);

  // Начальное состояние всех устройств:
  // Локер закрыт, свет выключен, плитки выключены.
  digitalWrite(PIN_LOKER_DOOR, LOW);
  analogWrite(PIN_LED_ROOM, 0); // Свет в комнате ВЫКЛЮЧЕН при старте
  analogWrite(PIN_LED_WINDOW, 0); // Свет окна ВЫКЛЮЧЕН при старте
  currentWindowLightValue = 0; // Инициализируем текущую яркость окна
  FastLED.clear();
  FastLED.show();

  Serial.println("Quest Room 'Owl Room' initialized. Waiting for commands.");
  currentGameState = STATE_STAGE1_GNOME_ACTIVATION; // Убеждаемся, что мы в начальном состоянии
}

// =========================================================================
// LOOP - Выполняется многократно в цикле
// =========================================================================
void loop() {
  handleSerialCommands(); // Всегда проверяем команды по UART

  // Вызываем функцию, соответствующую текущему состоянию игры
  switch (currentGameState) {
    case STATE_IDLE:
      runStageIdle();
      break;
    case STATE_STAGE1_GNOME_ACTIVATION:
      runStage1GnomeActivation();
      break;
    case STATE_STAGE2_OWL_GAME:
      runStage2OwlGame();
      break;
    case STATE_STAGE3_ALL_OWLS_SENT:
      runStage3AllOwlsSent(); // Логика будет добавлена позже
      break;
  }

  // Общие проверки и управления, которые должны работать независимо от этапа
  // Закрытие локера через 0.5 сек после открытия.
  if (isDoorLockerOpen && millis() - previousMillisLockerDoor >= intervalLockerDoorOpen) {
    closeLockerDoor();
  }

  // Продолжаем процессы плавного включения/выключения
  controlRoomLightFadeProcess();
  FastLED.show(); // Обновляем светодиоды FastLED в каждом цикле

  // НОВЫЕ: Проверка датчиков лодки и флага, если игра уже началась
  if (currentGameState != STATE_IDLE) {
    handleBoatSensor();
    handleFlagSensor();
  }
}

// =========================================================================
// ОБРАБОТКА КОМАНД UART
// =========================================================================
void handleSerialCommands() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    Serial.print("Received command: ");
    Serial.println(command);

    if (command == "start") {
      if (currentGameState == STATE_IDLE) {
        // При команде 'start' свет не включаем сразу, ждём геркона совы
        currentGameState = STATE_STAGE1_GNOME_ACTIVATION;
      } else {
      }
    } else if (command == "restart") {
      resetGame(); // resetGame теперь выключает свет
    } else if (command == "ready") {
      prepareRoom(); // prepareRoom вызывает resetGame
    } else if (command == "skip_owlroom") {
      initialOwlHerconTriggered = true; // Имитируем срабатывание геркона совы
      openLockerDoor(); // Локер всё равно открываем, вдруг нужно по логике квеста
      startRoomLightFadeIn(); // Включаем свет в комнате
      // Имитируем решение всех плиток
      tile1_solved = true;
      tile2_solved = true;
      tile3_solved = true;
      tile4_solved = true;
      // Включаем соответствующие светодиоды плиток зеленым
      setTileLedColor(3, CRGB::Green); // Плитка 1 -> LED 3
      setTileLedColor(2, CRGB::Green); // Плитка 2 -> LED 2
      setTileLedColor(1, CRGB::Green); // Плитка 3 -> LED 1
      setTileLedColor(0, CRGB::Green); // Плитка 4 -> LED 0
      currentGameState = STATE_STAGE3_ALL_OWLS_SENT;
    } else if (command == "skip_owl") { // НОВАЯ КОМАНДА
        if (!initialOwlHerconTriggered) { // Если ещё не было срабатывания геркона совы
          initialOwlHerconTriggered = true;
          openLockerDoor();
          startRoomLightFadeIn();
        }
        currentGameState = STATE_STAGE2_OWL_GAME;
    } else if (command.startsWith("play_")) {
      sendAudioCommand(command.substring(5));
    } else {
      Serial.println(command);
    }
  }
}

// =========================================================================
// ОБЩИЕ ФУНКЦИИ УПРАВЛЕНИЯ УСТРОЙСТВАМИ И СОСТОЯНИЯМИ
// =========================================================================

void resetGame() {
  currentGameState = STATE_IDLE;
  initialOwlHerconTriggered = false;
  isDoorLockerOpen = false;
  isRoomLightFadingIn = false;
  currentLedRoomBrightness = 0;
  lastGnomeSoundMillis = 0; // Сбрасываем таймер гнома при рестарте
  stage3Entered = false; // Сброс флага для Этапа 3
  stage3OrangeSet = false; // Сброс флага для мгновенного перехода к оранжевому

  // Сброс флагов плиток
  tile1_solved = false;
  tile2_solved = false;
  tile3_solved = false;
  tile4_solved = false;

  digitalWrite(PIN_LOKER_DOOR, LOW); // Локер закрыт (для вашего реле)

  // Свет в комнате и окне ВЫКЛЮЧЕН при reset
  analogWrite(PIN_LED_ROOM, 0);
  currentLedRoomBrightness = 0;
  setWindowLight(0); // Мгновенное выключение окна

  FastLED.clear();                    // Выключаем все светодиоды плиток
  FastLED.show();

  // Сброс новых флагов для датчиков лодки и флага
  boatTriggeredRecently = false;
  flagTriggeredRecently = false;
}

void prepareRoom() {
  resetGame(); // prepareRoom теперь вызывает resetGame, который выключает свет
}

void openLockerDoor() {
  if (!isDoorLockerOpen) {
    digitalWrite(PIN_LOKER_DOOR, HIGH); // HIGH для включения реле (локер открыт)
    previousMillisLockerDoor = millis(); // Сброс таймера для 0.5 сек открытия
    isDoorLockerOpen = true;
  }
}

void closeLockerDoor() {
  digitalWrite(PIN_LOKER_DOOR, LOW); // LOW для выключения реле (локер закрыт)
  isDoorLockerOpen = false;
  previousMillisLockerDoor = millis(); // Сбрасываем таймер для отсчета 8 секунд ДО СЛЕДУЮЩЕГО открытия
}

void startRoomLightFadeIn() {
  if (!isRoomLightFadingIn && currentLedRoomBrightness < MAX_LED_ROOM_BRIGHTNESS) {
    isRoomLightFadingIn = true;
    previousMillisLedRoomFade = millis();
  }
}

void controlRoomLightFadeProcess() {
  if (isRoomLightFadingIn) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillisLedRoomFade >= intervalLedRoomFade) {
      previousMillisLedRoomFade = currentMillis;
      if (currentLedRoomBrightness < MAX_LED_ROOM_BRIGHTNESS) {
        currentLedRoomBrightness += 5;
        if (currentLedRoomBrightness > MAX_LED_ROOM_BRIGHTNESS) {
          currentLedRoomBrightness = MAX_LED_ROOM_BRIGHTNESS;
        }
        analogWrite(PIN_LED_ROOM, currentLedRoomBrightness);
      } else {
        isRoomLightFadingIn = false;
      }
    }
  }
}

// Функция для мгновенного управления яркостью окна
void setWindowLight(int brightness) {
  // Вызываем analogWrite и Serial.print только если яркость изменилась
  if (brightness != currentWindowLightValue) {
    analogWrite(PIN_LED_WINDOW, brightness);
    currentWindowLightValue = brightness; // Обновляем отслеживаемую яркость
  }
}

void sendAudioCommand(const String& filename) {
  Serial.println(filename);
}

// НОВАЯ: Обработка датчика лодки
void handleBoatSensor() {
  //Serial.println(!digitalRead(PIN_HERKON_BOAT));
  galetButton.tick();
    if(galetButton.isPress()){
      Serial.println("galet_on");
    }
    if(galetButton.isRelease()){
      Serial.println("galet_off");
    }
}

// НОВАЯ: Обработка датчика флага
void handleFlagSensor() {
  flagButton.tick();
    if(flagButton.isPress()){
      Serial.println("flag3_on");
    }
    if(flagButton.isRelease()){
      Serial.println("flag3_off");
    }
}

// =========================================================================
// ФУНКЦИИ УПРАВЛЕНИЯ ПЛИТКАМИ И ГАЛЕТНИКАМИ (ЭТАП 2)
// =========================================================================

// Установка цвета для конкретного светодиода плитки
void setTileLedColor(int tileIndex, CRGB color) {
  if (tileIndex >= 0 && tileIndex < NUM_TILE_LEDS) {
    tileLeds[tileIndex] = color;
  }
}

// Плавный переход цвета светодиода плитки
void fadeTileLedToColor(int tileIndex, CRGB targetColor, int fadeSpeed) {
  if (tileIndex >= 0 && tileIndex < NUM_TILE_LEDS) {
    // Не смешиваем, если цвет уже целевой или плитка решена (зеленая)
    if (tileLeds[tileIndex] == targetColor || tileLeds[tileIndex] == CRGB::Green) {
      return; // Уже нужный цвет, или плитка решена, ничего не делаем
    }
    tileLeds[tileIndex] = blend(tileLeds[tileIndex], targetColor, fadeSpeed);
  }
}

// Чтение позиции левого галетного переключателя
// D46=2, D44=5, D42=4, D40=3
int readLeftDialPosition() {
  if (digitalRead(PIN_DIAL_LEFT_POS2) == LOW) return 2;
  if (digitalRead(PIN_DIAL_LEFT_POS3) == LOW) return 5; // D44 -> Pos 5
  if (digitalRead(PIN_DIAL_LEFT_POS4) == LOW) return 4; // D42 -> Pos 4
  if (digitalRead(PIN_DIAL_LEFT_POS5) == LOW) return 3; // D40 -> Pos 3
  return 0; // Возвращаем 0, если ни один контакт не замкнут (или другая позиция)
}

// Чтение позиции правого галетного переключателя
// D32=1, D34=2, D36=3, D38=4
int readRightDialPosition() {
  if (digitalRead(PIN_DIAL_RIGHT_POS1) == LOW) return 1;
  if (digitalRead(PIN_DIAL_RIGHT_POS2) == LOW) return 2;
  if (digitalRead(PIN_DIAL_RIGHT_POS3) == LOW) return 3;
  if (digitalRead(PIN_DIAL_RIGHT_POS4) == LOW) return 4;
  return 0; // Возвращаем 0, если ни один контакт не замкнут (или другая позиция)
}

// Проверка, все ли плитки решены (совы отправлены)
bool checkAllTilesSolved() {
  return tile1_solved && tile2_solved && tile3_solved && tile4_solved;
}

// =========================================================================
// ФУНКЦИИ ДЛЯ АНИМАЦИИ
// =========================================================================
// Анимация переливающейся радуги для плиток
void rainbowAnimation() {
  fill_rainbow(tileLeds, NUM_TILE_LEDS, gHue, 45); // 45 - это шаг изменения цвета
  gHue++; // Продвигаем радугу
  if (gHue >= 255) {
    gHue = 0; // Закольцовываем значение
  }
}

// =========================================================================
// ФУНКЦИИ ЭТАПОВ КВЕСТА
// =========================================================================

void runStageIdle() {
  // В этом состоянии мы просто ждем команд по UART
}

void runStage1GnomeActivation() {
  // Проверяем геркон "сова"
  if (digitalRead(PIN_HERKON_OWA) == LOW) {
    if (!initialOwlHerconTriggered) { // Если это первое срабатывание геркона совы
      initialOwlHerconTriggered = true;
      sendAudioCommand("door_owl"); // Звук открытия двери/совы
      openLockerDoor();                 // Открытие локера
      startRoomLightFadeIn();           // Плавное включение света в комнате
    }
  }

  // Переход на Этап 2: когда свет в комнате полностью включен
  if (initialOwlHerconTriggered && !isRoomLightFadingIn && currentLedRoomBrightness == MAX_LED_ROOM_BRIGHTNESS && currentGameState != STATE_STAGE2_OWL_GAME) {
      currentGameState = STATE_STAGE2_OWL_GAME;
      Serial.println("Entering Stage 2: Owl Game.");
  }
}

// Этап:2 - Отправка сов игра с гномом
void runStage2OwlGame() {
  // --- Логика геркона ГНОМА ---
  if (digitalRead(PIN_HERKON_DWARF) == LOW) {
    if (millis() - lastGnomeSoundMillis >= gnomeSoundCooldown) {
      sendAudioCommand("owl_flew");
      lastGnomeSoundMillis = millis();
    }
  }

  // --- Логика повторного открытия локера ---
  // Локер будет открываться каждые 8 секунд, пока не наступит Этап 3.
  if (initialOwlHerconTriggered && !isDoorLockerOpen && millis() - previousMillisLockerDoor >= intervalLockerDoorReopen) {
    openLockerDoor();
  }

  bool anyTileHerconActive = false; // Флаг для проверки активности любого геркона плитки

  // Проверка герконов плиток и управление их подсветкой
  // Плитка 1 (адресный светодиод 3)
  if (digitalRead(PIN_HERKON_TILE1) == LOW) {
    if (!tile1_solved) {
      fadeTileLedToColor(3, CRGB::Orange, 50); // Управление светодиодом с индексом 3
      anyTileHerconActive = true;
    }
  } else {
    if (!tile1_solved) {
      fadeTileLedToColor(3, CRGB::Black, 50);
    }
  }

  // Плитка 2 (адресный светодиод 2)
  if (digitalRead(PIN_HERKON_TILE2) == LOW) {
    if (!tile2_solved) {
      fadeTileLedToColor(2, CRGB::Orange, 50); // Управление светодиодом с индексом 2
      anyTileHerconActive = true;
    }
  } else {
    if (!tile2_solved) {
      fadeTileLedToColor(2, CRGB::Black, 50);
    }
  }

  // Плитка 3 (адресный светодиод 1)
  if (digitalRead(PIN_HERKON_TILE3) == LOW) {
    if (!tile3_solved) {
      fadeTileLedToColor(1, CRGB::Orange, 50); // Управление светодиодом с индексом 1
      anyTileHerconActive = true;
    }
  } else {
    if (!tile3_solved) {
      fadeTileLedToColor(1, CRGB::Black, 50);
    }
  }

  // Плитка 4 (замыкается геркон A0) -> управляет светодиодом 0 (индекс 0)
  if (digitalRead(PIN_HERKON_TILE4) == LOW) {
    if (!tile4_solved) {
      fadeTileLedToColor(0, CRGB::Orange, 50); // Управление светодиодом с индексом 0
      anyTileHerconActive = true;
    }
  } else {
    if (!tile4_solved) {
      fadeTileLedToColor(0, CRGB::Black, 50);
    }
  }

  // Управление освещением окна (мгновенное включение/выключение)
  if (anyTileHerconActive) {
    setWindowLight(MAX_LED_WINDOW_BRIGHTNESS);
  } else {
    setWindowLight(0);
  }

  // Логика галетных переключателей и герконов плитки для "отправки совы"
  int leftDialPos = readLeftDialPosition();
  int rightDialPos = readRightDialPosition();

  // --- Условия для каждой плитки (Новая логика) ---

  // Плитка 1 (замыкается геркон A12) -> управляет светодиодом 3 (индекс 3)
  if (digitalRead(PIN_HERKON_TILE1) == LOW && leftDialPos == 2 && rightDialPos == 1 && !tile1_solved) {
    sendAudioCommand("owl_flew");
    setTileLedColor(3, CRGB::Green); // Управление светодиодом с индексом 3
    tile1_solved = true;
  }

  // Плитка 2 (замыкается геркон A14) -> управляет светодиодом 2 (индекс 2)
  if (digitalRead(PIN_HERKON_TILE2) == LOW && leftDialPos == 5 && rightDialPos == 2 && !tile2_solved) {
    sendAudioCommand("owl_flew");
    setTileLedColor(2, CRGB::Green); // Управление светодиодом с индексом 2
    tile2_solved = true;
  }

  // Плитка 3 (замыкается геркон 30) -> управляет светодиодом 1 (индекс 1)
  if (digitalRead(PIN_HERKON_TILE3) == LOW && leftDialPos == 4 && rightDialPos == 3 && !tile3_solved) {
    sendAudioCommand("owl_flew");
    setTileLedColor(1, CRGB::Green); // Управление светодиодом с индексом 1
    tile3_solved = true;
  }

  // Плитка 4 (замыкается геркон A0) -> управляет светодиодом 0 (индекс 0)
  if (digitalRead(PIN_HERKON_TILE4) == LOW && leftDialPos == 3 && rightDialPos == 4 && !tile4_solved) {
    sendAudioCommand("owl_flew");
    setTileLedColor(0, CRGB::Green); // Управление светодиодом с индексом 0
    tile4_solved = true;
  }

  // Проверяем, все ли совы отправлены
  if (checkAllTilesSolved()) {
    currentGameState = STATE_STAGE3_ALL_OWLS_SENT;
  }
}

// Этап:3 - Все совы отправлены
void runStage3AllOwlsSent() {
  if (!stage3Entered) {
    stage3Entered = true; // Устанавливаем флаг, чтобы этот блок выполнился только один раз
    sendAudioCommand("owl_success"); // Проигрываем первый звук
    delay(500); // Небольшая задержка, если mp3 плееру нужно время между командами
    stage3RainbowStartTime = millis(); // Запускаем таймер для радужной анимации
  }

  // Управление герконом гнома на Этапе 3
  if (digitalRead(PIN_HERKON_DWARF) == LOW) {
    if (millis() - lastGnomeSoundMillis >= gnomeSoundCooldown) {
      lastGnomeSoundMillis = millis();
    }
  }

  // Логика анимации радуги и последующего мгновенного перехода к оранжевому
  if (millis() - stage3RainbowStartTime < stage3RainbowDuration) {
    // Продолжаем показывать радугу, если время ещё не вышло
    rainbowAnimation();
  } else {
    // После 10 секунд, мгновенно переходим к оранжевому цвету, если ещё не сделали этого
    if (!stage3OrangeSet) {
      for (int i = 0; i < NUM_TILE_LEDS; i++) {
        tileLeds[i] = CRGB::Orange; // Мгновенно устанавливаем оранжевый
      }
      stage3OrangeSet = true; // Устанавливаем флаг, чтобы это выполнилось только один раз
    }
  }

  // FastLED.show() вызывается в loop()
}