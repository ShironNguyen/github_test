const int buttonPin = 2;
const int ledPins[] = {7, 6, 5, 4, 3}; 
const int numLeds = 5;
const int segmentPins[] = {8, 9, 10, 11, 12, 13, A0}; 
const int numSegments = 7;

volatile int current   = 0;
volatile unsigned long timer_count = 0;
volatile int mode_change_count = 0;
int lastState = 0; 

byte digits[10][7] = {
  {LOW, LOW, LOW, LOW, LOW, LOW, HIGH},  
  {HIGH, LOW, LOW, HIGH, HIGH, HIGH, HIGH}, 
  {LOW, LOW, HIGH, LOW, LOW, HIGH, LOW}, 
  {LOW, LOW, LOW, LOW, HIGH, HIGH, LOW}, 
  {HIGH, LOW, LOW, HIGH, HIGH, LOW, LOW},  
  {LOW, HIGH, LOW, LOW, HIGH, LOW, LOW}, 
  {LOW, HIGH, LOW, LOW, LOW, LOW, LOW},  
  {LOW, LOW, LOW, HIGH, HIGH, HIGH, HIGH}, 
  {LOW, LOW, LOW, LOW, LOW, LOW, LOW},   
  {LOW, LOW, LOW, LOW, HIGH, LOW, LOW} 

void displayDigit(int digit) {
  if (digit < 0 || digit > 9) return; 
  byte* code = digits[digit];
  for (int i = 0; i < numSegments; i++) {
    digitalWrite(segmentPins[i], code[i]); 
  }
}

void External_Interrupt() {
  static unsigned long last_interrupt_time = 0;
  unsigned long interrupt_time = millis();
  if (interrupt_time - last_interrupt_time > 200) { 
    currentMode = (currentMode + 1) % 4;
    lastState = 0; 
    mode_change_count = (mode_change_count + 1) % 10; 
    displayDigit(mode_change_count); 
    for (int i = 0; i < numLeds; i++) {
      digitalWrite(ledPins[i], LOW);
    }
  }
  last_interrupt_time = interrupt_time;
}

void setup() {
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  for (int i = 0; i < numSegments; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }
  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), External_Interrupt, FALLING); 
  displayDigit(0); // Hiển thị số 0 khi khởi động
  cli();
  TCCR1A = 0; 
  TCCR1B = 0; 
  TCNT1 = 0; 
  OCR1A = 780; 
  TCCR1B |= (1 << WGM12) | (1 << CS12) | (1 << CS10); 
  TIMSK1 |= (1 << OCIE1A); 
  sei();
}

ISR(TIMER1_COMPA_vect) {
  timer_count++;
  if (timer_count >= 4) { // 4 x 50ms = 200ms
    timer_count = 0; 
    switch (currentMode) {
      case 0:
        break; // Mode 0 (Tắt đèn)
      case 1:
        mode2(); 
        break;
      case 2:
        mode3();
        break;
      case 3:
        mode4();
        break;
    }
  }
}

void loop() {}

void mode1() {}

void mode2() {
  if (lastState < numLeds) {
      if (lastState > 0) {
        digitalWrite(ledPins[lastState - 1], LOW);
      }
      digitalWrite(ledPins[lastState], HIGH);
      lastState++;
  } else {
      digitalWrite(ledPins[numLeds - 1], LOW);
      lastState = 0;
  }
}

void mode3() {
  if (lastState == 0) {
    for (int i = 0; i < numLeds; i++) {
      digitalWrite(ledPins[i], HIGH);
    }
    lastState = 1;
  } else {
    for (int i = 0; i < numLeds; i++) {
      digitalWrite(ledPins[i], LOW);
    }
    lastState = 0;
  }
}

void mode4() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }
  switch (lastState) {
    case 0: 
      digitalWrite(ledPins[0], HIGH);
      digitalWrite(ledPins[4], HIGH);
      break;
    case 1: 
      digitalWrite(ledPins[1], HIGH);
      digitalWrite(ledPins[3], HIGH);
      break;
    case 2: 
      digitalWrite(ledPins[2], HIGH);
      break;
  }
  lastState = (lastState + 1) % 3;
}