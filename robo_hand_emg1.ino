#define IN1 5
#define IN2 6

unsigned long motorStartTime = 0;
char currentCmd = 'S';

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  stopMotor();
  Serial.println("Ready. E=extend R=retract S=stop");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == currentCmd) return;

    switch (cmd) {
      case 'E':
        Serial.println("EXTEND");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        motorStartTime = millis();
        break;
      case 'R':
        Serial.println("RETRACT");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        motorStartTime = millis();
        break;
      case 'S':
        Serial.println("STOP");
        stopMotor();
        break;
    }
    currentCmd = cmd;
  }

  // Safety timeout: 8 сек максимум
  if (currentCmd != 'S' && millis() - motorStartTime > 8000) {
    Serial.println("SAFETY STOP");
    stopMotor();
    currentCmd = 'S';
  }
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}