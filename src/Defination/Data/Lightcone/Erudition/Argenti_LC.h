#include "../include.h"
namespace Erudition_Lightcone{
    // An Instant Before A Gaze (Argenti signature)
    function<void(CharUnit *ptr)> Argenti_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1058,582,463);
            ptr->lightCone.name = "Argenti_LC";

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CD][AType::NONE] += 30 + 6 * superimpose;
                // Ultimate DMG +X% per point of Max Energy (max 180 counted) · Max Energy is fixed -> constant
                ptr->statsType[Stats::DMG][AType::ULT] += min(ptr->maxEnergy, 180.0) * (0.30 + 0.06 * superimpose);
            }));
        };
    }
}
