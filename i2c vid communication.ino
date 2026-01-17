#include <Wire.h> 
int ADXLaddress = 0x54; // device address

#define x_axis_register_datax0 0x32 // hex address
#define x_axis_register_datax1 0x33 // hex address
#define power_register 0x2D // power control register

int x0 ,x1 , x_out;


void setup() {
  // put your setup code here, to run once:
  Wire.begin(); // initiates wire lib
  Serial.begin(9600);
  delay(100);
  // enables measurement
  Wire.beginTransmission(ADXLaddress) ;
  Wire.write(power_register) ;
  // bit d3 high for measuring enable (0000 1000)
  Wire.write(8);
  Wire.endTransmission() ;
}

void loop() {
  // put your main code here, to run repeatedly:
  Wire.beginTransmission(ADXLaddress) ; // begin transmission to particular sensor
  // asks particular registers for data
  Wire.write(x_axis_register_datax0) ;
  Wire.write(x_axis_register_datax1) ;

  Wire.endTransmission(); // ends transmission and transmits data from registers

  Wire.requestFrom(ADXLaddress,2) ; // requests transmitted data (2 bytes from both registers)

  if(Wire.available()<=2) { // returns number of bytes avail for retrieval  
    x0 = Wire.read() ; // if number matches requested bytes read bytes from both registers for x axis
    x1 = Wire.read() ;
  }
  // print data in serial monitor
  Serial.print("x0 = ") ;
  Serial.print(x0) ;
  Serial.print("x1 = ") ;
  Serial.println(x1) ;
}