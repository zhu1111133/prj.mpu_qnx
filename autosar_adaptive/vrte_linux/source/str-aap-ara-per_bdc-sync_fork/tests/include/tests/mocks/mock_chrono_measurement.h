/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CHRONO_MEASUREMENT_H
#define MOCK_CHRONO_MEASUREMENT_H

#include "utils/chrono_measurement.h"

#include <gmock/gmock.h>

class MockChronoMeasurement
{
public:
    MOCK_METHOD(void, startMeasure, (const char*, const char*, int), (noexcept));
    MOCK_METHOD(void, stopMeasure, (), (noexcept));
    MOCK_METHOD(void, resetMeasure, (), (noexcept));
    MOCK_METHOD(void, printoutMeasure, (), (noexcept));
    MOCK_METHOD(void, printoutCallOrder, (unsigned int), (noexcept));
};

#ifdef ENABLE_CHRONO_MEASUREMENT

static MockChronoMeasurement* mockChronoMeasurementPtr = nullptr;

namespace utils
{

void
ChronoMeasurement::startMeasure(const char* function, const char* file, int lineno) noexcept
{
    mockChronoMeasurementPtr->startMeasure(function, file, lineno);
}

void
ChronoMeasurement::stopMeasure() noexcept
{
    mockChronoMeasurementPtr->stopMeasure();
}

void
ChronoMeasurement::resetMeasure() noexcept
{
    mockChronoMeasurementPtr->resetMeasure();
}

void
ChronoMeasurement::printoutMeasure() noexcept
{
    mockChronoMeasurementPtr->printoutMeasure();
}

void
ChronoMeasurement::printoutCallOrder(unsigned int callno) noexcept
{
    mockChronoMeasurementPtr->printoutCallOrder(callno);
}

}  // namespace utils

#endif  // ENABLE_CHRONO_MEASUREMENT

#endif  // MOCK_CHRONO_MEASUREMENT_H
