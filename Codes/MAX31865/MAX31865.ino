// Crystal Growth — MAX31865
// This code connects a LCD screen, 3 prong potentiometer, MAX31865 & PT100 RTD sensor.
// This requires a solderless breadboard. The potentiometer given has 3 pins. (power, ground, signal).
// The power connections needed to run this code include USB connection from the computer to the Arduino Mega and a 5-V connection to the Adruino Mega.
// Wire connections are as follows:
  // LCD screen:
    // VSS -> common ground
    // VDD -> 5V
    // VO -> potentiometer signal
    // RS -> digital pin 7
    // RW -> common ground
    // E -> digital pin 8
    // Four empty spaces
    // D4-D7 -> digital pins 9-12
    // A -> 5V
    // K -> common ground
  // MAX31865
    // VIN -> 5 V
    // GND -> common ground
    // CLK -> digital pin 53
    // SDO -> digital pin 52
    // SD1 -> digital pin 51
    // CS -> digital pin 50

// The following code defines properties for each connection to the Arduino.

// Include library for lcd screen
#include <LiquidCrystal.h>
// Download Adafruit MAX31865 library from sketch -> Include Library -> Manage Libraries
#include <Adafruit_MAX31865.h>

// Define properties of the PT100 RTD sensor:
// Value of Rref resistor
#define RREF 430.0
// Define the nominal 0-degrees-C resistance
#define RNOMINAL 100.0

// Initialize library for lcd with the numbers of the interface pins. Can adjust to any pins on Arduino as needed. Follow connections in the LCD screen section to make sure the pins
// are connected correctly.
    // RS -> digital pin 7
    // E -> digital pin 8
    // D4-D7 -> digital pins 9-12
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
// Define connections for the MAX31865. Can adjust to any digital pins on Arduino as needed. Follow connections in the MAX31865 section above to make
// sure the pins are connected correctly.
Adafruit_MAX31865 thermo = Adafruit_MAX31865(50, 51, 52, 53);

void setup() {
  // Code within this section only runs once. 
  // Serial.begin(115200) initalizes the Arduino on Baud rate of 1115200 for serial data transmission
  Serial.begin(115200);
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  lcd.clear(); // Clears and resets the screen to have no characters.
  lcd.print("Screen Test."); // Prints Test on  LCD screen.
  // wait for chips to stabilize
  delay(2500); // delay message for 2.5 seconds

  lcd.print("DONE.");
  thermo.begin(MAX31865_3WIRE);  // sets connection of MAX31865 to a 3 wired connection
}

void loop() {
  // This is the section of the main code that runs repeatedly:

  // This section assigns variables to readings taken from the PT100 sensor
  uint16_t rtd = thermo.readRTD(); // takes the reading from sensor and assigns as unsigned integer
  float ratio = rtd; // assigns previous value to have a decimal point
  ratio /= 32768; // 

  lcd.clear(); // clears the screen
  lcd.setCursor(0, 0); // sets cursor at top left of screen
  lcd.print("Resistance = "); // prints out Resistance = on first line of the lcd screen
  lcd.println(RREF*ratio,8); // reads from sensor and converts to resistance and prints to lcd screen

  lcd.setCursor(0, 1); // sets cursor at bottom left of screen
  lcd.print("Temp C = "); // prints out Temp C = on the second line of the lcd screen
  lcd.print(thermo.temperature(RNOMINAL, RREF)); // reads temperature from sensor and prints to lcd screen
  delay(1000); // delays each reading to 1 second
}
