// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "esp_err.h"
#include "esp_lvgl_port.h"

namespace board {
    esp_err_t initBoard(); // panel, backlight, i2c, gt911, lvgl_port
    lv_display_t* display();
    esp_err_t setBackLight(bool);

    //i2c bus getter
    i2c_master_bus_handle_t i2cBus();

}