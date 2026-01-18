/**
 * L298N Hardware Diagnostic Script
 * 
 * This script cycles through different driver states to test if the L298N
 * is responding to ESP8266 signals.
 * 
 * TEST STAGES:
 * 1. Forward (Full Speed) - 5 seconds
 * 2. Backward (Full Speed) - 5 seconds
 * 3. Slow PWM Ramp (0 -> 255) - 10 seconds
 * 4. Stop - 5 seconds
 */

#ifndef LED_BUILTIN
#define LED_BUILTIN 2 
#endif

// Pins
const int ENA = 5; // D1
const int IN1 = 4; // D2
const int IN2 = 0; // D3

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("\n=== L298N DIAGNOSTIC START ===");
}

void loop() {
  // --- STAGE 1: FORWARD FULL (LED SOLID ON) ---
  Serial.println("[1/4] Testing FORWARD (Full Speed)...");
  digitalWrite(LED_BUILTIN, LOW); // LED ON
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);
  delay(5000);

  // --- STAGE 2: BACKWARD FULL (LED FAST BLINK) ---
  Serial.println("[2/4] Testing BACKWARD (Full Speed)...");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, 255);
  for(int i=0; i<25; i++) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(200);
  }

  // --- STAGE 3: PWM RAMP (LED SLOW BLINK) ---
  Serial.println("[3/4] Testing PWM RAMP (Increasing Speed)...");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  for (int i = 0; i <= 255; i += 25) {
    Serial.print("PWM Value: ");
    Serial.println(i);
    digitalWrite(LED_BUILTIN, LOW); // ON
    analogWrite(ENA, i);
    delay(500);
    digitalWrite(LED_BUILTIN, HIGH); // OFF
    delay(500);
  }

  // --- STAGE 4: STOP (LED OFF) ---
  Serial.println("[4/4] Testing STOP...");
  digitalWrite(LED_BUILTIN, HIGH); // LED OFF
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  delay(5000);
  
  Serial.println("\n--- Cycle Complete. Restarting... ---\n");
}
