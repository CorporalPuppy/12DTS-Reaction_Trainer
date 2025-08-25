#include <TM1637Display.h>  // 4 Segment display library
#include "pitches.h"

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

//Buzzer Setups
int buzzerPin = 21;

int generatingNumberMelody[] = {
  NOTE_C4, 4,
};

int longestTime = 0;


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
    playAudio(120);
    currentRandomNum = generateRandomDisplay(1, 4);
    display.showNumberDec(currentRandomNum);
    waitingInput = true;
  }
  
  if (waitingInput == true) {
    bool buttonPressed = debounceButtonReadings(buttonPins[currentRandomNum - 1], currentRandomNum - 1);
    if (buttonPressed) {
      waitingInput = false;
    }
    // // Check every button debouncing
    // for (int i = 0; i < buttonPinsSize; i++) {
    //   bool buttonPressed = debounceButtonReadings(buttonPins[i], i);
    //   if (buttonPressed){  
    //     Serial.print("Button Pressed: ");
    //     Serial.println(i + 1);
    //     if ((i + 1) == currentRandomNum){
    //       waitingInput = false;
    //     }
    //   }
    // }
  } 
}


void playAudio(int tempo) {
  int melody[]= {
    NOTE_C4, 4,
  };
  int notes = sizeof(melody) / sizeof(melody[0]) / 2;
  int wholenote = (6000 * 4) / tempo;
  int divider = 0, noteDuration = 0;
  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {

    // calculates the duration of each note
    divider = melody[thisNote + 1];
    if (divider > 0) {
      // regular note, just proceed
      noteDuration = (wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative durations!!
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }

    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzerPin, melody[thisNote], noteDuration * 0.9);

    // Wait for the specief duration before playing the next note.
    delay(noteDuration);

    // stop the waveform generation before the next note.
    noTone(buzzerPin);
  }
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
        Serial.print("Button Pressed: ");
        Serial.println(buttonPin + 1);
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