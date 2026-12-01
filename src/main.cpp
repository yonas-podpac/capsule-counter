#include "controller.h"

Controller* controller = nullptr;

void setup() {
  Serial.begin(115200);
  controller = new Controller();
  controller->begin();
  Serial.println("[Main] Capsule Counter Setup Beginning");
}

void loop() {
  if (controller) {
    controller->update();
  }
}