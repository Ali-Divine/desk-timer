### Desk Timer

[![Simulate in Wokwi](https://img.shields.io/badge/Wokwi-Simulate%20Online-059669?style=for-the-badge&logo=espressif&logoColor=white)](https://wokwi.com/projects/482612891149174785)

I cleaned my drawer today and what i found was an old arduino UNO i bought in 2024....so i thought wy not make a desk timer out of it.....so yuh PRESENTING THE DESK TIMER :3

## Pin Layout
### I2C 16x2 LCD Display 
* arduino pin(5V) -> LCD pin(VCC)
* arduino pin(GND) -> LCD pin(GND)
* arduino pin(A4) -> LCD pin(SDA)
* arduino pin(A5) -> LCD pin(SCL)

### Minus Button (-5m)
* arduino pin(D2) -> button pin(Leg 1)
* arduino pin(GND) -> button pin(Leg 2)

### Center Button (Play / Pause / Reset)
* arduino pin(D3) -> button pin(Leg 1)
* arduino pin(GND) -> button pin(Leg 2)

### Plus Button (+5m)
* arduino pin(D4) -> button pin(Leg 1)
* arduino pin(GND) -> button pin(Leg 2)

NOTE: i used "INPUT_PULLUP" so no resistors r needed for this project....what else would u expect me to do buy em at 2 am??

## How to use
* power the arduino first....i have to explain this too FAHHHHH
* the idle screen will appear, and yess i tried my best to make it feel like a desk assistant too lol
### Timer
* to set to the timer mode u  first click on the right button.......then to decrease time by 5 mins click left button, to increase by 5 mins click the right button
* when u hv set the time click the center button to start the time...
* to pause the time click the center button again
### Stopwatch
* to set to stopwatch mode u first click on the left button
* to start click the center button
* clikc the center button again to pause
* to reset stopwatch without going to idle screen press the right button.......(forgot to add this before lol)
### Reset
* if u really wanna QUITTT......hold the center button for 2 seconds to reset
* wait for the timer to judge you.....MWHAHAHAHAHHAHA

## CAD 
* 3D files r in the CAD folder
* i have included screenshots, step and stl files
* so tbh i dont have a 3D printer so ima be making the case with maybe metal wire or with wood.......u can use the files if u have a 3D printer
* enjoyyy
## IRL build
* I made the project, recorded it with lapse and synced it
* The files below r from the build
* I used metal wire to form the casing giving it the scrapped look i was going for.
* bending the wires was the hardest task but everything worked out well
* Lapse Link -> https://lapse.hackclub.com/timelapse/fbl2IcXL8sW1

<img width="522" height="314" alt="Screenshot 2026-12-08 165910" src="https://github.com/user-attachments/assets/e2110e2a-ad89-4715-8aca-c4e00060bccb" />



https://github.com/user-attachments/assets/c51065b6-7bba-4133-b6ae-64cade1caf3a



ermm ig this is all for now thank youu berry munch!
