/*
  Watchdog and RS485 settings example for Sequent Microsystems Sixteen 0-10V Analog Outputs HAT
    -->https://github.com/SequentMicrosystems/Sequent-16uout-Library

  The card has a watchdog timer. If it is not reloaded within the period, the card
  cuts the power it supplies to the host for the "off period", then restores it.
  This example sets the watchdog period, reloads it regularly and prints the
  RS485 port settings. See the outputs example for the wiring options.
*/
#include <SM_16UOUT.h>

SM_16UOUT card(0);

void setup() {
  uint8_t mode, stopBits, parity, address;
  uint32_t baud;

  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Sixteen 0-10V Outputs card NOT detected!");
    return;
  }
  card.wdtSetPeriod(30);   // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, initial period: ");
  Serial.print(card.wdtGetInitPeriod());
  Serial.print(" s, off period: ");
  Serial.print(card.wdtGetOffPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());

  if (card.readRS485Config(&mode, &baud, &stopBits, &parity, &address)) {
    if (mode == 0) {
      Serial.println("RS485 port free (Modbus disabled)");
    } else {
      Serial.print("Modbus RTU slave, address ");
      Serial.print(address);
      Serial.print(", ");
      Serial.print(baud);
      Serial.print(" baud, stop bits ");
      Serial.print(stopBits);
      Serial.print(", parity ");
      Serial.println(parity);
    }
  }
}

void loop() {
  if (card.isAlive()) {
    card.wdtReload();
  }
  delay(10000);
}
