#include <MQ135.h>
void setup(){
  Serial.begin(9600);
}
void loop(){
  MQ135 gasSensor = MQ135(A0);
  float RZero = gasSensor.getRZero();
  Serial.println(RZero);
  delay(1000);
}

