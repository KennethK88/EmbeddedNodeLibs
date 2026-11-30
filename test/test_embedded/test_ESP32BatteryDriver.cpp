#include <BatteryTypes.h>
#include <BatteryConstants.h>
#include <ESP32BatteryDriver.h>

#include <unity.h>

namespace
{
    constexpr AdcPin BATTERY_ADC_PIN = 35;
    constexpr float BATTERY_VOLTAGE_DIVIDER_FACTOR = 2.0f;
}

void test_esp32_battery_driver_should_measure_battery_voltage_in_valid_range()
{
    // NOTE: This test requires a connected battery and a working analog voltage measurement circuit.

    // Arrange
    ESP32BatteryDriver esp32BatteryDriver{BATTERY_ADC_PIN, BATTERY_VOLTAGE_DIVIDER_FACTOR};
    esp32BatteryDriver.init();

    // Act
    esp32BatteryDriver.readVoltage();
    BatteryVoltage batteryVoltage = esp32BatteryDriver.getVoltage();

    // Assert
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(BatteryConstants::BATTERY_VOLTAGE_EMPTY, batteryVoltage);
    TEST_ASSERT_LESS_OR_EQUAL_FLOAT(BatteryConstants::BATTERY_VOLTAGE_FULL, batteryVoltage);
}