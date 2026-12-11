#include <IRremote.hpp>

const int IRpin = A3;

int buttonValue = -1;
uint32_t receivedValue;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IRpin, ENABLE_LED_FEEDBACK);

  Serial.println("IR Receiver Ready");
}

void loop() {
  if (IrReceiver.decode()) {

    receivedValue = IrReceiver.decodedIRData.decodedRawData;

    switch (receivedValue) {

      case 0x9768FF00:
        buttonValue = 0;
        break;
      case 0xCF30FF00:
        buttonValue = 1;
        break;
      case 0xE718FF00:
        buttonValue = 2;
        break;
      case 0x857AFF00:
        buttonValue = 3;
        break;
      case 0xEF10FF00:
        buttonValue = 4;
        break;
      case 0xC738FF00:
        buttonValue = 5;
        break;
       case 0xA55AFF00:
        buttonValue = 6;
        break;
      case 0xBD42FF00:
        buttonValue = 7;
        break;
      case 0xB54AFF00:
        buttonValue = 8;
        break;
      case 0xAD52FF00:
        buttonValue = 9;
        break;

      default:
        buttonValue = -1;
        break;
    }

    Serial.print("Hex: ");
    Serial.print(receivedValue, HEX);

    Serial.print(" | Button Integer: ");
    Serial.println(buttonValue);

    IrReceiver.resume();
  }
}
