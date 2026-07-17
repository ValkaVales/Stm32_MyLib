#pragma once

#include <zygo/core/types.h>
#include <zygo/math/common/consts.h>

using namespace zygo;


const u8 MT6701_I2C_ADDRESS = 0x06;//0b0000110;

const u16 MT6701_DEFAULT_UPDATE_INTERVAL       = 50;
const u16 MT6701_DEFAULT_RPM_THRESHOLD         = 1000; // RPM threshold for filtering
const u16 MT6701_DEFAULT_RPM_FILTER_SIZE       = 20; // Size of the RPM moving average filter

const u32 MT6701_COUNTS_PER_REVOLUTION = 16384; // 14 bit encoder

const float MT6701_COUNTS_TO_RADIANS  = 2.0f * PI / MT6701_COUNTS_PER_REVOLUTION;
const float MT6701_COUNTS_TO_DEGREES  = 360.0f / MT6701_COUNTS_PER_REVOLUTION;
const float MT6701_SECONDS_PER_MINUTE = 60.0f;


