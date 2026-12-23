// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include <stdio.h>
#include "board.hpp"
#include "ui.hpp"
//#include "screens.hpp"
#include "gps.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

extern "C" void app_main(void) {
    ESP_ERROR_CHECK(board::initBoard());

    ESP_ERROR_CHECK(gps::init());
    ESP_ERROR_CHECK(gps::gpsStart());

    if (lvgl_port_lock(0)) {
        lv_obj_t* mainScreen = ui::createMainScreen();
        lv_obj_t* startUpScreen = ui::createSplashScreen(mainScreen);

        lv_screen_load(startUpScreen);
        lv_refr_now(board::display());
        ESP_ERROR_CHECK(board::setBackLight(true)); //turn on backlight after first draw to avoid startup lines
        lvgl_port_unlock();
    }

}
