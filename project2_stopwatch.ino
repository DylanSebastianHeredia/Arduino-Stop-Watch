// Digital Timer - Stopwatch
// Sebastian Heredia
// dheredia@g.hmc.edu
// May 28, 2025

///////////////////
///  VERSION 2  ///
///////////////////

// Initialize global variables using an array to group related pin #'s
const int segmentPins[] = {2, 3, 4, 5, 6, 7, 8, 9};   // Display segments A-G, DP
const int digitPins[] = {10, 11, 12, 13};             // Digit position DIG1-DIG4

const int zero[8] = {LOW, LOW, LOW, LOW, LOW, LOW, HIGH, HIGH};
const int one[8] = {HIGH, LOW, LOW, HIGH, HIGH, HIGH, HIGH, HIGH};
const int two[8] = {LOW, LOW, HIGH, LOW, LOW, HIGH, LOW, HIGH};
const int three[8] = {LOW, LOW, LOW, LOW, HIGH, HIGH, LOW, HIGH};
const int four[8] = {HIGH, LOW, LOW, HIGH, HIGH, LOW, LOW, HIGH};
const int five[8] = {LOW, HIGH, LOW, LOW, HIGH, LOW, LOW, HIGH};
const int six[8] = {LOW, HIGH, LOW, LOW, LOW, LOW, LOW, HIGH};
const int seven[8] = {LOW, LOW, LOW, HIGH, HIGH, HIGH, HIGH, HIGH};
const int eight[8] = {LOW, LOW, LOW, LOW, LOW, LOW, LOW, HIGH};
const int nine[8] = {LOW, LOW, LOW, LOW, HIGH, LOW, LOW, HIGH};

const int* digitsArray[10] = {zero, one, two, three, four, five, six, seven, eight, nine};
// * pointer acts as a row of arrows pointing to each array within digitsArray

const int PB = A5;  // Start/Stop button
const int rb = A4;  // Reset button

// Counter and PB variables
int running = false;
int lastPBState = LOW;
int lastRBState = LOW;
unsigned long lastUpdateTime = 0;
int counter = 0; // Count hundredths of a second (0–9999)

// The setup should loop through each array and call pinMode()
// Use two separate loops since we want to initialize two separate sets of pins independently
void setup() {
  for(int i = 0; i < 8; i++) pinMode(segmentPins[i], OUTPUT);
  for(int i = 0; i < 4; i++) pinMode(digitPins[i], OUTPUT);
  pinMode(PB, INPUT); // PB as an INPUT
  pinMode(rb, INPUT); // rb as an INPUT 
}

// Function for displaying numbers
void displayDigit(const int* number, int digitIndex){
  // Start with all LEDs off
  for(int i = 0; i < 4; i++){
    digitalWrite(digitPins[i], LOW);
  }
  for(int i = 0; i < 8; i++){
    if(i == 7 && digitIndex == 1){ 
      // 7 because this is the DP code location
      // digitalIdex is 1 because L to R: 0, 1, 2, 3 (DP of 1 is between MM and SS)
      digitalWrite(segmentPins[i], LOW);
    }
    else{ 
      digitalWrite(segmentPins[i], number[i]); // Original code, standard
    }
  }
  digitalWrite(digitPins[digitIndex], HIGH);
  delay(2);
  digitalWrite(digitPins[digitIndex], LOW);
}

// the loop function runs over and over again forever
void loop() {
  // % (mod = modulus operator) will show the remainder as an int
  int seconds = counter / 100;
  int milliseconds = counter % 100;
  int secTens = seconds / 10;
  int secOnes = seconds % 10;
  int msTens = milliseconds / 10;
  int msOnes = milliseconds % 10;

  // Code for displaying on the 7-Segment Display
  displayDigit(digitsArray[secTens], 0);
  displayDigit(digitsArray[secOnes], 1);
  displayDigit(digitsArray[msTens], 2);
  displayDigit(digitsArray[msOnes], 3);

  // Button Presses
  int currentPBState = digitalRead(PB);
  if(currentPBState == HIGH && lastPBState == LOW){
    running = !running;
    if (running) {
      lastUpdateTime = millis(); // Initialize update time to prevent fast jump
    }
    delay(2);
  }
  lastPBState = currentPBState;

  int currentRBState = digitalRead(rb);
  if(currentRBState == HIGH && lastRBState == LOW){
    counter = 0; // Reset counter
    delay(50);
  }
  lastRBState = currentRBState;

  // Checks if 1000ms or 1sec has elapsed since running has been HIGH/ON
  if(running && millis() - lastUpdateTime >= 10){
    counter++; 
    if(counter > 9999) counter = 0; // Avoid overflow
    lastUpdateTime += 10;
  }
}