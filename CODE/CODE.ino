#include <Servo.h>

#define TRIG 5
#define ECHO 18

#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33

#define SERVO_PIN 13

Servo myservo;

long duration;
int distance;

int leftDistance;
int rightDistance;

void setup() {

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  myservo.attach(SERVO_PIN);

  myservo.write(90);

  Serial.begin(115200);
}

int getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}

void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  delay(500);
}

void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  delay(500);
}

void loop() {

  distance = getDistance();

  Serial.println(distance);

  if (distance > 20) {

    forward();

  } else {

    stopRobot();

    delay(300);

    myservo.write(150);
    delay(500);
    leftDistance = getDistance();

    myservo.write(30);
    delay(500);
    rightDistance = getDistance();

    myservo.write(90);

    if (leftDistance > rightDistance) {

      turnLeft();

    } else {

      turnRight();
    }
  }
}