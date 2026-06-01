#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <math.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// -----------------------------------
// SERVO SETTINGS
// -----------------------------------
#define SERVOMIN 125
#define SERVOMAX 575
#define SERVO_FREQ 50

// -----------------------------------
// RIGHT LEG
// -----------------------------------
#define RIGHT_HIP   2
#define RIGHT_KNEE  3

// -----------------------------------
// LEFT LEG
// -----------------------------------
#define LEFT_HIP    6
#define LEFT_KNEE   7

// -----------------------------------
// HANDS
// -----------------------------------
#define RH1 0
#define RH2 1

#define LH1 4
#define LH2 5

// -----------------------------------
// LINK LENGTHS
// -----------------------------------
float L1 = 10.5;
float L2 = 10.5;

// -----------------------------------
// SETUP
// -----------------------------------
void setup() {

  Serial.begin(115200);

  Wire.begin();

  pwm.begin();
  pwm.setPWMFreq(SERVO_FREQ);

  delay(1000);

  Serial.println("ROBOT READY");

  // DEFAULT STANDING POSITION
  standPose();
}

// -----------------------------------
// LOOP
// -----------------------------------
void loop() {

  // WAIT FOR BALL COORDINATES
  if (Serial.available()) {

    String data = Serial.readStringUntil('\n');

    int comma = data.indexOf(',');

    if (comma > 0) {

      int x = data.substring(0, comma).toInt();
      int y = data.substring(comma + 1).toInt();

      Serial.print("BALL X: ");
      Serial.println(x);

      Serial.print("BALL Y: ");
      Serial.println(y);

      // -----------------------------------
      // WALK
      // -----------------------------------
      walkForward();

      delay(500);

      // -----------------------------------
      // KICK
      // -----------------------------------
      kickBall();

      delay(500);

      // -----------------------------------
      // CELEBRATE
      // -----------------------------------
      celebrate();

      delay(500);

      // -----------------------------------
      // RETURN TO DEFAULT
      // -----------------------------------
      standPose();
    }
  }
}

// -----------------------------------
// DEFAULT STANDING POSITION
// -----------------------------------
void standPose() {

  // LEGS
  setServo(RIGHT_HIP, 90);
  setServo(RIGHT_KNEE, 90);

  setServo(LEFT_HIP, 95);
  setServo(LEFT_KNEE, 85);

  // HANDS DOWN
  setServo(RH1, 0);
  setServo(RH2, 0);

  setServo(LH1, 180);
  setServo(LH2, 180);
}

// -----------------------------------
// WALK FORWARD
// -----------------------------------
void walkForward() {

  Serial.println("WALKING");

  // STEP 1
  moveSmooth(RIGHT_HIP, 90, 70);

  delay(200);

  moveSmooth(RIGHT_HIP, 70, 90);

  delay(200);

  // STEP 2
  moveSmooth(LEFT_HIP, 95, 115);

  delay(200);

  moveSmooth(LEFT_HIP, 115, 95);

  delay(200);
}

// -----------------------------------
// KICK FUNCTION
// -----------------------------------
void kickBall() {

  Serial.println("KICKING");

  // PULL LEG BACK
  moveSmooth(RIGHT_HIP, 90, 60);

  delay(300);

  // BEND KNEE
  moveSmooth(RIGHT_KNEE, 90, 130);

  delay(300);

  // FAST KICK
  moveSmooth(RIGHT_KNEE, 130, 60);

  delay(200);

  // RETURN KNEE
  moveSmooth(RIGHT_KNEE, 60, 90);

  delay(200);

  // RETURN HIP
  moveSmooth(RIGHT_HIP, 60, 90);

  delay(500);
}

// -----------------------------------
// CELEBRATION
// -----------------------------------
void celebrate() {

  Serial.println("CELEBRATION");

  // RAISE HANDS
  moveSmooth(RH1, 0, 100);
  moveSmooth(RH2, 0, 100);

  moveSmooth(LH1, 180, 80);
  moveSmooth(LH2, 180, 80);

  delay(500);

  // WAVE
  for (int i = 0; i < 2; i++) {

    moveSmooth(RH2, 100, 60);
    moveSmooth(LH2, 80, 120);

    delay(200);

    moveSmooth(RH2, 60, 100);
    moveSmooth(LH2, 120, 80);

    delay(200);
  }

  // RETURN HANDS
  moveSmooth(RH1, 100, 0);
  moveSmooth(RH2, 100, 0);

  moveSmooth(LH1, 80, 180);
  moveSmooth(LH2, 80, 180);

  delay(500);
}

// -----------------------------------
// FORWARD KINEMATICS
// -----------------------------------
void forwardKinematics(float theta1, float theta2) {

  float x =
    L1 * cos(radians(theta1))
    +
    L2 * cos(radians(theta1 + theta2));

  float y =
    L1 * sin(radians(theta1))
    +
    L2 * sin(radians(theta1 + theta2));

  Serial.print("FK X: ");
  Serial.println(x);

  Serial.print("FK Y: ");
  Serial.println(y);
}

// -----------------------------------
// INVERSE KINEMATICS
// -----------------------------------
void solveIK(float x, float y) {

  float cosTheta2 =
    ((x*x) + (y*y) - (L1*L1) - (L2*L2))
    /
    (2 * L1 * L2);

  cosTheta2 = constrain(cosTheta2, -1, 1);

  float theta2 = acos(cosTheta2);

  float theta1 =
    atan2(y, x)
    -
    atan2(
      L2 * sin(theta2),
      L1 + L2 * cos(theta2)
    );

  float hipDeg = degrees(theta1);
  float kneeDeg = degrees(theta2);

  int hipServo =
    constrain(90 - hipDeg, 60, 120);

  int kneeServo =
    constrain(90 + kneeDeg, 50, 130);

  Serial.print("HIP ANGLE: ");
  Serial.println(hipServo);

  Serial.print("KNEE ANGLE: ");
  Serial.println(kneeServo);

  moveSmooth(
    RIGHT_HIP,
    90,
    hipServo
  );

  delay(200);

  moveSmooth(
    RIGHT_KNEE,
    90,
    kneeServo
  );
}

// -----------------------------------
// SET SERVO
// -----------------------------------
void setServo(int channel, int angle) {

  angle = constrain(angle, 0, 180);

  int pulse =
    map(
      angle,
      0,
      180,
      SERVOMIN,
      SERVOMAX
    );

  pwm.setPWM(channel, 0, pulse);
}

// -----------------------------------
// SMOOTH MOVEMENT
// -----------------------------------
void moveSmooth(
  int channel,
  int startAngle,
  int endAngle
) {

  if (startAngle < endAngle) {

    for (int a = startAngle;
         a <= endAngle;
         a++) {

      setServo(channel, a);

      delay(15);
    }

  } else {

    for (int a = startAngle;
         a >= endAngle;
         a--) {

      setServo(channel, a);

      delay(15);
    }
  }
}