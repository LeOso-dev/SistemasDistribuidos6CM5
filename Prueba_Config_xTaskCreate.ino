#include <Arduino_FreeRTOS.h>

#define RED    6
#define YELLOW 7
#define BLUE   8

// Estructura para enviar múltiples parámetros mediante pvParameters
typedef struct {
  uint8_t pinLed;
  uint16_t periodoMs;
  const char* etiqueta;
} ConfigLed_t;

// Instancias globales (persisten durante toda la ejecución del RTOS)
ConfigLed_t configRojo = { RED,    250, "LED_ROJO" };
ConfigLed_t configAzul = { BLUE,   600, "LED_AZUL" };

// Solo guardamos los handles de las tareas que necesitamos administrar o inspeccionar
TaskHandle_t rojo_Handle     = NULL;
TaskHandle_t azul_Handle     = NULL;
TaskHandle_t amarillo_Handle = NULL;
// Nota: La tarea Monitor NO guardará su handle (se pasará NULL)

// Tarea genérica: usa los datos recibidos por pvParameters para controlar distintos LEDs
void tareaLedConfigurable(void *pvParameters) {
  // Casteo del puntero genérico (void*) a nuestra estructura
  ConfigLed_t *cfg = (ConfigLed_t *) pvParameters;
  pinMode(cfg->pinLed, OUTPUT);

  for (;;) {
    digitalWrite(cfg->pinLed, !digitalRead(cfg->pinLed));
    vTaskDelay(pdMS_TO_TICKS(cfg->periodoMs));
  }
}

// Tarea independiente sin parámetros externos (recibe NULL)
void tareaAmarilloFijo(void *pvParameters) {
  (void) pvParameters; // Evita advertencia del compilador por parámetro sin usar
  pinMode(YELLOW, OUTPUT);

  for (;;) {
    digitalWrite(YELLOW, !digitalRead(YELLOW));
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// Tarea Monitor: requiere mayor pila por el uso de Serial y consulta estados/memoria
void tareaMonitor(void *pvParameters) {
  (void) pvParameters;
  uint8_t ciclos = 0;

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(2000));
    ciclos++;

    Serial.println(F("--- Reporte del Sistema ---"));
    
    // 1. Inspección usando pcTaskGetName() y uxTaskPriorityGet() mediante los Handles
    Serial.print(F("Tarea: "));
    Serial.print(pcTaskGetName(rojo_Handle));
    Serial.print(F(" | Prio: "));
    Serial.print(uxTaskPriorityGet(rojo_Handle));
    Serial.print(F(" | Stack libre (bytes): "));
    Serial.println(uxTaskGetStackHighWaterMark(rojo_Handle));

    Serial.print(F("Tarea: "));
    Serial.print(pcTaskGetName(azul_Handle));
    Serial.print(F(" | Prio: "));
    Serial.print(uxTaskPriorityGet(azul_Handle));
    Serial.print(F(" | Stack libre (bytes): "));
    Serial.println(uxTaskGetStackHighWaterMark(azul_Handle));

    Serial.print(F("Tarea: "));
    Serial.print(pcTaskGetName(amarillo_Handle));
    Serial.print(F(" | Prio: "));
    Serial.print(uxTaskPriorityGet(amarillo_Handle));
    Serial.print(F(" | Stack libre (bytes): "));
    Serial.println(uxTaskGetStackHighWaterMark(amarillo_Handle));

    // Inspección de la propia tarea Monitor (usando NULL porque no guardamos su handle)
    Serial.print(F("Tarea: "));
    Serial.print(pcTaskGetName(NULL));
    Serial.print(F(" | Prio: "));
    Serial.print(uxTaskPriorityGet(NULL));
    Serial.print(F(" | Stack libre (bytes): "));
    Serial.println(uxTaskGetStackHighWaterMark(NULL));

    // 2. Demostración de utilidad del pxCreatedTask (Handle): suspender/reanudar el LED Azul
    if (ciclos == 3) {
      Serial.println(F(">> Suspendiendo tarea AZUL usando su Handle..."));
      vTaskSuspend(azul_Handle);
    } else if (ciclos == 5) {
      Serial.println(F(">> Reanudando tarea AZUL usando su Handle..."));
      vTaskResume(azul_Handle);
      ciclos = 0;
    }
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial) { ; }

  // CASO 1: Tarea con parámetros (struct), pila ajustada (96 bytes), prioridad 1 y Handle guardado
  xTaskCreate(
    tareaLedConfigurable,
    "T_ROJO_250MS",       // pcName
    96,                   // usStackDepth (mínimo seguro al no usar Serial)
    (void *)&configRojo,  // pvParameters (puntero a configuración roja)
    1,                    // uxPriority
    &rojo_Handle          // pxCreatedTask
  );

  // CASO 2: Misma función de tarea, pero con distintos pvParameters, mayor pila y prioridad 2
  xTaskCreate(
    tareaLedConfigurable,
    "T_AZUL_600MS",       // pcName distinto para diferenciar la instancia
    128,                  // usStackDepth mayor (para comparar stack libre en el monitor)
    (void *)&configAzul,  // pvParameters (puntero a configuración azul)
    2,                    // uxPriority superior
    &azul_Handle          // pxCreatedTask
  );

  // CASO 3: Tarea sin parámetros (NULL), pila estándar (110 bytes), prioridad 1 y Handle guardado
  xTaskCreate(
    tareaAmarilloFijo,
    "T_AMARILLO",         // pcName
    110,                  // usStackDepth
    NULL,                 // pvParameters (no recibe datos externos)
    1,                    // uxPriority
    &amarillo_Handle      // pxCreatedTask
  );

  // CASO 4: Tarea Monitor con pila grande (220 bytes), prioridad máxima (3) y SIN guardar Handle (NULL)
  xTaskCreate(
    tareaMonitor,
    "T_MONITOR",          // pcName
    220,                  // usStackDepth alta (requerida por el uso de Serial.print)
    NULL,                 // pvParameters
    3,                    // uxPriority (la más alta para reportar puntualmente)
    NULL                  // pxCreatedTask (no se requiere controlar desde fuera)
  );
}

void loop() {
  // Tarea Idle (prioridad 0)
}