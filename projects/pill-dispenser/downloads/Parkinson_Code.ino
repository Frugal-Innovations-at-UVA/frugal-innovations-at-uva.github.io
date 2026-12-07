/*
 * MIT License
 *
 * Copyright (c) 2026 Frugal Innovations in Sustainable Healthcare (FISH) at UVA
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <Wire.h>
#include "RTClib.h"
#include <Stepper.h>

RTC_DS3231 rtc;

const int LED_PIN = 2;
const int BUZZER_PIN = 4;

const int stepsPerRevolution = 2048;
const int stepsFor24Degrees = 137;
const int rpm = 10;

Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

bool alreadyTriggered = false;

int divisor = 10;

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting the time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  myStepper.setSpeed(rpm);

  
}

void loop()
{
  DateTime now = rtc.now();
  int s = now.second();

  // Trigger every 10 seconds
  if (s % divisor == 0 && !alreadyTriggered) {
    alreadyTriggered = true;

    // LED blink
    digitalWrite(LED_PIN, HIGH);

    // Start buzzer tone (example: 1000 Hz)
    tone(BUZZER_PIN, 1000);

    delay(200);

    digitalWrite(LED_PIN, LOW);

    // Rotate stepper
    myStepper.step(stepsFor24Degrees);

    // Stop buzzer
    noTone(BUZZER_PIN);
  }

  if (s % divisor != 0) {
    alreadyTriggered = false;
  }

  delay(50);
}
