// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include <cmath>
#include "uiInternal.hpp"
#include "nav.hpp"

namespace {
    lv_obj_t* tabView;
    lv_obj_t* latDegree;
    lv_obj_t* latMin;
    lv_obj_t* lonDegree;
    lv_obj_t* lonMin;

    //read a text area as a number. Return false if it's empty or has junk.
    bool readTextArea(lv_obj_t* ta, double& coordinate) {
        const char* text = lv_textarea_get_text(ta);
        char* end = nullptr;
        coordinate = strtod(text, &end);
        return end != text && *end == '\0';
    }

    void onTargetButtonClick(lv_event_t* e) {
        auto* target = static_cast<nav::Navigation*>(lv_event_get_user_data(e));
        double latD, latM, lonD, lonM;

        /*
        if (!readTextArea(latDegree, latD) || !readTextArea(latMin, latM) ||
            !readTextArea(lonDegree, lonD) || !readTextArea(lonMin, lonM)) {
            target->isTargetSet(false);
            return;
        }*/

        if (!readTextArea(latDegree, latD) || !readTextArea(lonDegree, lonD)) {
            target->isTargetSet(false);
            return;
        }
        readTextArea(latMin, latM);
        readTextArea(lonMin, lonM);

        double targLat;
        double targLon;

        bool isLatNeg = latD < 0;
        bool isLonNeg = lonD < 0;

        targLat = fabs(latD) + fabs(latM) / 60.0;
        target->setTargetLat(isLatNeg ? (-1 * targLat) : targLat);

        targLon = fabs(lonD) + fabs(lonM) / 60.0;
        target->setTargetLong(isLonNeg ? (-1* targLon) : targLon);

        target->isTargetSet(true);

        lv_tabview_set_active(tabView, 2, false);
    }

}

namespace ui {
    void buildSetTargetTab(lv_obj_t* tab, lv_obj_t* fromMain, nav::Navigation& target) {

        tabView = fromMain;

        lv_obj_t* latDLabel = lv_label_create(tab);
        lv_obj_set_align(latDLabel, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(latDLabel, &lv_font_montserrat_20, 0);
        lv_label_set_text(latDLabel, "Latitude degree: ");

        latDegree = lv_textarea_create(tab);
        lv_obj_set_align(latDegree, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(latDegree, -12);
        lv_obj_set_x(latDegree, 200);
        lv_obj_set_width(latDegree, lv_pct(30));
        lv_textarea_set_one_line(latDegree, true);
        lv_textarea_set_placeholder_text(latDegree, "Enter latitude degree......");

        lv_obj_t* latMLabel = lv_label_create(tab);
        lv_obj_set_align(latMLabel, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(latMLabel, 50);
        lv_obj_set_x(latMLabel, 0);
        lv_obj_set_style_text_font(latMLabel, &lv_font_montserrat_20, 0);
        lv_label_set_text(latMLabel, "Latitude min: ");

        latMin = lv_textarea_create(tab);
        lv_obj_set_align(latMin, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(latMin, 40);
        lv_obj_set_x(latMin, 200);
        lv_obj_set_width(latMin, lv_pct(30));
        lv_textarea_set_one_line(latMin, true);
        lv_textarea_set_placeholder_text(latMin, "Enter latitude min......");

        lv_obj_t* lonDLabel = lv_label_create(tab);
        lv_obj_set_align(lonDLabel, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lonDLabel, 100);
        lv_obj_set_x(lonDLabel, 0);
        lv_obj_set_style_text_font(lonDLabel, &lv_font_montserrat_20, 0);
        lv_label_set_text(lonDLabel, "Longitude degree: ");

        lonDegree = lv_textarea_create(tab);
        lv_obj_set_align(lonDegree, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lonDegree, 92);
        lv_obj_set_x(lonDegree, 200);
        lv_obj_set_width(lonDegree, lv_pct(30));
        lv_textarea_set_one_line(lonDegree, true);
        lv_textarea_set_placeholder_text(lonDegree, "Enter longitude degree......");

        lv_obj_t* lonMLabel = lv_label_create(tab);
        lv_obj_set_align(lonMLabel, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lonMLabel, 150);
        lv_obj_set_x(lonMLabel, 0);
        lv_obj_set_style_text_font(lonMLabel, &lv_font_montserrat_20, 0);
        lv_label_set_text(lonMLabel, "Longitude min: ");

        lonMin = lv_textarea_create(tab);
        lv_obj_set_align(lonMin, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lonMin, 144);
        lv_obj_set_x(lonMin, 200);
        lv_obj_set_width(lonMin, lv_pct(30));
        lv_textarea_set_one_line(lonMin, true);
        lv_textarea_set_placeholder_text(lonMin, "Enter longitude min......");

        lv_obj_t* note = lv_label_create(tab);
        lv_obj_set_align(note, LV_ALIGN_TOP_RIGHT);
        //lv_obj_set_y(note, 200);
        lv_obj_set_x(note, 0);
        lv_obj_set_style_text_font(note, &lv_font_montserrat_20, 0);
        lv_label_set_text(note, "Note: For directions 'S' and 'W'\nenter the degree coordinate as\nnegative");

        lv_obj_t* calcBut = lv_button_create(tab);
        lv_obj_set_y(calcBut, 250);
        lv_obj_set_x(calcBut, 75);
        lv_obj_set_size(calcBut, 200, 65);
        lv_obj_t* calcLab = lv_label_create(calcBut);
        lv_obj_set_align(calcLab, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(calcLab, &lv_font_montserrat_20, 0);
        lv_label_set_text(calcLab, "Calculate Target");

        keyboard(tab, latDegree);
        keyboard(tab, latMin);
        keyboard(tab, lonDegree);
        keyboard(tab, lonMin);

        lv_obj_add_event_cb(calcBut, onTargetButtonClick, LV_EVENT_CLICKED, &target);
    }

}