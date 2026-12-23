//
// Created by zachb on 12/20/2026.
//

#pragma once

#include "esp_err.h"
#include "gpsData.hpp"

namespace gps {
    esp_err_t init();
    esp_err_t gpsStart();
    gpsData gpsLatest();
    float distanceToTarget();
}