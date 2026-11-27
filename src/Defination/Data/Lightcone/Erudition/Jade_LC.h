#include "../include.h"
namespace Erudition_Lightcone{
    // Yet Hope Is Priceless (Jade signature)
    function<void(CharUnit *ptr)> Jade_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(952,582,529);
            ptr->lightCone.name = "Jade_LC";
            double fuaPerStack = 10 + 2 * superimpose;
            double defIgnore = 16 + 4 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CR][AType::NONE] += 13 + 3 * superimpose;
                ptr->buffNote["Jade_LC FuA"] = 0;
            }));

            // Every 20% CRIT DMG over 120% -> Follow-Up ATK DMG +X% (max 4 stacks) · uses current CRIT DMG at each attack
            beforeAttackList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_BUFF, [ptr,fuaPerStack](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr)return;
                if(ptr->buffNote["Jade_LC FuA"]!=0)return; // already applied (nested attack e.g. Break) -> don't stack
                int stacks = (int)((calculateCritdamOnStats(ptr) - 120) / 20);
                stacks = max(0, min(4, stacks));
                ptr->buffNote["Jade_LC FuA"] = fuaPerStack * stacks;
                ptr->statsType[Stats::DMG][AType::FUA] += ptr->buffNote["Jade_LC FuA"];
            }));
            afterAttackList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr)return;
                ptr->statsType[Stats::DMG][AType::FUA] -= ptr->buffNote["Jade_LC FuA"];
                ptr->buffNote["Jade_LC FuA"] = 0;
            }));

            // Battle start / after Basic ATK -> Ultimate and Follow-Up ATK ignore X% DEF for 2 turns
            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [defIgnore](CharUnit *ptr) {
                buffSingle(ptr,{{Stats::DEF_SHRED,AType::ULT,defIgnore},{Stats::DEF_SHRED,AType::FUA,defIgnore}},"Jade_LC DEF",2);
            }));
            afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr,defIgnore](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr || !act->isSameAction(AType::BA))return;
                buffSingle(ptr,{{Stats::DEF_SHRED,AType::ULT,defIgnore},{Stats::DEF_SHRED,AType::FUA,defIgnore}},"Jade_LC DEF",2);
            }));
            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [defIgnore](CharUnit *ptr) {
                if(isBuffEnd(ptr,"Jade_LC DEF"))
                    buffSingle(ptr,{{Stats::DEF_SHRED,AType::ULT,-defIgnore},{Stats::DEF_SHRED,AType::FUA,-defIgnore}});
            }));
        };
    }
}
