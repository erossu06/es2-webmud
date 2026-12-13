// /d/blackwind/npc/sen_chun.c — 黑風山寨 NPC：征西大將軍 神將（Sen chun），關在地牢。
// 謎題：把印鑑（/d/blackwind/obj/gold_seal）交給他，他道謝、鞠躬，傳授天雷鎚法後逃出地牢。
// 天雷鎚法：daemon/skill/thunder_hammer.c，設計見 docs/martial_arts/共通_天雷鎚法.md（使用者指示，2026-12-13）。
// 台詞照舊站紀錄。區域文件見 docs/AREA_BLACKWIND.md。

#include <ansi.h>
#include <npc.h>
inherit F_FIGHTER;

#define BUSY "blackwind/sen_chun"

void create()
{
    seteuid(getuid());
    set_name("神將", ({ "sen chun", "sen", "chun" }));
    set("title", "征西大將軍");
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 58);
    set("long", @LONG
一個披頭散髮的魁梧老將，手腳被鐵鍊鎖著，腰桿卻仍挺得筆直，眉宇間依稀可見當年統領大軍的威嚴。
LONG
    );
    set("chat_chance", 4);
    set("chat_msg", ({
        (: command, "say 最糟糕的是官印也弄丟了﹐叫我如何證明身份呢﹖" :),
        (: command, "say 唉﹗當年要不是落入敵人陷阱﹐也不會淪落到此啊﹗" :),
        (: command, "say 雖然事過境遷﹐如今還是無顏見江東父老啊﹗" :),
    }));
    set_skill("unarmed", 100);
    set_skill("dodge", 100);
    set_skill("parry", 100);
    set_power("A");
    setup();
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != "/d/blackwind/obj/gold_seal" ) return 0;
    if( query_temp(BUSY) ) return 0;
    set_temp(BUSY, 1);
    call_out("drop_item", 1, ob);
    call_out("thank", 1, who, 0);
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void thank(object who, int step)
{
    switch( step ) {
    case 0:
        command("say 多謝這位大俠﹐替我找回失落的官印。");
        command("emote 高興地把印鑑藏在懷裡。");
        break;
    case 1:
        command("emote 對所有在場的人鞠躬道謝﹗");
        break;
    case 2:
        if( objectp(who) && environment(who) == environment()
        &&  who->query_learn("thunder hammer") < who->skill_threshold("thunder hammer", 1) ) {
            command("say 末將就傳授我自創的獨門鎚法給你當作謝禮。");
            message_vision("$N將天雷鎚法的招式舞了一次給$n看。\n", this_object(), who);
            who->improve_skill_exact("thunder hammer",
                who->skill_threshold("thunder hammer", 1) - who->query_learn("thunder hammer"));
            tell_object(who, CYN "你學會了天雷鎚法。\n" NOR);
        }
        break;
    default:
        message_vision("$N隨後拱手一揖﹐轉身逃出地牢...\n", this_object());
        destruct(this_object());
        return;
    }
    call_out("thank", 1, who, step + 1);
}
