// Bus - Gradual Brake WITHOUT Speed Control
// Only IN1, IN2 Used - Both wheels on same output

#define TRIG 9
#define ECHO 10
#define BUZZER 3
#define LED 4

#define IN1 7
#define IN2 8

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void motorForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void motorStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  Serial.println("Bus Gradual Brake - 2 Wire Motor - Started");
}

void loop() {
  long dist = getDistance();
  Serial.print("Distance: ");
  Serial.print(dist);
  Serial.println(" cm");

  if (dist > 60) {
    // FULL RUN
    motorForward();
    digitalWrite(LED, LOW);
    noTone(BUZZER);
    Serial.println("Status: Full Speed");
    delay(100);
  }
  else if (dist > 40 && dist <= 60) {
    // 30% BRAKING - ON 700ms OFF 300ms
    Serial.println("Status: Braking 30%");
    digitalWrite(LED, HIGH);
    motorForward();
    delay(700);
    motorStop();
    tone(BUZZER, 500, 100);
    delay(300);
  }
  else if (dist > 25 && dist <= 40) {
    // 70% BRAKING - ON 300ms OFF 700ms
    Serial.println("Status: Braking 70%");
    digitalWrite(LED, HIGH);
    motorForward();
    delay(300);
    motorStop();
    tone(BUZZER, 800, 100);
    delay(700);
  }
  else {
    // FULL STOP
    motorStop();
    digitalWrite(LED, HIGH);
    tone(BUZZER, 1000);
    Serial.println("Status: FULL STOP");
    delay(500);
    noTone(BUZZER);
    delay(100);
  }
}
