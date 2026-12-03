#include "BatterySensor.h"

#include <BatteryConstants.h>

#include <cmath>
#include <algorithm>
#include <iterator>

namespace
{
    bool canCalculateBatteryLevel(BatteryVoltage current)
    {
        return ((current != BatteryConstants::BATTERY_VOLTAGE_MEASUREMENT_ERROR) && (current != BatteryConstants::BATTERY_VOLTAGE_NOT_INITIALIZED) && std::isfinite(current));
    }
}

BatteryLevel BatterySensor::getBatteryLevel() const
{
    const BatteryVoltage currentBatteryVoltage = batteryDriver.getVoltage();

    if (!canCalculateBatteryLevel(currentBatteryVoltage)) return BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED;
    if (!ptrBatteryDischargePoint) return BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED;
    if (arraySize < 2) return BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED;

    const std::size_t endIndex = arraySize - 1;

    const BatteryVoltage batteryVoltageMin = ptrBatteryDischargePoint->batteryVoltage;
    const BatteryVoltage batteryVoltageMax = ptrBatteryDischargePoint[endIndex].batteryVoltage;

    // limit batteryVoltage to boundaries
    const BatteryVoltage limitedBatteryVoltage = std::clamp(currentBatteryVoltage, batteryVoltageMin, batteryVoltageMax);

    // find upper boundary
    const auto upperIt = std::lower_bound(ptrBatteryDischargePoint, ptrBatteryDischargePoint + arraySize, limitedBatteryVoltage, [](const BatteryDischargePoint& batteryDischargePoint, BatteryVoltage limitedBatteryVoltage) {return batteryDischargePoint.batteryVoltage < limitedBatteryVoltage;});

    // edge cases: at end of table or exact batteryVoltage
    if (upperIt == ptrBatteryDischargePoint + arraySize) return ptrBatteryDischargePoint[endIndex].batteryLevel;
    if (upperIt->batteryVoltage == limitedBatteryVoltage) return upperIt->batteryLevel;

    // lower boundary
    const auto lowerIt = std::prev(upperIt);

    // linear interpolation
    const float linearizedBatteryLevel = lowerIt->batteryLevel + (limitedBatteryVoltage - lowerIt->batteryVoltage) / (upperIt->batteryVoltage - lowerIt->batteryVoltage) * (upperIt->batteryLevel - lowerIt->batteryLevel);

    const float batteryLevelMin = static_cast<float>(BatteryConstants::BATTERY_LEVEL_MIN);
    const float batteryLevelMax = static_cast<float>(BatteryConstants::BATTERY_LEVEL_MAX);

    return static_cast<BatteryLevel>(std::round(std::clamp(linearizedBatteryLevel, batteryLevelMin, batteryLevelMax)));
}