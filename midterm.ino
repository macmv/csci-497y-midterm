int switchPin = A9;
int greenPin = A7;
int redPin = 6;
long startTime = 0;

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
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
    analogWrite(redPin, map(animation, 1024, 0, 16, 128));
    analogWrite(greenPin, map(animation, 0, 1024, 4, 32));
  } else {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
  }
}
