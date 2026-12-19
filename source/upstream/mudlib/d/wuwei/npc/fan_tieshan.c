// fan_tieshan.c — 樊鐵山：武威軍營的點兵官，在點兵臺派軍功差事（任務一）。
// ask 樊鐵山 about 差事：依軍階派一件差事；把證物交給他記軍功（軍人得戰場功勳、非軍人得銀兩）。
// 累計完成十件，ask 樊鐵山 about 腰牌 領武威虎符腰牌。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

#define TALLY_COUNT 10

// 差事：({ 名稱, 目標說明, 證物檔, 差事功勳, 最低軍階 })
private mixed *TASKS = ({
    ({ "清剿老松林匪首", "老松林的匪首徐彪",       "/d/oldpine/npc/obj/plate_gauntlets",      250, 1 }),
    ({ "肅清密林山寨",   "水嵐密林的大頭目",       "/d/swaylan/forest/npc/obj/bi_jade_armor",    350, 1 }),
    ({ "討伐密林大統領", "水嵐密林的大統領",       "/d/swaylan/forest/npc/obj/dragon_tiger_axe", 1000, 4 }),
    ({ "剿滅密林賊帥",   "水嵐密林的賊帥",         "/d/swaylan/forest/npc/obj/needle_sword",     1500, 4 }),
    ({ "擒殺野羊山二當家", "李家村外野羊山的二當家歐陽建", "/d/lee/npc/obj/black_stone_axe",   1200, 6 }),
    ({ "擒殺野羊山大當家", "李家村外野羊山的大當家西門智", "/custom/weapon/blunt/black_iron_hammer", 2000, 6 }),
});

void create()
{
    seteuid(getuid());
    set_name("樊鐵山", ({ "fan tieshan", "fan", "tieshan" }));
    set("title", "點兵官");
    set_race("human");
    set_class("soldier");
    set_level(45);
    set("gender", "male");
    set("age", 40);
    set("long", "樊鐵山是武威軍營的點兵官，站在點兵臺上居高臨下，嗓門一開，整個校場都聽得見。營中軍功差事的派遣與記功，都由他經手。\n");
    set_power("A");
    setup();
    carry_object("/d/npc/obj/iron_helmet")->wear();
    carry_object("/d/npc/obj/ring_armor")->wear();
    carry_object("/d/npc/obj/iron_girth")->wear();
    carry_object("/d/npc/obj/steel_boots")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

// 這位玩家這件差事現在能不能接（軍階夠、不在冷卻中：一歲，即上線 12 小時）。
private int available(object who, int i)
{
    if( RANK_D->query_rank(who) < TASKS[i][4] ) return 0;
    return who->query("age") > who->query("wuwei/task/age_" + i);
}

void accept_inquiry(object who, string key)
{
    int *ok, i, cur, n;
    object tally;

    if( key == "腰牌" || key == "虎符" ) {
        n = who->query("wuwei/task/count");
        if( n < TALLY_COUNT ) {
            command("say 差事還沒辦夠數，腰牌不能給你。");
            return;
        }
        if( who->query("custom_faction") != FACTION ) {
            command("say 腰牌是武威營軍功的憑證，不是自家人戴不得。");
            return;
        }
        foreach(tally in all_inventory(who))
            if( base_name(tally) == TIGER_TALLY ) {
                command("say 腰牌你不是已經有了嗎？");
                return;
            }
        tally = new(TIGER_TALLY);
        tally->set_owner(who);
        if( !tally->move(who) ) {
            destruct(tally);
            command("say 你身上拿不動了，先放下些東西再來。");
            return;
        }
        who->set("wuwei/task/tally", 1);
        command("say 辦了這麼多差事，營裡都看在眼裡，這條腰牌是你應得的。");
        return;
    }

    if( member_array(key, ({ "差事", "軍功", "任務", "軍務" })) == -1 ) {
        command("say 想領差事、記軍功，找我；要領腰牌，先把差事辦夠數。");
        return;
    }

    cur = who->query("wuwei/task/cur");
    if( cur > 0 ) {
        command("say 差事還沒辦完，回來做什麼？");
        return;
    }
    ok = ({});
    for( i = 0; i < sizeof(TASKS); i++ )
        if( available(who, i) ) ok += ({ i });
    if( !sizeof(ok) ) {
        command("say 差事剛派完，先歇一歇，過些時候再來領。");
        return;
    }
    i = ok[random(sizeof(ok))];
    who->set("wuwei/task/cur", i + 1);
    command("say 近來" + TASKS[i][1] + "作亂，你去把他身上的證物取回來，我便記你一功。");
}

// 交證物：對得上目前的差事就記功。
int accept_object(object who, object ob)
{
    int cur, merit;
    object money;

    if( !userp(who) ) return 0;
    cur = who->query("wuwei/task/cur");
    if( cur < 1 || base_name(ob) != TASKS[cur - 1][2] ) return 0;

    merit = TASKS[cur - 1][3];
    who->delete("wuwei/task/cur");
    who->set("wuwei/task/age_" + (cur - 1), who->query("age"));
    who->add("wuwei/task/count", 1);
    call_out("destroy_item", 1, ob);

    if( who->query_class() == "soldier" ) {
        who->gain_score("military service", merit);
        command("say 好，這一仗打得漂亮，功勞我給你記下了。");
    } else {
        money = new("/obj/money/silver");
        money->set_amount(merit / 10);
        if( !money->move(who) ) money->move(environment(who));
        command("say 好，這一仗打得漂亮，你不是軍中的人，這些銀兩是營裡的一點心意。");
    }
    if( who->query("wuwei/task/count") == TALLY_COUNT )
        command("say 辦了這麼多差事，營裡都看在眼裡，想領腰牌就來問我。");
    return 1;
}

void destroy_item(object ob)
{
    if( objectp(ob) ) destruct(ob);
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
