// L298N H-Bridge Connection PINs
#define L298N_enA 9   // PWM
#define L298N_in2 13  // Dir Motor A
#define L298N_in1 12  // Dir Motor A

float cmd = 0;

void setup() {
  pinMode(L298N_enA, OUTPUT);
  pinMode(L298N_in1, OUTPUT);
  pinMode(L298N_in2, OUTPUT);
  
  // Set Direction
  digitalWrite(L298N_in1, HIGH);
  digitalWrite(L298N_in2, LOW);

  Serial.begin(115200);
  // Set a short timeout so it doesn't wait long for numbers
  Serial.setTimeout(10); 
}

void loop() {
  if (Serial.available() > 0) {
    // Check if the next character is part of a number (digit, minus, or dot)
    char nextChar = Serial.peek();
    if (isDigit(nextChar) || nextChar == '-' || nextChar == '.') {
      cmd = Serial.parseFloat();
      // Only update the PWM when a new valid number is parsed
      analogWrite(L298N_enA, cmd * 255); 
    } else {
      // Discard non-numeric characters (like spaces or \n) 
      // so they don't interfere with the next loop
      Serial.read(); 
    }
  }
  
  // Notice: analogWrite is NOT outside the if-statement anymore.
  // This prevents it from being constantly overwritten by a 0.
}