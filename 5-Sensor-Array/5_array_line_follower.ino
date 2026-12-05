
// ===== Simple 5-Sensor Line Follower (No PID) =====
// 2WD rear drive, 60 RPM gear motors, L298N
// Patli line ke liye gap-crawl fix ke saath

// Sensors (left -> right)
#define S1 4     // far left
#define S2 12
#define S3 2     // center
#define S4 11
#define S5 3     // far right

#define LINE_LEVEL HIGH    // black pe HIGH, ulta ho to LOW

// Motors
const int enableRightMotor = 6;
const int rightMotorPin1   = 7;
const int rightMotorPin2   = 8;
const int enableLeftMotor  = 5;
const int leftMotorPin1    = 9;
const int leftMotorPin2    = 10;

// ---------- Speeds (yahin se tune karo) ----------
#define FWD_SPEED     190   // seedha
#define SOFT_FAST     200   // halka turn: bahar wala motor
#define SOFT_SLOW      70   // halka turn: andar wala motor
#define HARD_FAST     210   // tez turn: bahar wala motor
#define HARD_SLOW       0   // tez turn: andar wala motor (ruka rahega)
#define PIVOT_SPEED   200   // sharp turn pivot

// ---------- Line lost / gap handling ----------
#define GAP_CRAWL_MS   120  // line gap me ho sakti hai, itni der aage chalo
#define GAP_FAST       170  // gap me bahar wala motor
#define GAP_SLOW       130  // gap me andar wala motor (halka jhukav)
#define SEARCH_SPEED   150  // asli line lost pe dheemi pivot speed
#define LOST_STOP_MS  3000  // itni der line na mile to ruk jao

#define PIVOT_TIMEOUT  500  // ms, sharp turn pivot ka max time

int lastSide = 1;           // -1 = line left me thi, 1 = right me
unsigned long lostSince = 0;
bool wasLost = false;

bool onLine(int pin) { return digitalRead(pin) == LINE_LEVEL; }

void setup()
{
  pinMode(S1, INPUT); pinMode(S2, INPUT); pinMode(S3, INPUT);
  pinMode(S4, INPUT); pinMode(S5, INPUT);

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  rotateMotor(0, 0);
  delay(1000);
}

// side = -1 left pivot, 1 right pivot; center line pakadne tak ghumo
void pivotUntilCenter(int side)
{
  unsigned long start = millis();
  if (side < 0) rotateMotor(PIVOT_SPEED, -PIVOT_SPEED);
  else          rotateMotor(-PIVOT_SPEED, PIVOT_SPEED);

  while (!onLine(S3) && millis() - start < PIVOT_TIMEOUT) { }
}

void loop()
{
  bool a = onLine(S1);   // far left
  bool b = onLine(S2);
  bool c = onLine(S3);   // center
  bool d = onLine(S4);
  bool e = onLine(S5);   // far right

  int count = a + b + c + d + e;

  // ---- Line lost / gap ----
  if (count == 0)
  {
    if (!wasLost) { wasLost = true; lostSince = millis(); }
    unsigned long lostFor = millis() - lostSince;

    if (lostFor < GAP_CRAWL_MS)
    {
      // line shayad sensors ke beech gap me hai: aage chalo, halka lastSide ki taraf
      if (lastSide < 0) rotateMotor(GAP_FAST, GAP_SLOW);   // left jhukav
      else              rotateMotor(GAP_SLOW, GAP_FAST);   // right jhukav
    }
    else if (lostFor < LOST_STOP_MS)
    {
      // sach me line lost: dheeme pivot se dhundo
      if (lastSide < 0) rotateMotor(SEARCH_SPEED, -SEARCH_SPEED);
      else              rotateMotor(-SEARCH_SPEED, SEARCH_SPEED);
    }
    else
    {
      rotateMotor(0, 0);   // safety stop
    }
    return;
  }
  wasLost = false;

  // ---- Junction / cross: seedha ----
  if (count >= 4)
  {
    rotateMotor(FWD_SPEED, FWD_SPEED);
    return;
  }

  // ---- Seedha: sirf center ----
  if (!a && !b && c && !d && !e)
  {
    rotateMotor(FWD_SPEED, FWD_SPEED);
  }
  // ---- Halka left: S2+S3 ----
  else if (!a && b && c && !d && !e)
  {
    lastSide = -1;
    rotateMotor(SOFT_FAST, SOFT_SLOW);
  }
  // ---- Halka right: S3+S4 ----
  else if (!a && !b && c && d && !e)
  {
    lastSide = 1;
    rotateMotor(SOFT_SLOW, SOFT_FAST);
  }
  // ---- Tez left: sirf S2, ya S1+S2+S3 ----
  else if ((!a && b && !c && !d && !e) || (a && b && c && !d && !e))
  {
    lastSide = -1;
    rotateMotor(HARD_FAST, HARD_SLOW);
  }
  // ---- Tez right: sirf S4, ya S3+S4+S5 ----
  else if ((!a && !b && !c && d && !e) || (!a && !b && c && d && e))
  {
    lastSide = 1;
    rotateMotor(HARD_SLOW, HARD_FAST);
  }
  // ---- Sharp left: S1 ya S1+S2 ----
  else if (a && !c && !d && !e)
  {
    lastSide = -1;
    pivotUntilCenter(-1);
  }
  // ---- Sharp right: S5 ya S4+S5 ----
  else if (e && !c && !b && !a)
  {
    lastSide = 1;
    pivotUntilCenter(1);
  }
  // ---- Baaki mixed pattern: seedha ----
  else
  {
    rotateMotor(FWD_SPEED, FWD_SPEED);
  }
}

// rotateMotor(rightSpeed, leftSpeed): +ve = aage, -ve = piche
void rotateMotor(int rightSpeed, int leftSpeed)
{
  if (rightSpeed > 0)      { digitalWrite(rightMotorPin1, HIGH); digitalWrite(rightMotorPin2, LOW); }
  else if (rightSpeed < 0) { digitalWrite(rightMotorPin1, LOW);  digitalWrite(rightMotorPin2, HIGH); }
  else                     { digitalWrite(rightMotorPin1, LOW);  digitalWrite(rightMotorPin2, LOW); }

  if (leftSpeed > 0)       { digitalWrite(leftMotorPin1, HIGH);  digitalWrite(leftMotorPin2, LOW); }
  else if (leftSpeed < 0)  { digitalWrite(leftMotorPin1, LOW);   digitalWrite(leftMotorPin2, HIGH); }
  else                     { digitalWrite(leftMotorPin1, LOW);   digitalWrite(leftMotorPin2, LOW); }

  analogWrite(enableRightMotor, abs(rightSpeed));
  analogWrite(enableLeftMotor,  abs(leftSpeed));
}