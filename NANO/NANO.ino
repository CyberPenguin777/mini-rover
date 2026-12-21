#include <Wire.h>

#define SLAVE_ADDR 8  // Dirección I2C del UNO

// Motores del Nano (L9110)
const int A_IN1 = 9;
const int A_IN2 = 10;
const int B_IN1 = 5;
const int B_IN2 = 6;

void setup() {
  Serial.begin(9600); // Comunicación Serial con HC-06
  Wire.begin();        // I2C como maestro

  pinMode(A_IN1, OUTPUT);
  pinMode(A_IN2, OUTPUT);
  pinMode(B_IN1, OUTPUT);
  pinMode(B_IN2, OUTPUT);

  detenerMotores();
  Serial.println("Nano maestro listo para recibir comandos Bluetooth");
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    Serial.print("Comando recibido: "); Serial.println(command);

    switch (command) {
      case 'F': moverAdelante(); enviarComando("adelante"); break;
      case 'B': moverAtras(); enviarComando("atras"); break;
      case 'L': girarIzquierda(); enviarComando("izquierda"); break;
      case 'R': girarDerecha(); enviarComando("derecha"); break;
      case 'S': detenerMotores(); enviarComando("detener"); break;
    }
  }
}

// Funciones de movimiento

void moverAdelante() {
  analogWrite(A_IN1, 255); analogWrite(A_IN2, 0);
  analogWrite(B_IN1, 255); analogWrite(B_IN2, 0);
  Serial.println("Motores delanteros adelante");
}

void moverAtras() {
  analogWrite(A_IN1, 0); analogWrite(A_IN2, 255);
  analogWrite(B_IN1, 0); analogWrite(B_IN2, 255);
  Serial.println("Motores delanteros atrás");
}

void girarIzquierda() {
  analogWrite(A_IN1, 0); analogWrite(A_IN2, 255); // Izquierda atrás
  analogWrite(B_IN1, 255); analogWrite(B_IN2, 0); // Derecha adelante
  Serial.println("Giro izquierda (llantas delanteras)");
}

void girarDerecha() {
  analogWrite(A_IN1, 255); analogWrite(A_IN2, 0); // Izquierda adelante
  analogWrite(B_IN1, 0); analogWrite(B_IN2, 255); // Derecha atrás
  Serial.println("Giro derecha (llantas delanteros)");
}

void detenerMotores() {
  analogWrite(A_IN1, 0); analogWrite(A_IN2, 0);
  analogWrite(B_IN1, 0); analogWrite(B_IN2, 0);
  Serial.println("Motores delanteros detenidos");
}

// Enviar comando al UNO

void enviarComando(String cmd) {
  Wire.beginTransmission(SLAVE_ADDR);
  Wire.write(cmd.c_str());
  Wire.endTransmission();
}