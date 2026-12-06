/*
 * Prueba 1: Uso de pcName y pvParameters en xTaskCreate()
 * Objetivo: Reutilizar una misma funcion para dos LEDs pasando un tiempo distinto.
 */
#include <Arduino_FreeRTOS.h>

#define LED_ROJO 6
#define LED_AZUL 8

// Valores que enviaremos por pvParameters
int tiempoRojo = 300;
int tiempoAzul = 800;

void tareaParpadeo(void *pvParameters) {
  // Recuperamos el entero enviado desde xTaskCreate
  int delayMs = *((int *)pvParameters);
  
  // Identificamos que pin usar segun el nombre asignado en pcName
  char *nombre = pcTaskGetName(NULL);
  uint8_t pin = (nombre[0] == 'R') ? LED_ROJO : LED_AZUL;
  
  pinMode(pin, OUTPUT);

  for (;;) {
    digitalWrite(pin, !digitalRead(pin));
    Serial.print(F("Ejecutando: "));
    Serial.println(nombre);
    vTaskDelay(pdMS_TO_TICKS(delayMs));
  }
}

void setup() {
  Serial.begin(9600);

  // Ambas tareas usan la misma funcion, pero cambian pcName y pvParameters
  xTaskCreate(tareaParpadeo, "ROJO_300ms", 128, (void *)&tiempoRojo, 1, NULL);
  xTaskCreate(tareaParpadeo, "AZUL_800ms", 128, (void *)&tiempoAzul, 1, NULL);
}

void loop() {}
