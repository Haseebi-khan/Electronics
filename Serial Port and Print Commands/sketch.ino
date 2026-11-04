int j = 1;
int waitT = 750;
String myString = " + ";
int x=3;
int y =7;
int z;

float r = 4;
float area = 0;
float pi =3.14; 

void setup()
{
  Serial.begin(115200);
  // Serial.begin(9600);
}

String mess1 = "A Circle with radius ";
String mess2 = " Has an Area of ";

void loop()
{
  // Serial.print(myString0);
  // Serial.println(j);
  // j += 1;

  // z = x+y;
  // Serial.print(x);
  // Serial.print(myString);
  // Serial.print(y);
  // Serial.print(" = ");
  // Serial.println(z);

  area = pi*r*r;
  Serial.print(mess1);
  Serial.print(r);
  Serial.print(mess2);
  Serial.print(area);
  Serial.println(".");

  delay(waitT);
}

// OUTPUT
// A Circle with radius 4.00 Has an Area of 50.24.


