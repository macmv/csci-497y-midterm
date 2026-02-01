// The switch to toggle it on/off.
int switchPin = A7;
// Green LED output.
int greenPin = A8;
// Red LED output.
int redPin = 6;
// A pin that is always LOW, so it can be used with the switch.
int groundPin = A9;
// The current progress through the animation.
long startTime = 0;

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(groundPin, OUTPUT);

  digitalWrite(groundPin, LOW);
}

void loop() {
  // Play the animatino while the switch is on.
  long time = millis();
  if (digitalRead(switchPin) == 0) {
    if (startTime == 0) {
      startTime = time;
    }
  } else {
    startTime = 0;
  }

  if (startTime != 0) {
    int animation = ((time - startTime) % 2048);
    if (animation > 1024) {
      animation = 2048 - animation;
    }
    // The green LEDs are brighter, this map() makes them the same brightness as the red ones.
    analogWrite(redPin, map(animation, 1024, 0, 32, 255));
    analogWrite(greenPin, map(animation, 0, 1024, 16, 128));
  } else {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
  }
}
