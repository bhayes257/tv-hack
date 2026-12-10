// Serial-controlled IR sender for testing codes on the TV.
// Send a line "SEND E0E040BF" (Samsung code in hex): the ESP32 sends it once.
// Any other line is ignored, so stray serial text can never trigger a send.
// The on-board receiver reports what it heard, confirming the LED actually transmitted.
//
// Wiring: see firmware/ir_loopback (same breadboard).
#include <IRrecv.h>
#include <IRsend.h>
#include <IRutils.h>

const uint16_t SEND_PIN = 4;
const uint16_t RECV_PIN = 14;

IRsend irsend(SEND_PIN);
IRrecv irrecv(RECV_PIN, 1024, 50, true);
decode_results results;
String line;

void setup() {
  Serial.begin(115200);
  irsend.begin();
  irrecv.enableIRIn();
  Serial.println("READY: send a line like SEND E0E040BF");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      line.trim();
      if (line.startsWith("SEND ")) {
        uint64_t code = strtoull(line.c_str() + 5, nullptr, 16);
        irsend.sendSAMSUNG(code);
        Serial.printf("SENT 0x%llX\n", code);
      }
      line = "";
    } else {
      line += c;
    }
  }
  if (irrecv.decode(&results)) {
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint < 200) { irrecv.resume(); return; }  // don't flood the Mac with noise
    lastPrint = millis();
    Serial.print("HEARD ");
    Serial.print(typeToString(results.decode_type, results.repeat));
    Serial.print(" 0x");
    Serial.println(uint64ToString(results.value, 16));
    irrecv.resume();
  }
}
