float sinVal;
float cosVal;
float parab;
float parab2;
float j;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // 1. Separate Sine and Cosine curves (0 to 2*pi)
  for (j = 0; j <= 2 * 3.14159265; j = j + .01) {
    sinVal = sin(j);
    cosVal = cos(j);
    Serial.print("Sin:");
    Serial.print(sinVal);
    Serial.print("\tCos:");
    Serial.println(cosVal);
    delay(20);
  }

  // 2. Parabola (j^2) and Parabola-modulated Sine (j^2 * sin(j)) (-4 to 4)
  for (j = -4; j <= 4; j = j + .01) {
    parab = j * j;
    sinVal = sin(j);
    parab2 = parab * sinVal;
    Serial.print("Parab:");
    Serial.print(parab);
    Serial.print("\tParabSin:");
    Serial.println(parab2);
    delay(20);
  }
}