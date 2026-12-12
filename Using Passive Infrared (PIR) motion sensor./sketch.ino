const int ledPin = 4;
const int sensorPin = 2;  


void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(sensorPin, INPUT);

}

int motionValue; 

void loop() {
  motionValue = digitalRead(sensorPin);
  Serial.print("Value: ");
  Serial.println(motionValue);

  if (motionValue == true)
  {
    digitalWrite(ledPin, HIGH);
    Serial.println("Motion is Detected."); 
  }else
  {
    digitalWrite(ledPin, LOW); 
    Serial.println("No Motion Detected.");

  }

  delay(1500);
}