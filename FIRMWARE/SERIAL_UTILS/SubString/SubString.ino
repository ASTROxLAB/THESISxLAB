#define GLOBAL_BAUDRATE 115200
#define SERIAL_FROM_SUB_TX 27
#define SERIAL_FROM_SUB_RX 26

void setup() {
  Serial.begin(GLOBAL_BAUDRATE);
  Serial2.begin(GLOBAL_BAUDRATE, SERIAL_8N1, SERIAL_FROM_SUB_RX, SERIAL_FROM_SUB_TX);
}

void loop() {
  if (Serial2.available() > 0) {
    String data2read = Serial2.readStringUntil('\n');
    String TDS = data2read.substring(0,4);
    String Tem = data2read.substring(5,9);
    String ph = data2read.substring(10,14);
    String OX = data2read.substring(15,20);
    Serial.print(TDS);
    Serial.print("\t");
    Serial.print(Tem);
    Serial.print("\t");
    Serial.print(ph);
    Serial.print("\t");
    Serial.println(OX);

  }
}
