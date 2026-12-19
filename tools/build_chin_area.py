#!/usr/bin/env python3
"""青邪宮區域（d/chin）：由 docs/maps/青邪.xlsx（經 tools/build_qingxie_design.py 整理）產生全部房間檔。

設計文件：docs/AREA_CHIN.md。執行：python3 tools/build_chin_area.py
房間檔是產生的；改房間敘述請改 tools/build_qingxie_design.py 的 NEW／TYPO 後重跑，
有特殊指令的房間（SPECIAL）改這支。
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_qingxie_design as D  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
OUT = MUD / 'd' / 'chin'
AREA = '青邪宮'
OUTDOORS = {'F42', 'H44', 'J44', 'R44', 'T44', 'P42', 'N44', 'P44', 'R46', 'T48', 'V48', 'P46', 'N54', 'N56',
            'N38', 'N40', 'L42', 'N36'}

# 還沒做、先不放的 NPC（使用者決定）：劉乙忘玄、白齊
NPC_FILE = {k: '/' + v[0][:-2] for k, v in D.MADE.items() if v[1] != 'hold'}


def lpc(s):
    return s.replace('\\', '\\\\').replace('"', '\\"')


# ───────────── 有指令的房間 ─────────────
def common_guard():
    return ('    if( me->is_busy() || me->is_fighting() )\n'
            '        return notify_fail("你現在沒有辦法這麼做。\\n");\n')


SPECIAL = {}

SPECIAL['H12'] = dict(
    detail={'古井': '一口年代久遠的古井，井口爬滿青苔，向下望去黑黝黝的不見底，似乎可以跳 (jump) 下去。'},
    init=[('do_jump', 'jump')],
    code='''/* jump 古井：跳進井底（J12）。 */
int do_jump(string arg)
{
    object me = this_player();

    if( arg != "古井" ) return notify_fail("你要往哪裡跳？\\n");
%s    tell_object(me, "你探頭望了望黑黝黝的井口，深吸一口氣，縱身跳了下去。\\n");
    message("vision", me->name() + "縱身跳進了古井。\\n", this_object(), ({ me }));
    if( !me->move(__DIR__"j12") ) return 1;
    message("vision", me->name() + "從上頭跳了下來，落在爛泥裡。\\n", environment(me), ({ me }));
    return 1;
}
''' % common_guard())

SPECIAL['Z14'] = dict(
    detail={'古牆': '一面可能是你一生中從未見過的黃土色巨牆，它看起來老到隨時會倒塌的樣子。',
            '雜草': '你仔細地察看了一下這堆雜草，竟發現雜草堆把牆底的一個人大的破洞遮住了，看來鑽 (enter) 得進去！',
            '破洞': '牆底一個人大的破洞，被雜草遮得嚴嚴實實，看來鑽 (enter) 得進去。'},
    init=[('do_enter', 'enter')],
    code='''/* enter 破洞：鑽進古牆內（Z12）。 */
int do_enter(string arg)
{
    object me = this_player();

    if( arg != "破洞" ) return notify_fail("你要進去哪裡？\\n");
%s    tell_object(me, "你緊緊地把自己縮起來，奮力地朝洞裡鑽了進去。\\n");
    message("vision", me->name() + "縮起身子，朝牆底的破洞裡鑽了進去。\\n", this_object(), ({ me }));
    if( !me->move(__DIR__"z12") ) return 1;
    message("vision", me->name() + "從破洞裡鑽了進來。\\n", environment(me), ({ me }));
    return 1;
}
''' % common_guard())

SPECIAL['Z12'] = dict(
    detail={'深綠色的霧氣': '一團濃稠狀的霧氣，若你膽大一點，可以試著將自己浸 (immerse) 下去……',
            '霧氣': '一團濃稠狀的霧氣，若你膽大一點，可以試著將自己浸 (immerse) 下去……'},
    init=[('do_immerse', 'immerse')],
    code='''/* immerse 深綠色的霧氣：浸進霧裡，吃一點苦頭（暫定效果：損耗少許氣血，設計表只有敘述）。 */
int do_immerse(string arg)
{
    object me = this_player();

    if( arg != "深綠色的霧氣" && arg != "霧氣" ) return notify_fail("你要浸進什麼裡？\\n");
%s    tell_object(me, "你緩緩走向古牆邊，將自己整個人浸在濃厚的深綠霧息中！\\n"
        "你突然一聲慘叫，綠色霧氣像蛇一般竄進你的胸口！！！\\n");
    message("vision", me->name() + "緩緩走向古牆邊，將自己整個人浸進了深綠色的霧氣中，隨即發出一聲慘叫！\\n", this_object(), ({ me }));
    me->receive_damage(5 + random(10));
    return 1;
}
''' % common_guard())

SPECIAL['N30'] = dict(
    detail={'桃木桌': '一張用上等桃木手工巧製成的書桌，上面放著一個銅製的筆筒。',
            '筆筒': '這個筆筒經你仔細察勘後竟然發現它似乎可以轉動 (roll)。'},
    init=[('do_roll', 'roll')],
    code='''/* roll 筆筒：留下記號，個人讓雜物倉（F16）往北通往傳武廳的暗道顯現；走進傳武廳或離線前一直有效，重複下指令不會讓暗道消失。 */
int do_roll(string arg)
{
    object me = this_player();

    if( arg != "筆筒" ) return notify_fail("你要轉什麼？\\n");
%s    me->set_temp("chin/pen_rolled", 1);
    tell_object(me, "你兩手用力將銅筆筒轉了一圈，突然隱約聽到似乎在北邊方向傳來「轟通！轟通！」的聲音。\\n");
    message("vision", me->name() + "兩手用力將桌上的銅筆筒轉了一圈。\\n", this_object(), ({ me }));
    return 1;
}
''' % common_guard())

SPECIAL['F14'] = dict(
    code='''/* 從雜物倉（F16）的暗道走進傳武廳，內書房（N30）轉筆筒留下的記號就用掉了；想再走暗道要回去重轉。 */
void init()
{
    ::init();
    this_player()->delete_temp("chin/pen_rolled");
}
''')

SPECIAL['F16'] = dict(
    code='''/* 雜物倉往北通往傳武廳（F14）的暗道：內書房（N30）轉過筆筒、身上有記號（chin/pen_rolled）的人才看得見、走得過。
   記號在走進傳武廳時清掉（f14.c）；跟著沒記號的人，帶頭的人往北走不過去時，跟隨者的記號也一起失效。 */
void init()
{
    ::init();
    add_action("do_north", "go");
    add_action("do_north", "north");
}

int do_north(string arg)
{
    object me = this_player(), ob;
    string dir = query_verb() == "go" ? arg : query_verb();

    if( dir != "north" || me->query_temp("chin/pen_rolled") ) return 0;
    foreach(ob in all_inventory(this_object()))
        if( ob != me && ob->query_leader() == me ) ob->delete_temp("chin/pen_rolled");
    return 0;
}

varargs mixed query(string prop, int raw)
{
    mixed data = ::query(prop, raw);
    object me = this_player();
    mapping shown;
    string dir;

    if( raw || (objectp(me) && me->query_temp("chin/pen_rolled")) ) return data;
    if( prop == "exits/north" ) return 0;
    if( prop == "exits" && mapp(data) ) {
        shown = ([]);
        foreach(dir in keys(data))
            if( dir != "north" ) shown[dir] = data[dir];
        return shown;
    }
    return data;
}
''')

SPECIAL['V46'] = dict(
    code='''/* 劉尚民擋往車廂（V44）的路；擋不擋、說什麼由他自己判斷（劉愾之的信任務串，使用者，2026-12-14）。 */
int valid_leave(object me, string dir)
{
    object guard;
    string msg;

    if( dir == "north" && objectp(guard = present("liu shang min", this_object()))
    &&  function_exists("block", guard) && stringp(msg = guard->block(me)) )
        return notify_fail(msg);
    return ::valid_leave(me, dir);
}
''')

SPECIAL['R14'] = dict(
    detail={'爛泥塘': '大大的爛泥塘裡有隻老牛在，你可以試叫 (whistle) 牠看看。'},
    init=[('do_whistle', 'whistle')],
    code='''/* whistle：吹口哨叫泥塘裡的踏天神牛（女兒村匕法解謎，使用者定案，2026-12-20）：
   - 每一輪重生（房間重置）只叫得出一頭；這一輪的已經被殺，或還在泥塘邊，吹了不會再出來。
   - 平時只有午時前後一個時辰（巳、午、未，遊戲時間 9:00～14:59）叫得出來；
     身上帶著尋找小金鼠標記（聽語小梅說過小雪雪）的人不論何時都叫得出來。
   - 叫不出來時只有老牛懶洋洋的反應，不說原因。 */
#define OX          "/d/chin/npc/old_ox"
#define Q_ASKED     "daughter_dagger/asked"

#include <localtime.h>

object ox;          // 這一輪叫出來的踏天神牛
int ox_spawned;     // 這一輪已經叫出過

private int ox_hour()
{
    int hour = NATURE_D->game_time(1)[LT_HOUR];
    return hour >= 9 && hour < 15;
}

int do_whistle(string arg)
{
    object me = this_player();

%s    tell_object(me, "你撮起嘴唇吹了一聲響亮的口哨。\\n");
    message("vision", me->name() + "撮起嘴唇吹了一聲響亮的口哨。\\n", this_object(), ({ me }));
    if( objectp(ox) && environment(ox) == this_object() ) return 1;   // 這一輪的還在泥塘邊
    if( ox_spawned || (!me->query_temp(Q_ASKED) && !ox_hour()) ) {
        tell_room(this_object(), "泥塘裡的老牛懶洋洋地抬了抬眼皮，哞了一聲，又把頭埋回泥裡去了。\\n");
        return 1;
    }
    ox = new(OX);
    ox->move(this_object());
    ox_spawned = 1;
    tell_room(this_object(), "泥塘裡的老牛甩了甩尾巴，慢吞吞地爬了上來。\\n");
    return 1;
}

/* 房間重置就是新的一輪：上一頭已經死了，下一個人才叫得出新的。
   上一頭還活著就留著，這一輪仍算牠。 */
void reset()
{
    ::reset();
    if( !objectp(ox) ) ox_spawned = 0;
}
''' % common_guard())

SPECIAL['J48'] = dict(
    detail={'綠沼': '一潭深綠色的臭泥沼，你看不出它有多深……若你膽子夠大可以試著去觸碰 (touch) 它。'},
    init=[('do_touch', 'touch')],
    code='''/* touch 綠沼：引出鬼臉蟾（鬼臉蟾 NPC 做好後才會出現，還沒做時只有那段描述）。 */
#define TOAD "/d/chin/npc/ghost_toad"

int do_touch(string arg)
{
    object me = this_player(), toad;

    if( arg != "綠沼" ) return notify_fail("你要摸什麼？\\n");
%s    tell_object(me, "你把右手按在綠沼的表面……你似乎感到有什麼東西爬上了你的手背！\\n");
    message("vision", me->name() + "伸手按向綠沼的表面。\\n", this_object(), ({ me }));
    if( file_size(TOAD + ".c") > 0 && !objectp(present("ghost toad", this_object())) ) {
        toad = new(TOAD);
        toad->move(this_object());
        tell_room(this_object(), "一隻鬼臉蟾從泥沼裡爬了出來！\\n");
    }
    return 1;
}
''' % common_guard())


# ───────────── 房間檔 ─────────────
# 對外出口：後山 N56 往西南接太乙觀叉路口（使用者定案，2026-12-10，docs/AREA_TAIYI.md）。
EXTERNAL = {'N56': {'southwest': '/d/taiyi/fork'}}
# 設計表沒有的出口：傳武廳 F14 往北接橫骨房 F12（使用者定案，2026-12-13，人人看得見）。
EXTRA_EXITS = {'F14': {'north': 'F12'}}


def exits_block(ex, code=None):
    lines = ['    set("exits", ([']
    for d, t in ex.items():
        lines.append('        "%s" : __DIR__"%s",' % (d, t.lower()))
    for d, t in EXTRA_EXITS.get(code, {}).items():
        lines.append('        "%s" : __DIR__"%s",' % (d, t.lower()))
    for d, t in EXTERNAL.get(code, {}).items():
        lines.append('        "%s" : "%s",' % (d, t))
    lines.append('    ]));')
    return '\n'.join(lines)


def npc_block(room, grass_npc):
    cnt = {}
    for n in room['npc']:
        if n['made'] and n['made'] in NPC_FILE:
            cnt[NPC_FILE[n['made']]] = cnt.get(NPC_FILE[n['made']], 0) + n['count']
    # 草原的動物：設計表寫在草原那一列，開頭是格子代號（例「F34 狻猊 破蠡」）
    for n in grass_npc or []:
        if n['text'].startswith(room['code'] + ' ') and n['made'] in NPC_FILE:
            cnt[NPC_FILE[n['made']]] = cnt.get(NPC_FILE[n['made']], 0) + n['count']
    for f, c in D.EXTRA_NPC.get(room['code'], []):
        cnt['/' + f[:-2]] = cnt.get('/' + f[:-2], 0) + c
    if not cnt:
        return ''
    lines = ['    set("objects", ([']
    lines += ['        "%s" : %d,' % (f, c) for f, c in cnt.items()]
    lines.append('    ]));')
    return '\n'.join(lines)


def room_file(code, r, ex, edges_secret, grass_npc=None):
    sp = SPECIAL.get(code, {})
    shop = code == 'L44'
    base = 'HOCKSHOP' if shop else 'ROOM'
    out = ['// /%s — %s（%s）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。' % (
        r['file'], r['name'], code), '', '#include <room.h>', '', 'inherit %s;' % base, '']
    if code in ('N36', 'L42'):
        # 詩句、牌樓圖要保留換行，房間敘述（long）會被自動折行，所以放在 extra_room_desc()
        rows = ['    return'] + ['        "%s\\n"' % lpc(t) for t in r['tail']] + ['        ;']
        out += ['string extra_room_desc()', '{'] + rows + ['}', '']
    if sp.get('init'):
        out += ['void init()', '{', '    ::init();']
        out += ['    add_action("%s", "%s");' % (f, v) for f, v in sp['init']]
        out += ['}', '']
    if sp.get('code'):
        out += [sp['code'], '']
    out += ['void create()', '{', '    set("short", "%s");' % r['name'], '    set("long", @LONG', r['long'] if r['long'] else '', 'LONG', '    );']
    for k, v in sp.get('detail', {}).items():
        out.append('    set("detail/%s", "%s");' % (k, v))
    out.append(exits_block(ex[code], code))
    nb = npc_block(r, grass_npc)
    if nb:
        out.append(nb)
    if code in OUTDOORS or r.get('grass'):
        out.append('    set("outdoors", "chin");')
    if shop:
        out.append('    set("no_fight", 1);   // 當鋪是非戰區（使用者指示，2026-12-08）')
    out.append('    set("map/area", "%s");' % AREA)
    if r['layer'] != '地面':
        out.append('    set("map/layer", "%s");' % r['layer'])
    out += ['    setup();']
    if not sp.get('code') and not sp.get('init') and code not in ('N36', 'L42'):
        out.append('    replace_program(%s);' % base)
    out += ['}', '']
    return '\n'.join(out)


# ───────────── 八穴鬼徑（F12、maze2～maze8） ─────────────
def maze_file(i):
    """八穴鬼徑第 i 間：走錯方向（回橫骨房）時先給一段迷路的敘述。"""
    n, f, name, _, shown, ok, npcs, carving = D.MAZE[i - 1]
    ex = D.maze_exits(i)
    out = ['// /d/chin/%s.c — 八穴鬼徑第%s關：%s。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；'
           '由 tools/build_chin_area.py 產生。' % (f, '一二三四五六七八'[i - 1], name), '',
           '#include <room.h>', '', 'inherit ROOM;', '']
    if carving:
        out += ['string extra_room_desc()', '{', '    return'] + \
               ['        "    %s\\n"' % lpc(t) for t in carving] + ['        ;', '}', '']
    out += ['/* 八條小徑只有一條通往下一關，其他的都在霧裡繞回橫骨房。 */',
            'int valid_leave(object me, string dir)',
            '{',
            '    if( query("exits/" + dir) == __DIR__"f12" && userp(me) )',
            '        tell_object(me, "你走進漆黑的小徑，暗藍色的霧氣越來越濃，摸索了半天，眼前竟又是橫骨房的八角大廳。\\n");',
            '    return ::valid_leave(me, dir);',
            '}', '',
            'void create()', '{', '    set("short", "%s");' % name,
            '    set("long", @LONG', D.maze_long(i), 'LONG', '    );']
    out.append('    set("exits", ([')
    out += ['        "%s" : __DIR__"%s",' % (d, t) for d, t in ex.items()]
    out.append('    ]));')
    out.append('    set("objects", ([')
    out += ['        __DIR__"npc/%s" : %d,' % (f2, c) for f2, c in npcs]
    out.append('    ]));')
    out += ['    set("map/area", "%s");' % AREA, '    set("map/layer", "地下");', '    setup();', '}', '']
    return '\n'.join(out)


def main():
    rooms, ex, cmd, edges, special, grass_npc, probs, cells, grid = D.main()
    assert not probs, probs
    OUT.mkdir(parents=True, exist_ok=True)
    for code, r in rooms.items():
        path = MUD / r['file']
        path.write_text(room_file(code, r, ex, D.SECRET, grass_npc), encoding='utf-8')
    for i in range(1, len(D.MAZE) + 1):
        (OUT / (D.MAZE[i - 1][1] + '.c')).write_text(maze_file(i), encoding='utf-8')
    print('寫出房間', len(rooms))


if __name__ == '__main__':
    main()
