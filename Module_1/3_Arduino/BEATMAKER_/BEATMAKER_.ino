#include <Adafruit_CircuitPlayground.h>

// Circuit Playground Express
// Bouton A = bouton gauche, Bouton B = bouton droit

byte decalage = 0;  // position dans l'arc-en-ciel

void setup() {
  CircuitPlayground.begin();
  CircuitPlayground.setBrightness(40);  // 0 à 255
}

void loop() {
  bool boutonA = CircuitPlayground.leftButton();
  bool boutonB = CircuitPlayground.rightButton();

  if (boutonA && boutonB) {
    // Boutons A + B : lumières roses + son moyen
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 255, 20, 147);
    }
    CircuitPlayground.playTone(500, 50);  // son entre le grave et l'aigu
  }
  else if (boutonB) {
    // Bouton B : toutes les lumières allumées + son aigu
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 30, 50, 255);
    }
    CircuitPlayground.playTone(1000, 50);  // son aigu
  }
  else if (boutonA) {
    // Bouton A : lumières vertes + son grave
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 0, 255, 0);
    }
    CircuitPlayground.playTone(200, 50);  // son grave
  }
  else {
    // Aucun bouton : arc-en-ciel qui défile
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, CircuitPlayground.colorWheel(decalage + i * 25));
    }
    decalage += 3;
    delay(20);
  }
}