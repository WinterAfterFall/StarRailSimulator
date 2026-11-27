#include "../include.h"

namespace Ashveil{
    // Ashveil (The Hunt · Lightning)
    // Sim assumptions:
    //  - "Bait" is always the main enemy. Enemies don't die in the sim, so once a Bait exists it stays for the whole fight
    //    (DEF -40% / E6 RES -20% on all enemies stay on), and killing-blow effects never trigger.
    //  - Ult's enhanced Follow-Up ATK: one 200% hit, then an extra 200% hit for every 4 "Gluttony" consumed,
    //    repeating until Gluttony < 4. The A4 per-stack FuA DMG uses the average stack count across those hits.
    //  - E1 Vulnerability uses the 24% value (the 36% below-50%-HP value is not modelled).
    const string GLUT = "Ashveil Gluttony";
    const string GAINED = "Ashveil Gluttony Gained";
    const string CHARGE = "Ashveil Charge";
    const string BAIT = "Ashveil Bait";

    void setup(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar){
        CharUnit *ptr = setCharBasicStats(106,150,150,eidolon,ElementType::LIGHTNING,Path::HUNT,"Ashveil",UnitType::STANDARD);
        ptr->setAllyBaseStats(853,776,388);
        AllyUnit *av = ptr;

        //substats
        ptr->pushSubstats(Stats::CD);
        ptr->pushSubstats(Stats::CR);
        ptr->pushSubstats(Stats::ATK_P);
        ptr->setTotalSubstats(25);
        ptr->setRelicMainStats(Stats::CR,Stats::FLAT_SPD,Stats::DMG,Stats::ATK_P);

        //func
        lc(ptr);
        Relic(ptr);
        Planar(ptr);

        #pragma region extra
        // Gluttony -> A4: Follow-Up ATK DMG +10% per stack
        function<void(int)> setGlut = [ptr](int value){
            int cap = (ptr->eidolon>=2) ? 18 : 12;
            value = max(0,min(value,cap));
            ptr->statsType[Stats::DMG][AType::FUA] += 10.0*(value - ptr->stack[GLUT]);
            ptr->stack[GLUT] = value;
        };
        // gain Gluttony (E6: DMG +4% per stack gained, up to 30 stacks gained)
        function<void(int)> gainGlut = [ptr,setGlut](int n){
            setGlut(ptr->stack[GLUT] + n);
            if(ptr->eidolon>=6){
                int add = min(n, 30 - ptr->stack[GAINED]);
                if(add>0){
                    ptr->stack[GAINED] += add;
                    ptr->statsType[Stats::DMG][AType::NONE] += 4.0*add;
                }
            }
        };
        function<void()> applyBait = [ptr,av](){
            if(ptr->buffCheck[BAIT])return;
            ptr->buffCheck[BAIT] = 1;
            debuffAllEnemy({{Stats::DEF_SHRED,AType::NONE,40}});
            if(ptr->eidolon>=6)debuffAllEnemy({{Stats::RESPEN,AType::NONE,20}});
        };
        #pragma endregion

        #pragma region Ability
        function<void()> ba = [ptr,av]() {
            genSkillPoint(av,1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::BA,ptr,TraceType::SINGLE,"Ashveil BA",
            [ptr](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,20);
                attack(act);
            });
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,100,10));
            act->addToActionBar();
        };

        function<void()> skill = [ptr,av,applyBait,gainGlut]() {
            genSkillPoint(av,-1);
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::SKILL,ptr,TraceType::SINGLE,"Ashveil Skill",
            [ptr,av,applyBait,gainGlut](shared_ptr<AllyAttackAction> &act){
                increaseEnergy(ptr,30);
                bool already = ptr->buffCheck[BAIT];
                applyBait();
                act->addDamageIns(DmgSrc(DmgSrcType::ATK, already ? 300 : 200, 20));
                attack(act);
                if(already)genSkillPoint(av,1);
                gainGlut(1); // A2
            });
            act->addToActionBar();
        };

        // Talent Follow-Up ATK: 200% on the Bait, +2 Gluttony
        function<void()> fua = [ptr,gainGlut]() {
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::FUA,ptr,TraceType::SINGLE,"Ashveil FuA",
            [ptr,gainGlut](shared_ptr<AllyAttackAction> &act){
                attack(act);
                gainGlut(2);
            });
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,200,5));
            act->addToActionBar();
            dealDamage();
        };
        #pragma endregion

        ptr->turnFunc = [ptr,ba,skill]() {
            if(sp>=1)skill();
            else ba();
        };

        ptr->addUltCondition([ptr]() -> bool {
            return true;
        });

        ultimateList.push_back(TriggerByYourSelfFunc(PRIORITY_ACTTACK, ptr, [av,applyBait,gainGlut,setGlut](CharUnit *ptr) {
            shared_ptr<AllyAttackAction> act =
            make_shared<AllyAttackAction>(AType::ULT,ptr,TraceType::SINGLE,"Ashveil Ult",
            [ptr,av,applyBait,gainGlut](shared_ptr<AllyAttackAction> &act){
                CharCmd::printUltStart("Ashveil");
                increaseEnergy(ptr,5);
                applyBait();
                if(ptr->eidolon>=4)buffSingle(av,{{Stats::ATK_P,AType::NONE,40}},"Ashveil E4",3);
                attack(act);
                gainGlut(2); // A2
            });
            act->addDamageIns(DmgSrc(DmgSrcType::ATK,400,30));
            act->addToActionBar();

            // enhanced Talent Follow-Up ATK (does not consume Charge)
            shared_ptr<AllyAttackAction> efua =
            make_shared<AllyAttackAction>(AType::FUA,ptr,TraceType::SINGLE,"Ashveil Enhanced FuA",
            [ptr,gainGlut,setGlut](shared_ptr<AllyAttackAction> &act){
                int g0 = ptr->stack[GLUT];
                int n = g0/4;                       // extra 200% hits, 4 Gluttony each
                double avg = g0;
                for(int k=1;k<=n;k++)avg += g0 - 4*k;
                avg /= (n+1);
                for(int k=0;k<=n;k++)act->addDamageIns(DmgSrc(DmgSrcType::ATK,200,5));
                // A4 per-stack bonus at the average stack count for this attack
                double tmp = 10.0*(avg - g0);
                ptr->statsType[Stats::DMG][AType::FUA] += tmp;
                attack(act);
                ptr->statsType[Stats::DMG][AType::FUA] -= tmp;
                int removed = 4*n;
                setGlut(g0 - removed);
                // E2: refund 35% of the removed stacks
                if(ptr->eidolon>=2 && removed>0)gainGlut((int)(removed*0.35));
                gainGlut(2); // Talent FuA: +2 Gluttony
                ptr->stack[CHARGE] = min(3, ptr->stack[CHARGE] + 3);
            });
            efua->addToActionBar();
            dealDamage();
        }));

        resetList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            ptr->statsEachElement[Stats::DMG][ElementType::LIGHTNING][AType::NONE] += 14;
            ptr->statsType[Stats::ATK_P][AType::NONE] += 10;
            ptr->statsType[Stats::CD][AType::NONE] += 37;
            // A4: Follow-Up ATK DMG +80%
            ptr->statsType[Stats::DMG][AType::FUA] += 80;
            ptr->stack[GLUT] = 0;
            ptr->stack[GAINED] = 0;
            ptr->stack[CHARGE] = 2;
            ptr->buffCheck[BAIT] = 0;
        }));

        startGameList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [](CharUnit *ptr) {
            // A6: allies CRIT DMG +40%, Follow-Up ATK CRIT DMG a further +80%
            buffAllAlly({{Stats::CD,AType::NONE,40},{Stats::CD,AType::FUA,80}});
            // E1: all enemies take 24% more DMG
            if(ptr->eidolon>=1)debuffAllEnemy({{Stats::VUL,AType::NONE,24}});
            // Technique: AoE 100% + 1 Charge
            if(ptr->technique){
                ptr->stack[CHARGE] = min(3, ptr->stack[CHARGE] + 1);
                shared_ptr<AllyAttackAction> act =
                make_shared<AllyAttackAction>(AType::TECHNIQUE,ptr,TraceType::AOE,"Ashveil Tech",
                [ptr](shared_ptr<AllyAttackAction> &act){
                    attack(act);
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

        afterTurnList.push_back(TriggerByYourSelfFunc(PRIORITY_IMMEDIATELY, ptr, [av](CharUnit *ptr) {
            if(ptr->eidolon>=4 && isBuffEnd(av,"Ashveil E4")){
                buffSingle(av,{{Stats::ATK_P,AType::NONE,-40}});
            }
        }));

        // Talent: the Bait is attacked by another ally -> 8 fixed Energy, use 1 Charge for a Follow-Up ATK
        afterAttackActionList.push_back(TriggerByAllyAttackActionFunc(PRIORITY_LAST, [ptr,fua](shared_ptr<AllyAttackAction> &act) {
            if(act->getChar()==ptr)return;
            if(!ptr->buffCheck[BAIT])return;
            if(ptr->stack[CHARGE]<=0)return;
            bool hitBait = false;
            for(Enemy *e : act->targetList){
                if(e->targetType==EnemyType::MAIN){hitBait = true;break;}
            }
            if(!hitBait)return;
            increaseEnergy(ptr,0,8);
            ptr->stack[CHARGE]--;
            fua();
        }));
    }
}
