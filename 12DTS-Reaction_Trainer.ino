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
int longTermButtonStates[buttonPinsSize];  // The button state overall
int lastButtonReadings[buttonPinsSize];  // The imediate last button reading (includes fluctuations)

unsigned long lastDebounceTimes[buttonPinsSize];

// Input Variables
bool waitingInput = false;
int randomButtonNum = 0;
int randomResistorNum = 0;
//previous run values
int prevResistorNum;
// Input Modes
bool buttonMode = false;
bool resistorMode = false;
// Button Goals and Patterns
int goalQuantity = 5;
int currentQuantity = 0;

bool runningProgram = false;
int startTime = 0;

// musics
int shortTermBeep[] = {NOTE_C4, 4};
int newButtonMode[] = {NOTE_F4, 8, NOTE_G4, 8, NOTE_A4, 4, NOTE_C5, 4,};
int newResistorMode[] = {NOTE_C5, 8, NOTE_C5, 8, NOTE_C5, 8, NOTE_C5, 8, NOTE_B4, 8, NOTE_A4, 8};
int conditionMet[] = {NOTE_A4, 8, NOTE_B4, 16, NOTE_B4, 16, NOTE_B4, 4, NOTE_A4, 8, NOTE_B4, 16, NOTE_B4, 16, NOTE_B4, 4, REST, -8, NOTE_D5, 16, REST, 4,};
//scores
int highestScore;

int buttonChecked[2];


bool debounceButtonReadings(int buttonPin, int pinIndex, int debounceDelay = 25) {
  int reading = digitalRead(buttonPin);
 
  if (reading != lastButtonReadings[pinIndex]) {
    lastDebounceTimes[pinIndex] = millis();
  }

  if ((millis() - lastDebounceTimes[pinIndex]) > debounceDelay) {
    if (reading != longTermButtonStates[pinIndex]) {
      longTermButtonStates[pinIndex] = reading;

      if (longTermButtonStates[pinIndex] == LOW) {
        Serial.print("Button Pressed: ");
        Serial.println(pinIndex + 1);
        return true;
      }
    }
  }

  lastButtonReadings[pinIndex] = reading;
  return false;
}


void setup() {
  randomSeed(analogRead(2));  // truly randomize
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
  // Set Program Mode
  if (runningProgram == false && checkStartProgram() == true) {
    chooseProgram();
    startTime = millis();
  }

  // short term goal
  if (waitingInput == false && runningProgram == true) {
    if (buttonMode == true && resistorMode == false) {
      playAudio(shortTermBeep, sizeof(shortTermBeep) / sizeof(shortTermBeep[0]), 120);
      randomButtonNum = displayRandomGenNum(1, 5);
      waitingInput = true;
    }
    // generate random resistor numbers
    else if (buttonMode == false && resistorMode == true) {
      playAudio(shortTermBeep, sizeof(shortTermBeep) / sizeof(shortTermBeep[0]), 120);
      randomResistorNum = random(1, 4);
      while (randomResistorNum == prevResistorNum) {
        randomResistorNum = random(1, 4);
      }
      Serial.println(randomResistorNum);
      display.showNumberDec(randomResistorNum);
      waitingInput = true;
    }
  }

  // Await Input to fufill short term goal
  if (waitingInput == true) {
    if (buttonMode == true && resistorMode == false) {
      bool buttonPressed = debounceButtonReadings(buttonPins[randomButtonNum - 1], randomButtonNum - 1);
      if (buttonPressed) {
        currentQuantity += 1;
        waitingInput = false;
      }
    } 
    else if (buttonMode == false && resistorMode == true) {
      int resistorReading = analogRead(variableResistorPin);
      if (resistorReading < 1023 && randomResistorNum == 1){  // margin of error for a 0 value extreme left
        currentQuantity += 1;
        waitingInput = false;
      }
      else if (resistorReading > 1023 && resistorReading < 3070 && randomResistorNum == 2) {
        currentQuantity += 1;
        waitingInput = false;
      }
      else if (resistorReading > 3070 && randomResistorNum == 3) {
        currentQuantity += 1;
        waitingInput = false;
      }
      // update preivous values
      if (waitingInput == false) {
        prevResistorNum = randomResistorNum;
      }  
    }
  }
  
  // check if win conidion has been met
  if (currentQuantity >= goalQuantity) {
    winCondition();
  }
}


bool checkStartProgram(){
  bool button1State = debounceButtonReadings(buttonPins[0], 0);
  bool button2State = debounceButtonReadings(buttonPins[1], 1);
  
  Serial.print(button1State);
  Serial.print(" : ");
  Serial.println(button2State);
  if (button1State == true && button2State == true){
    return true;
  }
  // for (int i = 0; i < 2; i++) {
  //   if (debounceButtonReadings(buttonPins[i], i, 10)){
  //     Serial.println("button pressed");
  //     buttonChecked[i] == 1;
  //   }
  // }

  // if (buttonChecked[0] == 1 && buttonChecked[1] == 1) {
  //   return true;
  // }

  // for (int i : buttonChecked){
  //   Serial.println(i);
  // }
  return false;
}


void winCondition(){
  playAudio(conditionMet, sizeof(conditionMet) / sizeof(conditionMet[0]), 98);
  currentQuantity = 0;
  buttonMode = false;
  resistorMode = false;
  runningProgram = false;

  int duration = millis() - startTime;
  duration = duration / 1000;
  Serial.print("WON GAME in ");
  Serial.print(duration);
  Serial.println(" seconds");
  displayScore(duration);
  // update high score
  if (duration < highestScore) {
    highestScore = duration;
  }
}


void displayScore(int currScore){
  int displayScore;
  int modifiedHighScore;
  if (highestScore > 99){
    modifiedHighScore = currScore;
  } else {
    modifiedHighScore = highestScore * 100;
    displayScore = modifiedHighScore + currScore;
  }
  display.showNumberDec(currScore, true);
  delay(500);
  display.clear();
  delay(200);
  display.showNumberDec(currScore, true);
  delay(500);
  display.clear();
  delay(200);
  display.showNumberDec(displayScore, true);
}


void chooseProgram(){
  int randomMode = random(1,3);  // choose a mode to be in
  if (randomMode == 1){
    currentQuantity = 0;
    buttonMode = true;
    resistorMode = false;
    Serial.println("BUTTON MODE");
    playAudio(newButtonMode, sizeof(newButtonMode) / sizeof(newButtonMode[0]), 174);
  }
  else {
    currentQuantity = 0;
    resistorMode = true;
    buttonMode = false;
    Serial.println("RESISTOR MODE");

    int resistorReading = analogRead(variableResistorPin);
    if (resistorReading < 1023) {  // margin of error for a 0 value extreme left
      prevResistorNum = 1;
    }
    else if (resistorReading > 1023 && resistorReading < 3070) {
      prevResistorNum = 2;
    }
    else if (resistorReading > 3070) {
      prevResistorNum = 3;
    }
    playAudio(newResistorMode, sizeof(newResistorMode) / sizeof(newResistorMode[0]), 180);
  }

  waitingInput = false;
  runningProgram = true;
}


void playAudio(int melody[], int length, int tempo) {
  int notes = length / 2;
  int wholenote = (60000 * 4) / tempo;
  int divider = 0, noteDuration = 0;

  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {

    // calculates the duration of each note
    divider = melody[thisNote + 1];
    Serial.println(divider);
    if (divider > 0) {
      // regular note, just proceed
      noteDuration = (wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative durations!!
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }
    Serial.println(noteDuration);
    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzerPin, melody[thisNote], noteDuration * 0.9);

    // Wait for the specief duration before playing the next note.
    delay(noteDuration);

    // stop the waveform generation before the next note.
    noTone(buzzerPin);
  }
}


int displayRandomGenNum(int minNum, int maxNum) {
  // min is inclusive and max is exlucisve
  int randomNum = random(minNum, maxNum);
  display.showNumberDec(randomNum);
  
  return randomNum;
}