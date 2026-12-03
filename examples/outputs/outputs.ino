/*
  Analog outputs example for Sequent Microsystems Sixteen 0-10V Analog Outputs HAT
    -->https://github.com/SequentMicrosystems/Sequent-16uout-Library
    Requirements: Any arduino card with I2C, Sixteen 0-10V Analog Outputs HAT from Sequent Microsystems

    Method 1:
      Connect I2C bus, 5V and GND from Arduino card to the Sixteen 0-10V Analog Outputs HAT, pin map below
     SIGNAL  CONNECTOR    SIGNAL
      ---------------------------
           -- 1|O O| 2--  +5V
   I2C SDA -- 3|O O| 4--  +5V
   I2C SCL -- 5|O O| 6--  GND
           -- 7|O O| 8--
       GND -- 9|O O|10--
           --11|O O|12--
           --13|O O|14--  GND
           --15|O O|16--
           --17|O O|18--
           --19|O O|20--  GND
           --21|O O|22--
           --23|O O|24--
       GND --25|O O|26--
           --27|O O|28--
           --29|O O|30--  GND
           --31|O O|32--
           --33|O O|34--  GND
           --35|O O|36--
           --37|O O|38--
       GND --39|O O|40--

    Method 2:
    Use Sequent Microsystems Uno, Nano, Teensy, Feather, ESP32 Raspberry Pi Replacement Kit with your preferred arduino processor
    -->https://sequentmicrosystems.com/products/raspberry-pi-replacement-card

    Method 3:
     Use the Sequent Microsystems ESP32-Pi Raspberry Pi replacement connected directly to the Sixteen 0-10V Outputs card.
     Set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1
     -->https://sequentmicrosystems.com/products/esp32-pi-low-cost-replacement-for-raspberry-pi
*/
#include <SM_16UOUT.h>

SM_16UOUT card(0); // stack level 0 (all DIP switches off)

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (card.begin()) {
    uint8_t major = 0, minor = 0;
    Serial.print("Sixteen 0-10V Outputs card detected");
    if (card.readFirmwareVersion(&major, &minor)) {
      Serial.print(", firmware ");
      Serial.print(major);
      Serial.print(".");
      Serial.print(minor);
    }
    Serial.println();
  } else {
    Serial.println("Sixteen 0-10V Outputs card NOT detected!");
  }
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  // ramp all outputs from 0 to 10 V in 1 V steps, channel n is offset by n * 0.1 V
  for (uint8_t step = 0; step <= 10; step++) {
    for (uint8_t ch = 1; ch <= SM_16UOUT_U_OUT_CH_NO; ch++) {
      float v = step + (ch - 1) * 0.1;
      if (v > 10) {
        v = 10;
      }
      card.writeVoltage(ch, v);
    }
    Serial.print("Output 1: ");
    Serial.print(card.readVoltage(1), 3);
    Serial.print(" V, output 16: ");
    Serial.print(card.readVoltage(16), 3);
    Serial.println(" V");
    delay(1000);
  }
}
