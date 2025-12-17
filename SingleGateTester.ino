//SINGLE GATE TESTER
#define GREEN_LED_PIN 25
#define RED_LED_PIN 26

#define AND_GATE_1_IN1 40
#define AND_GATE_1_IN2 39
#define AND_GATE_2_IN1 38
#define AND_GATE_2_IN2 37
#define AND_GATE_3_IN1 36
#define AND_GATE_3_IN2 35
#define AND_GATE_4_IN1 34
#define AND_GATE_4_IN2 33

#define AND_GATE_1_OUTPUT 27
#define AND_GATE_2_OUTPUT 28
#define AND_GATE_3_OUTPUT 29
#define AND_GATE_4_OUTPUT 30

bool Result1 = false;
bool Result2 = false;
bool Result3 = false;
bool Result4 = false;

void setup() {
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  // Initialize LEDs to OFF state
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  // Set initial state of input pins (optional, depending on your circuit)
  pinMode(AND_GATE_1_IN1, OUTPUT);
  pinMode(AND_GATE_1_IN2, OUTPUT);
  digitalWrite(AND_GATE_1_IN1, LOW);
  digitalWrite(AND_GATE_1_IN2, LOW);

  pinMode(AND_GATE_2_IN1, OUTPUT);
  pinMode(AND_GATE_2_IN2, OUTPUT);
  digitalWrite(AND_GATE_2_IN1, LOW);
  digitalWrite(AND_GATE_2_IN2, LOW);

  pinMode(AND_GATE_3_IN1, OUTPUT);
  pinMode(AND_GATE_3_IN2, OUTPUT);
  digitalWrite(AND_GATE_3_IN1, LOW);
  digitalWrite(AND_GATE_3_IN2, LOW);

  pinMode(AND_GATE_4_IN1, OUTPUT);
  pinMode(AND_GATE_4_IN2, OUTPUT);
  digitalWrite(AND_GATE_4_IN1, LOW);
  digitalWrite(AND_GATE_4_IN2, LOW);

  // (optional) Allow time for inputs to stabilize before testing
  delay(100);
}

bool testAndGate(int in1, int in2, int outputPin) {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  // Test with input 00
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(100);
  int result_00 = digitalRead(outputPin);

  // Test with input 01
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  delay(100);
  int result_01 = digitalRead(outputPin);

  // Test with input 10
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  delay(100);
  int result_10 = digitalRead(outputPin);

  // Test with input 11
  digitalWrite(in1, HIGH);
  digitalWrite(in2, HIGH);
  delay(100);
  int result_11 = digitalRead(outputPin);

  bool result = (result_00 == LOW && result_01 == LOW && result_10 == LOW && result_11 == HIGH);

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  return result;
}

void loop() {
  Result1 = testAndGate(AND_GATE_1_IN1, AND_GATE_1_IN2, AND_GATE_1_OUTPUT);
  Result2 = testAndGate(AND_GATE_2_IN1, AND_GATE_2_IN2, AND_GATE_2_OUTPUT);
  Result3 = testAndGate(AND_GATE_3_IN1, AND_GATE_3_IN2, AND_GATE_3_OUTPUT);
  Result4 = testAndGate(AND_GATE_4_IN1, AND_GATE_4_IN2, AND_GATE_4_OUTPUT);

  if (Result1 && Result2 && Result3 && Result4) {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);
  } else {
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  }
}


