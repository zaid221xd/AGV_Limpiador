#ifndef agv_lib_h
#define agv_lib_h

#include <Arduino.h>

class agv_lib {
  public:
    agv_lib(int ENA, int ENB, int pinA1, int pinA2, int pinB1, int pinB2);
    void avanzar();
    void curva(int dutyCycleA, int dutyCycleB);
    void retroceder();
    void izquierda();
    void derecha();
    void stop();
    float medirDistancia(int trigPin, int echoPin);
  private:
    int _ENA;
    int _ENB;
    int _pinA1;
    int _pinA2;
    int _pinB1;
    int _pinB2;
    const int _pwmFreq;
    const int _pwmChannelA;
    const int _pwmChannelB;
    const int _pwmResolution;
    const int _dutyCycle;
};

#endif
