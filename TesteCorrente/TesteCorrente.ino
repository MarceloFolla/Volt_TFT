#include <Wire.h>
#include <SSD1306Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

SSD1306Wire display(0x3c, SDA, SCL);

const int analogPin = 34;
const int minValue = 1890; // Valor mínimo lido no pino analógico (0 A)
const int maxValue = 3045; // Valor máximo lido no pino analógico (900 A)

float current = 0.0;

unsigned long previousMillis = 0;
const unsigned long interval = 1000; // Intervalo de 2 segundos

const int numSamples = 50;
int samples[numSamples];
int sampleIndex = 0;

void setup() {
  Serial.begin(115200);

  if (!display.init()) {
    Serial.println(F("Erro ao inicializar o display SSD1306"));
    while (true);
  }

  display.displayOn();
  display.flipScreenVertically();
  display.clear();
}

void loop() {
  unsigned long currentMillis = millis();

  // Verifica se passaram 2 segundos desde a última atualização
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Calcula a média das amostras
    float averageCurrent = 0;
    for (int i = 0; i < numSamples; i++) {
      averageCurrent += map(samples[i], minValue, maxValue, 0, 900);
    }
    averageCurrent /= numSamples;

    display.clear();
    displayAnalogValue(samples[sampleIndex]);
    displayCurrent(averageCurrent);
    display.display();
  }

  int rawValue = analogRead(analogPin);

  // Armazena a amostra no buffer circular
  samples[sampleIndex] = rawValue;
  sampleIndex = (sampleIndex + 1) % numSamples;
}

void displayAnalogValue(int rawValue) {
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_16);
  
  display.drawString(0, 0, F("Valor Analógico:"));
  display.drawString(40, 20, String(rawValue));
}

void displayCurrent(float averageCurrent) {
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_16);
  
  display.drawString(0, 40, F("Média:"));
  display.drawString(60, 40, String(averageCurrent, 2) + F(" A"));
}
