#include <Servo.h>

const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
const int MOISTURE_PIN = A0;
const int SERVO_PIN = 9;

const int DETECT_CM = 15;       // closer than this = waste detected
const int WET_THRESHOLD = 700;  // reading below this = wet (calibrate)

const int CENTER = 90;
const int WET_ANGLE = 30;
const int DRY_ANGLE = 150;

Servo flap;

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;  // no echo
  return duration * 0.0343 / 2;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  flap.attach(SERVO_PIN);
  flap.write(CENTER);
}

void loop() {
  long distance = getDistance();

  if (distance < DETECT_CM) {
    delay(1000);  // let the waste settle

    // take the wettest (lowest) of 5 readings
    int reading = 1023;
    for (int i = 0; i < 5; i++) {
      reading = min(reading, analogRead(MOISTURE_PIN));
      delay(100);
    }
    Serial.print("Moisture: ");
    Serial.println(reading);

    if (reading < WET_THRESHOLD) {
      Serial.println("WET waste");
      flap.write(WET_ANGLE);
    } else {
      Serial.println("DRY waste");
      flap.write(DRY_ANGLE);
    }

    delay(1500);
    flap.write(CENTER);
    delay(1000);
  }

  delay(200);
}
