#include "../include.h"
namespace Hunt_Lightcone{
    // Cruising in the Stellar Sea (4★)
    // lowHp = ศัตรู HP <= 50% ตลอด (sim ไม่มี HP ศัตรู) · ATK ตอนฆ่าศัตรูไม่ใส่ (sim ไม่มีศัตรูตาย)
    function<void(CharUnit *ptr)> Cruising_in_the_Stellar_Sea(int superimpose,bool lowHp){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(953,529,463);
            ptr->lightCone.name = "Cruising in the Stellar Sea";
            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,lowHp](CharUnit *ptr) {
                ptr->statsType[Stats::CR][AType::NONE] += 6.0 + 2 * superimpose;
                if(lowHp)ptr->statsType[Stats::CR][AType::NONE] += 6.0 + 2 * superimpose;
            }));
        };
    }
}
