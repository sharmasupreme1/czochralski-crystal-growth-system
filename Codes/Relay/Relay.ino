// Crystal Growth — Relay
// This code controls the AC/DC control relay. The object that needs to be turned on/off depending on time gets plugged into the normally off. 
// The arduino or whole project would get plugged into the always on.
// Make sure to plug the control relay into a power source (wall outlet)

// Connect ground from relay to ground on Arduino. Connect Red wire from relay to set pin below.
int relay = 49; // Tells Arduino that the relay is connected to set pin.

void setup() {
  pinMode(relay,OUTPUT); // Initializes pin as output. 
}

void loop() {
  digitalWrite(relay, HIGH); // Turns relay on. (High is the voltage level = 1)
  delay(10000); // Stay on for 10 seconds.
  digitalWrite(relay, LOW); // Turns relay off (Low is the voltage level = 0)
  delay(10000); // Stay off for 10 seconds
}
