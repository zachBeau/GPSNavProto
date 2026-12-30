// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "lvgl.h"
#include "gpsData.hpp"
#include "nav.hpp"



namespace ui {
    void buildGpsTab(lv_obj_t*);
    void updateGpsTab(gps::gpsData&);

    void buildLocationTab(lv_obj_t*);
    void updateLocationTab(gps::gpsData&);

    void buildNavTab(lv_obj_t*);
    void updateNavTab(gps::gpsData&, nav::Navigation&);

    void buildSetTargetTab(lv_obj_t*, lv_obj_t*, nav::Navigation&);

    void keyboard(lv_obj_t*, lv_obj_t*);

}