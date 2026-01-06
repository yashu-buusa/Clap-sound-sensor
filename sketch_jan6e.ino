int soundPin = 2;
int blueLED = 8;
int redLED = 9;
int whiteLED = 10;

int clapCount = 0;
bool clapDetected = false;

void setup() {
  pinMode(soundPin, INPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(whiteLED, OUTPUT);

  // Ensure everything starts OFF
  allLedsOff();
}

void loop() {
  int soundState = digitalRead(soundPin);

  // Check for the "Rising Edge" (Sound detected AND it wasn't detected last time)
  if (soundState == HIGH && !clapDetected) {
    clapDetected = true; 
    clapCount++; 

    // If we exceed 4 claps, go back to 0 (All Off)
    if (clapCount > 4) {
      clapCount = 1; 
    }

    updateLeds();
    delay(100); // Increased debounce delay to avoid double-triggering
  }

  // Reset the detection flag when the room goes quiet
  if (soundState == LOW) {
    clapDetected = false;
  }
}

// Function to handle the LED switching logic
void updateLeds() {
  // First, turn everything off
  allLedsOff();

  // Then turn on the specific LED for the current count
  if (clapCount == 1) {
    digitalWrite(blueLED, HIGH);
  } else if (clapCount == 2) {
    digitalWrite(redLED, HIGH);
  } else if (clapCount == 3) {
    digitalWrite(whiteLED, HIGH);
  } else if (clapCount == 4) {
    // All stay off (clapCount 4 acts as the "Reset" clap)
    allLedsOff();
  }
}

void allLedsOff() {
  digitalWrite(blueLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(whiteLED, LOW);
}