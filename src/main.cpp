// ============================================
// PRACTICA 4A - EJERCICIO 2
// Dos tareas sincronizadas con semáforo
// ============================================

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

const int ledPin = 2;

void TaskEncender(void * parameter);
void TaskApagar(void * parameter);

SemaphoreHandle_t semaforoLED;

void TaskEncender(void * parameter) {
  for(;;) {
    if(xSemaphoreTake(semaforoLED, portMAX_DELAY) == pdTRUE) {
      Serial.println(">> LED ENCENDIDO");
      digitalWrite(ledPin, HIGH);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
      xSemaphoreGive(semaforoLED);
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
  }
}

void TaskApagar(void * parameter) {
  for(;;) {
    if(xSemaphoreTake(semaforoLED, portMAX_DELAY) == pdTRUE) {
      Serial.println(">> LED APAGADO");
      digitalWrite(ledPin, LOW);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
      xSemaphoreGive(semaforoLED);
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  semaforoLED = xSemaphoreCreateBinary();
  xSemaphoreGive(semaforoLED);

  xTaskCreatePinnedToCore(TaskEncender, "TaskEncender", 10000, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(TaskApagar,   "TaskApagar",   10000, NULL, 1, NULL, 1);
}

void loop() {
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}