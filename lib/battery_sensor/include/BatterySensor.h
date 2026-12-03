#pragma once

#include <IBatteryDriver.h>
#include <BatteryTypes.h>

#include <cstddef>

/**
 * @file BatterySensor.h
 * @brief Defines the application-level battery sensor.
 */

/**
 * @brief Provides battery level information based on measured battery voltage.
 *
 * Uses an IBatteryDriver to obtain battery voltage measurements
 * and calculates the corresponding battery level using a configurable
 * battery discharge curve.
 *
 * The battery driver and the discharge curve are referenced but
 * not owned by this class.
 */
class BatterySensor
{
    private:
        IBatteryDriver& batteryDriver;
        const std::size_t arraySize;
        const BatteryDischargePoint* const ptrBatteryDischargePoint;

    public:

        /**
         * @brief Constructs a battery sensor using the specified battery
         *        driver and discharge curve.
         *
         * @param batteryDriver Reference to the battery driver.
         * @param arraySize Number of points in the discharge curve.
         * @param batteryDischargePoint Pointer to the first point of the
         *                              discharge curve.
         *
         * The battery driver and discharge curve must outlive the
         * BatterySensor instance.
         *
         * The discharge curve must contain at least two points with finite,
         * strictly increasing voltage values and monotonically increasing
         * battery levels within the range of 0 to 100.
         */
        BatterySensor(IBatteryDriver& batteryDriver, std::size_t arraySize, const BatteryDischargePoint* batteryDischargePoint) : batteryDriver(batteryDriver), arraySize(arraySize), ptrBatteryDischargePoint(batteryDischargePoint) {}

        /**
         * @brief Calculates the battery level from the last measured battery voltage.
         *
         * Uses the voltage provided by the battery driver and converts it
         * into a battery level percentage using piecewise linear interpolation
         * between adjacent points of the discharge curve.
         *
         * Voltages outside the discharge curve are mapped to the corresponding
         * boundary battery levels. The calculated level is rounded and
         * clamped to the range of 0 to 100.
         *
         * This method does not trigger a new voltage measurement.
         *
         * @return Battery level in percent (0-100), or
         *         BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED if the
         *         voltage is uninitialized, indicates a measurement error,
         *         is non-finite (NaN or positive/negative infinity), or
         *         the discharge curve pointer is null or contains fewer
         *         than two points.
         */
        BatteryLevel getBatteryLevel() const;
};