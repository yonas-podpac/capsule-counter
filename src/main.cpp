#include "controller.h"
#include "menu.h"

Controller* controller = nullptr;
Menu menu;
TaskHandle_t controllerTask = NULL;
TaskHandle_t menuTask = NULL;

/**
 * Menu Task Function
 * 
 * Function used to handle tasks assigned to core 0.
 */
void menuHandlerTask(void * pvParameters) {
  // Update Menu
  menu.update();
  vTaskDelay(pdMS_TO_TICKS(1));
}

/**
 * Controller Task Function
 * 
 * Function used to handle tasks assigned to core 1.
 */
void controllerHandlerTask(void * pvParameters) {
  Controller* ctrl = (Controller*) pvParameters;

  // Update Controller
  ctrl->update();
  vTaskDelay(pdMS_TO_TICKS(1));
}

void setup() {
  Serial.begin(115200);
  Serial.println("[Main] Capsule Counter Setup Beginning");
  controller = new Controller();
  controller->begin();
  menu.begin();
  // xTaskCreatePinnedToCore(controllerHandlerTask, "Controller Handling", 16384, controller, 3, &controllerTask, 0);
}

void loop() {
  menu.update();
  controller->update();
  delay(1);
}