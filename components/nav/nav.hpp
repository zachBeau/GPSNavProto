// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "gpsData.hpp"

namespace nav {

class Navigation {
    double targetLat;
    double targetLong;
    float distance;
    float azimuth;

    bool targSet;

    char azBuff[50];
    char disBuff[50];
    char targBuff[50];

public:
    Navigation();

    double getTargetLat() const;
    void setTargetLat(double);

    double getTargetLong() const;
    void setTargetLong(double);

    float getDistance() const;
    float calcDistance(gps::gpsData&);

    float getAzimuth() const;
    float calcAzimuth(gps::gpsData&);

    bool isTargetSet(bool);

    const char* printAzimuth();
    const char* printDistance();
    const char* printTargetCoord();

};

}