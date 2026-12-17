// npc.h

#ifndef __NPC_H__
#define __NPC_H__

// Reaction control modules

#define F_BANDIT		"/feature/npc/bandit.c"	// 土匪檔：戰場功勳、預設主動攻擊
#define F_ROGUE			"/feature/npc/rogue.c"	// 市井無賴型反應（原 F_BANDIT）
#define F_FIGHTER		"/feature/npc/fighter.c"
#define F_SOLDIER		"/feature/npc/soldier.c"
#define F_SCHOLAR		"/feature/npc/scholar.c"
#define F_VILLAGER		"/feature/npc/villager.c"

// Other functional modules

#define F_TRAVELER		"/feature/npc/traveler.c"
#define F_VENDOR		"/feature/npc/vendor.c"

inherit "/std/char/npc.c";

#endif
