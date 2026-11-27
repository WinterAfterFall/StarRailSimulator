#include "../include.h"
namespace Nihility_Lightcone{
    // Reforged in Hellfire (Mortenax Blade signature)
    function<void(CharUnit *ptr)> MortenaxBlade_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1375,423,463);
            ptr->lightCone.name = "MortenaxBlade_LC";
            double purgatory = 22.5 + 7.5 * superimpose; // 30 / 37.5 / 45 / 52.5 / 60

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::HP_P][AType::NONE] += 22.5 + 7.5 * superimpose;
                ptr->stack["Reforged Energy"] = 0;
                ptr->stack["Reforged Wearer CD"] = 0;
            }));

            // wearer's turn start: fixed 20 Energy, once per wave
            startWaveList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
                ptr->stack["Reforged Energy"] = 0;
            }));
            beforeTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
                if(!turn->isSameUnit(ptr))return;
                if(ptr->stack["Reforged Energy"])return;
                ptr->stack["Reforged Energy"] = 1;
                increaseEnergy(ptr,0,20);
            }));

            // after a Skill attack: targets get Purgatory (2 turns) -> they take CRIT DMG +X% from everyone,
            // and +X% more from the wearer (wearer-only part tied to the main target's Purgatory)
            afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr,purgatory](shared_ptr<AllyAttackAction> &act) {
                if(!act->isSameAction(ptr,AType::SKILL))return;
                for(auto &e : act->targetList){
                    debuffSingleApply(ptr,e,{{Stats::CD,AType::NONE,purgatory}},"Purgatory",2);
                    if(e->targetType==EnemyType::MAIN && !ptr->stack["Reforged Wearer CD"]){
                        ptr->stack["Reforged Wearer CD"] = 1;
                        buffSingle(ptr,{{Stats::CD,AType::NONE,purgatory}});
                    }
                }
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [purgatory](CharUnit *ptr) {
                Enemy *enemy = turn->canCastToEnemy();
                if(!enemy)return;
                if(isDebuffEnd(enemy,"Purgatory")){
                    debuffSingle(enemy,{{Stats::CD,AType::NONE,-purgatory}});
                    if(enemy->targetType==EnemyType::MAIN && ptr->stack["Reforged Wearer CD"]){
                        ptr->stack["Reforged Wearer CD"] = 0;
                        buffSingle(ptr,{{Stats::CD,AType::NONE,-purgatory}});
                    }
                }
            }));
        };
    }
}
