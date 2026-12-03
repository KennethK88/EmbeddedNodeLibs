#include <unity.h>

void setUp()
{

}

void tearDown()
{

}


// BatterySensor
void test_battery_voltage_not_initialized_should_be_not_initialized();
void test_battery_voltage_measurement_error_should_be_not_initialized();
void test_battery_voltage_empty_should_be_battery_level_min();
void test_battery_voltage_full_should_be_battery_level_max();
void test_battery_voltage_middle_should_be_battery_level_25_percent();
void test_battery_voltage_below_empty_should_be_battery_level_min();
void test_battery_voltage_above_full_should_be_battery_level_max();
void test_battery_voltage_nan_should_be_not_initialized();
void test_battery_voltage_positive_infinity_should_be_not_initialized();
void test_battery_voltage_negative_infinity_should_be_not_initialized();
void test_battery_voltage_interpolation_in_first_segment();
void test_battery_voltage_interpolation_in_second_segment();
void test_battery_level_should_be_rounded_down();
void test_battery_level_should_be_rounded_up();
void test_nullptr_discharge_curve_should_be_not_initialized();
void test_empty_discharge_curve_should_be_not_initialized();
void test_single_point_discharge_curve_should_be_not_initialized();
void test_two_point_discharge_curve_should_interpolate_correctly();

int main() {
    UNITY_BEGIN();

    // BatterySensor
    RUN_TEST(test_battery_voltage_not_initialized_should_be_not_initialized);
    RUN_TEST(test_battery_voltage_measurement_error_should_be_not_initialized);
    RUN_TEST(test_battery_voltage_empty_should_be_battery_level_min);
    RUN_TEST(test_battery_voltage_full_should_be_battery_level_max);
    RUN_TEST(test_battery_voltage_middle_should_be_battery_level_25_percent);
    RUN_TEST(test_battery_voltage_below_empty_should_be_battery_level_min);
    RUN_TEST(test_battery_voltage_above_full_should_be_battery_level_max);
    RUN_TEST(test_battery_voltage_nan_should_be_not_initialized);
    RUN_TEST(test_battery_voltage_positive_infinity_should_be_not_initialized);
    RUN_TEST(test_battery_voltage_negative_infinity_should_be_not_initialized);
    RUN_TEST(test_battery_voltage_interpolation_in_first_segment);
    RUN_TEST(test_battery_voltage_interpolation_in_second_segment);
    RUN_TEST(test_battery_level_should_be_rounded_down);
    RUN_TEST(test_battery_level_should_be_rounded_up);
    RUN_TEST(test_nullptr_discharge_curve_should_be_not_initialized);
    RUN_TEST(test_empty_discharge_curve_should_be_not_initialized);
    RUN_TEST(test_single_point_discharge_curve_should_be_not_initialized);
    RUN_TEST(test_two_point_discharge_curve_should_interpolate_correctly);
    
    return UNITY_END();
}