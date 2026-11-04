#include <Wire.h>
#include <BH1750.h>
#include <ESP32Servo.h>

// ---------- Pins ----------
#define SDA_PIN     21
#define SCL_PIN     22
#define SERVO_PIN   18

// ---------- Objects ----------
BH1750 lightMeter;
Servo blindServo;

// ---------- Servo ----------
int servoAngle = 0;
int targetAngle = 0;

// ---------- PID ----------
float Kp = 0.35;
float Ki = 0.008;
float Kd = 0.02;

float error = 0;
float previousError = 0;
float integral = 0;

unsigned long previousTime = 0;


// ==================================================
// FUNCTION: CALCULATE TARGET SERVO ANGLE
// ==================================================

int calculateTargetAngle(float lux) {

  // -----------------------------------------------
  // 0–4 LUX
  // NO LIGHT → FULLY CLOSED
  // -----------------------------------------------

  if (lux < 5) {
    return 0;
  }


  // -----------------------------------------------
  // 5–200 LUX
  // LOW LIGHT → FULLY OPEN
  // -----------------------------------------------

  else if (lux <= 200) {
    return 270;
  }


  // -----------------------------------------------
  // 200–300 LUX
  // 270° → 260°
  // -----------------------------------------------

  else if (lux <= 300) {

    return map(
      (int)lux,
      200,
      300,
      270,
      260
    );
  }


  // -----------------------------------------------
  // 300–400 LUX
  // 260° → 255°
  // -----------------------------------------------

  else if (lux <= 400) {

    return map(
      (int)lux,
      300,
      400,
      260,
      255
    );
  }


  // -----------------------------------------------
  // 400–500 LUX
  // 255° → 250°
  // -----------------------------------------------

  else if (lux <= 500) {

    return map(
      (int)lux,
      400,
      500,
      255,
      250
    );
  }


  // -----------------------------------------------
  // 500–1850 LUX
  // 250° → 150°
  // -----------------------------------------------

  else if (lux < 1850) {

    return map(
      (int)lux,
      500,
      1850,
      250,
      150
    );
  }


  // -----------------------------------------------
  // 1850 LUX AND ABOVE
  // PARTIALLY OPEN
  // -----------------------------------------------

  else {

    return 90;
  }
}


// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  // ---------- I2C ----------
  Wire.begin(SDA_PIN, SCL_PIN);


  // ---------- BH1750 ----------
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {

    Serial.println("BH1750 started successfully");

  }
  else {

    Serial.println("BH1750 ERROR!");

    while (1);
  }


  // ---------- SERVO ----------
  blindServo.setPeriodHertz(50);

  // 270° servo
  blindServo.attach(
    SERVO_PIN,
    500,
    2500
  );


  // Start CLOSED
  servoAngle = 0;

  blindServo.write(servoAngle);


  // ---------- PID TIMER ----------
  previousTime = millis();


  // ---------- STARTUP MESSAGE ----------
  Serial.println();
  Serial.println("Smart Window Blind PID System");
  Serial.println("------------------------------");
  Serial.println("0°   = CLOSED");
  Serial.println("270° = FULLY OPEN");
  Serial.println("------------------------------");
}


// ==================================================
// LOOP
// ==================================================

void loop() {

  // ==================================================
  // 1. READ BH1750
  // ==================================================

  float lux = lightMeter.readLightLevel();


  if (lux < 0) {

    Serial.println("BH1750 ERROR");

    return;
  }


  // ==================================================
  // 2. CALCULATE TARGET ANGLE
  // ==================================================

  targetAngle = calculateTargetAngle(lux);


  // ==================================================
  // 3. PID CONTROL
  // ==================================================

  unsigned long currentTime = millis();

  float dt =
    (currentTime - previousTime) / 1000.0;


  if (dt <= 0) {
    dt = 0.01;
  }


  // Calculate error
  error = targetAngle - servoAngle;


  // Integral
  integral += error * dt;


  // Integral windup protection
  integral = constrain(
    integral,
    -100,
    100
  );


  // Derivative
  float derivative =
    (error - previousError) / dt;


  // PID calculation
  float pidOutput =
      (Kp * error)
    + (Ki * integral)
    + (Kd * derivative);


  // ==================================================
  // 4. MOVE SERVO
  // ==================================================

  // Smooth movement
  int pidStep =
    constrain(
      (int)pidOutput,
      -15,
      15
    );


  servoAngle += pidStep;


  // Limit servo to 0–270°
  servoAngle =
    constrain(
      servoAngle,
      0,
      270
    );


  blindServo.write(servoAngle);


  // ==================================================
  // 5. SERIAL MONITOR
  // ==================================================

  Serial.print("Light = ");
  Serial.print(lux);

  Serial.print(" lux | Target = ");
  Serial.print(targetAngle);

  Serial.print("° | Error = ");
  Serial.print(error);

  Serial.print("° | PID = ");
  Serial.print(pidOutput);

  Serial.print(" | Servo = ");
  Serial.print(servoAngle);

  Serial.println("°");


  // ==================================================
  // 6. UPDATE PID VARIABLES
  // ==================================================

  previousError = error;

  previousTime = currentTime;


  delay(200);
}
