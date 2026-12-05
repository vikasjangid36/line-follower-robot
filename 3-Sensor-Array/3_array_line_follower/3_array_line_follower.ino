
#define IR_SENSOR_RIGHT 11
#define IR_SENSOR_LEFT 12
#define IR_SENSOR_CENTER 2

#define MOTOR_SPEED 230
#define TURN_SPEED 110

// Right motor
int enableRightMotor = 6;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left motor
int enableLeftMotor = 5;
int leftMotorPin1 = 9;
int leftMotorPin2 = 10;

void setup()
{
  TCCR0B = (TCCR0B & B11111000) | B00000010;

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);
  pinMode(IR_SENSOR_CENTER, INPUT);

  rotateMotor(0, 0);
}

void loop()
{
  int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
  int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);
  int centerIRSensorValue = digitalRead(IR_SENSOR_CENTER);

  // Center sensor black line par hai
  if (centerIRSensorValue == HIGH &&
      leftIRSensorValue == LOW &&
      rightIRSensorValue == LOW)
  {
    rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
  }

  // Left aur center sensors black detect kar rahe hain
  else if (leftIRSensorValue == HIGH &&
           centerIRSensorValue == HIGH &&
           rightIRSensorValue == LOW)
  {
    rotateMotor(255, -230);
  }

  // Right aur center sensors black detect kar rahe hain
  else if (rightIRSensorValue == HIGH &&
           centerIRSensorValue == HIGH &&
           leftIRSensorValue == LOW)
  {
    rotateMotor(-230, 255);
  }

  // Sirf left sensor black detect kar raha hai
  else if (leftIRSensorValue == HIGH &&
           centerIRSensorValue == LOW &&
           rightIRSensorValue == LOW)
  {
    rotateMotor(255, -255);
  }

  // Sirf right sensor black detect kar raha hai
  else if (rightIRSensorValue == HIGH &&
           centerIRSensorValue == LOW &&
           leftIRSensorValue == LOW)
  {
    rotateMotor(-255, 255);
  }

  // Teeno sensors black detect kar rahe hain
  else if (leftIRSensorValue == HIGH &&
           centerIRSensorValue == HIGH &&
           rightIRSensorValue == HIGH)
  {
    rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
  }
   else if (leftIRSensorValue == LOW &&
           centerIRSensorValue == LOW &&
           rightIRSensorValue == LOW)
  {
    rotateMotor(-200,200);
  }



  
  
}

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  }
  else if (rightMotorSpeed > 0)
  {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  }
  else
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);
  }

  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  }
  else if (leftMotorSpeed > 0)
  {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  }
  else if (leftMotorSpeed  < 0 && rightMotorSpeed <0){
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  }
  else
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);
  }

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));
}