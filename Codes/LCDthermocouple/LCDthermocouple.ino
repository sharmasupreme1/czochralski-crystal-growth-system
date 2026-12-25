// Crystal Growth — LCD Thermocouple
// This code connects to MAX 31855, an LCD screen, and potentiometer to obtain and display temperature readings in Celsius from the K-type thermocouple. 
// This requires a solderless breadboard and potentiometer. The potentiometer given has 3 pins. (power, ground, signal).
// Wire connections are as follows:
  // LCD screen:
    // VSS -> ground
    // VDD -> 5V
    // VO -> potentiometer
    // RS -> digital pin 7
    // RW -> ground
    // E -> digital pin 8
    // Four empty spaces
    // D4-D7 -> digital pins 9-12
    // A -> 5V
    // K -> ground
  // MAX31855
    // Vin -> 5V
    // GND -> ground
    // D0 -> digital pin 3
    // CS -> digital pin 4
    // CLK -> digital pin 5

// ***************** Make sure to watch the wiring between the thermocouple and MAX31855 *************************

#include <SPI.h>
#include <Wire.h>
#include <LiquidCrystal.h>
// Download Adafruit_MAX21855 library from Sketch -> Include Library -> Manage Libraries
#include <Adafruit_MAX31855.h>

//This code was created using Adafruit's lcdthermocouple example using software SPI on the following digital IO pins.
#define MAXDO 3
#define MAXCS 4
#define MAXCLK 5

// Initialize the Thermocouple
Adafruit_MAX31855 thermocouple(MAXCLK, MAXCS, MAXDO);

// Initialize library for lcd with the numbers of the interface pins.
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void setup() {
  #ifndef ESP8266
    while (!Serial);     // will pause Zero, Leonardo, etc until serial console opens
  #endif
  Serial.begin(9600);
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  lcd.clear();
  lcd.print("MAX31855 test");
  // wait for MAX chip to stabilize
  delay(1000); // delay message for 1 second
  if (!thermocouple.begin()) {
    lcd.print("ERROR.");
    while (1) delay(10);
  }
  lcd.print("DONE.");

}

void loop() {
  // basic readout test, just print the current temp
   lcd.clear(); // clears the screen
   lcd.setCursor(0, 0); // sets cursor at top left of screen
   lcd.print("Int. Temp = "); // prints out Int. Temp =
   lcd.println(thermocouple.readInternal()); // prints out internal temperature of the thermocouple after the last line
   Serial.print("Int. Temp = "); // prints to the serial monitor
   Serial.println(thermocouple.readInternal()); // prints the internal temperature to the serial monitor

   double c = thermocouple.readCelsius(); // sets variable to read off celsius from thermocouple
   lcd.setCursor(0, 1); // lets cursor to second line
   if (isnan(c))
   {
     lcd.print("T/C Problem"); // prints out error if theres a problem
   }
   else
   {
     lcd.print("C = "); // prints to second line of the lcd screen
     lcd.print(c); // prints out temperature reading from thermocouple
     lcd.print("  "); // adds a space at the end
     Serial.print("Thermocouple Temp = *"); // prints to serial monitor
     Serial.println(c); // prints temperature to serial monitor
   }

   delay(1000); // allows for a reading every 1 second

}
