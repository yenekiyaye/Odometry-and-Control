#include <PID_v1.h>

// Motor Driver Pin Definitions
#define L298N_enA 9  
#define L298N_in1 12  
#define L298N_in2 13  

// Encoder Pins
#define right_encoder_phaseA 3  
#define right_encoder_phaseB 5  

// PID variables
double Setpoint, Input, Output;
double Kp = 0, Ki = 0, Kd = 0; // Start with all PID values at 0

// Create PID controller
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

// Variables for counting encoder ticks
volatile int encoderTicks = 0;

void setup() {
    Serial.begin(9600);
    
    // Set initial setpoint (desired speed)
    Setpoint = 100; // Adjust as needed
    myPID.SetMode(AUTOMATIC);
    
    // Set motor pins as outputs
    pinMode(L298N_enA, OUTPUT);
    pinMode(L298N_in1, OUTPUT);
    pinMode(L298N_in2, OUTPUT);
    
    // Set up encoder pin
    pinMode(right_encoder_phaseA, INPUT);
    attachInterrupt(digitalPinToInterrupt(right_encoder_phaseA), countEncoderTicks, RISING);
}

void loop() {
    // Read from the Serial Monitor
    if (Serial.available()) {
        char command = Serial.read();
        switch (command) {
            case 's': // Setpoint
                Setpoint = Serial.parseFloat(); // e.g., s500
                break;
            case 'p': // Proportional gain
                Kp = Serial.parseFloat(); // e.g., p10
                myPID.SetTunings(Kp, Ki, Kd);
                break;
            case 'i': // Integral gain
                Ki = Serial.parseFloat(); // e.g., i0.1
                myPID.SetTunings(Kp, Ki, Kd);
                break;
            case 'd': // Derivative gain
                Kd = Serial.parseFloat(); // e.g., d1
                myPID.SetTunings(Kp, Ki, Kd);
                break;
        }
    }

    // Calculate input (speed)
    Input = readMotorSpeed();
    
    // Compute PID output
    myPID.Compute();
    
    // Control motor speed using PWM
    analogWrite(L298N_enA, abs(Output));

    // Control motor direction
    if (Output >= 0) {
        digitalWrite(L298N_in1, HIGH);
        digitalWrite(L298N_in2, LOW);
    } else {
        digitalWrite(L298N_in1, LOW);
        digitalWrite(L298N_in2, HIGH);
    }

    // Output values to Serial for monitoring and plotting
    Serial.print("Setpoint: ");
    Serial.print(Setpoint);
    Serial.print(", Input: ");
    Serial.print(Input);
    Serial.print(", Output: ");
    Serial.println(Output);

    delay(100); // Adjust delay as necessary
}

// Read motor speed based on encoder ticks
double readMotorSpeed() {
    // Ideally, calculate speed in some time interval
    double speed = encoderTicks; // Placeholder for speed calculation
    encoderTicks = 0; // Reset the count after reading
    return speed; // This should be updated with a proper calculation
}

// Interrupt function to count encoder ticks
void countEncoderTicks() {
    encoderTicks++; // Increment tick count for each encoder pulse
}