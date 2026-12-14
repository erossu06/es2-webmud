// hockshop_storage.c
// 當鋪的倉庫（docs/PAWNSHOP_NETWORK.md）。HOCKSHOP_D 為每間當鋪各複製一間貨品倉庫，
// 另有一間典當倉庫（set("pawn_storage", 1)，只放典當物；每件記著是哪一間當的）。

inherit ROOM;

// 一次送出的文字不能超過 8192 個位元組（中文字一個佔 3），look 分段送出，每段留在這個長度以內。
#define LOOK_CHUNK 6000

void create()
{
	set("short", "當鋪的倉庫");
	set("long", "這裡是某間當鋪的儲藏室﹐你不該出現在這裡。\n");
	setup();
}

int clean_up()
{
	// Do not clean up ourself unless the shop is cleaned up.
	if( objectp(query("shop_ob")) ) return 1;
	destruct(this_object());
	return 0;
}

// 當鋪連線後不再有「放久了改上架」的機制（docs/PAWNSHOP_NETWORK.md，2026-10-23）。
// 原本的寫法把 pawned_time 打成 pwaned_time，這個機制從未生效。
void reset() { }

// 倉庫裡的東西可能上千件，一件一行會超過一次能送出的長度而整段消失（2026-12-09）。
// 改成相同的物品合成一行並標件數，並分段送出。
varargs int do_look(object me, string arg)
{
	mapping count = ([]);
	string *order = ({}), key, chunk, line;
	int total;

	if( arg ) return ::do_look(me, arg);

	foreach(object ob in all_inventory(this_object())) {
		if( ob == me || !ob->visible(me) ) continue;
		key = ob->short();
		if( undefinedp(count[key]) ) { count[key] = 0; order += ({ key }); }
		count[key]++;
		total++;
	}

	chunk = sprintf("%s - %s\n    %s", query("short"),
		wizardp(me) ? file_name(this_object()) : "", query("long"));
	chunk += total ? "這裡共有 " + sizeof(order) + " 種、" + total + " 件東西﹕\n"
		: "這裡空無一物。\n";
	foreach(key in order) {
		line = "  " + key + (count[key] > 1 ? "  共 " + count[key] + " 件" : "") + "\n";
		if( strlen(chunk) + strlen(line) > LOOK_CHUNK ) {
			tell_object(me, chunk);
			chunk = "";
		}
		chunk += line;
	}
	if( strlen(chunk) ) tell_object(me, chunk);
	return 1;
}
