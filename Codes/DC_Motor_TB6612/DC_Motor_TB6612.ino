// Crystal Growth — DC Motor TB6612
// This code controls the TT motor (DC motor) using the TB6612 board, Arduino Mega, and an external 12 volt power supply. The TB6612 board can run 2 DC motors or 1 stepper motor.
// This code only runs 1 DC motor.
// The Arduino Mega is powered through a USB connected to a computer.

// Power connections:
  // Note: All ground connected on board.
  // Vm -> 12 volt power supply (this is the motor power)
  // Vcc -> 5 volt on Arduino (this is the logic power for the board)
  // **** Major note: Do NOT connect Arduino to 12 volt power supply through 5 volt port. If needed, supply external power through Vin on Arduino.
  // **** Arduino Mega will burn up. Always power Arduino Mega through USB connection to computer or 5V through on-board barrel jack.
  // GND -> common ground (2 connections needed: 1 to ground on arduino and 1 to ground on 12 volt power)
  // ** Always double and triple check power connections before uploading and running the code!

// Motor Connections:
  // Note: DC motors only have 2 connections, the current motor has 2 distinct wires connected to differentiate between the two. One red and one black.
  // Direction of the motor clockwise vs counterclockwise can depend on how the wires are connected.
  // MOT.A -> connections to DC motor
  // DC motors only depend on power and direction signal.

// Arduino Pin Connections:
  // PWMA -> Arduino pin 7; Should be connected to a PWM pin on Arduino
  // INA1 -> Any Arduino pin, in this case pin 6
  // INA2 -> Any Arduino pin, in this case pin 5

// Standby Pin
  // Allows for physical connection to stop the motor
  // STBY -> GND

//**************************************************************************************************************************************************************************************

// This section speaks to Arduino about which pin in connected where and allows for the set up of the variable to contain an integer value.
// See arduino pin connections above
int PWMA = 6;
int INA1 = 7;
int INA2 = 8;

void setup() {
  // put your setup code here, to run once:
  // Configures the following pins to send electrical signals to the external components
  pinMode(PWMA, OUTPUT);
  pinMode(INA1, OUTPUT); 
  pinMode(INA2, OUTPUT); 
}

void loop() {
  // put your main code here, to run repeatedly:
  // If motor connections from left to right are black then red, and code is as follows: the motor will turn clockwise.
  // If connections are reversed or INA1 and INA2 are flipped or INA1 is set to LOW and INA2 is set to HIGH -> motor will turn counterclockwise
  digitalWrite(INA1, HIGH); // Digital output, signal is on (HIGH or 5/3.3V)
  digitalWrite(INA2, LOW); // Digital output, signal is off (LOW or 0V)
  analogWrite(PWMA, 25); // Speed 0-255// Analog output, also known as Pulse Width Modulation
  // PWM signals allow for variation of the on pulse from off (0) to always on (255)
  // PWM ~30 equals about 22 RPM, with 1:90 gearing on the DC motor
  delay(20000); // Runs motor clockwise for 20 seconds

  // Code to stop the motor
  digitalWrite(INA1, LOW); // signal is off (LOW or 0V)
  digitalWrite(INA2, LOW); // signal is off (LOW or 0V)
  delay(10000); // Delays or sets the time for the motor to be off, currently set at 10 seconds

  // Move Backward, reversed code from above, uncomment out if needed
  //digitalWrite(INA1, LOW); // Digital output, signal is off (LOW or 0V)
  //digitalWrite(INA2, HIGH); // Digital output, signal is on (HIGH or 5/3.3V)
  //analogWrite(PWMA, 30); // PWM speed of 30
  //delay(20000); // Runs the motor counterclockwise for 20 seconds

}
