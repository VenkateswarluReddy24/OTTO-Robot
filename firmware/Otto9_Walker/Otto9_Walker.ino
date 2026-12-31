// OTTO9 library-based walker — preserves original calibrated directions.
#include <Otto9.h>

Otto9 Otto;

// ========================================
// OTTO SMART WALKER
// EXHIBITION EDITION
// Sense | Think | Move
// ========================================

// Servo connections
#define LEFT_LEG    2
#define RIGHT_LEG   3
#define LEFT_FOOT   4
#define RIGHT_FOOT  5

// Buzzer and ultrasonic sensor
#define BUZZER      6
#define TRIG        7
#define ECHO        8

// ========================================
// LOCKED DIRECTION SETTINGS
// Do not change the working directions
// ========================================

const int FORWARD_DIR  = 1;
const int BACKWARD_DIR = -1;
const int LEFT_DIR     = 1;

// ========================================
// SMOOTH MOVEMENT SETTINGS
// ========================================

const int FORWARD_SPEED  = 1100;
const int BACKWARD_SPEED = 1200;
const int TURN_SPEED     = 1100;

const int BACKWARD_STEPS = 4;
const int LEFT_TURN_STEPS = 3;

// Obstacle detection distance
const int OBSTACLE_DISTANCE = 20;

// Exhibition delays
const int STARTUP_DELAY = 3000;
const int DETECTION_PAUSE = 1000;
const int BUZZER_DURATION = 2000;
const int BEFORE_REVERSE = 500;
const int AFTER_REVERSE = 1500;
const int AFTER_TURN = 2000;

// Servo calibration
const int LL_TRIM = 0;
const int RL_TRIM = 0;
const int LF_TRIM = 0;
const int RF_TRIM = 0;

// ========================================
// ULTRASONIC DISTANCE MEASUREMENT
// ========================================

float getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
      pulseIn(ECHO, HIGH, 25000UL);

  if (duration == 0) {
    return -1;
  }

  const float cm = duration * 0.0343f / 2.0f;
  return cm >= 2.0f && cm <= 400.0f ? cm : -1.0f;
}

// ========================================
// STABLE NEUTRAL POSITION
// ========================================

void standStill(int waitTime) {

  Otto.home();
  delay(waitTime);
}

// ========================================
// WELCOME SOUND
// ========================================

void welcomeSound() {

  tone(BUZZER, 523, 150);
  delay(200);

  tone(BUZZER, 659, 150);
  delay(200);

  tone(BUZZER, 784, 200);
  delay(250);

  noTone(BUZZER);
}

// ========================================
// CONDITION 1: SMOOTH FORWARD
// ========================================

void moveForward() {

  Serial.println("ACTION: FORWARD");

  // One cycle for frequent sensor checking
  Otto.walk(1, FORWARD_SPEED, FORWARD_DIR);

  delay(100);
}

// ========================================
// OBSTACLE DETECTION AND WARNING
// ========================================

void obstacleAlert() {

  Serial.println();
  Serial.println("OBSTACLE DETECTED");

  // Stop and stabilize
  standStill(DETECTION_PAUSE);

  // Warning sound for exactly 2 seconds
  Serial.println("WARNING: BUZZER ON");

  tone(BUZZER, 1500);

  delay(BUZZER_DURATION);

  noTone(BUZZER);

  Serial.println("WARNING: BUZZER OFF");

  delay(BEFORE_REVERSE);
}

// ========================================
// CONDITION 2: SMOOTH BACKWARD
// ========================================

void moveBackward() {

  Serial.println("ACTION: BACKWARD");

  Otto.walk(
    BACKWARD_STEPS,
    BACKWARD_SPEED,
    BACKWARD_DIR
  );

  // Allow audience to observe the action
  standStill(AFTER_REVERSE);

  Serial.println("BACKWARD COMPLETED");
}

// ========================================
// CONDITION 3: SMOOTH LEFT TURN
// ========================================

void turnLeft() {

  Serial.println("ACTION: LEFT TURN");

  Otto.turn(
    LEFT_TURN_STEPS,
    TURN_SPEED,
    LEFT_DIR
  );

  // Stable finish for demonstration
  standStill(AFTER_TURN);

  Serial.println("LEFT TURN COMPLETED");
}

// ========================================
// OBSTACLE AVOIDANCE SEQUENCE
// ========================================

void avoidObstacle() {

  obstacleAlert();

  moveBackward();

  turnLeft();

  Serial.println("CHECKING NEW PATH");
  Serial.println();
}

// ========================================
// SETUP
// ========================================

void setup() {

  Serial.begin(9600);

  Otto.init(
    LEFT_LEG,
    RIGHT_LEG,
    LEFT_FOOT,
    RIGHT_FOOT,
    true,
    A6,
    BUZZER,
    TRIG,
    ECHO
  );

  Otto.setTrims(
    LL_TRIM,
    RL_TRIM,
    LF_TRIM,
    RF_TRIM
  );

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);

  Otto.home();

  welcomeSound();

  delay(STARTUP_DELAY);

  Serial.println("==========================");
  Serial.println("    OTTO SMART WALKER");
  Serial.println("    EXHIBITION EDITION");
  Serial.println("    SENSE | THINK | MOVE");
  Serial.println("==========================");
  Serial.println("SYSTEM READY");
}

// ========================================
// MAIN LOOP
// ========================================

void loop() {

  float distance = getDistance();

  Serial.print("DISTANCE: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Invalid sensor reading
  if (distance < 0 || distance > 400.0f) {

    Otto.home();

    Serial.println("WAITING FOR VALID DISTANCE");

    delay(300);

    return;
  }

  // Clear path
  if (distance > OBSTACLE_DISTANCE) {

    moveForward();

  } else {

    // Obstacle detected
    avoidObstacle();
  }

  delay(60);
}
