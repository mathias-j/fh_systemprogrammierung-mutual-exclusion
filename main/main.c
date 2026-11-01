/**
 * @file main.c
 * @author Mathias Jochum
 * @brief Two tasks increment a shared counter at the same time
 * @date 2024-11-03
 *
 * @copyright Copyright (c) 2024
 */

#include <esp_log.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <inttypes.h>

//! Number of increments each task performs
#define INCREMENTS_PER_TASK 1000000

//! Shared counter. volatile forces a memory access in every loop iteration,
//! otherwise the compiler may merge the loop into a single addition.
static volatile uint32_t value = 0;

static const char *TAG = "main";

/**
 * @brief Task that increments the shared counter INCREMENTS_PER_TASK times
 *
 * @param param Task parameter (not used)
 */
static void increment_task(void *param)
{
    (void)param;

    for (uint32_t i = 0; i < INCREMENTS_PER_TASK; i++)
    {
        value++;
    }

    vTaskDelete(NULL); // Delete the task
}

/**
 * @brief Main application function
 */
void app_main(void)
{
    // Set main task priority to 5 - higher than the worker tasks
    vTaskPrioritySet(NULL, 5);

    // Start the two worker tasks with a lower priority than the main task
    if (xTaskCreate(increment_task, "increment_1", 4096, NULL, 4, NULL) !=
            pdPASS ||
        xTaskCreate(increment_task, "increment_2", 4096, NULL, 4, NULL) !=
            pdPASS)
    {
        ESP_LOGE(TAG, "Error creating tasks");
        return;
    }

    const int64_t start_time_us = esp_timer_get_time();

    // Set main task priority to 3 - lower than the worker tasks. The main task
    // continues as soon as no worker task is ready to run any more.
    vTaskPrioritySet(NULL, 3);

    const int64_t elapsed_ms = (esp_timer_get_time() - start_time_us) / 1000;

    ESP_LOGI(TAG, "Value: %" PRIu32 " (expected %d, used %" PRId64 " ms)",
             value, 2 * INCREMENTS_PER_TASK, elapsed_ms);
}
