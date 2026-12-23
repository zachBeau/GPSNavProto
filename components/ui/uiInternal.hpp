//
// Created by zachb on 12/21/2026.
//

#pragma once

#include "lvgl.h"
#include "gpsData.hpp"

namespace ui {
    void buildGpsTab(lv_obj_t*);
    void updateGpsTab(gps::gpsData&);

    void buildLocationTab(lv_obj_t*);
    void updateLocationTab(gps::gpsData&);

    void buildCompassTab(lv_obj_t*);

}