#include <Arduino.h>
#include <muddescapes.h>
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
  #include <avr/power.h>
#endif
#define NUMPIXELS 16
#define DEBUG true


const int inputPin = 39;
const int outputPin = 4;
int value;
bool solvedPuzzle = false;

Adafruit_NeoPixel pixels(NUMPIXELS, outputPin, NEO_GRB + NEO_KHZ800);



MuddEscapes &me = MuddEscapes::getInstance();

void solvePuzzle() {
  solvedPuzzle = true;
  me.call_remote_fn("Final Egg Electromag", "Solve Egglectromagnet");
}

void resetPuzzle() {
  solvedPuzzle = false;
}

muddescapes_callback callbacks[]{{"Solve Torch Lights", solvePuzzle}, 
  {"Reset Torch Lights", resetPuzzle}, 
  {NULL, NULL}};

muddescapes_variable variables[]{{"Current State of Torch Lights", &solvedPuzzle}, {NULL, NULL}};



void setup() {
  delay(1000);
  #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
    clock_prescale_set(clock_div_1);
  #endif
  pixels.begin();
  pixels.clear();
  pixels.show();
  pinMode(A3, ANALOG);
  Serial.begin(115200);
  //pinMode(21, OUTPUT);
  //digitalWrite(21, HIGH);
  me.init("Claremont-ETC", "Cl@remontI0T", "mqtt://broker.hivemq.com", "Chart Course", callbacks, variables);
}

void loop() {
  //Serial.println("Test");
  pixels.clear();
  value = analogRead(A3);
  Serial.println(value);
  if (value < 10) {
    solvePuzzle();
    if(DEBUG) {
      Serial.println("Puzzle solved");
    }
  }
  me.update();
  if (solvedPuzzle) {
    for(int i=0; i<NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));
      pixels.show();
    }
  }
  delay(100);
}