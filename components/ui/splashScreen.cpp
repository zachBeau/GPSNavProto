// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include "ui.hpp"

LV_IMAGE_DECLARE(PI_final);

namespace {
    lv_obj_t* next = nullptr;
    lv_timer_t* splashTimer = nullptr;

    bool splashTimerDone = false;

    //splash advance
    void advance() {
        if (splashTimerDone) return;
        splashTimerDone = true;

        if (splashTimer) {
            lv_timer_delete(splashTimer);
            splashTimer = nullptr;
        }
        lv_screen_load_anim(next, LV_SCREEN_LOAD_ANIM_FADE_OUT, 400, 0, true);
    }

    void onSplashTimer(lv_timer_t* t) {
        if (t == splashTimer) {
            splashTimer = nullptr;
        }
        advance();
    }

    void onSplashTap(lv_event_t* event) {
        advance();
    }

}

namespace ui {

    lv_obj_t* createSplashScreen(lv_obj_t* nextScreen) {

        next = nextScreen;
        splashTimerDone = false;

        lv_obj_t* splashScreen = lv_obj_create(nullptr);
        lv_obj_set_style_bg_color(splashScreen, lv_color_hex(0x000000), 0);

        lv_obj_t* logo = lv_image_create(splashScreen);
        lv_image_set_src(logo, &PI_final);
        lv_obj_center(logo);
        lv_obj_set_clickable(logo, true);

        lv_obj_add_event_cb(logo, onSplashTap, LV_EVENT_CLICKED, nullptr);

        splashTimer = lv_timer_create(onSplashTimer, 3000, nullptr);
        lv_timer_set_repeat_count(splashTimer, 1);

        return splashScreen;
    }

}