#include "../include.h"
namespace Remembrance_Lightcone{
    // This Love, Forever (Cyrene signature)
    // Blank / Verse ไม่มีระยะเวลาใน kit -> ได้แล้วอยู่ทั้งการต่อสู้
    function<void(CharUnit *ptr)> Cyrene_LC(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1270,476,463);
            ptr->lightCone.name = "Cyrene_LC";
            string blank = ptr->getName() + " Blank";
            string verse = ptr->getName() + " Verse";
            double blankVul = 8.0 + 2 * superimpose;
            double verseCD = 13.0 + 3 * superimpose;
            double boost = (55.0 + 5 * superimpose) / 100;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,blank,verse](CharUnit *ptr) {
                ptr->atvStats->speedPercent += 15.0 + 3 * superimpose;
                ptr->setStack(blank,0);
                ptr->setStack(verse,0);
            }));

            // ค่าเต็มของแต่ละผล (ตอนมีทั้งสองอย่าง x(1+boost))
            auto blankValue = [ptr,blank,verse,blankVul,boost](){
                if(!ptr->getStack(blank))return 0.0;
                return ptr->getStack(verse) ? blankVul*(1+boost) : blankVul;
            };
            auto verseValue = [ptr,blank,verse,verseCD,boost](){
                if(!ptr->getStack(verse))return 0.0;
                return ptr->getStack(blank) ? verseCD*(1+boost) : verseCD;
            };

            beforeActionList.push_back(TriggerByActionFunc(PRIORITY_IMMEDIATELY, [ptr,blank,verse,blankValue,verseValue](shared_ptr<ActionData> &act) {
                AllyActionData *allyData = act->castToAllyActionData();
                if(!allyData)return;
                if(allyData->attacker->atvStats->side != Side::MEMOSPRITE
                    ||allyData->attacker->atvStats->num != ptr->atvStats->num
                    ||!allyData->isSameAction(AType::SKILL))return;
                bool onEnemy = dynamic_cast<AllyAttackAction*>(allyData) != nullptr;
                string gain = onEnemy ? verse : blank;
                if(ptr->getStack(gain))return;
                double oldBlank = blankValue(), oldVerse = verseValue();
                ptr->setStack(gain,1);
                double dBlank = blankValue() - oldBlank, dVerse = verseValue() - oldVerse;
                if(dBlank!=0)for(auto &e : enemyList)debuffSingle(e,{{Stats::VUL,AType::NONE,dBlank}});
                if(dVerse!=0)buffAllAlly({{Stats::CD,AType::NONE,dVerse}});
            }));
        };
    }
}
