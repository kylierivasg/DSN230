#include <Adafruit_CircuitPlayground.h>

void setup() {
  CircuitPlayground.begin();
  CircuitPlayground.setBrightness(30);
}

void loop() {
  if (CircuitPlayground.rightButton()) {
    // Bouton de droite : lumières roses + son aigu
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 255, 20, 147);
    }
    CircuitPlayground.playTone(880, 100);
  }
  else if (CircuitPlayground.leftButton()) {
    // Bouton de gauche : lumières vertes + son grave
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 0, 255, 0);
    }
    CircuitPlayground.playTone(440, 100);
  }
  else {
    CircuitPlayground.clearPixels();
  }
}