int redpin=9;
int bright=255;


void setup()
{
  pinMode(redpin, OUTPUT);
}


void loop()
{
  // 0V - 255(5V)
  // 2^8=256 (8bit resolution and it coresspond to 0) 

  analogWrite(redpin, bright);



}