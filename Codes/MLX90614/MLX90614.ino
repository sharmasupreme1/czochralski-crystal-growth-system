// Crystal Growth — MLX90614
// This code controls the MLX90614 infrared temperature sensor. This code gives ambient and object temperature in both Fahrenheit and Celsius.
// Connect Vin from MLX to Arduino 3.3V. Connect ground from MLX to ground on Arduino.
// Connect SCL on MLX to SCL or pin 21 on mega.
// Connect SDA from MLX to SDA or pin 20 on mega. 

// Download Adafruit_MLX90614 library from Sketch -> Include Library -> Manage Libraries
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614(); // Naming the MLX

void setup() {
  Serial.begin(9600);
  while (!Serial); 
  // This section of code checks to see if the sensor is wired correctly. If wired correctly, the code continues on.
  Serial.println("MLX90614 test");
  if (!mlx.begin()){
    Serial.println("Error connecting to MLX sensor. Check wiring.");
    while(1);
  };

  Serial.print("Emissivity = "); Serial.println(mlx.readEmissivity()); // This section of code reads the radiation emissivity from the sensor
  Serial.println("================================================");

}

void loop() {
  Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempC()); // This reads the ambient temperature from the sensor.
  Serial.print("*C\tObject = "); Serial.print(mlx.readObjectTempC()); Serial.println("*C"); // Prints out temperature in Fahrenheit and Celsius.
  Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempF()); // Reads the temperature of the object the sensor is pointed at.
  Serial.print("*F\tObject = "); Serial.print(mlx.readObjectTempF()); Serial.println("*F"); // Prints out temperature in Fahrenheit and Celsius.

  Serial.println(); // Moves to the next line.
  delay(500); // Delays the code by 0.5 seconds. Allows for reading of temperatures every 0.5 second.

}
