##GPSNavProto
##Copyright 2026 Zach Beauchamp and projectIcarus
##SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
##SPDX-License-Identifier: Apache-2.0

idf_component_register(
        SRCS "board.cpp"
        INCLUDE_DIRS "."
        REQUIRES esp_driver_gpio esp_driver_i2c esp_lcd
)