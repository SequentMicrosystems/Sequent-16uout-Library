/*
  Button and LEDs example for Sequent Microsystems Sixteen 0-10V Analog Outputs HAT
    -->https://github.com/SequentMicrosystems/Sequent-16uout-Library

  Each push of the button on the card moves the lit LED one position and sets
  output 1 to (LED number * 0.5) V. See the outputs example for the wiring options.
*/
#include <SM_16UOUT.h>

SM_16UOUT card(0);
uint8_t led = 1;

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Sixteen 0-10V Outputs card NOT detected!");
    return;
  }
  card.writeLed((uint16_t)0); // all LEDs off
  card.writeLed(led, true);
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  if (card.readButtonLatch()) { // pushed since the last call
    card.writeLed(led, false);
    led++;
    if (led > SM_16UOUT_LED_CH_NO) {
      led = 1;
    }
    card.writeLed(led, true);
    card.writeVoltage(1, led * 0.5);
    Serial.print("LED ");
    Serial.print(led);
    Serial.print(", LEDs bitmap: ");
    Serial.print(card.readLed(), BIN);
    Serial.print(", output 1: ");
    Serial.print(card.readVoltage(1), 3);
    Serial.println(" V");
  }
  delay(50);
}
