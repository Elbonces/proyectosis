#include <ESP32Servo.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <math.h>

// ======================================================
// OLED SSD1306 I2C
// SDA -> GPIO21
// SCL -> GPIO22
// ======================================================

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

// ======================================================
// SERVO 180°
// Señal -> GPIO18
// ======================================================

Servo servo;

// ======================================================
// HC-SR04
// SOLO SENSOR 1
// ======================================================

#define TRIG1 5
#define ECHO1 19

// ======================================================
// VARIABLES
// ======================================================

float distancia = 0;

// ======================================================
// FUNCION DISTANCIA
// ======================================================

float medirDistancia(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH, 30000);

  if (duracion == 0) {
    return 0;
  }

  float distancia = duracion * 0.0343 / 2;

  return distancia;
}

// ======================================================
// FUNCION RADAR OLED
// ======================================================

void dibujarRadar(int angulo, float distancia) {

  u8g2.clearBuffer();

  // ==================================================
  // CENTRO RADAR
  // ==================================================

  int cx = 64;
  int cy = 63;

  // ==================================================
  // ARCOS
  // ==================================================

  u8g2.drawCircle(cx, cy, 15,
                  U8G2_DRAW_UPPER_LEFT |
                  U8G2_DRAW_UPPER_RIGHT);

  u8g2.drawCircle(cx, cy, 30,
                  U8G2_DRAW_UPPER_LEFT |
                  U8G2_DRAW_UPPER_RIGHT);

  u8g2.drawCircle(cx, cy, 45,
                  U8G2_DRAW_UPPER_LEFT |
                  U8G2_DRAW_UPPER_RIGHT);

  u8g2.drawCircle(cx, cy, 60,
                  U8G2_DRAW_UPPER_LEFT |
                  U8G2_DRAW_UPPER_RIGHT);

  // ==================================================
  // LINEA BASE
  // ==================================================

  u8g2.drawLine(4, 63, 124, 63);

  // ==================================================
  // LINEA RADAR
  // ==================================================

  float rad = radians(angulo);

  int x = cx + 60 * cos(rad);
  int y = cy - 60 * sin(rad);

  u8g2.drawLine(cx, cy, x, y);

  // ==================================================
  // OBJETO DETECTADO
  // ==================================================

  // limitar distancia visible
  if (distancia > 0 && distancia < 60) {

    int ox = cx + distancia * cos(rad);
    int oy = cy - distancia * sin(rad);

    u8g2.drawDisc(ox, oy, 2);
  }

  // ==================================================
  // ENVIAR A OLED
  // ==================================================

  u8g2.sendBuffer();
}

// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(115200);

  // OLED
  u8g2.begin();

  // SERVO
  servo.attach(18);

  // HC-SR04
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);

  // PANTALLA INICIO
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(12, 30, "RADAR INICIANDO");

  u8g2.sendBuffer();

  delay(2000);
}

// ======================================================
// LOOP
// ======================================================

void loop() {

  // ==================================================
  // BARRIDO 0° -> 180°
  // ==================================================

  for (int angulo = 0; angulo <= 180; angulo++) {

    // mover servo
    servo.write(angulo);

    delay(15);

    // medir distancia
    distancia = medirDistancia(TRIG1, ECHO1);

    // dibujar radar
    dibujarRadar(angulo, distancia);

    // serial
    Serial.print("Angulo: ");
    Serial.print(angulo);

    Serial.print("  Distancia: ");
    Serial.print(distancia);

    Serial.println(" cm");
  }

  // ==================================================
  // BARRIDO 180° -> 0°
  // ==================================================

  for (int angulo = 180; angulo >= 0; angulo--) {

    servo.write(angulo);

    delay(15);

    distancia = medirDistancia(TRIG1, ECHO1);

    dibujarRadar(angulo, distancia);

    Serial.print("Angulo: ");
    Serial.print(angulo);

    Serial.print("  Distancia: ");
    Serial.print(distancia);

    Serial.println(" cm");
  }
}
