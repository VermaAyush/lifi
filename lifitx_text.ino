#define LASER_PIN 5
const int bitPeriod = 900; // microseconds

bool invertOutput = false;

void setLaser(bool state) {
  digitalWrite(LASER_PIN, invertOutput ? !state : state);
}

void sendByte(byte b) {
  // Start bit (LOW)
  setLaser(0);
  delayMicroseconds(bitPeriod);

  // 8 data bits (LSB first)
  for (int i = 0; i < 8; i++) {
    bool bitVal = (b >> i) & 1;
    setLaser(bitVal);
    delayMicroseconds(bitPeriod);
  }

  // Stop bit (HIGH)
  setLaser(1);
  delayMicroseconds(bitPeriod);
}

void setup() {
  Serial.begin(115200);
  pinMode(LASER_PIN, OUTPUT);
  setLaser(1); // idle HIGH
  Serial.println("TX Ready");
}

void loop() {
  if (Serial.available()) {
    byte b = Serial.read();
    sendByte(b);
  }
}
