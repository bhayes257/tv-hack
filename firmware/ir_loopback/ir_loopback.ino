// Loopback test: the IR LED sends a test code every 2 seconds and the VS1838B receiver
// on the same breadboard should hear it. Proves the LED + transistor circuit transmits.
//
// The test code uses a made-up Samsung device address (0x1111), so a TV in the room ignores it.
//
// Wiring:
//   Receiver (unchanged): OUT -> D14, GND -> GND, VCC -> 3V3
//   Sender: D4 -> 1k resistor -> PN2222 base
//           PN2222 emitter -> GND (top row)
//           PN2222 collector -> IR LED short leg; IR LED long leg -> 100 ohm resistor -> VIN (5V)
#include <IRrecv.h>
#include <IRsend.h>
#include <IRutils.h>

const uint16_t SEND_PIN = 4;
const uint16_t RECV_PIN = 14;
const uint64_t TEST_CODE = 0x111140BF;  // Samsung format, harmless address

IRsend irsend(SEND_PIN);
IRrecv irrecv(RECV_PIN, 1024, 50, true);
decode_results results;
unsigned long lastSend = 0;
int sent = 0;

void setup() {
  Serial.begin(115200);
  irsend.begin();
  irrecv.enableIRIn();
  Serial.println("Loopback test ready");
}

void loop() {
  if (millis() - lastSend > 2000) {
    lastSend = millis();
    sent++;
    irsend.sendSAMSUNG(TEST_CODE);
    Serial.printf("SENT #%d 0x%llX\n", sent, TEST_CODE);
  }
  if (irrecv.decode(&results)) {
    Serial.print("HEARD ");
    Serial.print(typeToString(results.decode_type, results.repeat));
    Serial.print(" 0x");
    Serial.println(uint64ToString(results.value, 16));
    irrecv.resume();
  }
}
