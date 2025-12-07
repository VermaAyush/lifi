#define RX_PIN 34
const int bitPeriod = 900; // match tx
const int settleTime = 10;  // microseconds

void setup() {
  Serial.begin(115200);
  pinMode(RX_PIN, INPUT);
  Serial.println("RX Ready");
}

byte readByte() {
  // ---- WAIT FOR START BIT (falling edge) ----
  while (digitalRead(RX_PIN) == 0);  // wait for HIGH (idle)
  while (digitalRead(RX_PIN) == 1);  // wait for transition → start bit LOW

  delayMicroseconds(settleTime);

  // Confirm still LOW
  if (digitalRead(RX_PIN) != 0)
    return 0xFF;  // invalid frame

  // Move to middle of first data bit
  delayMicroseconds(bitPeriod + bitPeriod/2);

  byte received = 0;

  // ---- READ 8 DATA BITS ----
  for (int i = 0; i < 8; i++) {
    bool bitVal = digitalRead(RX_PIN);
    if (bitVal) received |= (1 << i);
    delayMicroseconds(bitPeriod);
  }

  // ---- CHECK STOP BIT ----
  if (digitalRead(RX_PIN) != 1)
    return 0xFE;  // stop bit error

  return received;
}

void loop() {
  byte b = readByte();

  if (b < 0xF0) {  // valid byte
    Serial.print((char)b);
  }
}
