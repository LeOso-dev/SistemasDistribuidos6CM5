/*
 * Prueba 2: Comparacion de usStackDepth y uxPriority
 * Objetivo: Ver el espacio libre en pila de una tarea ligera vs una con Serial.
 */
#include <Arduino_FreeRTOS.h>

#define LED_AMARILLO 7

void tareaLedRapido(void *pvParameters) {
  (void)pvParameters;
  pinMode(LED_AMARILLO, OUTPUT);

  for (;;) {
    digitalWrite(LED_AMARILLO, !digitalRead(LED_AMARILLO));
    vTaskDelay(pdMS_TO_TICKS(250));
  }
}

void tareaRevisionMemoria(void *pvParameters) {
  (void)pvParameters;

  for (;;) {
    // Consultamos cuanta pila libre tiene esta misma tarea (NULL)
    UBaseType_t stackLibre = uxTaskGetStackHighWaterMark(NULL);
    UBaseType_t prioridad  = uxTaskPriorityGet(NULL);

    Serial.print(F("Tarea: "));
    Serial.print(pcTaskGetName(NULL));
    Serial.print(F(" | Prio: "));
    Serial.print(prioridad);
    Serial.print(F(" | Stack libre (bytes): "));
    Serial.println(stackLibre);

    vTaskDelay(pdMS_TO_TICKS(1500));
  }
}

void setup() {
  Serial.begin(9600);

  // Pila pequena (96) y prioridad baja (1) porque solo prende un LED
  xTaskCreate(tareaLedRapido, "LED_AMARILLO", 96, NULL, 1, NULL);

  // Pila grande (192) y prioridad alta (2) porque usa Serial.print
  xTaskCreate(tareaRevisionMemoria, "MONITOR_RAM", 192, NULL, 2, NULL);
}

void loop() {}
