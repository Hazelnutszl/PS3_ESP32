// chipi chipi v2 SGU 2025
#include <Ps3Controller.h>
#include <ESP32Servo.h>
// Motor kanan
int ena = 21; 
int in1 = 14;
int in2 = 12;
// Motor kiri
int enb = 22;
int in3 = 18;
int in4 = 19;
int buzz = 23;
int laser = 33;
//servo
int pinservoy= 27;
int pinservox= 26;
Servo servoy;
Servo servox;

//maks speed
int speedMode = 255;

void notify()
{
  int yAxisValue = Ps3.data.analog.stick.ly;  // Y-axis - maju/mundur
  int xAxisValue = Ps3.data.analog.stick.lx;  // X-axis - kanan/kiri
  // D-pad values
  bool dpadUp = Ps3.data.button.up;     // D-pad atas
  bool dpadDown = Ps3.data.button.down; // D-pad bawah
  bool dpadLeft = Ps3.data.button.left; // D-pad kiri
  bool dpadRight = Ps3.data.button.right; // D-pad kanan
  bool dpadl1 = Ps3.data.button.l1; // D-pad kiri atas
  bool dpadl2 = Ps3.data.button.l2; // D-pad kiri bawa
  bool dpadr1 = Ps3.data.button.r1; // D-pad kanan atas
  bool dpadr2 = Ps3.data.button.r2; // D-pad kanan bawah
  bool buttonSelect = Ps3.data.button.select; // Putar kiri
  bool buttonStart = Ps3.data.button.start; // Putar Kanan
  bool buttonSquare = Ps3.data.button.square;  // Mode Slow
  bool buttonTriangle = Ps3.data.button.triangle;  // Mode Normal
  bool buttonCircle = Ps3.data.button.circle;  // Mode High
  bool buttonCross = Ps3.data.button.cross; // Laser
  
  if (buttonSquare) {
    speedMode = 80;  // Mode Slow
  }
  else if (buttonTriangle) {
    speedMode = 120;  // Mode Medium
  }
  else if (buttonCircle) {
    speedMode = 255;  // Mode Fast
  }

  Serial.print("speedMode: ");
  Serial.println(speedMode);
  
  // Menghitung kecepatan motor berdasarkan nilai joystick
  /*int motorSpeed = map(abs(yAxisValue), 0, 128, 0, 80); // Skala kecepatan 0-speedMode
  int turnSpeed = map(abs(xAxisValue), 0, 128, 0, 80);
  // Mengatur kontrol motor berdasarkan nilai joystick
  if (yAxisValue <= -10 && xAxisValue <= -10) // Maju kiri
  {
    analogWrite(ena, motorSpeed / 2);
    analogWrite(enb, motorSpeed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (yAxisValue <= -10 && xAxisValue >= 10) // Maju kanan
  {
    analogWrite(ena, motorSpeed);
    analogWrite(enb, motorSpeed / 2);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (yAxisValue >= 10 && xAxisValue <= -10) // Mundur kiri
  {
    analogWrite(ena, motorSpeed / 2);
    analogWrite(enb, motorSpeed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (yAxisValue >= 10 && xAxisValue >= 10) // Mundur kanan
  {
    analogWrite(ena, motorSpeed);
    analogWrite(enb, motorSpeed / 2);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (yAxisValue <= -10) // Maju
  {
    analogWrite(ena, motorSpeed);
    analogWrite(enb, motorSpeed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (yAxisValue >= 10) // Mundur
  {
    analogWrite(ena, motorSpeed);
    analogWrite(enb, motorSpeed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (xAxisValue >= 10) // Kanan
  {
    analogWrite(ena, turnSpeed);
    analogWrite(enb, turnSpeed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (xAxisValue <= -10) // Kiri
  {
    analogWrite(ena, turnSpeed);
    analogWrite(enb, turnSpeed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  }
  else */
  if (dpadUp) // MAJU
  {
    analogWrite(ena, speedMode);
    analogWrite(enb, speedMode);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    Serial.println("maju");
  }
   else if (dpadLeft) // Belok Kiri
  {
    int rightSpeed = 150; // Kecepatan saat D-pad kiri ditekan
    analogWrite(ena, rightSpeed);
    analogWrite(enb, rightSpeed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  }
  else if (dpadRight) // Belok Kanan
  {
    int leftSpeed = 150; // Kecepatan saat D-pad kanan ditekan
    analogWrite(ena, leftSpeed);
    analogWrite(enb, leftSpeed);
    digitalWrite(in1, LOW);
    digitalWrite(in2,  LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (dpadDown) // Mundur
  {
    analogWrite(ena, speedMode);
    analogWrite(enb, speedMode);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (dpadr1) // Serong Kiri Atas // servo naik
  {
    /*digitalWrite(LSR, HIGH);
    servoy.write(30);
    delay(1000);*/
    analogWrite(ena, 90);
    analogWrite(enb, 150);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (dpadr2) // Serong kiri bawah
  {
    /*digitalWrite(LSR, HIGH);
    servoy.write(0);
    delay(1000);*/
    analogWrite(ena, 150);
    analogWrite(enb, 90);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (dpadl1) // Serong kanan atas
  {
    /*digitalWrite(LSR, HIGH);
    servox.write(30);
    delay(1000);*/
    analogWrite(ena, 150);
    analogWrite(enb, 90);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (dpadl2) // Serong kanan bawah
  {
    /*digitalWrite(LSR, HIGH);
    servox.write(0);
    delay(1000);*/
    analogWrite(ena, 90);
    analogWrite(enb, 150);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (buttonSelect) // Putar kiri
  {
    analogWrite(ena, 120);
    analogWrite(enb, 120);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (buttonStart) // Putar kanan
  {
    analogWrite(ena, 120);
    analogWrite(enb, 120);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  else if (buttonCross) // Laser
  {
    digitalWrite(laser, HIGH);
    Serial.println("LSR");
  }
  else  // Berhenti jika joystick netral
  {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    digitalWrite(laser, LOW);
  }
}

void onConnect()
{
  Serial.println("Connected!");
}

void onDisConnect()
{
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  pinMode(laser, LOW);
  Serial.println("Disconnected!");
}

void setUpPinModes()
{
  pinMode(ena, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enb, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(laser, OUTPUT);
  servox.attach(pinservoy);
  servoy.attach(pinservox);
}

void setup()
{
  setUpPinModes();
  Serial.begin(115200);
  Ps3.attach(notify);
  Ps3.attachOnConnect(onConnect);
  Ps3.attachOnDisconnect(onDisConnect);
  
  Ps3.begin("6c:c8:40:33:d3:b2");//sesuaikan dengan stick
  Serial.println("Ready.");
}

void loop()
{
  // Semua kontrol diatur dalam void notify()
}