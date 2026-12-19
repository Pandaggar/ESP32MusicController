#include <Arduino.h>

#define BUTTONPIN1 33
#define BUTTONPIN2 32
#define DEBOUNCETIME 50 //time in milliseconds for button debounce compensation

// put function declarations here:
int myFunction(int, int);

//Variables
int currentState1;
int prevFlickerState1 = LOW;
int prevSteadyState1 = LOW;
int currentState2;
int prevFlickerState2 = LOW;
int prevSteadyState2 = LOW;

unsigned long lastDebounceTime1 = 0;  // the last time the output pin was toggled
unsigned long lastDebounceTime2 = 0;  // the last time the output pin was toggled


void setup() {
  //initializing button pins as pullup inputs
  pinMode(BUTTONPIN1,INPUT_PULLUP);
  pinMode(BUTTONPIN2,INPUT_PULLUP);
  //starting connection to serial monitor
  Serial.begin(9600);
}

void loop() {
  //reading button pins
  currentState1 = digitalRead(BUTTONPIN1);
  currentState2 = digitalRead(BUTTONPIN2);
  
  if(currentState1 != prevFlickerState1){
    lastDebounceTime1 = millis(); //reset debounce and flickers
    prevFlickerState1 = currentState1;
  }  
  if(currentState2 != prevFlickerState2){
    lastDebounceTime2 = millis(); //reset debounce and flickers
    prevFlickerState2 = currentState2; 
  }  

  if((millis() - lastDebounceTime1) > DEBOUNCETIME){
    if(prevSteadyState1 == HIGH && currentState1 == LOW){
      Serial.println("But1Pressed (HIGH to LOW) ");
    } else if(prevSteadyState1 == LOW && currentState1 == HIGH){
      Serial.println("But1Released (LOW to HIGH) ");
    }
    prevSteadyState1 = currentState1;
  }

  if((millis() - lastDebounceTime2) > DEBOUNCETIME){
    if(prevSteadyState2 == HIGH && currentState2 == LOW){
      Serial.println("But2Pressed (HIGH to LOW) ");
    } else if(prevSteadyState2 == LOW && currentState2 == HIGH){
      Serial.println("But2Released (LOW to HIGH) ");
    }
    prevSteadyState2 = currentState2;
  }

}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}