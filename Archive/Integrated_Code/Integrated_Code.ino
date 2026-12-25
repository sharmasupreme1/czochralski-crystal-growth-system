// Czochralski Crystal Growth — Integrated Code
// All components work in tandem

// This code connects: a LCD screen, potentiometer, MAX31865 & PT100 RTD sensor, MAX 31855 & k-type thermocouple, 
// and MLX90614 to obtain and display temperature readings in Celsius. The resistance of the PT sensor is obtained and displayed.
// Also, a TMC 2209 and stepper motor to an Arduino Mega for control and turning of the stepper motor. Two buttons and two 10K ohm resistors are needed.
// // This requires a solderless breadboard. The potentiometer given has 3 pins. (power, ground, signal).
// The power connections needed to run the temperature drivers include USB connection from the computer to the Arduino Mega and a 5-V connection to the Adruino Mega.
// * Do NOT connect voltage higher than 5V to barrel jack of the Arduino Mega. This can damage the board. 
// The power connections needed to run the stepper motor and driver board include USB connection from a computer or a 5V barrel-jack to the Arduino.
// An external power supply (5V-12V) is not needed to power the motor, but is recommended. Do NOT plug a external power supply (greater than 5V) directly into the Arduino! 
// The Arduino can be damaged!
// Connect the external power supply to the motor connections on the TMC 2209.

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

// Power connections on TMC 2209:
  // (+) -> motor power (12V external power source or 5V Arduino)
  // (-) -> common ground with external power source

// Motor Connections (6 pin stepper motor):
  // 1B -> Motor pin 3
  // 1A -> Motor pin 1
  // 2A -> Motor pin 6
  // 2B -> Motor pin 4
  // Note: if motor is shaking and not turning, switch pins 3 and 4, Negative coil terminals depend on each individual stepper motor.
  // Motor pins 2 and 5 have no connections.

// TMC 2209 to Arduino Mega Connections:
  // Vdd -> 5V logic
  // GND -> common ground
  // DIR -> any digital pin (This case Pin 26)
  // STEP -> any digital pin (This case Pin 27)

// Button Connections:
  // Each button needs 3 connections:
    // button leg 1 -> any digital pin
    // button leg 2 -> 10k ohm resistor -> common ground
    // button leg 3 -> 5V power 
  // Repeat this section four times. There are four buttons connected to digital pins 22, 23, 24, and 25 on Arduino.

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
// Download Adafruit_MAX31855 library
#include <Adafruit_MAX31855.h>
// Download Adafruit_HX711 library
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

// Define the pins for HX711 communication using an 8 bit integer.
const uint8_t DATA_PIN = A2; 
const uint8_t CLOCK_PIN = A1;
// This defines communication between Arduino and HX711.
Adafruit_HX711 hx711(DATA_PIN, CLOCK_PIN);

// This section speaks to Arduino about which pin in connected where and allows for the set up of the variable to contain a constant integer value.
// See pin connections above
const int DIR = 26; // Direction pin
const int STEP = 27; // Step pin

// This next section explains and sets up the stepper motor steps.
// The stepper motors used in this project are 1.8 degrees, so default steps per rotation is 200. There are half-step motors that have 400 steps per revolution.
// This refers to the precise angular movements that the motor makes depending on the step angle.
// Default full step angle is 1.8 degrees, (360 degrees/1.8 = 200 steps per revolution). Set micromode to 8.
// Precision with this board can be set to 1/8, 1/16, 1/32, 1/64, up to 1/256.
const int micromode = 32; // runs at a microstep of 1/32

// The amount of steps per revolution depends on the micromode. The following sets the number of steps for one revolution
// Higher micromode allows for the motor to rotate 360 degrees with a higher revolution.
// At 1/32 micromode, it takes the motor 3200 pulses of rotation vs 200 pulses at 1/8 microsteps
const int steps = 200 * micromode;

// This section speaks to Arduino about which button is connected to which pin. The wire colors tell the difference between the buttons.
const int blueButton = 22; // counterclockwise motion for stepper motor
const int greenButton = 23; // clockwise motion for stepper motor
const int yellowButton = 24; // start pulling counterclockwise motor (continuous movement)
const int stopButton = 25; // Stops all motor movement
const int EN_PIN = 28; // Ground connection to motor, removes current/power to motor

// This section sets up the variable to read if the button has pressed.
int blueButtonState;
int greenButtonState;
int yellowButtonState;
int lastButtonState;
int stopButtonState;

// This section creates a variable for one second interval readings for each sensor and uploads to LCD screen and serial monitor:
unsigned long lastSensorRead = 0; 
const int sensorInterval = 1000;

// *****************************************************************************************************************************************************************************

void setup() {
  // put your setup code here, to run once:
// Serial.begin(115200) initalizes the Arduino on Baud rate of 115200 for serial data transmission
  Serial.begin(115200);
    // Configures the following pins to read electrical signals from external components.
  pinMode(blueButton, INPUT);
  pinMode(greenButton, INPUT);
  pinMode(yellowButton, INPUT);
  pinMode(stopButton, INPUT);
  // Configures the following pins to send electrical signals to the external components
  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
  // Initializes start-up for HX711
  while (!Serial) {
    delay(100);
  }
  // Initializes the HX711 and tares the scale.
  // This section prints out tareing to the serial monitor, reads 3 values and averages those values for tareing purposes.
  Serial.print("Tareing....");
  for (uint8_t t=0; t<3; t++) {
    hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
    hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
  }
  delay(1500);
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

  // Section 1: MOTOR CONTROL SECTION:
  // Blue Button: Manual Counter-Clockwise
  blueButtonState = digitalRead(blueButton); // This line of code reads the state of the first button:
  if (blueButtonState == HIGH) { // if button pressed -> continues through code
    digitalWrite(DIR, LOW); // This turns on the forward light(green) on the TMC 2209 and sets the direction counterclockwise.
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
  }

  // Green Button: Manual Clockwise
  greenButtonState = digitalRead(greenButton); // This line of code reads the state of the second button:
  if (greenButtonState == HIGH) {
    digitalWrite(DIR, HIGH);// This turns on the backwards light (red) on the TMC 2209 and sets the direction clockwise.
    // This next set of steps engages the motor to start turning clockwise.
    digitalWrite(STEP, HIGH);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
  }

    // Yellow Button: Toggle motor on
  yellowButtonState = digitalRead(yellowButton); // This line of code reads the state of the third button:
    // This section checks to see if the third button has been pressed and sets up a new variable called last button state.
  if (yellowButtonState == HIGH) {
    lastButtonState = HIGH; 
  }
  
  // Stop Button: Reset Latch/ STOP motor movement
  stopButtonState = digitalRead(stopButton);
  if (stopButtonState == HIGH) {
    lastButtonState = LOW;
  }

  // This section reads the states of both the third button and the previous state of the third button. If both are true, the motor will start turning.
  if (lastButtonState == HIGH) {
    digitalWrite(DIR, LOW); // This turns on the forward light(green) on the TMC 2209 and sets the direction counterclockwise.
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW);
    delayMicroseconds(3000); // microsecond delay, higher accuracy for stepper motors
  }

  // SECTION 2: SENSOR & LCD SECTION (Runs once every second)
  // This section works within a for loop -> separates from motor logic.
  if (millis() - lastSensorRead >= sensorInterval) {
    lastSensorRead = millis(); // Record the time of this update
    // 2a. READ LOAD CELL
    int32_t weightA128 = hx711.readChannelBlocking(CHAN_A_GAIN_128);
    delayMicroseconds(10); // delays 10 microseconds to allow for HX711 to read weight value
    Serial.print("Weight: "); // Prints out Weight: to the serial monitor
    Serial.println(weightA128); // Prints out read variable to the serial monitor
    delayMicroseconds(10); // Delays 10 microseconds to allow for HX711 to stabilize

    // 2b. READ SENSORS and UPDATE LCD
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
}

