// Direct Servo library walker — preserves original mirrored left-side geometry.
#include <Servo.h>

// ========== SERVOS ==========
Servo leftHip;
Servo rightHip;
Servo leftFoot;
Servo rightFoot;

// ========== PINS ==========
const int LEFT_HIP_PIN   = 2;
const int RIGHT_HIP_PIN  = 3;
const int LEFT_FOOT_PIN  = 4;
const int RIGHT_FOOT_PIN = 5;

const int TRIG_PIN   = 8;
const int ECHO_PIN   = 9;
const int BUZZER_PIN = 10;

// ========== CORRECTED MOVEMENT ANGLES ==========
// Swapped to correct the reversed forward/backward
// movement observed with the previous combined sketch.
const int FORWARD_ANGLE  = 115;
const int BACKWARD_ANGLE = 65;
const int NEUTRAL_ANGLE  = 90;

const int FOOT_IN  = 70;
const int FOOT_OUT = 110;

const int STEP_DELAY = 200;
const int DETECTION_DISTANCE = 15;

const int FORWARD_STEPS  = 5;
const int BACKWARD_STEPS = 4;

// ========== LEFT-SIDE INVERSE CORRECTION ==========
int inverseAngle(int angle) {
  return 180 - angle;
}

void writeLeftHip(int angle) {
  leftHip.write(inverseAngle(angle));
}

void writeLeftFoot(int angle) {
  leftFoot.write(inverseAngle(angle));
}

// ========== STOP / NEUTRAL POSITION ==========
void resetPosition() {
  writeLeftHip(NEUTRAL_ANGLE);
  rightHip.write(NEUTRAL_ANGLE);

  writeLeftFoot(90);
  rightFoot.write(90);
}

// ========== DISTANCE SENSOR ==========
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 25000UL);

  if (duration == 0) {
    return -1; // Invalid echo: must not be treated as a clear path.
  }

  const long cm = duration / 58;
  return cm >= 2 && cm <= 400 ? cm : -1;
}

// Only a valid measurement can authorize forward movement.
long readAndLogDistance() {
  const long distance = getDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  return distance;
}

void obstacleResponse();

bool safeToAdvance() {
  const long distance = readAndLogDistance();
  if (distance < 0) {
    resetPosition();
    Serial.println("Invalid ultrasonic reading; holding neutral.");
    delay(300);
    return false;
  }
  if (distance <= DETECTION_DISTANCE) {
    obstacleResponse();
    return false;
  }
  return true;
}

// ========== WALK FORWARD ==========
void forwardStep() {
  rightFoot.write(FOOT_OUT);
  writeLeftFoot(FOOT_IN);
  delay(STEP_DELAY);

  writeLeftHip(FORWARD_ANGLE);
  delay(STEP_DELAY);

  rightFoot.write(FOOT_IN);
  writeLeftFoot(FOOT_OUT);
  delay(STEP_DELAY);

  rightHip.write(FORWARD_ANGLE);
  delay(STEP_DELAY);

  writeLeftHip(NEUTRAL_ANGLE);
  rightHip.write(NEUTRAL_ANGLE);
  delay(STEP_DELAY / 2);
}

// ========== WALK BACKWARD ==========
void backwardStep() {
  rightFoot.write(FOOT_OUT);
  writeLeftFoot(FOOT_IN);
  delay(STEP_DELAY);

  writeLeftHip(BACKWARD_ANGLE);
  delay(STEP_DELAY);

  rightFoot.write(FOOT_IN);
  writeLeftFoot(FOOT_OUT);
  delay(STEP_DELAY);

  rightHip.write(BACKWARD_ANGLE);
  delay(STEP_DELAY);

  writeLeftHip(NEUTRAL_ANGLE);
  rightHip.write(NEUTRAL_ANGLE);
  delay(STEP_DELAY / 2);
}

// ========== TURN RIGHT ==========
// Preserves the previous right-turn servo-angle sequence.
void turnRightStep() {
  rightFoot.write(FOOT_OUT);
  writeLeftFoot(FOOT_IN);
  delay(STEP_DELAY);

  // Original right-turn left-hip command
  writeLeftHip(65);
  delay(STEP_DELAY);

  rightFoot.write(FOOT_IN);
  writeLeftFoot(FOOT_OUT);
  delay(STEP_DELAY);

  // Original right-turn right-hip command
  rightHip.write(115);
  delay(STEP_DELAY);

  resetPosition();
  delay(300);
}

// ========== OBSTACLE RESPONSE ==========
void obstacleResponse() {
  Serial.println("OBSTACLE DETECTED!");

  // Stop before sounding the buzzer
  resetPosition();
  delay(200);

  // Buzzer ON for exactly 2 seconds
  digitalWrite(BUZZER_PIN, HIGH);
  delay(2000);
  digitalWrite(BUZZER_PIN, LOW);

  // Move backward four steps
  Serial.println("Moving backward...");
  for (int i = 0; i < BACKWARD_STEPS; i++) {
    backwardStep();
  }

  // Turn right after reversing
  Serial.println("Turning right...");
  turnRightStep();

  delay(500);
}

// ========== SETUP ==========
void setup() {
  Serial.begin(9600);

  leftHip.attach(LEFT_HIP_PIN);
  rightHip.attach(RIGHT_HIP_PIN);
  leftFoot.attach(LEFT_FOOT_PIN);
  rightFoot.attach(RIGHT_FOOT_PIN);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  resetPosition();
  delay(700);

  Serial.println("Otto obstacle demo ready!");
}

// ========== MAIN PROGRAM ==========
void loop() {
  // Walk forward for up to five steps
  for (int i = 0; i < FORWARD_STEPS; i++) {

    // Check before each step for obstacle detection
    if (!safeToAdvance()) return;

    forwardStep();
  }

  // Check once more after completing five steps
  if (!safeToAdvance()) return;

  delay(300);
}
