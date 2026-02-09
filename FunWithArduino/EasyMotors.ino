#include <Stepper.h>
#include <Servo.h>

//pins
const int RED_LED_PIN = 10;
const int GREEN_LED_PIN = 8;
const int DC_MOTOR_PIN = 2;
const int STEPPER_IN_1 = 4;
const int STEPPER_IN_2 = 5;
const int STEPPER_IN_3 = 6;
const int STEPPER_IN_4 = 7;
const int SERVO_PIN = 12;

const int STEPS = 1024;
const int STEPPER_RPM = 10;
const int STEPS_PER_REVOLUTION = 2048;
const int SERVO_DEGREES = 90;
const bool LEDS_ENABLED = true;

//switched 2 and 3 IN to make motor coils fire in correct order
Stepper stepperMotor = Stepper(STEPS_PER_REVOLUTION, STEPPER_IN_1, STEPPER_IN_3, STEPPER_IN_2, STEPPER_IN_4);
Servo servo;

void run_dc_motor(bool withLEDS){
  analogWrite(DC_MOTOR_PIN, 200); //80% speed
  if (withLEDS == true){
    digitalWrite(RED_LED_PIN, 0);
    digitalWrite(GREEN_LED_PIN, 1);
  }
  delay(2000);
  analogWrite(DC_MOTOR_PIN, 0);
  if (withLEDS == true){
    digitalWrite(RED_LED_PIN, 1);
    digitalWrite(GREEN_LED_PIN, 0);
  }
  delay(2000);
}

void run_stepper_motor(int steps){
  stepperMotor.step(steps); //steps rotated
  delay(2000);
  stepperMotor.step(-steps);
  delay(2000);
}

void run_servo_motor(int degrees){
  servo.write(degrees); //degrees
  delay(2000);
  servo.write(0);
  delay(2000);
}

void setup() {
  // put your setup code here, to run once:
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(DC_MOTOR_PIN, OUTPUT);
  servo.attach(SERVO_PIN);

  Serial.begin(9600);
  Serial.println(digitalRead(RED_LED_PIN));

  stepperMotor.setSpeed(STEPPER_RPM); //rpm of stepper motor
}

void loop() {
  // put your main code here, to run repeatedly:
  run_dc_motor(LEDS_ENABLED);
  run_stepper_motor(STEPS);
  run_servo_motor(SERVO_DEGREES);
}
