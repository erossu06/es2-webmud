// jiang_changying.c — 姜長纓：武威軍營的槍術教頭，在校場教武威槍法、擒拿術與虎賁陣訣。
// 傳授：acquire <技能> from jiang。條件由各武功檔的 valid_learn() 判定（docs/WUWEI_RANK_AND_GEAR.md）。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

void create()
{
    seteuid(getuid());
    set_name("姜長纓", ({ "jiang changying", "jiang", "changying" }));
    set("title", "槍術教頭");
    set_race("human");
    set_class("soldier");
    set_level(40);
    set("gender", "male");
    set("age", 42);
    set("long", "姜長纓是武威軍營的槍術教頭，一桿長槍使了二十年，雙手粗礪得像老樹皮，講話不多，說一句算一句。\n");
    set_power("A");
    setup();
    // 會傳授的武功（acquire 要求師父自己會這項技能）。
    foreach(string sk in ({ "wuwei_pike", "wuwei_grapple", "tiger_array" }))
        set_skill(sk, 70);
    carry_object("/d/npc/obj/iron_helmet")->wear();
    carry_object("/d/npc/obj/steel_armor")->wear();
    carry_object("/d/npc/obj/steel_boots")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

int accept_info(object ob, string type)
{
    return type == "skills";
}

int acquire_skill(object me, string skill)
{
    object daemon;

    switch( skill ) {
    case "wuwei_pike":
    case "wuwei_grapple":
    case "tiger_array":
        break;
    default:
        return 0;
    }

    if( me->query("custom_faction") != FACTION ) {
        command("say 武威營的功夫，不傳外人。");
        return 0;
    }
    if( me->query("soldier/from_fighter") ) {
        command("say 你原是練家子出身，武威營的這門功夫傳不得你。");
        return 0;
    }
    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) ) {
        command("say 入門的要訣已經傳給你了，往後全看你自己。");
        return 0;
    }
    daemon = SKILL_D(skill);
    if( objectp(daemon) && !daemon->valid_learn(me) ) {
        switch( skill ) {
        case "tiger_array":
            if( me->query_score("military service") >= 30000 )
                command("say 連槍都沒學好，談什麼陣？先回去練。");
            else
                command("say 你的戰功...還不夠啊，這門本事等你再攢點功勳再來找我吧。");
            break;
        case "wuwei_grapple":
            command("say 你的戰功...還不夠啊，這門本事等你再攢點功勳再來找我吧。");
            break;
        default:
            return 0;
        }
        return 0;
    }

    switch( skill ) {
    case "wuwei_pike":    command("say 槍是死的，人是活的，先把站樁站穩了再說。"); break;
    case "wuwei_grapple": command("say 戰功夠分量了，這套拿法拿去，營中擒奸捕賊都靠它。"); break;
    default:              command("say 槍法練穩了才能談陣，一個人的槍再快，抵不過一營人的陣。"); break;
    }
    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "姜長纓將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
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
