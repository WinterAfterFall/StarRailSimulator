#include "../include.h"
namespace Destruction_Lightcone{
    // Dance at Sunset (Yunli signature)
    function<void(CharUnit *ptr)> Yunli_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1058,582,463);
            ptr->lightCone.name = "Yunli_LC";
            double fireDance = 30 + 6 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CD][AType::NONE] += 30 + 6 * superimpose;
                // "Greatly increases" chance of being attacked (game value: +500% aggro)
                ptr->tauntIncreaseChange(500);
            }));

            // After Ultimate -> 1 Firedance (2 turns, max 2): Follow-Up ATK DMG +X% per stack
            whenUseUltList.push_back(TriggerByAllyFunc(PRIORITY_IMMEDIATELY,[ptr,fireDance](CharUnit *ally){
                if(!ally->isSameOwner(ptr))return;
                buffStackSingle(ptr,{{Stats::DMG,AType::FUA,fireDance}},1,2,"Yunli_LC Firedance",2);
            }));
            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [fireDance](CharUnit *ptr) {
                if(isBuffEnd(ptr,"Yunli_LC Firedance"))
                    buffResetStack(ptr,{{Stats::DMG,AType::FUA,fireDance}},"Yunli_LC Firedance");
            }));
        };
    }
}
