#include "controller.h"
#include "menu.h"

Controller* controller = nullptr;
Menu* menu = nullptr;
TaskHandle_t controllerTask = NULL;
TaskHandle_t menuTask = NULL;
QueueHandle_t menu2ControlCommandQueue;
QueueHandle_t control2MenuCommandQueue;

/**
 * Menu Task Function
 * 
 * Function used to handle tasks assigned to core 0.
 */
void menuHandlerTask(void * pvParameters) {
  // Print Core Message
  Serial.print("[Main] Menu Task running on Core ");
  Serial.println(xPortGetCoreID());
  
  // Assign Menu Pointer
  Menu* mnu = (Menu*) pvParameters;

  // Initialise Controller Command
  ControlCommand rxCmd;

  // Enter Infinite Loop
  for (;;) {
    // Check for Control to Menu Command
    if (xQueueReceive(control2MenuCommandQueue, &rxCmd, 0) == pdTRUE) {}

    // Update Menu Tasks
    MenuCommand cmd = mnu->update();

    // Send Command to Controller if Required
    if (cmd.limit > 0 || cmd.home) xQueueSend(menu2ControlCommandQueue, &cmd, portMAX_DELAY);

    // Add Task Delay
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

/**
 * Controller Task Function
 * 
 * Function used to handle tasks assigned to core 1.
 */
void controllerHandlerTask(void * pvParameters) {
  // Print Core Message
  Serial.print("[Main] Controller Task running on Core ");
  Serial.println(xPortGetCoreID());
  
  // Assign Controller Pointer
  Controller* ctrl = (Controller*) pvParameters;

  // Initialise Menu Command
  MenuCommand rxCmd;

  // Enter Infinite Loop
  for (;;) {
    // Check for Menu to Control Command
    if (xQueueReceive(menu2ControlCommandQueue, &rxCmd, 0) == pdTRUE) {}

    // Update Controller Tasks
    ControlCommand cmd = ctrl->update();
    
    // Send Command to Menu
    xQueueSend(control2MenuCommandQueue, &cmd, portMAX_DELAY);

    // Add Task Delay
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

void setup() {
  // Set Serial Baud Rate
  Serial.begin(115200);
  Serial.println("[Main] Capsule Counter Setup Beginning");

  // Initialise Menu
  menu = new Menu();
  menu->begin();

  // Initialise Controller
  controller = new Controller();
  controller->begin();

  // Initiailise Command Queues
  menu2ControlCommandQueue = xQueueCreate(10, sizeof(MenuCommand));
  control2MenuCommandQueue = xQueueCreate(10, sizeof(ControlCommand));

  // Assign Menu Tasks to Core 0
  xTaskCreatePinnedToCore(menuHandlerTask, "Menu Handling", 10000, menu, 1, &menuTask, 0);
  delay(500);

  // Assign Controller Tasks to Core 1
  xTaskCreatePinnedToCore(controllerHandlerTask, "Controller Handling", 16384, controller, 3, &controllerTask, 1);
  delay(500);
}

void loop() {}