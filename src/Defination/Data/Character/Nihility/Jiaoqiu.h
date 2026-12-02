#include "../include.h"

// Jiaoqiu (ID 1218) · 5★ Fire Nihility · kit from gachabase beta page (2026-12-02)
// Ashen Roast: enemy stack (cap 5, E6: 9), 2 turns, DMG taken 15% at 1 stack +5% each after,
//              counts as Burn (Fire DoT 180% ATK, E2 +300%) · stack kept in enemy->stack[ASHEN]
// Zone (Ult): 3 turns (ends at the start of Jiaoqiu's 3rd turn after the Ult) · enemies take +15% Ult DMG
//              enemy takes action inside Zone -> 60% base chance +1 Ashen Roast (max 6 times per Ult)
namespace Jiaoqiu{
    const string ASHEN = "Jiaoqiu Ashen Roast";
    const string ZONE = "Jiaoqiu Zone";
    const string ZONE_DEBUFF = "Jiaoqiu Zone Debuff";
    const string ZONE_COUNT = "Jiaoqiu Zone Count";
    const string ZONE_LUCK = "Jiaoqiu Zone Luck";

    // DMG taken from Ashen Roast at n stacks (Talent Lv.10)
    double ashenVul(int n){
        return n>0 ? 10.0 + 5.0*n : 0.0;
    }

    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        CharUnit *ptr = setCharBasicStats(98,100,100,eidolon,ElementType::FIRE,Path::NIHILITY,"Jiaoqiu",UnitType::STANDARD);
        AllyUnit *jq = ptr;
        ptr->setAllyBaseStats(1358,601,509);

        //substats
        ptr->pushSubstats(Stats::ATK_P);
        ptr->setTotalSubstats(25);
        ptr->setSpeedRequire(134);
        // A4 ให้ ATK สูงสุดที่ EHR 140%
        ptr->setEhrRequire(140);
        ptr->setRelicMainStats(Stats::EHR,Stats::FLAT_SPD,Stats::DMG,Stats::ER);

        //func
        lc(ptr);
        Relic(ptr);
        Planar(ptr);

        #pragma region extra
        int ashenCap = (eidolon>=6) ? 9 : 5;

        // ตั้งจำนวน Ashen Roast ของศัตรูเป็น n (ปรับ DMG taken / Burn / E1 / E6 ตามส่วนต่าง)
        // เพิ่ม stack -> นับเป็นการติดดีบัฟ (ยิง event) · ลดเป็น 0 -> ถอนดีบัฟเงียบๆ
        function<void(Enemy *e,int n)> setAshen = [ptr,jq,ashenCap](Enemy *e,int n){
            n = max(0,min(ashenCap,n));
            int cur = e->getStack(ASHEN);
            if(n>cur){
                calDebuffStack(jq,e,ASHEN,n-cur,ashenCap);
            }else if(n<cur){
                e->addStack(ASHEN,n-cur);
                if(n==0)e->addTotalDebuff(-1);
            }else return;

            if(cur==0&&n>0)e->changeDotType(DotType::BURN,1);
            else if(cur>0&&n==0)e->changeDotType(DotType::BURN,-1);

            debuffSingle(e,{{Stats::VUL,AType::NONE,ashenVul(n)-ashenVul(cur)}});
            // E1: ฝั่งเราทำดาเมจใส่ศัตรูที่ติด Ashen Roast +40%
            if(ptr->eidolon>=1){
                if(cur==0&&n>0)debuffSingle(e,{{Stats::DMG,AType::NONE,40}});
                else if(cur>0&&n==0)debuffSingle(e,{{Stats::DMG,AType::NONE,-40}});
            }
            // E6: All-Type RES -3% ต่อ stack
            if(ptr->eidolon>=6)debuffSingle(e,{{Stats::RESPEN,AType::NONE,3.0*(n-cur)}});
        };

        // เพิ่ม Ashen Roast + รีเฟรชเวลา 2 เทิร์น (ถึงเพดานแล้วก็ยังนับว่าติดดีบัฟ)
        function<void(Enemy *e,int add)> addAshen = [jq,setAshen,ashenCap](Enemy *e,int add){
            int cur = e->getStack(ASHEN);
            if(cur+add>ashenCap && cur>=ashenCap){
                calDebuffStack(jq,e,ASHEN,0,ashenCap);
            }else{
                setAshen(e,cur+add);
            }
            extendDebuff(e,ASHEN,2);
        };

        // Talent: โดน BA / Skill / Ult -> +1 (E1: +2)
        function<void(vector<Enemy*> &targets)> talent = [ptr,addAshen](vector<Enemy*> &targets){
            int add = (ptr->eidolon>=1) ? 2 : 1;
            for(Enemy *e : targets)addAshen(e,add);
        };

        function<bool()> inZone = [jq](){
            return jq->getBuffCheck(ZONE);
        };

        // ดีบัฟของ Zone ที่ศัตรู (Ult DMG taken +15% · E4 ATK -15%) · ใส่ครั้งเดียวต่อ Zone
        function<void()> applyZoneDebuff = [ptr,jq](){
            for(auto &e : enemyList){
                if(!debuffMark(jq,e,ZONE_DEBUFF))continue;
                debuffSingle(e,{{Stats::VUL,AType::ULT,15}});
                if(ptr->eidolon>=4)e->statsType[Stats::ATK_REDUCE][AType::NONE] += 15;
            }
        };
        function<void()> endZone = [ptr,jq](){
            jq->setBuffCheck(ZONE,false);
            for(auto &e : enemyList){
                if(!e->getDebuff(ZONE_DEBUFF))continue;
                debuffRemove(e,ZONE_DEBUFF);
                debuffSingle(e,{{Stats::VUL,AType::ULT,-15}});
                if(ptr->eidolon>=4)e->statsType[Stats::ATK_REDUCE][AType::NONE] -= 15;
            }
            if(ptr->print)CharCmd::printUltEnd("Jiaoqiu");
        };
        #pragma endregion

        #pragma region Ability
        function<void()> ba = [ptr,jq,talent]() {
            genSkillPoint(jq,1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::BA,ptr,TraceType::SINGLE,"Jiaoqiu BA",
            [ptr,talent](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,20);
                attack(act);
                talent(act->targetList);
            });
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,100,10));
            act->addToActionBar();
        };

        // Skill: Blast 150% / 90% · เป้าหลักได้ Ashen Roast เพิ่มอีก 1 (ไม่ใช่ Talent -> E1 ไม่บวก)
        function<void()> skill = [ptr,jq,talent,addAshen]() {
            genSkillPoint(jq,-1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::SKILL,ptr,TraceType::BLAST,"Jiaoqiu Skill",
            [ptr,talent,addAshen](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,30);
                attack(act);
                for(Enemy *e : act->targetList){
                    if(e->targetType==EnemyType::MAIN)addAshen(e,1);
                }
                talent(act->targetList);
            });
            act->addDamageIns(
                DmgSrc(DmgSrcType::ATK,150,20),
                DmgSrc(DmgSrcType::ATK,90,10)
            );
            act->addToActionBar();
        };
        #pragma endregion

        ptr->turnFunc = [ptr,ba,skill]() {
            if(sp>spSafety)skill();
            else ba();
        };

        ptr->addUltCondition([ptr]() -> bool {
            return true;
        });

        // Ult: ตั้ง Ashen Roast ทุกศัตรูเท่าค่าสูงสุดในสนาม -> กาง Zone (รีเซ็ตจำนวนครั้ง) -> AoE 100%
        ultimateList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [jq,talent,setAshen,applyZoneDebuff](CharUnit *ptr) {
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::ULT,ptr,TraceType::AOE,"Jiaoqiu Ult",
            [ptr,jq,talent,setAshen,applyZoneDebuff](shared_ptr<AllyAttackAction> &act){
                if(ptr->print)CharCmd::printUltStart("Jiaoqiu");
                int highest = 0;
                for(auto &e : enemyList)highest = max(highest,e->getStack(ASHEN));
                for(auto &e : enemyList){
                    if(e->getStack(ASHEN)>=highest)continue;
                    setAshen(e,highest);
                    extendDebuff(e,ASHEN,2);
                }
                isHaveToAddBuff(jq,ZONE,3);
                jq->setStack(ZONE_COUNT,6);
                applyZoneDebuff();
                increaseEnergy(ptr,5);
                attack(act);
                talent(act->targetList);
            });
            act->addDamageIns(
                DmgSrc(DmgSrcType::ATK,100,20),
                DmgSrc(DmgSrcType::ATK,100,20),
                DmgSrc(DmgSrcType::ATK,100,20)
            );
            act->addToActionBar();
            dealDamage();
        }));

        resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            ptr->statsEachElement[Stats::DMG][ElementType::FIRE][AType::NONE] += 14.4;
            ptr->statsType[Stats::EHR][AType::NONE] += 28;
            ptr->atvStats->flatSpeed += 5;

            // relic

            // substats

            // eidolon: ไม่ใส่ E3/E5 (ตัว 5★ ใช้เลเวลสกิลพื้นฐาน)
        }));

        // A4: EHR ส่วนที่เกิน 80% ทุก 15% -> ATK +60% (สูงสุด 240%) · คิดหลังเติม substat ตาม EHR require แล้ว
        tuneStatsList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            double over = ptr->statsType[Stats::EHR][AType::NONE] - 80;
            int step = (over>0) ? min(4,(int)floor(over/15 + 1e-9)) : 0;
            ptr->statsType[Stats::ATK_P][AType::NONE] += 60.0*step;
        }));

        startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [jq,addAshen](CharUnit *ptr) {
            jq->setBuffCheck(ZONE,false);
            jq->setStack(ZONE_COUNT,0);
            ptr->buffNote[ZONE_LUCK] = 0;
            // A2: เริ่มต่อสู้ Energy +15
            increaseEnergy(ptr,15);
            // Technique: AoE 100% ATK + Ashen Roast 1 stack
            if(ptr->technique){
                shared_ptr<AllyAttackAction> act =
                make_shared<AllyAttackAction>(AType::TECHNIQUE,ptr,TraceType::AOE,"Jiaoqiu Tech",
                [ptr,addAshen](shared_ptr<AllyAttackAction> &act){
                    attack(act);
                    for(Enemy *e : act->targetList)addAshen(e,1);
                });
                act->addDamageIns(
                    DmgSrc(DmgSrcType::ATK,100,20),
                    DmgSrc(DmgSrcType::ATK,100,20),
                    DmgSrc(DmgSrcType::ATK,100,20)
                );
                act->addToActionBar();
                dealDamage();
            }
        }));

        beforeTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [jq,inZone,endZone,addAshen](CharUnit *ptr) {
            // Zone ลดเวลาตอนต้นเทิร์นของ Jiaoqiu
            if(turn->isSameUnit(ptr)){
                if(inZone()&&isBuffEnd(jq,ZONE))endZone();
                return;
            }
            // Zone: ศัตรูเริ่มแอคชั่น -> 60% base chance +1 Ashen Roast (สูงสุด 6 ครั้งต่อ Ult, ศัตรูละ 1 ครั้งต่อเทิร์น)
            // โอกาสจริง = 60% x (1+EHR) x (1-Effect RES) · สะสมโอกาสแบบค่าเฉลี่ย ครบ 1 จึงติด
            Enemy *e = turn->canCastToEnemy();
            if(!e||!inZone()||jq->getStack(ZONE_COUNT)<=0)return;
            double chance = 0.6*(1 + ptr->statsType[Stats::EHR][AType::NONE]/100)*(1 - enemyEffectRes/100);
            ptr->buffNote[ZONE_LUCK] += min(1.0,max(0.0,chance));
            if(ptr->buffNote[ZONE_LUCK] < 1 - 1e-9)return;
            ptr->buffNote[ZONE_LUCK] -= 1;
            jq->addStack(ZONE_COUNT,-1);
            addAshen(e,1);
        }));

        // Ashen Roast หมดเวลาตอนจบเทิร์นของศัตรู
        afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [setAshen](CharUnit *ptr) {
            Enemy *e = turn->canCastToEnemy();
            if(!e||e->getStack(ASHEN)<=0)return;
            if(e->atvStats->turnCnt==e->debuffEnd[ASHEN])setAshen(e,0);
        }));

        // Ashen Roast = Burn: Fire DoT 180% ATK (E2: +300%)
        dotList.push_back(TriggerDotFunc(PRIORITY_ACTTACK, [ptr](Enemy* target, double dotRatio, DotType dotType) {
            if(target->getStack(ASHEN)<=0)return;
            if(dotType != DotType::GENERAL && dotType != DotType::BURN)return;
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::BURN,ptr,TraceType::SINGLE,"Jiaoqiu Burn");
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,(ptr->eidolon>=2) ? 480 : 180),target);
            act->multiplyDmg(dotRatio);
            attack(act);
        }));

        // ไม่ได้ทำ: A6 (ศัตรูเข้าต่อสู้ใหม่ระหว่าง Zone) และ E6 ย้าย stack ตอนศัตรูตาย
        // เพราะใน sim ศัตรูชุดเดิมอยู่ตลอดทุก wave และไม่มีศัตรูตาย
    }
}
