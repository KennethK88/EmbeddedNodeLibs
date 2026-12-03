#pragma once

#include "BatteryTypes.h"

#include <array>

/**
 * @file BatteryDischargeCurves.h
 * @brief Defines lookup tables for battery discharge curves.
 */

 /**
 * @brief Provides discharge curves for different battery types.
 *
 * Each curve consists of voltage and battery level pairs
 * ordered by strictly increasing voltage.
 */
namespace BatteryDischargeCurves
{

    /**
     * @brief Approximate discharge curve for single-cell LiPo batteries.
     *
     * Based on manufacturer specifications and empirical discharge
     * observations of 500 mAh LiPo batteries.
     *
     * Covers a voltage range from 2.75 V (0%) to 4.20 V (100%).
     *
     * The curve provides an approximate battery level estimation.
     * Actual discharge characteristics may vary depending on cell
     * properties, load conditions, temperature and aging.
     */
    inline constexpr std::array<BatteryDischargePoint, 11> LIPO_1S = 
    {{    
        {2.75f,   0},
        {3.35f,   5},
        {3.45f,  10},
        {3.55f,  20},
        {3.60f,  30},
        {3.67f,  50},
        {3.76f,  60},
        {3.84f,  70},
        {3.94f,  80},
        {4.02f,  90},
        {4.20f, 100}
    }};
}