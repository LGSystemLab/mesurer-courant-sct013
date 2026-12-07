#include 
#include "EmonLib.h"                   // Include Emon Library


// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
//const int rs = 12, en = 11, d4 = 8, d5 = 7, d6 = 6, d7 = 5;       // ARDUINO UNO
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;         // ARDUINO NANO
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

EnergyMonitor emon1;                   // Create an instance


#define TENSION 226
#define PIN_SCT013 1


void setup()  
{  
  Serial.begin(9600);
  while (!Serial);  // For Yun/Leo/Micro/Zero/...
  delay(100);
  Serial.println("\n\nLiquid Cristal detector test");

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  // Turn off the display:
  lcd.noDisplay();
  
  lcd.display();

  // Print a message to the LCD.
  lcd.print("Liquid Cristal detector test");

  lcd.setCursor(0, 1);
  // print the number of seconds since reset:
  lcd.print(millis() / 1000);  
    
  emon1.current(PIN_SCT013, 28.7);             // Current: input pin, calibration.
}

void loop()                     // run over and over again
{
  double Irms = emon1.calcIrms(1480);  // Calculate Irms only
  
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("                ");

  // Print a message to the LCD.
  lcd.setCursor(0, 0);
  lcd.print("Courant :");
  lcd.setCursor(0, 1);
  lcd.print(Irms);
  lcd.setCursor(6, 1);
  lcd.print("A");

  lcd.setCursor(9, 1);
  lcd.print(Irms*TENSION);         
  lcd.setCursor(15, 1);
  lcd.println("W");
}