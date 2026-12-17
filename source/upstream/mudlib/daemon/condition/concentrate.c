/* 凝神戒備（concentrate 指令）的警覺加成。NEW
 * 設計：docs/CONCENTRATE.md
 * 加成、計時、重新登入補回、時間到結束都沿用 wuto_effect.c 的共用邏輯：
 * data["apply"] = ([ "awarness": 加成 ])，data["until"] 是結束時間。 */
inherit "/daemon/condition/wuto_effect";

void end_message(object me, mapping data)
{
    tell_object(me, "你緊繃的心神慢慢鬆懈下來，四周細微的動靜又不再那麼清楚了。\n");
}
