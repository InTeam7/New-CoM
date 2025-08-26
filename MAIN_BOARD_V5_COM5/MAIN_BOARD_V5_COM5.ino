
//-------------------------- библиотеки
#define crimeDoorPin 38     // геркон на дверь в тюрьме первая комната
#define startDoorPin 41     // геркон открытия первой комнаты
#define galetSwitchesPin 40 // галетники в первой комнате
#define firePin 42          // печать снаружи башни центральной геркон
#define sealSpacePin 44     // камни в центрольной башне герконы в параллель
#define finalMovePin 43     // геркон для пацана в конце
#define helpButtonPin 47    // камень помощи
#define voltagePin A1       // аналогвый пин напруга

const int pinA = A14;  // Адресный вход A (LSB)
const int pinB = 53;  // Адресный вход B
const int pinC = 52;  // Адресный вход C (MSB)
const int board1 = 21; // Выход Y
const int board2 = 20; // Выход Y
const int board3 = A12; // Выход Y
const int board4 = 33; // Выход Y

#define helpIndicCount 1
#define helpIndicPin 50
#define FirstRoomStripIndicCount 8
#define FirstRoomStripIndicPin 6 // in the last version it was 48
#define CandleStripIndicCount 1
#define CandleStripIndicPin 51
#define CauldronStripIndicCount 9
#define CauldronStripIndicPin 48 // in the last version it was 49
#define CauldronRoomStripIndicCount 12
#define CauldronRoomStripIndicPin 12
#define memory_LedIndicCount 41
#define memory_LedIndicPin 11 // Поменял пины местами с final_LedIndicPin
#define final_LedIndicCount 42
#define final_LedIndicPin 1 // Поменял пины местами с memory_LedIndicPin

#include <Adafruit_NeoPixel.h>
#include <SoftwareSerial.h>
#include <OneWire.h>
#include "GyverButton.h"
#include <Servo.h>
//----------------------
//---------------экзэмпляры классов
//-----------коммуникации
SoftwareSerial mySerial(10, 20); // rx tx
//---------------------
//------------------------ленты адрески
Adafruit_NeoPixel FirstRoomStrip = Adafruit_NeoPixel(FirstRoomStripIndicCount, FirstRoomStripIndicPin, NEO_GRB + NEO_KHZ800);          /// адреска в первой комнате
Adafruit_NeoPixel CandleStrip = Adafruit_NeoPixel(CandleStripIndicCount, CandleStripIndicPin, NEO_GRB + NEO_KHZ800);                   ////адреска на свече
Adafruit_NeoPixel CauldronStrip = Adafruit_NeoPixel(CauldronStripIndicCount, CauldronStripIndicPin, NEO_GRB + NEO_KHZ800);             ////адреска в котле
Adafruit_NeoPixel CauldronRoomStrip = Adafruit_NeoPixel(CauldronRoomStripIndicCount, CauldronRoomStripIndicPin, NEO_GRB + NEO_KHZ800); /// потолочное освещение в комнате зельеварения
Adafruit_NeoPixel memory_Led = Adafruit_NeoPixel(memory_LedIndicCount, memory_LedIndicPin, NEO_GRB + NEO_KHZ800);                      /// финалочка адреска на башне на отдельной нане +20 пин
Adafruit_NeoPixel help_Light(helpIndicCount, helpIndicPin, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel final_Led(final_LedIndicCount, final_LedIndicPin, NEO_GRB + NEO_KHZ800);

Adafruit_NeoPixel strip1 = Adafruit_NeoPixel(152, 8, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip2 = Adafruit_NeoPixel(101, 2, NEO_GRB + NEO_KHZ800);

//--------------------------
Servo boyServo;

//------------------------------
//------------герконы кнопки и входы
GButton startDoor(startDoorPin);         // геркон на стартовой двери
GButton galetSwitches(galetSwitchesPin); // галетники в первой комнате
GButton sealSpace(sealSpacePin);         /// печать площадка внутри башни
GButton finalMove(finalMovePin);         /// геркон место пацанчика в башне
GButton crimeDoor(crimeDoorPin);         /// геркон место пацанчика в башне
GButton helpButton(helpButtonPin);       /// геркон место пацанчика в башне
GButton clock1Button(1);  
GButton clock2Button(1); 
GButton fireButton(firePin);     
const byte KnockSens = A0;               // пьезодатчик аналоговый
const byte WindowSens = A13;             // датчик пересечения на окне


const byte tumbFirstRoom = 46; // тумблер первой комнаты
const byte firstCrystal = 27;  // геркон первого кристала
const byte secondCrystal = 24;
const byte thirdCrystal = 23;
const byte fourCrystal = 25;

//-------------------
//----------------RFID
OneWire myRFID(13); // рфидка на котле в комнате зельеварения

byte addr[8];

// воспоминания
unsigned long _presentTimer;
byte _stages = 0;
bool _present = 0;
byte lightBr = 0;
byte iterator = 0;
bool symbolFade = 1;
bool flagSalut = 1;
byte _levels = 0;
byte _stones = 0;
int symbolBrightness = 0;
unsigned long symbolFadeTimer = 0;
unsigned long fadeWhiteTimer = 0;
unsigned long MemoryCheckInterval;
unsigned long MemoryItem1Interval;
unsigned long MemoryItem2Interval;
unsigned long MemoryItem3Interval;
unsigned long MemoryItem4Interval;
unsigned long MemoryItemsInterval;
unsigned long voltageTimer;
unsigned long lightFlashTimer;
unsigned long rainbowCyclesPreviousMillis = 0;
unsigned long pixelsInterval = 10;
unsigned long stepsTimer;
unsigned long libraryOpenTimer;
int rainbowCycles = 0;
int rainbowCycleCycles = 0;
int repeatCount = 0;

int Timings[] = {3000, 2500, 2000, 1500};
int TimingsFade[] = {5, 4, 3, 2};
int CountsFade[] = {1, 3, 5, 15};
int CountsFallen[] = {1, 2, 5, 10};

//----------------------------------
// флажки состояний
bool tumbStateFlag; // флажок для тумблера что бы знать состояние до уровня
bool FirstFlag = 0;
bool SecondFlag = 0;
bool ThirdFlag = 0;
bool FourFlag = 0;
bool KnockState = 0;
bool upHelp;
byte light;
bool FirstBottleTrue = 1;
bool FirstBottleFalse = 1;
bool SecondBottleTrue = 1;
bool SecondBottleFalse = 1;
bool ThirdBottleTrue = 1;
bool ThirdBottleFalse = 1;
bool FourBottleTrue = 1;
bool FourBottleFalse = 1;
bool helpFlag;
bool flagSound = 1;
bool _trollDoor = 0;

///////////////////таймеры туть
unsigned long FireInterval = 0;
unsigned long CauldronFireInterval = 0;
unsigned long CauldronFireMistakeInterval = 0;
unsigned long CauldronFireTrueInterval = 0;
unsigned long KnockInterval = 0;
unsigned long KnockIntervalLow = 0;
unsigned long Bottle1Timer = 0;
unsigned long Bottle2Timer = 0;
unsigned long Bottle3Timer = 0;
unsigned long Bottle4Timer = 0;
unsigned long sealSpaceTimer;
unsigned long doorDef;
unsigned long doorTimer;
unsigned long finalPresentation;
unsigned long safeTimer;
//////////////////
const int threshold = 300; // пороговое значение для пьезодатчика изменить в зависимости от вибраций
int scrollNumber = 0;      // последовательность свитков
////////////
byte level = 0; // уровни для квеста установить какой нужен в случае проверки
byte Bottle = 0;
String BotScore = "";
byte OwlScore = 0;
byte NumKnock = 0;
bool doorFlags = 1;
bool flagStory = 1;
//////двери - шерифы
const byte MansardDoor = A6;     // шериф мансарды
const byte PotionsRoomDoor = A3; // шериф команты зельеварения
const byte LibraryDoor = A11;    // шериф библиотеки
const byte BankDoor = A4;        // шериф банка
const byte HightTowerDoor = A9;  // шериф последней башни
const byte HightTowerDoor2 = 30;  // шериф последней башни
const byte MemoryRoomDoor = A2;  // шериф комнаты воспоминаний

// тайники - шерифы
const byte LibraryLight = A7;    // шериф тайника мансарда
const byte PotionsStashDoor = 34;    // шериф тайника зельеваренья
const byte BankStashDoor = A10;      // шериф тайника в банке
const byte MemoryRoomStashDoor = A5; // шериф тайника в банке

// соленоид
const byte KnockSol = A8; ////соленоид тук тука
// свет обычные ленты
const byte HallLight = 37;          /// свет 1 комнаты
const byte UfHallLight = A5;          /// свет 1 комнаты уф
const byte MansardLight = 39;        /// свет внутри мансарды лента
const byte LastTowerTopLight = 36;   ////свет наверху led башни круглой(последней)
const byte LastTowerBottomLight = 3; // проставить свет внизу последней башни точка
const byte BankRoomLight = 4;        ////бра в банке
const byte MemoryLight = 32;         // факела в комнате воспоминаний
const byte TorchLight = 7;           // факела в последней башне
// светодиодные шары
const byte BallRedLight = 3; // проставить
///////////////////////////keys RFID
unsigned int validHex[][8] = {
    {0x1, 0xC9, 0x0, 0x0, 0x0, 0x0, 0x0, 0x34}, // 1
    {
        0x1, 0xCA, 0x0, 0x0, 0x0, 0x0, 0x0, 0x6D}, // 2
    {
        0x1, 0xCB, 0x0, 0x0, 0x0, 0x0, 0x0, 0x5A},
    {0x1, 0xCC, 0x0, 0x0, 0x0, 0x0, 0x0, 0xDF}};

// фильтр
int val[3];
int val_filter;
byte index;
String string = "";



unsigned long previousMillis = 0;
int interval = 10;       // Интервал обновления (мс)
unsigned long directionChangeTime = 3000; // Время до смены направления (мс)
unsigned long lastDirectionChange = 0;
unsigned long enemyTimer = 0;
unsigned long additionalTimer = 0;
unsigned long cometTimer1 = 0;
unsigned long dragonTimer;
int direction = 1;                 // 1 - вперед, -1 - назад
int headPosition = 0;    
// Цвет кометы (золотой)
uint32_t cometColor = strip1.Color(255, 215, 0); // RGB для золотого цвета
uint32_t backgroundColor = strip1.Color(0, 0, 0); // Черный фон
bool enemyFlag;

// Параметры кометы
int cometLength = 5;        // Длина кометы в диодах
int cometPosition = -cometLength; // Начальная позиция кометы
int totalLEDs = 252; // Общее количество светодиодов

bool clickFlag1;
bool clickFlag2;
bool clickFlag3;
bool clickFlag4;
bool clickFlag11;
bool clickFlag22;
bool clickFlag31;
bool clickFlag41;
bool snitchFlag=1;
bool stepsFlag;
bool centralTowerGameFlag;
bool fireFlag;

unsigned long code1Timer;
unsigned long code2Timer;
unsigned long code3Timer;
unsigned long code4Timer;
bool Scroll1On;
bool Scroll2On;
bool Scroll3On;
bool Scroll4On;
bool Scroll11On;
bool Scroll21On;
bool Scroll31On;
bool Scroll41On;

bool isPotionEnd;
bool isDogEnd;
bool isOwlEnd;
bool isTrainEnd;

///////////////////////////////48 свободный
void setup()
{
  pinMode(firstCrystal, INPUT_PULLUP);
  pinMode(secondCrystal, INPUT_PULLUP);
  pinMode(thirdCrystal, INPUT_PULLUP);
  pinMode(fourCrystal, INPUT_PULLUP);
  pinMode(tumbFirstRoom, INPUT_PULLUP);

  pinMode(WindowSens, INPUT);

  pinMode(MansardDoor, OUTPUT);
  pinMode(PotionsRoomDoor, OUTPUT);
  pinMode(LibraryDoor, OUTPUT);
  pinMode(BankDoor, OUTPUT);
  pinMode(HightTowerDoor, OUTPUT);
  pinMode(MemoryRoomDoor, OUTPUT);

  pinMode(LibraryLight, OUTPUT);
  pinMode(PotionsStashDoor, OUTPUT);
  pinMode(BankStashDoor, OUTPUT);
  pinMode(MemoryRoomStashDoor, OUTPUT);
  pinMode(KnockSol, OUTPUT);
  pinMode(HallLight, OUTPUT);
  pinMode(UfHallLight, OUTPUT);

  pinMode(MansardLight, OUTPUT);
  pinMode(LastTowerTopLight, OUTPUT);
  pinMode(LastTowerBottomLight, OUTPUT);
  pinMode(BankRoomLight, OUTPUT);
  pinMode(BallRedLight, OUTPUT);
  pinMode(MemoryLight, OUTPUT);
  pinMode(TorchLight, OUTPUT);
  pinMode(HightTowerDoor2, OUTPUT);
  

  digitalWrite(MansardLight, LOW);
  digitalWrite(LastTowerTopLight, LOW);
  digitalWrite(LastTowerBottomLight, LOW);
  digitalWrite(BankRoomLight, LOW);
  ///--------------------
  digitalWrite(BallRedLight, LOW);
  ///////порты uart
  Serial.begin(9600); // raspberry
  Serial.setTimeout(10);
  Serial1.begin(9600); // front left
  Serial1.setTimeout(10);
  Serial2.begin(9600); // front right
  Serial2.setTimeout(10);
  Serial3.begin(9600); // rear right
  Serial3.setTimeout(10);
  mySerial.begin(9600); // rear left
  mySerial.setTimeout(10);


  strip1.begin();
  strip1.setBrightness(255);
  strip1.show();

  strip2.begin();
  strip2.setBrightness(255);
  strip2.show();

  //// инициализация лент
  FirstRoomStrip.begin();
  FirstRoomStrip.setBrightness(255);
  CandleStrip.begin();
  CandleStrip.setBrightness(255);
  CauldronStrip.begin();
  CauldronStrip.setBrightness(255);
  memory_Led.begin();
  memory_Led.setBrightness(255);
  final_Led.begin();
  final_Led.setBrightness(55);
  CauldronRoomStrip.begin();
  CauldronRoomStrip.setBrightness(255);
  for (int i = 0; i <= 50; i++)
  {
    FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
    CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
    CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
    CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
    memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
  }
  FirstRoomStrip.show();
  CandleStrip.show();
  CauldronStrip.show();
  CauldronRoomStrip.show();
  memory_Led.show();
  final_Led.show();
  ////

  /// инициализация входов на библе гувера для цифровых входов
  startDoor.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  startDoor.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  startDoor.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  startDoor.setType(HIGH_PULL);
  startDoor.setDirection(NORM_OPEN);
  ////-------измени setDebounce если хочешь сделать удержание дольше подтяжка HIGH_PULL можно изменить на LOW_PULL
  helpButton.setDebounce(1000);    // настройка антидребезга (по умолчанию 80 мс)
  helpButton.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  helpButton.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  helpButton.setType(HIGH_PULL);
  helpButton.setDirection(NORM_OPEN);
  //------
  galetSwitches.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  galetSwitches.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  galetSwitches.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  galetSwitches.setType(HIGH_PULL);
  galetSwitches.setDirection(NORM_OPEN);
  ///////////------


  //-------------
  sealSpace.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  sealSpace.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  sealSpace.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  sealSpace.setType(HIGH_PULL);
  sealSpace.setDirection(NORM_OPEN);
  //------------------
  finalMove.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  finalMove.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  finalMove.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  finalMove.setType(HIGH_PULL);
  finalMove.setDirection(NORM_OPEN);
  ////----------
  crimeDoor.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  crimeDoor.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  crimeDoor.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  crimeDoor.setType(HIGH_PULL);
  crimeDoor.setDirection(NORM_OPEN);

  clock1Button.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  clock1Button.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  clock1Button.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  clock1Button.setType(HIGH_PULL);
  clock1Button.setDirection(NORM_OPEN);

  clock2Button.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  clock2Button.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  clock2Button.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  clock2Button.setType(HIGH_PULL);
  clock2Button.setDirection(NORM_OPEN);

  fireButton.setDebounce(50);      // настройка антидребезга (по умолчанию 80 мс)
  fireButton.setTimeout(300);      // настройка таймаута на удержание (по умолчанию 500 мс)
  fireButton.setClickTimeout(600); // настройка таймаута между кликами (по умолчанию 300 мс)
  fireButton.setType(HIGH_PULL);
  fireButton.setDirection(NORM_OPEN);
  ////----------
  int Voltage = analogRead(voltagePin);
  // Serial.println(Voltage);
  float volt = 0.0048 * Voltage * 3;

  pinMode(pinA, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinC, OUTPUT);
  pinMode(board1, INPUT);
  pinMode(board2, INPUT);
  pinMode(board3, INPUT);
  pinMode(board4, INPUT);

  boyServo.attach(49);
  boyServo.write(0);
  OpenLock(BankStashDoor);
}
void loop()
{
  // int Voltage = analogRead(voltagePin);
  // float volt =0.0048*Voltage*3;
  // Serial.println(volt);
  // основной цикл программы все уровни на всех башня должны здесь присутствовать
  switch (level)
  {
  case 0:
    // Serial.println(1);
    PowerOn();
    break;
  case 1:
    StartDoor();
    break;
  case 2:
    ClockGame();
    break;
  case 3:
    Clock2Game();
    break;
  case 4:
    GaletGame();
    //
    break;
  case 5:
    FourGame();
    break;
  case 6:
    Flags();
    break;
  case 7:
    //Oven();
    MapGame();
    break;
  case 8:
    //MapGame();
    //CatFish();
    break;
  case 9:
    //Bottles();
    break;
  case 10:

    break;
  case 11:
    Basket();
    break;
  case 12:
    ScoreTable();
    break;
  case 13:
    Incubator();
    break;
  case 14:
    EggAndOwl();
    break;
  case 15:
    Library();
    break;
  case 16:
  //LibraryGame();
    OpenBank();
    break;
  case 17:
    //CentralTowerGame();
    Scrolls();
    break;
  case 18:
    //Seal();
    TrollGame();
    break;
  case 19:
  CentralTowerGameDown();
    //SealSpace();
    break;
  case 20:
    SealSpace();
    break;
  case 21:
    MemoryRoom();
    break;
  case 22:
    FinalMove();
    break;
  case 23:
    MemoryRoomEnd();
    break;
  case 25:
    RestOn();
    break;
  case 30:
    Demonstration();
    break;
  }
  DoorDefender();
  //VoltageDisplay();
}
// метод открывания тайников и дверей каждая после своего уровня и до конца игры
void DoorDefender()
{
  // if (level >= 4 && level <= 21 ) {
  //if (millis() - doorDef >= 3000)
  //{
  //  if (doorFlags)
  //  {
  //    if (level >= 4 && level <= 23)
  //      //digitalWrite(MansardDoor, HIGH);
  //    if (level >= 9 && level <= 23)
  //      digitalWrite(PotionsRoomDoor, HIGH);
  //    if (level >= 16 && level <= 23)
  //      digitalWrite(LibraryDoor, HIGH);
  //    if (level >= 17 && level <= 23)
  //      digitalWrite(BankDoor, HIGH);
  //    if (level >= 19 && level <= 23)
  //      digitalWrite(HightTowerDoor, HIGH);
  //    if (level >= 20 && level <= 23)
  //      digitalWrite(MemoryRoomDoor, HIGH);
  //    if (level >= 18 && level <= 23)
  //      digitalWrite(BankStashDoor, HIGH);
  //    if (level >= 10 && level <= 23)
  //      digitalWrite(PotionsStashDoor, HIGH);
  //    if (level >= 5 && level <= 23)
  //      //digitalWrite(MansardStashDoor, HIGH);
  //    if (level >= 21 && level <= 23)
  //      digitalWrite(MemoryRoomStashDoor, HIGH);
//
  //    doorTimer = millis();
  //    doorFlags = 0;
  //  }
  //  if (millis() - doorTimer >= 50)
  //  {
  //    if (!doorFlags)
  //    {
  //      if (level >= 4 && level <= 23)
  //        //digitalWrite(MansardDoor, LOW);
  //      if (level >= 9 && level <= 23)
  //        digitalWrite(PotionsRoomDoor, LOW);
  //      if (level >= 16 && level <= 23)
  //        digitalWrite(LibraryDoor, LOW);
  //      if (level >= 17 && level <= 23)
  //        digitalWrite(BankDoor, LOW);
  //      if (level >= 19 && level <= 23)
  //        digitalWrite(HightTowerDoor, LOW);
  //      if (level >= 20 && level <= 23)
  //        digitalWrite(MemoryRoomDoor, LOW);
  //      if (level >= 18 && level <= 23)
  //        digitalWrite(BankStashDoor, LOW);
  //      if (level >= 10 && level <= 23)
  //        digitalWrite(PotionsStashDoor, LOW);
  //      if (level >= 5 && level <= 23)
  //        //digitalWrite(MansardStashDoor, LOW);
  //      if (level >= 21 && level <= 23)
  //        digitalWrite(MemoryRoomStashDoor, LOW);
  //      doorDef = millis();
  //      doorFlags = 1;
  //    }
  //  }
  //}
}
// метод при включении
void PowerOn()
{
  // опрашиваем дверь пещеры троллей без нее не запустим
  static bool requestFlag = 0;
  if (!requestFlag)
  {
    delay(2000);
    Serial2.println("door_request");
    requestFlag = 1;
  }
  if (Serial.available())
  { // есть что на вход?
    String buff = Serial.readString();
    // Serial.println(buff);
    if (buff == "start")
    {
      ////////рассылка всем башня
      //if (_trollDoor && !digitalRead(startDoorPin))
      //{
        Serial.println("modalend");
        delay(100);
        mySerial.println("start");
        Serial1.println("start");
        Serial2.println("start");
        Serial3.println("start");
        mySerial.println("start");
        delay(1000);
        mySerial.println("start");
        Serial.println("startgo");
        requestFlag = 0;
        dragonTimer = millis();
        level++;
      //}
      //else
        //Serial.println("modal");
    }

    // Unlocks(buff);
    if (buff == "restart")
    {
      requestFlag = 0;
      Restart();
      level = 25;
    }

    if (buff == "demoOn")
    {
      Serial1.println("demo_on");
      Serial2.println("demo_on");
      Serial3.println("demo_on");
      mySerial.println("demo_on");
      delay(1000);
      mySerial.println("demo_on");
      requestFlag = 0;
      level = 30;
    }
  }
  if (Serial2.available())
  { // есть что на вход?
    String buff = Serial2.readString();
    if (buff == "close_mine\r\n")
    {
      _trollDoor = 1;
    }
    if (buff == "open_mine\r\n")
    {
      _trollDoor = 0;
    }
  }
}

// стартовая дверь на замке с ключом
void StartDoor()
{
  static bool dragonFlag;
  startDoor.tick();
  helpButton.tick();
  if (startDoor.isRelease())
  {
    Serial.println("open_door");
    boyServo.write(130);
    level++;
  }

  if (helpButton.isPress())
  {
    if(flagSound){
      Serial.println("dragon_crystal");
    }
  }

  if(miilis()-dragonTimer>=120000){
    Serial.println("dragon_crystal_repeat");
    dragonTimer = millis();
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
     if (buff == "soundon")
    {
      flagSound = 0;
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "help")
      Serial.println("help_2");
    else
      Unlocks(buff);
  }
}
// тумблер в первой комнате реагирует на изменение состояния
void ClockGame()
{
  digitalWrite(HallLight, HIGH);
  //clock1Button.tick();
  if (!digitalReadExpander(3,board1))
  {
    Serial.println("clock1");
    digitalWrite(UfHallLight, HIGH);
    digitalWrite(HallLight, LOW);
    level++;
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rrb1lck")
    {
      for (int j = 0; j <= 255; j++)
      {
        for (int i = 0; i <= 7; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(253, 180, 50));
        }
        FirstRoomStrip.setBrightness(j);
        FirstRoomStrip.show();
        delay(2);
      }
      digitalWrite(MansardLight, HIGH);
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "help")
      Serial.println("help_2");
    else
      Unlocks(buff);
  }
  HelpButton("help_2");
}

/// галетники в первой комнате
void Clock2Game()
{
  //clock2Button.tick();
  if (!digitalReadExpander(2,board1))
  {
    Serial.println("clock2");
    //OpenLock(MansardDoor);
    stepsTimer = millis();
    level++;
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "m1lck")
    {
      OpenLock(MansardDoor);
      for (int i = 0; i <= 255; i++)
      {
        for (int i = 0; i <= 7; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(139, 0, 255));
        }
        FirstRoomStrip.setBrightness(i);
        FirstRoomStrip.show();
        delay(2);
      }
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_3");
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_3");
}

void GaletGame(){
  static bool galet1;
  static bool galet2;
  static bool galet3;
  static bool galet4;
  static bool galet5;
  if(millis()-stepsTimer>=10000){
    if(!stepsFlag){
    Serial.println("after_steps");
    stepsFlag = 1;
    }
  }
  //доработать игру на галетники на башнях
  galetSwitches.tick();
  if(galetSwitches.isPress()){
    galet5 = 1;
  }
  if(galetSwitches.isRelease()){
    galet5 = 0;
  }

  if (Serial1.available())
  {
    String buf1 = Serial1.readString();
    if (buf1 == "galet_on\r\n")
    {
      galet1 = 1;
    }
    if (buf1 == "galet_off\r\n")
    {
      galet1 = 0;
    }
  }

  if (Serial2.available())
  {
    String buf2 = Serial2.readString();
    if (buf2 == "galet_on\r\n")
    {
      galet2 = 1;
    }
    if (buf2 == "galet_off\r\n")
    {
      galet2 = 0;
    }
  }

  if (Serial3.available())
  {
    String buf4 = Serial3.readString();
    if (buf4 == "galet_on\r\n")
    {
      galet3 = 1;
    }
    if (buf4 == "galet_off\r\n")
    {
      galet3 = 0;
    }
  }

  if (mySerial.available())
  {
    String buf4 = mySerial.readString();
    if (buf4 == "galet_on\r\n")
    {
      galet4 = 1;
    }
    if (buf4 == "galet_off\r\n")
    {
      galet4 = 0;
    }
  }

  if(galet1 && galet2 && galet3 && galet4 && galet5){
    delay(200);
    OpenLock(MansardDoor);
    Serial.println("galet_on");
    galet1 = 0;
    galet2 = 0;
    galet3 = 0;
    galet4 = 0;
    galet5 = 0;
    level++;
  }



  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "student_hide")
    {
      digitalWrite(UfHallLight, LOW);
      digitalWrite(HallLight, HIGH);
      digitalWrite(MansardLight, HIGH);
      boyServo.write(0);
    }
  }

}

void FourGame(){
  static bool wolfFlag;
  static bool safeFlag;
  static bool suitcaseFlag;
  if(suitcaseFlag && safeFlag && wolfFlag){
    suitcaseFlag = 0;
    safeFlag = 0;
    wolfFlag = 0;
    level++;
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "suitcase_end")
    {
      suitcaseFlag = 1;
    }
    if (buff == "safe_end")
    {
      safeFlag = 1;
    }
    if (buff == "wolf_end")
    {
      wolfFlag = 1;
    }
  }
}

/// обработка флагов чисто на портах
void Flags()
{
  // digitalWrite(MansardLight, LOW);
  if (Serial1.available())
  {
    String buf1 = Serial1.readString();
    if (buf1 == "flag1_on\r\n")
    {
      FirstFlag = 1;
      Serial.println("flag1_on");
    }
    if (buf1 == "flag1_off\r\n")
    {
      FirstFlag = 0;
      Serial.println("flag1_off");
    }
  }

  if (Serial2.available())
  {
    String buf2 = Serial2.readString();
    if (buf2 == "flag2_on\r\n")
    {
      SecondFlag = 1;
      Serial.println("flag2_on");
    }
    if (buf2 == "flag2_off\r\n")
    {
      SecondFlag = 0;
      Serial.println("flag2_off");
    }
  }

  if (Serial3.available())
  {
    String buf4 = Serial3.readString();
    if (buf4 == "flag3_on\r\n")
    {
      ThirdFlag = 1;
      Serial.println("flag3_on");
    }
    if (buf4 == "flag3_off\r\n")
    {
      ThirdFlag = 0;
      Serial.println("flag3_off");
    }
  }

  if (mySerial.available())
  {
    String buf4 = mySerial.readString();
    if (buf4 == "flag4_on\r\n")
    {
      FourFlag = 1;
      Serial.println("flag4_on");
    }
    if (buf4 == "flag4_off\r\n")
    {
      FourFlag = 0;
      Serial.println("flag4_off");
    }
  }

  if (FirstFlag && SecondFlag && ThirdFlag && FourFlag)
  {
    Serial.println("flagsendmr");
    level++;
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "m2lck")
    {
      //OpenLock(MansardStashDoor);
      // иногда приходится отправлять несколько раз иногда с первого раза не читает обязательно задержка в 1 с не знаю с чем связано
      Serial2.println("m2lck");
      delay(1000);
      Serial2.println("m2lck");
      delay(1000);
      mySerial.println("bug");
      delay(1000);
      mySerial.println("bug");
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_4");
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_4");
}


void MapGame(){
  static String game = "";
  static bool activePotionRoom;

  digitalWrite(pinA, 0);
  digitalWrite(pinB, 0);
  digitalWrite(pinC, 0);
  bool reading = !digitalRead(21);
  if(game == "fish" && reading){
    Serial.println("door_witch");
    OpenLock(PotionsRoomDoor);
    activePotionRoom = 1;
    ////дописать свет
    for (int j = 0; j <= 255; j++)
    {
      for (int i = 0; i <= 12; i++)
      {
        CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(255, 197, 143));
      }
      CauldronRoomStrip.setBrightness(j);
      CauldronRoomStrip.show();
      delay(2);
    }
  }

  if(activePotionRoom){
    Bottles();
  }
  if(isPotionEnd && isDogEnd && isOwlEnd && isTrainEnd){
    level++;
    activePotionRoom = 0;
    isPotionEnd = 0;
    isDogEnd = 0;
    isOwlEnd = 0;
    isTrainEnd = 0;
    game = "";
  }

  if (Serial3.available())
  {
    String buff = Serial3.readString();
    if(buff == "owl_success"){
      Serial.println("owl_success");
      isOwlEnd = 1;
    }
    if(buff == "door_owl"){
      Serial.println("door_owl");
    }
    if(buff == "owl_flew"){
      Serial.println("owl_flew");
    }
  }

  if (mySerial.available())
  {
    String buff = Serial3.readString();
    if(buff == "dog_lock"){
      Serial.println("dog_lock");
      isDogEnd = 1;
    }
    if(buff == "door_dog"){
      Serial.println("door_dog");
    }
    if(buff == "dog_sleep"){
      Serial.println("dog_sleep");
    }
    if(buff == "dog_growl"){
      Serial.println("dog_growl");
    }
    if(buff == "story_20_a"){
      Serial.println("story_20_a");
    }
    if(buff == "story_20_b"){
      Serial.println("story_20_b");
    }
    if(buff == "story_22_c"){
      Serial.println("story_22_c");
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if(buff = "key"){
      game = "key";
      mySerial.print("key\n");
      Serial3.print("key\n");
    }
    if(buff = "train_end"){
      isTrainEnd = 1;
    }
    if(buff = "fish"){
      game = "fish";
      mySerial.print("fish\n");
      Serial3.print("fish\n");
    }
    if(buff = "owl"){
      game = "owl";
      mySerial.print("owl\n");
      Serial3.print("owl\n");
    }

    if(buff = "train"){
      game = "";
      mySerial.print("train\n");
      Serial3.print("train\n");
    }

    if(buff = "out"){
      game = "";
      mySerial.print("out\n");
      Serial3.print("out\n");
    }
  }
}

void TrollGame(){
  Serial2.println("start_troll");
  delay(1000);
  Serial2.println("start_troll");
}



////функция с печкой
void Oven()
{
  if (Serial1.available())
  {
    String buff = Serial1.readString();
    if (buff == "fl9nmr\r\n")
    {
      Serial.println("syber_shield");
      level++;
    }

    if (buff == "fl5nmr\r\n")
    {
      Serial.println("sword_win");
    }
    if (buff == "fl6nmr\r\n")
    {
      Serial.println("syber_win");
    }
    if (buff == "fl12nmr\r\n")
    {
      Serial.println("fl12nmr");
    }

    if (buff == "fl15nmr\r\n")
    {
      Serial.println("sword_shield");
      Serial2.println("fr1lck");
      Serial3.println("fr1lck");
      mySerial.println("fr1lck");
      flagStory = 1;
    }
    if (buff == "fl015nmr\r\n")
    {
      Serial.println("sword_shield_off");
    }

    if (buff == "fl1nmr\r\n")
    {
      Serial.println("horseshoe_in");
    }
    if (buff == "fl10nmr\r\n")
    {
      Serial.println("horseshoe_off");
    }

    if (buff == "fl3nmr\r\n")
    {
      Serial.println("hummer_on");
    }
    if (buff == "fl4nmr\r\n")
    {
      Serial.println("hummer_off");
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "fl11lck")
    {
      Serial1.println("fl11lck");
      Serial2.println("fr1lck");
      Serial3.println("fr1lck");
      mySerial.println("fr1lck");
      flagStory = 1;
    }
    else if (buff == "fr1lck")
    {
      Serial1.println("fr1lck");
      Serial2.println("fr1lck");
      Serial3.println("fr1lck");
      mySerial.println("fr1lck");
      flagStory = 1;
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
    {
      if (!flagStory)
      {
        Serial.println("help_7");
      }
      else
        Serial.println("help_8");
    }
    else
      Unlocks(buff);
  }
  if (!flagStory)
  {
    HelpButton("help_7");
  }
  else
    HelpButton("help_8");
}

/// подставка под котел

////игра с бутылками
void Bottles()
{
  //boyServo.detach();
  switch (Bottle)
  {
  case 0:
    FirstBottle();
    break;
  case 1:
    SecondBottle();
    break;
  case 2:
    ThirdBottle();
    break;
  case 3:
    FourBottle();
    break;
  }
}

///////первая бутылка
void FirstBottle()
{
  if (myRFID.search(addr))
  {
    Bottle1Timer = millis();
    byte result = 1;
    for (int i = 0; i < 8; i++)
    {
      result &= addr[i] == validHex[0][i];
    }
    if (result)
    {
      if (FirstBottleTrue)
      {
        Serial.println("first_bottle");
         CauldronTrueFire();
        FirstBottleTrue = 0;
      }
      if (FirstBottleTrue == 0)
      {
        for (int i = 0; i <= 12; i++)
        {
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 250, 30));
        }
        CauldronRoomStrip.show();
        CauldronFire();
      }
    }
    else
    {
      if (FirstBottleFalse)
      {
        Serial.println("mistake_bottle");
        FirstBottleFalse = 0;
      }
       CauldronMistakeFire();
    }
    myRFID.reset_search();
  }
  else
  {
    if (millis() - Bottle1Timer >= 100)
    {
      FirstBottleFalse = 1;
      if (FirstBottleTrue == 0)
        Bottle++;
      for (int i = 0; i <= 12; i++)
      {
        CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(30, 0, 250));
      }
      CauldronRoomStrip.show();
      CauldronFire();
    }
  }
}
///////вторая бутылка
void SecondBottle()
{
  if (myRFID.search(addr))
  {
    Bottle2Timer = millis();
    byte result = 1;
    for (int i = 0; i < 8; i++)
    {
      result &= addr[i] == validHex[1][i];
    }
    if (result)
    {
      if (SecondBottleTrue)
      {
        Serial.println("second_bottle");
         CauldronTrueFire();
        SecondBottleTrue = 0;
      }
      if (SecondBottleTrue == 0)
      {
        for (int i = 0; i <= 12; i++)
        {
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(150, 250, 0));
        }
        CauldronRoomStrip.show();
         CauldronFire();
      }
    }
    else
    {
      if (SecondBottleFalse)
      {
        Serial.println("mistake_bottle");
        SecondBottleFalse = 0;
      }
       CauldronMistakeFire();
    }
    myRFID.reset_search();
  }
  else
  {
    if (millis() - Bottle2Timer >= 100)
    {
      if (SecondBottleFalse == 0)
      {
        SecondBottleTrue = 1;
        SecondBottleFalse = 1;
        FirstBottleFalse = 1;
        FirstBottleTrue = 1;
        ThirdBottleFalse = 1;
        ThirdBottleTrue = 1;
        FourBottleFalse = 1;
        FourBottleTrue = 1;
        Bottle = 0;
      }
      if (SecondBottleTrue == 0)
        Bottle++;
      for (int i = 0; i <= 12; i++)
      {
        CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 250, 30));
      }
      CauldronRoomStrip.show();
       CauldronFire();
    }
  }
}
//////третья бутылка
void ThirdBottle()
{

  if (myRFID.search(addr))
  {
    Bottle3Timer = millis();
    byte result = 1;
    for (int i = 0; i < 8; i++)
    {
      result &= addr[i] == validHex[2][i];
    }
    if (result)
    {
      if (ThirdBottleTrue)
      {
        Serial.println("third_bottle");
         CauldronTrueFire();
        ThirdBottleTrue = 0;
      }
      if (ThirdBottleTrue == 0)
      {
        for (int i = 0; i <= 12; i++)
        {
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(250, 250, 250));
        }
        CauldronRoomStrip.show();
         CauldronFire();
      }
    }
    else
    {
      if (ThirdBottleFalse)
      {
        Serial.println("mistake_bottle");
        ThirdBottleFalse = 0;
      }
       CauldronMistakeFire();
    }
    myRFID.reset_search();
  }
  else
  {
    if (millis() - Bottle3Timer >= 100)
    {
      if (ThirdBottleFalse == 0)
      {
        SecondBottleTrue = 1;
        SecondBottleFalse = 1;
        FirstBottleFalse = 1;
        FirstBottleTrue = 1;
        ThirdBottleFalse = 1;
        ThirdBottleTrue = 1;
        FourBottleFalse = 1;
        FourBottleTrue = 1;
        Bottle = 0;
      }
      if (ThirdBottleTrue == 0)
        Bottle++;
      for (int i = 0; i <= 12; i++)
      {
        CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(150, 250, 0));
      }
      CauldronRoomStrip.show();
       CauldronFire();
    }
  }
}
/////четвертая бутылка
void FourBottle()
{

  if (myRFID.search(addr))
  {
    Bottle4Timer = millis();
    byte result = 1;
    for (int i = 0; i < 8; i++)
    {
      result &= addr[i] == validHex[3][i];
    }
    if (result)
    {
      if (FourBottleTrue)
      {
        Serial.println("four_bottle");
        rainbow();
        //OpenLock(PotionsStashDoor);
        Serial2.println("bug3");
        delay(100);
        Serial2.println("bug3");
        CauldronStrip.setPixelColor(0, CauldronStrip.Color(139, 0, 255));
        CauldronStrip.show();
        for (int i = 255; i >= 50; i--)
        {
          CauldronRoomStrip.setBrightness(i);
          //CauldronStrip.setBrightness(i);
          //CauldronStrip.show();
          CauldronRoomStrip.show();
          delay(2);
        }
        isPotionEnd++;
        //level++;
      }
    }
    else
    {
      if (FourBottleFalse)
      {
        Serial.println("mistake_bottle");
        FourBottleFalse = 0;
      }
       CauldronMistakeFire();
    }
    myRFID.reset_search();
  }
  else
  {
    if (millis() - Bottle4Timer >= 100)
    {
      if (FourBottleFalse == 0)
      {
        SecondBottleTrue = 1;
        SecondBottleFalse = 1;
        FirstBottleFalse = 1;
        FirstBottleTrue = 1;
        ThirdBottleFalse = 1;
        ThirdBottleTrue = 1;
        FourBottleFalse = 1;
        FourBottleTrue = 1;
        Bottle = 0;
      }
      for (int i = 0; i <= 12; i++)
      {
        CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(250, 250, 250));
      }
      CauldronRoomStrip.show();
     CauldronFire();
    }
  }
}
///////////////площадка под метлу
void Broom()
{
  if (Serial2.available())
  {
    String buf = Serial2.readString();
    ////вставили метлу
    if (buf == "fr2nmr\r\n")
    {
      Serial.println("broom_on");
      level++;
    }
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "help")
      Serial.println("help_11");
    else if (buff == "fr3lck")
    {
      Serial2.println("fr3lck");
      delay(1000);
      Serial2.println("fr3lck");
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }

    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_11");
}
////играем в баскет и передаем счет на башню сов
void Basket()
{
  BasketEffect();
  if (Serial2.available())
  {
    String buf = Serial2.readString();
     Serial.println(buf);
    if (buf == "fr71nmr\r\n")
    {
      BotScore = "1";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_1_bot");
    }
    if (buf == "in\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      additionalTimer = millis();
    }
    if (buf == "out\r\n")
    {
      snitchFlag = 1;
      strip1.clear();
      strip2.clear();
      strip1.show();
      strip2.show();
    }
    if (buf == "fr72nmr\r\n")
    {
      BotScore = "2";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_2_bot");
    }
    if (buf == "fr73nmr\r\n")
    {
      BotScore = "3";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_3_bot");
    }
    if (buf == "fr74nmr\r\n")
    {
      BotScore = "4";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_4_bot");
    }
    if (buf == "fr75nmr\r\n")
    {
      BotScore = "5";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_5_bot");
    }
    if (buf == "fr76nmr\r\n")
    {
      BotScore = "6";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_6_bot");
    }
    if (buf == "fr77nmr\r\n")
    {
      BotScore = "7";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_7_bot");
    }
    if (buf == "fr78nmr\r\n")
    {
      BotScore = "8";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_8_bot");
    }
    if (buf == "fr79nmr\r\n")
    {
      BotScore = "9";
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_9_bot");
    }
    if (buf == "fr8nmr\r\n")
    {
      Serial.println("win_bot");
    }
    if (buf == "fr61nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_1_player");
    }
    if (buf == "fr62nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_2_player");
    }
    if (buf == "fr63nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_3_player");
    }
    if (buf == "fr64nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_4_player");
    }
    if (buf == "fr65nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_5_player");
    }
    if (buf == "fr66nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_6_player");
    }
    if (buf == "fr67nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_7_player");
    }
    if (buf == "fr68nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_8_player");
    }
    if (buf == "fr69nmr\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("goal_9_player");
    }

    if (buf == "start_snitch\r\n")
    {
      snitchFlag = 0;
      enemyTimer = millis();
      enemyFlag = 0;
      Serial.println("start_snitch");
    }

    if (buf == "fr9nmr\r\n")
    {
      Serial.println(BotScore);
      Serial.println("win_player");
      level++;
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "fr91rmn")
    {
      Serial2.println("fr91rmn");
      delay(1000);
      Serial2.println("fr91rmn");
      delay(1000);
      Serial3.println("7");
      delay(1000);
      Serial3.println("7");
      delay(1000);
      Serial3.println("fr9nmr");
      delay(1000);
      Serial3.println("fr9nmr");
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_12");
    else
      Unlocks(buff);
  }
  HelpButton("help_12");
}
// функция с крутилками
void ScoreTable()
{
  if (Serial3.available())
  {
    char buf = Serial3.read();
    if (buf == 's')
    {
      Serial.println("true_code");
      level++;
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rr2lck")
    {
      Serial3.println("7");
      delay(1000);
      Serial3.println("7");
      delay(1000);
      Serial3.println("rr2lck");
      delay(1000);
      Serial3.println("rr2lck");
      level++;
    }
    // Unlocks(buff);
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("score_help");
    else
      Unlocks(buff);
  }
  HelpButton("score_help");
}
/////функция игры в инкубаторе
void Incubator()
{
  if (Serial3.available())
  {
    char buf = Serial3.read();
    // Serial.println(buf);
    if (buf == 'w')
    {
      Serial.println("true_inc_combo4");
      mySerial.print("bugs");
      delay(1000);
      mySerial.println("bugs");
      delay(1000);
      mySerial.println("bugs");

      level++;
    }
    if (buf == 'z')
    {
      Serial.println("true_inc_combo1");
    }
    if (buf == 'x')
    {
      Serial.println("true_inc_combo2");
    }
    if (buf == 'c')
    {
      Serial.println("true_inc_combo3");
      mySerial.println("bugs");
      delay(100);
      mySerial.println("bugs");
    }
    if (buf == 'l')
    {
      Serial.println("mistake_inc_combo");
    }
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rl6lck")
    {
      Serial3.println("rl6lck");
      delay(1000);
      Serial3.println("rl6lck");
      delay(1000);
      mySerial.print("bugs");
      delay(1000);
      mySerial.println("bugs");
      delay(1000);
      mySerial.println("bugs");
      Serial.println("bugs");
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_14");
    else
      Unlocks(buff);
  }
  HelpButton("help_14");
}
////башня сов
void EggAndOwl()
{
  // Serial.println(OwlScore);
  if (OwlScore == 4)
  {
    Serial.println("end_owl");
    level++;
  }
  if (mySerial.available())
  {
    String buf = mySerial.readString();
    if (buf == "rr5nmr\r\n")
    {
      OwlScore++;
      Serial.println("first_owl");
    }
    if (buf == "rr6nmr\r\n")
    {
      OwlScore++;
      Serial.println("second_owl");
    }
    if (buf == "rr7nmr\r\n")
    {
      OwlScore++;
      Serial.println("third_owl");
    }
    if (buf == "rr8nmr\r\n")
    {
      OwlScore++;
      Serial.println("four_owl");
    }
    if (buf == "rr3nmr\r\n")
    {
      Serial.println("egg_on");
      flagStory = 0;
    }
    if (buf == "rr4nmr\r\n")
    {
      flagStory = 1;
      Serial.println("egg_off");
    }
    if (OwlScore == 4)
    {
      Serial.println("end_owl");
      level++;
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rrt1rm")
    {
      mySerial.println(buff);
      level++;
    }
    else if (buff == "rr3rmn")
    {
      mySerial.println(buff);
      flagStory = 0;
    }
    else if (buff == "rr4rmn")
    {
      mySerial.println(buff);
      flagStory = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
    {
      if (flagStory)
      {
        Serial.println("help_15");
      }
      else
        Serial.println("help_16");
    }
    else
      Unlocks(buff);
  }
  if (flagStory)
  {
    HelpButton("help_15");
  }
  else
    HelpButton("help_16");
}
//////функция со стуком в библиотеке
void Library()
{
  if (millis() - KnockInterval >= 3000)
  {
    if (millis() - KnockIntervalLow >= 100)
    {
      KnockIntervalLow = millis();
      KnockState = !KnockState;
      digitalWrite(KnockSol, KnockState);
      NumKnock++;
    }
    if (NumKnock == 4)
    {
      KnockInterval = millis();
      NumKnock = 0;
    }
  }
  if (++index > 2)
    index = 0;
  val[index] = analogRead(KnockSens);
  val_filter = middle_of_3(val[0], val[1], val[2]);
  // Serial.println(analogRead(KnockSens));
  if (KnockState != 1)
  {
    if (analogRead(KnockSens) <= threshold)
    {
      Serial.println("punch");
      digitalWrite(KnockSol, LOW);
      OpenLock(LibraryDoor);
      digitalWrite(LibraryLight, HIGH);
      level++;
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rrt3lck")
    {
      OpenLock(LibraryDoor);
      digitalWrite(KnockSol, LOW);
      digitalWrite(LibraryLight, HIGH);
      
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_17");
    else
      Unlocks(buff);
  }
  HelpButton("help_17");
}

void LibraryGame(){
if (!digitalReadExpander(5,board3))
  {
    Serial.println("open_laby");
    libraryOpenTimer = millis();
    level++;
  }
}

void CentralTowerGame(){
  static int state = 0;
  //FireCup();
  fireButton.tick();
  if(millis()-libraryOpenTimer>=10000){
    if(!centralTowerGameFlag){
      OpenLock(HightTowerDoor2);
      digitalWrite(LastTowerTopLight, HIGH);
      centralTowerGameFlag = 1;
    }
  }
  switch(state){
    case 0:
    if(fireButton.isPress()){
      state++;
      Serial.println("fire");
    }
    break;
    case 1:
    if (!digitalReadExpander(2,board4))
    {
      Serial2.println("opent_basket");
      fireFlag = 1;
      //level++;
    }
    break;
  }

  if(fireFlag){
    FireCup();
  }

}

void CentralTowerGameDown(){
  static int state = 0;
  switch (state){
    case 0:
    if (!digitalReadExpander(0,board4))
    {
      state++;
      Serial.println("swipe1");
    }
    break;
    case 1:
    if (!digitalReadExpander(1,board4))
    {
      Serial.println("swipe1");
      state++;
    }
    break;

    case 2:
    if (!digitalReadExpander(1,board4))
    {
      state++;
    }
    break;
    case 3:
    if (!digitalReadExpander(0,board4))
    {
      Serial.println("swipe2");
      state++;
    }
    break;

    case 4:
    if (!digitalReadExpander(0,board4))
    {
      state++;
    }
    break;
    case 5:
    if (!digitalReadExpander(1,board4))
    {
      Serial.println("swipe3");
      state++;
    }
    break;

    case 6:
    if (!digitalReadExpander(1,board4))
    {
      state++;
    }
    break;
    case 7:
    if (!digitalReadExpander(0,board4))
    {
      Serial.println("swipe4");
      state++;
    }
    break;

    case 8:
    if (!digitalReadExpander(0,board4))
    {
      state++;
    }
    break;
    case 9:
    if (!digitalReadExpander(1,board4))
    {
      Serial.println("swipe5");
      state++;
    }
    break;
    case 10:
    if (!digitalReadExpander(1,board4))
    {
      level++;
    }
    break;
  }
}

/////нужно подуть в окно
void OpenBank()
{
  Fire();
  if (digitalRead(WindowSens))
  {
    CandleStrip.setPixelColor(0, CandleStrip.Color(0, 0, 0));
    CandleStrip.show();
    Serial.println("miror");
    digitalWrite(BankRoomLight, HIGH);
    OpenLock(BankDoor);
    level++;
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rlt2lck")
    {
      CandleStrip.setPixelColor(0, CandleStrip.Color(0, 0, 0));
      CandleStrip.show();
      OpenLock(BankDoor);
      for (int i = 0; i <= 255; i++)
      {
        analogWrite(BankRoomLight, i);
        delay(2);
      }
      // digitalWrite(BankRoomLight, HIGH);
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_18");
    else
      Unlocks(buff);
  }
  HelpButton("help_18");
}
////уровень со свитками хитрая логика осторожнее 3-1-5-2-4
void Scrolls()
{

  switch (scrollNumber)
  {
  case 0:
    ScrollOne();
    break;
  case 1:
    ScrollTwo();
    break;
  case 2:
    ScrollThree();
    break;
  case 3:
    ScrollFour();
    break;
  case 4:
    if(millis-safeTimer>=4000){
      OpenLock(BankStashDoor);
      level++;
    }
    break;  
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "rlt3lck")
    {
      OpenLock(BankStashDoor);
      level++;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      //help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "help")
      Serial.println("help_19");
    else
      Unlocks(buff);
  }
  //HelpButton("help_19");
}

void ScrollOne()
{
  ///--------
  if(!digitalReadExpander(0, board3)){
    if(!Scroll1On){
      Serial.println("safe_tick1");
      Scroll1On = 1;
    }
    if(millis() - code1Timer >= 1500){
      if(!Scroll11On){
      scrollNumber++;
      Serial.println("first_scrol_true");
      Scroll11On = 1;
      }
    }
  }
  else{
    Scroll11On = 0;
    Scroll1On = 0;
    code1Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(1, board3)){
    if(!Scroll2On){
      Serial.println("safe_tick2");
      Scroll2On = 1;
    }
    if(millis() - code2Timer >= 1500){
      //scrollNumber++;
      if(!Scroll21On){
        Serial.println("scrol_false");
        Scroll21On=1;
      }
    }
  }
  else{
    Scroll2On = 0;
    Scroll21On = 0;
    code2Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(2, board3)){
    if(!Scroll3On){
      Serial.println("safe_tick3");
      Scroll3On = 1;
    }
    if(millis() - code3Timer >= 1500){
       if(!Scroll31On){
        Serial.println("scrol_false");
        Scroll31On=1;
      }
    }
  }
  else{
    Scroll3On = 0;
    Scroll31On = 0;
    code3Timer = millis();
  }
  ///--------
  if(!digitalReadExpander(3, board3)){
    if(!Scroll4On){
      Serial.println("safe_tick4");
      Scroll4On = 1;
    }
    if(millis() - code4Timer >= 1500){
      if(!Scroll41On){
        Serial.println("scrol_false");
        Scroll41On=1;
      }
    }
  }
  else{
    Scroll4On = 0;
    Scroll41On = 0;
    code4Timer = millis();
  }
}
void ScrollTwo()
{
  ///--------
  if(!digitalReadExpander(0, board3)){
    if(!Scroll1On){
      Serial.println("safe_tick");
      Scroll1On = 1;
    }
    if(millis() - code1Timer >= 1500){
      if(!Scroll11On){
        Scroll11On=1;
        scrollNumber = 0;
        Scroll11On = 0;
        Scroll1On = 0;
        code1Timer = millis();
        Serial.println("scrol_false");
      }
    }
  }
  else{
    Scroll11On = 0;
    Scroll1On = 0;
    code1Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(1, board3)){
    if(!Scroll2On){
      Serial.println("safe_tick");
      Scroll2On = 1;
    }
    if(millis() - code2Timer >= 1500){
      scrollNumber++;
      if(!Scroll21On){
        scrollNumber++;
        Serial.println("second_scrol_true");
        Scroll21On=1;
      }
    }
  }
  else{
    Scroll2On = 0;
    Scroll21On = 0;
    code2Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(2, board3)){
    if(!Scroll3On){
      Serial.println("safe_tick");
      Scroll3On = 1;
    }
    if(millis() - code3Timer >= 1500){
       if(!Scroll31On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll31On=1;
      }
    }
  }
  else{
    Scroll3On = 0;
    Scroll31On = 0;
    code3Timer = millis();
  }
  ///--------
  if(!digitalReadExpander(3, board3)){
    if(!Scroll4On){
      Serial.println("safe_tick");
      Scroll4On = 1;
    }
    if(millis() - code4Timer >= 1500){
      if(!Scroll41On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll41On=1;
      }
    }
  }
  else{
    Scroll4On = 0;
    Scroll41On = 0;
    code4Timer = millis();
  }
}
void ScrollThree()
{
  ///--------
  if(!digitalReadExpander(0, board3)){
    if(!Scroll1On){
      Serial.println("safe_tick");
      Scroll1On = 1;
    }
    if(millis() - code1Timer >= 1500){
      if(!Scroll11On){
        Scroll11On=1;
        scrollNumber=0;
        Serial.println("scrol_false");
      }
    }
  }
  else{
    Scroll11On = 0;
    Scroll1On = 0;
    code1Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(1, board3)){
    if(!Scroll2On){
      Serial.println("safe_tick");
      Scroll2On = 1;
    }
    if(millis() - code2Timer >= 1500){
      scrollNumber=0;
      if(!Scroll21On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll21On=1;
      }
    }
  }
  else{
    Scroll2On = 0;
    Scroll21On = 0;
    code2Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(2, board3)){
    if(!Scroll3On){
      Serial.println("safe_tick");
      Scroll3On = 1;
    }
    if(millis() - code3Timer >= 1500){
       if(!Scroll31On){
        scrollNumber++;
        Serial.println("third_scrol_true");
        Scroll31On=1;
      }
    }
  }
  else{
    Scroll3On = 0;
    Scroll31On = 0;
    code3Timer = millis();
  }
  ///--------
  if(!digitalReadExpander(3, board3)){
    if(!Scroll4On){
      Serial.println("safe_tick");
      Scroll4On = 1;
    }
    if(millis() - code4Timer >= 1500){
      if(!Scroll41On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll41On=1;
      }
    }
  }
  else{
    Scroll4On = 0;
    Scroll41On = 0;
    code4Timer = millis();
  }
}
void ScrollFour()
{
  ///--------
  if(!digitalReadExpander(0, board3)){
    if(!Scroll1On){
      Serial.println("safe_tick");
      Scroll1On = 1;
    }
    if(millis() - code1Timer >= 1500){
      if(!Scroll11On){
        Scroll11On=1;
        scrollNumber=0;
        Serial.println("scrol_false");
      }
    }
  }
  else{
    Scroll11On = 0;
    Scroll1On = 0;
    code1Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(1, board3)){
    if(!Scroll2On){
      Serial.println("safe_tick");
      Scroll2On = 1;
    }
    if(millis() - code2Timer >= 1500){
      scrollNumber=0;
      if(!Scroll21On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll21On=1;
      }
    }
  }
  else{
    Scroll2On = 0;
    Scroll21On = 0;
    code2Timer = millis();
  }

  ///--------
  if(!digitalReadExpander(2, board3)){
    if(!Scroll3On){
      Serial.println("safe_tick");
      Scroll3On = 1;
    }
    if(millis() - code3Timer >= 1500){
       if(!Scroll31On){
        scrollNumber=0;
        Serial.println("scrol_false");
        Scroll31On=1;
      }
    }
  }
  else{
    Scroll3On = 0;
    Scroll31On = 0;
    code3Timer = millis();
  }
  ///--------
  if(!digitalReadExpander(3, board3)){
    if(!Scroll4On){
      Serial.println("safe_tick");
      Scroll4On = 1;
    }
    if(millis() - code4Timer >= 1500){
      if(!Scroll41On){
        scrollNumber++;
        Serial.println("four_scrol_true");
        Scroll41On=1;
      }
    }
  }
  else{
    Scroll4On = 0;
    Scroll41On = 0;
    code4Timer = millis();
  }
}

////убираем кристаллы
void SealSpace()
{
  // sealSpace.tick();
  if (digitalRead(sealSpacePin))
  {
    if (millis() - sealSpaceTimer >= 200)
    {
      Serial.println("seal_space_on");
      OpenLock(MemoryRoomDoor);
      digitalWrite(LastTowerBottomLight, LOW);
      // digitalWrite(LastRoomLight, HIGH);
      level++;
    }
  }
  else
    sealSpaceTimer = millis();
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "help")
      Serial.println("help_21");
    else if (buff == "ht4lck")
    {
      OpenLock(MemoryRoomDoor);
      digitalWrite(LastTowerBottomLight, LOW);
      // digitalWrite(LastRoomLight, HIGH);
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_21");
}
////выставляем воспоминания
void MemoryRoom()
{
  boyServo.detach();
  switch (_stages)
  {
  case 0:
    giftGame();
    break;
  case 1:
    startGame();
    break;
  case 2:
    _presentation();
    break;
  case 3:
    Game();
    break;
  }
  //digitalWrite(MemoryLight, HIGH);
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "help")
      Serial.println("help_22");
    else if (buff == "rrb7lck")
    {
      for (long firstPixelHue = 0; firstPixelHue < 2 * 65536; firstPixelHue += 556)
      {
        for (int i = 0; i < memory_Led.numPixels(); i++)
        { // For each pixel in strip...
          int pixelHue = firstPixelHue + (i * 65536L / memory_Led.numPixels());
          memory_Led.setPixelColor(i, memory_Led.gamma32(memory_Led.ColorHSV(pixelHue)));
        }
        memory_Led.show();
        delay(20); // Pause for a moment
      }

      OpenLock(MemoryRoomStashDoor);
      digitalWrite(LastTowerTopLight, HIGH);
      digitalWrite(TorchLight, HIGH);
      for (int i = 255; i >= 50; i--)
      {
        memory_Led.setBrightness(i);
        memory_Led.show();
        delay(2);
      }
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_22");
}
void CrimeHelp()
{
  digitalWrite(TorchLight, HIGH);
  crimeDoor.tick();
  if (digitalRead(crimeDoorPin))
  {
    level++;
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "help")
      Serial.println("help_24");
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "rrb8rmn")
    {
      finalPresentation = millis();
      level += 2;
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }
    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_24");
}

// ставим пацана и конец

void FinalMove()
{
  finalMove.tick();
  if (finalMove.isPress())
  {
    Serial.println("last_on");
    finalPresentation = millis();
    level++;
  }
  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "help")
      Serial.println("help_23");
    else if (buff == "rrb8rmn")
    {
      finalPresentation = millis();
      level++;
    }
    else if (buff == "soundon")
    {
      flagSound = 0;
      if (string == "HIGH")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 255));
      if (string == "NORMAL")
        help_Light.setPixelColor(0, help_Light.Color(255, 255, 0));
      if (string == "LOW")
        help_Light.setPixelColor(0, help_Light.Color(0, 0, 255));
      help_Light.show();
    }
    else if (buff == "soundoff")
    {
      flagSound = 1;
    }

    else if (buff == "restart")
    {
      Restart();
      level = 25;
    }
    else
      Unlocks(buff);
  }
  HelpButton("help_23");
}
// отключаем весь свет после 2 минут после прохождения
void MemoryRoomEnd()
{
  if (millis() - finalPresentation <= 120000)
    FinalPresentation();
  else
  {

    //digitalWrite(CrimeLight, LOW);
    digitalWrite(MansardLight, LOW);
    digitalWrite(LastTowerTopLight, LOW);
    digitalWrite(LastTowerBottomLight, LOW);
    digitalWrite(BankRoomLight, LOW);
    digitalWrite(MemoryLight, LOW);
    digitalWrite(TorchLight, LOW);

    digitalWrite(BallRedLight, LOW);

    for (int i = 0; i <= 50; i++)
    {
      FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
      CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
      CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
      CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
      memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
      final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
    }
    FirstRoomStrip.show();
    CandleStrip.show();
    CauldronStrip.show();
    CauldronRoomStrip.show();
    memory_Led.show();
    final_Led.show();
  }
  if (Serial.available())
  { // есть что на вход?
    String buff = Serial.readString();
    // Unlocks(buff);
    // Serial.println(buff);
    if (buff == "restart")
    {
      ////////рассылка всем башням
      Restart();
      level = 25;
    }

    if (buff == "demoOn")
    {
      Serial1.println("demo_on");
      delay(1000);
      Serial1.println("demo_on");
      Serial2.println("demo_on");
      delay(1000);
      Serial2.println("demo_on");
      Serial3.println("demo_on");
      delay(1000);
      Serial3.println("demo_on");
      mySerial.println("demo_on");
      delay(1000);
      mySerial.println("demo_on");
      level = 30;
    }
  }
}

// эффект радуги на делэе использовать только перед переходом на след уровень
void rainbow()
{
  for (long firstPixelHue = 0; firstPixelHue < 2 * 65536; firstPixelHue += 556)
  {
    for (int i = 0; i < CauldronStrip.numPixels(); i++)
    { // For each pixel in strip...
      int pixelHue = firstPixelHue + (i * 65536L / CauldronStrip.numPixels());
      CauldronStrip.setPixelColor(i, CauldronStrip.gamma32(CauldronStrip.ColorHSV(pixelHue)));
      CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.gamma32(CauldronStrip.ColorHSV(pixelHue)));
    }
    CauldronStrip.show(); // Update strip with new contents
    CauldronRoomStrip.show();
    delay(20); // Pause for a moment
  }
  for (int i = 0; i <= 12; i++)
  {
    CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 250));
  }
  CauldronRoomStrip.show();
}
// метод принимающий в себя шериф открываем
void OpenLock(int num)
{
  digitalWrite(num, HIGH);
  delay(50);
  digitalWrite(num, LOW);
}
// анимация огня в свече
void Fire()
{
  if (millis() - FireInterval >= random(150, 180))
  {
    CandleStrip.setPixelColor(0, CandleStrip.Color(random(150, 250), 30, 0));
    CandleStrip.show();
    FireInterval = millis();
  }
}

void FireCup()
{
  if (millis() - FireInterval >= random(150, 180))
  {
    strip2.setPixelColor(65, strip2.Color(random(150, 250), 30, 0));
    strip2.show();
    FireInterval = millis();
  }
}
// анимации для котла
void CauldronFire()
{
  if (millis() - CauldronFireInterval >= random(100, 130))
  {
    for (int i = 0; i <= 9; i++)
    {
      CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, random(100, 250), random(0, 10)));
    }
    CauldronStrip.show();
    CauldronFireInterval = millis();
  }
}
void CauldronMistakeFire()
{
  if (millis() - CauldronFireMistakeInterval >= random(50, 70))
  {
    for (int j = 0; j <= 9; j++)
    {
      CauldronStrip.setPixelColor(j, CauldronStrip.Color(random(100, 200), random(15, 25), random(0, 10)));
      CauldronRoomStrip.setPixelColor(j, CauldronRoomStrip.Color(random(100, 250), 0, 0));
    }
    CauldronStrip.show();

    CauldronRoomStrip.show();
    CauldronFireMistakeInterval = millis();
  }
}

void CauldronTrueFire()
{
  for (int i = 0; i <= 50;)
  {
    if (millis() - CauldronFireTrueInterval >= random(30, 70))
    {
      for (int j = 0; j <= 9; j++)
      {
        CauldronStrip.setPixelColor(j, CauldronStrip.Color(100 - i, i * 5, 100 - i));
        CauldronRoomStrip.setPixelColor(j, CauldronRoomStrip.Color(i * 4, 0, i * 5));
      }
      CauldronRoomStrip.show();
      CauldronStrip.show();
      CauldronFireTrueInterval = millis();
      i++;
    }
  }
}
float middle_of_3(float a, float b, float c)
{
  int middle;
  if ((a <= b) && (a <= c))
  {
    middle = (b <= c) ? b : c;
  }
  else
  {
    if ((b <= a) && (b <= c))
    {
      middle = (a <= c) ? a : c;
    }
    else
    {
      middle = (a <= b) ? a : b;
    }
  }
  return middle;
}
// окрашиваем кристаллы в красный если они не убраны приглашаем в игру
void giftGame()
{
  if (!digitalRead(firstCrystal))
  {
    for (int i = 0; i <= 3; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
    }
    memory_Led.show();
  }
  else
  {
    for (int i = 0; i <= 3; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    }
    memory_Led.show();
  }
  if (!digitalRead(secondCrystal))
  {
    for (int i = 4; i <= 7; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
    }
    memory_Led.show();
  }
  else
  {
    for (int i = 4; i <= 7; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    }
    memory_Led.show();
  }
  if (!digitalRead(thirdCrystal))
  {
    for (int i = 8; i <= 11; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
    }
    memory_Led.show();
  }
  else
  {
    for (int i = 8; i <= 11; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    }
    memory_Led.show();
  }
  if (!digitalRead(fourCrystal))
  {
    for (int i = 12; i <= 15; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
    }
    memory_Led.show();
  }
  else
  {
    for (int i = 12; i <= 15; i++)
    {
      memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    }
    memory_Led.show();
  }
  if (digitalRead(firstCrystal) && digitalRead(secondCrystal) && digitalRead(thirdCrystal) && digitalRead(fourCrystal))
  {
    _stages++;
  }
}
// что бы начать игру нужно убрать все кристалы
void startGame()
{

  for (int i = 0; i <= 15; i++)
  {
    memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 250));
  }
  memory_Led.show();
  if (digitalRead(firstCrystal) && digitalRead(secondCrystal) && digitalRead(thirdCrystal) && digitalRead(fourCrystal))
  {
    _stages++;
    lightBr = 250;
  }
}
// когда поставили все кристалы загораеются их цвета в зависимости от уровня
void _presentation()
{
  static bool up = 0;
  static byte flashCount = 0;
  static bool flagHistory = 0;
  static bool flagMus = 0;
  if (!digitalRead(firstCrystal) && !digitalRead(secondCrystal) && !digitalRead(thirdCrystal) && !digitalRead(fourCrystal))
  {
    if (!flagMus)
    {
      Serial.println("start_crystal");
      flagMus = 1;
    }
    if (millis() - MemoryCheckInterval >= 700)
    {
      if (millis() - MemoryItemsInterval >= 5)
      {
        if (!up)
        {
          lightBr--;
          if (lightBr == 0)
            up = 1;
        }
        else
        {
          flagHistory = 1;
          lightBr++;
          if (lightBr == 250)
          {
            up = 0;
            flashCount++;
          }
        }
        if (!flagHistory)
        {
          switch (_levels)
          {
          case 1:
            for (int i = 16; i <= 19; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, lightBr));
            }
            memory_Led.show();
            break;
          case 2:
            for (int i = 20; i <= 23; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, lightBr));
            }
            memory_Led.show();
            break;
          case 3:
            for (int i = 24; i <= 27; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, lightBr));
            }
            memory_Led.show();
            break;
          }
        }
        for (int i = 0; i <= 15; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, lightBr));
        }
        memory_Led.show();
        MemoryItemsInterval = millis();
      }
      if (flashCount == 2)
      {
        up = 0;
        lightBr = 250;
        flashCount = 0;
        _presentTimer = millis();
        _present = 0;
        _stones = 0;
        switch (_levels)
        {
        case 0:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 250, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 250));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 0));
          }
          memory_Led.show();
          break;
        case 1:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 250));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 250, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
          }
          memory_Led.show();
          break;
        case 2:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 250));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 250, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 0));
          }
          memory_Led.show();

          break;
        case 3:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 0, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 250, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 250));
          }
          memory_Led.show();

          break;
        }
        repeatCount = 0;
        iterator = 0;
        symbolFade = 1;
        symbolBrightness = 0;
        symbolFadeTimer = 0;
        flagHistory = 0;
        flagMus = 0;
        _stages++;
      }
    }
  }
  else
  {
    if (lightBr > 0)
    {
      for (int i = 0; i <= 15; i++)
      {
        memory_Led.setPixelColor(i, memory_Led.Color(250, 250, 250));
      }
      memory_Led.show();
    }
    lightBr = 0;
    flagMus = 0;
    up = 0;
    flashCount = 0;
    MemoryCheckInterval = millis();
  }
}
void Game()
{
  if (!_present)
  {
    if (millis() - _presentTimer >= Timings[_levels])
    {
      if (millis() - fadeWhiteTimer >= 5)
      {
        lightBr -= CountsFallen[_levels];
        // здесь задаем первоначальный цвет кристалов
        switch (_levels)
        {
        case 0:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, lightBr, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, 0, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, lightBr));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, 0));
          }
          memory_Led.show();

          break;
        case 1:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, lightBr));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, lightBr, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, 0, 0));
          }
          memory_Led.show();

          break;
        case 2:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, lightBr));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, lightBr, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, 0, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, 0));
          }
          memory_Led.show();

          break;
        case 3:
          for (int i = 0; i <= 3; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, 0, 0));
          }
          for (int i = 4; i <= 7; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(lightBr, lightBr, 0));
          }
          for (int i = 8; i <= 11; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, lightBr, 0));
          }
          for (int i = 12; i <= 15; i++)
          {
            memory_Led.setPixelColor(i, memory_Led.Color(0, 0, lightBr));
          }
          memory_Led.show();

          break;
        }
        fadeWhiteTimer = millis();
        if (!lightBr)
          _present = 1;
      }
    }
  }
  // здесь основная логика игры
  else
  {
    switch (_levels)
    {
    case 0:
      if (_stones < 1)
        firstCaseLeds();
      else
      {
        for (int i = 16; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          memory_Led.show();
        }
      }
      firstCaseLogic();
      break;
    case 1:
      if (_stones < 1)
        secondCaseLeds();
      else
      {
        for (int i = 16; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          memory_Led.show();
        }
      }
      secondCaseLogic();
      break;
    case 2:
      if (_stones < 1)
        thirdCaseLeds();
      else
      {
        for (int i = 16; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          memory_Led.show();
        }
      }
      thirdCaseLogic();
      break;
    case 3:
      if (_stones < 1)
        fourCaseLeds();
      else
      {
        for (int i = 16; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          memory_Led.show();
        }
      }
      fourCaseLogic();
      break;
    }
  }
}
// метод для светодиодов 1 уровень
void firstCaseLeds()
{
  static unsigned long _repeatTimer = 0;
  // if (repeatCount <= 3) {
  if (millis() - _repeatTimer >= 1000)
  {
    if (millis() - symbolFadeTimer >= TimingsFade[_levels])
    {
      if (iterator == 0)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 16; i <= 19; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 1)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 20; i <= 23; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, 0, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 2)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 24; i <= 27; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, symbolBrightness, 0));
        }
        memory_Led.show();

        symbolFadeTimer = millis();
      }
      if (iterator == 3)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 28; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, symbolBrightness));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 4)
      {
        _repeatTimer = millis();
        iterator = 0;
        // repeatCount++;
        // }
      }
    }
  }
}
// метод для кристалов 1 уровень
void firstCaseLogic()
{
  switch (_stones)
  {
  case 0:
    if (digitalRead(fourCrystal))
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem4Interval = millis();
    mistakeStones(1, 1, 1, 0);
    break;
  case 1:
    if (digitalRead(secondCrystal))
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem2Interval = millis();
    mistakeStones(1, 0, 1, 0);
    mistakeStonesDown(0, 0, 0, 1);
    break;
  case 2:
    if (digitalRead(firstCrystal))
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem1Interval = millis();
    mistakeStones(0, 0, 1, 0);
    mistakeStonesDown(0, 1, 0, 1);
    break;
  case 3:
    if (digitalRead(thirdCrystal))
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        symbolBrightness = 0;
        for (int i = 0; i <= 255; i++)
        {
          for (int j = 16; j <= 19; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(i, i, i));
          }
          for (int j = 20; j <= 31; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(0, 0, 0));
          }
          memory_Led.show();
          delay(2);
        }
        Serial.println("first_level");
        _levels++;
        _stages = 0;
        return;
      }
    }
    else
      MemoryItem3Interval = millis();
    // mistakeStones(0, 0, 0, 1);
    mistakeStonesDown(1, 1, 0, 1);
    break;
  }
}
// метод для кристалов 2 уровень
void secondCaseLogic()
{
  switch (_stones)
  {
  case 0:
    if (digitalRead(thirdCrystal))
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem3Interval = millis();
    mistakeStones(1, 1, 0, 1);
    break;
  case 1:
    if (digitalRead(fourCrystal))
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem4Interval = millis();
    mistakeStones(1, 1, 0, 0);
    mistakeStonesDown(0, 0, 1, 0);
    break;
  case 2:
    if (digitalRead(secondCrystal))
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem2Interval = millis();
    mistakeStones(1, 0, 0, 0);
    mistakeStonesDown(0, 0, 1, 1);
    break;
  case 3:
    if (digitalRead(firstCrystal))
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        symbolBrightness = 0;
        for (int i = 0; i <= 255; i++)
        {
          for (int j = 16; j <= 23; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(i, i, i));
          }
          for (int j = 23; j <= 31; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(0, 0, 0));
          }
          memory_Led.show();
          delay(2);
        }
        Serial.println("second_level");
        _levels++;
        _stages = 0;
        return;
      }
    }
    else
      MemoryItem1Interval = millis();
    // mistakeStones(0, 0, 0, 1);
    mistakeStonesDown(0, 1, 1, 1);
    break;
  }
}
// метод для светодиодов 2 уровень
void secondCaseLeds()
{
  static unsigned long _repeatTimer = 0;
  // if (repeatCount <= 3) {
  if (millis() - _repeatTimer >= 1000)
  {
    // if (repeatCount <= 3) {
    if (millis() - symbolFadeTimer >= TimingsFade[_levels])
    {

      if (iterator == 0)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 16; i <= 19; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 1)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 20; i <= 23; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, 0, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 2)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 24; i <= 27; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, symbolBrightness));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 3)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 28; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 4)
      {
        _repeatTimer = millis();
        iterator = 0;
        // repeatCount++;
        // }
      }
    }
  }
}
// метод для кристалов 3 уровень
void thirdCaseLogic()
{
  switch (_stones)
  {
  case 0:
    if (digitalRead(thirdCrystal))
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem3Interval = millis();
    mistakeStones(1, 1, 0, 1);
    break;
  case 1:
    if (digitalRead(fourCrystal))
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem4Interval = millis();
    mistakeStones(1, 1, 0, 0);
    mistakeStonesDown(0, 0, 1, 0);
    break;
  case 2:
    if (digitalRead(firstCrystal))
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem1Interval = millis();
    mistakeStones(0, 1, 0, 0);
    mistakeStonesDown(0, 0, 1, 1);
    break;
  case 3:
    if (digitalRead(secondCrystal))
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        symbolBrightness = 0;
        for (int i = 0; i <= 255; i++)
        {
          for (int j = 16; j <= 27; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(i, i, i));
          }
          for (int j = 28; j <= 31; j++)
          {
            memory_Led.setPixelColor(j, memory_Led.Color(0, 0, 0));
          }
          memory_Led.show();
          delay(2);
        }
        Serial.println("third_level");
        _levels++;
        _stages = 0;
        return;
      }
    }
    else
      MemoryItem2Interval = millis();
    // mistakeStones(0, 0, 0, 1);
    mistakeStonesDown(1, 0, 1, 1);
    break;
  }
}
// метод для светодиодов 3 уровня игра кристаллы
void thirdCaseLeds()
{
  // if (repeatCount <= 5) {
  static unsigned long _repeatTimer = 0;
  // if (repeatCount <= 3) {
  if (millis() - _repeatTimer >= 1000)
  {
    if (millis() - symbolFadeTimer >= TimingsFade[_levels])
    {

      if (iterator == 0)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 16; i <= 19; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, 0, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 1)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 20; i <= 23; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 2)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 24; i <= 27; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, symbolBrightness));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 3)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 28; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 4)
      {
        _repeatTimer = millis();
        iterator = 0;
        // repeatCount++;
        //}
      }
    }
  }
}
// метод для кристалов 4 уровень последняя игра
void fourCaseLogic()
{
  switch (_stones)
  {
  case 0:
    if (digitalRead(firstCrystal))
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem1Interval = millis();
    mistakeStones(0, 1, 1, 1);
    break;
  case 1:
    if (digitalRead(fourCrystal))
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem4Interval = millis();
    mistakeStones(0, 1, 1, 0);
    mistakeStonesDown(1, 0, 0, 0);
    break;
  case 2:
    if (digitalRead(secondCrystal))
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        Serial.println("true_crystal");
        _stones++;
      }
    }
    else
      MemoryItem2Interval = millis();
    mistakeStones(0, 0, 1, 0);
    mistakeStonesDown(1, 0, 0, 1);
    break;
  case 3:
    if (digitalRead(thirdCrystal))
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        symbolBrightness = 0;
        Serial.println("memory_room_end");
        for (long firstPixelHue = 0; firstPixelHue < 2 * 65536; firstPixelHue += 556)
        {
          for (int i = 0; i < memory_Led.numPixels(); i++)
          { // For each pixel in strip...
            int pixelHue = firstPixelHue + (i * 65536L / memory_Led.numPixels());
            memory_Led.setPixelColor(i, memory_Led.gamma32(memory_Led.ColorHSV(pixelHue)));
          }
          memory_Led.show();
          delay(20); // Pause for a moment
        }

        _levels++;
        _stages = 0;
        OpenLock(MemoryRoomStashDoor);
        digitalWrite(LastTowerTopLight, HIGH);
        for (int i = 255; i >= 50; i--)
        {
          memory_Led.setBrightness(i);
          memory_Led.show();
          delay(2);
        }
        level++;
        return;
      }
    }
    else
      MemoryItem3Interval = millis();
    // mistakeStones(0, 0, 0, 1);
    mistakeStonesDown(1, 1, 0, 1);
    break;
  }
}
// метод для светодиодов 4 уровень последней игры
void fourCaseLeds()
{
  static unsigned long _repeatTimer = 0;
  // if (repeatCount <= 3) {
  if (millis() - _repeatTimer >= 1000)
  {
    // if (repeatCount <= 8) {
    if (millis() - symbolFadeTimer >= TimingsFade[_levels])
    {

      if (iterator == 0)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 16; i <= 19; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, 0, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 1)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 20; i <= 23; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, symbolBrightness));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 2)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 24; i <= 27; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(symbolBrightness, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 3)
      {
        if (symbolFade)
        {
          symbolBrightness += CountsFade[_levels];
          if (symbolBrightness == 255)
            symbolFade = 0;
        }
        else
        {
          symbolBrightness -= CountsFade[_levels];
          if (symbolBrightness == 0)
          {
            symbolFade = 1;
            iterator++;
          }
        }
        for (int i = 28; i <= 31; i++)
        {
          memory_Led.setPixelColor(i, memory_Led.Color(0, symbolBrightness, 0));
        }
        memory_Led.show();
        symbolFadeTimer = millis();
      }
      if (iterator == 4)
      {
        _repeatTimer = millis();
        iterator = 0;
        // repeatCount++;
        // }
      }
    }
  }
}

// неверно поставили кристал
void mistakeStones(bool _stone1, bool _stone2, bool _stone3, bool _stone4)
{
  static int mistakeCount = 0;
  if (_stone1)
  {
    if (!digitalRead(firstCrystal))
    {
      MemoryItem1Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            // Serial.println("mistake_crystal");
            //_levels = 0;
            _stages = 0;
            return;
          }
        }
      }
    }
  }
  if (_stone2)
  {
    if (!digitalRead(secondCrystal))
    {
      MemoryItem2Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
  if (_stone3)
  {
    if (!digitalRead(thirdCrystal))
    {
      MemoryItem3Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
  if (_stone4)
  {
    if (!digitalRead(fourCrystal))
    {
      MemoryItem4Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
}
// если не верно вытащили кристал
void mistakeStonesDown(bool _stone1, bool _stone2, bool _stone3, bool _stone4)
{
  static int mistakeCount = 0;
  if (_stone1)
  {
    if (digitalRead(firstCrystal))
    {
      MemoryItem1Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem1Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
  if (_stone2)
  {
    if (digitalRead(secondCrystal))
    {
      MemoryItem2Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem2Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
  if (_stone3)
  {
    if (digitalRead(thirdCrystal))
    {
      MemoryItem3Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem3Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
  if (_stone4)
  {
    if (digitalRead(fourCrystal))
    {
      MemoryItem4Interval = millis();
    }
    else
    {
      if (millis() - MemoryItem4Interval >= 100)
      {
        Serial.println("mistake_crystal");
        for (int l = 0; l <= 1; l++)
        {
          for (int j = 0; j <= 250; j++)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          for (int j = 250; j >= 0; j--)
          {
            for (int i = 0; i <= 31; i++)
            {
              memory_Led.setPixelColor(i, memory_Led.Color(j, 0, 0));
            }
            memory_Led.show();
            delay(3);
          }
          if (l == 1)
          {
            //_levels = 0;
            _stages = 0;
            // Serial.println("mistake_crystal");
            return;
          }
        }
      }
    }
  }
}
// работа с кнопкой помощи
void HelpButton(String str)
{
  // Serial.println(flagSound);
  if (flagSound)
  {
    helpButton.tick();
    if (millis() - lightFlashTimer >= 18)
    {
      if (!upHelp)
      {
        light++;
        if (light == 75)
          upHelp = 1;
      }
      else
      {
        light--;
        if (light == 10)
          upHelp = 0;
      }

      help_Light.setPixelColor(0, help_Light.Color(light, light, light));
      help_Light.show();
      lightFlashTimer = millis();
    }
    if (helpButton.isPress())
    {

      delay(50);
      // Serial.println(string);
      if (level == 1)
        flagStory = 0;
      // if(str == "help_0") flagStory = 0;
      helpFlag = 1;
      if (string == "HIGH")
      {
        help_Light.setPixelColor(0, help_Light.Color(light, light, light));
      }
      if (string == "NORMAL")
      {
        help_Light.setPixelColor(0, help_Light.Color(light, light, 0));
      }
      if (string == "LOW")
      {
        help_Light.setPixelColor(0, help_Light.Color(0, 0, light));
      }
      help_Light.show();
      Serial.println(str);
    }
  }
}
// мерим напряжение шлем на сервак
void VoltageDisplay()
{
  if (millis() - voltageTimer >= 5000)
  {
    int Voltage = analogRead(voltagePin);
    float volt = 0.0048 * Voltage * 4.7;
    // Serial.println(Voltage);
    if (volt >= 13.30 && volt <= 15.50)
    {
      string = "HIGH";
    }
    if (volt >= 12.40 && volt < 13.30)
    {
      string = "NORMAL";
    }
    if (volt < 12.40)
    {
      string = "LOW";
    }
    Serial.println(string);
    Serial.println(volt);
    voltageTimer = millis();
  }
}
// эффект можешь переделать на досуге перекочевал со старой версии в конце работает в конце
void FinalPresentation()
{
  if (flagSalut)
  {
    final_Led.clear();
    final_Led.show();
    int a = random(0, 2);
    // for (int l = 0; l <= random(0, 3); l++) {
    for (int i = 0; i < 15; i++)
    {
      final_Led.clear();
      for (int j = 0; j < 5; j++)
      {
        if (a == 0)
        {
          final_Led.setPixelColor((i - j) % 15, 255 / (j + 1), 1 * j, 0);
        }
        if (a == 1)
        {
          final_Led.setPixelColor((i - j) % 15, 15 * j, 15 * j, 255 / (j + 1));
        }
        if (a == 2)
        {
          final_Led.setPixelColor((i - j) % 15, 0, 255 / (j + 1), 0);
        }
        if (Serial.available())
        { // есть что на вход?
          String buff = Serial.readString();
          // Unlocks(buff);
          Serial.println(buff);
          if (buff == "restart")
          {
            ////////рассылка всем башням
            Restart();
            level = 25;
            return;
          }

          if (buff == "demoOn")
          {
            Serial1.println("demo_on");
            delay(1000);
            Serial1.println("demo_on");
            Serial2.println("demo_on");
            delay(1000);
            Serial2.println("demo_on");
            Serial3.println("demo_on");
            delay(1000);
            Serial3.println("demo_on");
            mySerial.println("demo_on");
            delay(1000);
            mySerial.println("demo_on");
            level = 30;
            return;
          }
        }
      }
      final_Led.show();
      delay(100);
    }
    final_Led.clear();
    final_Led.show();
    int m = 27;
    for (int i = 15; i < 41 / 2; i++)
    {
      final_Led.clear();
      m--;
      for (int j = 0; j < 5; j++)
      {
        // Strip1.setPixelColor((i - j) % Strip1.numPixels(), 255 / (j + 1), 1 * j, 0);
        // Strip1.setPixelColor((m - j) % Strip1.numPixels(), 255 / (j + 1), 1 * j, 0);
        // Strip.setPixelColor((i - j) % Strip.numPixels(), 255 / (j + 1), 1 * j, 0);
        if (a == 0)
        {
          final_Led.setPixelColor((i - j) % 27, 255 / (j + 1), 1 * j, 0);
          final_Led.setPixelColor((m - j) % 27, 255 / (j + 1), 1 * j, 0);
        }
        if (a == 1)
        {
          final_Led.setPixelColor((i - j) % 27, 15 * j, 15 * j, 255 / (j + 1));
          final_Led.setPixelColor((m - j) % 27, 15 * j, 15 * j, 255 / (j + 1));
        }
        if (a == 2)
        {
          final_Led.setPixelColor((i - j) % 27, 0, 255 / (j + 1), 0);
          final_Led.setPixelColor((m - j) % 27, 0, 255 / (j + 1), 0);
        }
      }
      final_Led.show();
      if (Serial.available())
      { // есть что на вход?
        String buff = Serial.readString();
        // Unlocks(buff);
        Serial.println(buff);
        if (buff == "restart")
        {
          ////////рассылка всем башням
          Restart();
          level = 25;
          return;
        }

        if (buff == "demoOn")
        {
          Serial1.println("demo_on");
          delay(1000);
          Serial1.println("demo_on");
          Serial2.println("demo_on");
          delay(1000);
          Serial2.println("demo_on");
          Serial3.println("demo_on");
          delay(1000);
          Serial3.println("demo_on");
          mySerial.println("demo_on");
          delay(1000);
          mySerial.println("demo_on");
          level = 30;
          return;
        }
      }
      // Strip.show();
      delay(100);
    }
    final_Led.clear();
    final_Led.show();

    //}
    int firstPixelHue = 0;
    for (int i = 0; i <= 40; i++)
    {
      for (int b = 0; b < 3; b++)
      { //  'b' counts from 0 to 2...
        final_Led.clear();
        for (int c = b; c < final_Led.numPixels(); c += 3)
        {
          int hue = firstPixelHue + c * 65536L / final_Led.numPixels();
          uint32_t color = final_Led.gamma32(final_Led.ColorHSV(hue)); // hue -> RGB
          final_Led.setPixelColor(c, color);                           // Set pixel 'c' to value 'color'
          if (Serial.available())
          { // есть что на вход?
            String buff = Serial.readString();
            // Unlocks(buff);
            Serial.println(buff);
            if (buff == "restart")
            {
              ////////рассылка всем башням
              Restart();
              level = 25;
              return;
            }

            if (buff == "demoOn")
            {
              Serial1.println("demo_on");
              delay(1000);
              Serial1.println("demo_on");
              Serial2.println("demo_on");
              delay(1000);
              Serial2.println("demo_on");
              Serial3.println("demo_on");
              delay(1000);
              Serial3.println("demo_on");
              mySerial.println("demo_on");
              delay(1000);
              mySerial.println("demo_on");
              level = 30;
              return;
            }
          }
        }
        final_Led.show();
        delay(10);
        firstPixelHue += 65536 / 90; // One cycle of color wheel over 90 frames
        digitalWrite(BallRedLight, HIGH);
      }
    }
    flagSalut = 0;
  }
  long firstPixelHue;
  for (int l = 0; l <= 15; l++)
  {
    int y = 0;
    int g = 0;

    for (int i = 0; i <= 255; i++)
    {
      firstPixelHue += 256;
      for (int z = 0; z < final_Led.numPixels(); z++)
      { // For each pixel in strip...
        int pixelHue = firstPixelHue + (z * 65536L / final_Led.numPixels());
        final_Led.setPixelColor(z, final_Led.gamma32(final_Led.ColorHSV(pixelHue)));
        if (Serial.available())
        { // есть что на вход?
          String buff = Serial.readString();
          // Unlocks(buff);
          Serial.println(buff);
          if (buff == "restart")
          {
            ////////рассылка всем башням
            Restart();
            level = 25;
            return;
          }

          if (buff == "demoOn")
          {
            Serial1.println("demo_on");
            delay(1000);
            Serial1.println("demo_on");
            Serial2.println("demo_on");
            delay(1000);
            Serial2.println("demo_on");
            Serial3.println("demo_on");
            delay(1000);
            Serial3.println("demo_on");
            mySerial.println("demo_on");
            delay(1000);
            mySerial.println("demo_on");
            level = 30;
            return;
          }
        }
      }
      digitalWrite(BallRedLight, HIGH);

      delay(5);
      final_Led.show();
    }
    // firstPixelHue=0;

    for (int i = 0; i <= 255; i++)
    {
      firstPixelHue += 256;

      for (int z = 0; z < final_Led.numPixels(); z++)
      { // For each pixel in strip...
        int pixelHue = firstPixelHue + (z * 65536L / final_Led.numPixels());
        final_Led.setPixelColor(z, final_Led.gamma32(final_Led.ColorHSV(pixelHue)));
        if (Serial.available())
        { // есть что на вход?
          String buff = Serial.readString();
          // Unlocks(buff);
          Serial.println(buff);
          if (buff == "restart")
          {
            ////////рассылка всем башням
            Restart();
            level = 25;
            return;
          }

          if (buff == "demoOn")
          {
            Serial1.println("demo_on");
            delay(1000);
            Serial1.println("demo_on");
            Serial2.println("demo_on");
            delay(1000);
            Serial2.println("demo_on");
            Serial3.println("demo_on");
            delay(1000);
            Serial3.println("demo_on");
            mySerial.println("demo_on");
            delay(1000);
            mySerial.println("demo_on");
            level = 30;
            return;
          }
        }
      }
      digitalWrite(BallRedLight, HIGH);
      final_Led.show();

      delay(5);
    }
    // firstPixelHue =0;

    for (int i = 126; i <= 255; i++)
    {
      firstPixelHue += 256;
      for (int z = 0; z < final_Led.numPixels(); z++)
      { // For each pixel in strip...
        int pixelHue = firstPixelHue + (z * 65536L / final_Led.numPixels());
        final_Led.setPixelColor(z, final_Led.gamma32(final_Led.ColorHSV(pixelHue)));
        if (Serial.available())
        { // есть что на вход?
          String buff = Serial.readString();
          // Unlocks(buff);
          Serial.println(buff);
          if (buff == "restart")
          {
            ////////рассылка всем башням
            Restart();
            level = 25;
            return;
          }

          if (buff == "demoOn")
          {
            Serial1.println("demo_on");
            delay(1000);
            Serial1.println("demo_on");
            Serial2.println("demo_on");
            delay(1000);
            Serial2.println("demo_on");
            Serial3.println("demo_on");
            delay(1000);
            Serial3.println("demo_on");
            mySerial.println("demo_on");
            delay(1000);
            mySerial.println("demo_on");
            level = 30;
            return;
          }
        }
      }
      digitalWrite(BallRedLight, HIGH);
      final_Led.show();
      delay(5);

      g = 0;
      y = 0;
    }
  }
}
// демо режим
void Demonstration()
{
  static bool requestFlag = 0;
  if (!requestFlag)
  {
    delay(2000);
    Serial2.println("door_request");
    requestFlag = 1;
  }
  DemoBalls();

  digitalWrite(TorchLight, HIGH); // Добавил версии V2

  if ((unsigned long)(millis() - rainbowCyclesPreviousMillis) >= pixelsInterval)
  {
    rainbowCyclesPreviousMillis = millis();
    rainbowCycle();
  }
  if (Serial2.available())
  { // есть что на вход?
    String buff = Serial2.readString();
    if (buff == "close_mine\r\n")
    {
      _trollDoor = 1;
    }
    if (buff == "open_mine\r\n")
    {
      _trollDoor = 0;
    }
  }
  if (Serial.available())
  { // есть что на вход?
    String buff = Serial.readString();
    if (buff == "start")
    {
      if (_trollDoor && !digitalRead(startDoorPin))
      {
        ////////рассылка всем башня
        Serial.println("modalend");
        delay(100);
        mySerial.println("start");
        Serial1.println("start");
        Serial2.println("start");
        Serial3.println("start");
        mySerial.println("start");
        delay(1000);
        mySerial.println("start");
        Serial.println("startgo");
        digitalWrite(BallRedLight, LOW);
        requestFlag = 0;
        for (int i = 0; i <= 50; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
          CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
          CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
        }
        FirstRoomStrip.show();
        CandleStrip.show();
        CauldronStrip.show();
        CauldronRoomStrip.show();
        memory_Led.show();
        final_Led.show();
        final_Led.clear();
        final_Led.show();
        for (int i = 0; i <= 50; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
          CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
          CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
        }
        FirstRoomStrip.show();
        CandleStrip.show();
        CauldronStrip.show();
        CauldronRoomStrip.show();
        memory_Led.show();
        final_Led.show();
        final_Led.clear();
        final_Led.show();
        level = 1;
      }
      else
        Serial.println("modal");
    }
    // Unlocks(buff);
    if (buff == "restart")
    {
      requestFlag = 0;
      Restart();
      level = 25;
    }
  }
}
/// радуга на миллисах
uint32_t Wheel(byte WheelPos)
{
  WheelPos = 255 - WheelPos;
  if (WheelPos < 85)
  {
    return final_Led.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if (WheelPos < 170)
  {
    WheelPos -= 85;
    return final_Led.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return final_Led.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}
void rainbowCycle()
{
  uint16_t i;

  // for(j=0; j<256*5; j++) { // 5 cycles of all colors on wheel
  for (i = 0; i < final_Led.numPixels(); i++)
  {
    final_Led.setPixelColor(i, Wheel(((i * 256 / final_Led.numPixels()) + rainbowCycleCycles) & 255));
  }
  final_Led.show();

  rainbowCycleCycles++;
  if (rainbowCycleCycles >= 256 * 5)
    rainbowCycleCycles = 0;
}
void RestOn()
{
  static bool _dataQueue = 0;
  static unsigned long _towerTimer = 0;
  static byte _towerCounter = 0;
  static bool doorEvent = 0;
  static bool mansardEvent = 0;
  static bool cauldronEvent = 0;
  static bool scroll1Event = 0;
  static bool scroll2Event = 0;
  static bool scroll3Event = 0;
  static bool scroll4Event = 0;
  static bool scroll5Event = 0;
  static bool sealEvent = 0;
  static bool sealSpaceEvent = 0;
  static bool finalEvent = 0;
  static unsigned long bugTimerScroll = 0;
  // опрашиваем сам замок на предметы которые могли оставить
  if (digitalRead(startDoorPin))
  {
    if (!doorEvent)
    {
      Serial.println("open_door");
      // delay(50);
      doorEvent = 1;
    }
  }
  if (!digitalRead(startDoorPin))
  {
    if (doorEvent)
    {
      Serial.println("close_door");
      // delay(50);
      doorEvent = 0;
    }
  }

  if (!digitalRead(galetSwitchesPin))
  {
    if (!mansardEvent)
    {
      Serial.println("galet_on");
      // delay(50);
      mansardEvent = 1;
    }
  }
  if (digitalRead(galetSwitchesPin))
  {
    if (mansardEvent)
    {
      Serial.println("galet_off");
      // delay(50);
      mansardEvent = 0;
    }
  }


  if (!digitalRead(sealSpacePin))
  {
    if (digitalRead(firstCrystal) && digitalRead(secondCrystal) && digitalRead(thirdCrystal) && digitalRead(fourCrystal))
    {
      if (sealSpaceEvent)
      {
        Serial.println("seal_space_off");
        sealSpaceEvent = 0;
      }
    }
  }
  if (digitalRead(sealSpacePin))
  {
    if (digitalRead(firstCrystal) && digitalRead(secondCrystal) && digitalRead(thirdCrystal) && digitalRead(fourCrystal))
    {
      if (!sealSpaceEvent)
      {
        Serial.println("seal_space_on");
        sealSpaceEvent = 1;
      }
    }
  }
  if (digitalRead(sealSpacePin))
  {
    if (!digitalRead(firstCrystal) && !digitalRead(secondCrystal) && !digitalRead(thirdCrystal) && !digitalRead(fourCrystal))
    {
      if (!sealSpaceEvent)
      {
        Serial.println("seal_space_on");
        sealSpaceEvent = 1;
      }
    }
  }
  if (!digitalRead(finalMovePin))
  {
    if (!finalEvent)
    {
      Serial.println("last_on");
      finalEvent = 1;
    }
  }
  if (digitalRead(finalMovePin))
  {
    if (finalEvent)
    {
      Serial.println("last_off");
      finalEvent = 0;
    }
  }

  // по опчереди отправляем рестарт всем башням
  if (!_dataQueue)
  {
    if (millis() - _towerTimer >= 500)
    {
      switch (_towerCounter)
      {
      case 0:
        Serial1.println("restart");
        break;
      case 1:
        Serial2.println("restart");
        break;
      case 2:
        Serial3.println("restart");
        break;
      case 3:
        mySerial.println("restart");
        _dataQueue = 1;
        break;
      }
      _towerCounter++;
      _towerTimer = millis();
    }
  }
  // опрашиваем все башни если есть что полезное шлем на сервак
  if (Serial1.available())
  {
    String buff = Serial1.readString();
    // Serial.println(buff);
    if (buff == "fltop1nmr\r\n")
    {
      Serial.println("flag1_on");
      // delay(50);
    }
    if (buff == "fltop0nmr\r\n")
    {
      Serial.println("flag1_off");
    }
    if (buff == "fl1nmr\r\n")
    {
      Serial.println("horseshoe_in");
    }
    if (buff == "fl10nmr\r\n")
    {
      Serial.println("horseshoe_off");
    }

    if (buff == "fl9nmr\r\n")
    {
      Serial.println("syber_shield");
    }
    if (buff == "fl09nmr\r\n")
    {
      Serial.println("syber_shield_off");
    }
    if (buff == "fl15nmr\r\n")
    {
      Serial.println("sword_shield");
    }
    if (buff == "fl015nmr\r\n")
    {
      Serial.println("sword_shield_off");
    }
    if (buff == "fl3nmr\r\n")
    {
      Serial.println("hummer_on");
    }
    if (buff == "fl4nmr\r\n")
    {
      Serial.println("hummer_off");
    }
  }
  if (Serial2.available())
  {
    String buff = Serial2.readString();
    // Serial.println(buff);
    if (buff == "frtop1nmr\r\n")
    {
      Serial.println("flag2_on");
    }
    if (buff == "frtop0nmr\r\n")
    {
      Serial.println("flag2_off");
    }
    if (buff == "fr2nmr\r\n")
    {
      Serial.println("broom_on");
    }
    if (buff == "fr20nmr\r\n")
    {
      Serial.println("broom_off");
    }
    if (buff == "fr4nmr\r\n")
    {
      Serial.println("start_players");
    }
    if (buff == "fr5nmr\r\n")
    {
      Serial.println("stop_players");
    }
    if (buff == "open_mine\r\n")
    {
      Serial.println("open_mine");
      _trollDoor = 0;
    }
    if (buff == "close_mine\r\n")
    {
      Serial.println("close_mine");
      _trollDoor = 1;
    }
  }

  if (Serial3.available())
  {
    char buff = Serial3.read();
    if (buff == 'f')
    {
      Serial.println("flag3_on");
    }
    if (buff == 'o')
    {
      Serial.println("flag3_off");
    }
  }
  if (mySerial.available())
  {
    String buff = mySerial.readString();
    if (buff == "rrtop1nmr\r\n")
    {
      Serial.println("flag4_on");
    }
    if (buff == "rrtop0nmr\r\n")
    {
      Serial.println("flag4_off");
    }
    if (buff == "rl1nmr\r\n")
    {
      Serial.println("feather_on");
    }
    if (buff == "rl01nmr\r\n")
    {
      Serial.println("feather_off");
    }
    if (buff == "rr3nmr\r\n")
    {
      Serial.println("egg_on");
    }
    if (buff == "rr4nmr\r\n")
    {
      Serial.println("egg_off_rest");
    }
  }

  if (Serial.available())
  {
    String buff = Serial.readString();
    if (buff == "start")
    {
      if (_trollDoor && !digitalRead(startDoorPin))
      {
        Serial.println("modalend");
        delay(100);
        for (int i = 0; i <= 50; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
          CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
          CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
        }
        FirstRoomStrip.show();
        CandleStrip.show();
        CauldronStrip.show();
        CauldronRoomStrip.show();
        memory_Led.show();
        final_Led.show();
        final_Led.clear();
        final_Led.show();
        FirstRoomStrip.setBrightness(255);
        CauldronStrip.setBrightness(255);
        // memory_Led.begin();
        memory_Led.setBrightness(255);
        // final_Led.begin();
        final_Led.setBrightness(55);
        // CauldronRoomStrip.begin();
        CauldronRoomStrip.setBrightness(255);
        for (int i = 0; i <= 50; i++)
        {
          FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
          CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
          CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
          CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
          memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
          final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
        }
        FirstRoomStrip.show();
        CandleStrip.show();
        CauldronStrip.show();
        CauldronRoomStrip.show();
        memory_Led.show();
        final_Led.show();
        final_Led.clear();
        final_Led.show();
        Serial1.println("start");
        Serial2.println("start");
        Serial3.println("start");
        mySerial.println("start");
        Serial.println("startgo");
        digitalWrite(KnockSol, LOW);

        //digitalWrite(CrimeLight, LOW);
        digitalWrite(MansardLight, LOW);
        digitalWrite(LastTowerTopLight, LOW);
        digitalWrite(LastTowerBottomLight, LOW);
        digitalWrite(BankRoomLight, LOW);
        digitalWrite(MemoryLight, LOW);
        digitalWrite(TorchLight, LOW);

        digitalWrite(BallRedLight, LOW);

        _presentTimer;
        _stages = 0;
        _present = 0;
        lightBr = 0;
        iterator = 0;
        symbolFade = 1;
        flagSalut = 1;
        _levels = 0;
        _stones = 0;
        symbolBrightness = 0;
        symbolFadeTimer = 0;
        fadeWhiteTimer = 0;
        MemoryCheckInterval;
        MemoryItem1Interval;
        MemoryItem2Interval;
        MemoryItem3Interval;
        MemoryItem4Interval;
        MemoryItemsInterval;
        voltageTimer;
        lightFlashTimer;
        rainbowCyclesPreviousMillis = 0;
        pixelsInterval = 10;
        rainbowCycles = 0;
        rainbowCycleCycles = 0;
        repeatCount = 0;
        _dataQueue = 0;
        _towerTimer = 0;
        _towerCounter = 0;
        doorEvent = 0;
        mansardEvent = 0;
        cauldronEvent = 0;
        scroll1Event = 0;
        scroll2Event = 0;
        scroll3Event = 0;
        scroll4Event = 0;
        scroll5Event = 0;
        sealEvent = 0;
        sealSpaceEvent = 0;
        finalEvent = 0;
        //----------------------------------
        // флажки состояний
        tumbStateFlag; // флажок для тумблера что бы знать состояние до уровня
        FirstFlag = 0;
        SecondFlag = 0;
        ThirdFlag = 0;
        FourFlag = 0;
        KnockState = 0;
        upHelp;
        light;
        FirstBottleTrue = 1;
        FirstBottleFalse = 1;
        SecondBottleTrue = 1;
        SecondBottleFalse = 1;
        ThirdBottleTrue = 1;
        ThirdBottleFalse = 1;
        FourBottleTrue = 1;
        FourBottleFalse = 1;
        helpFlag;
        flagSound = 1;
        FireInterval = 0;
        CauldronFireInterval = 0;
        CauldronFireMistakeInterval = 0;
        CauldronFireTrueInterval = 0;
        KnockInterval = 0;
        KnockIntervalLow = 0;
        Bottle1Timer = 0;
        Bottle2Timer = 0;
        Bottle3Timer = 0;
        Bottle4Timer = 0;
        sealSpaceTimer;
        doorDef;
        doorTimer;
        finalPresentation;
        scrollNumber = 0; // последовательность свитков
        ////////////
        level = 0; // уровни для квеста установить какой нужен в случае проверки
        Bottle = 0;
        BotScore = "";
        OwlScore = 0;
        NumKnock = 0;
        doorFlags = 1;
        flagStory = 1;
        level = 1;
      }
      else
        Serial.println("modal");
    }
    else if (buff == "open_basket_stash")
    {
      Serial2.println("fr1lck");
    }
    else if (buff == "open_shield_stash")
    {
      Serial1.println("fr1lck");
    }
    else if (buff == "restart")
    {
      _dataQueue = 0;
      _towerTimer = 0;
      _towerCounter = 0;
      doorEvent = 0;
      mansardEvent = 0;
      cauldronEvent = 0;
      scroll1Event = 0;
      scroll2Event = 0;
      scroll3Event = 0;
      scroll4Event = 0;
      scroll5Event = 0;
      sealEvent = 0;
      sealSpaceEvent = 0;
      finalEvent = 0;
      Restart();
    }
    else if (buff == "demoOn")
    {
      _dataQueue = 0;
      _towerTimer = 0;
      _towerCounter = 0;
      doorEvent = 0;
      mansardEvent = 0;
      cauldronEvent = 0;
      scroll1Event = 0;
      scroll2Event = 0;
      scroll3Event = 0;
      scroll4Event = 0;
      scroll5Event = 0;
      sealEvent = 0;
      sealSpaceEvent = 0;
      finalEvent = 0;
      Serial1.println("demo_on");
      Serial2.println("demo_on");
      delay(1000);
      Serial2.println("demo_on");
      Serial3.println("demo_on");
      mySerial.println("demo_on");
      level = 30;
    }
    else
      Unlocks(buff);
  }
}

void Restart()
{
  // Serial1.println("restart");
  // Serial2.println("restart");
  // Serial3.println("restart");
  // mySerial.println("restart");
  OpenLock(MansardDoor);
  OpenLock(PotionsRoomDoor);
  OpenLock(LibraryDoor);
  OpenLock(BankDoor);
  OpenLock(HightTowerDoor);
  OpenLock(MemoryRoomDoor);
  digitalWrite(MansardDoor, LOW);
  digitalWrite(PotionsRoomDoor, LOW);
  digitalWrite(LibraryDoor, LOW);
  digitalWrite(BankDoor, LOW);
  digitalWrite(HightTowerDoor, LOW);
  digitalWrite(MemoryRoomDoor, LOW);
  digitalWrite(BankStashDoor, LOW);
  digitalWrite(PotionsStashDoor, LOW);
  //digitalWrite(MansardStashDoor, LOW);
  digitalWrite(MemoryRoomStashDoor, LOW);
  // OpenLock(MansardStashDoor);
  // OpenLock(BankStashDoor);
  // OpenLock(MemoryRoomStashDoor);
  // OpenLock(PotionsStashDoor);
  digitalWrite(KnockSol, LOW);

  //digitalWrite(CrimeLight, LOW);
  digitalWrite(MansardLight, LOW);
  digitalWrite(LastTowerTopLight, LOW);
  digitalWrite(LastTowerBottomLight, LOW);
  digitalWrite(BankRoomLight, LOW);
  digitalWrite(MemoryLight, LOW);
  digitalWrite(TorchLight, LOW);

  digitalWrite(BallRedLight, LOW);
  FirstRoomStrip.setBrightness(255);
  CauldronStrip.setBrightness(255);
  // memory_Led.begin();
  memory_Led.setBrightness(255);
  // final_Led.begin();
  final_Led.setBrightness(55);
  // CauldronRoomStrip.begin();
  CauldronRoomStrip.setBrightness(255);
  for (int i = 0; i <= 50; i++)
  {
    FirstRoomStrip.setPixelColor(i, FirstRoomStrip.Color(0, 0, 0));
    CandleStrip.setPixelColor(i, CandleStrip.Color(0, 0, 0));
    CauldronStrip.setPixelColor(i, CauldronStrip.Color(0, 0, 0));
    CauldronRoomStrip.setPixelColor(i, CauldronRoomStrip.Color(0, 0, 0));
    memory_Led.setPixelColor(i, memory_Led.Color(0, 0, 0));
    final_Led.setPixelColor(i, final_Led.Color(0, 0, 0));
  }
  FirstRoomStrip.show();
  CandleStrip.show();
  CauldronStrip.show();
  CauldronRoomStrip.show();
  memory_Led.show();
  final_Led.show();
  _presentTimer;
  _stages = 0;
  _present = 0;
  lightBr = 0;
  //_trollDoor = 0;
  iterator = 0;
  symbolFade = 1;
  flagSalut = 1;
  _levels = 0;
  _stones = 0;
  symbolBrightness = 0;
  symbolFadeTimer = 0;
  fadeWhiteTimer = 0;
  MemoryCheckInterval;
  MemoryItem1Interval;
  MemoryItem2Interval;
  MemoryItem3Interval;
  MemoryItem4Interval;
  MemoryItemsInterval;
  voltageTimer;
  lightFlashTimer;
  rainbowCyclesPreviousMillis = 0;
  pixelsInterval = 10;
  rainbowCycles = 0;
  rainbowCycleCycles = 0;
  repeatCount = 0;

  //----------------------------------
  // флажки состояний
  tumbStateFlag; // флажок для тумблера что бы знать состояние до уровня
  FirstFlag = 0;
  SecondFlag = 0;
  ThirdFlag = 0;
  FourFlag = 0;
  KnockState = 0;
  upHelp;
  light;
  FirstBottleTrue = 1;
  FirstBottleFalse = 1;
  SecondBottleTrue = 1;
  SecondBottleFalse = 1;
  ThirdBottleTrue = 1;
  ThirdBottleFalse = 1;
  FourBottleTrue = 1;
  FourBottleFalse = 1;
  helpFlag;
  flagSound = 1;
  FireInterval = 0;
  CauldronFireInterval = 0;
  CauldronFireMistakeInterval = 0;
  CauldronFireTrueInterval = 0;
  KnockInterval = 0;
  KnockIntervalLow = 0;
  Bottle1Timer = 0;
  Bottle2Timer = 0;
  Bottle3Timer = 0;
  Bottle4Timer = 0;
  sealSpaceTimer;
  doorDef;
  doorTimer;
  finalPresentation;
  scrollNumber = 0; // последовательность свитков
  ////////////
  level = 0; // уровни для квеста установить какой нужен в случае проверки
  Bottle = 0;
  BotScore = "";
  OwlScore = 0;
  NumKnock = 0;
  doorFlags = 1;
  flagStory = 1;
  level = 25;
}
// метод для открытия дверей
void Unlocks(String buff)
{
  Serial1.println(buff);
  Serial2.println(buff);
  Serial3.println(buff);
  mySerial.println(buff);
  if (buff == "m1lck")
  { // ок
    OpenLock(MansardDoor);
  }
  if (buff == "m2lck")
  { // ок
    //OpenLock(MansardStashDoor);
  }
  if (buff == "rlb2lck")
  { // ок
    OpenLock(PotionsRoomDoor);
  }
  if (buff == "rlb8lck")
  { // рк
    OpenLock(PotionsStashDoor);
  }
  if (buff == "rrt3lck")
  { // ok
    OpenLock(LibraryDoor);
  }
  if (buff == "rlt2lck")
  { // ok
    OpenLock(BankDoor);
  }
  if (buff == "rlt3lck")
  { // ok
    OpenLock(BankStashDoor);
  }
  if (buff == "ht2lck")
  { // ok
    OpenLock(HightTowerDoor);
  }
  if (buff == "rrb7lck")
  { // ok
    OpenLock(MemoryRoomStashDoor);
  }
  if (buff == "ht4lck")
  { // ok
    OpenLock(MemoryRoomDoor);
  }
  if (buff == "open_stash")
  {
   // OpenLock(MansardStashDoor);
    OpenLock(MemoryRoomStashDoor);
    OpenLock(BankStashDoor);
    OpenLock(PotionsStashDoor);
  }
  if (buff == "demoOn")
  {
    level = 30;
  }
}
// метод для работы светодиодных шариков
void DemoBalls()
{
  digitalWrite(BallRedLight, HIGH);
  /*
  static unsigned long PWMTimer;
  static int counter1;
  static int counter2 = 254;
  static int _queue;

  if (millis() - PWMTimer >= 5) {
    if (_queue == 0) {
      counter1++;
      counter2--;
      if (counter2 == 0) _queue++;
    }
    if (_queue == 1) {
      counter1--;
      counter2++;
      if (counter1 == 0) _queue++;
    }
    if (_queue == 2) {
      counter1++;
      counter2--;
      if (counter2 == 0) {
        _queue = 0;
        counter1 = 0;
        counter2 = 254;
      }
    }
    PWMTimer = millis();
  }
  switch (_queue) {
    case 0:
      analogWrite(BallRedLight, counter1);
      analogWrite(BallGreenLight, counter2);

      break;
    case 1:
      analogWrite(BallRedLight, counter1);
      analogWrite(BallBlueLight, counter2);
      break;
    case 2:
      analogWrite(BallBlueLight, counter2);
      analogWrite(BallGreenLight, counter1);
      break;
  }
*/
}


void BasketEffect(){
  if(!snitchFlag){
    if(millis() - enemyTimer >= random(15000,30000)){
      if(!enemyFlag){
        enemyFlag = 1;
        additionalTimer = millis();
      } 
    }
    if(millis() - additionalTimer >= 5000 && enemyFlag){
      snitchFlag = 1;
      LooseSnitch();
      Serial2.println("start_basket_robot");
      return;
    }

      if(millis() - cometTimer1 >= 1000){
        interval = interval + random(-4,4);
        if(interval < 2){
          interval = 1;
        }
      cometTimer1 = millis();
    }
      
    // Проверяем, нужно ли обновлять позицию
    if (millis() - previousMillis >= interval) {
      previousMillis = millis();
      updateComet();
    }
  
    // Проверяем, нужно ли изменить направление
    if (millis() - lastDirectionChange >= random(2000, 4000)) {
      lastDirectionChange = millis();
      direction *= -1; // Меняем направление
      }
    }
    //cometTimer = millis();
}

void updateComet() {
  // Очищаем все светодиоды
  static unsigned long buttonTimer1;
  static unsigned long buttonTimer2;
  static unsigned long buttonTimer3;
  static unsigned long buttonTimer4;
  strip1.clear();
  strip2.clear();

  for(int i = 0; i < cometLength; i++) {
      int pos = cometPosition + i;
      float fade;
      if(direction<0){
         fade = 1.0 - (float)(i) / (cometLength * 0.7); 
      }
      else{
         fade = 1.0 - (float)(cometLength-i) / (cometLength * 0.7); 
      }
      
      fade = constrain(fade, 0.05, 1.0);
      
      uint32_t fadedColor;
      // Рассчитываем цвет с учетом затухания
      if(!enemyFlag){
      uint8_t r = (uint8_t)(255 * fade);
      uint8_t g = (uint8_t)(215 * fade);
      uint8_t b = 0;
       fadedColor = strip1.Color(r, g, b);
      }
      else{
        uint8_t r = (uint8_t)(255 * fade);
        uint8_t g = 0;
        uint8_t b = 0;
         fadedColor = strip1.Color(r, g, b);
      }

        if(pos < 0 && pos >= -32){
          strip2.setPixelColor(pos+65, fadedColor);
        }
        if(pos < -32 && pos >= -107){
          strip1.setPixelColor(pos+184, fadedColor);
        }
        if(pos < -107 && pos >= -140){
          strip2.setPixelColor(pos+139, fadedColor);
        }
        if(pos < -140 && pos >= -217){
          strip1.setPixelColor(pos+218, fadedColor);
        }
      
      
      
      if(pos >= 0 && pos < 78) {
        // Комет на первой ленте
        strip1.setPixelColor(pos, fadedColor);
      } 
      else if(pos >= 78 && pos < 111) {
        // Комет перешел на вторую ленту
        strip2.setPixelColor(pos-78, fadedColor);
      }
      else if(pos >= 111 && pos <185) {
        // Комет вышел за пределы второй ленты - начинаем сначала
        strip1.setPixelColor(pos-33, fadedColor);
      }
      else if(pos >= 185 && pos <217) {
        // Комет вышел за пределы второй ленты - начинаем сначала
        strip2.setPixelColor(pos-152, fadedColor);
      }
      if(pos==217){
        cometPosition = 0;
      }
      if(pos < -217){
        cometPosition = 0;
      }
    }

  // Обновляем позицию головы
  //headPosition += direction;

if(digitalReadExpander(6, board2)){
  if(!clickFlag1){
    clickFlag1 = 1;
    buttonTimer1 = millis();
    if((cometPosition >= 25 && cometPosition<=27) || (cometPosition >= -191 && cometPosition <= -188)){
      CatchSnitch();
      snitchFlag = 1;
      Serial2.println("start_basket");
      delay(1000);
      Serial2.println("start_basket");
    }
  } 
}
else{
  clickFlag1 = 0;
}

if(digitalReadExpander(5, board2)){
  if(!clickFlag2){
    clickFlag2 = 1;
    buttonTimer2 = millis();
    if((cometPosition >= 125 && cometPosition<=127) || (cometPosition >= -90 && cometPosition <= -88)){
      CatchSnitch();
      snitchFlag = 1;
      Serial2.println("start_basket");
      delay(1000);
      Serial2.println("start_basket");
    }
  } 
}
else{
  clickFlag2 = 0;
}

if(digitalReadExpander(5, board4)){
  if(!clickFlag4){
    Serial.println("Press");
    clickFlag4 = 1;
    buttonTimer4 = millis();
    if((cometPosition >= 94 && cometPosition<=96) || (cometPosition >= -121 && cometPosition <= -118)){
      CatchSnitch();
      snitchFlag = 1;
      Serial2.println("start_basket");
      delay(1000);
      Serial2.println("start_basket");
    }
  } 
}
else{
  clickFlag4 = 0;
}

  if(digitalReadExpander(6, board4)){
    if(!clickFlag3){
      clickFlag3 = 1;
      buttonTimer3 = millis();
      if((cometPosition >= 188 && cometPosition<=191) || (cometPosition >= -27 && cometPosition <= -24)){
        CatchSnitch();
        snitchFlag = 1;
        Serial2.println("start_basket");
      delay(1000);
      Serial2.println("start_basket");
      }
    } 
  }
  else{
    clickFlag3 = 0;
  }


  if(millis()-buttonTimer1<=200 && clickFlag1){
      strip1.setPixelColor(29, strip1.Color(0, 0, 255));
      strip1.show();
  }
  if(millis()-buttonTimer2<=200 && clickFlag2){
      strip1.setPixelColor(96, strip1.Color(0, 0, 255));
      strip1.show();
  }
  if(millis()-buttonTimer3<=200 && clickFlag3){
      strip2.setPixelColor(40, strip2.Color(0, 0, 255));
      strip2.show();
  }
  if(millis()-buttonTimer4<=200 && clickFlag4){
      strip2.setPixelColor(21, strip2.Color(0, 0, 255));
      strip2.show();
  }

  strip1.show();
  strip2.show();
  cometPosition += direction;
  //Serial.println(cometPosition);
}

bool digitalReadExpander(int pin, int boardNumber){
    digitalWrite(pinA, pin & 0b001);
    digitalWrite(pinB, (pin >> 1) & 0b001); 
    digitalWrite(pinC, (pin >> 2) & 0b001);
    delay(1);
    return digitalRead(boardNumber);
}

void CatchSnitch(){
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(0, 255, 0));
    strip1.setPixelColor(i, strip1.Color(0, 255, 0));
  }
  strip1.show();
  strip2.show();
  delay(200);
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(0, 0, 0));
    strip1.setPixelColor(i, strip1.Color(0, 0, 0));
  }
  strip1.show();
  strip2.show();
  delay(500);
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(0, 255, 0));
    strip1.setPixelColor(i, strip1.Color(0, 255, 0));
  }
  strip1.show();
  strip2.show();
}

void LooseSnitch(){
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(255, 0, 0));
    strip1.setPixelColor(i, strip1.Color(255, 0, 0));
  }
  strip1.show();
  strip2.show();
  delay(200);
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(0, 0, 0));
    strip1.setPixelColor(i, strip1.Color(0, 0, 0));
  }
  strip1.show();
  strip2.show();
  delay(500);
  for(int i =0;i<=160;i++){
    strip2.setPixelColor(i, strip2.Color(255, 0, 0));
    strip1.setPixelColor(i, strip1.Color(255, 0, 0));
  }
  strip1.show();
  strip2.show();
}
