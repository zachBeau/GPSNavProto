// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstdint>

namespace gps {

    class gpsData {
        uint32_t time;
        char fix;
        double latitude;
        char latDir;
        double longitude;
        char longDir;
        float speed;
        float course;
        uint32_t date;

        char latLonDisp[50];
        char buff[25];

    public:
        gpsData();

        bool isFix() const;

        uint32_t getUtc() const;
        void setUtc(uint32_t data);

        char getFix() const;
        void setFix(char data);

        double getLatitude() const;
        void convertNmeaLatitude(double data);

        char getLatDir() const;
        void setLatDir(char data);

        double getLongitude() const;
        void convertNmeaLongitude(double  data);

        char getLongDir() const;
        void setLongDir(char data);

        float getSpeed() const;
        void setSpeed(float data);

        float getCourse() const;
        bool courseValid() const;
        void setCourse(float data);

        uint32_t getDate() const;
        void setDate(uint32_t data);

        void setLatLong();
        const char* dispLatLong() const;

        const char* printLat();
        const char* printLong();
        const char* printSpeed();
        const char* printCourse();
        const char* printDate();
        const char* printTime();

    };
}