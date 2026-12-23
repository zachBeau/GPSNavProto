//
// Created by zachb on 12/18/2026.
//

#pragma once

#include "esp_err.h"
#include "esp_lvgl_port.h"

namespace board {
    esp_err_t initBoard(); // panel, backlight, i2c, gt911, lvgl_port
    lv_display_t* display();
    esp_err_t setBackLight(bool);
}