#include <Arduino.h>
#include <ezButton.h>
#define DEBOUNCETIME 50 //time in milliseconds for button debounce compensation

#define BUTTONPIN1 33
#define BUTTONPIN2 32

//objects
ezButton button1(BUTTONPIN1);
ezButton button2(BUTTONPIN2);

// put function declarations here:
int myFunction(int, int);

//Variables



//Timer 1
unsigned long prevTime1 = 0;
unsigned long currentTime1 = 0;
bool timing1 = false;
double elapsed1 = 0;

//Timer 2
unsigned long prevTime2 = 0;
unsigned long currentTime2 = 0;
bool timing2 = false;
double elapsed2 = 0;

void setup() {
  //starting connection to serial monitor
  Serial.begin(9600);
  //initializing button pins as pullup inputs
  button1.setDebounceTime(DEBOUNCETIME);
  button2.setDebounceTime(DEBOUNCETIME);
}

void loop() {
  button1.loop();
  button2.loop();

  if(button1.isPressed()){
    Serial.println("B1 Pressed");
    if(timing1 == false){
      timing1 = true;
      prevTime1 = millis();
    }
  }

  if(button1.isReleased()){
    Serial.println("B1 Released");
    if(timing1 == true){
      timing1 = false;
      currentTime1 = millis();
      elapsed1 = (currentTime1-prevTime1)/1000.0;
      Serial.println(elapsed1);
    }
  }

  if(button2.isPressed()){
    Serial.println("B2 Pressed");
    if(timing2 == false){
      timing2 = true;
      prevTime2 = millis();
    }
  } 

  if(button2.isReleased()){
    Serial.println("B2 Released");
    if(timing2 == true){
      timing2 = false;
      currentTime2 = millis();
      elapsed2 = (currentTime2-prevTime2)/1000.0;
      Serial.println(elapsed2);
    }
  }
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}