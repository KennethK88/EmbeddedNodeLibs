#pragma once

#include "BatteryTypes.h"

#include <array>

namespace BatteryDischargeCurves
{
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