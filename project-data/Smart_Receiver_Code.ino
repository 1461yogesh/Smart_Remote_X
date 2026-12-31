#define IR_RECEIVE_PIN 25
#define RAW_BUFFER_LENGTH 750

#include <IRremote.hpp>

void setup() {

    Serial.begin(115200);

    IrReceiver.begin(IR_RECEIVE_PIN);

    Serial.println("IR Receiver Ready");
    Serial.println("Press any remote button");
}

void loop() {

    if (IrReceiver.decode()) {

        Serial.println();
        Serial.println("========================");

        IrReceiver.printIRResultShort(&Serial);

        if (IrReceiver.decodedIRData.protocol != UNKNOWN) {

            Serial.print("Protocol: ");
            Serial.println(
                getProtocolString(
                    IrReceiver.decodedIRData.protocol
                )
            );

            Serial.print("Address: 0x");
            Serial.println(
                IrReceiver.decodedIRData.address,
                HEX
            );

            Serial.print("Command: 0x");
            Serial.println(
                IrReceiver.decodedIRData.command,
                HEX
            );

            Serial.print("Bits: ");
            Serial.println(
                IrReceiver.decodedIRData.numberOfBits
            );

            IrReceiver.printIRSendUsage(&Serial);
        }

        else {

            Serial.println("Unknown IR Signal");

            IrReceiver.printIRResultRawFormatted(
                &Serial, true
            );
        }

        Serial.println("========================");

        IrReceiver.resume();
    }
}