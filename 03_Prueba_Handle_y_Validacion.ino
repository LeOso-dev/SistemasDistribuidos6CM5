/*
 * Prueba 3: Uso de pxCreatedTask (TaskHandle_t) y validacion pdPASS
 * Objetivo: Guardar el handle del LED rojo para suspenderlo y reanudarlo.
 */
#include <Arduino_FreeRTOS.h>

#define LED_ROJO 6

TaskHandle_t handleRojo = NULL;

void tareaRojo(void *pvParameters) {
  (void)pvParameters;
  pinMode(LED_ROJO, OUTPUT);

  for (;;) {
    digitalWrite(LED_ROJO, !digitalRead(LED_ROJO));
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void tareaControl(void *pvParameters) {
  (void)pvParameters;

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(3000));
    Serial.println(F("Pausando LED Rojo por 3 segundos..."));
    vTaskSuspend(handleRojo); // Usamos el handle guardado

    vTaskDelay(pdMS_TO_TICKS(3000));
    Serial.println(F("Reanudando LED Rojo..."));
    vTaskResume(handleRojo);  // Volvemos a usar el handle
  }
}

void setup() {
  Serial.begin(9600);

  // Guardamos el handle de la tarea roja (&handleRojo) y verificamos pdPASS
  if (xTaskCreate(tareaRojo, "T_ROJO", 100, NULL, 1, &handleRojo) == pdPASS) {
    Serial.println(F("Tarea Roja creada con exito."));
  }

  // En esta no necesitamos el handle, por eso pasamos NULL
  xTaskCreate(tareaControl, "T_CONTROL", 160, NULL, 2, NULL);
}

void loop() {}
