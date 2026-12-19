#include <Arduino.h>
#include <ezButton.h>
#include <BleKeyboard.h>
#include "driver/rtc_io.h"

#define DEBOUNCETIME 50 //time in milliseconds for button debounce compensation

//pinouts
#define BUTTONPIN1 4
#define BUTTONPIN2 7
#define LEDPIN 8
//rtc stuff

#define BUTTON_PIN_BITMASK(GPIO) (1ULL << GPIO)  // 2 ^ GPIO_NUMBER in hex
#define USE_EXT0_WAKEUP          1               // 1 = EXT0 wakeup, 0 = EXT1 wakeup
#define WAKEUP_GPIO              GPIO_NUM_4     // Only RTC IO are allowed - ESP32 Pin example
RTC_DATA_ATTR int bootCount = 0;




//objects
ezButton button1(BUTTONPIN1);
ezButton button2(BUTTONPIN2);
BleKeyboard bleKeyboard("ESP32 Media Remote");

// put function declarations here:
void print_wakeup_reason();
int myFunction(int, int);
void status(int);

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
  //increment & print bootcount
  bootCount = bootCount + 1;
  Serial.println("Boot number: " + String(bootCount));
  print_wakeup_reason();
  //initializing button pins as pullup inputs
  button1.setDebounceTime(DEBOUNCETIME);
  button2.setDebounceTime(DEBOUNCETIME);
  //blue Status LED
  pinMode(LEDPIN, OUTPUT);
  status(2);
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
    double 
    elapsed3 = abs(static_cast<double>(currentTime3-prevTime3))/1000.0;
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
    else if(elapsed2 >= pressTime && elapsed2 <= 4){
      bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
    }else if(elapsed2 >= 4){
      esp_deep_sleep_enable_gpio_wakeup(BUTTON_PIN_BITMASK(WAKEUP_GPIO), ESP_GPIO_WAKEUP_GPIO_LOW);
      Serial.println("Going to sleep now...");
      status(1);
      Serial.flush();
      esp_deep_sleep_start();
    }

    elapsed1 = 0;
    elapsed2 = 0;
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
    digitalWrite(LEDPIN, LOW);  // LED ON
    delay(2500);
    digitalWrite(LEDPIN, HIGH);  // LED OFF
    delay(2500);
  }
}

void print_wakeup_reason() {
  esp_sleep_wakeup_cause_t wakeup_reason;

  wakeup_reason = esp_sleep_get_wakeup_cause();

  switch (wakeup_reason) {
    case ESP_SLEEP_WAKEUP_EXT0:     Serial.println("Wakeup caused by external signal using RTC_IO"); break;
    case ESP_SLEEP_WAKEUP_EXT1:     Serial.println("Wakeup caused by external signal using RTC_CNTL"); break;
    case ESP_SLEEP_WAKEUP_TIMER:    Serial.println("Wakeup caused by timer"); break;
    case ESP_SLEEP_WAKEUP_TOUCHPAD: Serial.println("Wakeup caused by touchpad"); break;
    case ESP_SLEEP_WAKEUP_ULP:      Serial.println("Wakeup caused by ULP program"); break;
    default:                        Serial.printf("Wakeup was not caused by deep sleep: %d\n", wakeup_reason); break;
  }
}