#include <Arduino.h>

const int pinoBotao = 2;
const int pinoSpeaker = 4;

String padraoAtual = "";
unsigned long tempoPressionado = 0;
unsigned long tempoSolto = 0;
bool botaoAnterior = LOW;

void traduzirPadrao(String padrao);
void tocarConfirmacao(int frequencia);

void setup() {
  pinMode(pinoBotao, INPUT);
  pinMode(pinoSpeaker, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool estadoBotao = digitalRead(pinoBotao);

  if (estadoBotao == HIGH && botaoAnterior == LOW) {
    tempoPressionado = millis();
    tone(pinoSpeaker, 800);
    delay(20);
  }

  if (estadoBotao == LOW && botaoAnterior == HIGH) {
    noTone(pinoSpeaker);
    unsigned long duracao = millis() - tempoPressionado;
    tempoSolto = millis();

    if (duracao < 300) {
      padraoAtual += "C";
    } else {
      padraoAtual += "L";
    }
    delay(20);
  }

  if (padraoAtual.length() > 0 && estadoBotao == LOW && (millis() - tempoSolto > 1500)) {
    traduzirPadrao(padraoAtual);
    padraoAtual = "";
  }

  botaoAnterior = estadoBotao;
}

void traduzirPadrao(String padrao) {
  if (padrao == "CC") {
    Serial.println("Ola");
    tocarConfirmacao(1000);
  } else if (padrao == "LL") {
    Serial.println("Obrigado");
    tocarConfirmacao(1200);
  } else if (padrao == "CLC") {
    Serial.println("Ajuda");
    tocarConfirmacao(600);
  } else {
    Serial.println("Desconhecido");
    tocarConfirmacao(300);
  }
}

void tocarConfirmacao(int frequencia) {
  tone(pinoSpeaker, frequencia, 150);
}

