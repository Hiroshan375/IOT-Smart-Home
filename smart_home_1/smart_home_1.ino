#include <Servo.h> // Include the Servo library

// Pin Definitions
const int pirPin = 2;          // PIR sensor pin
const int ledPin = 4;          // LED pin
const int motorEnable = 11;    // Enable pin for L293D
const int motorIn1 = 12;       // Input1 for motor direction
const int motorIn2 = 13;       // Input2 for motor direction
const int tempPin = A0;        // LM35 sensor pin
const int gasPin = A2;         // Gas sensor pin
const int servoPin = 6;        // Servo motor control pin

// Constants
const float TEMP_THRESHOLD = 20.0; // Temperature threshold in °C
const int GAS_THRESHOLD = 300;     // Gas concentration threshold

// Servo Motor
Servo gasServo;

void setup() {
  // Initialize Pins
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(motorEnable, OUTPUT);
  pinMode(motorIn1, OUTPUT);
  pinMode(motorIn2, OUTPUT);

  // Initialize Servo
  gasServo.attach(servoPin);
  gasServo.write(0); // Move Servo to Default Position

  // Initialize Serial Communication
  Serial.begin(9600);
}

void loop() {
  // Read PIR sensor
  int motionDetected = digitalRead(pirPin);

  // Control LED based on motion
  digitalWrite(ledPin, motionDetected ? HIGH : LOW);

  // Read temperature from LM35
  int analogValue = analogRead(tempPin);        // Analog value (0-1023)
  float voltage = (analogValue * 5.0) / 1023.0; // Convert to voltage
  float temperature = voltage * 28.0;         // Convert voltage to Celsius

  // Print temperature to Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Control motor based on temperature
  if (temperature > TEMP_THRESHOLD) {
    digitalWrite(motorIn1, HIGH);  // Set motor direction 1
    digitalWrite(motorIn2, LOW);   // Set motor direction 2
    analogWrite(motorEnable, 255); // Full speed
    Serial.println("Motor: ON");
  } else {
    analogWrite(motorEnable, 0);   // Disable motor
    Serial.println("Motor: OFF");
  }

  // Read gas sensor value
  int gasValue = analogRead(gasPin);
  Serial.print("Gas Sensor Value: ");
  Serial.println(gasValue);

  // Control servo motor and LEDs based on gas concentration
  if (gasValue > GAS_THRESHOLD) {
    gasServo.write(90); // Move Servo to Warning Position
    Serial.println("Gas Detected! Servo moved to 90°.");
  } else {
    gasServo.write(0); // Move Servo to Safe Position
    Serial.println("Gas Levels Normal. Servo at 0°.");
  }

  delay(500); // Small delay for stability
}
