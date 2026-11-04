int i=0;
int delayTime=500;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:

  while(i<10)
  {
    Serial.println(i+1);
    delay(delayTime);
    i += 1;
  }

}


// 1
// 2
// 3
// 4
// 5
// 6
// 7
// 8
// 9
// 10