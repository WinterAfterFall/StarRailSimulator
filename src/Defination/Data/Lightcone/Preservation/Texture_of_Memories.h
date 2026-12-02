#include "../include.h"
namespace Preservation_Lightcone{
    // Texture of Memories (4★)
    // ไม่มีระบบ Shield ใน sim -> "มี Shield" = สถานะ 2 เทิร์นของผู้สวม (ไม่ดูดดาเมจ) ระหว่างนั้น DMG taken ลดลง
    function<void(CharUnit *ptr)> Texture_of_Memories(int superimpose){
        return [=](CharUnit *ptr) {
            ptr->setAllyBaseStats(1058,423,529);
            ptr->lightCone.name = "Texture of Memories";
            string shield = ptr->getName() + " Texture Shield";
            string cooldown = ptr->getName() + " Texture CD";
            double reduce = 9.0 + 3 * superimpose;

            resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [superimpose,cooldown](CharUnit *ptr) {
                ptr->statsType[Stats::RES][AType::NONE] += 6.0 + 2 * superimpose;
                ptr->buffNote[cooldown] = -100;
            }));

            enemyHitList.push_back(TriggerByEnemyHit(PRIORITY_ACTTACK,[ptr,shield,cooldown,reduce](Enemy *attacker,vector<AllyUnit*> target){
                bool hit = false;
                for(AllyUnit *e : target)if(e==ptr)hit = true;
                if(!hit)return;
                if(ptr->getBuffCheck(shield))return;
                // ได้ Shield ได้ 1 ครั้งทุก 3 เทิร์น (นับเทิร์นของผู้สวม)
                if(ptr->atvStats->turnCnt < ptr->buffNote[cooldown] + 3)return;
                ptr->buffNote[cooldown] = ptr->atvStats->turnCnt;
                buffSingle(ptr,{{Stats::DMG_REDUCE,AType::NONE,reduce}},shield,2);
            }));

            afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [shield,reduce](CharUnit *ptr) {
                if(!turn->isSameUnit(ptr))return;
                if(isBuffEnd(ptr,shield))buffSingle(ptr,{{Stats::DMG_REDUCE,AType::NONE,-reduce}});
            }));
        };
    }
}
