#include <TM1637Display.h>  // 4 Segment display library
#include "pitches.h"
#include "ezButton.h"

// 4 Segment displays definitions
#define CLK 26
#define DIO 27
TM1637Display display(CLK, DIO);

// Button Configurations
ezButton button1(19);
ezButton button2(18);
ezButton button3(5);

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

  button1.setDebounceTime(50);
  button2.setDebounceTime(50);
  button3.setDebounceTime(50);
}


void loop() {
  button1.loop();
  button2.loop();
  button3.loop();
  
  if (button1.getState() == LOW) {
    Serial.println("Button 1 Pressed");
  }
  if (button2.getState() == LOW) {
    Serial.println("Button 2 Pressed");
  }
  if (button3.getState() == LOW) {
    Serial.println("Button 3 Pressed");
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


int generateRandomDisplay(int minNum, int maxNum) {
  int currentRandomNum = random(minNum, maxNum);
  
  return currentRandomNum;
}