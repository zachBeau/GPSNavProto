// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "esp_err.h"
#include "gpsData.hpp"

namespace gps {
    esp_err_t init();
    esp_err_t gpsStart();
    gpsData gpsLatest();
    float distanceToTarget();
}