// ====== MOTOR DRIVER CONNECTIONS ======
#define ENA 5
#define IN1 8
#define IN2 9
#define ENB 6
#define IN3 10
#define IN4 11

// ====== ULTRASONIC SENSOR CONNECTIONS ======
#define TRIG_F 2
#define ECHO_F 3
#define TRIG_L 4
#define ECHO_L 7
#define TRIG_R 12
#define ECHO_R 13

// ====== SETUP ======
void setup() {
  Serial.begin(9600);

  // Motor setup
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic setup
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);

  Serial.println("=== 3-Sensor Wall-Following Robot Ready ===");
}

// ====== FUNCTION: GET DISTANCE ======
long getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 20000);
  long distance = duration * 0.034 / 2; // Convert to cm
  return distance;
}

// ====== MOVEMENT FUNCTIONS ======
void moveForward(int spd) {
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("→ Moving Forward");
}

void turnLeft(int spd) {
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("↩ Turning Left");
}

void turnRight(int spd) {
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("↪ Turning Right");
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("⛔ Stop");
}

// ====== MAIN LOOP ======
void loop() {
  long front = getDistance(TRIG_F, ECHO_F);
  delay(40);
  long left  = getDistance(TRIG_L, ECHO_L);
  delay(40);
  long right = getDistance(TRIG_R, ECHO_R);
  delay(40);

  Serial.print("Front: "); Serial.print(front);
  Serial.print("  Left: "); Serial.print(left);
  Serial.print("  Right: "); Serial.println(right);

  // --- Main Logic ---
  if (front < 15 && front > 0) {
    stopMotors();
    Serial.println("🚧 Wall Ahead – Turning Right");
    delay(200);
    turnRight(180);
    delay(400);
  }
  else if (left < 10 && left > 0) {
    Serial.println("📉 Too Close to Left Wall – Adjust Right");
    turnRight(180);
    delay(200);
  }
  else if (left > 25 && left < 150) {
    Serial.println("📈 Too Far from Left Wall – Adjust Left");
    turnLeft(180);
    delay(200);
  }
  else {
    moveForward(180);
  }

  delay(100);
}