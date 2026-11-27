#include "../include.h"
namespace Erudition_Lightcone{
    // A Star That Lights The Night (Himeko • Nova signature)
    // Assist Skill parts (6 Energy, "Sail" stacks) are not modelled: the engine has no Assist Skill.
    function<void(CharUnit *ptr)> HimekoNova_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(846,635,529);
            ptr->lightCone.name = "HimekoNova_LC";

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::DEF_SHRED][AType::NONE] += 28 + 4 * superimpose;
            }));
        };
    }
}
