#include "../include.h"
namespace Nihility_Lightcone{
    // Never Forget Her Flame (The Dahlia signature)
    // Break DMG +X% ใช้ MTPR_INC[BREAK] (คูณแยก ใช้กับทั้ง Break และ Super Break)
    // ใน sim ไม่มีคนเปิดฉากต่อสู้ -> ให้ผู้สวม + เพื่อนร่วมทีมที่ Break Effect สูงสุด
    function<void(CharUnit *ptr)> Dahlia_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1164,529,463);
            ptr->lightCone.name = "Dahlia_LC";
            string spUsed = ptr->getName() + " Flame SP";
            double breakDmg = 22.0 + 10 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,spUsed](CharUnit *ptr) {
                ptr->statsType[Stats::BE][AType::NONE] += 45.0 + 15 * superimpose;
                ptr->setStack(spUsed,0);
            }));

            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [breakDmg](CharUnit *ptr) {
                CharUnit *best = nullptr;
                for(auto &each : charList){
                    if(each==ptr)continue;
                    if(!best||each->statsType[Stats::BE][AType::NONE] > best->statsType[Stats::BE][AType::NONE])best = each;
                }
                buffSingle(ptr,{{Stats::MTPR_INC,AType::BREAK,breakDmg}});
                if(best)buffSingle(best,{{Stats::MTPR_INC,AType::BREAK,breakDmg}});
            }));

            // ผู้สวมใส่ Weakness -> SP +1 (1 ครั้ง · รีเซ็ตเมื่อกด Ult)
            weaknessApplyList.push_back(TriggerByWeaknessApplyFunc(PRIORITY_IMMEDIATELY, [ptr,spUsed](AllyUnit *trigger,Enemy *target, vector<ElementType> elementList) {
                if(trigger->owner!=ptr||ptr->getStack(spUsed))return;
                ptr->setStack(spUsed,1);
                genSkillPoint(ptr,1);
            }));
            whenUseUltList.push_back(TriggerByAllyFunc(PRIORITY_IMMEDIATELY,[ptr,spUsed](CharUnit *ally){
                if(ally->isSameOwner(ptr))ptr->setStack(spUsed,0);
            }));
        };
    }
}
