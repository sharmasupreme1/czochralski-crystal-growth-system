// Crystal Growth — LCD Temperatures
// This code connects a LCD screen, 3 prong potentiometer, MAX 31855 & k-type thermocouple, and MLX90614 to obtain and display temperature readings in Celsius.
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
  // MAX31855
    // Vin -> 5V
    // GND -> common ground
    // D0 -> digital pin 3
    // CS -> digital pin 4
    // CLK -> digital pin 5
  // MLX 90614
    // Vin -> Arduino 3.3V
    // GND -> common ground
    // SCL -> digital pin 21 or SCL
    // SDA -> digital pin 20 or SDA

// ***************** Make sure to watch the wiring between the thermocouple and MAX31855 *************************
// Wiring on thermocouple is fragile due to connections to MAX 31855


// The following code defines properties for each connection to the Arduino.

// Include library for lcd screen
#include <LiquidCrystal.h>
// Download Adafruit_MLX90614 library from Sketch -> Include Library -> Manage Libraries 
#include <Adafruit_MLX90614.h>
// Download Adafruit_MAX21855 library from Sketch -> Include Library -> Manage Libraries
#include <Adafruit_MAX31855.h>

// Initialize library for lcd with the numbers of the interface pins. Can adjust to any pins on Arduino as needed. Follow connections in the LCD screen section to make sure the pins
// are connected correctly.
    // RS -> digital pin 7
    // E -> digital pin 8
    // D4-D7 -> digital pins 9-12
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// Define MAX31855 to pins on Arduino. Can adjust to any pins as needed.
  // MAX DO -> digital pin 3
#define MAXDO 3
  // MAX CS -> digial pin 4
#define MAXCS 4
  // Max CLK -> digital pin 5
#define MAXCLK 5

// Initialize the Thermocouple and connections
Adafruit_MAX31855 thermocouple(MAXCLK, MAXCS, MAXDO);

// Define/name MLX
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

void setup() {
  // Code within this section only runs once. 
  // Serial.begin(9600) initalizes the Arduino on Baud rate of 9600 for serial data transmission
  Serial.begin(9600);
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  lcd.clear(); // Clears and resets the screen to have no characters.
  lcd.print("Test"); // Prints Test on  LCD screen.
  // wait for chips to stabilize
  delay(1000); // delay message for 1 second
  // This next section of code starts up the MLX90614, Error will display if not connected correctly or internal error.
  if (!mlx.begin()) {
    lcd.print("ERROR.");
    while (1) delay(10);
  }
  // This next section of code starts up the thermocouple/MAX31855, Error will display if not connected correctly or internal error.
  if (!thermocouple.begin()) {
    lcd.print("ERROR.");
    while (1) delay(10);
  }
  lcd.print("DONE."); // If no errors, the ssreen will quickly flash DONE. 

  Serial.print("Emissivity = "); Serial.println(mlx.readEmissivity()); // This section of code reads the radiation emissivity from the sensor.
  Serial.println("================================================");
}

void loop() {
  // This is the section of the main code that runs repeatedly:
  lcd.clear(); // clears the screen
   lcd.setCursor(0, 0); // sets cursor at top left of screen
   lcd.print("Thermo C = "); // prints out Thermo C = on first line of the lcd screen
   lcd.println(thermocouple.readCelsius()); // prints out numerical value reading in Celsius from the k-type thermocouple

   lcd.setCursor(0, 1); // sets cursor at bottom left of screen
   lcd.print("MLX C = "); // prints MLX C = to second line of the lcd screen
   lcd.print(mlx.readObjectTempC()); // prints out numerical value reading from the MLX90614 in Celsius
   lcd.print("  ");

   delay(1000); // delays reading to every 1 second

}
