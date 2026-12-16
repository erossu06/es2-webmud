/*---
description: Help files and "help" command settings
This include file is included by the help command (/cmds/usr/help).
---*/

/* Generic ES2 help topics live in /docs/help/.
   巫師專用的說明放 /docs/help/wiz/，玩家查不到。 */
#define PLAYER_HELP_DOC_PATHS ({ HELP_DIR })
#define WIZ_HELP_DOC_PATHS ({ HELP_DIR + "wiz/" })
