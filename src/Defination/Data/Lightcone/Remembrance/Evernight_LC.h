#include "../include.h"
namespace Remembrance_Lightcone{
    // To Evernight's Stars (Evernight signature)
    // Noctis ไม่มีระยะเวลาใน kit -> ได้แล้วอยู่ทั้งการต่อสู้ · DMG ของผู้สวมและ memosprite เพิ่มตลอด
    function<void(CharUnit *ptr)> Evernight_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1164,529,463);
            ptr->lightCone.name = "Evernight_LC";
            string noctis = ptr->getName() + " Noctis";
            double defIgnore = 17.5 + 2.5 * superimpose;

            // ใส่ใน resetList -> memosprite ได้ค่าเดียวกันตอน memospriteReset
            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,noctis](CharUnit *ptr) {
                ptr->statsType[Stats::HP_P][AType::NONE] += 22.5 + 7.5 * superimpose;
                ptr->statsType[Stats::DMG][AType::NONE] += 22.5 + 7.5 * superimpose;
                ptr->setStack(noctis,0);
            }));

            // memosprite ของผู้สวมใช้ความสามารถ -> Noctis: memosprite ทุกตัวในทีมเจาะ DEF
            beforeActionList.push_back(TriggerByActionFunc(PRIORITY_IMMEDIATELY, [ptr,noctis,defIgnore](shared_ptr<ActionData> &act) {
                AllyActionData *allyData = act->castToAllyActionData();
                if(!allyData||ptr->getStack(noctis))return;
                if(allyData->attacker->atvStats->side != Side::MEMOSPRITE
                    ||allyData->attacker->atvStats->num != ptr->atvStats->num)return;
                ptr->setStack(noctis,1);
                for(auto &each : charList){
                    if(auto *memo = each->memosprite.get())buffSingle(memo,{{Stats::DEF_SHRED,AType::NONE,defIgnore}});
                }
            }));

            // memosprite ของผู้สวมหายไป -> Energy +Z
            allyDeathList.push_back(TriggerAllyDeath(PRIORITY_IMMEDIATELY, [ptr,superimpose](AllyUnit* target) {
                if(target->atvStats->side==Side::MEMOSPRITE && target->atvStats->num==ptr->atvStats->num){
                    increaseEnergy(ptr,6.0 + 2 * superimpose);
                }
            }));
        };
    }
}
