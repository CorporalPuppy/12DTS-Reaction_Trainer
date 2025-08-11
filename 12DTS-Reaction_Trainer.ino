#include <TM1637Display.h>

#define CLK 26
#define DIO 27

TM1637Display display(CLK, DIO);


void setup() {
  // put your setup code here, to run once:
  display.setBrightness(7);  // Highest brightness level
}

void loop() {
  // put your main code here, to run repeatedly:
  display.showNumberDec(7777);
}
