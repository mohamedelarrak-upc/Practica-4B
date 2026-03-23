# Práctica 4B — Reloj Digital con FreeRTOS y Pulsadores

## Descripción

Esta práctica implementa un **reloj digital funcional** usando **FreeRTOS** en un ESP32-S3. El sistema utiliza múltiples tareas concurrentes para gestionar el tiempo, los pulsadores, la visualización y los LEDs de estado, demostrando el uso avanzado de semáforos tipo **mutex** y colas de eventos.

---

## Características

- Muestra horas, minutos y segundos en el puerto serie en formato `HH:MM:SS`
- Permite ajustar la hora mediante pulsadores físicos
- Tres modos de funcionamiento: Normal, Ajuste de horas, Ajuste de minutos
- LED que parpadea cada segundo
- LED que indica cuando se está en modo de ajuste
- Sistema anti-rebote para los pulsadores

---

## Tareas RTOS implementadas

| Tarea | Prioridad | Función |
|---|---|---|
| `TareaReloj` | 1 | Incrementa el tiempo cada segundo exacto con `vTaskDelayUntil` |
| `TareaLecturaBotones` | 2 | Procesa eventos de pulsadores desde la cola |
| `TareaActualizacionDisplay` | 1 | Muestra la hora por puerto serie cuando hay cambios |
| `TareaControlLEDs` | 1 | Controla los LEDs según el estado del reloj |

---

## Hardware necesario

| Componente | Cantidad |
|---|---|
| ESP32-S3 | 1 |
| LED (parpadeo segundos) | 1 |
| LED (indicador modo) | 1 |
| Resistencias 220Ω | 2 |
| Pulsadores | 2 |
| Cables | varios |
| Protoboard | 1 |

## Conexiones

| ESP32-S3 | Componente |
|---|---|
| GPIO 2 | LED segundos (con resistencia 220Ω) |
| GPIO 4 | LED modo (con resistencia 220Ω) |
| GPIO 16 | Pulsador MODO → GND |
| GPIO 17 | Pulsador INCREMENTO → GND |

---

## Uso de los pulsadores

| Botón | Acción |
|---|---|
| `BTN_MODO` (GPIO 16) | Cambia entre Normal → Ajuste Horas → Ajuste Minutos |
| `BTN_INCREMENTO` (GPIO 17) | Suma 1 al valor en modo ajuste |

---

## Salida esperada por el puerto serie

```
=== Reloj Digital RTOS iniciado ===
00:00:00 [Modo Normal]
00:00:01 [Modo Normal]
00:00:02 [Modo Normal]
...
Cambio de modo: 1
00:00:05 [Ajuste Horas]
Horas ajustadas a: 1
01:00:05 [Ajuste Horas]
```

---

## Configuración PlatformIO

```ini
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
monitor_speed = 115200
```

---

## Conceptos aprendidos

- Uso de **mutex** (`xSemaphoreCreateMutex`) para proteger variables compartidas
- **Colas** (`xQueueCreate`) para comunicar interrupciones con tareas
- Interrupciones con `attachInterruptArg()` e `IRAM_ATTR`
- Temporización precisa con `vTaskDelayUntil()`
- Prioridades de tareas en FreeRTOS
- Sistema anti-rebote por software

---

## Referencias

- [FreeRTOS Official Docs](https://www.freertos.org/)
- [ESP32 FreeRTOS GitHub](https://github.com/uagaviria/ESP32_FreeRtos)