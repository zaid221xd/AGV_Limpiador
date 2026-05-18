#include "Arduino.h"
#include "agv_lib.h"

const int agv_lib::_pwmFreq = 5000;
const int agv_lib::_pwmChannelA = 0;
const int agv_lib::_pwmChannelB = 1;
const int agv_lib::_pwmResolution = 8;
const int agv_lib::_dutyCycle = 128;

agv_lib::agv_lib(int ENA, int ENB, int pinA1, int pinA2, int pinB1, int pinB2) {
  ledcSetup(_pwmChannelA, _pwmFreq, _pwmResolution);
  ledcAttachPin(ENA, _pwmChannelA);
  pinMode(pinA1, OUTPUT);
  pinMode(pinA2, OUTPUT);
  ledcSetup(_pwmChannelB, _pwmFreq, _pwmResolution);
  ledcAttachPin(ENB, _pwmChannelB);
  pinMode(pinB1, OUTPUT);
  pinMode(pinB2, OUTPUT);
  _ENA = ENA;
  _ENB = ENB;
  _pinA1 = pinA1;
  _pinA2 = pinA2;
  _pinB1 = pinB1;
  _pinB2 = pinB2;
}

void agv_lib::avanzar() {
  ledcWrite(_pwmChannelA, _dutyCycle);
  ledcWrite(_pwmChannelB, _dutyCycle);
  digitalWrite(_pinA1, HIGH);
  digitalWrite(_pinA2, LOW);
  digitalWrite(_pinB1, HIGH);
  digitalWrite(_pinB2, LOW);
}

void agv_lib::curva(int dutyCycleA, int dutyCycleB) {
  ledcWrite(_pwmChannelA, dutyCycleA);
  ledcWrite(_pwmChannelB, dutyCycleB);
  digitalWrite(_pinA1, HIGH);
  digitalWrite(_pinA2, LOW);
  digitalWrite(_pinB1, HIGH);
  digitalWrite(_pinB2, LOW);
}

void agv_lib::retroceder() {
  ledcWrite(_pwmChannelA, _dutyCycle);
  ledcWrite(_pwmChannelB, _dutyCycle);
  digitalWrite(_pinA1, LOW);
  digitalWrite(_pinA2, HIGH);
  digitalWrite(_pinB1, LOW);
  digitalWrite(_pinB2, HIGH);
}

void agv_lib::izquierda() {
  ledcWrite(_pwmChannelA, _dutyCycle);
  ledcWrite(_pwmChannelB, _dutyCycle);
  digitalWrite(_pinA1, LOW);
  digitalWrite(_pinA2, HIGH);
  digitalWrite(_pinB1, HIGH);
  digitalWrite(_pinB2, LOW);
}

void agv_lib::derecha() {
  ledcWrite(_pwmChannelA, _dutyCycle);
  ledcWrite(_pwmChannelB, _dutyCycle);
  digitalWrite(_pinA1, HIGH);
  digitalWrite(_pinA2, LOW);
  digitalWrite(_pinB1, LOW);
  digitalWrite(_pinB2, HIGH);
}

void agv_lib::stop(){
  ledcWrite(_pwmChannelA, 0);
  ledcWrite(_pwmChannelB, 0);
  digitalWrite(_pinA1, LOW);
  digitalWrite(_pinA2, LOW);
  digitalWrite(_pinB1, LOW);
  digitalWrite(_pinB2, LOW);
}

float agv_lib::medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duracion = pulseIn(echoPin, HIGH, 30000);
  if (duracion == 0) return 999;
  return duracion * 0.0343 / 2.0;
}