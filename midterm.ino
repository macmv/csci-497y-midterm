int switchPin = A7;
int greenPin = A8;
int redPin = 6;
int groundPin = A9; // A pin that is always LOW, so it can be used with the switch.
long startTime = 0;

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(groundPin, OUTPUT);

  digitalWrite(groundPin, LOW);
}

void loop() {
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
    analogWrite(redPin, map(animation, 1024, 0, 32, 255));
    analogWrite(greenPin, map(animation, 0, 1024, 16, 128));
  } else {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
  }
}
