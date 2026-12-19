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
      elapsed2 = (currentTime2-prevTime2)/2000.0;
      Serial.println(elapsed2);
    }

    if(elapsed1 > 0 && elapsed1 <= 1){
      bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
    }
    if(elapsed1 >= 1 && elapsed1 <= 2){
      bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
    }
    
    if(elapsed2 > 0 && elapsed2 <= 1){
      bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
    }
    if(elapsed2 >= 1 && elapsed2 <= 2){
      // Wake up when GPIO 33 goes LOW (button pressed)
      esp_sleep_enable_timer_wakeup(5000);
      esp_deep_sleep_start();
    }
    

    elapsed1 = 0;
    elapsed2 = 0;
  }
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}