#include <Servo.h>

// Pinos da sua montagem
const byte PinTrigger = 5;
const byte PinEcho = 6;

const byte PinLEDverde = 2;
const byte PinLEDamarelo = 3;
const byte PinLEDvermelho = 4;

const byte PinBuzzer = A0;
const byte PinServo = 9;

// Limites em CENTIMETROS
const float LimiteAmarelo = 100.0;
const float LimiteVermelho = 50.0;

// Posicoes da comporta
const int ComportaFechada = 0;
const int ComportaAberta = 90;

Servo comporta;

float MedeDistancia() {
  // Dispara o sensor ultrassonico
  digitalWrite(PinTrigger, LOW);
  delayMicroseconds(2);

  digitalWrite(PinTrigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(PinTrigger, LOW);

  // Aguarda o eco por ate 30 milissegundos
  unsigned long tempo = pulseIn(PinEcho, HIGH, 30000UL);

  // Sem eco: indica falha de leitura
  if (tempo == 0) {
    return -1.0;
  }

  // Converte o tempo para distancia em cm
  return tempo * 0.01723;
}

void setup() {
  pinMode(PinTrigger, OUTPUT);
  pinMode(PinEcho, INPUT);

  pinMode(PinLEDverde, OUTPUT);
  pinMode(PinLEDamarelo, OUTPUT);
  pinMode(PinLEDvermelho, OUTPUT);
  pinMode(PinBuzzer, OUTPUT);

  digitalWrite(PinTrigger, LOW);
  digitalWrite(PinLEDverde, LOW);
  digitalWrite(PinLEDamarelo, LOW);
  digitalWrite(PinLEDvermelho, LOW);
  noTone(PinBuzzer);

  comporta.attach(PinServo);
  comporta.write(ComportaFechada);

  Serial.begin(9600);
}

void loop() {
  float distancia = MedeDistancia();

  if (distancia < 0) {
    // Mantem o ultimo estado ate receber uma leitura valida
    Serial.println("ERRO: sem eco. Confira TRIG D5, ECHO D6, 5V e GND.");
    delay(200);
    return;
  }

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.print(" cm | ");

  if (distancia <= LimiteVermelho) {
    // EMERGENCIA
    digitalWrite(PinLEDverde, LOW);
    digitalWrite(PinLEDamarelo, LOW);
    digitalWrite(PinLEDvermelho, HIGH);

    comporta.write(ComportaAberta);
    tone(PinBuzzer, 1000);

    Serial.println("EMERGENCIA | Vermelho | Comporta 90 graus | Alarme ligado");

  } else if (distancia <= LimiteAmarelo) {
    // ATENCAO
    digitalWrite(PinLEDverde, LOW);
    digitalWrite(PinLEDamarelo, HIGH);
    digitalWrite(PinLEDvermelho, LOW);

    comporta.write(ComportaAberta);
    noTone(PinBuzzer);

    Serial.println("ATENCAO | Amarelo | Comporta 90 graus | Alarme desligado");

  } else {
    // NIVEL SEGURO
    digitalWrite(PinLEDverde, HIGH);
    digitalWrite(PinLEDamarelo, LOW);
    digitalWrite(PinLEDvermelho, LOW);

    comporta.write(ComportaFechada);
    noTone(PinBuzzer);

    Serial.println("SEGURO | Verde | Comporta 0 graus | Alarme desligado");
  }

  delay(200);
}
