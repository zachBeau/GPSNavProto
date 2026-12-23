// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "lvgl.h"

namespace ui {
    lv_obj_t* createSplashScreen(lv_obj_t*);
    lv_obj_t* createMainScreen();
}