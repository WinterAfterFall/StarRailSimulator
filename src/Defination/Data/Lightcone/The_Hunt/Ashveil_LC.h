#include "../include.h"
namespace Hunt_Lightcone{
    // The Finale of a Lie (Ashveil signature)
    function<void(CharUnit *ptr)> Ashveil_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(846,635,529);
            ptr->lightCone.name = "Ashveil_LC";
            static const double VUL[6] = {0,20,22,25,27,30};
            const string UMBRA = "Umbra Devourer";
            const string CNT = "Umbra Devourer FuA Count";

            // gain (or refresh) Umbra Devourer: ATK +40% and all enemies take +20% DMG for 3 turns (S1)
            function<void()> umbra = [ptr,superimpose,UMBRA](){
                if(!ptr->buffCheck[UMBRA])debuffAllEnemy({{Stats::VUL,AType::NONE,VUL[superimpose]}});
                buffSingle(ptr,{{Stats::ATK_P,AType::NONE,30.0+10*superimpose}},UMBRA,3);
            };

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,CNT](CharUnit *ptr) {
                ptr->statsType[Stats::CR][AType::NONE] += 15 + 3 * superimpose;
                ptr->stack[CNT] = 0;
            }));
            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [umbra](CharUnit *ptr) {
                umbra();
            }));
            // every 4 Follow-Up ATKs by the wearer -> Umbra Devourer
            afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr,umbra,CNT](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr||!act->isSameAction(AType::FUA))return;
                if(++ptr->stack[CNT]>=4){
                    ptr->stack[CNT] = 0;
                    umbra();
                }
            }));
            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,UMBRA](CharUnit *ptr) {
                if(isBuffEnd(ptr,UMBRA)){
                    buffSingle(ptr,{{Stats::ATK_P,AType::NONE,-(30.0+10*superimpose)}});
                    debuffAllEnemy({{Stats::VUL,AType::NONE,-VUL[superimpose]}});
                }
            }));
        };
    }
}
