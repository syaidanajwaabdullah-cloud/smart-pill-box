#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>

// Declare OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Declare RTC & Buzzer
RTC_DS3231 rtc;
#define BUZZER_PIN 18

// Arrange LED Pins (Sunday till Saturday slots)
// Sunday=13, Monday=12, Tuesday=14, Wednesday=27, Thursday=26, Friday=25, Saturday=33
int ledPins[] = {13, 12, 14, 27, 26, 25, 33}; 

void setup() {
  Serial.begin(115200);

  // Start OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED fail detected"));
    for(;;);
  }
  
  // Start RTC
  if (!rtc.begin()) {
    Serial.println("RTC not found");
    for(;;);
  }

  // --- IMPORTANT ---
  // If the OLED time is wrong, remove the // below, upload once, 
  // then put back the // and upload again.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // Set Pin Mode
  pinMode(BUZZER_PIN, OUTPUT);
  for(int i=0; i<7; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  display.clearDisplay();
}

void loop() {
  DateTime now = rtc.now();
  int day = now.dayOfTheWeek(); // 0=Sunday, 1=Monday... 5=Friday
  int hour = now.hour();
  int minute = now.minute();

  display.clearDisplay();
  
  // Header Display
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(30, 0);
  display.print("MEDILINK v1.0");

  // Time Display
  display.setTextSize(2);
  display.setCursor(25, 25);
  if(hour < 10) display.print('0');
  display.print(hour);
  display.print(":");
  if(minute < 10) display.print('0');
  display.print(minute);

  // Automatic logic: Check medication time (Example: 8 AM or 8 PM)
  // For testing now, you can change "8" to the current hour.
  if (hour == 8 || hour == 20) {
    digitalWrite(ledPins[day], HIGH); // today's LED ON
    
    // Rhythmic Buzzer Sound
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    
    display.setTextSize(1);
    display.setCursor(20, 50);
    display.print("TIME TO TAKE MEDICINE!");
  } else {
    // Turn off all LEDs and the buzzer if it is not medication time
    for(int i=0; i<7; i++) {
      digitalWrite(ledPins[i], LOW);
    }
    digitalWrite(BUZZER_PIN, LOW);
    
    display.setTextSize(1);
    display.setCursor(35, 50);
    display.print("STATUS: OK");
  }

  display.display();
  delay(500); // Update every half second
}
