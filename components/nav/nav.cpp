// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include <cstdio>
#include <cmath>
#include "nav.hpp"

constexpr double R = 6371000;
constexpr double degToRad = M_PI / 180.0;
constexpr double radToDeg = 180.0 / M_PI;

namespace nav {
    Navigation::Navigation() {
        this->targetLat = 0;
        this->targetLong = 0;
        this->distance = 0;
        this->azimuth = 0;
        this->targSet = false;
    }

    double Navigation::getTargetLat() const {
        return targetLat;
    }

    void Navigation::setTargetLat(double la) {
        this->targetLat = la;
    }

    double Navigation::getTargetLong() const {
        return targetLong;
    }

    void Navigation::setTargetLong(double lo) {
        this->targetLong = lo;
    }

    float Navigation::getDistance() const {
        return distance;
    }

    float Navigation::calcDistance(gps::gpsData& g) {
        double radTargLat = targetLat * degToRad;
        double radTargLong = targetLong * degToRad;
        double radStartLat = g.getLatitude() * degToRad;
        double radStartLong = g.getLongitude() * degToRad;

        double deltaLat = radTargLat - radStartLat;
        double deltaLong = radTargLong - radStartLong;

        double a = ((sin(deltaLat/2.0) * sin(deltaLat/2.0)) + cos(radStartLat) * cos(radTargLat) * (sin(deltaLong / 2.0) * sin(deltaLong / 2.0)));
        double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
        double d = R * c;

        distance = static_cast<float>(d);
        return distance;
    }

    float Navigation::getAzimuth() const {
        return azimuth;
    }

    float Navigation::calcAzimuth(gps::gpsData& g) {
        double radTargLat = targetLat * degToRad;
        double radTargLong = targetLong * degToRad;
        double radStartLat = g.getLatitude() * degToRad;
        double radStartLong = g.getLongitude() * degToRad;

        double deltaLong = radTargLong - radStartLong;

        double y = sin(deltaLong) * cos(radTargLat);
        double x = cos(radStartLat) * sin(radTargLat) - sin(radStartLat) * cos(radTargLat) * cos(deltaLong);

        double deg = atan2(y, x) * radToDeg;
        double azi = fmod(deg + 360.0, 360.0);

        azimuth = static_cast<float>(azi);

        return azimuth;
    }

    bool Navigation::isTargetSet(bool set) {
        targSet = set;
        return targSet;
    }

    const char* Navigation::printAzimuth() {
        if (!targSet) {
            return "NO TARGET SET";
        }
        snprintf(azBuff, sizeof(azBuff), "%.01f\xC2\xB0", azimuth);
        return azBuff;
    }

    const char* Navigation::printDistance() {
        if (!targSet) {
            return "NO TARGET SET";
        }
        int dis = static_cast<int>(distance);
        snprintf(disBuff, sizeof(disBuff), "%d m", dis);

        return disBuff;
    }

    const char* Navigation::printTargetCoord() {
        if (!targSet) {
            return "NO TARGET SET";
        }
        bool isLatNeg = targetLat < 0;
        bool isLonNeg = targetLong < 0;

        char latDir = isLatNeg ? 'S' : 'N';
        char lonDir = isLonNeg ? 'W' : 'E';

        int latDeg = static_cast<int>(fabs(trunc(targetLat)));
        double latMin = (fabs(targetLat) - latDeg) * 60;

        int lonDeg = static_cast<int>(fabs(trunc(targetLong)));
        double lonMin = (fabs(targetLong) - lonDeg) * 60;

        snprintf(targBuff, sizeof(targBuff), "%d\xC2\xB0 %.3f' %c\n%d\xC2\xB0 %.3f' %c", latDeg, latMin, latDir, lonDeg,
                 lonMin, lonDir);

        return targBuff;
    }

}
