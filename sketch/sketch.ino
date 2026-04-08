#define DATA_PIN   23
#define CLOCK_PIN  18
#define LATCH_PIN  5

const char* qNames[8] = {"QA", "QB", "QC", "QD", "QE", "QF", "QG", "QH"};

void shiftOut595(uint8_t data) {
  // LSB first → QA first
  for (int i = 0; i < 8; i++) {
    digitalWrite(CLOCK_PIN, LOW);
    digitalWrite(DATA_PIN, (data >> i) & 0x01);
    digitalWrite(CLOCK_PIN, HIGH);
  }
}

void write595(uint8_t ic2, uint8_t ic1) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut595(ic2);   // IC2 FIRST
  shiftOut595(ic1);   // IC1 SECOND
  digitalWrite(LATCH_PIN, HIGH);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=================================");
  Serial.println("74HC595 – 16 LED DEBUG MODE");
  Serial.println("Order: IC1(QA→QH) then IC2(QA→QH)");
  Serial.println("=================================");

  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  write595(0x00, 0x00);
  Serial.println("All outputs cleared\n");
}

void loop() {

  // LEDs 1–8 (IC1)
  for (int i = 0; i < 8; i++) {
    uint8_t ic1 = 1 << i;
    uint8_t ic2 = 0x00;

    Serial.println("---------------------------------");
    Serial.print("LED #: ");
    Serial.println(i + 1);
    Serial.print("IC   : IC1  Output: ");
    Serial.println(qNames[i]);
    Serial.print("IC1 byte: 0b");
    Serial.println(ic1, BIN);
    Serial.print("IC2 byte: 0b");
    Serial.println(ic2, BIN);

    write595(ic2, ic1);
    delay(600);
  }

  // LEDs 9–16 (IC2)
  for (int i = 0; i < 8; i++) {
    uint8_t ic1 = 0x00;
    uint8_t ic2 = 1 << i;

    Serial.println("---------------------------------");
    Serial.print("LED #: ");
    Serial.println(i + 9);
    Serial.print("IC   : IC2  Output: ");
    Serial.println(qNames[i]);
    Serial.print("IC1 byte: 0b");
    Serial.println(ic1, BIN);
    Serial.print("IC2 byte: 0b");
    Serial.println(ic2, BIN);

    write595(ic2, ic1);
    delay(600);
  }
}
