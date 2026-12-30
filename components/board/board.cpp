// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0


#include "board.hpp"
#include "driver/gpio.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_io_i2c.h"
#include "esp_lvgl_port.h"
#include "esp_lcd_touch_gt911.h"
#include "driver/i2c_master.h"
#include "lvgl.h"
#include "esp_lvgl_port_touch.h"
#include "esp_log.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char*TAG = "BOARD:";

namespace {
    //display pins
    constexpr gpio_num_t de = GPIO_NUM_40;
    constexpr gpio_num_t vsync = GPIO_NUM_41;
    constexpr gpio_num_t hsync = GPIO_NUM_39;
    constexpr gpio_num_t pclk = GPIO_NUM_42;

    constexpr gpio_num_t lcdColorPins[16] = {
        GPIO_NUM_8, GPIO_NUM_3, GPIO_NUM_46, GPIO_NUM_9, GPIO_NUM_1, // B0-B4
        GPIO_NUM_5, GPIO_NUM_6, GPIO_NUM_7, GPIO_NUM_15, GPIO_NUM_16, GPIO_NUM_4, //G0-G5
        GPIO_NUM_45, GPIO_NUM_48, GPIO_NUM_47, GPIO_NUM_21, GPIO_NUM_14 //R0-R4
    };

    constexpr gpio_num_t bLight = GPIO_NUM_2;
    //RESET not connected

    //Touch pins
    constexpr gpio_num_t tSDA = GPIO_NUM_19;
    constexpr gpio_num_t tSCL = GPIO_NUM_20;
    constexpr gpio_num_t tRESET = GPIO_NUM_38;

    //Resolution
    constexpr uint16_t hRes = 800; //possibly change to int if needed
    constexpr uint16_t vRes = 480; //possibly change to int if needed
    constexpr uint32_t lcdPCLK_hz = 16 * 1000 * 1000; // 16Mhz

    i2c_master_bus_handle_t masterBus = nullptr;
    esp_lcd_panel_handle_t lcdPanel = nullptr;
    esp_lcd_touch_handle_t touchPanel = nullptr;
    lv_display_t* lvDisplay = nullptr;

    esp_err_t initBacklight() {
        gpio_config_t backLight = {};
        backLight.pin_bit_mask = 1ULL << bLight;
        backLight.mode = GPIO_MODE_OUTPUT;

        ESP_RETURN_ON_ERROR(gpio_config(&backLight), TAG, "Setup failed");
        ESP_RETURN_ON_ERROR(gpio_set_level(bLight, 0), TAG, "Setup failed");

        return ESP_OK;
    }

    esp_err_t initI2c() {
        //configure i2c master
        i2c_master_bus_config_t bus = {};
        bus.i2c_port = I2C_NUM_0;
        bus.sda_io_num = tSDA;
        bus.scl_io_num = tSCL;
        bus.clk_source = I2C_CLK_SRC_DEFAULT;
        bus.glitch_ignore_cnt = 7;
        bus.intr_priority = 0;
        bus.flags.enable_internal_pullup = true;

        ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus, &masterBus), TAG, "Setup failed");
        return ESP_OK;
    }

    esp_err_t resetGt911() {
        gpio_config_t addCfg = {};
        addCfg.pin_bit_mask = 1ULL << tRESET;
        addCfg.mode = GPIO_MODE_OUTPUT;
        ESP_RETURN_ON_ERROR(gpio_config(&addCfg), TAG, "Setup failed");

        //reset pin
        ESP_RETURN_ON_ERROR(gpio_set_level(tRESET, 0), TAG, "Setup failed");
        vTaskDelay(pdMS_TO_TICKS(10));
        ESP_RETURN_ON_ERROR(gpio_set_level(tRESET, 1), TAG, "Setup failed");
        //time to reboot;
        vTaskDelay(pdMS_TO_TICKS(100));
        //address stable now.
        return ESP_OK;
    }

    esp_err_t initPanel() {
        esp_lcd_rgb_panel_config_t panelCfg = {};
        panelCfg.clk_src = LCD_CLK_SRC_DEFAULT;
        panelCfg.data_width = 16; // 16 color data lines
        panelCfg.num_fbs = 2;
        panelCfg.bounce_buffer_size_px = hRes * 10;
        panelCfg.dma_burst_size = 64;
        panelCfg.hsync_gpio_num = hsync;
        panelCfg.vsync_gpio_num = vsync;
        panelCfg.de_gpio_num = de;
        panelCfg.pclk_gpio_num = pclk;
        panelCfg.disp_gpio_num = GPIO_NUM_NC;
        for (uint8_t i = 0; i < 16; i++) {
            panelCfg.data_gpio_nums[i] = lcdColorPins[i];
        }
        panelCfg.timings.pclk_hz = lcdPCLK_hz;
        panelCfg.timings.h_res = hRes;
        panelCfg.timings.v_res = vRes;
        panelCfg.timings.hsync_front_porch = 8;
        panelCfg.timings.hsync_pulse_width = 4;
        panelCfg.timings.hsync_back_porch = 8;
        panelCfg.timings.vsync_front_porch = 8;
        panelCfg.timings.vsync_pulse_width = 4;
        panelCfg.timings.vsync_back_porch = 8;
        panelCfg.timings.flags.pclk_active_neg = true;
        panelCfg.flags.fb_in_psram = true;

        ESP_RETURN_ON_ERROR(esp_lcd_new_rgb_panel(&panelCfg, &lcdPanel), TAG, "Setup failed");
        ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(lcdPanel), TAG, "Setup failed");
        ESP_RETURN_ON_ERROR(esp_lcd_panel_init(lcdPanel), TAG, "Setup failed");

        return ESP_OK;
    }

    esp_err_t initTouch() {
        const uint16_t addrs[] = {
            ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS,         // 0x5D
            ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS_BACKUP   // 0x14
        };

        for (uint16_t addr : addrs) {
            esp_lcd_panel_io_i2c_config_t io_cfg = {};
            io_cfg.dev_addr = addr;
            io_cfg.control_phase_bytes = 1;
            io_cfg.dc_bit_offset = 0;
            io_cfg.lcd_cmd_bits = 16;
            io_cfg.flags.disable_control_phase = 1;
            io_cfg.scl_speed_hz = 400000;

            esp_lcd_panel_io_handle_t tp_io = nullptr;
            ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_i2c(masterBus, &io_cfg, &tp_io), TAG,
                "Setup of device i2c failed");

            esp_lcd_touch_config_t tp_cfg = {};
            tp_cfg.x_max = hRes;
            tp_cfg.y_max = vRes;
            tp_cfg.rst_gpio_num = GPIO_NUM_NC;
            tp_cfg.int_gpio_num = GPIO_NUM_NC;
            tp_cfg.flags.mirror_x = 0;
            tp_cfg.flags.mirror_y = 0;
            tp_cfg.flags.swap_xy = 0;

            static esp_lcd_touch_io_gt911_config_t gt911_cfg = {};
            gt911_cfg.dev_addr = addr;
            tp_cfg.driver_data = &gt911_cfg;

            if (esp_lcd_touch_new_i2c_gt911(tp_io, &tp_cfg, &touchPanel) == ESP_OK) {
                ESP_LOGI(TAG, "GT911 ready at 0x%02X", addr);
                return ESP_OK;
            } else {
                ESP_LOGW(TAG, "GT911 init failed at 0x%02X", addr);
                esp_lcd_panel_io_del(tp_io);   // free this device before trying the next address

            }
        }
        return ESP_ERR_NOT_FOUND;
    }

    esp_err_t initPort() {
        lvgl_port_cfg_t portCfg = ESP_LVGL_PORT_INIT_CONFIG();
        ESP_RETURN_ON_ERROR(lvgl_port_init(&portCfg), TAG, "Port Initialization failed");

        lvgl_port_display_cfg_t displayCfg = {};
        displayCfg.panel_handle = lcdPanel;
        displayCfg.buffer_size = hRes * 20;
        displayCfg.double_buffer = true;
        displayCfg.hres = hRes;
        displayCfg.vres = vRes;
        displayCfg.monochrome = false;
        displayCfg.color_format = LV_COLOR_FORMAT_RGB565;
        displayCfg.flags.buff_spiram = false;
        displayCfg.flags.buff_dma = true;
        displayCfg.flags.direct_mode = true;

        lvgl_port_display_rgb_cfg_t rgbCfg = {};
        rgbCfg.flags.bb_mode = true;
        rgbCfg.flags.avoid_tearing = true;


        lvDisplay = lvgl_port_add_disp_rgb(&displayCfg, &rgbCfg);
        ESP_RETURN_ON_FALSE(lvDisplay, ESP_FAIL, TAG, "lvgl_port_add_disp_rgb failed");

        lvgl_port_touch_cfg_t touchCfg = {};
        touchCfg.disp = lvDisplay;
        touchCfg.handle = touchPanel;
        touchCfg.scale.x = 800.0f / 480.0f;
        touchCfg.scale.y = 480.0f / 272.0f;

        ESP_RETURN_ON_FALSE(lvgl_port_add_touch(&touchCfg), ESP_FAIL, TAG, "lvgl_port_add_touch failed");

        return ESP_OK;
    }
}

namespace board {
    esp_err_t initBoard() {
        //if theres already a board initialized, return invalid
        if (lvDisplay) {
            return ESP_ERR_INVALID_STATE;
        }
        //1. peripherial drivers
        ESP_LOGI(TAG, "Layer 1, peripheral Drivers");
        //backlight
        ESP_LOGI(TAG, "Backlight initialization");
        ESP_RETURN_ON_ERROR(initBacklight(), TAG, "Backlight initialization failed");
        //back light is on
        ESP_LOGI(TAG, "Backlight complete");

        ESP_LOGI(TAG, "I2C Configuation");
        ESP_RETURN_ON_ERROR(initI2c(), TAG, "I2C Configuation failed");
        ESP_LOGI(TAG, "Master bus initialized");

        //reset gt911 to get correct address
        ESP_LOGI(TAG, "gt911 reset for stable address");
        ESP_RETURN_ON_ERROR(resetGt911(), TAG, "gt911 reset failed");
        ESP_LOGI(TAG, "Reset complete");

        ESP_LOGI(TAG, "Layer 1 complete");

        //2. ESP-IDF LCD Layer
        ESP_LOGI(TAG, "Layer 2 ESP-IDF LCD Layer");
        ESP_RETURN_ON_ERROR(initPanel(), TAG, "Panel initialization failed");

        //3. Touch Driver
        ESP_LOGI(TAG, "Touch configuration");
        ESP_RETURN_ON_ERROR(initTouch(), TAG, "Touch initialization failed");
        ESP_LOGI(TAG, "Touch configuration complete");

        //4. lvgl port
        ESP_LOGI(TAG, "Begining configuration of lvgl library");
        ESP_RETURN_ON_ERROR(initPort(), TAG, "Board initialization failed");
        ESP_LOGI(TAG, "Board Complete");

        return ESP_OK;
    }

    lv_display_t *display() {
        return lvDisplay;
    }

    esp_err_t setBackLight(bool on) {
        ESP_RETURN_ON_FALSE(lvDisplay, ESP_ERR_INVALID_STATE, TAG, "lvgl set backlight failed, board not initialized");
        gpio_set_level(bLight, on ? 1 : 0);
        return ESP_OK;
    }

    //master bus getter
    i2c_master_bus_handle_t i2cBus() {
        return masterBus;
    }

}