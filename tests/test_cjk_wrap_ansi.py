"""cjk_wrap() 算寬度時不把 ANSI 顏色碼算進去（2026-12-19，偷襲得手訊息在「往前」後面提早斷行）。"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'
NO_LINE_START = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')


def wrap(s, width=70):
    """照 adm/simul_efun/utf8.c 的 cjk_wrap(str, width, -1) 換行（保留原本的換行）。"""
    out, n, esc = '', 0, 0
    for ch in s:
        if esc == 1:
            out += ch
            esc = 2 if ch == '[' else 0
            continue
        if esc == 2:
            out += ch
            if len(ch.encode()) == 1 and 0x40 <= ord(ch) <= 0x7e:
                esc = 0
            continue
        if ch == '\x1b':
            out += ch
            esc = 1
            continue
        w = 2 if len(ch.encode()) > 1 else 1
        if ch == '\n':
            out += ch
            n = 0
            continue
        if (w > 1 or ch == ' ') and n + w > width and ch not in NO_LINE_START:
            out += '\n'
            n = 0
        if ch == ' ' and n == 0:
            continue
        out += ch
        n += w
    return out


def test_lpc_skips_ansi_codes():
    s = (MUD / 'adm/simul_efun/utf8.c').read_text(encoding='utf-8')
    body = s[s.index('varargs string cjk_wrap ('):s.index('// cjk_pad()')]
    assert 'if (ch == "\\x1b") {' in body
    assert 'in_escape = (ch == "[") ? 2 : 0;' in body
    assert 'ch[0] >= 0x40 && ch[0] <= 0x7e' in body
    # 色碼要在算寬度之前處理掉。
    assert body.index('if (ch == "\\x1b") {') < body.index('char_width = (strlen (ch) > 1) ? 2 : 1;')


def test_backstab_message_stays_one_line():
    msg = ('\x1b[1;33m妳偷襲假人得手，見他一時反應不過來，臉露獰笑'
           '，老實不客氣地往前進逼一步。\n\x1b[0m')
    assert wrap(msg) == msg


def test_colour_codes_do_not_shift_break_point():
    plain = '一二三四五六七八九十' * 5
    coloured = '\x1b[1;33m' + plain[:3] + '\x1b[0m\x1b[1;31m' + plain[3:] + '\x1b[0m'
    strip = lambda t: t.replace('\x1b[1;33m', '').replace('\x1b[0m', '').replace('\x1b[1;31m', '')
    assert strip(wrap(coloured)) == wrap(plain)
    assert wrap(plain).index('\n') == 35
