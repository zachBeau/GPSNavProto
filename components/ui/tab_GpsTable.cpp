// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include "uiInternal.hpp"

namespace {
    lv_obj_t* gpsTable;
    bool fix = false;

    void showNoData(bool f) {
        if (!f) {
            lv_table_set_cell_value(gpsTable, 0, 1, "NO POSITION DATA");
            lv_table_set_cell_value(gpsTable, 1, 1, "NO POSITiON DATA");
            lv_table_set_cell_value(gpsTable, 2, 1, "NO POSITION DATA");
            lv_table_set_cell_value(gpsTable, 3, 1, "NO POSITION DATA");
            lv_table_set_cell_value(gpsTable, 4, 1, "NO POSITION DATA");
        }
    }

}

namespace ui {
    void buildGpsTab(lv_obj_t* tab) {
        lv_obj_t* title = lv_label_create(tab);
        lv_obj_set_align(title, LV_ALIGN_TOP_MID);
        lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
        lv_label_set_text(title, "GPS DATA");

        gpsTable = lv_table_create(tab);
        lv_table_set_row_count(gpsTable, 5);
        lv_table_set_column_count(gpsTable, 2);
        lv_table_set_column_width(gpsTable, 0, 200);
        lv_table_set_column_width(gpsTable, 1, 400);
        lv_obj_set_style_border_color(gpsTable, lv_palette_main(LV_PALETTE_BLUE), LV_PART_ITEMS);
        lv_obj_set_style_border_width(gpsTable, 1, LV_PART_ITEMS);
        lv_obj_set_style_border_side(gpsTable, LV_BORDER_SIDE_FULL, LV_PART_ITEMS);
        lv_obj_set_style_text_align(gpsTable, LV_TEXT_ALIGN_CENTER, LV_PART_ITEMS);
        lv_obj_set_style_text_font(gpsTable, &lv_font_montserrat_20, 0);
        lv_obj_set_align(gpsTable, LV_ALIGN_CENTER);

        showNoData(fix);

        lv_table_set_cell_value(gpsTable, 0, 0, "LAT:");
        lv_table_set_cell_value(gpsTable, 1, 0, "LONG:");
        lv_table_set_cell_value(gpsTable, 2, 0, "SPEED:");
        lv_table_set_cell_value(gpsTable, 3, 0, "COURSE:");
        lv_table_set_cell_value(gpsTable, 4, 0, "HEADING:");
    }

    void updateGpsTab(gps::gpsData& g) {
        bool thisFix = g.isFix();
        if (fix != thisFix) {
            showNoData(thisFix);
            fix = thisFix;
        }
        if (thisFix) {
            lv_table_set_cell_value(gpsTable, 0, 1, g.printLat());
            lv_table_set_cell_value(gpsTable, 1, 1, g.printLong());
            lv_table_set_cell_value(gpsTable, 2, 1, g.printSpeed());
            lv_table_set_cell_value(gpsTable, 3, 1, g.printCourse());
            lv_table_set_cell_value(gpsTable, 4, 1, "pending compass input");
        }
    }
}