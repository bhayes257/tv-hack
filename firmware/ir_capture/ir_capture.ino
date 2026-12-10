// IR capture: point a remote at the VS1838B receiver and press buttons.
// Prints the protocol and code for each press over serial (115200 baud).
//
// Wiring (receiver dome facing you, legs down: OUT, GND, VCC from left to right):
//   receiver OUT -> ESP32 D14
//   receiver GND -> ESP32 GND
//   receiver VCC -> ESP32 3V3
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t RECV_PIN = 14;
IRrecv irrecv(RECV_PIN, 1024, 50, true);  // pin, buffer size, timeout (ms), save buffer
decode_results results;

const int LED_PIN = 2;  // blue on-board LED flashes on each received signal

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  irrecv.enableIRIn();
  Serial.println("IR capture ready: point the remote at the receiver and press a button.");
}

void loop() {
  if (irrecv.decode(&results)) {
    digitalWrite(LED_PIN, HIGH);
    Serial.print("CODE ");
    Serial.print(typeToString(results.decode_type, results.repeat));
    Serial.print(" 0x");
    Serial.print(uint64ToString(results.value, 16));
    Serial.print(" bits=");
    Serial.println(results.bits);
    if (results.decode_type == decode_type_t::UNKNOWN) {
      Serial.println(resultToSourceCode(&results));  // raw timings for unknown signals
    }
    irrecv.resume();
    delay(50);
    digitalWrite(LED_PIN, LOW);
  }
}
