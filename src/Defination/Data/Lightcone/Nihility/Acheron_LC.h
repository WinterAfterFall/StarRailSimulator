#include "../include.h"
namespace Nihility_Lightcone{
    // Along the Passing Shore (Acheron signature)
    function<void(CharUnit *ptr)> Acheron_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1058,635,396);
            ptr->lightCone.name = "Acheron_LC";

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CD][AType::NONE] += 30 + 6 * superimpose;
                // Mirage Fizzle: DMG +24% to Fizzled targets, Ultimate DMG a further +24% (S1)
                // every target she hits gets Fizzle on that hit -> treated as always on
                ptr->statsType[Stats::DMG][AType::NONE] += 20 + 4 * superimpose;
                ptr->statsType[Stats::DMG][AType::ULT] += 20 + 4 * superimpose;
            }));

            // hit -> Mirage Fizzle (debuff, 1 turn) on each target, once per attack
            afterAttackList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr)return;
                for(auto &e : act->targetList)debuffApply(ptr,e,"Mirage Fizzle",1);
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
                Enemy *enemy = turn->canCastToEnemy();
                if(!enemy)return;
                isDebuffEnd(enemy,"Mirage Fizzle");
            }));
        };
    }
}
