#include "../include.h"
namespace Hunt_Lightcone{
    // The Hell Where Ideals Burn (Archer signature)
    function<void(CharUnit *ptr)> Archer_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(953,582,529);
            ptr->lightCone.name = "Archer_LC";
            string stack = ptr->getName() + " Hrunting";
            double perStack = 7.5 + 2.5 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,stack](CharUnit *ptr) {
                ptr->statsType[Stats::CR][AType::NONE] += 12.0 + 4 * superimpose;
                ptr->setStack(stack,0);
            }));

            // เข้าต่อสู้: SP limit >= 6 -> ATK +X%
            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                if(maxSp>=6)buffSingle(ptr,{{Stats::ATK_P,AType::NONE,30.0 + 10 * superimpose}});
            }));

            // หลังใช้ Skill: ATK +Y% ต่อ stack (สูงสุด 4)
            afterActionList.push_back(TriggerByActionFunc(PRIORITY_IMMEDIATELY, [ptr,stack,perStack](shared_ptr<ActionData> &act) {
                AllyActionData *allyData = act->castToAllyActionData();
                if(!allyData||!allyData->isSameAction(ptr,AType::SKILL))return;
                if(ptr->getStack(stack)>=4)return;
                ptr->addStack(stack,1);
                buffSingle(ptr,{{Stats::ATK_P,AType::NONE,perStack}});
            }));
        };
    }
}
