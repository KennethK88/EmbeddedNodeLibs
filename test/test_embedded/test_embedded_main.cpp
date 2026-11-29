#include <Arduino.h> 
#include <unity.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

void setUp()
{

}

void tearDown()
{

}

// WiFiConnectionManager
void test_wifi_connection_manager_should_establish_wifi_connection();

// MqttClientService
void test_mqtt_client_service_should_establish_connection_to_broker();

// ESP32BatteryDriver
void test_esp32_battery_driver_should_measure_battery_voltage_in_valid_range();

void setup()
{  
    vTaskDelay(pdMS_TO_TICKS(5000));
    UNITY_BEGIN();

    // WiFiConnectionManager
    RUN_TEST(test_wifi_connection_manager_should_establish_wifi_connection);

    // MqttClientService
    RUN_TEST(test_mqtt_client_service_should_establish_connection_to_broker);

    // ESP32BatteryDriver
    RUN_TEST(test_esp32_battery_driver_should_measure_battery_voltage_in_valid_range);

    UNITY_END();
}

void loop()
{

}