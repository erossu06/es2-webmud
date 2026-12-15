// /d/blackwind/obj/gold_box.c — 黃金寶盒：西廂房轉動盆栽枝幹才會從牆邊移出來；打開（不用鑰匙）拿到印鑑。
// 敘述照舊站紀錄。區域文件見 docs/AREA_BLACKWIND.md。

inherit ITEM;

void init()
{
    add_action("do_open", "open");
}

void create()
{
    seteuid(getuid());   // 打開時要 new() 印鑑，沒有 euid 會失敗
    set_name("黃金寶盒", ({ "gold box", "box" }));
    set_weight(30000);
    set("unit", "個");
    set("long", "一個正發出耀眼的金光的寶盒﹐不知道裡面藏著什麼寶貝。\n");
    set("no_get", "寶盒牢牢地嵌在牆邊﹐搬不動。\n");
    set("value", 0);
}

int do_open(string arg)
{
    object me = this_player(), seal;

    if( !arg ) return 0;
    if( arg != "寶盒" && arg != "黃金寶盒" && strsrch(arg, "box") < 0 ) return 0;
    if( query("opened") ) {
        write("寶盒已經打開了﹐裡面空空如也。\n");
        return 1;
    }
    set("opened", 1);
    seal = new("/d/blackwind/obj/gold_seal");
    message_vision("$N把寶盒打開﹐發現裡面藏著一個印鑑﹐還用黃色絲布裝飾著﹐$N順手拿了起來。\n", me);
    if( !seal->move(me) ) seal->move(environment());
    return 1;
}
