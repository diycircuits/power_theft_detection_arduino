#include <LiquidCrystal.h>

// Pin configuration for LCD
LiquidCrystal lcd(6, 7, 5, 4, 3, 2);

const int sensorIn1 = A0;  // First sensor connected to A0
const int sensorIn2 = A1;  // Second sensor connected to A1


int mVperAmp1 = 88;       // mV per Amp for the first sensor
int mVperAmp2 = 195;        // mV per Amp for the second sensor

double Voltage1 = 0;
double VRMS1 = 0;
double AmpsRMS1 = 0;

double Voltage2 = 0;
double VRMS2 = 0;
double AmpsRMS2 = 0;

int relayPin = 8;         // Relay connected to digital pin 7
int buzzerPin = 10;        // Buzzer connected to digital pin 8
bool theftDetected = false;
unsigned long startTime = 0;
int detectionTime = 3000; // 10 seconds in milliseconds
float thresholdCurrent = 0.03; // 30mA threshold

void setup() {
  Serial.begin(9600);
  pinMode(relayPin, OUTPUT);  // Set relay pin as output
  pinMode(buzzerPin, OUTPUT); // Set buzzer pin as output
  digitalWrite(relayPin, LOW);  // Initially turn off relay
  digitalWrite(buzzerPin, LOW); // Initially turn off buzzer

  // Initialize the LCD
  lcd.begin(16, 2);   // 16 columns, 2 rows
  lcd.print("Initializing..."); // Display a message
  delay(2000); // 2 second delay for LCD initialization message
  lcd.clear();  // Clear the LCD screen
}

void loop() {
  // For sensor 1
  Voltage1 = getVPP(sensorIn1);
  VRMS1 = (Voltage1 / 2.0) * 0.707;  // root 2 is 0.707
  AmpsRMS1 = (VRMS1 * 1000) / mVperAmp1;

  // For sensor 2
  Voltage2 = getVPP(sensorIn2);
  VRMS2 = (Voltage2 / 2.0) * 0.707;
  AmpsRMS2 = (VRMS2 * 1000) / mVperAmp2;

  // Serial Monitor Output
  Serial.print("Sensor 1: ");
  Serial.print(AmpsRMS1);
  Serial.println(" Amps RMS");

  Serial.print("Sensor 2: ");
  Serial.print(AmpsRMS2);
  Serial.println(" Amps RMS");

  // Display on LCD
  lcd.clear();  // Clear the LCD before printing new values
  lcd.setCursor(0, 0);  // Set cursor to first row
  lcd.print("S1: ");
  lcd.print(AmpsRMS1, 2);  // Show 2 decimal points
  lcd.print("A");

  lcd.setCursor(0, 1);  // Set cursor to second row
  lcd.print("S2: ");
  lcd.print(AmpsRMS2, 2);  // Show 2 decimal points
  lcd.print("A");

  // Theft detection logic
  if (AmpsRMS2 - AmpsRMS1 > thresholdCurrent) {
    if (startTime == 0) {
      startTime = millis(); // Start the timer
    }
    if (millis() - startTime >= detectionTime) {
      theftDetected = true;
      Serial.println("THEFT DETECTION");
      
      // Display theft detection message on LCD
      lcd.clear();
      lcd.setCursor(0, 0);  // First row
      lcd.print("THEFT DETECTED!");

      // Activate relay and buzzer
      digitalWrite(relayPin, HIGH);
      digitalWrite(buzzerPin, HIGH);
    }
  } else {
    startTime = 0; // Reset timer if condition is not met
    theftDetected = false;
    // Turn off relay and buzzer if no theft is detected
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(1000); // Delay between readings
}

float getVPP(int sensorPin) {
  float result;
  int readValue;             // value read from the sensor
  int maxValue = 0;          // store max value here
  int minValue = 1024;       // store min value here

  uint32_t start_time = millis();
  while ((millis() - start_time) < 1000)  // sample for 1 Sec
  {
    readValue = analogRead(sensorPin);
    // Check for new max value
    if (readValue > maxValue) {
      maxValue = readValue;
    }
    // Check for new min value
    if (readValue < minValue) {
      minValue = readValue;
    }
  }

  // Subtract min from max and calculate the voltage
  result = ((maxValue - minValue) * 5.0) / 1024.0;

  return result;
}
