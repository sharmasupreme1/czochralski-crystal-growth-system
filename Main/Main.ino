// Czochralski Crystal Growth — Main Controller
// Temp sensors, stepper motor, and HX711 components work in tandem
// DC motor control, fan control, and relay control included

// This code connects: a LCD screen, potentiometer, MAX31865 & PT100 RTD sensor, MAX 31855 & k-type thermocouple, 
// and MLX90614 to obtain and display temperature readings in Celsius. The resistance of the PT sensor is obtained and displayed.
// Also, a TMC 2209 and stepper motor to an Arduino Mega for control and turning of the stepper motor. Four buttons and four 10K ohm resistors are needed.
// A DC motor and a TB6612 to the Arduino for control and turning of the DC motor.
// A 5V PWM fan control to add cooling over the DC motor. 
// AC/DC control relay added for temperature control of the hot plate and melting temperatures.
  // The hot plate will be plugged into the normally OFF slots. Make sure to plug the control relay into a power source (wall outlet)
// This requires a solderless breadboard. The potentiometer given has 3 pins. (power, ground, signal).
// The power connections needed to run the temperature drivers include USB connection from the computer to the Arduino Mega and a 5-V connection to the breadboard.
// * Do NOT connect voltage higher than 5V to barrel jack of the Arduino Mega. This can damage the board. 
// The power connections needed to run the stepper motor and driver board include USB connection from a computer or a 5V barrel-jack to the Arduino.
// An external power supply (5V-12V) is needed to power both the stepper and DC motors. Do NOT plug a external power supply (greater than 5V) directly into the Arduino! 
// The Arduino can be damaged!
// Connect the external power supply to the motor connections on the TMC 2209 and TB6612.
// ** Always double and triple check power connections before uploading and running the code!

// Wire connections to Arduino Mega are as follows:
  // LCD screen:
    // VSS -> common ground
    // VDD -> 5V
    // VO -> potentiometer signal
    // RS -> digital  7
    // RW -> common ground
    // E -> digital  8
    // Four empty spaces
    // D4-D7 -> digital pins 9-12
    // A -> 5V
    // K -> common ground

  // MAX31865 (RTD sensor)
    // VIN -> 5V
    // GND -> common ground
    // CLK -> digital  53
    // SDO -> digital  52
    // SD1 -> digital  51
    // CS -> digital  50
  
  // MAX31855 (Thermocouple sensor)
    // Vin -> 5V
    // GND -> common ground
    // D0 -> digital  36
    // CS -> digital  37
    // CLK -> digital  38
    // ***************** Make sure to watch the wiring between the thermocouple and MAX31855 *************************
    // Wiring on thermocouple is fragile due to connections to MAX 31855. Has very small wire gauge that is prone to breakage.
  
  // MLX 90614 (infrared sensor)
    // Vin -> 5V
    // GND -> common ground
    // SCL -> digital  21 or SCL
    // SDA -> digital  20 or SDA

  // HX711 (load cell amplifier)
    // VIO -> Arduino 5v
    // GND -> common ground
    // SCK -> Arduino A1
    // DATA -> Arduino A2

  // Fan connections
    // 4 Main connections: (based on wire color on fan) 
      // Black -> ground
      // Yellow -> Power (5V) ** Note: do NOT run this fan on higher than 5 volts
      // Green -> Sense/RPM ** Note: Not used in this project
      // Blue -> PWM
    // Fan to Arduino connections
      // Blue -> Pin 3 ** MUST be a PWMA 

  // Relay Connections
    // Black wire -> common ground
    // Red wire -> Arduino  49

// Power connections on TMC 2209:
  // (+) -> motor power (12V external power source)
  // (-) -> common ground with external power source

// Motor Connections (6  stepper motor):
  // 1B -> Motor  3
  // 1A -> Motor  1
  // 2A -> Motor  6
  // 2B -> Motor  4
  // Note: if motor is shaking and not turning, switch pins 3 and 4, Negative coil terminals depend on each individual stepper motor.
  // Motor pins 2 and 5 have no connections.

// TMC 2209 to Arduino Mega Connections:
  // Vdd -> 5V logic
  // GND -> common ground
  // DIR -> any digital  (This case Pin 26)
  // STEP -> any digital  (This case Pin 27)

// Button Connections:
  // Each button needs 3 connections:
    // button leg 1 -> any digital 
    // button leg 2 -> 10k ohm resistor -> common ground
    // button leg 3 -> 5V power 
  // Repeat this section four times. There are four buttons connected to digital pins 22, 23, 24, and 25 on Arduino.

// Power connections for TB6612
  // Vm -> 12 volt power supply (this is the motor power)
  // Vcc -> 5 volt on Arduino (this is the logic power for the board)
  // GND -> common ground (2 connections needed: 1 to ground on arduino and 1 to ground on 12 volt power)
  // ** Always double and triple check power connections before uploading and running the code!

// DC Motor Connections/TB6612 Connections to Arduino Mega
  // Note: DC motors only have 2 connections, the current motor has 2 distinct wires connected to differentiate between the two. One red and one black.
  // Direction of the motor clockwise vs counterclockwise can depend on how the wires are connected.
  // MOT.A -> connections to DC motor
  // DC motors only depend on power and direction signal.
  // PWMA -> Arduino  6; Should be connected to a PWM  on Arduino (Mega's PWM pins are pins 1-13)
  // INA1 -> Arduino  5
  // INA2 -> Arduino  4
  // Standby Pin
    // Allows for physical connection to stop the motor
    // STBY -> GND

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
    // RS -> digital  7
    // E -> digital  8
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

// This section speaks to Arduino about which (TMC 2209) in connected where and allows for the set up of the variable to contain a constant integer value.
// See  connections above
const int DIR = 26; // Direction 
const int STEP = 27; // Step 

// This next section explains and sets up the stepper motor steps.
// The stepper motors used in this project are 1.8 degrees, so default steps per rotation is 200. There are half-step motors that have 400 steps per revolution.
// This refers to the precise angular movements that the motor makes depending on the step angle.
// Default full step angle is 1.8 degrees, (360 degrees/1.8 = 200 steps per revolution). Set micromode to 8.
// Precision with this board can be set to 1/8, 1/16, 1/32, 1/64, up to 1/256.
const int micromode = 32; // runs at a microstep of 1/32

// The amount of steps per revolution depends on the micromode. The following sets the number of steps for one revolution
// Higher micromode allows for the motor to rotate 360 degrees with a higher revolution.
// At 1/32 micromode, it takes the motor 6400 pulses of rotation vs 1600 pulses at 1/8 microsteps
const int steps = 200 * micromode;

// This section speaks to Arduino about which button is connected to which . The wire colors tell the difference between the buttons.
const int blueButton = 22;
const int greenButton = 23;
const int yellowButton = 24;
const int stopButton = 25;
const int EN_PIN = 28;

// This section sets up the variable to read if the button has pressed.
int blueButtonState;
int greenButtonState;
int yellowButtonState;
int lastButtonState;
int stopButtonState;

// This section adds variables for timing of sensor readings for the LCD screen, temperature sensors
unsigned long lastSensorRead = 0; 
const int sensorInterval = 1500; // Update LCD/Sensors every 1.5 seconds

//********************************************
// ******** RELAY SPEED SECTION **************
//********************************************
// This section adds variables for timing of the relay, need to separate from sensor variables since this runs on seconds not microseconds.
unsigned long lastRelayToggle = 0;
const int relayInterval = 10000; // Set this to the timing as needed for the hot plate. Current time is 10 seconds on, 10 seconds off.
bool relayState = LOW; // Sets up boolean variable (LOW or HIGH) for the relay. This will switch the relay to on or off.

// This section speaks to Arduino about which  (TB6612) in connected where and allows for the set up of the variable to contain an integer value.
// See arduino  connections above
int PWMA = 6;
int INA1 = 5;
int INA2 = 4;

// This section sets up the connection to set the speed of the fan. 
int fanPin = 3;

// This section sets up the connection from Arduino to the relay
int relay = 49;

// *****************************************************************************************************************************************************************************

void setup() {
  // put your setup code here, to run once:
// Serial.begin(115200) initalizes the Arduino on Baud rate of 115200 for serial data transmission
  Serial.begin(115200);
    // Configures the following pins to read electrical signals from external components (buttons).
  pinMode(blueButton, INPUT);
  pinMode(greenButton, INPUT);
  pinMode(yellowButton, INPUT);
  pinMode(stopButton, INPUT);
  pinMode(EN_PIN, OUTPUT);
  // Configures the following pins to send electrical signals to the external components (Stepper).
  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
  // Configures the following pins to send electrical signals to the external components (DC motor).
  pinMode(PWMA, OUTPUT);
  pinMode(INA1, OUTPUT); 
  pinMode(INA2, OUTPUT); 
  pinMode(fanPin, OUTPUT);
  pinMode(relay, OUTPUT);
  delay(1500); // delays setup by 1.5 seconds to initialize readings of the pins on the stepper motor.
  // Creates a wait time of 0.1 seconds to send signals to the HX711
  while (!Serial) {
    delay(100);
  }
  hx711.begin(); // initializes the HX711 and load cell to begin tareing
  // This section prints out tareing to the serial monitor, reads 3 values and averages those values for tareing purposes.
  Serial.print("Tareing....");
  for (uint8_t t=0; t<3; t++) {
    hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
    hx711.tareA(hx711.readChannelRaw(CHAN_A_GAIN_128));
  }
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
  lcd.clear(); // clears the lcd screen before reading measured values
}

void loop() {
  // put your main code here, to run repeatedly:
// a) RELAY SECTION CONTROL
    // This section controls the relay separately from temperature sensors and motor control.
    // The first line checks for the timing, If the current time minus the relay time is greater than the interval set (10 seconds above), the code continues.
if (millis() - lastRelayToggle >= relayInterval){
  lastRelayToggle = millis(); // Resets the timer to allow for correct timing.
  relayState = !relayState;   // Flip the state (ON to OFF, or OFF to ON)
  digitalWrite(relay, relayState); // This section writes code through Arduino to turn either on or off
}
  // digitalWrite(relay, HIGH); // Turns relay on. (High is the voltage level = 1)
  // delayMicroseconds(50000); // Stay on for 10 seconds.
  // digitalWrite(relay, LOW); // Turns relay off (Low is the voltage level = 0)
  // delayMicroseconds(50000); // Stay off for 10 seconds
  // Set fan speed to off:
  analogWrite(fanPin,0);
// --- 1. MOTOR CONTROL SECTION
  // Blue Button: Manual Counter-Clockwise
  blueButtonState = digitalRead(blueButton); // This line of code reads the state of the first button:
  if (blueButtonState == HIGH) { // if button pressed -> continues through code
  // This turns on the forward light(green) on the TMC 2209 and sets the direction counterclockwise.
    digitalWrite(DIR, LOW); 
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH);
    // Delay microseconds can be adjusted depending on how fast the motor needs to turn. (Higher values = slower movement)
    delayMicroseconds(4000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW); // Motor must be turned on and off to create movement
    delayMicroseconds(4000); // microsecond delay, higher accuracy for stepper motors
  }

  // Green Button: Manual Clockwise
  greenButtonState = digitalRead(greenButton); // This line of code reads the state of the second button:
  if (greenButtonState == HIGH) { // if button pressed -> continues through code
  // This turns on the backwards light (red) on the TMC 2209 and sets the direction clockwise.
    digitalWrite(DIR, HIGH);
    // This next set of steps engages the motor to start turning clockwise.
    digitalWrite(STEP, HIGH);
    // Delay microseconds can be adjusted depending on how fast the motor needs to turn. (Higher values = slower movement)
    delayMicroseconds(4000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW); // Motor must be turned on and off to create movement
    delayMicroseconds(4000); // microsecond delay, higher accuracy for stepper motors
  }

  // Yellow Button: Toggle motor on for experiment
  yellowButtonState = digitalRead(yellowButton); // This line of code reads the state of the third button:
  // This section checks to see if the third button has been pressed and changes the variable last button state to high or "on".
  if (yellowButtonState == HIGH){
    lastButtonState = HIGH; 
  }
  
  // Stop Button: Reset Latch/ STOP motor movement
  stopButtonState = digitalRead(stopButton); // This line of code reads the state of the stop button:
  // This section checks to see if the stop button has been pressed and changes the variable last button state  to low or "off".
  // Also, will turn off the DC motor.
  if (stopButtonState == HIGH) {
    lastButtonState = LOW;
    // Code to stop the DC motor
    digitalWrite(INA1, LOW); // signal is off (LOW or 0V)
    digitalWrite(INA2, LOW); // signal is off (LOW or 0V)
    analogWrite(fanPin,0); // Sets the fan speed to 0 or off.
  }

  //****************************************************
  // ******** MOTOR AND FAN SPEED SECTION **************
  //****************************************************
  // This section of code will run if the yellow button has been pressed.
  if (lastButtonState == HIGH) { // if the variable lastButtonState was activated by the yellow button, this code proceeds
    // This turns on the backward light (red) on the TMC 2209 and sets the direction clockwise.
    digitalWrite(DIR, HIGH);
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH); 
    // Delay microseconds can be adjusted depending on how fast the motor needs to turn. (Higher values = slower movement)
    delayMicroseconds(10000); // microsecond delay, higher accuracy for stepper motors
    digitalWrite(STEP, LOW); // Motor must be turned on and off to create movement
    delayMicroseconds(10000); // microsecond delay, higher accuracy for stepper motors
    // If motor connections from left to right are black then red, and code is as follows: the motor will turn clockwise.
    // If connections are reversed or INA1 and INA2 are flipped or INA1 is set to LOW and INA2 is set to HIGH -> motor will turn counterclockwise
    digitalWrite(INA1, HIGH); // Digital output, signal is on (HIGH or 5/3.3V)
    digitalWrite(INA2, LOW); // Digital output, signal is off (LOW or 0V)
    analogWrite(PWMA, 20); // Speed 0-255// Analog output, also known as Pulse Width Modulation
    // PWM signals allow for variation of the on pulse from off (0) to always on (255)
    // This turns the fan on and sets the speed to 30%. Uses the same PWM range signal as motor above.
    analogWrite(fanPin,77);
    // Fan Speed Chart:
      // 0 = 0% or off
      // 51 = 20%
      // 102 = 40%
      // 153 = 60%
      // 204 = 80%
      // 255 = 100% or full speed
  }

  // --- 2. SENSOR & LCD SECTION (Runs only once every second)
  // This section works within a for loop -> separates from motor logic.
  // This for loop continues as long as the current time is greater than or equal to the previous recorded time
  // (aka this code will continue until manually stopped)
  if (millis() - lastSensorRead >= sensorInterval) {
    lastSensorRead = millis(); // Record the time of this update
      // 2a. READ LOAD CELL
      int32_t weightA128 = hx711.readChannelBlocking(CHAN_A_GAIN_128); // this line creates a variable for the weight reading from the load cell.
      delayMicroseconds(10); // Delays 10 microseconds to allow for HX711 to read the weight value
      //Serial.print("Weight: "); // Prints "Weight: " to the serial monitor
      Serial.print(weightA128); // Prints out the read weight variable from the load cell to the serial monitor
      Serial.print(","); // prints a ","
      delayMicroseconds(10); // Delays 10 microseconds to allow for HX711 to stabilize

    // 2b. READ SENSORS
    // This section of code creates each variable for each sensor to be uploaded to the serial monitor and LCD screen
    float tempK = thermocouple.readCelsius(); // takes the reading in Celsius from the k-type thermocouple
    float tempIR = mlx.readObjectTempC(); // takes the reading from the infared sensor (MLX90614)
    uint16_t rtd = thermo.readRTD(); // takes the reading from RTD sensor and assigns as unsigned integer
    float ratio = (float)rtd / 32768; //assigns previous value to have a decimal point and divides by ratio that calculates temperature from resistance (Ratio is given depending on if RTD 100 or 1000)
    float tempRTD = thermo.temperature(RNOMINAL, RREF); // takes the temperature reading from the RTD sensor
    float resistance = RREF * ratio; // calculation of resistance measured by the RTD sensor

    // This section updates the LCD screen to show temperature and resistance values each second
    lcd.setCursor(0, 0); // sets cursor at top left of screen
    lcd.print("Type K = "); // prints out "Type K = " on first line of the lcd screen
    lcd.print(tempK); // prints out numerical value reading in Celsius from the k-type thermocouple
    lcd.write(223); // Prints out the degree symbol
    lcd.print("C"); // Prints out "C" after degree symbol

    lcd.setCursor(0, 1); // sets cursor on the second line of the screen
    lcd.print("Infrared = "); // prints "Infrared = " to second line of the lcd screen
    lcd.print(tempIR); // prints out numerical value reading from the MLX90614 in Celsius
    lcd.write(223); // Prints out the degree symbol
    lcd.print("C");// Prints out "C" after degree symbol

    lcd.setCursor(0, 2); // sets cursor on the third line of the screen
    lcd.print("RTD Temp = "); // prints out "RTD Temp = " on the third line of the lcd screen
    lcd.print(tempRTD); // prints out numerical value reading from the RTD in Celsius
    lcd.write(223); // Prints out the degree symbol
    lcd.print("C"); // Prints out "C" after degree symbol

    lcd.setCursor(0, 3); // sets cursor on fourth line of screen
    lcd.print("R = "); // prints out "R = " on fourth line of the lcd screen
    lcd.print(resistance); // Prints out the resistance calculated from the RTD sensor
    lcd.write(244); // Ohm symbol

    // This last section prints out values for time, thermocouple temperature, infared temperature, RTD temperature, and RTD resistance to the serial monitor for data collection.
    // The first number printed out is from the load cell from above.
    // Each line looks like this: #,#,#,#,#,#
    // When using CoolTerm as the serial monitor, data gets saved and uploaded to an excel file.
    Serial.print(millis()); // prints the value for time
    Serial.print(","); // prints a ","
    Serial.print(tempK); // prints temperature value for thermocouple
    Serial.print(",");
    Serial.print(tempIR); // prints temperature value for infared sensor
    Serial.print(",");
    Serial.print(tempRTD); // prints temperature value for RTD sensor
    Serial.print(",");
    Serial.println(resistance); //prints resistance value   }   }    }
  
}}