#include "../include.h"

// Acheron (ID 1308) · 5★ Lightning Nihility
// Slashed Dream (SD) is her "Energy": kept in stack[SD], max 9, not affected by ER (engine Energy is unused: max 0).
// Crimson Knot is tracked as one pool on the main target (every "most stacks" / "random enemy" target = main target).
namespace Acheron{
    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);
    void setupAE(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);
    void setupMain(bool affinitive,int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);

    const string SD = "Acheron Slashed Dream";
    const string KNOT = "Acheron Crimson Knot";
    const string QA = "Acheron Quadrivalent";
    const string IN_ULT = "Acheron In Ult";
    const string AE = "Acheron Affinitive";
    const string AE_USED = "Acheron AE Used";
    const string A6 = "Thunder Core";
    const string E1_ON = "Acheron E1 On";

    // selector "Acheron"
    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        setupMain(false,eidolon,lc,Relic,Planar);
    }
    // selector "AcheronAE": with the Affinitive Eidolon "A Glance Through Rime to Bone"
    void setupAE(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        setupMain(true,eidolon,lc,Relic,Planar);
    }

    Enemy* mainEnemy(){
        for(int i=1;i<=totalEnemy;i++)
            if(enemyUnit[i]->targetType==EnemyType::MAIN)return enemyUnit[i].get();
        return enemyUnit[1].get();
    }

    void setupMain(bool affinitive,int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        CharUnit *ptr = setCharBasicStats(101, 0, 0, eidolon, ElementType::LIGHTNING, Path::NIHILITY, "Acheron",UnitType::STANDARD);
        ptr->setAllyBaseStats(1125, 698, 436);

        //substats
        ptr->pushSubstats(Stats::CD);
        ptr->pushSubstats(Stats::CR);
        ptr->pushSubstats(Stats::ATK_P);
        ptr->setTotalSubstats(25);
        ptr->setRelicMainStats(Stats::CR,Stats::ATK_P,Stats::DMG,Stats::ATK_P);

        lc(ptr);
        Relic(ptr);
        Planar(ptr);

        // ---------- helpers ----------
        // Slashed Dream +n · A2: each point over 9 -> 1 Quadrivalent Ascendance (max 3)
        auto gainSD = [ptr](int n){
            int sd = ptr->stack[SD] + n;
            if(sd>9){
                ptr->stack[QA] = min(3, ptr->stack[QA] + (sd-9));
                sd = 9;
            }
            ptr->stack[SD] = sd;
        };
        // Crimson Knot +n (cannot be applied during her Ultimate)
        auto addKnot = [ptr](int n){
            if(ptr->stack[IN_ULT])return;
            ptr->stack[KNOT] += n;
        };
        // A6: Thunder Core DMG +30% (max 3 stacks, 3 turns)
        auto addA6 = [ptr](){
            if(ptr->stack[A6]<3){
                ptr->stack[A6]++;
                buffSingle(ptr,{{Stats::DMG,AType::NONE,30}});
            }
            extendBuffTime(ptr,A6,3);
        };

        ptr->addUltCondition([ptr](){ return ptr->stack[SD] >= 9; });

        // ---------- turn ----------
        ptr->turnFunc = [ptr,gainSD,addKnot]() {
            if ((sp <= spSafety) || ptr->atvStats->turnCnt == 1 && spMode == SPMode::NEGATIVE) {
                genSkillPoint(ptr,1);
                shared_ptr<AllyAttackAction> act =
                make_shared<AllyAttackAction>(AType::BA,ptr,TraceType::SINGLE,"Acheron BA",
                [](shared_ptr<AllyAttackAction> &act){ attack(act); });
                act->addDamageIns(DmgSrc(DmgSrcType::ATK,100,10));
                // E6: Basic ATK counts as Ultimate DMG and ignores Weakness Type
                if(ptr->eidolon>=6){ act->addDamageType(AType::ULT); act->dontCareWeakness = 100; }
                act->addToActionBar();
            } else {
                genSkillPoint(ptr,-1);
                shared_ptr<AllyAttackAction> act =
                make_shared<AllyAttackAction>(AType::SKILL,ptr,TraceType::BLAST,"Acheron Skill",
                [gainSD,addKnot](shared_ptr<AllyAttackAction> &act){
                    gainSD(1);
                    addKnot(1);
                    attack(act);
                });
                act->addDamageIns(DmgSrc(DmgSrcType::ATK,160,20),DmgSrc(DmgSrcType::ATK,60,10));
                if(ptr->eidolon>=6){ act->addDamageType(AType::ULT); act->dontCareWeakness = 100; }
                act->addToActionBar();
            }
        };

        // ---------- Ultimate ----------
        // per-hit marks for A6 (Rainblade that hits a target with Crimson Knot)
        auto ultHitA6 = make_shared<vector<bool>>();
        auto ultHitIdx = make_shared<int>(0);
        auto ultActPtr = make_shared<AllyAttackAction*>(nullptr);

        ultimateList.push_back(TriggerByYourSelfFunc(PRIORITY_ACTTACK, ptr, [gainSD,addKnot,ultHitA6,ultHitIdx,ultActPtr](CharUnit *ptr) {
            ptr->stack[SD] -= 9;
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::ULT,ptr,TraceType::AOE,"Acheron Ult",
            [ptr,gainSD,addKnot,ultHitA6,ultHitIdx,ultActPtr](shared_ptr<AllyAttackAction> &act){
                if (ptr->print)CharCmd::printUltStart("Acheron");
                ptr->stack[IN_ULT] = 1;
                // Talent: all enemies' RES −20% and Toughness ignores Weakness Type during the Ultimate
                for(auto &e : enemyList)debuffSingle(e,{{Stats::RESPEN,AType::NONE,20}});
                act->dontCareWeakness = 100;

                ultHitA6->clear();
                int knot = ptr->stack[KNOT];
                for(int r=0;r<3;r++){
                    // Rainblade: 24% to the main target, removes up to 3 Crimson Knot
                    act->addDamageIns(DmgSrc(DmgSrcType::ATK,24,5));
                    ultHitA6->push_back(knot>0);
                    int removed = min(3,knot);
                    knot -= removed;
                    if(removed>0){
                        // Crimson Knot removed: 15% + 15% per stack (max 60%) to all enemies
                        double m = min(15.0 + 15.0*removed, 60.0);
                        act->addDamageIns(DmgSrc(DmgSrcType::ATK,m,0),DmgSrc(DmgSrcType::ATK,m,0),DmgSrc(DmgSrcType::ATK,m,0));
                        ultHitA6->push_back(false);
                    }
                }
                // Stygian Resurge: 120% to all enemies, removes all Crimson Knot
                act->addDamageIns(DmgSrc(DmgSrcType::ATK,120,5),DmgSrc(DmgSrcType::ATK,120,5),DmgSrc(DmgSrcType::ATK,120,5));
                ultHitA6->push_back(false);
                // A6: 6 extra hits of 25% to random enemies (Ultimate DMG)
                for(int i=0;i<6;i++){
                    act->addDamageIns(DmgSrc(DmgSrcType::ATK,25,0));
                    ultHitA6->push_back(false);
                }

                *ultHitIdx = 0;
                *ultActPtr = act.get();
                attack(act);
                *ultActPtr = nullptr;

                ptr->stack[KNOT] = 0;
                for(auto &e : enemyList)debuffSingle(e,{{Stats::RESPEN,AType::NONE,-20}});
                ptr->stack[IN_ULT] = 0;

                // Quadrivalent Ascendance: each stack -> 1 Slashed Dream + 1 Crimson Knot
                int qa = ptr->stack[QA];
                ptr->stack[QA] = 0;
                if(qa>0){ gainSD(qa); addKnot(qa); }
            });
            act->addToActionBar();
            dealDamage();
        }));

        afterAttackPerHitList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr,addA6,ultHitA6,ultHitIdx,ultActPtr](shared_ptr<AllyAttackAction> &act) {
            if(act.get()!=*ultActPtr)return;
            int i = (*ultHitIdx)++;
            if(i<(int)ultHitA6->size() && (*ultHitA6)[i])addA6();
        }));

        // ---------- Talent: any unit's debuff during an ability -> 1 SD + 1 Crimson Knot (once per ability) ----------
        auto lastAbility = make_shared<shared_ptr<ActionData>>(nullptr);
        afterApplyDebuff.push_back(TriggerBySomeAllyFunc(PRIORITY_IMMEDIATELY, [ptr,gainSD,addKnot,lastAbility](Enemy *target, AllyUnit *trigger) {
            if(phaseStatus!=PhaseStatus::WHILE_ACTION || actionBar.empty())return;
            shared_ptr<ActionData> cur = actionBar.front();
            if(!dynamic_pointer_cast<AllyActionData>(cur))return;
            if(*lastAbility==cur)return;
            *lastAbility = cur;
            gainSD(1);
            addKnot(1);
        }));

        // ---------- E1: CRIT Rate +18% vs debuffed enemies (checked on the main target) ----------
        if(eidolon>=1){
            beforeAttackList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<AllyAttackAction> &act) {
                if(act->getChar()!=ptr)return;
                if(ptr->stack[E1_ON])return; // already applied (nested attack) -> don't stack
                Enemy *m = mainEnemy();
                if(m->getTotalDebuff()>0 || ptr->stack[KNOT]>0){
                    ptr->stack[E1_ON] = 1;
                    ptr->statsType[Stats::CR][AType::NONE] += 18;
                }
            }));
            afterAttackList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<AllyAttackAction> &act) {
                if(!ptr->stack[E1_ON])return;
                ptr->stack[E1_ON] = 0;
                ptr->statsType[Stats::CR][AType::NONE] -= 18;
            }));
        }

        // ---------- Affinitive: teammate attacks an enemy with Crimson Knot -> Follow-Up ATK (once per turn) ----------
        afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_ACTTACK, [ptr,gainSD,addKnot](shared_ptr<AllyAttackAction> &act) {
            if(!ptr->stack[AE] || ptr->stack[AE_USED])return;
            if(act->getChar()==ptr)return;
            if(ptr->stack[KNOT]<=0)return;
            ptr->stack[AE_USED] = 1;
            shared_ptr<AllyAttackAction> fua =
            make_shared<AllyAttackAction>(AType::FUA,ptr,TraceType::AOE,"Acheron AE FuA",
            [gainSD,addKnot](shared_ptr<AllyAttackAction> &act){
                attack(act);
                gainSD(1);
                addKnot(1);
            });
            fua->addAttackType(AType::ULT); // counts as Ultimate (action + DMG type: The Abyss and after-Ult effects apply)
            fua->addDamageIns(DmgSrc(DmgSrcType::ATK,300,10),DmgSrc(DmgSrcType::ATK,300,10),DmgSrc(DmgSrcType::ATK,300,10));
            for(int i=0;i<6;i++)fua->addDamageIns(DmgSrc(DmgSrcType::ATK,80,5));
            fua->addToActionBar();
        }));

        beforeTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [gainSD,addKnot](CharUnit *ptr) {
            if(!turn->isSameUnit(ptr))return;
            ptr->stack[AE_USED] = 0;
            // E2: turn start -> 1 SD + 1 Crimson Knot
            if(ptr->eidolon>=2){ gainSD(1); addKnot(1); }
        }));

        afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            if(!turn->isSameUnit(ptr))return;
            if(isBuffEnd(ptr,A6)){
                buffSingle(ptr,{{Stats::DMG,AType::NONE,-30.0*ptr->stack[A6]}});
                ptr->stack[A6] = 0;
            }
        }));

        resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [affinitive](CharUnit *ptr) {
            ptr->statsEachElement[Stats::DMG][ElementType::LIGHTNING][AType::NONE] += 8;
            ptr->statsType[Stats::ATK_P][AType::NONE] += 28;
            ptr->statsType[Stats::CD][AType::NONE] += 24;

            ptr->stack[AE] = affinitive;
            ptr->stack[AE_USED] = 0;
            ptr->stack[SD] = 0;
            ptr->stack[KNOT] = 0;
            ptr->stack[QA] = 0;
            ptr->stack[IN_ULT] = 0;
            ptr->stack[A6] = 0;
            ptr->stack[E1_ON] = 0;

            // A4 The Abyss: 1 / 2 other Nihility -> BA, Skill, Ult DMG ×1.14 / ×1.6 (E2: one fewer needed)
            int nih = 0;
            for(auto &each : charList)
                if(each->path==Path::NIHILITY && each!=ptr)nih++;
            if(ptr->eidolon>=2)nih++;
            double abyss = (nih>=2) ? 60 : (nih==1 ? 14 : 0);
            if(abyss>0){
                // E6: BA / Skill already count as Ultimate DMG -> only the ULT entry (no double count)
                ptr->statsType[Stats::MITIGRATION][AType::ULT] += abyss;
                if(ptr->eidolon<6){
                    ptr->statsType[Stats::MITIGRATION][AType::BA] += abyss;
                    ptr->statsType[Stats::MITIGRATION][AType::SKILL] += abyss;
                }
            }
            // E6: Ultimate DMG RES PEN +20%
            if(ptr->eidolon>=6) ptr->statsType[Stats::RESPEN][AType::ULT] += 20;
        }));

        startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [gainSD,addKnot](CharUnit *ptr) {
            // A2 Red Oni: 5 SD + 5 Crimson Knot at battle start
            gainSD(5);
            addKnot(5);
        }));

        startWaveList.push_back(TriggerByYourSelfFunc(PRIORITY_ACTTACK, ptr, [](CharUnit *ptr) {
            // E4: Ultimate DMG Vulnerability +8% on enemies entering combat
            if(ptr->eidolon>=4)
                for(auto &e : enemyList)debuffSingle(e,{{Stats::VUL,AType::ULT,8}});
            if(ptr->technique!=1)return;
            // Technique: Quadrivalent Ascendance at each wave start
            ptr->stack[QA] = min(3, ptr->stack[QA]+1);
            if(currentWaveIndex!=0)return;
            // Technique attack: 200% AoE, Toughness ignores Weakness Type
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::TECHNIQUE,ptr,TraceType::AOE,"Acheron Tech",
            [](shared_ptr<AllyAttackAction> &act){ attack(act); });
            act->dontCareWeakness = 100;
            act->addDamageIns(
                DmgSrc(DmgSrcType::ATK,200,20),
                DmgSrc(DmgSrcType::ATK,200,20),
                DmgSrc(DmgSrcType::ATK,200,20)
            );
            act->addToActionBar();
            dealDamage();
        }));
    }
}
