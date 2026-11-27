#include "../include.h"
namespace Destruction_Lightcone{
    // I Am As You Behold (Gilgamesh signature)
    function<void(CharUnit *ptr)> Gilgamesh_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(952,635,463);
            ptr->lightCone.name = "Gilgamesh_LC";
            double kingCD = 18 + 6 * superimpose;

            // King's Entertainment (3 turns of the wearer): all allies CRIT DMG +X% · refresh, no stacking
            auto giveKing = [ptr,kingCD](){
                if(!ptr->stack["King's Entertainment"]){
                    ptr->stack["King's Entertainment"] = 1;
                    buffAllAlly({{Stats::CD,AType::NONE,kingCD}});
                }
                extendBuffTime(ptr,"King's Entertainment",3);
            };

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::ATK_P][AType::NONE] += 15 + 3 * superimpose;
                ptr->energyRecharge += 7.5 + 2.5 * superimpose;
                // Ultimate DMG +X% per Energy consumed (cost is fixed -> constant)
                ptr->statsType[Stats::DMG][AType::ULT] += min(ptr->ultCost * (0.15 + 0.05 * superimpose), 54.0 + 18 * superimpose);
                ptr->stack["King's Entertainment"] = 0;
            }));

            startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [giveKing](CharUnit *ptr) {
                giveKing();
            }));
            whenUseUltList.push_back(TriggerByAllyFunc(PRIORITY_IMMEDIATELY,[ptr,giveKing](CharUnit *ally){
                if(ally->isSameOwner(ptr))giveKing();
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [kingCD](CharUnit *ptr) {
                if(ptr->stack["King's Entertainment"] && isBuffEnd(ptr,"King's Entertainment")){
                    ptr->stack["King's Entertainment"] = 0;
                    buffAllAlly({{Stats::CD,AType::NONE,-kingCD}});
                }
            }));
        };
    }
}
