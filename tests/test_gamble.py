"""金錢賭坊十八仔（docs/GAMBLE_EIGHTEEN.md，使用者決定 2026-12-19）的靜態檢查。"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
ROOM = MUD / 'd/qiaoyin/gamble.c'
NPC = MUD / 'd/qiaoyin/npc/gamer.c'


def read(p):
    return p.read_text(encoding='utf-8')


def test_room():
    s = read(ROOM)
    assert 'set("short", "金錢賭坊");' in s
    assert 'set("no_fight", 1);' in s and 'set("no_steal", 1);' in s
    assert '__DIR__"npc/gamer" : 1' in s
    assert '"賭桌"' in s and '下注 (bet)' in s     # 指令提示只在 look 賭桌
    long = re.search(r'@LONG\n(.*?)\nLONG', s, re.S).group(1)
    assert 'bet' not in long


def test_dealer_rules():
    s = read(NPC)
    assert 'set_name("冷面鬼手", ({ "gamer" }));' in s
    assert 'set("nickname", "逼機王");' in s and 'set("title", "金錢賭坊老闆");' in s
    for d in ('#define MIN_BET         1', '#define MAX_BET         50', '#define MAX_PLAYERS     10',
              '#define JOIN_SECONDS    (ROAD_OPEN ? 30 : 5)', '#define MAX_THROWS      3', '#define TEST_WIZARD     "cuteming"',
              '#define IDLE_SECONDS    (ROAD_OPEN ? 600 : 60)'):
        assert d in s, d
    assert 'message("channel:gamble"' in s
    assert '金錢賭坊開業囉！歡迎舊雨新知蒞臨金錢賭坊。' in s
    assert '金錢賭坊由於目前沒有顧客，暫時停業。' in s
    assert '"本回合由莊家贏。"' in s and '"本回合由" + implode(winners, "、") + "贏。"' in s
    # 下注時只檢查，開擲時才收錢；斷線的人跳過
    assert 'pay_money(amount * GOLD_VALUE, 1)' in s and 'if( !interactive(who) ) continue;' in s


def test_road_open():
    # 2026-12-19 測試完畢開路：北大街往西接賭坊，gamble 公告改全服。
    assert '"west" : __DIR__"gamble"' in read(MUD / 'd/qiaoyin/north_street3.c')
    assert '西邊一家賭坊垂著藍布簾子' in read(MUD / 'd/qiaoyin/north_street3.c')
    assert '#define ROAD_OPEN       1' in read(NPC)


def test_gamble_channel():
    assert '({ "event", "gamble" })' in read(MUD / 'cmds/usr/tune.c')
    login = read(MUD / 'adm/daemons/logind.c')
    assert '({ "chat", "rumor", "event", "gamble" })' in login
    assert 'gamble_channel_migrated' in login


def test_help():
    h = read(MUD / 'docs/help/gamble.txt')
    assert 'bet <兩數>' in h and 'tune gamble' in h
