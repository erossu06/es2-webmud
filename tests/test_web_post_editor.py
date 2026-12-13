"""網頁「撰寫文章」視窗（docs/WEB_POST_EDITOR.md）：偵測編輯器提示、接上送出流程。"""
import json, shutil, subprocess
from pathlib import Path
R = Path(__file__).parents[1]
html = (R / 'web/index.html').read_text(encoding='utf-8')
app = (R / 'web/app.js').read_text(encoding='utf-8')
mod = (R / 'web/post_editor.js').read_text(encoding='utf-8')
edit = (R / 'source/upstream/mudlib/feature/user/edit.c').read_text(encoding='utf-8')

assert 'id="postWindow"' in html
for attr in ('data-post-text', 'data-post-send', 'data-post-quit', 'data-post-line', 'data-post-status', 'data-post-count'):
    assert attr in html and attr in mod, attr
assert "import {setupPostEditor} from './post_editor.js';" in app
assert "結束離開用 '.'" in edit and "結束離開用 '.'" in app   # 網頁靠這句提示認出編輯器
assert 'postEditor.onEditorStart()' in app and 'postEditor.onEditorEnd()' in app
for word in ('"."', '"~q"', '"~e"', '"webhud"'):
    assert f'line=={word}' in edit, word                        # 編輯器的保留行與網頁的 RESERVED 對得上
assert "new Set(['.','~q','~e','webhud'])" in mod
assert (R / 'docs/WEB_POST_EDITOR.md').exists()

node = shutil.which('node')
if node:
    js = ("import('" + (R / 'web/post_editor.js').as_uri() + "').then(m=>{"
          "console.log(JSON.stringify(m.toEditorLines('a\\n\\n.\\n~q\\n  b\\r\\n'+'長'.repeat(250)+'\\n\\n')))})")
    out = json.loads(subprocess.run([node, '-e', js], capture_output=True, text=True, check=True).stdout)
    assert out[:5] == ['a', '', ' .', ' ~q', '  b'], out
    assert out[5:] == ['長' * 200, '長' * 50], out
print('web post editor checks passed')
