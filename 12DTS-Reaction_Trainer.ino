#include <TM1637Display.h>  // 4 Segment display library
#include "pitches.h"

// 4 Segment displays definitions
#define CLK 26
#define DIO 27

//Constants
const int variableResistorPin = 32;
const int buzzerPin = 21;
const int buttonPins[] = {16, 18, 17, 4};
const int buttonPinsSize = sizeof(buttonPins)/sizeof(buttonPins[0]);

TM1637Display display(CLK, DIO);

// Button Debouncing
int longTermButtonStates[buttonPinsSize] = {};  // The button state overall
int lastButtonReadings[buttonPinsSize] = {};  // The imediate last button reading (includes fluctuations)

unsigned long lastDebounceTimes[buttonPinsSize] = {};
unsigned long debounceDelay = 25;  // The acceptable delay in which we read the overall button state

// Input Variables
int waitingInput = false;
int randomButtonNum = 0;
int randomResistorNum = 0;
// Input Modes
int buttonMode = false;
int resistorMode = false;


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
  if (waitingInput == false) {
    int randomMode = random(1,3);  // choose a mode to be in

    if (randomMode == 1){
      playAudio(1, 120);
      randomButtonNum = displayRandomGenNum(1, 5);
      buttonMode = true;
      resistorMode = false;
      Serial.println("Button Mode");
    }
    else if (randomMode == 2){
      playAudio(2, 120);
      randomResistorNum = displayRandomGenNum(1, 4);
      resistorMode = true;
      buttonMode = false;
      Serial.println("Resistor Mode");
    }
    waitingInput = true;
  }
  
  if (waitingInput == true) {
    if (buttonMode == true && resistorMode == false) {
      Serial.print("state: ");
      Serial.println(digitalRead(randomButtonNum - 1));
      bool buttonPressed = debounceButtonReadings(buttonPins[randomButtonNum - 1], randomButtonNum - 1);
      if (buttonPressed) {
        waitingInput = false;
      }
    }  
    else {
      int resistorReading = analogRead(variableResistorPin);
      // halfway is 2047.5
      if (resistorReading < 1023 && randomResistorNum == 1){  // margin of error for a 0 value extreme left
        waitingInput = false;
      }
      else if (resistorReading > 1023 && resistorReading < 3070 && randomResistorNum == 2) {
        waitingInput = false;
      }
      else if (resistorReading > 3070 && randomResistorNum == 3) {
        waitingInput = false;
      }   
    }
  } 
}


void playAudio(int inputMode, int tempo) {
  if (inputMode == 1) {
    int melody[] = {NOTE_C4, 4};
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
  else {
    int melody[] = {NOTE_C5, 4};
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


int displayRandomGenNum(int minNum, int maxNum) {
  // min is inclusive and max is exlucisve
  int randomNum = random(minNum, maxNum);
  display.showNumberDec(randomNum);
  
  return randomNum;
}