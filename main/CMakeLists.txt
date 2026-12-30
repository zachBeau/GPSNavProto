##GPSNavProto
##Copyright 2026 Zach Beauchamp and projectIcarus
##SPDX-FileCopyrightText: 2026 Zach Beauchamp and projectIcarus
##SPDX-License-Identifier: Apache-2.0

idf_component_register(
    SRCS "GPSNavProto.cpp"
    INCLUDE_DIRS "."
    REQUIRES board gps nav ui
)
