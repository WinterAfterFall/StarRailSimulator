#include "../include.h"
namespace Preservation_Lightcone{
    // Though Worlds Apart (Dan Heng • Permansor Terrae signature)
    function<void(CharUnit *ptr)> Though_Worlds_Apart(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1058,582,463);
            ptr->lightCone.name = "Though Worlds Apart";
            string redoubt = ptr->getName() + " Redoubt";
            double heal = 7.5 + 2.5 * superimpose;
            double dmg = 18.0 + 6 * superimpose;
            double summonDmg = 9.0 + 3 * superimpose;
            // ค่าที่ให้แต่ละตัวจริง (มี summon / memosprite ตอนได้ Redoubt -> ได้เพิ่ม) เพื่อถอนให้ตรง
            auto given = make_shared<map<AllyUnit*,double>>();

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,given](CharUnit *ptr) {
                ptr->statsType[Stats::ATK_P][AType::NONE] += 48.0 + 16 * superimpose;
                given->clear();
            }));

            afterActionList.push_back(TriggerByActionFunc(PRIORITY_IMMEDIATELY, [ptr,redoubt,heal,dmg,summonDmg,given](shared_ptr<ActionData> &act) {
                AllyActionData *allyData = act->castToAllyActionData();
                if(!allyData||!allyData->isSameAction(ptr,AType::ULT))return;
                // ฮีลทุกคน + ฮีลเพิ่มให้ตัวที่ HP ต่ำสุด
                AllyUnit *lowest = nullptr;
                for(auto &each : allyList){
                    if(!each->isTargetable())continue;
                    if(!lowest || each->currentHP/each->totalHP < lowest->currentHP/lowest->totalHP)lowest = each;
                }
                for(auto &each : allyList){
                    if(each->isTargetable())ptr->restoreHP(each,HealSrc(HealSrcType::ATK,heal));
                }
                if(lowest)ptr->restoreHP(lowest,HealSrc(HealSrcType::ATK,heal));
                // Redoubt 3 เทิร์น: DMG +X% (+Y% ถ้ามี summon)
                for(auto &each : allyList){
                    if(!each->isExisted())continue;
                    double value = dmg;
                    CharUnit *c = dynamic_cast<CharUnit*>(each);
                    if(c && c->isAllyHaveSummon())value += summonDmg;
                    if(each->getBuffCheck(redoubt)){
                        buffSingle(each,{{Stats::DMG,AType::NONE,value-(*given)[each]}},redoubt,3);
                    }else{
                        buffSingle(each,{{Stats::DMG,AType::NONE,value}},redoubt,3);
                    }
                    (*given)[each] = value;
                }
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [redoubt,given](CharUnit *ptr) {
                AllyUnit *ally = turn->canCastToAllyUnit();
                if(!ally)return;
                if(isBuffEnd(ally,redoubt)){
                    buffSingle(ally,{{Stats::DMG,AType::NONE,-(*given)[ally]}});
                    (*given)[ally] = 0;
                }
            }));

            allyDeathList.push_back(TriggerAllyDeath(PRIORITY_IMMEDIATELY, [redoubt,given](AllyUnit* target) {
                if(isBuffGoneByDeath(target,redoubt)){
                    buffSingle(target,{{Stats::DMG,AType::NONE,-(*given)[target]}});
                    (*given)[target] = 0;
                }
            }));
        };
    }
}
