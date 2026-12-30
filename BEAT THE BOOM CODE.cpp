/*
=========================================================
BEAT THE BOOM - 2-STAGE BOMB DEFUSAL (HYBRID ENGINE)
99 CLASSIC RIDDLES (11 PER TIER) + 36 PROCEDURAL TEMPLATES
67 STAGE-2 WIRE CLUES (12 ORIG + 55 NEW, DIFFICULTY-SCALED)
WITH SMOOTH CUBIC EASE-OUT SR CREATIONS INTRO
=========================================================
Connections (Arduino Mega 2560):
- OLED (I2C):   SDA = 20, SCL = 21, VCC = 5V, GND = GND (0x3C)
- TM1637 Timer: CLK = 2,  DIO = 3,  VCC = 5V, GND = GND
- Buzzer:       (+) = 8,  (-) = GND
- 4x4 Keypad:   Rows = 22,23,24,25 | Cols = 26,27,28,29
- 4 Wires:      RED=30, BLUE=31, GREEN=32, YELLOW=33 (to GND)
=========================================================
*/

#include <Wire.h>
#include <avr/pgmspace.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <TM1637Display.h>
#include <Keypad.h>

// ==========================================
// PINS & HARDWARE SETTINGS
// ==========================================
#define CLK 2
#define DIO 3
#define BUZZER_PIN 8
#define RIDDLES_PER_TIER 11
#define TOTAL_WIRE_RIDDLES 67

const byte wirePins[4] = {30, 31, 32, 33}; // 30=RED, 31=BLUE, 32=GREEN, 33=YELLOW

// ==========================================
// STAGE 1: 99 CLASSIC EVERYDAY RIDDLES (PROGMEM)
// 11 Riddles per Age Group & Difficulty Tier
// (45 Original + 54 Brand-New Riddles)
// ==========================================
struct Puzzle {
  char code[7];
  char hint[72];
};

const Puzzle puzzles[3][3][RIDDLES_PER_TIER] PROGMEM = {
  // ========================================
  // AGE 1: 5-10
  // ========================================
  {
    // --- AGE 5-10: EASY (11) ---
    {
      {"123456", "Count forward\nfrom 1 to 6!"},
      {"654321", "Count backwards\nfrom 6 to 1!"},
      {"555555", "High five! Press 5\nsix times!"},
      {"111111", "Press the number 1\nsix times!"},
      {"000000", "Press zero (0)\nsix times!"},
      {"246246", "Even hops: 2, 4, 6\ntyped two times!"},
      {"135135", "Odd hops: 1, 3, 5\ntyped two times!"},
      {"333333", "Sides on a triangle\n(3), six times!"},
      {"100100", "One hundred (100)\ntyped two times!"},
      {"200200", "Two hundred (200)\ntyped two times!"},
      {"121212", "Type 1 and 2,\nthree times!"}
    },
    // --- AGE 5-10: NORMAL (11) ---
    {
      {"444444", "Wheels on a car (4),\npressed 6 times!"},
      {"102030", "Count by tens:\n10, 20, 30!"},
      {"112233", "Two 1s, two 2s,\nand two 3s!"},
      {"123123", "Type 1-2-3,\nthen 1-2-3 again!"},
      {"222222", "Wheels on a bike (2),\npressed 6 times!"},
      {"666666", "Legs on an ant (6),\npressed 6 times!"},
      {"405060", "Count by tens:\n40, 50, 60!"},
      {"321321", "Count down 3-2-1,\ntwice in a row!"},
      {"550055", "Two 5s, two 0s,\nthen two 5s!"},
      {"246800", "2, 4, 6, 8,\nthen two zeros!"},
      {"111000", "Three 1s first,\nthen three 0s!"}
    },
    // --- AGE 5-10: HARD (11) ---
    {
      {"777777", "Days in a week (7),\npressed 6 times!"},
      {"888888", "Legs on a spider (8)\npressed 6 times!"},
      {"999999", "Biggest single digit\npressed 6 times!"},
      {"123321", "Count 1-2-3 up,\nthen 3-2-1 down!"},
      {"101010", "Type 1 and 0,\nthree times!"},
      {"708090", "Count by tens:\n70, 80, 90!"},
      {"456654", "Count 4-5-6 up,\nthen 6-5-4 down!"},
      {"987789", "Count 9-8-7 down,\nthen 7-8-9 up!"},
      {"202020", "Type 20 three times\nin a row!"},
      {"330033", "Two 3s, two 0s,\nthen two 3s!"},
      {"543210", "Countdown from 5\nall the way to 0!"}
    }
  },

  // ========================================
  // AGE 2: 10-18
  // ========================================
  {
    // --- AGE 10-18: EASY (11) ---
    {
      {"100200", "Type one hundred,\nthen two hundred!"},
      {"505050", "Half of 100 (50),\ntyped three times!"},
      {"303030", "Half an hour (30),\ntyped three times!"},
      {"606060", "Minutes in an hour,\ntyped three times!"},
      {"111222", "Three 1s, then\nthree 2s!"},
      {"300400", "Type 300 first,\nthen type 400!"},
      {"700800", "Type 700 first,\nthen type 800!"},
      {"151515", "Quarter hour (15),\ntyped three times!"},
      {"454545", "Three quarters (45),\ntyped three times!"},
      {"121212", "Months in a year\n(12), three times!"},
      {"909090", "Right angle degrees\n(90), three times!"}
    },
    // --- AGE 10-18: NORMAL (11) ---
    {
      {"242424", "Hours in a day (24),\ntyped three times!"},
      {"147258", "Keypad: Col 1 down,\nthen Col 2 down!"},
      {"369258", "Keypad: Col 3 down,\nthen Col 2 down!"},
      {"200500", "Type a 200 note,\nthen a 500 note!"},
      {"987654", "Count backwards\nstarting from 9!"},
      {"741852", "Keypad: Col 1 up,\nthen Col 2 up!"},
      {"963852", "Keypad: Col 3 up,\nthen Col 2 up!"},
      {"123789", "Keypad top row,\nthen bottom row!"},
      {"180360", "Straight line (180),\nthen circle (360)!"},
      {"110120", "Emergency 110,\nthen 120!"},
      {"108112", "Ambulance 108,\nthen Helpline 112!"}
    },
    // --- AGE 10-18: HARD (11) ---
    {
      {"159357", "Draw X on keypad:\n1-5-9, then 3-5-7!"},
      {"365365", "Days in a year (365),\ntyped two times!"},
      {"122436", "1 dozen (12), 2 dozen\n(24), 3 dozen (36)!"},
      {"255075", "Count by 25s:\n25, 50, 75!"},
      {"100000", "One Lakh! (1 with\nfive zeros after)"},
      {"951753", "Reverse X on keypad:\n9-5-1, then 7-5-3!"},
      {"137955", "Keypad 4 corners\n(1,3,7,9) + two 5s!"},
      {"163264", "Double up:\n16, 32, 64!"},
      {"112244", "Double each pair:\n11, 22, 44!"},
      {"366366", "Leap year days (366)\ntyped two times!"},
      {"144169", "12 squared (144),\nthen 13 squared 169!"}
    }
  },

  // ========================================
  // AGE 3: 18+
  // ========================================
  {
    // --- AGE 18+: EASY (11) ---
    {
      {"456789", "Count forward\nstarting from 4!"},
      {"500500", "Five hundred,\ntyped two times!"},
      {"990099", "Two 9s, two 0s,\nthen two 9s!"},
      {"150150", "One hundred fifty,\ntyped two times!"},
      {"333666", "Three 3s, then\nthree 6s!"},
      {"250250", "Quarter thousand\n(250), two times!"},
      {"750750", "Seven hundred fifty\n(750), two times!"},
      {"800900", "Type 800 first,\nthen type 900!"},
      {"444888", "Three 4s, then\nthree 8s!"},
      {"101202", "Room 101, then\nRoom 202!"},
      {"600300", "Type 600 first,\nthen type 300!"}
    },
    // --- AGE 18+: NORMAL (11) ---
    {
      {"246060", "Hrs/day (24), mins/hr\n(60), secs/min (60)!"},
      {"121224", "Months/yr (12), again\n(12), hrs/day (24)!"},
      {"120000", "Noon on a clock (12),\nthen four zeros!"},
      {"202526", "Last year (2025),\nthen this year (26)!"},
      {"135791", "Odd numbers:\n1, 3, 5, 7, 9, 1!"},
      {"194750", "India independence\n1947 + Republic 50!"},
      {"196911", "Moon landing year\n1969 + Apollo 11!"},
      {"235959", "1 sec before midnight\non 24hr clock!"},
      {"000001", "1 sec after midnight\non 24hr clock!"},
      {"365024", "Days in a year (365)\n+ 0 + hrs/day (24)!"},
      {"102464", "1 KB (1024) followed\nby 64-bit (64)!"}
    },
    // --- AGE 18+: HARD (11) ---
    {
      {"313031", "Days in July (31),\nJune (30), Aug (31)!"},
      {"246810", "Even numbers:\n2, 4, 6, 8, 10!"},
      {"105010", "10, 50, 10! Common\ncurrency notes!"},
      {"100100", "A century (100),\ntyped two times!"},
      {"454545", "4 and 5, repeated\nthree times!"},
      {"314159", "First 6 digits of Pi\n(3.14159)!"},
      {"271828", "First 6 digits of\nEuler's e (2.71828)!"},
      {"112358", "Fibonacci start:\n1, 1, 2, 3, 5, 8!"},
      {"235711", "First 5 prime nos:\n2, 3, 5, 7, 11!"},
      {"282930", "Feb days (28), leap\n(29), April (30)!"},
      {"180180", "Half turn (180 deg)\ntyped two times!"}
    }
  }
};

// ==========================================
// STAGE 2: 67 SHUFFLED 4-WIRE DEFUSAL RIDDLES
// Scaled by Wire Difficulty: Easy (22), Medium (22), Hard (23)
// Wire Index: 0=RED, 1=BLUE, 2=GREEN, 3=YELLOW
// ==========================================
struct WireRiddle {
  byte diff;      // 0=Easy, 1=Medium, 2=Hard
  byte wireIndex; // 0=RED, 1=BLUE, 2=GREEN, 3=YELLOW
  char clue[72];
};

const WireRiddle wireRiddles[TOTAL_WIRE_RIDDLES] PROGMEM = {
  // --- WIRE DIFFICULTY 0: EASY (22 clues: 12 original + 10 new) ---
  {0, 0, "Color of a ripe\ntomato or STOP light!"},
  {0, 0, "Color of blood and\na fresh red rose!"},
  {0, 0, "Color of fire trucks\nand sweet apples!"},
  {0, 1, "Color of clear day\nsky and deep ocean!"},
  {0, 1, "Color of denim jeans\nand clear water!"},
  {0, 1, "Color of the sky\non a sunny day!"},
  {0, 2, "Color of fresh grass\nand tree leaves!"},
  {0, 2, "Color of a traffic\nGO signal light!"},
  {0, 2, "Color of a parrot\nand fresh spinach!"},
  {0, 3, "Color of a banana and\nthe bright sun!"},
  {0, 3, "Color of a sour lemon\nand sunflower petals!"},
  {0, 3, "Color of gold coins\nand auto-rickshaws!"},
  {0, 0, "Color of a juicy\nred strawberry!"},
  {0, 0, "Color of Santa's\nsuit and cherries!"},
  {0, 0, "Color of a red chili\nand ripe watermelon!"},
  {0, 1, "Color of a blue\nwhale & blueberries!"},
  {0, 1, "Color of a peacock's\nneck and blue ink!"},
  {0, 2, "Color of a green frog\nand fresh broccoli!"},
  {0, 2, "Color of a cucumber\nand lime skin!"},
  {0, 2, "Color of a four-leaf\nclover and peas!"},
  {0, 3, "Color of sweet corn\nand a baby duckling!"},
  {0, 3, "Color of mango pulp\nand a school bus!"},

  // --- WIRE DIFFICULTY 1: MEDIUM (22 new clues) ---
  {1, 0, "Color of Mars, the\nRed Planet!"},
  {1, 0, "Color of a ruby gem\nand a ladybug shell!"},
  {1, 0, "Color of a stop sign\nand a clay brick!"},
  {1, 0, "Color of ketchup and\na Valentine heart!"},
  {1, 0, "Top arc color of a\nrainbow in the sky!"},
  {1, 1, "Color of a sapphire\nand Earth from space!"},
  {1, 1, "Color of Facebook's\nicon and blue jeans!"},
  {1, 1, "Color of a Smurf\nand forget-me-nots!"},
  {1, 1, "Color of the deep\nsea & navy uniforms!"},
  {1, 1, "Color of a bluejay\nbird's feathers!"},
  {1, 1, "Color of Neptune,\nthe icy blue planet!"},
  {1, 2, "Color of an emerald\nand a cricket pitch!"},
  {1, 2, "Color of Hulk's skin\nand mint leaves!"},
  {1, 2, "Color of a cactus\nin the desert!"},
  {1, 2, "Color of a felt\nsnooker/pool table!"},
  {1, 2, "Color of chlorophyll\nin plant leaves!"},
  {1, 3, "Color of a canary\nbird and butter!"},
  {1, 3, "Color of a honeybee's\nbright stripes!"},
  {1, 3, "Color of a golden\nmedal and turmeric!"},
  {1, 3, "Color of a classic\nsmiling emoji face!"},
  {1, 3, "Color of a yellow\ncab in New York!"},
  {1, 3, "Color of ripe wheat\nand mustard flowers!"},

  // --- WIRE DIFFICULTY 2: HARD (23 new clues) ---
  {2, 0, "NOT grass, NOT sky,\nNOT sun -> pull it!"},
  {2, 0, "Top light on a\ntraffic signal!"},
  {2, 0, "First color of\nVIBGYOR in reverse!"},
  {2, 0, "Color of rusted\niron & ruby stones!"},
  {2, 0, "RGB: (255, 0, 0)\nPull this wire!"},
  {2, 0, "Opposite of green\non a color wheel!"},
  {2, 1, "NOT fire, NOT grass,\nNOT lemon -> pull it!"},
  {2, 1, "RGB: (0, 0, 255)\nPull this wire!"},
  {2, 1, "Mix Cyan + Magenta\nink -> pull this!"},
  {2, 1, "Middle of RGB is G;\nlast letter is ___!"},
  {2, 1, "Color of hottest\nstars & CuSO4!"},
  {2, 1, "Not a traffic light\ncolor & not yellow!"},
  {2, 2, "Mix Blue + Yellow\npaint -> pull this!"},
  {2, 2, "RGB: (0, 255, 0)\nPull this wire!"},
  {2, 2, "Bottom light on a\ntraffic signal!"},
  {2, 2, "NOT tomato, NOT sky,\nNOT banana -> pull!"},
  {2, 2, "Night-vision goggles\nglow in this color!"},
  {2, 2, "Bottom band color\nof the Indian flag!"},
  {2, 3, "Middle light on a\ntraffic signal!"},
  {2, 3, "Mix Red + Green\nlight -> pull this!"},
  {2, 3, "RGB: (255, 255, 0)\nPull this wire!"},
  {2, 3, "NOT blood, NOT ocean,\nNOT grass -> pull!"},
  {2, 3, "Color of sulfur &\nhazard warning tape!"}
};

byte deck[3][3][RIDDLES_PER_TIER];
byte deckPos[3][3];
byte wireDeck[3][24];
byte wireDeckCount[3] = {0, 0, 0};
byte wireDeckPos[3] = {24, 24, 24};

TM1637Display display(CLK, DIO);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {22, 23, 24, 25}; 
byte colPins[COLS] = {26, 27, 28, 29}; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ==========================================
// GAME VARIABLES
// ==========================================
enum State { SETUP_AGE, SETUP_DIFF, CHECK_WIRES, STARTUP, PLAYING_CODE, PLAYING_WIRE, GAME_OVER };
State gameState = SETUP_AGE;

int selectedAge = 0;   
int selectedDiff = 0;  // 0=Easy, 1=Normal/Medium, 2=Hard (controls BOTH code & wire difficulty!)
int ageTimeBonus = 0; 

char secretCode[7] = ""; 
char enteredCode[7] = "";      
byte codeIndex = 0;            
char currentHint[72] = "";

byte targetWire = 0;
char currentWireClue[72] = "";

unsigned long previousMillis = 0;
const long interval = 1000;    
int timeLeft = 0;          

// ==========================================
// FUNCTION PROTOTYPES
// ==========================================
void initDecks();
int getNextPuzzle(int age, int diff);
void generateProceduralRiddle(int age, int diff);
void loadPuzzle(int age, int diff);
void loadWireRiddle(int diff);
bool allWiresConnected();
void checkWiresBeforeStart();
void showArmedScreen();
void startWireStage();
void updateTimerDisplay();
void updateOLED();
void showWireOLED();
void explode();
void defuse();
void showHint();
void showBootLogo();
void showStudioBy();
void showSRCreations();
void showBeatTheBoom();
void resetGame();
void drawDiffMenu();
void fullReboot();
void showCredits();

// ==========================================
// INITIAL SETUP
// ==========================================
void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(wirePins[i], INPUT_PULLUP);
  }
  display.setBrightness(0x0f); 
  initDecks();
  
  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); 
  }
  
  fullReboot();
}

void initDecks() {
  for (int a = 0; a < 3; a++) {
    for (int d = 0; d < 3; d++) {
      for (int i = 0; i < RIDDLES_PER_TIER; i++) deck[a][d][i] = i;
      deckPos[a][d] = RIDDLES_PER_TIER; 
    }
  }

  for (int d = 0; d < 3; d++) wireDeckCount[d] = 0;
  for (int i = 0; i < TOTAL_WIRE_RIDDLES; i++) {
    byte d = pgm_read_byte(&wireRiddles[i].diff);
    if (d < 3 && wireDeckCount[d] < 24) {
      wireDeck[d][wireDeckCount[d]++] = i;
    }
  }
  for (int d = 0; d < 3; d++) wireDeckPos[d] = wireDeckCount[d];
}

int getNextPuzzle(int age, int diff) {
  if (deckPos[age][diff] >= RIDDLES_PER_TIER) {
    byte lastPlayed = deck[age][diff][RIDDLES_PER_TIER - 1];
    for (int i = RIDDLES_PER_TIER - 1; i > 0; i--) {
      int j = random(0, i + 1);
      byte temp = deck[age][diff][i];
      deck[age][diff][i] = deck[age][diff][j];
      deck[age][diff][j] = temp;
    }
    if (deck[age][diff][0] == lastPlayed) {
      byte temp = deck[age][diff][0];
      deck[age][diff][0] = deck[age][diff][RIDDLES_PER_TIER - 1];
      deck[age][diff][RIDDLES_PER_TIER - 1] = temp;
    }
    deckPos[age][diff] = 0;
  }
  return deck[age][diff][deckPos[age][diff]++];
}

// ==========================================
// PROCEDURAL EVERYDAY RIDDLE GENERATOR
// (36 Dynamic Templates Across All Tiers)
// ==========================================
void generateProceduralRiddle(int age, int diff) {
  int a = random(1, 10);
  int b = random(0, 10);
  while (b == a) b = random(0, 10);
  int c = random(0, 10);
  while (c == a || c == b) c = random(0, 10);
  int type = random(0, 4);

  // --- AGE 1: 5-10 ---
  if (age == 0) {
    if (diff == 0) { // EASY
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, a, a, a, a);
        snprintf(currentHint, 72, "Press the number %d\nsix times!", a);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, a, b, b, b);
        snprintf(currentHint, 72, "Press %d three times,\nthen %d three times!", a, b);
      } else if (type == 2) {
        int s = random(1, 5);
        snprintf(secretCode, 7, "%d%d%d%d%d%d", s, s+1, s+2, s+3, s+4, s+5);
        snprintf(currentHint, 72, "Count forward 6\nnumbers from %d!", s);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, a, b, a, b);
        snprintf(currentHint, 72, "Type %d and %d,\nthree times!", a, b);
      }
    } else if (diff == 1) { // NORMAL
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, b, b, c, c);
        snprintf(currentHint, 72, "Two %ds, two %ds,\nand two %ds!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, c, a, b, c);
        snprintf(currentHint, 72, "Type %d-%d-%d,\nthen %d-%d-%d again!", a, b, c, a, b, c);
      } else if (type == 2) {
        int s = random(6, 10);
        snprintf(secretCode, 7, "%d%d%d%d%d%d", s, s-1, s-2, s-3, s-4, s-5);
        snprintf(currentHint, 72, "Count backwards 6\nnumbers from %d!", s);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, a, a, b, b);
        snprintf(currentHint, 72, "Type %d four times,\nthen %d two times!", a, b);
      }
    } else { // HARD
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, c, c, b, a);
        snprintf(currentHint, 72, "Mirror it: %d-%d-%d,\nthen backwards!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, b, b, b, a);
        snprintf(currentHint, 72, "Start & end with %d,\nfour %ds in middle!", a, b);
      } else if (type == 2) {
        snprintf(secretCode, 7, "%d0%d0%d0", a, b, c);
        snprintf(currentHint, 72, "Type %d0, %d0, %d0!", a, b, c);
      } else {
        snprintf(secretCode, 7, "%d%d00%d%d", a, a, b, b);
        snprintf(currentHint, 72, "Two %ds, two zeros,\nthen two %ds!", a, b);
      }
    }
  }
  // --- AGE 2: 10-18 ---
  else if (age == 1) {
    if (diff == 0) { // EASY
      if (type == 0) {
        snprintf(secretCode, 7, "%d00%d00", a, b);
        snprintf(currentHint, 72, "Type %d00, then\ntype %d00!", a, b);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d0%d0%d0", a, a, a);
        snprintf(currentHint, 72, "Type %d0, three\ntimes in a row!", a);
      } else if (type == 2) {
        snprintf(secretCode, 7, "%d5%d5%d5", a, a, a);
        snprintf(currentHint, 72, "Type %d5, three\ntimes in a row!", a);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, a, b, b, b);
        snprintf(currentHint, 72, "Three %ds, followed\nby three %ds!", a, b);
      }
    } else if (diff == 1) { // NORMAL
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, c, a, b, c);
        snprintf(currentHint, 72, "Repeat %d-%d-%d\ntwice!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d0%d0%d0", a, b, c);
        snprintf(currentHint, 72, "Tens pattern:\n%d0, %d0, %d0!", a, b, c);
      } else if (type == 2) {
        snprintf(secretCode, 7, "%d5%d5%d5", a, b, c);
        snprintf(currentHint, 72, "Fives pattern:\n%d5, %d5, %d5!", a, b, c);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, b, b, b, a);
        snprintf(currentHint, 72, "Sandwich four %ds\nbetween two %ds!", b, a);
      }
    } else { // HARD
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, c, c, b, a);
        snprintf(currentHint, 72, "Type %d%d%d, then\ntype it backwards!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, b, c, a, a);
        snprintf(currentHint, 72, "Two %ds, then %d%d,\nthen two %ds!", a, b, c, a);
      } else if (type == 2) {
        int s = random(1, 5);
        snprintf(secretCode, 7, "%d%d%d%d%d%d", s, s+1, s+2, s+2, s+1, s);
        snprintf(currentHint, 72, "Climb 3 up from %d,\nthen climb back down!", s);
      } else {
        snprintf(secretCode, 7, "%d0%d%d0%d", a, b, a, b);
        snprintf(currentHint, 72, "Type %d-0-%d,\ntwice in a row!", a, b);
      }
    }
  }
  // --- AGE 3: 18+ ---
  else {
    if (diff == 0) { // EASY
      if (type == 0) {
        snprintf(secretCode, 7, "%d00%d00", a, b);
        snprintf(currentHint, 72, "Currency style:\n%d00 then %d00!", a, b);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d00%d%d", a, a, b, b);
        snprintf(currentHint, 72, "Pair of %ds, pair of\n0s, pair of %ds!", a, b);
      } else if (type == 2) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, a, b, a, b);
        snprintf(currentHint, 72, "Alternate %d and %d\nsix digits total!", a, b);
      } else {
        snprintf(secretCode, 7, "%d%d%d000", a, b, c);
        snprintf(currentHint, 72, "Type %d%d%d, followed\nby three zeros!", a, b, c);
      }
    } else if (diff == 1) { // NORMAL
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, b, c, c, b, a);
        snprintf(currentHint, 72, "Palindrome: %d%d%d\nthen reverse it!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d%d0%d%d0", a, b, a, b);
        snprintf(currentHint, 72, "Type %d%d0,\nrepeated twice!", a, b);
      } else if (type == 2) {
        int h = random(1, 10);
        snprintf(secretCode, 7, "0%d3000", h);
        snprintf(currentHint, 72, "Digital clock:\n0%d:30:00 (no colons)!", h);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, a, b, b, c, c);
        snprintf(currentHint, 72, "Double %d, double %d,\ndouble %d!", a, b, c);
      }
    } else { // HARD
      if (type == 0) {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", c, b, a, a, b, c);
        snprintf(currentHint, 72, "Start with %d%d%d\nbackwards, then fwd!", a, b, c);
      } else if (type == 1) {
        snprintf(secretCode, 7, "%d0000%d", a, b);
        snprintf(currentHint, 72, "Start with %d, end\nwith %d, four 0s mid!", a, b);
      } else if (type == 2) {
        int s = random(5, 10);
        snprintf(secretCode, 7, "%d%d%d%d%d%d", s, s-1, s-2, s-2, s-1, s);
        snprintf(currentHint, 72, "Drop 3 down from %d,\nthen climb back up!", s);
      } else {
        snprintf(secretCode, 7, "%d%d%d%d%d%d", a, c, b, b, c, a);
        snprintf(currentHint, 72, "Mirror: %d-%d-%d\nthen flip it!", a, c, b);
      }
    }
  }
}

void loadPuzzle(int age, int diff) {
  randomSeed(micros() ^ analogRead(A0) ^ (analogRead(A1) << 2));
  if (random(0, 2) == 0) { // 50% Classic Pool (99 riddles), 50% Procedural Engine (36 templates)
    int r = getNextPuzzle(age, diff);
    memcpy_P(secretCode, puzzles[age][diff][r].code, 7);
    memcpy_P(currentHint, puzzles[age][diff][r].hint, 72);
  } else {
    generateProceduralRiddle(age, diff);
  }
}

void loadWireRiddle(int diff) {
  randomSeed(micros() ^ analogRead(A0));
  int count = wireDeckCount[diff];
  if (wireDeckPos[diff] >= count) {
    byte lastPlayed = wireDeck[diff][count - 1];
    for (int i = count - 1; i > 0; i--) {
      int j = random(0, i + 1);
      byte temp = wireDeck[diff][i];
      wireDeck[diff][i] = wireDeck[diff][j];
      wireDeck[diff][j] = temp;
    }
    if (count > 1 && wireDeck[diff][0] == lastPlayed) {
      byte temp = wireDeck[diff][0];
      wireDeck[diff][0] = wireDeck[diff][count - 1];
      wireDeck[diff][count - 1] = temp;
    }
    wireDeckPos[diff] = 0;
  }
  byte r = wireDeck[diff][wireDeckPos[diff]++];
  targetWire = pgm_read_byte(&wireRiddles[r].wireIndex);
  memcpy_P(currentWireClue, wireRiddles[r].clue, 72);
}

// ==========================================
// BOOT SEQUENCE:
// RV UNIVERSITY -> A STUDIO BY -> SR CREATIONS (SMOOTH) -> BEAT THE BOOM
// ==========================================
void fullReboot() {
  display.clear();
  showBootLogo();
  showStudioBy();
  showSRCreations();
  showBeatTheBoom();
  resetGame(); 
}

void showBootLogo() {
  oled.clearDisplay();
  oled.setTextColor(WHITE);
  
  oled.setTextSize(4);
  oled.setCursor(40, 10);
  oled.print("R");
  oled.display();
  tone(BUZZER_PIN, 1500, 100); 
  delay(400);
  
  oled.setCursor(64, 10);
  oled.print("V");
  oled.display();
  tone(BUZZER_PIN, 1500, 100); 
  delay(600);

  oled.setTextSize(1);
  const char* uniText = "UNIVERSITY";
  int startX = 34; 
  for (int i = 0; i < 10; i++) {
    oled.setCursor(startX + (i * 6), 45); 
    oled.print(uniText[i]);
    oled.display();
    tone(BUZZER_PIN, 3000, 20); 
    delay(70);
  }
  delay(300);

  for(int x = 0; x <= 128; x += 8) {
    oled.fillRect(x, 0, 8, 64, INVERSE); 
    oled.display();
    tone(BUZZER_PIN, 1000 + (x * 10), 15); 
    delay(25);
  }
  for(int x = 120; x >= -8; x -= 8) {
    oled.fillRect(x, 0, 8, 64, INVERSE); 
    oled.display();
    tone(BUZZER_PIN, 2280 - (x * 10), 15); 
    delay(25);
  }
  delay(200);

  for (int i = 0; i < 4; i++) {
    oled.invertDisplay(true);
    tone(BUZZER_PIN, 800, 50);
    delay(100);
    oled.invertDisplay(false);
    delay(100);
  }
  
  tone(BUZZER_PIN, 2000, 500); 
  delay(800);
}

void showStudioBy() {
  oled.clearDisplay();
  oled.setTextColor(WHITE);
  oled.setTextSize(1);
  const char* txt = "A STUDIO BY";
  int startX = 31;
  for (int i = 0; i < 11; i++) {
    oled.setCursor(startX + (i * 6), 28);
    oled.print(txt[i]);
    oled.display();
    if (txt[i] != ' ') tone(BUZZER_PIN, 2400, 25);
    delay(65);
  }
  delay(650);
}

void showSRCreations() {
  oled.clearDisplay();
  oled.setTextColor(WHITE);

  // 1. Subtle energy sparks converging toward the center
  for (int f = 0; f < 16; f++) {
    int angle = f * 23;
    int dist = 48 - (f * 3);
    int x1 = 64 + (cos(angle * 0.01745) * dist);
    int y1 = 32 + (sin(angle * 0.01745) * (dist / 2));
    int x2 = 64 + (cos(angle * 0.01745) * (dist + 8));
    int y2 = 32 + (sin(angle * 0.01745) * ((dist + 8) / 2));
    oled.drawLine(x1, y1, x2, y2, WHITE);
    oled.drawPixel(random(10, 118), random(6, 58), WHITE);
    oled.display();
    tone(BUZZER_PIN, 900 + (f * 95), 18);
    delay(22);
  }
  delay(80);

  // 2. Smooth cubic ease-out slide for "S" and "R" (24 frames)
  oled.setTextSize(3);
  const int steps = 24;
  for (int i = 0; i <= steps; i++) {
    float t = (float)i / steps;
    float ease = 1.0 - pow(1.0 - t, 3.0);

    int sx = (int)(-18 + ease * (46 - (-18))); // Slides smoothly from -18 -> 46
    int sy = (int)(2   + ease * (10 - 2));     // Glides gently from 2   -> 10
    int rx = (int)(128 + ease * (64 - 128));   // Slides smoothly from 128 -> 64
    int ry = (int)(22  + ease * (10 - 22));    // Glides gently from 22  -> 10

    oled.clearDisplay();
    oled.setCursor(sx, sy);
    oled.print("S");
    oled.setCursor(rx, ry);
    oled.print("R");
    oled.display();

    tone(BUZZER_PIN, 950 + (int)(ease * 1150), 14);
    delay(16);
  }

  // Clean glow pulse on "SR" lock-in
  oled.clearDisplay();
  oled.setCursor(46, 10);
  oled.print("SR");
  oled.drawRoundRect(41, 6, 46, 29, 4, WHITE);
  oled.display();
  tone(BUZZER_PIN, 2350, 90);
  delay(110);

  oled.clearDisplay();
  oled.setCursor(46, 10);
  oled.print("SR");
  oled.display();
  delay(120);

  // 3. Smooth pixel-level upward glide for "CREATIONS" + expanding underline
  const char* srText = "CREATIONS";
  int startX = 10;
  const int glideSteps = 14;
  for (int i = 0; i <= glideSteps; i++) {
    float t = (float)i / glideSteps;
    float ease = 1.0 - pow(1.0 - t, 3.0);
    int cy = (int)(66 - ease * (66 - 40)); // Glides smoothly from y=66 -> y=40

    oled.clearDisplay();
    oled.setTextSize(3);
    oled.setCursor(46, 10);
    oled.print("SR");

    oled.setTextSize(2);
    oled.setCursor(startX, cy);
    oled.print(srText);
    oled.display();

    tone(BUZZER_PIN, 1800 + (int)(ease * 900), 14);
    delay(18);
  }

  // Smooth center-outward accent line under "CREATIONS"
  for (int halfW = 0; halfW <= 54; halfW += 4) {
    oled.drawFastHLine(64 - halfW, 58, halfW * 2, WHITE);
    oled.display();
    delay(12);
  }
  delay(420);

  // 4. Silky 2-pixel-step concentric shockwave rings expanding outward
  for (int r = 2; r <= 78; r += 2) {
    oled.drawCircle(64, 32, r, WHITE);
    oled.display();
    tone(BUZZER_PIN, 1100 + (r * 18), 12);
    delay(14);
  }
  delay(100);
  oled.clearDisplay();
  oled.display();
  delay(120);
}

void showBeatTheBoom() {
  oled.clearDisplay();
  oled.setTextColor(WHITE);

  oled.setTextSize(2);
  oled.setCursor(16, 10);
  oled.print("BEAT THE");
  oled.display();
  tone(BUZZER_PIN, 1400, 140);
  delay(350);

  oled.setTextSize(3);
  oled.setCursor(28, 34);
  oled.print("BOOM");
  oled.display();
  tone(BUZZER_PIN, 2200, 350);
  delay(450);

  for (int i = 0; i < 2; i++) {
    oled.invertDisplay(true);
    tone(BUZZER_PIN, 900, 60);
    delay(90);
    oled.invertDisplay(false);
    delay(90);
  }

  delay(900);
  oled.clearDisplay();
  oled.display();
}

// ==========================================
// 2-STAGE MENU & PRE-FLIGHT WIRE CHECK
// ==========================================
void resetGame() {
  gameState = SETUP_AGE;
  selectedAge = 0;
  selectedDiff = 0;
  ageTimeBonus = 0;
  memset(enteredCode, 0, sizeof(enteredCode));
  codeIndex = 0;
  
  oled.clearDisplay();
  oled.setTextColor(WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("STEP 1: SELECT AGE");
  oled.setCursor(0, 20);
  oled.print("1: Age 5-10  (+2 min)");
  oled.setCursor(0, 35);
  oled.print("2: Age 10-18 (+1 min)");
  oled.setCursor(0, 50);
  oled.print("3: Age 18+   (+0 min)");
  oled.display();
  
  display.clear();
}

void drawDiffMenu() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("STEP 2: DIFFICULTY");
  oled.setCursor(0, 20);
  oled.print("1:EASY (5m|Wire:Easy)");
  oled.setCursor(0, 35);
  oled.print("2:NORM (3m|Wire:Med)");
  oled.setCursor(0, 50);
  oled.print("3:HARD (2m|Wire:Hard)");
  oled.display();
}

bool allWiresConnected() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(wirePins[i]) == HIGH) return false;
  }
  return true;
}

void checkWiresBeforeStart() {
  const char* cDiff = (selectedDiff == 0) ? "EASY" : ((selectedDiff == 1) ? "NORMAL" : "HARD");
  const char* wDiff = (selectedDiff == 0) ? "EASY" : ((selectedDiff == 1) ? "MEDIUM" : "HARD");

  oled.clearDisplay();
  oled.drawRect(0, 0, 128, 64, WHITE);
  oled.setTextSize(1);
  oled.setCursor(8, 8);
  oled.print("MODE CONFIRMED:");
  oled.setCursor(8, 24);
  oled.print("CODE DIFF: ");
  oled.print(cDiff);
  oled.setCursor(8, 38);
  oled.print("WIRE DIFF: ");
  oled.print(wDiff);
  oled.display();
  delay(1100);

  if (allWiresConnected()) {
    showArmedScreen();
  } else {
    gameState = CHECK_WIRES;
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setCursor(8, 15);
    oled.print("PLUG IN ALL 4 WIRES");
    oled.setCursor(14, 32);
    oled.print("TO ARM THE BOMB!");
    oled.setCursor(4, 50);
    oled.print("R(30) B(31) G(32) Y(33)");
    oled.display();
    tone(BUZZER_PIN, 600, 200);
  }
}

void showArmedScreen() {
  gameState = STARTUP;
  oled.clearDisplay();
  
  oled.setTextColor(WHITE);
  oled.setTextSize(2); 
  oled.setCursor(5, 25);
  oled.print("BOMB ARMED");
  oled.display();
  
  tone(BUZZER_PIN, 1000, 800); 
  delay(2000); 
  
  gameState = PLAYING_CODE;
  previousMillis = millis(); 
  updateTimerDisplay();
  updateOLED(); 
}

void startWireStage() {
  loadWireRiddle(selectedDiff);
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(10, 12);
  oled.print("CODE OK!");
  oled.setTextSize(1);
  oled.setCursor(10, 42);
  oled.print("STAGE 2: PULL WIRE!");
  oled.display();
  
  tone(BUZZER_PIN, 1500, 120); delay(150);
  tone(BUZZER_PIN, 2200, 200); delay(1500);
  
  gameState = PLAYING_WIRE;
  showWireOLED();
}

// ==========================================
// MAIN GAME LOOP 
// ==========================================
void loop() {
  char key = keypad.getKey();
  
  if (key) {
    tone(BUZZER_PIN, 2000, 50); 
    
    if (key == 'B') {
      fullReboot();
      return; 
    }
    
    if (gameState == SETUP_AGE) {
      if (key == '1') { selectedAge = 0; ageTimeBonus = 120; gameState = SETUP_DIFF; drawDiffMenu(); }
      else if (key == '2') { selectedAge = 1; ageTimeBonus = 60;  gameState = SETUP_DIFF; drawDiffMenu(); }
      else if (key == '3') { selectedAge = 2; ageTimeBonus = 0;   gameState = SETUP_DIFF; drawDiffMenu(); }
    }
    else if (gameState == SETUP_DIFF) {
      if (key == '1') { selectedDiff = 0; loadPuzzle(selectedAge, 0); timeLeft = 300 + ageTimeBonus; checkWiresBeforeStart(); } 
      else if (key == '2') { selectedDiff = 1; loadPuzzle(selectedAge, 1); timeLeft = 180 + ageTimeBonus; checkWiresBeforeStart(); } 
      else if (key == '3') { selectedDiff = 2; loadPuzzle(selectedAge, 2); timeLeft = 120 + ageTimeBonus; checkWiresBeforeStart(); }
    }
    else if (gameState == PLAYING_CODE) {
      if (key == 'A') {
        showHint();
      }
      else if (key == '*' || key == '#') {
        memset(enteredCode, 0, sizeof(enteredCode));
        codeIndex = 0;
        updateOLED();
      } 
      else if (key >= '0' && key <= '9' && codeIndex < 6) {
        enteredCode[codeIndex] = key;
        codeIndex++;
        enteredCode[codeIndex] = '\0';
        updateOLED();

        if (codeIndex == 6) {
          delay(250);
          if (strcmp(enteredCode, secretCode) == 0) {
            startWireStage();
          } else {
            explode();
          }
        }
      }
    }
  }

  if (gameState == CHECK_WIRES) {
    if (allWiresConnected()) {
      delay(300);
      showArmedScreen();
    }
  }

  if (gameState == PLAYING_WIRE) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(wirePins[i]) == HIGH) {
        delay(30);
        if (digitalRead(wirePins[i]) == HIGH) {
          if (i == targetWire) {
            defuse();
          } else {
            explode();
          }
          break;
        }
      }
    }
  }

  if (gameState == PLAYING_CODE || gameState == PLAYING_WIRE) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      timeLeft--;
      updateTimerDisplay();
      tone(BUZZER_PIN, 1000, 50); 
      
      if (timeLeft <= 0) {
        explode();
      }
    }
  }
}

// ==========================================
// HELPER FUNCTIONS
// ==========================================
void updateTimerDisplay() {
  int minutes = timeLeft / 60;
  int seconds = timeLeft % 60;
  int displayTime = (minutes * 100) + seconds;
  display.showNumberDecEx(displayTime, 0b01000000, true); 
}

void updateOLED() {
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 5);
  oled.print("CODE (6d):");
  
  oled.setCursor(0, 28);
  for (int i = 0; i < 6; i++) {
    if (i < codeIndex) oled.print(enteredCode[i]);
    else oled.print("_");
    oled.print(" ");
  }
  
  oled.setTextSize(1);
  oled.setCursor(0, 54);
  oled.print("*/#=CLR    A=RIDDLE");
  oled.display();
}

void showWireOLED() {
  const char* wDiff = (selectedDiff == 0) ? "EASY" : ((selectedDiff == 1) ? "MEDIUM" : "HARD");
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("WIRE [");
  oled.print(wDiff);
  oled.print("]: PULL 1!");
  oled.setCursor(0, 16);
  oled.print(currentWireClue);
  oled.display();
}

void explode() {
  gameState = GAME_OVER;
  display.showNumberDecEx(0, 0b01000000, true);
  tone(BUZZER_PIN, 100, 3000); 

  for(int i=0; i<64; i+=4) {
    oled.clearDisplay();
    oled.drawCircle(64, 32, i, WHITE);
    oled.fillCircle(64, 32, i-2, WHITE);
    oled.display();
    delay(15);
  }

  for(int i=0; i<6; i++) {
    oled.invertDisplay(true); delay(40);
    oled.invertDisplay(false); delay(40);
  }
  
  oled.clearDisplay();
  oled.setTextSize(3);
  oled.setCursor(20, 20);
  oled.print("BOOM!");
  oled.display();

  delay(4500);
  showCredits();
}

void defuse() {
  gameState = GAME_OVER;
  
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(15, 20);
  oled.print("DEFUSED!");
  oled.display();
  
  tone(BUZZER_PIN, 1000, 150); delay(200);
  tone(BUZZER_PIN, 1500, 150); delay(200);
  tone(BUZZER_PIN, 2000, 400); 
  
  delay(3700); 
  showCredits();
}

void showCredits() {
  oled.setTextSize(1);
  oled.setTextColor(WHITE);
  
  for (int y = 64; y >= -10; y -= 2) {
    oled.clearDisplay();
    oled.setCursor(34, y); oled.print("Sohan Raaj");
    oled.setCursor(28, y + 15); oled.print("Yashaswini N");
    oled.setCursor(46, y + 30); oled.print("Pathan");
    oled.setCursor(46, y + 45); oled.print("Skanda");
    oled.setCursor(22, y + 60); oled.print("Yashaswini M K");
    oled.display();
    delay(50);
  }
  
  delay(3000); 
  
  oled.clearDisplay();
  oled.setCursor(5, 30);
  oled.print("Press 'B' to Restart");
  oled.display();
}

void showHint() {
  oled.clearDisplay();
  oled.setTextSize(1); 
  oled.setCursor(0, 0);
  oled.print("RIDDLE:");
  oled.setCursor(0, 16);
  oled.print(currentHint); 
  oled.display();
  delay(6000); 
  
  updateOLED(); 
}