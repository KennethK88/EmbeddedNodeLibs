#include "BatterySensor.h"
#include "IBatteryDriver.h"
#include "BatteryConstants.h"
#include "BatteryTypes.h"

#include <unity.h>
#include <limits>
#include <array>
#include <cstddef>

namespace
{
    constexpr std::array<BatteryDischargePoint, 3> TEST_DISCHARGE_CURVE = 
    {{    
        {3.00f,   0},
        {3.50f,  25},
        {4.00f, 100}
    }};

    class FakeBatteryDriver : public IBatteryDriver
    {
        public:
            BatteryVoltage currentDriverVoltage = BatteryConstants::BATTERY_VOLTAGE_NOT_INITIALIZED;
            void init() override {}
            void readVoltage() override {}
            BatteryVoltage getVoltage() const override {return currentDriverVoltage;}
    };
}

void test_battery_voltage_not_initialized_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_battery_voltage_measurement_error_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = BatteryConstants::BATTERY_VOLTAGE_MEASUREMENT_ERROR;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_battery_voltage_empty_should_be_battery_level_min()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.0f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_MIN, batteryLevel);
}

void test_battery_voltage_full_should_be_battery_level_max()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 4.0f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_MAX, batteryLevel);
}

void test_battery_voltage_middle_should_be_battery_level_25_percent()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.5f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(25, batteryLevel);
}

void test_battery_voltage_below_empty_should_be_battery_level_min()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 2.9f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_MIN, batteryLevel);
}

void test_battery_voltage_above_full_should_be_battery_level_max()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 4.1f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_MAX, batteryLevel);
}

void test_battery_voltage_nan_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = std::numeric_limits<BatteryVoltage>::quiet_NaN();

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_battery_voltage_positive_infinity_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = std::numeric_limits<BatteryVoltage>::infinity();

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_battery_voltage_negative_infinity_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = -std::numeric_limits<BatteryVoltage>::infinity();

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}