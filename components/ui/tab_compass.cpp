// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include "uiInternal.hpp"

namespace {
    lv_obj_t* scale;
    lv_obj_t* label;

    const char* customLabels[] =
    {
        "N", "30", "60", "E", "120", "150", "S", "210", "240", "W", "300", "330", NULL
    };

    const char* headingToCardinal(int32_t heading) {
        //normalize heading to range [0-360]
        while (heading < 0) {
            heading += 360;
        }
        while (heading >= 360) {
            heading -= 360;
        }
        if (heading < 23) return "N";
        else if (heading < 68) return "NE";
        else if (heading < 113) return "E";
        else if (heading < 158) return "SE";
        else if (heading < 203) return "S";
        else if (heading < 248) return "WW";
        else if (heading < 293) return "W";
        else if (heading < 338) return "NW";
        return "N";
    }

    void setHeadingValue(void* obj, int32_t v) {
        LV_UNUSED(obj);
        lv_scale_set_rotation(scale, 270 - v);
        lv_label_set_text_fmt(label, "%d\xC2\xB0\n%s", (int)v, headingToCardinal(v));
    }

    void drawEventCb(lv_event_t* e) {
        lv_draw_task_t* drawTask = lv_event_get_draw_task(e);
        lv_draw_dsc_base_t* baseDsc = (lv_draw_dsc_base_t *)lv_draw_task_get_draw_dsc(drawTask);
        lv_draw_label_dsc_t* labelDrawDsc = lv_draw_task_get_label_dsc(drawTask);
        lv_draw_line_dsc_t* lineDrawDsc = lv_draw_task_get_line_dsc(drawTask);
        if(baseDsc->part == LV_PART_INDICATOR) {
            if(labelDrawDsc) {
                if(baseDsc->id1 == 0) {
                    labelDrawDsc->color = lv_palette_main(LV_PALETTE_RED);
                }
            }
            if(lineDrawDsc) {
                if(baseDsc->id1 == 60) {
                    lineDrawDsc->color = lv_palette_main(LV_PALETTE_RED);
                }
            }
        }
    }
}

namespace ui {
    void buildCompassTab(lv_obj_t* tab) {
        scale = lv_scale_create(tab);
        lv_obj_set_size(scale, 400, 400);
        lv_scale_set_mode(scale, LV_SCALE_MODE_ROUND_INNER);
        lv_obj_set_align(scale, LV_ALIGN_CENTER);
        lv_scale_set_total_tick_count(scale, 61);
        lv_scale_set_major_tick_every(scale, 5);
        lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
        lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
        lv_obj_set_style_line_width(scale, 3, LV_PART_INDICATOR);
        lv_scale_set_range(scale, 0, 360);

        lv_scale_set_text_src(scale, customLabels);
        lv_scale_set_angle_range(scale, 360);
        lv_scale_set_rotation(scale, 270);
        lv_obj_add_event_cb(scale, drawEventCb, LV_EVENT_DRAW_TASK_ADDED, NULL);
        lv_obj_set_send_draw_task_events(scale, true);
        label = lv_label_create(tab);
        lv_obj_set_width(label, 100);
        lv_obj_set_align(label, LV_ALIGN_CENTER);
        lv_label_set_text(label, "0°\nN");
        lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
        setHeadingValue(NULL, 0);
        lv_obj_t * symbol = lv_label_create(scale);
        lv_obj_set_align(symbol, LV_ALIGN_TOP_MID);
        lv_obj_set_y(symbol, 5);
        lv_label_set_text(symbol, LV_SYMBOL_UP);
        lv_obj_set_style_text_align(symbol, LV_TEXT_ALIGN_CENTER, 0);

        //TODO: example of moving compass, delete when compass works
        lv_obj_set_style_text_color(symbol, lv_palette_main(LV_PALETTE_RED), 0);
        lv_anim_t anim_scale;
        lv_anim_init(&anim_scale);
        lv_anim_set_var(&anim_scale, scale);
        lv_anim_set_exec_cb(&anim_scale, setHeadingValue);
        lv_anim_set_duration(&anim_scale, 5000);
        lv_anim_set_path_cb(&anim_scale, lv_anim_path_ease_in_out);
        lv_anim_set_repeat_delay(&anim_scale, 500);
        lv_anim_set_repeat_count(&anim_scale, LV_ANIM_REPEAT_INFINITE);
        lv_anim_set_reverse_duration(&anim_scale, 5000);
        lv_anim_set_reverse_delay(&anim_scale, 500);
        lv_anim_set_values(&anim_scale, 0, 360);
        lv_anim_start(&anim_scale);
    }
}


