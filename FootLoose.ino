#include <Adafruit_NeoPixel.h>

// global brightness for all leds (0.0–1.0)

float B = 0.33;   // about one third brightness

// footpad led strips (floor arrows)

// left strip
#define LED_PIN_L 6
#define NUM_L 73
Adafruit_NeoPixel stripL(NUM_L, LED_PIN_L, NEO_GRB + NEO_KHZ800);

// down strip
#define LED_PIN_D 5
#define NUM_D 73
Adafruit_NeoPixel stripD(NUM_D, LED_PIN_D, NEO_GRB + NEO_KHZ800);

// up strip
#define LED_PIN_U 4
#define NUM_U 73
Adafruit_NeoPixel stripU(NUM_U, LED_PIN_U, NEO_GRB + NEO_KHZ800);

// right strip
#define LED_PIN_R 3
#define NUM_R 73
Adafruit_NeoPixel stripR(NUM_R, LED_PIN_R, NEO_GRB + NEO_KHZ800);

// good / miss led strips (feedback above the pads)
// these strips are rgbw,  they have a separate white channel

#define LED_PIN_GOOD 2
#define NUM_GOOD 7
Adafruit_NeoPixel stripGood(NUM_GOOD, LED_PIN_GOOD, NEO_GRBW + NEO_KHZ800);

#define LED_PIN_MISS 7
#define NUM_MISS 7
Adafruit_NeoPixel stripMiss(NUM_MISS, LED_PIN_MISS, NEO_GRBW + NEO_KHZ800);

// force pad sensors 
// each analog pin is wired to one floor pad
const int piezoL = A0;   // left pad sensor
const int piezoD = A1;   // down pad sensor
const int piezoU = A4;   // up pad sensor
const int piezoR = A3;   // right pad sensor

// thresholds for detecting a stomp on each pad
// if the analog reading is above the threshold, we treat it as a hit
int threshL = 200;
int threshD = 400;
int threshU = 200;
int threshR = 400;

// color helper for rgb strips (footpads)
// applies brightness and returns a  color
uint32_t colorDimRGB(Adafruit_NeoPixel &strip, uint8_t r, uint8_t g, uint8_t b) {
  uint8_t r2 = (uint8_t)(r * B);
  uint8_t g2 = (uint8_t)(g * B);
  uint8_t b2 = (uint8_t)(b * B);
  return strip.Color(r2, g2, b2);
}

// color helper for rgbw strips (good / miss)
uint32_t colorDimRGBW(Adafruit_NeoPixel &strip, uint8_t r, uint8_t g, uint8_t b) {
  uint8_t r2 = (uint8_t)(r * B);
  uint8_t g2 = (uint8_t)(g * B);
  uint8_t b2 = (uint8_t)(b * B);
  uint8_t w2 = 0;   // keep white off so color stays pure
  return strip.Color(r2, g2, b2, w2);
}

// runs once when the board powers up or resets
void setup() {
  Serial.begin(9600);

  // initialize all four footpad strips and clear any old data
  stripL.begin(); stripL.clear(); stripL.show();
  stripD.begin(); stripD.clear(); stripD.show();
  stripU.begin(); stripU.clear(); stripU.show();
  stripR.begin(); stripR.clear(); stripR.show();

  // initialize good / miss feedback strips
  stripGood.begin(); stripGood.clear(); stripGood.show();
  stripMiss.begin(); stripMiss.clear(); stripMiss.show();
}

// main loop: read sensors, send hits to p5, and listen for good/miss feedback
void loop() {
  int valL = analogRead(piezoL);
  int valD = analogRead(piezoD);
  int valU = analogRead(piezoU);
  int valR = analogRead(piezoR);

  // left pad stomp detection
  // when value passes the threshold, send "L" and flash the left strip
  if (valL > threshL) {
    Serial.println("L");      // arduino → p5: send only the lane letter
    flashLeft();
    delay(150);               // small delay to avoid  re-trigger
  }

  // down pad stomp detection
  if (valD > threshD) {
    Serial.println("D");
    flashDown();
    delay(150);
  }

  // up pad stomp detection
  if (valU > threshU) {
    Serial.println("U");
    flashUp();
    delay(150);
  }

  // right pad stomp detection
  if (valR > threshR) {
    Serial.println("R");
    flashRight();
    delay(150);
  }

  // listen for feedback from p5 to drive the good / miss strips
  // p5 sends a single character: 'G' for good, 'M' for miss
  if (Serial.available()) {
    char c = Serial.read();

    if (c == 'G') {
      flashGood();
    } else if (c == 'M') {
      flashMiss();
    } else {
      // ignore anything else 
    }
  }

  // tiny delay to make the loop stable
  delay(5);
}

// footpad flash: left strip (yellow)
void flashLeft() {
  for (int i = 0; i < NUM_L; i++) {
    stripL.setPixelColor(i, colorDimRGB(stripL, 255, 200, 20));
  }
  stripL.show();
  delay(80);
  stripL.clear();
  stripL.show();
}

// footpad flash: down strip (pink)
void flashDown() {
  for (int i = 0; i < NUM_D; i++) {
    stripD.setPixelColor(i, colorDimRGB(stripD, 255, 60, 150));
  }
  stripD.show();
  delay(80);
  stripD.clear();
  stripD.show();
}

// footpad flash: up strip (purple)
void flashUp() {
  for (int i = 0; i < NUM_U; i++) {
    stripU.setPixelColor(i, colorDimRGB(stripU, 160, 40, 255));
  }
  stripU.show();
  delay(80);
  stripU.clear();
  stripU.show();
}

// footpad flash: right strip (orange)
void flashRight() {
  for (int i = 0; i < NUM_R; i++) {
    stripR.setPixelColor(i, colorDimRGB(stripR, 200, 80, 10));
  }
  stripR.show();
  delay(80);
  stripR.clear();
  stripR.show();
}

// good feedback: flash the good strip in  green
// this uses rgbw helper so the white color stays off
void flashGood() {
  for (int i = 0; i < NUM_GOOD; i++) {
    stripGood.setPixelColor(i, colorDimRGBW(stripGood, 0, 255, 0));
  }
  stripGood.show();
  delay(120);
  stripGood.clear();
  stripGood.show();
}

// miss feedback: flash the miss strip in pure red
void flashMiss() {
  for (int i = 0; i < NUM_MISS; i++) {
    stripMiss.setPixelColor(i, colorDimRGBW(stripMiss, 255, 0, 0));
  }
  stripMiss.show();
  delay(120);
  stripMiss.clear();
  stripMiss.show();
}
