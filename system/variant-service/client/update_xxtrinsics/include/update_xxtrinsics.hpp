#ifndef CALIB_UPDATE_XXTRINSICS_HPP
#define CALIB_UPDATE_XXTRINSICS_HPP

#include "calibration_interface.hpp"

enum class XxtrinsicWriteStatus : vfc::uint8_t 
{
    FILE_NOT_FOUND,
    FILE_CORRUPTED,
    PARAM_SAME,
    PARAM_CHECK_FAILED,
    SUCCESS
};

XxtrinsicWriteStatus updateXxtrinsics(const calibration::SensorXxtrinsic& old_param, calibration::SensorXxtrinsic& new_param);

#endif