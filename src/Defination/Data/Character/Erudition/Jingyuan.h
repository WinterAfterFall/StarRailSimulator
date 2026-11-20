#include "../include.h"

namespace Jingyuan{
    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);
    void setupAE(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);
    void setupMain(bool affinitive,int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar);
    void basicAtk(CharUnit *ptr);
    void skill(CharUnit *ptr);
    void ult(CharUnit *ptr);
    void addHits(CharUnit *ptr,int n);
    void setHits(CharUnit *ptr,int hits);

    const string LL_STACK = "LL_stack";
    const string AE = "Jingyuan Affinitive";   // stack flag: 1 = Affinitive Eidolon on
    const string LL_ENHANCED = "LL Enhanced";  // Affinitive: LL enhanced state (buff on Jing Yuan)
    const string E6_STACK = "Jingyuan E6";

    // selector "Jingyuan" / "JY"
    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        setupMain(false,eidolon,lc,Relic,Planar);
    }
    // selector "JingyuanAE" / "JYAE": with the Affinitive Eidolon "One Quiet Cup of Thunder"
    void setupAE(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        setupMain(true,eidolon,lc,Relic,Planar);
    }

    bool isAE(CharUnit *ptr){ return ptr->stack[AE] > 0; }
    int maxHits(CharUnit *ptr){ return isAE(ptr) ? 30 : 10; }

    // LL Hits Per Action = hits · LL SPD = 60 + 10 × (hits − 3)
    void setHits(CharUnit *ptr,int hits){
        ptr->stack[LL_STACK] = hits;
        TimerATV *ll = ptr->summonList[0].get();
        double target = 10.0*(hits-3);
        ll->speedBuff(0,target - ll->flatSpeed);
    }
    void addHits(CharUnit *ptr,int n){
        int hits = min(ptr->stack[LL_STACK] + n, maxHits(ptr));
        setHits(ptr,hits);
        // Affinitive: LL acts immediately at its Hits Per Action cap
        if(isAE(ptr) && hits >= maxHits(ptr))actionForward(ptr->summonList[0].get(),100);
    }
    // Affinitive: LL enhanced -> Jing Yuan DMG +240% for 4 turns (refreshed, not stacked)
    void enhanceLL(CharUnit *ptr){
        if(!isAE(ptr))return;
        buffSingle(ptr,{{Stats::DMG,AType::NONE,240}},LL_ENHANCED,4);
    }
    bool isLLEnhanced(CharUnit *ptr){
        return isAE(ptr) && ptr->buffCheck[LL_ENHANCED] == 1;
    }

    void setupMain(bool affinitive,int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        CharUnit *ptr = setCharBasicStats(99, 130, 130, eidolon, ElementType::LIGHTNING, Path::ERUDITION, "Jingyuan",UnitType::STANDARD);
        AllyUnit *jyPtr = ptr;
        ptr->setAllyBaseStats(1164, 698, 485);

        //substats
        ptr->pushSubstats(Stats::CD);
        ptr->pushSubstats(Stats::CR);
        ptr->pushSubstats(Stats::ATK_P);
        ptr->setTotalSubstats(25);
        ptr->setSpeedRequire(135);
        ptr->setRelicMainStats(Stats::CR,Stats::FLAT_SPD,Stats::DMG,Stats::ATK_P);

        //func
        lc(ptr);
        Relic(ptr);
        Planar(ptr);
        ptr->turnFunc = [ptr, allyPtr = ptr]() {
            if ((sp <= spSafety) || allyPtr->atvStats->turnCnt == 1 && spMode == SPMode::NEGATIVE) {
                basicAtk(ptr);
            } else {
                skill(ptr);
            }
        };

        ultimateList.push_back(TriggerByYourSelfFunc(PRIORITY_ACTTACK, ptr, [](CharUnit *ptr) {
            ult(ptr);
        }));

        afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [jyPtr](CharUnit *ptr) {
            if (!(ptr->atvStats->num == turn->num && turn->side == Side::ALLY)) return;

            if (isBuffEnd(jyPtr,"War_Marshal")) {
                buffSingle(jyPtr,{{Stats::CR,AType::NONE,-10}});
            }
            if (ptr->eidolon >= 2 && isBuffEnd(jyPtr,"Swing_Skies_Squashed")) {
                buffSingle(jyPtr,{
                    {Stats::DMG,AType::BA,-20},
                    {Stats::DMG,AType::SKILL,-20},
                    {Stats::DMG,AType::ULT,-20}
                });
            }
            if (isAE(ptr) && isBuffEnd(jyPtr,LL_ENHANCED)) {
                buffSingle(jyPtr,{{Stats::DMG,AType::NONE,-240}});
            }
        }));

        resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [affinitive](CharUnit *ptr) {
            ptr->statsType[Stats::ATK_P][AType::NONE] += 28;
            ptr->statsType[Stats::CR][AType::NONE] += 12;
            ptr->statsType[Stats::DEF_P][AType::NONE] += 12.5;

            // LL
            ptr->stack[AE] = affinitive;
            ptr->stack[LL_STACK] = 3;
            ptr->stack[E6_STACK] = 0;
            ptr->summonList[0]->flatSpeed = 0;
            ptr->summonList[0]->speedPercent = 0;
        }));

        startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            // Technique: LL Hits Per Action +3 on its first turn
            if (ptr->technique == 1) addHits(ptr,3);
            // A4
            increaseEnergy(ptr, 15);
            // Affinitive: LL is enhanced at the start of combat
            enhanceLL(ptr);
        }));

        // E6: each LL hit -> its target Vulnerable 12% (max 3 stacks) until the LL's turn ends
        if(eidolon >= 6){
            afterAttackPerHitList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_IMMEDIATELY, [ptr](shared_ptr<AllyAttackAction> &act) {
                if (act->attacker->atvStats->name != ptr->atvStats->name) return;
                if (!act->isSameAction(AType::SUMMON)) return;
                if (ptr->stack[E6_STACK] >= 3) return;
                ptr->stack[E6_STACK]++;
                debuffSingle(enemyUnit[mainEnemyNum].get(),{{Stats::VUL,AType::NONE,12}});
            }));
        }

        //LL
        setSummonStats(ptr, 60, "LL");
        ptr->summonList[0]->turnFunc = [ptr,jyPtr](){

            shared_ptr<AllyAttackAction> temp =
            make_shared<AllyAttackAction>(AType::FUA,jyPtr,TraceType::SINGLE,"LL Fua",
            [ptr,jyPtr](shared_ptr<AllyAttackAction> &act){
                int hits = ptr->stack[LL_STACK];
                // A2: Hits Per Action >= 6 -> LL CRIT DMG +25%
                if(hits>=6) ptr->statsType[Stats::CD][AType::SUMMON]+=25;

                for(int i=1;i<=hits;i++){
                    // E1: adjacent multiplier +25% of the primary target's
                    double adj = (ptr->eidolon>=1) ? 66*0.5 : 66*0.25;
                    act->addDamageIns(
                        DmgSrc(DmgSrcType::ATK,66,5),
                        DmgSrc(DmgSrcType::ATK,adj,5)
                    );
                }
                attack(act);

                if(hits>=6) ptr->statsType[Stats::CD][AType::SUMMON]-=25;

                // E4: 2 Energy per LL hit
                if(ptr->eidolon>=4) increaseEnergy(ptr,2.0*hits);

                // E6 Vulnerable ends with the LL's turn
                if(ptr->stack[E6_STACK]>0){
                    debuffSingle(enemyUnit[mainEnemyNum].get(),{{Stats::VUL,AType::NONE,-12.0*ptr->stack[E6_STACK]}});
                    ptr->stack[E6_STACK] = 0;
                }

                // SPD and Hits Per Action back to base
                setHits(ptr,3);

                if(ptr->eidolon>=2){
                    buffSingle(jyPtr,{
                        {Stats::DMG,AType::BA,20},
                        {Stats::DMG,AType::SKILL,20},
                        {Stats::DMG,AType::ULT,20}},
                        "Swing_Skies_Squashed",2
                    );
                }
                // Affinitive: LL is enhanced again after every action
                enhanceLL(ptr);
            });
            temp->addAttackType(AType::SUMMON);
            temp->setTurnReset(true);
            temp->addToActionBar();
        };
    }

    void basicAtk(CharUnit *ptr){
        genSkillPoint(ptr,1);
        shared_ptr<AllyAttackAction> act =
        make_shared<AllyAttackAction>(AType::BA,ptr,TraceType::SINGLE,"JY BA",
        [ptr](shared_ptr<AllyAttackAction> &act){
            increaseEnergy(ptr,20);
            attack(act);
        });
        act->addDamageIns(DmgSrc(DmgSrcType::ATK,55,5.5));
        act->addDamageIns(DmgSrc(DmgSrcType::ATK,45,4.5));
        act->addToActionBar();
    }
    void skill(CharUnit *ptr){
        genSkillPoint(ptr,-1);
        shared_ptr<AllyAttackAction> act =
        make_shared<AllyAttackAction>(AType::SKILL,ptr,TraceType::AOE,"JY Skill",
        [ptr,jyPtr = ptr](shared_ptr<AllyAttackAction> &act){
            increaseEnergy(ptr,30);
            // A6
            buffSingle(jyPtr,{{Stats::CR,AType::NONE,10}},"War_Marshal",2);
            attack(act);
            // +2 hits · Affinitive (LL enhanced): +6 more
            addHits(ptr, 2 + (isLLEnhanced(ptr) ? 6 : 0));
        });
        act->addDamageIns(
            DmgSrc(DmgSrcType::ATK,40,4),
            DmgSrc(DmgSrcType::ATK,40,4),
            DmgSrc(DmgSrcType::ATK,40,4)
        );
        act->addDamageIns(
            DmgSrc(DmgSrcType::ATK,30,3),
            DmgSrc(DmgSrcType::ATK,30,3),
            DmgSrc(DmgSrcType::ATK,30,3)
        );
        act->addDamageIns(
            DmgSrc(DmgSrcType::ATK,30,3),
            DmgSrc(DmgSrcType::ATK,30,3),
            DmgSrc(DmgSrcType::ATK,30,3)
        );
        act->addToActionBar();
    }
    void ult(CharUnit *ptr){
        shared_ptr<AllyAttackAction> act =
        make_shared<AllyAttackAction>(AType::ULT,ptr,TraceType::AOE,"JY Ult",
        [ptr](shared_ptr<AllyAttackAction> &act){
            if (ptr->print)CharCmd::printUltStart("Jingyuan");
            attack(act);
            // +3 hits · Affinitive (LL enhanced): +12 more
            addHits(ptr, 3 + (isLLEnhanced(ptr) ? 12 : 0));
        });
        act->addDamageIns(
            DmgSrc(DmgSrcType::ATK,200,20),
            DmgSrc(DmgSrcType::ATK,200,20),
            DmgSrc(DmgSrcType::ATK,200,20)
        );
        act->addToActionBar();
        dealDamage();
    }
}
