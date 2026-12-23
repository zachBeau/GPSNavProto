// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include <cstdlib>
#include <cstring>
#include "driver/uart.h"
#include "soc/gpio_num.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "gpsData.hpp"
#include "gps.hpp"


constexpr const char* TAG1 = "GPS_Setup";
constexpr const char* TAG2 = "GPS";


namespace {
    constexpr uart_port_t gpsPort = UART_NUM_1;
    constexpr gpio_num_t gpsRx = GPIO_NUM_18;
    constexpr int gpsBaud = 38400;
    constexpr int rxBufLen = 2048;

    gps::gpsData gpsInput;
    SemaphoreHandle_t gpsMutex = nullptr;

    bool assignFields(char* line, char* fields[]) {
        if (!strchr(line, '*')) {
            ESP_LOGI(TAG2, "No *, bad line return false");
            return false;
        }

        int count = 0;
        char* p = line;

        while (count < 11) {
            fields[count++] = p ;
            p = strchr(p, ',');
            if (!p) {
                break;
            }
            *p = '\0';
            ++p;
        }
        if (count != 11) return false;

        return true;
    }

    void gpsUpdate(gps::gpsData& gps, char* fields[]) {
        gps.setFix(*fields[2]);
        if (!gps.isFix()) return;

        gps.setUtc(strtod(fields[1], nullptr));
        gps.setLatDir(*fields[4]);
        gps.convertNmeaLatitude(strtod(fields[3], nullptr));
        gps.setLongDir(*fields[6]);
        gps.convertNmeaLongitude(strtod(fields[5], nullptr));
        gps.setSpeed(strtod(fields[7], nullptr));
        gps.setCourse(strtod(fields[8], nullptr));
        gps.setDate(strtod(fields[9], nullptr));
        gps.setLatLong();

        ESP_LOGI(TAG2, "%s", gps.dispLatLong());
        ESP_LOGI(TAG2, "STACK LEFT: %u", uxTaskGetStackHighWaterMark(nullptr));
    }

    void parseTask(void* arg) {
        ESP_LOGI(TAG2, "Listening on GPIO%d at %d baud", gpsRx, gpsBaud);

        char buff[256];
        const int SIZE = 83;
        char rmc[SIZE] = {};
        char* fields[15] = {};
        bool rmcCapture = false;
        int rmcLen = 0;
        while (true) {
            int n = uart_read_bytes(gpsPort, buff,sizeof(buff),pdMS_TO_TICKS(1000));
            for (int i = 0; i < n; ++i) {
                if ((i + 7) < n && strncmp(&buff[i], "$GNRMC", 6) == 0) {
                    rmcCapture = true;
                    rmcLen = 0;
                }
                if (rmcCapture) {
                    if (buff[i] == '\r' || buff[i] == '\n' || rmcLen == SIZE - 1) {
                        rmcCapture = false;
                        rmc[rmcLen] = '\0';
                        if (assignFields(rmc, fields)) {
                            xSemaphoreTake(gpsMutex, portMAX_DELAY);
                            gpsUpdate(gpsInput, fields);
                            xSemaphoreGive(gpsMutex);
                        }
                    } else {
                        rmc[rmcLen] = buff[i];
                        rmcLen++;
                    }
                }
            }
        }
    }

}

namespace gps {

    esp_err_t init() {
        ESP_LOGI(TAG1, "Creating GPS mutex");

        gpsMutex = xSemaphoreCreateMutex();
        ESP_RETURN_ON_FALSE(gpsMutex != nullptr, ESP_ERR_NO_MEM, TAG1, "GPS mutex creation failed");

        ESP_LOGI(TAG1, "GPS UART Initialization.....");

        ESP_RETURN_ON_ERROR(
            uart_driver_install(gpsPort, rxBufLen, 0, 0, nullptr, 0),
            TAG1, "UART INSTALL FAILURE"
        );

        uart_config_t uConfig = {};
        uConfig.baud_rate = gpsBaud;
        uConfig.data_bits = UART_DATA_8_BITS;
        uConfig.parity = UART_PARITY_DISABLE;
        uConfig.stop_bits = UART_STOP_BITS_1;
        uConfig.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
        uConfig.source_clk = UART_SCLK_DEFAULT;

        ESP_RETURN_ON_ERROR(uart_param_config(gpsPort, &uConfig),TAG1, "UART CONFIG FAILURE");

        ESP_RETURN_ON_ERROR(
            uart_set_pin(gpsPort, UART_PIN_NO_CHANGE, gpsRx, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE),
            TAG1, "UART PIN SET FAILURE"
        );

        ESP_LOGI(TAG1, "UART initialized");

        return ESP_OK;
    }

    esp_err_t gpsStart() {

        TaskHandle_t gpsHandle = nullptr;

        BaseType_t ok = xTaskCreate(parseTask, "gps", 4096, nullptr, 5, &gpsHandle);

        ESP_RETURN_ON_FALSE(ok == pdPASS, ESP_ERR_NO_MEM, TAG1, "GPS TASK CREATE FAILURE");

        return ESP_OK;
    }

    gpsData gpsLatest() {
        gpsData temp;

        if (gpsMutex && xSemaphoreTake(gpsMutex, portMAX_DELAY) == pdTRUE) {
            temp = gpsInput;
            xSemaphoreGive(gpsMutex);
        }
        return temp;
    }

}