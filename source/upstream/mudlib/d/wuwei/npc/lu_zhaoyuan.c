// lu_zhaoyuan.c — 呂招遠：武威軍營的徵兵官，接待入伍（徵兵處的徵兵石，d/wuwei/obj/recruit_stone.c）。
// 入伍後可以向他請教單手槍與雙手槍的基本功（acquire pike from lu；acquire twohanded pike from lu）。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

// 入伍後可以教的基本功：單手槍、雙手槍。
private string *taught_skills = ({ "pike", "twohanded pike" });

void create()
{
    seteuid(getuid());
    set_name("呂招遠", ({ "lu zhaoyuan", "lu", "zhaoyuan" }));
    set("title", "徵兵官");
    set_race("human");
    set_class("soldier");
    set_level(30);
    set("gender", "male");
    set("age", 38);
    set("long", "呂招遠是武威軍營負責招募新兵的徵兵官，身形壯實，一雙眼睛上下打量人時像在挑兵器。想從軍的人，請向他辦理入伍 (enlist) 手續。\n");
    set_power("B");
    setup();
    foreach(string sk in taught_skills)
        set_skill(sk, 70);
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

int accept_info(object ob, string type)
{
    return type == "skills";
}

int acquire_skill(object who, string skill)
{
    if( member_array(skill, taught_skills) == -1 ) return 0;
    if( who->query("custom_faction") != FACTION ) {
        command("say 武威營的人才教，你先入伍再說。");
        return 0;
    }
    if( who->query_learn(skill) ) {
        command("say 這門底子我早就教過你了，往後全看你自己。");
        return 0;
    }
    command("say 兵刃的底子，我先教你。");
    who->set_skill(skill, 1);
    who->set_learn(skill, 1);
    tell_object(who, CYN + "呂招遠把「" + to_chinese(skill) + "」的基本招式教給了你。\n" NOR);
    return 1;
}

// 徵兵石 enlist 成功後呼叫：一句一句慢慢說，每步都確認新兵還在。
private int still_here(object who)
{
    return who && environment(who) == environment(this_object());
}

void welcome_recruit(object who)
{
    if( !still_here(who) ) return;
    command("say 願意為朝廷出力，是條好漢；既然入了武威軍營，就守武威的規矩。");
    call_out("welcome_recruit_2", 2, who);
}

void welcome_recruit_2(object who)
{
    if( !still_here(who) ) return;
    command("emote 在名冊上添了一筆，抬頭上下打量你。");
    call_out("welcome_recruit_3", 2, who);
}

void welcome_recruit_3(object who)
{
    if( !still_here(who) ) return;
    command("say 槍是軍中的根本，想學槍法就來找我，進營之後去校場找槍術教頭。");
    call_out("welcome_recruit_4", 2, who);
}

void welcome_recruit_4(object who)
{
    if( !still_here(who) ) return;
    tell_object(who, HIY "你在徵兵石上按下手印，正式成為武威軍營的一名軍人！\n" NOR);
}

// 繼承官兵檔但不主動追殺有官府記號的人（使用者指示，2026-12-17）。
void init()
{
    mixed mark = query("vendetta_mark");

    // 不追殺殺過官兵的人（使用者指示，2026-12-17）：系統在見面時（init）依記仇標記出手，
    // 這段期間暫時拿掉標記；標記本身保留，被殺時兇手照樣會被記仇。
    delete("vendetta_mark");
    ::init();
    set("vendetta_mark", mark);
}
