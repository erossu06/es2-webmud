"""訊息欄分割（往上翻看先前訊息時上下兩區）與計時器頁面（使用者指示，2026-12-06）。"""
from pathlib import Path
R = Path(__file__).parents[1]
html = (R / 'web/index.html').read_text(encoding='utf-8')
app = (R / 'web/app.js').read_text(encoding='utf-8')
auto = (R / 'web/automation.js').read_text(encoding='utf-8')
css = (R / 'web/styles.css').read_text(encoding='utf-8')


def test_split_view_present():
    assert 'id="termSplit"' in html and 'id="terminalLive"' in html
    assert 'function openTermSplit()' in app and 'function closeTermSplit()' in app
    # 是否分割跟著「是否貼底」：往上翻就分割，回到最新就合回。
    assert 'syncTermSplit();}' in app and 'if(termSplitOn)appendLiveHtml(html,endsLine);' in app
    assert ':is(#terminal,#terminalLive)' in css and '.console-panel.term-split-on' in css


def test_timer_page_and_save_keeps_window():
    assert 'data-tmr-tab="options"' not in html and 'id="tmrLoopBtn"' in html and 'id="tmrFireAt"' in html
    assert "loop:tmrLoop" in auto
    # 確定只存檔、不關視窗；取消仍然關視窗。
    assert 'fillTriggerForm(saved);dialog.close()' not in auto and 'fillTimerForm(saved);dialog.close()' not in auto
    assert "fillTriggerForm(auto.state.triggers.find(x=>x.id===selectedTrigger)||null);dialog.close();" in auto


def test_ctrl_z_jumps_to_latest():
    # Ctrl+Z 回到最新訊息並取消分割（使用者指示，2026-12-17）；已在最新位置時不攔，保留復原。
    assert "if(e.key!=='z'&&e.key!=='Z'&&e.code!=='KeyZ')return;" in app
    assert "if(stickToBottom&&!termSplitOn)return;" in app
    assert "e.preventDefault();followLatest();input?.focus();" in app
    assert '捲到最新訊息（Ctrl+Z）' in html
