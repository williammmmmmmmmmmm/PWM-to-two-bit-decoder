#define PWM_IN 2     // PB2, physical pin 7
#define RLED_PIN 4    // PB3, physical pin 2 
#define GLED_PIN 3    // PB4, physical pin 3 
#define LED_PPIN 0    // pb0, physical pin 5
volatile unsigned long highTime = 0;
volatile unsigned long lowTime = 0;
volatile unsigned long lastChange = 0;

void setup() {
  pinMode(PWM_IN, INPUT);
  pinMode(RLED_PIN, OUTPUT);
  pinMode(GLED_PIN, OUTPUT);
  attachInterrupt(0, pwmISR, CHANGE);  // INT0 on PB2
}

void loop() {
  digitalWrite(LED_PPIN,HIGH);
  unsigned long h, l;

  noInterrupts();
  h = highTime;
  l = lowTime;
  interrupts();

  if (h > 0 && l > 0) {
    float duty = (float)h / (h + l) * 100.0;


    if (duty < 25) {
      digitalWrite(RLED_PIN, LOW);
      digitalWrite(GLED_PIN,LOW);
    }
    else if (duty > 25 && duty < 50) {
      digitalWrite(GLED_PIN, LOW);
      digitalWrite(RLED_PIN,HIGH);
    }
    else if (duty > 50 && duty < 75) {
      digitalWrite(GLED_PIN, HIGH);
      digitalWrite(RLED_PIN,LOW);
    }
    else {
      digitalWrite(GLED_PIN, HIGH);
      digitalWrite(RLED_PIN,HIGH);
    }
  }
  
}

void pwmISR() {
  unsigned long now = micros();
  bool state = digitalRead(PWM_IN);

  if (state == HIGH) {
    lowTime = now - lastChange;
  } else {
    highTime = now - lastChange;
  }

  lastChange = now;
}
