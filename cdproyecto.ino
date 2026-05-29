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
# Radar Ultrasónico con ESP32, HC-SR04, Servo y Pantalla OLED

## Descripción

Este proyecto implementa un radar ultrasónico utilizando un ESP32, un sensor HC-SR04, un servomotor de 180° y una pantalla OLED SSD1306. El servomotor realiza un barrido de 0° a 180°, mientras el sensor ultrasónico mide la distancia de los objetos presentes en el entorno. La información se representa gráficamente en la pantalla OLED simulando el funcionamiento de un radar.

---

## Componentes utilizados

- ESP32
- Sensor ultrasónico HC-SR04
- Servomotor 180°
- Pantalla OLED SSD1306 128x64 I2C
- Cables de conexión
- Fuente de alimentación 5V

---

## Librerías utilizadas

### ESP32Servo.h

Permite controlar servomotores utilizando señales PWM generadas por el ESP32.

```cpp
#include <ESP32Servo.h>
```

### Wire.h

Implementa la comunicación I2C entre el ESP32 y la pantalla OLED.

```cpp
#include <Wire.h>
```

### U8g2lib.h

Proporciona funciones gráficas para controlar la pantalla OLED SSD1306.

```cpp
#include <U8g2lib.h>
```

### math.h

Se utiliza para realizar cálculos trigonométricos necesarios para dibujar el radar.

```cpp
#include <math.h>
```

---

## Conexiones

### Pantalla OLED SSD1306

| OLED | ESP32 |
|--------|--------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

---

### Servomotor

| Servo | ESP32 |
|---------|---------|
| VCC | 5V |
| GND | GND |
| Señal | GPIO18 |

> Se recomienda utilizar una fuente externa de 5V para alimentar el servomotor cuando sea necesario.

---

### Sensor HC-SR04

| HC-SR04 | ESP32 |
|------------|----------|
| VCC | 5V |
| GND | GND |
| TRIG | GPIO5 |
| ECHO | GPIO19 |

> Se recomienda utilizar un divisor de tensión para adaptar la salida ECHO de 5V a 3.3V antes de conectarla al ESP32.

---

## Funcionamiento del sistema

1. El servomotor mueve el sensor ultrasónico desde 0° hasta 180°.
2. El HC-SR04 envía un pulso ultrasónico y mide el tiempo de retorno del eco.
3. El ESP32 calcula la distancia al objeto detectado.
4. Se actualiza la pantalla OLED mostrando:
   - Arcos de referencia.
   - Línea de barrido del radar.
   - Objetos detectados.
5. El barrido se realiza continuamente de izquierda a derecha y viceversa.

---

## Cálculo de distancia

La distancia se calcula mediante la ecuación:

\[
Distancia = \frac{Tiempo \times 0.0343}{2}
\]

Donde:

- Tiempo: duración del pulso de eco en microsegundos.
- 0.0343 cm/μs: velocidad del sonido.
- Se divide entre 2 debido al recorrido de ida y vuelta de la onda ultrasónica.

---

## Estructura del programa

### medirDistancia()

Genera el pulso de disparo para el HC-SR04 y calcula la distancia al objeto.

### dibujarRadar()

Dibuja la interfaz gráfica del radar en la pantalla OLED, incluyendo:

- Arcos de referencia.
- Línea de barrido.
- Objetos detectados.

### setup()

Inicializa:

- Comunicación serial.
- Pantalla OLED.
- Servomotor.
- Sensor ultrasónico.

También muestra una pantalla de inicio.

### loop()

Realiza continuamente:

- Barrido de 0° a 180°.
- Medición de distancia.
- Actualización de la pantalla OLED.
- Envío de datos al monitor serial.

---

## Salida por Monitor Serial

Ejemplo:

```text
Angulo: 45  Distancia: 18.52 cm
Angulo: 46  Distancia: 18.41 cm
Angulo: 47  Distancia: 18.39 cm
```

---

## Resultado

El sistema genera una visualización en tiempo real similar a un radar, permitiendo detectar objetos y representar su posición angular y distancia dentro del área de exploración.
