#include "Metering.h"

namespace MLevel
{
float Metering::read (LevelDetector& d, int mode) noexcept
{
    switch (mode)
    {
        case 0:  return d.consumePeakDb();
        case 1:  return d.getRmsDb();
        default: return d.getVuDb();
    }
}
}
