#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);
const int btnminus= 2;
const int btnmid = 3;
const int btnplus = 4;

enum timerstate {
    idlestate,
    setstate,
    runningstate,
    pausedstate,
    tauntstate,
    donestate,
    stopwatchrunning,
    stopwatchpaused
};
timerstate state= idlestate;
timerstate prevstate = (timerstate)-1;

int minutes = 25;
long secondsleft = 25*60;
long stopwatchseconds = 0;

unsigned long ticktimer= 0;
unsigned long taunttimer = 0;
unsigned long minustimer = 0;
unsigned long plustimer =0;
unsigned long debouncetimer= 0;

int lastbuttonread =HIGH;
int buttonstate =HIGH;
unsigned long presstime=0;
bool holdhandled =false;

int eyepos =1;
bool isblinking= false;
unsigned long blinktimer=0;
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

const byte digitstop[10] ={1, 3, 4 ,4, 2, 7, 7, 4, 0, 0};
const byte digitsbot[10] ={2, 3,5,6, 3 ,6, 0, 3 ,0 ,6};

void loadfacechars() {
    lcd.createChar(0, teethleft);
    lcd.createChar(1, teethmid);
    lcd.createChar(2, teethright);
    lcd.createChar(3, smileleft);
    lcd.createChar(4, smilemid);
    lcd.createChar(5,smileright);
    lcd.createChar(6, flatmouth);
}
void loadtimerchars(){
    lcd.createChar(0,block);
    lcd.createChar(1, archtop);
    lcd.createChar(2, archbot);
    lcd.createChar(3, vertbar);
    lcd.createChar(4, topright);
    lcd.createChar(5, bottomleft);
    lcd.createChar(6, bottomright);
    lcd.createChar(7, topleft);
}

void renderface() {
    lcd.setCursor(0,0);
    if (isblinking){
        lcd.print(" ( -- )  ( -- ) ");
    }
    else {
        if(eyepos ==0) lcd.print(" ([]  )  ([]  ) ");
        else if(eyepos==2) lcd.print(" (  [])  (  []) ");
        else lcd.print(" ( [] )  ( [] ) ");
    }
    lcd.setCursor(0,1);
    if (mouthpos== 0){
        if(eyepos== 0){
            lcd.print("     ");
            lcd.write(0);
            lcd.write(1);
            lcd.write(1);
            lcd.write(2);
            lcd.print("       ");
        } else if(eyepos==2){
            lcd.print("       ");
            lcd.write(0);
            lcd.write(1);
            lcd.write(1);
            lcd.write(2);
            lcd.print("     ");
        }else {
            lcd.print("      ");
            lcd.write(0);
            lcd.write(1);
            lcd.write(1);
            lcd.write(2);
            lcd.print("      ");
        }
    }
    else if(mouthpos== 1) {
    if(eyepos == 0) {
      lcd.print("     ");
      lcd.write(3);
      lcd.write(4);
      lcd.write(4);
      lcd.write(5);
      lcd.print("       ");
    } else if (eyepos == 2){
      lcd.print("       ");
      lcd.write(3);
      lcd.write(4);
      lcd.write(4);
      lcd.write(5);
      lcd.print("     ");
    } else {
      lcd.print("      ");
      lcd.write(3);
      lcd.write(4);
      lcd.write(4);
      lcd.write(5);
      lcd.print("      ");
    }
  } 
  else {       //writing this is actually giving me a headacheee...LIKE BROO I HAVE TO MATCH EVERY SINGLE FREAKINGG PIXELL AHHhHH ima crsh out 
    if (eyepos == 0) {
      lcd.print("     ");
      lcd.write(6);
      lcd.write(6);
      lcd.write(6);
      lcd.write(6);
      lcd.print("       ");
    } else if (eyepos == 2) {
      lcd.print("       ");
      lcd.write(6);
      lcd.write(6);
      lcd.write(6);
      lcd.write(6);
      lcd.print("     ");
    } else {
        lcd.print("      ");
        lcd.write(6);
        lcd.write(6);
        lcd.write(6);
        lcd.write(6);
        lcd.print("      ");
    }
  }
}
void printdigit(int num, int col)
{
    lcd.setCursor(col,0); lcd.write(digitstop[num]);
    lcd.setCursor(col,1); lcd.write(digitsbot[num]);
}
void printsmallclock(long totalseconds){
    int m=(totalseconds %3600) /60;
    int s= totalseconds % 60;
    if (m < 10) lcd.print("0");
    lcd.print(m);
    lcd.print(":");
    if (s < 10) lcd.print("0");
    lcd.print(s);
}

void printbigclock(long totalseconds) {
    if(totalseconds > 359999) totalseconds = 359999;
    int hours=totalseconds/3600;
    int mins = (totalseconds % 3600) / 60;
    int secs = totalseconds % 60;
    int h1=hours / 10; int h2=hours% 10;
    int m1=mins / 10; int m2 = mins% 10;
    int s1=secs / 10; int s2 = secs % 10;
    
    lcd.setCursor(0,0);
    lcd.print("  ");
    lcd.setCursor(0,1);
    lcd.print("  ");
    lcd.setCursor(14,0);
    lcd.print("  ");
    lcd.setCursor(14,1);
    lcd.print("  ");

    printdigit(h1, 2);
    printdigit(h2, 3);

    lcd.setCursor(5,0);
    lcd.print(".");
    lcd.setCursor(5,1);
    lcd.print(".");

    printdigit(m1, 7);   //leme just copy paste ehheheheh....
    printdigit(m2, 8);

    lcd.setCursor(10,0);
    lcd.print(".");
    lcd.setCursor(10,1);
    lcd.print(".");

    printdigit(s1,12);
    printdigit(s2,13);

    lcd.setCursor(4,0); lcd.print(" ");
    lcd.setCursor(4,1); lcd.print(" ");
    lcd.setCursor(6, 0); lcd.print(" ");
    lcd.setCursor(6, 1); lcd.print(" ");
    lcd.setCursor(9, 0); lcd.print(" ");
    lcd.setCursor(9, 1); lcd.print(" ");
    lcd.setCursor(11, 0); lcd.print(" ");
    lcd.setCursor(11, 1); lcd.print(" ");
} 
void updateinterface(){
    if (state != prevstate) {
        lcd.clear();
        prevstate=state;
    }
    if (state == idlestate) {
        renderface();
    }
    else if (state == setstate) {
        printbigclock((long)minutes* 60);
    }
    else if (state == runningstate) {
        printbigclock(secondsleft);
    }
    else if (state == pausedstate){
        lcd.setCursor(0,0); lcd.print("  LOCK TF IN!   ");
        lcd.setCursor(0,1); lcd.print("  PAUSED: ");
        printsmallclock(secondsleft);
    }
    else if (state==tauntstate) {
        lcd.setCursor(0,0); lcd.print("u quit didn't u?");
        lcd.setCursor(0,1); lcd.print("  RESETTING...  ");
    }
    else if(state == donestate) {
        lcd.setCursor(0,0); lcd.print("  SESSION DONE  ");
        lcd.setCursor(0,1); lcd.print("  TAKE A BREAK  ");
    }
    else if (state == stopwatchrunning || state == stopwatchpaused) {
      printbigclock(stopwatchseconds);
    }
}
void setup(){
    lcd.init();
    lcd.backlight();
    pinMode(btnminus, INPUT_PULLUP);
    pinMode(btnmid, INPUT_PULLUP);
    pinMode(btnplus, INPUT_PULLUP);

    loadfacechars();
    lcd.clear();
    renderface();
}

void loop() {
    unsigned long now = millis();

    //to minus 5 mins
    if (digitalRead(btnminus)== LOW &&(now-minustimer >180)) {
        minustimer=now;
        if (state== idlestate) {
          loadtimerchars();
          stopwatchseconds = 0;
          state = stopwatchpaused;
          updateinterface();
        } 
        else if(state == donestate || state == tauntstate) {
          loadtimerchars();
          state = setstate;
          updateinterface();
        }
        else if (state == setstate || state == pausedstate) {
            state= setstate;
            if(minutes > 5) minutes -= 5;
            else minutes = 5;
            secondsleft = (long)minutes*60;
            updateinterface();
        }
    }       //ima just copy this for the plus too.....I AINT WRITING TS AGAIN just to change a single "+="
    
    //ik u already know from the += but yuh.....to plus 5 mins
    if (digitalRead(btnplus)== LOW &&(now-plustimer >180)) {
        plustimer=now;
        if (state== idlestate || state == donestate || state == tauntstate) {
            loadtimerchars();
            state = setstate;
            updateinterface();
        }
        else if (state == setstate || state == pausedstate) {
            state= setstate;
            if(minutes < 300) minutes += 5;  // my dumbahh copy pasted but forgot to change the plus function RAHHHHHHHH
            else minutes = 300;
            secondsleft = (long)minutes*60;
            updateinterface();
        }
        else if(state == stopwatchpaused) {
          stopwatchseconds = 0;
          updateinterface();
        }
    }
    //resume, pause and reset
    int currentread = digitalRead(btnmid);
    if (currentread != lastbuttonread){
        debouncetimer = now;
    }
    if ((now -debouncetimer) > 50) {
        if (currentread != buttonstate) {
            buttonstate = currentread;

            if(buttonstate ==LOW) {
                presstime = now;
                holdhandled = false;
            }
             if (buttonstate == HIGH &&!holdhandled) {
                if (state==idlestate || state == tauntstate || state == donestate) {
                    loadtimerchars();
                    state = setstate;
                    updateinterface();
                }
                else if (state == setstate || state == pausedstate) {
                    ticktimer = millis();
                    state= runningstate;
                    updateinterface();
                }
                else if(state == runningstate) {
                    state = pausedstate;
                    updateinterface();
                }
                else if (state == stopwatchpaused) {
                  ticktimer = millis();
                  state = stopwatchrunning;
                  updateinterface();
                }
                else if(state==stopwatchrunning) {
                  state = stopwatchpaused;
                  updateinterface();
                }
            }
        }
    }
    //for resettig
    if (buttonstate == LOW && !holdhandled){
        if(now- presstime >= 2000) {
            holdhandled = true;
            if (state == runningstate || state== pausedstate || state == setstate) {
                state= tauntstate;
                taunttimer = now;
                minutes = 25;
                secondsleft = 25 *60;
                updateinterface();
            }
            else if (state == stopwatchrunning || state == stopwatchpaused) {
              loadfacechars();
              stopwatchseconds =0;
              state= idlestate;
              prevstate = idlestate;
              lcd.clear();
              renderface();
            }
        }
    }
    lastbuttonread = currentread;

  if (state ==runningstate) {
    if (millis() - ticktimer >= 1000){
      ticktimer = millis();
      if (secondsleft > 0) {
        secondsleft--;
        updateinterface();
      } else {
        state = donestate;
        updateinterface();
      }
    }
  }
  if(state ==stopwatchrunning) {
    if (millis() - ticktimer >= 1000) {
      ticktimer = millis();
      stopwatchseconds++;
      updateinterface();
    }
  }

  if (state ==tauntstate && (millis() - taunttimer >= 3000)) {
    loadfacechars();
    state = idlestate;
    lcd.clear();
    renderface();
  }

  //idle animations
  if (state== idlestate) {
    if (!isblinking && (now - blinktimer > 3200)){
      isblinking = true;
      blinktimer = now;
      renderface();
    }
    if (isblinking && (now - blinktimer > 160)){
      isblinking = false;
      blinktimer = now;
      renderface();
    }
    if (!isblinking && (now - glancetimer > 2400)) {
      glancetimer = now;
      eyepos = random(0, 3);
      renderface();
    }

    if (mouthpos == 0 &&(now - mouthtimer > 4500)){
      mouthpos = 1;
      mouthtimer = now;
      renderface();
    } 
    else if (mouthpos == 1 && (now - mouthtimer > 2500)) {
      mouthpos = 2;
      mouthtimer = now;
      renderface();
    } 
    else if (mouthpos== 2 && (now - mouthtimer > 1000)){
      mouthpos = 0;
      mouthtimer = now;
      renderface();
    }
  }
}