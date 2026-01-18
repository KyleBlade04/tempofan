/**
 * L298N Force-On Test (No Sensor)
 * 
 * Use this to check if your fan/driver is working at all.
 * It will simply try to spin the fan at 100% speed forever.
 */

const int ENA = 5; // D1
const int IN1 = 4; // D2
const int IN2 = 0; // D3

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  Serial.println("FORCE ON TEST START");
  
  // Set direction
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  
  // Set full speed
  analogWrite(ENA, 255);
}

void loop() {
  Serial.println("Attempting to spin fan at 100%...");
  delay(2000);
}
