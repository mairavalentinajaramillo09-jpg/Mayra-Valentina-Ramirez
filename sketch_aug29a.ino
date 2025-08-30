/**
 * ------------------------------------------------------------
 * Nombre:     Mayra Valentina Ramírez Jaramillo
 * Materia:    Embebidos
 * Profesor:   Oscar
 * Actividad:  Calculadora básica con Arduino nano
 */


// Taller - Calculadora básica con Arduino Nano y LED integrado
// Operaciones: suma, resta, multiplicación y división
// Parpadea según el resultado:
// 1 vez si es positivo
// 2 veces si es negativo
// 3 veces si es cero

int led = 7;   // LED externo en el pin D7 con resistencia de 1k

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  Serial.println("Calculadora basica. Introduzca una operacion");
}

void loop() {
  if (Serial.available() > 0) {
    String entrada = Serial.readStringUntil('\n');
    entrada.trim();

    int indice = -1;
    char op;

    for (int i = 0; i < entrada.length(); i++) {
      if (entrada[i] == '+' || entrada[i] == '-' || entrada[i] == '*' || entrada[i] == '/') {
        indice = i;
        op = entrada[i];
        break;
      }
    }

    if (indice == -1) {
      Serial.println("");
      return;
    }

    int num1 = entrada.substring(0, indice).toInt();
    int num2 = entrada.substring(indice + 1).toInt();
    int resultado = 0;

    if (op == '+') {
      resultado = num1 + num2;
      Serial.print("Resultado: ");
      Serial.println(resultado);
    }
    else if (op == '-') {
      resultado = num1 - num2;
      Serial.print("Resultado: ");
      Serial.println(resultado);
    }
    else if (op == '*') {
      resultado = num1 * num2;
      Serial.print("Resultado: ");
      Serial.println(resultado);
    }
    else if (op == '/') {
      if (num2 != 0) {
        resultado = num1 / num2;
        Serial.print("Resultado: ");
        Serial.println(resultado);
      }
      else {
        Serial.println("Error: Division entre 0");
        return;
      }
    }

    // Encender LED segun el resultado
    if (op == '/') {
      for (int i = 0; i < 4; i++) {
        digitalWrite(led, HIGH);
        delay(1000);
        digitalWrite(led, LOW);
        delay(1000);
      }
    }
    else if (resultado > 0) {
      for (int i = 0; i < 1; i++) {
        digitalWrite(led, HIGH);
        delay(1000);
        digitalWrite(led, LOW);
        delay(1000);
      }
    }
    else if (resultado < 0) {
      for (int i = 0; i < 2; i++) {
        digitalWrite(led, HIGH);
        delay(1000);
        digitalWrite(led, LOW);
        delay(1000);
      }
    }
    else if (resultado == 0) {
      for (int i = 0; i < 3; i++) {
        digitalWrite(led, HIGH);
        delay(1000);
        digitalWrite(led, LOW);
        delay(1000);
      }
    }
  }
}
