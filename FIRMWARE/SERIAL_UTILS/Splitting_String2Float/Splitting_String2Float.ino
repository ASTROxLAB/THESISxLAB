#define GLOBAL_BAUDRATE 115200
#define SERIAL_FROM_SUB_TX 27
#define SERIAL_FROM_SUB_RX 26
const int numberOfValue = 3;
String pieces[numberOfValue];
float firstValue, secodeValue, thirdValue, lastValue = 0;
String readString = ""; /* Read String from Serial*/
uint8_t Index = 0;
uint8_t lastIndex = 0;

void setup() {
  Serial.begin(GLOBAL_BAUDRATE);
  Serial2.begin(GLOBAL_BAUDRATE, SERIAL_8N1, SERIAL_FROM_SUB_RX, SERIAL_FROM_SUB_TX);
}

void loop() {
  // Check for data coming in from serial
  if (Serial2.available() > 0) {
    // Read the first byte and store it as a char
    char ch = Serial2.readStringUntil('\n');
    // Do all the processing here since this is the end of a line
    if (ch == '\n') {
      for (int i = 0; i < readString.length(); i++) {
        // Loop through each character and check if it's a comma
        if (readString.substring(i, i + 1) == ",") {
          // Grab the piece from the last index up to the current position and store it
          pieces[Index] = readString.substring(lastIndex, i);
          // Update the last position and add 1, so it starts from the next character
          lastIndex = i + 1;
          // Increase the position in the array that we store into
          Index++;
        }
        // If we're at the end of the string (no more commas to stop us)
        if (i == readString.length() - 1) {
          // Grab the last part of the string from the lastIndex to the end
          pieces[Index] = readString.substring(lastIndex, i);
        }
      }
      // Clear out string and Indexs to get ready for the next incoming string
      readString = "";
      Index = 0;
      lastIndex = 0;
    } else {
      readString += ch;
    }
  }
  firstValue = pieces[0].toFloat();
  secodeValue = pieces[1].toFloat();
  thirdValue = pieces[2].toFloat();
  lastValue = pieces[3].toFloat();
  Serial.print(firstValue);
  Serial.print(" ");
  Serial.print(secodeValue);
  Serial.print(" ");
  Serial.print(thirdValue);
  Serial.print(" ");
  Serial.println(lastValue);
}