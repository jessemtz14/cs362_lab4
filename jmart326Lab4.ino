// Jesse Martinez, 658653608 and jmart326
// TA : Johnathan 
// Lab 4: Photoresistor
// Description - This code takes an input from a photoresistor's pin and displays the light levels with words.
//               I determined the range of these levels by dividing the level of the read in by 186, since 
//               928 / 5 is approximately 186. This also keeps track of time without delay using millis().
//               Both of these values are printed to an LCD display.
// References - https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/
//              https://www.instructables.com/How-to-use-a-photoresistor-or-photocell-Arduino-Tu/
//              https://www.circuitbasics.com/how-to-use-photoresistors-to-detect-light-on-an-arduino/#google_vignette
//              https://www.instructables.com/Arduino-LCD-Photoresistor/

#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
int photoPin = A0;

//time variables
unsigned long previousMil = 0;
const long interval = 1000; //one second

void setup() {
  // initalize serial monotior
  pinMode(photoPin, INPUT);  //set as input device
  lcd.begin(16,2);
  lcd.setCursor(4,0);
  Serial.begin(9600);

}

void loop() {
  //current time
  unsigned long currentTime = millis();

  if(currentTime - previousMil >= interval){
    previousMil =  currentTime;

    //set light states
    int light = analogRead(photoPin);
    const char* lightLevel;


    // The analogRead function returns a value between 80-1008, so if you divide 928(range of elements) by 5(number of conditions)
    // then you get about 186. This will evenly divide the correct ranges for the light levels and then display
    // the propper light level phrase.
    // highest = 1008
    // lowest = 80
    // high - low = 928, now divide this number by 5 bc of the number of cases = 186

    switch(light / 186){ //0-1023 / 205 gives ranges 0-4
      case 0:
        lightLevel = "dark";
        break;
      case 1: 
        lightLevel = "partially dark";
        break;
      case 2: 
        lightLevel = "medium";
        break;
      case 3: 
        lightLevel = "fully lit";
        break;
      case 4:
        lightLevel = "brightly lit";
        break;
    }

    // print the light value
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("LDR:");
    lcd.setCursor(6,0);
    lcd.print(lightLevel);

    //print time
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(currentTime / 1000);
  }

  

}
