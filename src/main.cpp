#include <Arduino.h>
#include <ezButton.h>
#include <BleKeyboard.h>

#define DEBOUNCETIME 50 //time in milliseconds for button debounce compensation

//pinouts
#define BUTTONPIN1 32
#define BUTTONPIN2 33
#define BUTTONPIN3 27
#define BUTTONPIN4 14
#define LEDPIN 2

#define KEY1 'd'
#define KEY2 'f'
#define KEY3 'j'
#define KEY4 'k'


//objects
ezButton button1(BUTTONPIN1);
ezButton button2(BUTTONPIN2);
ezButton button3(BUTTONPIN3);
ezButton button4(BUTTONPIN4);
BleKeyboard bleKeyboard("ESP32 Rythm Controller1");

// put function declarations here:
int myFunction(int, int);
void status(int);

//Variables
bool button1Pressed;
bool button2Pressed;
bool button3Pressed;
bool button4Pressed;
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
bool timing3 = true;

void setup() {
  //starting connection to serial monitor
  Serial.begin(9600);
  //initializing button pins as pullup inputs
  button1.setDebounceTime(DEBOUNCETIME);
  button2.setDebounceTime(DEBOUNCETIME);
  button3.setDebounceTime(DEBOUNCETIME);
  button4.setDebounceTime(DEBOUNCETIME);
  //blue Status LED
  pinMode(LEDPIN, OUTPUT);
  status(2);
  bleKeyboard.begin();
}

void loop() {
  if(bleKeyboard.isConnected()){
    status(0);    

    button1.loop();
    button2.loop();
    button3.loop();
    button4.loop();

    //Button -> Key1
    if(button1.isPressed()){
      Serial.println("B1 Pressed");
      bleKeyboard.press(KEY1);
    }

    if(button1.isReleased()){
      Serial.println("B1 Released");
      bleKeyboard.release(KEY1);
    }

    //Button -> Key2
    if(button2.isPressed()){
      Serial.println("B2 Pressed");
      bleKeyboard.press(KEY2);
    }

    if(button2.isReleased()){
      Serial.println("B2 Released");
      bleKeyboard.release(KEY2);
    }

    //Button -> Key3
    if(button3.isPressed()){
      Serial.println("B3 Pressed");
      bleKeyboard.press(KEY3);
    }

    if(button3.isReleased()){
      Serial.println("B3 Released");
      bleKeyboard.release(KEY3);
    }

    //Button -> Key4
    if(button4.isPressed()){
      Serial.println("B4 Pressed");
      bleKeyboard.press(KEY4);
    }

    if(button4.isReleased()){
      Serial.println("B4 Released");
      bleKeyboard.release(KEY4);
    }

    

  }else{
    status(3);
  }
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}

//Parameter type: (1 - sleep) (2 - wake up) (3 - Unconnected (BLE))
void status(int type){
  if(type == 2){
    digitalWrite(LEDPIN, LOW);  // LED ON
    delay(400);
    digitalWrite(LEDPIN, HIGH);  // LED OFF
    delay(200);
    digitalWrite(LEDPIN, LOW);  // LED ON
    delay(1000);
    digitalWrite(LEDPIN, HIGH);  // LED OFF
    delay(200);
  }else if(type == 1){
    digitalWrite(LEDPIN, LOW);  // LED ON
    delay(1000);
    digitalWrite(LEDPIN, HIGH);  // LED OFF
    delay(200);
    digitalWrite(LEDPIN, LOW);  // LED ON
    delay(400);
    digitalWrite(LEDPIN, HIGH);  // LED OFF
    delay(200);
  }else if(type == 3){
    currentTime3 = millis()-prevTime3;
    if(timing3){
      prevTime3 = millis();
      timing3 = false;
      digitalWrite(LEDPIN, LOW);  // LED ON
    }else if(currentTime3>= 2500 && currentTime3<=5000){
      digitalWrite(LEDPIN, HIGH);  // LED OFF
    }else{
      timing3 = true;
    }
  }else{
      digitalWrite(LEDPIN, LOW);  // LED OFF
  }
}
