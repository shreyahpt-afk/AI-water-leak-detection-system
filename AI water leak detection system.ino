// Pin connections
int sensorPin = A0;      // Soil moisture sensor analog pin
int greenLED = 12;        // Safe indicator
int redLED = 8;          // Leak indicator
int buzzer = 10;          // Buzzer

// Adjust this after testing your sensor
int leakThreshold = 400;   // Lower value = more water detected

void setup() {
  Serial.begin(9600);      // To read sensor values in Serial Monitor

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Start safe
  digitalWrite(greenLED, HIGH);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
}

void loop() {
  int sensorValue = analogRead(sensorPin); // Read moisture level
  
  Serial.print("Moisture Value: ");
  Serial.println(sensorValue);             // See readings for calibration

  // Leak condition:
  // Moisture sensor gives LOWER values when water touches it
  if (sensorValue < leakThreshold) {
    // Leak detected
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

    // Sound the buzzer
    digitalWrite(buzzer, HIGH);

  } else {
    // No leak
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    // Silence buzzer
    digitalWrite(buzzer, LOW);
  }

  delay(300); // Small delay
}