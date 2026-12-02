#include "../include.h"
namespace Remembrance_Lightcone{
    // Rise and Sing (Robin • Summeretto signature)
    function<void(CharUnit *ptr)> RobinSummeretto_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1164,582,397);
            ptr->lightCone.name = "RobinSummeretto_LC";
            string melody = ptr->getName() + " New Melody";
            double spd = 15.0 + 5 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,melody](CharUnit *ptr) {
                ptr->statsType[Stats::HP_P][AType::NONE] += 22.5 + 7.5 * superimpose;
                ptr->setStack(melody,0);
            }));

            // เข้าต่อสู้: ดึงแอคชั่นผู้สวม · New Melody 2 เทิร์นของผู้สวม -> SPD% ทั้งทีม
            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [superimpose,melody,spd](CharUnit *ptr) {
                actionForward(ptr->atvStats.get(),27.5 + 2.5 * superimpose);
                ptr->setStack(melody,1);
                buffAllAlly({{Stats::SPD_P,AType::NONE,spd}});
                extendBuffTime(ptr,melody,2);
            }));

            afterActionList.push_back(TriggerByActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<ActionData> &act) {
                AllyActionData *allyData = act->castToAllyActionData();
                if(!allyData||!allyData->isSameAction(ptr,AType::ULT))return;
                genSkillPoint(ptr,1);
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [melody,spd](CharUnit *ptr) {
                if(ptr->getStack(melody) && isBuffEnd(ptr,melody)){
                    ptr->setStack(melody,0);
                    buffAllAlly({{Stats::SPD_P,AType::NONE,-spd}});
                }
            }));
        };
    }
}
