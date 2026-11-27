#include "../include.h"
namespace Erudition_Lightcone{
    // Flickering Stars (Rin Tohsaka signature)
    function<void(CharUnit *ptr)> Flickering_Stars(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(846,635,529);
            ptr->lightCone.name = "Flickering_Stars";
            double defIgnore = 16 + 4 * superimpose;
            double skillDmg = 60 + 12 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose](CharUnit *ptr) {
                ptr->statsType[Stats::CR][AType::NONE] += 15 + 3 * superimpose;
                ptr->stack["Radiant Crown"] = 0;
                ptr->stack["Flickering SP"] = 0;
            }));

            // Skill Points consumed by allies are counted per turn
            beforeTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
                ptr->stack["Flickering SP"] = 0;
            }));

            // >= 4 SP consumed in one turn -> Radiant Crown (3 turns of the wearer): all allies ignore DEF%, wearer Skill DMG +X%
            skillPointList.push_back(TriggerSkillPointFunc(PRIORITY_IMMEDIATELY, [ptr,defIgnore,skillDmg](AllyUnit *spMaker, int spChange) {
                if(spChange>=0)return;
                ptr->stack["Flickering SP"] -= spChange;
                if(ptr->stack["Flickering SP"]<4)return;
                if(!ptr->stack["Radiant Crown"]){
                    ptr->stack["Radiant Crown"] = 1;
                    buffAllAlly({{Stats::DEF_SHRED,AType::NONE,defIgnore}});
                    buffSingle(ptr,{{Stats::DMG,AType::SKILL,skillDmg}});
                }
                extendBuffTime(ptr,"Radiant Crown",3);
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [defIgnore,skillDmg](CharUnit *ptr) {
                if(ptr->stack["Radiant Crown"] && isBuffEnd(ptr,"Radiant Crown")){
                    ptr->stack["Radiant Crown"] = 0;
                    buffAllAlly({{Stats::DEF_SHRED,AType::NONE,-defIgnore}});
                    buffSingle(ptr,{{Stats::DMG,AType::SKILL,-skillDmg}});
                }
            }));
        };
    }
}
