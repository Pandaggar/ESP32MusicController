#include <Arduino.h>
#include <ezButton.h>
#include <BleKeyboard.h>
#define DEBOUNCETIME 50 //time in milliseconds for button debounce compensation

//pinouts
#define BUTTONPIN1 33
#define BUTTONPIN2 32

//objects
ezButton button1(BUTTONPIN1);
ezButton button2(BUTTONPIN2);
BleKeyboard bleKeyboard("ESP32 Media Remote");

// put function declarations here:
int myFunction(int, int);

//Variables
double pressTime = 0.5;


//Timer 1
unsigned long prevTime1 = 0;
unsigned long currentTime1 = 0;
double elapsed1 = 0;

//Timer 2
unsigned long prevTime2 = 0;
unsigned long currentTime2 = 0;
double elapsed2 = 0;

//Timer 3
unsigned long prevTime3 = 0;
unsigned long currentTime3 = 0;
double elapsed3 = 0;

void setup() {
  //starting connection to serial monitor
  Serial.begin(9600);
  //initializing button pins as pullup inputs
  button1.setDebounceTime(DEBOUNCETIME);
  button2.setDebounceTime(DEBOUNCETIME);
  bleKeyboard.begin();
}

void loop() {
  if(bleKeyboard.isConnected()){
    button1.loop();
    button2.loop();

    if(button1.isPressed()){
      Serial.println("B1 Pressed");
      prevTime1 = millis();
    }

    if(button1.isReleased()){
      Serial.println("B1 Released");
      currentTime1 = millis();
      prevTime3 = millis();
      elapsed1 = (currentTime1-prevTime1)/1000.0;
      Serial.println(elapsed1);
    }

    if(button2.isPressed()){
      Serial.println("B2 Pressed");
      prevTime2 = millis();
    }

    if(button2.isReleased()){
      Serial.println("B2 Released");
      currentTime2 = millis();
      currentTime3 = millis();
      elapsed2 = (currentTime2-prevTime2)/1000.0;
      Serial.println(elapsed2);
    }

    //key press logic
    elapsed3 = abs((double)(currentTime3-prevTime3))/1000;
    bool doublePress = (elapsed3>0 && elapsed3<=pressTime);
    if(doublePress){
      bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
      Serial.println("pause play");
      prevTime3 = millis();
      currentTime3 = millis();
    }
    
    if(elapsed1 > 0 && elapsed1 <= pressTime && !doublePress){
      bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
    }
    else if(elapsed1 >= pressTime){
      bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
    }
    
    if(elapsed2 > 0 && elapsed2 <= pressTime && !doublePress){
      bleKeyboard.write(KEY_MEDIA_VOLUME_UP);  
    }
    else if(elapsed2 >= pressTime){
      bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
    }

    elapsed1 = 0;
    elapsed2 = 0;
  }
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}