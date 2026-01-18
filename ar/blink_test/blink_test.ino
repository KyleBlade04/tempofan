/**
 * Blink Test for ESP8266
 * 
 * This is a simple sketch to verify that your ESP8266 is working and 
 * that you can successfully upload code to it.
 * 
 * The onboard LED should blink every 1 second.
 */

#ifndef LED_BUILTIN
#define LED_BUILTIN 2 // Common for ESP8266 (NodeMCU/WeMos)
#endif

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("\n--- ESP8266 Blink Test Started ---");
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);  // Turn the LED on (Note: Built-in LEDs are often active-low)
  Serial.println("LED: ON");
  delay(1000);                      
  
  digitalWrite(LED_BUILTIN, HIGH); // Turn the LED off
  Serial.println("LED: OFF");
  delay(1000);                      
}
