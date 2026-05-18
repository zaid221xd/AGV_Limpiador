#include "agv_lib.h"

// --- Pines ultrasónicos ---
#define TRIG_FL 12
#define ECHO_FL 13
#define TRIG_FR 14
#define ECHO_FR 15
#define TRIG_BL 16
#define ECHO_BL 17
#define TRIG_BR 18
#define ECHO_BR 19

// --- Pines infrarrojos ---
#define IR_L 34
#define IR_R 35

// --- Umbrales (cm) ---
#define DIST_OBSTACULO   20.0
#define DIST_PARED_IDEAL 12.0
#define DIST_PARED_MIN    8.0
#define DIST_PARED_MAX   18.0

// --- PWM base ---
#define VEL_BASE 128
#define VEL_MAX  200
#define VEL_MIN   60

agv_lib robot(21, 9, 22, 23, 10, 11);

// --- Estados ---
enum Estado { SEGUIR_PARED, BUSCAR_PARED, ESQUIVAR_FRENTE, RETROCEDER };
Estado estadoActual = BUSCAR_PARED;

unsigned long tiempoRetroceso = 0;
#define DURACION_RETROCESO 600 // ms máximo retrocediendo

void setup() {
  pinMode(TRIG_FL, OUTPUT); pinMode(ECHO_FL, INPUT);
  pinMode(TRIG_FR, OUTPUT); pinMode(ECHO_FR, INPUT);
  pinMode(TRIG_BL, OUTPUT); pinMode(ECHO_BL, INPUT);
  pinMode(TRIG_BR, OUTPUT); pinMode(ECHO_BR, INPUT);
  pinMode(IR_L, INPUT);
  pinMode(IR_R, INPUT);
  Serial.begin(115200);
}

void loop() {
  // --- Leer sensores ---
  float dFL = robot.medirDistancia(TRIG_FL, ECHO_FL);
  float dFR = robot.medirDistancia(TRIG_FR, ECHO_FR);
  float dBL = robot.medirDistancia(TRIG_BL, ECHO_BL);
  float dBR = robot.medirDistancia(TRIG_BR, ECHO_BR);
  bool bordeL = digitalRead(IR_L) == LOW;
  bool bordeR = digitalRead(IR_R) == LOW;
  bool hayParedIzq = (dFL < DIST_OBSTACULO || dBL < DIST_OBSTACULO);

  Serial.printf("[%d] FL:%.1f FR:%.1f BL:%.1f BR:%.1f | B:%d%d\n",
                estadoActual, dFL, dFR, dBL, dBR, bordeL, bordeR);

  // === PRIORIDAD GLOBAL: Borde → siempre interrumpe ===
  if (bordeL || bordeR) {
    estadoActual = RETROCEDER;
    tiempoRetroceso = millis();
  }

  switch (estadoActual) {

    // -------------------------------------------------
    case SEGUIR_PARED: {
      // Obstáculo frontal bilateral → esquivar
      if (dFL < DIST_PARED_MIN && dFR < DIST_OBSTACULO) {
        estadoActual = ESQUIVAR_FRENTE;
        break;
      }
      // Perdió la pared → buscarla
      if (!hayParedIzq) {
        estadoActual = BUSCAR_PARED;
        break;
      }

      // --- Corrección proporcional con dFL y dBL ---
      // Error de distancia: qué tan lejos está de la distancia ideal
      float distProm = (dFL + dBL) / 2.0;
      float errorDist = distProm - DIST_PARED_IDEAL; // + = lejos, - = cerca

      // Error de ángulo: si dFL < dBL la nariz apunta a la pared
      float errorAngulo = dBL - dFL; // + = nariz abierta, - = nariz cerrada

      // Corrección combinada (puedes ajustar los pesos)
      float correccion = (errorDist * 2.0) + (errorAngulo * 3.0);
      correccion = constrain(correccion, -60, 60);

      int velIzq = constrain((int)(VEL_BASE - correccion), VEL_MIN, VEL_MAX);
      int velDer = constrain((int)(VEL_BASE + correccion), VEL_MIN, VEL_MAX);

      robot.curva(velIzq, velDer);
      break;
    }

    // -------------------------------------------------
    case BUSCAR_PARED: {
      // Girar suave izquierda buscando la pared
      if (hayParedIzq) {
        estadoActual = SEGUIR_PARED;
        break;
      }
      // Obstáculo frontal mientras busca
      if (dFL < DIST_OBSTACULO && dFR < DIST_OBSTACULO) {
        estadoActual = ESQUIVAR_FRENTE;
        break;
      }
      robot.curva(80, 140); // giro suave izquierda
      break;
    }

    // -------------------------------------------------
    case ESQUIVAR_FRENTE: {
      // Revisar borde trasero antes de retroceder
      if (bordeL || bordeR) {
        estadoActual = RETROCEDER;
        tiempoRetroceso = millis();
        break;
      }
      // Revisar sensores traseros
      if (dBL < DIST_PARED_MIN || dBR < DIST_PARED_MIN) {
        // Hay algo atrás también → detenerse
        robot.stop();
        break;
      }
      // Camino atrás libre → retroceder
      estadoActual = RETROCEDER;
      tiempoRetroceso = millis();
      break;
    }

    // -------------------------------------------------
    case RETROCEDER: {
      // Checar sensores traseros y borde continuamente (no bloqueante)
      if (dBL < DIST_PARED_MIN || dBR < DIST_PARED_MIN) {
        // Algo atrás → parar y esquivar
        robot.stop();
        delay(100);
        robot.curva(150, 60); // giro derecha sobre el sitio
        delay(400);
        estadoActual = BUSCAR_PARED;
        break;
      }
      if (bordeL || bordeR) {
        // Borde atrás → parar inmediatamente
        robot.stop();
        estadoActual = BUSCAR_PARED;
        break;
      }
      // Retroceder por tiempo limitado
      robot.retroceder();
      if (millis() - tiempoRetroceso > DURACION_RETROCESO) {
        robot.curva(150, 60); // giro derecha
        delay(400);
        estadoActual = BUSCAR_PARED;
      }
      break;
    }
  }
}
