#include <Servo.h>

// 0.05cm/s per 25cm
// the velocity of the dc motor is 0.3cm/s 
// distance to travel 

int N = 10; // The number times it should move back and fourth


const int totalOscillations = 10;  // Oscillate 10 times

// Define pins for BTS7960
const int RPWM = 6;  // PWM pin for clockwise rotation
const int LPWM = 5;  // PWM pin for counterclockwise rotation
const int R_EN = 8;  // Enable pin for clockwise rotation
const int L_EN = 7;  // Enable pin for counterclockwise rotation

// Drill control pin
const int controlPin = 10;

// Servo motor setup
Servo servo_door;
Servo Servo;  // Second servo

const int ledPin = 13;  // Example: onboard LED

void setup() {
  // Set pin modes
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(controlPin, OUTPUT);

  // Attach servo motors
  servo_door.attach(4);  // Door servo
  Servo.attach(9);       // Transport arm servo

  // Enable BTS7960 driver
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  // Initialize servos
  servo_door.write(180);  // Door starts open
  Servo.write(0);         // Arm starts at 0 degrees
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send '1' to turn ON, '0' to turn OFF");
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    
    if (command == '1') {
      digitalWrite(ledPin, HIGH);
      Serial.println("System is on");

      int counter = 0;  // Initialize counter

      // 1. Drill ON, DC motor counterclockwise at speed 150, door open
      Serial.println("Step 1: Drill ON, DC motor CCW, door open");
      digitalWrite(controlPin, HIGH);  // Drill ON
      analogWrite(RPWM, 0);
      analogWrite(LPWM, 150);          // CCW motion
      servo_door.write(180);           // Door OPEN
      delay(60000);                    // Wait 30 seconds

      // 2. Stop motor, keep drill ON, close door
      Serial.println("Step 2: Motor OFF, door closed");
      analogWrite(RPWM, 0);
      analogWrite(LPWM, 0);            // Motor OFF
      servo_door.write(0);             // Door CLOSED
      delay(10000);                    // Wait 10 seconds

      // 3. DC motor CW at speed 150, drill ON for 10 seconds only, door stays closed
      Serial.println("Step 3: Motor CW, drill ON for 10s");
      analogWrite(RPWM, 150);
      analogWrite(LPWM, 0);
      digitalWrite(controlPin, HIGH);  // Drill ON
      delay(10000);                    // First 10 seconds

      //4. DC motor at 150 speed with drill turnt off. door stays closed
      Serial.println("Step 4: Drill OFF, motor continues");
      digitalWrite(controlPin, LOW);   // Drill OFF
      delay(50000);                    // Remaining 110 seconds

      // 5. DC motor stops 
      Serial.println("Step 5: Motor stops");
      analogWrite(RPWM, 0);
      analogWrite(LPWM, 0);

      // 6. Move arm servo to 90 degrees, open door, wait 5 seconds
      Serial.println("Step 6: arm servo collecting sample ");
      Servo.write(60); // arm servo at 60 degrees for first collection
      delay(1000);
      servo_door.write(180); // servo door opens 
      delay(3000);
      servo_door.write(0); // servo door closes 
      delay(2000);
      Servo.write(120); // arm servo at 120 degrees for second collection
      delay(500);
      servo_door.write(180); // servo door opens 
      delay(3000);
      servo_door.write(0); // servo door closes 
      delay(2000);

      // 7. arm and door servo back to initial positions 
      Serial.println("Step 7: Door close, arm reset");
      servo_door.write(0);           // Door CLOSED
      Servo.write(0);                // Arm to 0

      // 8. Filtration process for soil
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

      Serial.println("collection complete, selection starts");
    } else if (command == '0') {
      digitalWrite(ledPin, LOW);
      Serial.println("System is off");
    }
  }
}