#include <Arduino.h>

#define LED_PIN 17
#define LED_PIN2 8
#define LED_PIN3 18

#define BTN_PIN 15
#define BTN_PIN2 16

#define ADC_PIN 4
#define adcResolutionBits 12
// #define VRef 3.3
#define VRef 1.75
// #define VRef 1.25 
// #define VRef 1.1 

volatile bool toggleLedState = false;
volatile bool buttonPressed  = false;

void IRAM_ATTR onBunttonInterrupt() {
  // if (!buttonPressed) {
    // buttonPressed  = true;
    // toggleLedState = !toggleLedState;
  // }  
  toggleLedState = !toggleLedState;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  
  pinMode(BTN_PIN, INPUT);  
  // pinMode(BTN_PIN2, INPUT);
  pinMode(BTN_PIN2,INPUT_PULLUP);

  pinMode(LED_PIN,OUTPUT);
  pinMode(LED_PIN2,OUTPUT);
  pinMode(LED_PIN3,OUTPUT);

  analogReadResolution(adcResolutionBits);
  analogSetAttenuation(ADC_6db);

  attachInterrupt(
    digitalPinToInterrupt(BTN_PIN2),
    onBunttonInterrupt,
    RISING 
  );
}

void loop() {
  static unsigned long lastBlinkTime = 0;

  if (digitalRead(BTN_PIN) == LOW)
  {
        digitalWrite(LED_PIN,LOW);   
  } else 
  {
    digitalWrite(LED_PIN,HIGH);  
    Serial.println("Button pressed");
  }

  if (toggleLedState) {
      if (millis() - lastBlinkTime >= 500){
        lastBlinkTime = millis();
        digitalWrite(LED_PIN3, HIGH);
      }
      else
      {
        digitalWrite(LED_PIN3, LOW);
      }
  } else 
  {
    digitalWrite(LED_PIN3,LOW); 
  }
 
  int rawValue   = analogRead(ADC_PIN);
  int rawVolts   = analogReadMilliVolts(ADC_PIN);
  float calVolts = VRef*1000 * rawValue / ((1<<adcResolutionBits)-1);
  float e_pct    = 100*(calVolts-rawVolts) / rawVolts;

  if (rawValue<2500)
  {
    digitalWrite(LED_PIN2,HIGH);  
  } else
  { 
    digitalWrite(LED_PIN2,LOW);  
  }
  Serial.print("Button toggled: ");   if (toggleLedState) Serial.print("YES"); else  Serial.print("NO"); 
  Serial.print(", Raw ADC Value:, ");  Serial.print(rawValue); 
  Serial.print(", Raw mVolts Value:, ");  Serial.print(rawVolts);
  Serial.print(", Cal mVolts Value:, ");  Serial.print(calVolts);
  Serial.print(", e:, ");  Serial.println(e_pct);
  delay(100);
}