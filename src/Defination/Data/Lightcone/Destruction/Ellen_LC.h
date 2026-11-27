#include "../include.h"
namespace Destruction_Lightcone{
    // No Shifts On Rainy Days (Ellen signature)
    function<void(CharUnit *ptr)> Ellen_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(952,582,529);
            ptr->lightCone.name = "Ellen_LC";
            const double snackTable[5] = {20,23,26,28,32};
            double snack = snackTable[max(1,min(5,superimpose))-1];
            double defIgnore = 10 + 2 * superimpose;

            // Good Mood (Snack + Iced Drink): BA / Ult ignore a further DEF%
            auto updateGoodMood = [ptr,defIgnore](){
                bool on = ptr->getBuffCheck("Snack") && ptr->getBuffCheck("Iced Drink");
                if(on == (bool)ptr->stack["Good Mood"])return;
                double v = on ? defIgnore : -defIgnore;
                ptr->stack["Good Mood"] = on;
                buffSingle(ptr,{{Stats::DEF_SHRED,AType::BA,v},{Stats::DEF_SHRED,AType::ULT,v}});
            };

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CD][AType::NONE] += 20 + 4 * superimpose;
                ptr->energyRecharge += 10 + 2 * superimpose;
                ptr->stack["Good Mood"] = 0;
            }));

            // Basic ATK -> Snack (2 turns): ATK +X%
            afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr,snack,updateGoodMood](shared_ptr<AllyAttackAction> &act) {
                if(!act->isSameAction(ptr,AType::BA))return;
                buffSingle(ptr,{{Stats::ATK_P,AType::NONE,snack}},"Snack",2);
                updateGoodMood();
            }));

            // Ultimate consuming >= 200 Energy -> Iced Drink (3 turns): BA / Ult ignore DEF%
            whenUseUltList.push_back(TriggerByAllyFunc(PRIORITY_IMMEDIATELY,[ptr,defIgnore,updateGoodMood](CharUnit *ally){
                if(!ally->isSameOwner(ptr) || ptr->ultCost < 200)return;
                buffSingle(ptr,{{Stats::DEF_SHRED,AType::BA,defIgnore},{Stats::DEF_SHRED,AType::ULT,defIgnore}},"Iced Drink",3);
                updateGoodMood();
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [snack,defIgnore,updateGoodMood](CharUnit *ptr) {
                if(isBuffEnd(ptr,"Snack"))
                    buffSingle(ptr,{{Stats::ATK_P,AType::NONE,-snack}});
                if(isBuffEnd(ptr,"Iced Drink"))
                    buffSingle(ptr,{{Stats::DEF_SHRED,AType::BA,-defIgnore},{Stats::DEF_SHRED,AType::ULT,-defIgnore}});
                updateGoodMood();
            }));
        };
    }
}
