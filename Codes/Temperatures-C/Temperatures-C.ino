// Crystal Growth — Temperatures
// This code connects a LCD screen, potentiometer, MAX31865 & PT100 RTD sensor, MAX 31855 & k-type thermocouple, 
// and MLX90614 to obtain and display temperature readings in Celsius. The resistance of the PT sensor is obtained and displayed.
// This requires a solderless breadboard. The potentiometer given has 3 pins. (power, ground, signal).
// The power connections needed to run this code include USB connection from the computer to the Arduino Mega and a 5-V connection to the Adruino Mega.
// * Do NOT connect voltage higher than 5V to barrel jack of the Arduino Mega. This can damage the board.

// Wire connections to Arduino Mega are as follows:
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

  // MAX31865 (RTD sensor)
    // VIN -> 5V
    // GND -> common ground
    // CLK -> digital pin 53
    // SDO -> digital pin 52
    // SD1 -> digital pin 51
    // CS -> digital pin 50
  
  // MAX31855 (Thermocouple sensor)
    // Vin -> 5V
    // GND -> common ground
    // D0 -> digital pin 36
    // CS -> digital pin 37
    // CLK -> digital pin 38
    // ***************** Make sure to watch the wiring between the thermocouple and MAX31855 *************************
    // Wiring on thermocouple is fragile due to connections to MAX 31855. Has very small wire gauge that is prone to breakage.
  
  // MLX 90614 (infrared sensor)
    // Vin -> Arduino 3.3V
    // GND -> common ground
    // SCL -> digital pin 21 or SCL
    // SDA -> digital pin 20 or SDA

// *********************************************************************************************************************************************************************************
// The following code defines properties for each connection to the Arduino.

// This section explains which libraries are needed:
// If using Arduino IDE -> use library manager on left side of screen
//                   or -> sketch -> Include Library -> Manage Libraries
//                   or -> ctrl + shift + i
// Include library for lcd screen
#include <LiquidCrystal.h>
// Download Adafruit MAX31865 library
#include <Adafruit_MAX31865.h>
// Download Adafruit_MLX90614 library
#include <Adafruit_MLX90614.h>
// Download Adafruit_MAX21855 library
#include <Adafruit_MAX31855.h>

#include <Adafruit_HX711.h>

// Initialize library for lcd with the numbers of the interface pins. Can adjust to any pins on Arduino as needed. Follow connections in the LCD screen section to make sure the pins
// are connected correctly.
    // RS -> digital pin 7
    // E -> digital pin 8
    // D4-D7 -> digital pins 9-12
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// Define connections for the MAX31865 (RTD sensor). Can adjust to any digital pins on Arduino as needed. Follow connections in the MAX31865 section above to make
// sure the pins are connected correctly.
Adafruit_MAX31865 thermo = Adafruit_MAX31865(50, 51, 52, 53);
// Define properties of the PT100 RTD sensor:
// Since we are using PT100 -> 430 ohm 0.1% resistor
// Value of Rref resistor
#define RREF 430.0
// Define the nominal 0-degrees-C resistance
#define RNOMINAL 100.0

// Define MAX31855 (thermocouple) to pins on Arduino. Can adjust to any pins as needed. Follow connections in the MAX31855 section above to make sure pins are connected
// correctly.
#define MAXDO 36
#define MAXCS 37
#define MAXCLK 38
// Initialize the Thermocouple and connections
Adafruit_MAX31855 thermocouple(MAXCLK, MAXCS, MAXDO);

// Define/name infrared sensor. Pins do not need to be defined unless moved from SDA and SCL.
Adafruit_MLX90614 mlx = Adafruit_MLX90614();


const uint8_t DATA_PIN = A2; 
const uint8_t CLOCK_PIN = A1;
Adafruit_HX711 hx711(DATA_PIN, CLOCK_PIN);

void setup() {
  // put your setup code here, to run once:
// Serial.begin(115200) initalizes the Arduino on Baud rate of 115200 for serial data transmission
  Serial.begin(115200);
  // delay(1500);
  //   hx711.begin();
  // // while (!Serial) {
  // //   delay(100);
  // // }
  // // read and toss 3 values each
  // Serial.print("Tareing....");
  // for (uint8_t t=0; t<3; t++) {
  //   hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
  //   hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
  // }
    // wait for serial port to connect. Needed for native USB port only
  lcd.clear(); // Clears and resets the screen to have no characters.
  // set up the LCD's number of columns and rows:
  lcd.begin(20, 4);
  lcd.print("Screen Test."); // Prints Test on  LCD screen.
  // wait for chips to stabilize
  delay(1500); // delay message for 1.5 seconds
 // This next section of code starts up the MLX90614, Error will display if not connected correctly or internal error.
  if (!mlx.begin()) {
    lcd.print("ERROR MLX.");
    while (1) delay(10);
  }
  // This next section of code starts up the thermocouple/MAX31855, Error will display if not connected correctly or internal error.
  if (!thermocouple.begin()) {
    lcd.print("ERROR THERM.");
    while (1) delay(10);
  }
  lcd.print("DONE.");
  thermo.begin(MAX31865_3WIRE);  // sets connection of MAX31865 to a 3 wired connection
  lcd.print("Emissivity = "); lcd.print(mlx.readEmissivity()); // This section of code reads the radiation emissivity from the sensor.
  lcd.clear();
}

void loop() {
  // put your main code here, to run repeatedly:
  // int32_t weightA128 = hx711.readChannelBlocking(CHAN_A_GAIN_128);
  // delay(10);
  // Serial.print("Channel A (Gain 128): ");
  // Serial.println(weightA128);
  // delay(50);
  lcd.setCursor(0, 0); // sets cursor at top left of screen
  lcd.print("Type K = "); // prints out Type K = on first line of the lcd screen
  lcd.print(thermocouple.readCelsius() ); // prints out numerical value reading in Celsius from the k-type thermocouple
  lcd.write(223); // degree symbol
  lcd.print("C"); // Prints out C after the degree symbol

  lcd.setCursor(0, 1); // sets cursor on second line of screen
  lcd.print("Infrared = "); // prints Infrared = to second line of the lcd screen
  lcd.print(mlx.readObjectTempC() ); // prints out numerical value reading from the MLX90614 in Celsius
  lcd.write(223); // degree symbol
  lcd.print("C"); // Prints out C after the degree symbol

  // This section assigns variables to readings taken from the PT100 sensor
  uint16_t rtd = thermo.readRTD(); // takes the reading from sensor and assigns as unsigned integer
  float ratio = rtd; // assigns previous value to have a decimal point
  ratio /= 32768; // ratio used to calculate temperature from resistance

  lcd.setCursor(0, 2); // sets cursor at bottom left of screen
  lcd.print("RTD Temp = "); // prints out RTD Temp = on the third line of the lcd screen
  lcd.print(thermo.temperature(RNOMINAL, RREF) ); // reads temperature from sensor and prints to lcd screen
  lcd.write(223);
  lcd.print("C");

  lcd.setCursor(0, 3); // sets cursor on fourth line of screen
  lcd.print("R = "); // prints out R = on fourth line of the lcd screen
  lcd.print(RREF*ratio); // reads from sensor and converts to resistance and prints to lcd screen
  lcd.write(244); // Ohm symbol

  delay(1000); // delays each reading to 1 second

  // This section prints all values to the serial monitor and to CoolTerm for data collection and saving:
  Serial.print(millis());
  Serial.print(",");
  Serial.print(thermocouple.readCelsius());
  Serial.print(",");
  Serial.print(mlx.readObjectTempC());
  Serial.print(",");
  Serial.print(thermo.temperature(RNOMINAL, RREF));
  Serial.print(",");
  Serial.println(RREF*ratio);

}
