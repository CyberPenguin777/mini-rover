#include <Wire.h>
#include <AFMotor.h>

AF_DCMotor motor1(1); // Motor de en medio derecho
AF_DCMotor motor2(2); // Motor trasero derecho
AF_DCMotor motor3(3); // Motor de en medio izquierdo
AF_DCMotor motor4(4); // Motor trasero izquierdo

String mensaje = "";

void setup() {
  Serial.begin(9600);
  Wire.begin(8); // Dirección I2C del UNO esclavo
  Wire.onReceive(recibir);

  motor1.setSpeed(255);
  motor2.setSpeed(255);
  motor3.setSpeed(255);
  motor4.setSpeed(255);

  Serial.println("UNO listo para recibir comandos desde Nano");
}

void loop() {
  if (mensaje == "adelante") { moverAdelante(); mensaje = ""; }
  else if (mensaje == "atras") { moverAtras(); mensaje = ""; }
  else if (mensaje == "izquierda") { girarIzquierda(); mensaje = ""; }
  else if (mensaje == "derecha") { girarDerecha(); mensaje = ""; }
  else if (mensaje == "detener") { detener(); mensaje = ""; }
}

void recibir(int howMany) {
  mensaje = "";
  while (Wire.available()) {
    mensaje += (char)Wire.read();
  }
}

// Funciones de movimiento

void moverAdelante() {
  motor1.run(FORWARD); motor2.run(FORWARD);
  motor3.run(FORWARD); motor4.run(FORWARD);
  Serial.println("Motores traseros adelante");
}

void moverAtras() {
  motor1.run(BACKWARD); motor2.run(BACKWARD);
  motor3.run(BACKWARD); motor4.run(BACKWARD);
  Serial.println("Motores traseros atrás");
}

void girarIzquierda() {
  motor1.run(FORWARD); motor2.run(FORWARD); // Derecha adelante
  motor3.run(BACKWARD); motor4.run(BACKWARD); // Izquierda atrás
  Serial.println("Giro izquierda (traseros)");
}

void girarDerecha() {
  motor1.run(BACKWARD); motor2.run(BACKWARD); // Derecha atrás
  motor3.run(FORWARD); motor4.run(FORWARD);   // Izquierda adelante
  Serial.println("Giro derecha (traseros)");
}

void detener() {
  motor1.run(RELEASE); motor2.run(RELEASE);
  motor3.run(RELEASE); motor4.run(RELEASE);
  Serial.println("Motores traseros detenidos");
}