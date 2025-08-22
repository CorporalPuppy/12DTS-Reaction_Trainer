#include <TM1637Display.h>  // 4 Segment display library


// 4 Segment displays definitions
#define CLK 26
#define DIO 27
TM1637Display display(CLK, DIO);

int buttonPins[3] = {19, 18, 5};
const int buttonPinsSize = sizeof(buttonPins)/sizeof(buttonPins[0]);

// Button Debouncing
int longTermButtonStates[buttonPinsSize] = {};  // The button state overall
int lastButtonReadings[buttonPinsSize] = {};  // The imediate last button reading (includes fluctuations)

unsigned long lastDebounceTimes[buttonPinsSize] = {};
unsigned long debounceDelay = 50;  // The acceptable delay in which we read the overall button state


int waitingInput = false;
int currentRandomNum = 0;

void setup() {
  // put your setup code here, to run once:
  display.setBrightness(7);  // Highest brightness level
  Serial.begin(9600);

  // set the pin modes of the  buttonpins
  for (int i = 0; i < buttonPinsSize; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  
  // Initilzie the element arrays to default values
  for (int i = 0; i < buttonPinsSize; i++) {
    longTermButtonStates[i] = HIGH;
    lastButtonReadings[i] = HIGH;
    lastDebounceTimes[i] = 0;
  }

}


void loop() {
  //server.handleClient();
  
  if (waitingInput == false) {
    currentRandomNum = generateRandomDisplay(1, 4);
    display.showNumberDec(currentRandomNum);
    waitingInput = true;
  }
  
  if (waitingInput == true) {
    // Check every button debouncing
    for (int i = 0; i < buttonPinsSize; i++) {
      bool buttonPressed = debounceButtonReadings(buttonPins[i], i);
      if (buttonPressed){
        if ((i + 1) == currentRandomNum){
          Serial.println("Succes!");
          waitingInput = false;
        }
        Serial.print("Button Pressed: ");
        Serial.println(i);
      }
    }
  }
}

void buttonPressed(int buttonPinIndex) {
    
}


bool debounceButtonReadings(int buttonPin, int pinIndex) {
  int reading = digitalRead(buttonPin);
 
  if (reading != lastButtonReadings[pinIndex]) {
    lastDebounceTimes[pinIndex] = millis();
  }

  if ((millis() - lastDebounceTimes[pinIndex]) > debounceDelay) {
    if (reading != longTermButtonStates[pinIndex]) {
      longTermButtonStates[pinIndex] = reading;

      if (longTermButtonStates[pinIndex] == LOW) {
        return true;
      }
    }
  }

  lastButtonReadings[pinIndex] = reading;
  return false;
}


int generateRandomDisplay(int minNum, int maxNum) {
  int currentRandomNum = random(minNum, maxNum);
  
  return currentRandomNum;
}