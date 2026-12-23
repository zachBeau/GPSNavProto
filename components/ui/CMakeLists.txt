##GPSNavProto
##Copyright 2026 Zach Beauchamp and projectIcarus
##SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
##SPDX-License-Identifier: Apache-2.0

idf_component_register(
        SRCS "splashScreen.cpp" "mainScreen.cpp" "tab_GpsTable.cpp" "tab_location.cpp" "tab_compass.cpp" "PI_final.c"
        INCLUDE_DIRS "."
        REQUIRES gps
)