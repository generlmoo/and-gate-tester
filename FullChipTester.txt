#define GREEN_LED_PIN1 3
#define GREEN_LED_PIN2 4
#define GREEN_LED_PIN3 23
#define GREEN_LED_PIN4 24


#define RED_LED_PIN1 32
#define RED_LED_PIN2 31
#define RED_LED_PIN3 25
#define RED_LED_PIN4 26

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

bool AndResult1 = false;
bool AndResult2 = false;
bool AndResult3 = false;
bool AndResult4 = false;


bool OrResult1 = false;
bool OrResult2 = false;
bool OrResult3 = false;
bool OrResult4 = false;

void setup() {
  pinMode(GREEN_LED_PIN1, OUTPUT);
  pinMode(GREEN_LED_PIN2, OUTPUT);
  pinMode(GREEN_LED_PIN3, OUTPUT);
  pinMode(GREEN_LED_PIN4, OUTPUT);
  pinMode(RED_LED_PIN1, OUTPUT);
  pinMode(RED_LED_PIN2, OUTPUT);
  pinMode(RED_LED_PIN3, OUTPUT);
  pinMode(RED_LED_PIN4, OUTPUT);

  // Initialize LEDs to OFF state
  digitalWrite(GREEN_LED_PIN1, LOW);
  digitalWrite(GREEN_LED_PIN2, LOW);
  digitalWrite(GREEN_LED_PIN3, LOW);
  digitalWrite(GREEN_LED_PIN4, LOW);
  digitalWrite(RED_LED_PIN1, LOW);
  digitalWrite(RED_LED_PIN2, LOW);
  digitalWrite(RED_LED_PIN3, LOW);
  digitalWrite(RED_LED_PIN4, LOW);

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

bool testOrGate(int in1, int in2, int outputPin) {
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

  bool result = (result_00 == LOW && result_01 == HIGH && result_10 == HIGH && result_11 == HIGH);

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  return result;
}


void loop() {
  AndResult1 = testAndGate(AND_GATE_1_IN1, AND_GATE_1_IN2, AND_GATE_1_OUTPUT);
  AndResult2 = testAndGate(AND_GATE_2_IN1, AND_GATE_2_IN2, AND_GATE_2_OUTPUT);
  AndResult3 = testAndGate(AND_GATE_3_IN1, AND_GATE_3_IN2, AND_GATE_3_OUTPUT);
  AndResult4 = testAndGate(AND_GATE_4_IN1, AND_GATE_4_IN2, AND_GATE_4_OUTPUT);

  OrResult1 = testOrGate(AND_GATE_1_IN1, AND_GATE_1_IN2, AND_GATE_1_OUTPUT);
  OrResult2 = testOrGate(AND_GATE_2_IN1, AND_GATE_2_IN2, AND_GATE_2_OUTPUT);
  OrResult3 = testOrGate(AND_GATE_3_IN1, AND_GATE_3_IN2, AND_GATE_3_OUTPUT);
  OrResult4 = testOrGate(AND_GATE_4_IN1, AND_GATE_4_IN2, AND_GATE_4_OUTPUT);

 // Check if it is an AND or OR gate
  bool isAndGate1 = AndResult1 && !OrResult1;
  bool isAndGate2 = AndResult2 && !OrResult2;
  bool isAndGate3 = AndResult3 && !OrResult3;
  bool isAndGate4 = AndResult4 && !OrResult4;

  bool isOrGate1 = OrResult1 && !AndResult1;
  bool isOrGate2 = OrResult2 && !AndResult2;
  bool isOrGate3 = OrResult3 && !AndResult3;
  bool isOrGate4 = OrResult4 && !AndResult4;

  // Control LEDs based on gate type
  if (isAndGate1) {
    digitalWrite(GREEN_LED_PIN1, HIGH);
    digitalWrite(RED_LED_PIN1, LOW);
  } else if (isOrGate1) {
    digitalWrite(GREEN_LED_PIN1, HIGH);
    digitalWrite(RED_LED_PIN1, HIGH);
  }
  else {
    digitalWrite(GREEN_LED_PIN1, LOW);
    digitalWrite(RED_LED_PIN1, HIGH);
  }

  if (isAndGate2) {
    digitalWrite(GREEN_LED_PIN2, HIGH);
    digitalWrite(RED_LED_PIN2, LOW);
  } else if (isOrGate2) {
    digitalWrite(GREEN_LED_PIN2, HIGH);
    digitalWrite(RED_LED_PIN2, HIGH);
  }
  else {
    digitalWrite(GREEN_LED_PIN1, LOW);
    digitalWrite(RED_LED_PIN1, HIGH);
  }

  if (isAndGate3) {
    digitalWrite(GREEN_LED_PIN3, HIGH);
    digitalWrite(RED_LED_PIN3, LOW);
  } else if (isOrGate3) {
    digitalWrite(GREEN_LED_PIN3, HIGH);
    digitalWrite(RED_LED_PIN3, HIGH);
  }
  else {
    digitalWrite(GREEN_LED_PIN1, LOW);
    digitalWrite(RED_LED_PIN1, HIGH);
  }

  if (isAndGate4) {
    digitalWrite(GREEN_LED_PIN4, HIGH);
    digitalWrite(RED_LED_PIN4, LOW);
  } else if (isOrGate4) {
    digitalWrite(GREEN_LED_PIN4, HIGH);
    digitalWrite(RED_LED_PIN4, HIGH);
  }
  else {
    digitalWrite(GREEN_LED_PIN1, LOW);
    digitalWrite(RED_LED_PIN1, HIGH);
  }

  delay(100); // Add a delay to avoid rapid LED toggling
}
