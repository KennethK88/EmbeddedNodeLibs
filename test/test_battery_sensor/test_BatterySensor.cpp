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

void test_battery_voltage_interpolation_in_first_segment()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.2f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(10, batteryLevel);
}

void test_battery_voltage_interpolation_in_second_segment()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.6f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(40, batteryLevel);
}

void test_battery_level_should_be_rounded_down()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.125f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(6, batteryLevel);
}

void test_battery_level_should_be_rounded_up()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE.size(), TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.25f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(13, batteryLevel);
}

void test_nullptr_discharge_curve_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, 3, nullptr);
    
    fakeBatteryDriver.currentDriverVoltage = 3.5f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_empty_discharge_curve_should_be_not_initialized()
{
    // Arrange
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, 0, TEST_DISCHARGE_CURVE.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.5f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_single_point_discharge_curve_should_be_not_initialized()
{
    // Arrange
    constexpr std::array<BatteryDischargePoint, 1> TEST_DISCHARGE_CURVE_SINGLE_POINT = {{{3.0f, 0}}};
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE_SINGLE_POINT.size(), TEST_DISCHARGE_CURVE_SINGLE_POINT.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.5f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED, batteryLevel);
}

void test_two_point_discharge_curve_should_interpolate_correctly()
{
    // Arrange
    constexpr std::array<BatteryDischargePoint, 2> TEST_DISCHARGE_CURVE_DOUBLE_POINT = {{{3.0f, 0}, {4.0f, 100}}};
    FakeBatteryDriver fakeBatteryDriver;
    BatterySensor batterySensor(fakeBatteryDriver, TEST_DISCHARGE_CURVE_DOUBLE_POINT.size(), TEST_DISCHARGE_CURVE_DOUBLE_POINT.data());
    
    fakeBatteryDriver.currentDriverVoltage = 3.5f;

    // Act
    BatteryLevel batteryLevel = batterySensor.getBatteryLevel();

    // Assert
    TEST_ASSERT_EQUAL_UINT8(50, batteryLevel);
}