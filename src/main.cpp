#include <Arduino.h>

int spValue = 0;
int pvValue = 0;
const int pin_mv = 9;
const int pin_pv = A4;
const int pin_sp = A0;

float kp = 0.5;
float ki = 0.1;
float kd = 0.05;
float integral = 0;
float erroAnterior = 0;
int basePWM = 40;
float acao = 0;

void setup() {
  Serial.begin(9600);
  pinMode(pin_mv, OUTPUT);
}

void loop() {
  spValue = analogRead(pin_sp);
  pvValue = analogRead(pin_pv);

  float erro = pvValue - spValue;

  integral += erro * 0.05;
  if (integral > 200) integral = 200;
  if (integral < -200) integral = -200;

  float derivada = (erro - erroAnterior) / 0.05;

  acao = basePWM + kp * erro + ki * integral + kd * derivada;

  if (acao > 255) acao = 255;
  if (acao < 0) acao = 0;

  analogWrite(pin_mv, (int)acao);

  Serial.print("SP:");
  Serial.print(spValue);
  Serial.print(",PV:");
  Serial.print(pvValue);
  Serial.print(",MV:");
  Serial.println((int)acao);

  erroAnterior = erro;

  delay(50);
}