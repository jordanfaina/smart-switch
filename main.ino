#include <Servo.h>

Servo myservo; 

const int photoPin = A0;
const int buttonPin = 2;
const int ledPin = 13;

int buttonState = 0;
int lastButtonState = 0;

int servoVal = 0;

bool lightState;

void setup() {
  Serial.begin(9600);

  myservo.attach(10); 
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);

  initialize();
}

void tripleFlash() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(ledPin, HIGH);
    delay(100);
    digitalWrite(ledPin, LOW);
    delay(100);
  }
}

void initialize() {
  tripleFlash();
  Serial.println("Setting servo");
  myservo.write(servoVal);

  Serial.println("Waiting for button input...");
  while (true) { // Wait for button input
    buttonState = digitalRead(buttonPin);
    if (buttonState == LOW) {
      break;
    }
  }

  tripleFlash();

  int light = analogRead(photoPin);
  if (light > 5) {
    lightState = true;
    Serial.println("Room is lit");
  } else {
    lightState = false;
    Serial.println("Room is not lit");
  }
  delay(100);
  if (lightState) {
    digitalWrite(ledPin, LOW);
    Serial.println("Switch is on");
  } else {
    digitalWrite(ledPin, HIGH);
    Serial.println("Switch is off");
  }
}

void toggle() {
  lightState = !lightState;

  servoVal = abs(servoVal - 33);
  myservo.write(servoVal);

  if (lightState) {
    digitalWrite(ledPin, LOW);
    Serial.println("Switch is on");
  } else {
    digitalWrite(ledPin, HIGH);
    Serial.println("Switch is off");
  }
}

void loop() {
  buttonState = digitalRead(buttonPin);
  if (buttonState == LOW) {
    toggle();
    delay(500);
  }

}

