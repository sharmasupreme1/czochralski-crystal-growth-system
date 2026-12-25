// Crystal Growth — Stepper Button TMC2209
// This code connects a TMC 2209 and stepper motor to an Arduino Mega for control and turning of the stepper motor. Two buttons and two 10K ohm resistors are needed.
// The power connections needed to run this code include USB connection from a computer or a 5V barrel-jack to the Arduino.
// An external power supply (5V-12V) is not needed to power the motor, but is recommended. Do NOT plug a external power supply (greater than 5V) directly into the Arduino! 
// The Arduino can be damaged!
// Connect the external power supply to the motor connections on the TMC 2209.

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

// *****************************************************************************************************************************************************************************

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
const int blueButton = 22;
const int greenButton = 23;
const int yellowButton = 24;
const int stopButton = 25;

// This section sets up the variable to read if the button has pressed.
int blueButtonState;
int greenButtonState;
int yellowButtonState;
int lastButtonState;
int stopButtonState;

void setup() {
  // put your setup code here, to run once:
  // Configures the following pins to read electrical signals from external components.
  pinMode(blueButton, INPUT);
  pinMode(greenButton, INPUT);
  pinMode(yellowButton, INPUT);
  pinMode(stopButton, INPUT);
  // Configures the following pins to send electrical signals to the external components
  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // This line of code reads the state of the first button:
  blueButtonState = digitalRead(blueButton);
  // This loop first checks to see if the button has been pressed, and if so it sends a signal to the TMC 2209.
  if (blueButtonState == HIGH){
    digitalWrite(DIR, LOW); // This turns on the forward light(green) on the TMC 2209 and sets the direction counterclockwise.
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH);
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
  // This section of the code turns the motor off when the button is not pressed.
  else{
    digitalWrite(STEP, LOW);
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
  // This line of code reads the state of the second button:
greenButtonState = digitalRead(greenButton);
// This loop first checks to see if the button has been pressed, and if so it sends a signal to the TMC 2209.
  if (greenButtonState == HIGH){
    digitalWrite(DIR, HIGH);// This turns on the backwards light (red) on the TMC 2209 and sets the direction clockwise.
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH);
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
  // This section of the code turns the motor off when the button is not pressed.
  else{
    digitalWrite(STEP, LOW);
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
  // This line of code reads the state of the third button:
  yellowButtonState = digitalRead(yellowButton);
  // This section checks to see if the third button has been pressed and sets up a new variable called last button state.
  if (yellowButtonState == HIGH){
    lastButtonState = yellowButtonState;
    }
  // This section reads the states of both the third button and the previous state of the third button. If both are true, the motor will start turning.
  if(lastButtonState == HIGH && yellowButtonState == LOW){
    digitalWrite(DIR, LOW); // This turns on the forward light(green) on the TMC 2209 and sets the direction counterclockwise.
    // This next set of steps engages the motor to start turning counterclockwise.
    digitalWrite(STEP, HIGH); 
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
  // This line of code reads the state of the fourth or stop button:
  stopButtonState = digitalRead(stopButton);
  // This loop first checks to see if the button has been pressed, and if so it sends a signal to the TMC 2209.
  if (stopButtonState == HIGH){
    lastButtonState = LOW; // sets the previous last button state to low.
    // The next steps turns of the signal to the motor. Motor will stop turning.
    digitalWrite(STEP, LOW);
    delay(2);
    digitalWrite(STEP, LOW);
    delay(2);
  }
}
