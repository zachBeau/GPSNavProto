// GPSNavProto
// Copyright 2026 Zach Beauchamp and projectIcarus
// SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
// SPDX-License-Identifier: Apache-2.0

#include <cstdio>
#include <cmath>
#include "gpsData.hpp"



namespace gps {
    gpsData::gpsData() {
        this->time = 0;
        this->fix = 'V';
        this->latitude = 0;
        this->latDir = 'N';
        this->longitude = 0;
        this->longDir = 'W';
        this->speed = 0;
        this->course = 0;
        this->date = 0;
        this->latLonDisp[0] = '\0';
    }

    bool gpsData::isFix() const {
        char c = fix;
        if (c == 'A') return true;
        return false;
    }

    uint32_t gpsData::getUtc() const {
        return time;
    }

    void gpsData::setUtc(uint32_t data) {
        this->time = data;
    }

    char gpsData::getFix() const {
        return fix;
    }

    void gpsData::setFix(char data) {
        this->fix = data;
    }

    double gpsData::getLatitude() const {
        return latitude;
    }

    void gpsData::convertNmeaLatitude(double data) {
        double deg = trunc(data / 100);
        double min = data - (deg * 100);
        latitude = deg + min / 60;
        if (latDir == 'S') {
            latitude *= -1;
        }
    }

    char gpsData::getLatDir() const {
        return latDir;
    }

    void gpsData::setLatDir(char data) {
        this->latDir = data;
    }

    double gpsData::getLongitude() const {
        return longitude;
    }

    void gpsData::convertNmeaLongitude(double data) {
        double deg = trunc(data / 100);
        double min = data - (deg * 100);
        longitude = deg + min / 60;
        if (longDir == 'W') {
            longitude *= -1;
        }
    }

    char gpsData::getLongDir() const {
        return longDir;
    }

    void gpsData::setLongDir(char data) {
        this->longDir = data;
    }

    float gpsData::getSpeed() const {
        return speed;
    }

    void gpsData::setSpeed(float data) {
        if (data < .5) {
            data = 0;
        }
        data *= 1.852f; //convert to kph
        this->speed = data;
    }

    float gpsData::getCourse() const {
        return course;
    }

    bool gpsData::courseValid() const {
        if (speed < .5) return false;
        return true;
    }

    void gpsData::setCourse(float data) {
        this->course = data;
    }

    uint32_t gpsData::getDate() const {
        return date;
    }

    void gpsData::setDate(uint32_t data) {
        this->date = data;
    }

    void gpsData::setLatLong() {

        double latDeg = fabs(trunc(latitude));
        double lonDeg = fabs(trunc(longitude));

        double latMin = (fabs(latitude) - latDeg) * 60;
        double lonMin = (fabs(longitude) - lonDeg) * 60;

        snprintf(latLonDisp, sizeof(latLonDisp), "%.0f\xC2\xB0 %.3f' %c %.0f\xC2\xB0 %.3f' %c",
            latDeg, latMin, getLatDir(), lonDeg, lonMin, getLongDir());
    }

    const char* gpsData::dispLatLong() const {
        return latLonDisp;
    }

    const char* gpsData::printLat()  {
        int latDeg = static_cast<int>(fabs(latitude));
        double latMin = (fabs(latitude) - latDeg) * 60;

        snprintf(buff, sizeof(buff), "%d\xC2\xB0 %.3f' %c", latDeg, latMin, getLatDir());
        return buff;
    }

    const char* gpsData::printLong() {
        int longDeg = static_cast<int>(fabs(longitude));
        double longMin = (fabs(longitude) - longDeg) * 60;

        snprintf(buff, sizeof(buff), "%d\xC2\xB0 %.3f' %c", longDeg, longMin, getLongDir());
        return buff;
    }

    const char* gpsData::printSpeed() {
        snprintf(buff, sizeof(buff), "%.2f kph", getSpeed());
        return buff;
    }

    const char* gpsData::printCourse() {
        if (!courseValid()) {
            snprintf(buff, sizeof(buff), "No course");
        } else {
            snprintf(buff, sizeof(buff), "%.2f", getCourse());
        }
        return buff;
    }

    const char* gpsData::printDate() {
        int day = date / 1000;
        int month = (date / 100) % 100;
        int year = date % 100;

        snprintf(buff, sizeof(buff), "UTC: %02u/%02u/%02u", month, day, year);
        return buff;
    }

    const char* gpsData::printTime() {
        int hh = time / 1000;
        int mm = (time / 100) % 100;
        int ss = time % 100;

        snprintf(buff, sizeof(buff), "%02u:%02u:%02u", hh, mm, ss);
        return buff;
    }

}
