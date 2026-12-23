// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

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