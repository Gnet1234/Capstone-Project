#include <Servo.h>

// Define pins for BTS7960
const int RPWM = 5;  // PWM pin for clockwise rotation
const int LPWM = 6;  // PWM pin for counterclockwise rotation
const int R_EN = 7;  // Enable pin for clockwise rotation
const int L_EN = 8;  // Enable pin for counterclockwise rotation

// Drill control pin
const int controlPin = 10;

int N = 10; // The number times it should move back and fourth

const int totalOscillations = 10;  // Oscillate 10 times

// Ultrasonic Sensor Pins
const int trigPin = A0;
const int echoPin = A1;
long duration;
int distance;
int initialHeight;

// Servo motor setup
Servo servo_door;
Servo Servo;
int MotorAngle = 0;
// Variable to store the current angle of the servo
int Transport_Angle = 0;

// Define states
enum State { MOVING_FORWARD, STOPPED, REVERSING, Soil_Transport };
State currentState = MOVING_FORWARD;

void setup() {
  // Set pin modes
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(controlPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Attach servo motor and set initial angle
  servo_door.attach(4);
  servo_door.write(180); // Start at 180 degrees
  // Attach the servo to pin 9
  Servo.attach(9);
  
  // Enable the driver
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  // Initialize the servo to 0 degrees
  Servo.write(0);

  Serial.begin(9600);

  delay(1000);
  // Get initial height
  initialHeight = getDistance();
  Serial.print("Initial Height: ");
  Serial.println(initialHeight);
  
}

void loop() {
  distance = getDistance(); // Continuously update distance
  Serial.print("Distance: ");
  Serial.println(distance);

  switch (currentState) {
    case MOVING_FORWARD:
      CounterClockwise();
      digitalWrite(controlPin, HIGH); // Turn on drill

      if (distance <= 15) {
        Serial.println("Holding position for 10s");
        delay(5000);
        currentState = STOPPED;
      }
      break;

    case STOPPED:
      StopMotor();
      servo_door.write(0); // Close door
      Serial.println("Servo door closed.");
      delay(2000);
      currentState = REVERSING;
      break;

    case REVERSING:
      while (true) { // Infinite loop that exits based on conditions
        distance = getDistance(); // Continuously update distance

        Serial.print("Reversing, Distance: ");
        Serial.println(distance);

        if (distance >= initialHeight) { // Check exit condition
          break;
        }

        Clockwise();
        digitalWrite(controlPin, HIGH); // Turn on drill
      }

      // Stop motor after reaching the initial height
      StopMotor(); // Stop motor
      digitalWrite(controlPin, LOW); // Turn off drill
      servo_door.write(180); // Open door
      Serial.println("Returned to initial height. Resetting.");
      currentState = Soil_Transport; // Restart cycle
      break;

    case Soil_Transport:
      Serial.println("State: Start - Moving servo to 0 degrees");
      Servo.write(0); // Ensure servo is at 0 degrees
      delay(1000);
      servo_door.write(180);
      Serial.println("Servo door has been opened.");
      delay(1000); // Optional: Add a delay to pause at 0 degrees
      Serial.println("State: Soil_Transport - Moving servo to 180 degrees");
      Servo.write(90); // Move servo to 180 degrees
      delay(1000); // Wait for 1 second

      int counter = 0;  // Initialize counter

      Serial.println("Step 8: Filtration process for soil");
      while (counter < totalOscillations) {
        Servo.write(45);  
        delay(5);
        Servo.write(90);  
        delay(5);
    
        counter++;  // Increment counter
        Serial.print("Oscillation count: ");
        Serial.println(counter);
      }
      currentState = MOVING_FORWARD; // Transition back to Start
      break;

  }
  delay(100); // Short delay for stability
}

// Function to get distance from ultrasonic sensor
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  return (int)(duration * 0.034 / 2); // Convert to cm and return as integer
}

void Clockwise(){
  // Rotate motor clockwise
  analogWrite(RPWM, 150);  // Full speed clockwise
  analogWrite(LPWM, 0);    // Stop counterclockwise
}

void CounterClockwise(){
  // Rotate motor counterclockwise
  analogWrite(RPWM, 0);    // Stop clockwise
  analogWrite(LPWM, 150);  // Full speed counterclockwise
}

void StopMotor(){
  // Stop the motor
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
}