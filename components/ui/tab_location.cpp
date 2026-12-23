// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0


#include "uiInternal.hpp"

namespace {
    lv_obj_t* location;
    bool fix = false;

    void showNoData(bool f) {
        if (!f) {
            lv_label_set_text(location, "NO POSITION DATA");
        }
    }

}

namespace ui {
    void buildLocationTab(lv_obj_t* tab) {

        lv_obj_set_flex_flow(tab, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(tab, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_pad_top(tab, 80,0);
        lv_obj_set_style_flex_cross_place(tab, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(tab, LV_FLEX_ALIGN_CENTER, 0);

        lv_obj_t* title = lv_label_create(tab);
        lv_obj_set_align(title, LV_ALIGN_CENTER);
        lv_obj_align(title, LV_ALIGN_CENTER, 0, -60);
        lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
        lv_label_set_text(title, "Location:");

        location = lv_label_create(tab);
        lv_obj_set_align(location, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(location, &lv_font_montserrat_24, 0);

        showNoData(fix);

    }

    void updateLocationTab(gps::gpsData& g) {
        bool thisFix = g.isFix();

        if (fix != thisFix) {
            showNoData(thisFix);
            fix = thisFix;
        }

        if (thisFix) {
            lv_label_set_text(location, g.dispLatLong());
        }
    }
}