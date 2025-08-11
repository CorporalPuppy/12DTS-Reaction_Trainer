#include <TM1637Display.h>

#define CLK 26
#define DIO 27

TM1637Display display(CLK, DIO);

int currentRandomNum;


void setup() {
  // put your setup code here, to run once:
  display.setBrightness(7);  // Highest brightness level
}


void loop() {
  generateRandomDisplay();
  delay(1000);
}


void generateRandomDisplay() {
  int maxDisplayNum = 10000;  // exclusive of last digit i.e 9999
  currentRandomNum = random(maxDisplayNum);
  display.showNumberDec(currentRandomNum);
}