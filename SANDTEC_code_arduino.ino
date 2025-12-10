const int dirPin = 3;
const int stepPin = 2;
const int stepsPerRevolution = 8000;
const int potPin = A0;

void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(potPin, INPUT);

  digitalWrite(dirPin, LOW); 
}

void loop() {
  int potValue = analogRead(potPin);  // Read 0–630 (your pot range)

  // Stop range (middle)
  if (potValue > 280 && potValue < 380) {
    return;  // Skip everything → motor stops
  }

  // Direction:
  if (potValue < 315) {  
    digitalWrite(dirPin, LOW);   // CCW
  } else {  
    digitalWrite(dirPin, HIGH);  // CW
  }

  // Speed: slow near center → fast near edges
  // Larger distance from 315 = faster rotation
  int distanceFromCenter = abs(potValue - 315);

  // Map speed so 0 → slow (1600 us), max → fast (300 us)
  int stepDelay = map(distanceFromCenter, 0, 315, 1600, 300);

  // Step pulse
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(stepDelay);
  digitalWrite(stepPin, LOW);
  delayMicroseconds(stepDelay);
}
