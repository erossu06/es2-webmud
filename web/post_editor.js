// 「撰寫文章」視窗：在公告欄 post、回覆（followup）或寫信時，遊戲進入逐行編輯器
// （feature/user/edit.c，提示「結束離開用 '.'…」）。網頁偵測到就打開這個視窗，
// 玩家在多行文字框裡寫好整篇，按「送出」後網頁替玩家一行一行送進編輯器，最後送「.」完成。
// 設計文件：docs/WEB_POST_EDITOR.md

const LINE_GAP_MS=40;      // 每行之間稍等一下：遊戲的輸入緩衝只有 2048 位元組，一次灌太多會被截掉
const LINE_MAX_BYTES=600;  // 單行太長就拆成幾行送，免得一行塞爆輸入緩衝
const DRAFT_KEY='es2-post-draft-v1';
const enc=new TextEncoder();
const bytes=s=>enc.encode(s).length;

// 編輯器把「.」「~q」「~e」「webhud」這幾行當成操作而不是內容；文章裡剛好有這種行，前面補一個空白。
const RESERVED=new Set(['.','~q','~e','webhud']);

export function toEditorLines(text){
  const out=[];
  for(let line of String(text??'').replace(/\r\n?/g,'\n').replace(/\n+$/,'').split('\n')){
    if(RESERVED.has(line))line=' '+line;
    if(bytes(line)<=LINE_MAX_BYTES){out.push(line);continue;}
    let cur='';
    for(const ch of line){
      if(bytes(cur+ch)>LINE_MAX_BYTES){out.push(cur);cur='';}
      cur+=ch;
    }
    if(cur)out.push(cur);
  }
  return out;
}

export function setupPostEditor({root,window:win,sendLine,isEditorActive}){
  if(!root)return {onEditorStart(){},onEditorEnd(){}};
  const area=root.querySelector('[data-post-text]');
  const status=root.querySelector('[data-post-status]');
  const sendBtn=root.querySelector('[data-post-send]');
  const quitBtn=root.querySelector('[data-post-quit]');
  const lineBtn=root.querySelector('[data-post-line]');
  const countEl=root.querySelector('[data-post-count]');
  let sending=false;

  try{area.value=localStorage.getItem(DRAFT_KEY)||'';}catch(_){}
  function saveDraft(){try{area.value?localStorage.setItem(DRAFT_KEY,area.value):localStorage.removeItem(DRAFT_KEY);}catch(_){}}
  function updateCount(){
    const lines=area.value?toEditorLines(area.value).length:0;
    countEl.textContent=`${[...area.value].length} 字，${lines} 行`;
  }
  function setStatus(msg){status.textContent=msg||'';status.hidden=!msg;}
  function setBusy(on){sending=on;sendBtn.disabled=quitBtn.disabled=lineBtn.disabled=area.readOnly=on;}
  area.addEventListener('input',()=>{saveDraft();updateCount();});
  // Ctrl+Enter（Mac 是 Cmd+Enter）直接送出。
  area.addEventListener('keydown',e=>{if(e.key==='Enter'&&(e.ctrlKey||e.metaKey)){e.preventDefault();submit();}});

  const wait=ms=>new Promise(r=>setTimeout(r,ms));
  async function submit(){
    if(sending)return;
    if(!isEditorActive()){setStatus('目前不在撰寫文章的狀態，請先在公告欄 post 一篇新文章。');return;}
    if(!area.value.trim()){setStatus('內容是空的。');area.focus();return;}
    const lines=toEditorLines(area.value);
    setBusy(true);setStatus('送出中…');
    try{
      for(let i=0;i<lines.length;i++){
        if(!isEditorActive())throw new Error('編輯狀態已經結束（可能是斷線了），內容還留在視窗裡。');
        if(!sendLine(lines[i]))throw new Error('連線中斷，內容還留在視窗裡。');
        setStatus(`送出中… ${i+1}/${lines.length}`);
        await wait(LINE_GAP_MS);
      }
      if(!sendLine('.'))throw new Error('連線中斷，內容還留在視窗裡。');
      area.value='';saveDraft();updateCount();setStatus('');
      win.close();
    }catch(err){setStatus(err.message);}
    finally{setBusy(false);}
  }
  sendBtn.addEventListener('click',submit);
  quitBtn.addEventListener('click',()=>{
    if(sending)return;
    if(area.value.trim()&&!confirm('放棄這篇文章？內容會清掉。'))return;
    if(isEditorActive())sendLine('~q');
    area.value='';saveDraft();updateCount();setStatus('');win.close();
  });
  // 改回在訊息欄一行一行打：視窗關掉，內容留著，遊戲的編輯器不受影響。
  lineBtn.addEventListener('click',()=>win.close());
  updateCount();

  return {
    // 遊戲剛進入逐行編輯器。
    onEditorStart(){
      setStatus('');setBusy(false);updateCount();
      win.open();
      requestAnimationFrame(()=>area.focus());
    },
    // 編輯器結束（玩家在訊息欄打了「.」或「~q」、或斷線）。
    onEditorEnd(){
      if(sending)return;
      if(win.isOpen())win.close();
    },
  };
}
