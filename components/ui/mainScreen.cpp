// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include "ui.hpp"
#include "uiInternal.hpp"
#include "gpsData.hpp"
#include "gps.hpp"

namespace {
    lv_obj_t* mainScreen = nullptr;

    gps::gpsData gpsUI;
    lv_timer_t* gpsUpdateTimer;

    bool fix = false;

    void applyStyle(bool f) {
        if (f) {
            lv_obj_set_style_bg_color(mainScreen, lv_palette_main(LV_PALETTE_BLUE_GREY), 0);
            lv_obj_set_style_bg_opa(mainScreen, LV_OPA_50, 0);
        } else {
            lv_obj_set_style_bg_color(mainScreen, lv_palette_main(LV_PALETTE_RED), 0);
            lv_obj_set_style_bg_opa(mainScreen, LV_OPA_COVER, 0);
        }
    }

    void dataUpdate(lv_timer_t* t) {
        gpsUI = gps::gpsLatest();
        bool thisFix = gpsUI.isFix();
        if (fix != thisFix) {
            applyStyle(thisFix);
            fix = thisFix;
        }
        ui::updateGpsTab(gpsUI);
        ui::updateLocationTab(gpsUI);
    }

}

namespace ui {
    lv_obj_t* createMainScreen() {
        mainScreen = lv_tabview_create(nullptr);
        lv_obj_set_size(mainScreen, lv_pct(100), lv_pct(100));

        applyStyle(fix);

        lv_obj_t* gpsDataTab = lv_tabview_add_tab(mainScreen, " GPS\nDATA");
        lv_obj_t* loco = lv_tabview_add_tab(mainScreen, "Location");
        lv_obj_t* comp = lv_tabview_add_tab(mainScreen, "Compass");
        lv_obj_t* tab_4 = lv_tabview_add_tab(mainScreen, "test4");

        buildGpsTab(gpsDataTab);
        buildLocationTab(loco);
        buildCompassTab(comp);

        lv_tabview_set_active(mainScreen, 2, false);  //set which tab is default

        gpsUpdateTimer = lv_timer_create(dataUpdate, 1500, nullptr);
        lv_timer_set_repeat_count(gpsUpdateTimer, -1);

        return mainScreen;
    }
}