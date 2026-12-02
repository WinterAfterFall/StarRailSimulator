#include "Main.h"
bool askYesNo() {
    std::string input;
    
    while (true) {
        std::getline(std::cin, input);

        // 1. ถ้ากด Enter (ค่าว่าง) ให้ return true
        if (input.empty()) {
            return true;
        }

        // แปลง input ให้เป็นตัวพิมพ์เล็กทั้งหมด เพื่อให้พิมพ์ Yes, yes, YES ก็ได้เหมือนกัน
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        // 2. เช็กค่า yes
        if (input == "yes" || input == "y") {
            return true;
        }
        
        // 3. เช็กค่า no
        if (input == "no" || input == "n") {
            return false;
        }

        // 4. ถ้าไม่ใช่ทั้งคู่ ให้ลูปรับค่าใหม่
        std::cout << "ขออภัย กรุณาพิมพ์ yes หรือ no เท่านั้น\n";
    }
}
bool askNoYes() {
    std::string input;
    
    while (true) {
        std::getline(std::cin, input);

        // 1. ถ้ากด Enter (ค่าว่าง) ให้ return true
        if (input.empty()) {
            return true;
        }

        // แปลง input ให้เป็นตัวพิมพ์เล็กทั้งหมด เพื่อให้พิมพ์ Yes, yes, YES ก็ได้เหมือนกัน
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        // 2. เช็กค่า yes
        if (input == "yes" || input == "y") {
            return false;
        }
        
        // 3. เช็กค่า no
        if (input == "no" || input == "n") {
            return true;
        }

        // 4. ถ้าไม่ใช่ทั้งคู่ ให้ลูปรับค่าใหม่
        std::cout << "ขออภัย กรุณาพิมพ์ yes หรือ no เท่านั้น\n";
    }
}
class CharSelect{
    public:
    function<void(int eidolon,function<void(CharUnit *ptr)> lc,function<void(CharUnit *ptr)> Relic,function<void(CharUnit *ptr)> Planar)> charSetup;
    int eidolon;
    function<void(CharUnit *ptr)> lc;
    function<void(CharUnit *ptr)> Relic;
    function<void(CharUnit *ptr)> Planar;
};

void charSelector(function<void(int eidolon, function<void(CharUnit *ptr)> lc, function<void(CharUnit *ptr)> Relic, function<void(CharUnit *ptr)> Planar)> &charSetup,int &eidolon) {
    string name;
    bool found = false;

    while (!found) {
        cout << "Please Select Your Character: ";
        std::getline(std::cin >> std::ws, name);
        
        found = true; 

        // --- Abundance ---
        if (name == "Gallagher") 
            charSetup = Gallagher::setup;
        else if (name == "Huohuo") 
            charSetup = Huohuo::setup;
        else if (name == "Luocha") 
            charSetup = Luocha::setup;

        // --- Destruction ---
        else if (name == "Firefly") 
            charSetup = FireFly::setup;
        else if (name == "Mydei")
            charSetup = Mydei::setup;
        else if (name == "DanHengIL" || name == "DHIL")
            charSetup = DanHengIL::setup;
        else if (name == "Phainon") 
            charSetup = Phainon::setup;
        else if (name == "Saber") 
            charSetup = Saber::setup;

        // --- Elation ---
        else if (name == "Hibana") 
            charSetup = Hibana::setup;
        else if (name == "YaoGuang") 
            charSetup = YaoGuang::setup;
        else if (name == "SilverWolf999") 
            charSetup = SilverWolf999::setup;
        else if (name == "Evanescia") 
            charSetup = Evanescia::setup;
        else if (name == "EMC") 
            charSetup = EMC::setup;
        else if (name == "AventurineWaveflair") 
            charSetup = AventurineWaveflair::setup;
        else if (name == "Pearl") 
            charSetup = Pearl::setup;
        else if (name == "AeonAha")
            charSetup = AeonAha::setup;

        // --- Erudition ---
        else if (name == "Anaxa") 
            charSetup = Anaxa::setup;
        else if (name == "Jade") 
            charSetup = Jade::setup;
        else if (name == "Jingyuan" || name == "JY")
            charSetup = Jingyuan::setup;
        else if (name == "JingyuanAE" || name == "JYAE") // with Affinitive Eidolon
            charSetup = Jingyuan::setupAE;
        else if (name == "Rappa") 
            charSetup = Rappa::setup;
        else if (name == "Serval") 
            charSetup = Serval::setup;
        else if (name == "TheHerta") 
            charSetup = TheHerta::setup;

        // --- Harmony ---
        else if (name == "Bronya") 
            charSetup = Bronya::setup;
        else if (name == "Cerydra") 
            charSetup = Cerydra::setup;
        else if (name == "Hanabi") 
            charSetup = Hanabi::setup;
        else if (name == "HanabiV1") 
            charSetup = HanabiV1::setup;
        else if (name == "HarmonyMC") 
            charSetup = HarmonyMC::setup;
        else if (name == "Robin") 
            charSetup = Robin::setup;
        else if (name == "RuanMei") 
            charSetup = RuanMei::setup;
        else if (name == "Sunday") 
            charSetup = Sunday::setup;
        else if (name == "Tingyun") 
            charSetup = Tingyun::setup;
        else if (name == "Tribbie") 
            charSetup = Tribbie::setup;

        // --- Nihility ---
        else if (name == "BS") 
            charSetup = BSV1::setup;
        else if (name == "Cipher") 
            charSetup = Cipher::setup;
        else if (name == "Guinaifen") 
            charSetup = Guinaifen::setup;
        else if (name == "Hysilens") 
            charSetup = Hysilens::setup;
        else if (name == "Kafka") 
            charSetup = Kafka::setup;
        else if (name == "Luka") 
            charSetup = Luka::setup;
        else if (name == "MortenaxBlade" || name == "MBlade")
            charSetup = MortenaxBlade::setup;
        else if (name == "Jiaoqiu")
            charSetup = Jiaoqiu::setup;
        else if (name == "Welt")
            charSetup = Welt::setup;
        else if (name == "Acheron")
            charSetup = Acheron::setup;
        else if (name == "AcheronAE") // with Affinitive Eidolon
            charSetup = Acheron::setupAE;
        else if (name == "Pela") 
            charSetup = Pela::setup;
        else if (name == "SW") 
            charSetup = SW::setup;

        // --- Remembrance ---
        else if (name == "Aglaea") 
            charSetup = Aglaea::setup;
        else if (name == "Castorice") 
            charSetup = Castorice::setup;
        else if (name == "Hyacine") 
            charSetup = Hyacine::setup;
        else if (name == "RMC") 
            charSetup = RMC::setup;
        else if (name == "RobinSummeretto") 
            charSetup = RobinSummeretto::setup;

        // --- The Hunt ---
        else if (name == "Archer") 
            charSetup = Archer::setup;
        else if (name == "Ashveil") 
            charSetup = Ashveil::setup;

        // --- Not Found Case ---
        else {
            cout << "Character '" << name << "' not found! Please try again." << endl;
            found = false; 
        }
    }

    cout<<"Choose Eidolon Value"<<endl;
    cin>>eidolon;
}
void lightConeSelector(function<void(CharUnit *ptr)> &lc){
    string name;
    int superimpose;
    bool found = false;
    function<function<void(CharUnit *ptr)>(int superimpose)> lightConeFunction;
    while (!found) {
        cout << "Please Select Your Light Cone: ";
        std::getline(std::cin >> std::ws, name);


        found = true; 

        // --- Abundance ---
        if (name == "Multiplication") 
            lightConeFunction = Abundance_Lightcone::Multiplication;

        // --- Destruction ---
        else if(name == "Blade LC")
            lightConeFunction = Destruction_Lightcone::Blade_LC;
        else if(name == "Bygone Blood")
            lightConeFunction = Destruction_Lightcone::BP2;
        else if(name == "Clara LC")
            lightConeFunction = Destruction_Lightcone::Clara_LC;
        else if(name == "DHIL LC")
            lightConeFunction = Destruction_Lightcone::Danheng_LC;
        else if(name == "Firefly LC")
            lightConeFunction = Destruction_Lightcone::FireFly_LC;            
        else if(name == "Fall of an Aeon")
            lightConeFunction = Destruction_Lightcone::Hertashop;
        else if(name == "Gilgamesh LC" || name == "I Am As You Behold")
            lightConeFunction = Destruction_Lightcone::Gilgamesh_LC;
        else if(name == "Yunli LC" || name == "Dance at Sunset")
            lightConeFunction = Destruction_Lightcone::Yunli_LC;
        else if(name == "Jingliu LC")
            lightConeFunction = Destruction_Lightcone::Jingliu_LC;
        else if(name == "Mydei LC")
            lightConeFunction = Destruction_Lightcone::Mydei_LC;
        else if(name == "Ninja Record")
            lightConeFunction = Destruction_Lightcone::Ninja_Record;            
        else if(name == "Phainon LC")
            lightConeFunction = Destruction_Lightcone::Phainon_LC;
        else if(name == "Saber LC")
            lightConeFunction = Destruction_Lightcone::Saber_LC;
        else if(name == "Secret Vow"){
            cout<<"Is buff 100% Uptime : "<<endl;
            if(askYesNo())
                lightConeFunction = Destruction_Lightcone::Secret_Vow;
            else 
                lightConeFunction = Destruction_Lightcone::Secret_Vow_NoBuff; 
        }
        else if(name == "The Moles")
            lightConeFunction = Destruction_Lightcone::The_Moles;


        // --- Elation ---
        else if(name == "Hibana LC" || name == "Sparxie LC")
            lightConeFunction = Elation_Lightcone::Hibana_LC;
        else if(name == "Mushy Shroomy")
            lightConeFunction = Elation_Lightcone::MushyShroomy;
        else if(name == "Today Good Luck" || name == "TDGL")
            lightConeFunction = Elation_Lightcone::TodayGoodLuck;
        else if(name == "YaoGuang LC")
            lightConeFunction = Elation_Lightcone::YaoGuang_LC;
        else if(name == "Pearl LC" || name == "Colors for Tomorrow")
            lightConeFunction = Elation_Lightcone::Pearl_LC;
        else if(name == "Evanescia LC" || name == "Until the Flowers Bloom Again")
            lightConeFunction = Elation_Lightcone::Evanescia_LC;
        else if(name == "SW999 LC" || name == "Welcome to the Cosmic City")
            lightConeFunction = Elation_Lightcone::SilverWolf999_LC;
        else if(name == "AvWF LC" || name == "Summer Rides the Surf")
            lightConeFunction = Elation_Lightcone::AventurineWaveflair_LC;
        else if(name == "Aha LC" || name == "AeonAha LC" || name == "Upon the First Echo of Aha")
            lightConeFunction = Elation_Lightcone::AeonAha_LC;
        else if(name == "A Little Getaway")
            lightConeFunction = Elation_Lightcone::ALittleGetaway;
        else if(name == "Tomorrow Together")
            lightConeFunction = Elation_Lightcone::TomorrowTogether;
        else if(name == "Elation Herta Shop" || name == "Elation Brimming With Blessings")
            lightConeFunction = Elation_Lightcone::ElationHertaShop;
        else if(name == "See You at the World's End" || name == "World's End")
            lightConeFunction = Elation_Lightcone::SeeYouAtTheWorldsEnd;

        // --- Erudition ---
        else if(name == "Anaxa LC")
            lightConeFunction = Erudition_Lightcone::Anaxa_LC;
        else if(name == "Jingyuan LC")
            lightConeFunction = Erudition_Lightcone::Before_Dawn;
        else if(name == "Peaceful Day")
            lightConeFunction = Erudition_Lightcone::BP_Erudition;
        else if(name == "Calculus")
            lightConeFunction = Erudition_Lightcone::Calculus;
        else if(name == "Rin LC" || name == "Flickering Stars")
            lightConeFunction = Erudition_Lightcone::Flickering_Stars;
        else if(name == "Himeko Nova LC" || name == "A Star That Lights The Night")
            lightConeFunction = Erudition_Lightcone::HimekoNova_LC;
        else if(name == "Cosmos Fell")
            lightConeFunction = Erudition_Lightcone::Cosmos_Fell;
        else if(name == "Great Cosmic")
            lightConeFunction = Erudition_Lightcone::GreatCosmic;
        else if(name == "Himeko LC")
            lightConeFunction = Erudition_Lightcone::Himeko_LC;
        else if(name == "Passkey")
            lightConeFunction = Erudition_Lightcone::Passkey;
        else if(name == "Rappa LC")
            lightConeFunction = Erudition_Lightcone::Rappa_LC;
        else if(name == "THerta LC")
            lightConeFunction = Erudition_Lightcone::The_Herta_LC;
        else if(name == "Jade LC" || name == "Yet Hope Is Priceless")
            lightConeFunction = Erudition_Lightcone::Jade_LC;
        else if(name == "Argenti LC" || name == "An Instant Before A Gaze")
            lightConeFunction = Erudition_Lightcone::Argenti_LC;
            
        // --- Harmony ---
        else if(name == "Bronya LC")
            lightConeFunction = Harmony_Lightcone::Bronya_LC;
        else if(name == "Cerydra LC")
            lightConeFunction = Harmony_Lightcone::Cerydra_LC;
        else if(name == "DDD")
            lightConeFunction = Harmony_Lightcone::DDD;
        else if(name == "For Tomorrow Journey")
            lightConeFunction = Harmony_Lightcone::For_Tomorrow_Journey;
        else if(name == "The Forever Victual")
            lightConeFunction = Harmony_Lightcone::ForeverVictual;
        else if(name == "MOTP" || name == "Memories of the Past")
            lightConeFunction = Harmony_Lightcone::Memories_of_the_Past;
        else if(name == "Meshing Cogs")
            lightConeFunction = Harmony_Lightcone::Meshing_Cogs;
        else if(name == "Robin LC")
            lightConeFunction = Harmony_Lightcone::Robin_LC; 
        else if(name == "Sunday LC")
            lightConeFunction = Harmony_Lightcone::Sunday_LC;
        else if(name == "Tribbie LC")
            lightConeFunction = Harmony_Lightcone::Tribbie_LC;

        // --- Nihility ---
        else if(name == "Before The Tutorial")
            lightConeFunction = Nihility_Lightcone::Before_the_Tutorial;
        else if(name == "Black Swan LC" || name == "BS LC")
            lightConeFunction = Nihility_Lightcone::BlackSwan_LC;
        else if(name == "Holiday Thermae")
            lightConeFunction = Nihility_Lightcone::BP2;
        else if(name == "Cipher LC")
            lightConeFunction = Nihility_Lightcone::Cipher_LC;
        else if(name == "Ashveil LC" || name == "The Finale of a Lie")
            lightConeFunction = Hunt_Lightcone::Ashveil_LC;
        else if(name == "Archer LC" || name == "The Hell Where Ideals Burn")
            lightConeFunction = Hunt_Lightcone::Archer_LC;
        else if(name == "Cruising" || name == "Cruising in the Stellar Sea"){
            cout<<"Select superimpose value : "<<endl;
            cin>>superimpose;
            cout<<"Is enemy HP <= 50% (100% Uptime) : "<<endl;
            lc = Hunt_Lightcone::Cruising_in_the_Stellar_Sea(superimpose,askYesNo());
            return;
        }
        // --- Preservation ---
        else if(name == "Texture of Memories")
            lightConeFunction = Preservation_Lightcone::Texture_of_Memories;
        else if(name == "DHPT LC" || name == "Though Worlds Apart")
            lightConeFunction = Preservation_Lightcone::Though_Worlds_Apart;
        else if(name == "Acheron LC" || name == "Along the Passing Shore")
            lightConeFunction = Nihility_Lightcone::Acheron_LC;
        else if(name == "MBlade LC" || name == "MortenaxBlade LC" || name == "Reforged in Hellfire")
            lightConeFunction = Nihility_Lightcone::MortenaxBlade_LC;
        else if(name == "Dahlia LC" || name == "Never Forget Her Flame")
            lightConeFunction = Nihility_Lightcone::Dahlia_LC;
        else if(name == "Eyes Of The Prey" || name == "EOTP")
            lightConeFunction = Nihility_Lightcone::EyesOfThePrey;
        else if(name == "Fermata")
            lightConeFunction = Nihility_Lightcone::Fermata;
        else if(name == "Fugue LC")
            lightConeFunction = Nihility_Lightcone::Fugue_LC;
        else if(name == "GNSW")
            lightConeFunction = Nihility_Lightcone::GNSW;
        else if(name == "Solitary Healing")
            lightConeFunction = Nihility_Lightcone::HertaShop;            
        else if(name == "Hysilens LC")
            lightConeFunction = Nihility_Lightcone::Hysilens_LC;
        else if(name == "Jiaoqiu LC"){
            cout<<"Select superimpose value : "<<endl;
            cin>>superimpose;
            cout<<"Is Dot 100% Uptime : "<<endl;
            lc = Nihility_Lightcone::Jiaoqiu_LC(superimpose,askYesNo());
            return;
        }
        else if(name == "Kafka LC")
            lightConeFunction = Nihility_Lightcone::Kafka_LC;
        else if(name == "Resolution")
            lightConeFunction = Nihility_Lightcone::Resolution;
        else if(name == "ShowTime")
            lightConeFunction = Nihility_Lightcone::ShowTime;

        // --- Remembrance ---
        else if(name == "Aglaea LC")
            lightConeFunction = Remembrance_Lightcone::Aglaea_LC;
        else if(name == "Castorice LC")
            lightConeFunction = Remembrance_Lightcone::Castorice_LC;
        else if(name == "Geniuses Greetings")
            lightConeFunction = Remembrance_Lightcone::Geniuses_Greetings;
        else if(name == "Hyacnine LC")
            lightConeFunction = Remembrance_Lightcone::Hyacnine_LC;
        else if(name == "Curtain Never Falls")
            lightConeFunction = Remembrance_Lightcone::RemembranceHertaShop;
        else if(name == "Reminiscence")
            lightConeFunction = Remembrance_Lightcone::Reminiscence;
        else if(name == "Sweat Now Cry Less" || name == "SNCL")
            lightConeFunction = Remembrance_Lightcone::SweatNowCryLess;
        else if(name == "Victory In Blink" || name == "VIB")
            lightConeFunction = Remembrance_Lightcone::Victory_In_Blink;
        else if(name == "RobinSummeretto LC" || name == "Rise and Sing")
            lightConeFunction = Remembrance_Lightcone::RobinSummeretto_LC;
        else if(name == "Cyrene LC" || name == "This Love, Forever")
            lightConeFunction = Remembrance_Lightcone::Cyrene_LC;
        else if(name == "Evernight LC" || name == "To Evernight's Stars")
            lightConeFunction = Remembrance_Lightcone::Evernight_LC;


        else {
            cout << "Light Cone '" << name << "' not found! Please try again." << endl;
            found = false; 
        }
    }
    cout<<"Select superimpose value : "<<endl;
    cin>>superimpose;

    lc = lightConeFunction(superimpose);
}
void relicSelector(function<void(CharUnit *ptr)> &Relic){
    string name;
    bool found = false;
    while (!found) {
        cout << "Please Select Your Relic: ";
        std::getline(std::cin >> std::ws, name);
        found = true; 

        if (name == "Wavestrider Captain") 
            Relic = Relic::Captain;
        else if (name == "Diviner Of Distant"){
            cout<<"Is your character'speed more than 200 : ";
            Relic = Relic::DivinerOfDistant(askYesNo());
        }
        else if (name == "Eagle") 
            Relic = Relic::Eagle_Beaked_Helmet;
        else if (name == "Genius Brilliant") 
            Relic = Relic::GeniusBrilliant;
        else if (name == "Sun and Thunder") 
            Relic = Relic::Goddess_of_Sun_and_Thunder;
        else if (name == "Grand Duke") 
            Relic = Relic::Grand_Duke;
        else if (name == "Hero Wreath") 
            Relic = Relic::Hero_Wreath;
        else if (name == "Iron Cavalry") 
            Relic = Relic::Iron_Cavalry;
        else if (name == "Knight") 
            Relic = Relic::Knight;
        else if (name == "Magical Girl") 
            Relic = Relic::MagicalGirl;
        else if (name == "Dreamlit Actor" || name == "Dreamlit")
            Relic = Relic::DreamlitActor;
        else if (name == "Pair Set"){
            string firstStats,secondStats;
            cout<<"choose your first set";
            cin>>firstStats;
            cout<<"choose your second set";
            cin>>secondStats;
            Relic = Relic::pairSet(transString(firstStats),transString(secondStats));
        }
        else if (name == "Poet Dill") 
            Relic = Relic::Poet_Dill;
        else if (name == "Prisoner") 
            Relic = Relic::Prisoner;
        else if (name == "Sacerdos") 
            Relic = Relic::Sacerdos_Relived_Ordeal;
        else if (name == "Scholar") 
            Relic = Relic::Scholar;

        // --- Not Found Case ---
        else {
            cout << "Relic '" << name << "' not found! Please try again." << endl;
            found = false; 
        }
    }
}
void planarSelector(function<void(CharUnit *ptr)> &Planar){
        string name;
    bool found = false;
    while (!found) {
        cout << "Please Select Your Relic: ";
        std::getline(std::cin >> std::ws, name);
        found = true; 

        if (name == "Arcadia") 
            Planar = Planar::Arcadia;
        else if (name == "Bone Collection")
            Planar = Planar::Bone_Collection;
        else if (name == "Broken Keel")
            Planar = Planar::Broken_Keel;
        else if (name == "Firmanent Frontline"){
            cout<<"Is your character'speed more than 160 : ";
            Planar = Planar::FirmanentFrontline(askYesNo());
        }
        else if (name == "Giant Tree"){
            cout<<"Is your character'speed more than 180 : ";
            Planar = Planar::GiantTree(askYesNo());
        }
        else if (name == "Inert")
            Planar = Planar::Inert;
        else if (name == "Izumo") 
            Planar = Planar::Izumo;
        else if (name == "Kalpagni Lantern")
            Planar = Planar::Kalpagni_Lantern;
        else if (name == "Lushaka")
            Planar = Planar::Lushaka;
        else if (name == "Revelry") 
            Planar = Planar::Revelry;
        else if (name == "Rutilant")
            Planar = Planar::Rutilant;
        else if (name == "SpaceSealing")
            Planar = Planar::SpaceSealing;
        else if (name == "Talia") 
            Planar = Planar::Talia;
        else if (name == "Tengoku Livestream")
            Planar = Planar::TengokuLivestream;
        else if (name == "Punklorde Stage Zero" || name == "Punklorde")
            Planar = Planar::PunklordeStageZero;
        else if (name == "God's Moment of Joy" || name == "Moment of Joy")
            Planar = Planar::GodsMomentOfJoy;
        else if (name == "Subspace ASC Center" || name == "Subspace")
            Planar = Planar::SubspaceASCCenter;
        else if (name == "BananAmusement Park")
            Planar = Planar::The_Wondrous_BananAmusement_Park;
            
        // --- Not Found Case ---
        else {
            cout << "Planar '" << name << "' not found! Please try again." << endl;
            found = false; 
        }
    }
}
void enemySelector(){
    int tenemy;
    cout<<"How much enemy do you want : "<<endl;
    cin>>tenemy;
    cout<<"Do you want to configure enemy status by yourself? : "<<endl;
    if(askNoYes()){
        setupEnemy(158,160,{10,15},{200,300},{4,6},2,EnemyType::MAIN);
        setupEnemy(158,160,{10,10},{200,300},{4,6},2,EnemyType::ADJACENT);
    }
}
vector<CharSelect> charSelectList;
void buildSelector(){
    CharSelect nowSelect;
    charSelector(nowSelect.charSetup,nowSelect.eidolon);
    lightConeSelector(nowSelect.lc);
    relicSelector(nowSelect.Relic);
    planarSelector(nowSelect.Planar);
    charSelectList.push_back(nowSelect);
}