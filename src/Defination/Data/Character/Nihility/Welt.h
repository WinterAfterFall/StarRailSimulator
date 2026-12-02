#include "../include.h"

// Welt (ID 1004) · 5★ Imaginary Nihility · kit rework จากหน้า beta gachabase (2026-12-03)
// Weightless (Ult, 2 turns): DEF -40% · SPD -5% · โดนโจมตี -> แอคชั่นถอย 4% (8 ครั้งต่อเทิร์นของศัตรูตัวนั้น)
// Slowed = ติด Slow / Imprison / Weightless ของ Welt หรือ SPD สุทธิของศัตรูติดลบ
// โอกาสติดดีบัฟ (Slow 75%, Imprison 100%) ถือว่าติดเสมอ
namespace Welt{
    const string SLOW = "Welt Slow";
    const string IMPRISON = "Welt Imprison";
    const string WEIGHTLESS = "Welt Weightless";
    const string WEIGHTLESS_HIT = "Welt Weightless Hit";
    const string A2 = "Welt Retribution";

    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        CharUnit *ptr = setCharBasicStats(102,120,120,eidolon,ElementType::IMAGINARY,Path::NIHILITY,"Welt",UnitType::STANDARD);
        AllyUnit *welt = ptr;
        ptr->setAllyBaseStats(1125,620,509);

        //substats
        ptr->pushSubstats(Stats::CD);
        ptr->pushSubstats(Stats::CR);
        ptr->pushSubstats(Stats::ATK_P);
        ptr->setTotalSubstats(25);
        ptr->setApplyBaseChance(100);
        // A6 ให้ ATK สูงสุดที่ EHR 80%
        ptr->setEhrRequire(80);
        ptr->setRelicMainStats(Stats::CR,Stats::FLAT_SPD,Stats::DMG,Stats::ATK_P);

        //func
        lc(ptr);
        Relic(ptr);
        Planar(ptr);

        #pragma region extra
        function<bool(Enemy *e)> isSlowed = [](Enemy *e){
            return e->getDebuff(SLOW)||e->getDebuff(IMPRISON)||e->getDebuff(WEIGHTLESS)||e->atvStats->speedPercent<0;
        };

        // Skill: SPD -10% 2 เทิร์น
        function<void(Enemy *e)> slow = [welt](Enemy *e){
            debuffSingleApply(welt,e,{{Stats::SPD_P,AType::NONE,-10}},SLOW,2);
        };
        // Imprison 1 เทิร์น: แอคชั่นถอย X% · SPD -10%
        function<void(Enemy *e,double delay)> imprison = [welt](Enemy *e,double delay){
            debuffSingleApply(welt,e,{{Stats::SPD_P,AType::NONE,-10}},IMPRISON,1);
            actionForward(e->atvStats.get(),-delay);
        };
        // Weightless 2 เทิร์น (Talent: DEF -40% · SPD -5% · E4: RES -30%)
        function<void(Enemy *e)> weightless = [ptr,welt](Enemy *e){
            if(ptr->eidolon>=4)debuffSingleApply(welt,e,{{Stats::DEF_SHRED,AType::NONE,40},{Stats::SPD_P,AType::NONE,-5},{Stats::RESPEN,AType::NONE,30}},WEIGHTLESS,2);
            else debuffSingleApply(welt,e,{{Stats::DEF_SHRED,AType::NONE,40},{Stats::SPD_P,AType::NONE,-5}},WEIGHTLESS,2);
        };

        function<void(Enemy *e,double mult,string name)> additional = [ptr](Enemy *e,double mult,string name){
            shared_ptr<AllyAttackAction> add =
            make_shared<AllyAttackAction>(AType::ADDTIONAL,ptr,TraceType::SINGLE,name);
            add->addDamageIns(DmgSrc(DmgSrcType::ATK,mult),e);
            attack(add);
        };

        // Talent: ตีศัตรูที่ Slowed อยู่แล้ว -> Additional DMG 100% ATK (E2: Energy +3)
        function<void(vector<Enemy*> &slowed)> talent = [ptr,additional](vector<Enemy*> &slowed){
            for(Enemy *e : slowed){
                additional(e,100,"Welt Talent");
                if(ptr->eidolon>=2)increaseEnergy(ptr,3);
            }
        };

        // E6: Skill / Ult ตีเป้าที่ Slowed -> CRIT Rate +30% · CRIT DMG +60% (ดูจากเป้าหลัก)
        function<void(double sign)> e6Buff = [ptr](double sign){
            ptr->statsType[Stats::CR][AType::NONE] += 30*sign;
            ptr->statsType[Stats::CD][AType::NONE] += 60*sign;
        };
        function<Enemy*()> mainEnemy = [](){
            for(int i=1;i<=totalEnemy;i++)
                if(enemyUnit[i]->targetType==EnemyType::MAIN)return enemyUnit[i].get();
            return enemyUnit[1].get();
        };
        #pragma endregion

        #pragma region Ability
        function<void()> ba = [ptr,welt,isSlowed,talent,additional]() {
            genSkillPoint(welt,1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::BA,ptr,TraceType::SINGLE,"Welt BA",
            [ptr,isSlowed,talent,additional](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,20);
                vector<Enemy*> slowed;
                for(Enemy *e : act->targetList)if(isSlowed(e))slowed.push_back(e);
                attack(act);
                // A4: Additional DMG 80% ของตัวคูณ BA
                for(Enemy *e : act->targetList)additional(e,80,"Welt A4");
                talent(slowed);
            });
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,100,10));
            act->addToActionBar();
        };

        // Skill: Bounce 72% x5 (เป้าหลัก 1 + สุ่ม 4) · Slow
        function<void()> skill = [ptr,welt,isSlowed,slow,talent,additional,e6Buff,mainEnemy]() {
            genSkillPoint(welt,-1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::SKILL,ptr,TraceType::BOUNCE,"Welt Skill",
            [ptr,isSlowed,slow,talent,additional,e6Buff,mainEnemy](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,30);
                vector<Enemy*> slowed, weightless;
                for(Enemy *e : act->targetList){
                    if(isSlowed(e))slowed.push_back(e);
                    if(e->getDebuff(WEIGHTLESS))weightless.push_back(e);
                }
                Enemy *m = mainEnemy();
                bool e6 = ptr->eidolon>=6 && isSlowed(m);
                if(e6)e6Buff(1);
                attack(act);
                if(e6)e6Buff(-1);
                for(Enemy *e : act->targetList)slow(e);
                // A4: Additional DMG 120% ของตัวคูณ Skill ที่เป้าหลัก
                additional(m,72*1.2,"Welt A4");
                // E1: Additional DMG 40% ของตัวคูณ Ult ต่อเป้าที่ Weightless
                if(ptr->eidolon>=1)for(Enemy *e : weightless)additional(e,150*0.4,"Welt E1");
                talent(slowed);
            });
            act->addEnemyBounce(DmgSrc(DmgSrcType::ATK,72,10),5);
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

        // Ult: AoE 150% · Imprison 1 เทิร์น (ถอย 12%) · จากนั้น Weightless ทุกศัตรู
        ultimateList.push_back(TriggerByYourSelfFunc(PRIORITY_BUFF, ptr, [isSlowed,imprison,weightless,talent,additional,e6Buff,mainEnemy](CharUnit *ptr) {
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::ULT,ptr,TraceType::AOE,"Welt Ult",
            [ptr,isSlowed,imprison,weightless,talent,additional,e6Buff,mainEnemy](shared_ptr<AllyAttackAction> &act){
                if(ptr->print)CharCmd::printUltStart("Welt");
                vector<Enemy*> slowed, wl;
                for(Enemy *e : act->targetList){
                    if(isSlowed(e))slowed.push_back(e);
                    if(e->getDebuff(WEIGHTLESS))wl.push_back(e);
                }
                bool e6 = ptr->eidolon>=6 && isSlowed(mainEnemy());
                // A6: Ult คืน Energy +5 เพิ่ม
                increaseEnergy(ptr,10);
                if(e6)e6Buff(1);
                attack(act);
                if(e6)e6Buff(-1);
                for(Enemy *e : act->targetList)imprison(e,12);
                for(auto &e : enemyList)weightless(e);
                if(ptr->eidolon>=1)for(Enemy *e : wl)additional(e,150*0.4,"Welt E1");
                talent(slowed);
            });
            act->addDamageIns(
                DmgSrc(DmgSrcType::ATK,150,20),
                DmgSrc(DmgSrcType::ATK,150,20),
                DmgSrc(DmgSrcType::ATK,150,20)
            );
            act->addToActionBar();
            dealDamage();
        }));

        resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            ptr->statsEachElement[Stats::DMG][ElementType::IMAGINARY][AType::NONE] += 14.4;
            ptr->statsType[Stats::EHR][AType::NONE] += 28;
            ptr->statsType[Stats::RES][AType::NONE] += 10;

            // relic

            // substats

            // eidolon: ไม่ใส่ E3/E5 (ตัว 5★ ใช้เลเวลสกิลพื้นฐาน)
        }));

        // A6: EHR ส่วนที่เกิน 40% ทุก 10% -> ATK +20% (สูงสุด 80%)
        tuneStatsList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            double over = ptr->statsType[Stats::EHR][AType::NONE] - 40;
            int step = (over>0) ? min(4,(int)floor(over/10 + 1e-9)) : 0;
            ptr->statsType[Stats::ATK_P][AType::NONE] += 20.0*step;
        }));

        startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [imprison](CharUnit *ptr) {
            // A2: เริ่มต่อสู้ Energy +30
            increaseEnergy(ptr,30);
            // Technique: Imprison ทุกศัตรู 1 เทิร์น (ถอย 20%)
            if(ptr->technique){
                for(auto &e : enemyList)imprison(e,20);
            }
        }));

        // A2: ฝั่งเราตีศัตรูที่ Weightless -> DMG +10% ต่อ stack (สูงสุด 10) 2 เทิร์นของผู้ตี
        beforeAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [](shared_ptr<AllyAttackAction> &act) {
            if(act->isSameAction(AType::ADDTIONAL)||act->isSameAction(AType::DOT)||act->isSameAction(AType::BREAK))return;
            bool hit = false;
            for(Enemy *e : act->targetList)if(e->getDebuff(WEIGHTLESS))hit = true;
            if(!hit)return;
            buffStackSingle(act->attacker,{{Stats::DMG,AType::NONE,10}},1,10,A2,2);
        }));

        // Weightless: โดนโจมตี -> แอคชั่นถอย 4% (8 ครั้งต่อเป้าต่อเทิร์นของเป้า)
        afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [](shared_ptr<AllyAttackAction> &act) {
            if(act->isSameAction(AType::ADDTIONAL)||act->isSameAction(AType::DOT)||act->isSameAction(AType::BREAK))return;
            for(Enemy *e : act->targetList){
                if(!e->getDebuff(WEIGHTLESS)||e->getStack(WEIGHTLESS_HIT)>=8)continue;
                e->addStack(WEIGHTLESS_HIT,1);
                actionForward(e->atvStats.get(),-4);
            }
        }));

        beforeTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            Enemy *e = turn->canCastToEnemy();
            if(e)e->setStack(WEIGHTLESS_HIT,0);
        }));

        afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            Enemy *e = turn->canCastToEnemy();
            if(e){
                if(isDebuffEnd(e,SLOW))debuffSingle(e,{{Stats::SPD_P,AType::NONE,10}});
                if(isDebuffEnd(e,IMPRISON))debuffSingle(e,{{Stats::SPD_P,AType::NONE,10}});
                if(isDebuffEnd(e,WEIGHTLESS)){
                    debuffSingle(e,{{Stats::DEF_SHRED,AType::NONE,-40},{Stats::SPD_P,AType::NONE,5}});
                    if(ptr->eidolon>=4)debuffSingle(e,{{Stats::RESPEN,AType::NONE,-30}});
                }
                return;
            }
            AllyUnit *ally = turn->canCastToAllyUnit();
            if(ally && ally->getStack(A2)>0 && isBuffEnd(ally,A2)){
                buffSingle(ally,{{Stats::DMG,AType::NONE,-10.0*ally->getStack(A2)}});
                ally->setStack(A2,0);
            }
        }));
    }
}
