#include <wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);
const int btminus= 2;
const int btmid = 3;
const int btnplus = 4;

enum timerstate {
    idlestate,
    setstate,
    runningstate,
    pausedstate,
    tauntstate,
    donestate
};
timerstate state= idlestate;
timerstate prevstate = (timerstate)-1;

int minutes = 25;
long secondsleft = 25*60;

unsigned long ticktimer= 0;
unsigned long taunt timer = 0;
unsigned long minustimer = 0;
unsigned long plustimer =0;
unsigned long deboucetimer= 0;

int lastbuttonread =HIGH;
int buttonstate =HIGH;
unsigned long presstime=0;
bool holdhandled =false;

int evepos =1;
bool isblinking= false;
unsigned long blinktime=0;
unsigned long glancetimer=0;
int mouthpos =0;
unsigned long mouthtimer =0;

//these r the custom lcd pixels ig...thank god there was a tool for this online M SOO GLADDD
byte teethleft[8] ={B00000, B00000, B00000, B11111, B10000, B01100, B00011, B00000};
byte teethmid[8] ={B00000, B00000, B00000, B11111, B00000, B00000, B11111, B00000};
byte teethright[8]= { B00000, B00000, B00000, B11111, B00001, B00110, B11000, B00000 };
byte smileleft[8] = { B00000, B00000, B00000, B00000, B10000, B01100, B00011, B00000 };
byte smilemid[8]  ={ B00000, B00000, B00000, B00000, B00000, B00000, B11111, B00000 };
byte smileright[8]  ={ B00000, B00000, B00000, B00000, B00001, B00110, B11000, B00000 };
byte flatmouth[8]   ={ B00000, B00000, B00000, B00000, B11111, B00000, B00000, B00000 };

byte block[8] ={ B11111, B10001, B10001, B10001, B10001, B10001, B10001, B11111 };
byte archtop[8]  ={ B11111, B10001, B10001, B10001, B10001, B10001, B10001, B10001 };
byte archbot[8] ={ B10001, B10001, B10001, B10001, B10001, B10001, B10001, B11111 };
byte vertbar[8] ={ B00001, B00001, B00001, B00001, B00001, B00001, B00001, B00001 };
byte topright[8] ={ B11111, B00001, B00001, B00001, B00001, B00001, B00001, B11111 };
byte bottomleft[8]  = { B11111, B10000, B10000, B10000, B10000, B10000, B10000, B11111 };
byte bottomright[8]= { B11111, B00001, B00001, B00001, B00001, B00001, B00001, B11111 };
byte topleft[8] = { B11111, B10000, B10000, B10000, B10000, B10000, B10000, B11111 };