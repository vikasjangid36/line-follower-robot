int in1 = 9;
int in2 = 2;
int ENA = 3;

int in3 = 5;
int in4 = 4;
int ENB = 6;
int leftIR = 7;
int rightIR = 8;
int motor_speed = 180;

void setup() {
  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(ENB, OUTPUT);
}

void loop() {
  int read_Left  = digitalRead(leftIR);
  int read_Right = digitalRead(rightIR);

  if (read_Left == LOW && read_Right == LOW) {
    forward();
  }
  else if (read_Left == HIGH && read_Right == LOW) {
    left_Turn();    // swap karna pad sakta hai, test karke dekho
  }
  else if (read_Left == LOW && read_Right == HIGH) {
    right_Turn();
  }
  else {
    stop_Motors();
  }
}

void forward() {
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(ENA, motor_speed);
  analogWrite(ENB, motor_speed);
}

void left_Turn() {          // left motor slow/stop, right motor aage
  digitalWrite(in1, LOW);  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(ENA, 0);
  analogWrite(ENB, turn_speed);
}

void right_Turn() {         // right motor slow/stop, left motor aage
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);  digitalWrite(in4, LOW);
  analogWrite(ENA, turn_speed);
  analogWrite(ENB, 0);
}

void stop_Motors() {
  digitalWrite(in1, LOW);  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}