// Pokémon Emerald Champions: the special the Mega guards use to read the level cap
#include "global.h"
#include "caps.h"
#include "event_data.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("ScriptGetLevelCap puts the current level cap in VAR_RESULT")
{
    VarSet(VAR_RESULT, 0);
    RUN_OVERWORLD_SCRIPT(
        special ScriptGetLevelCap;
    );
    EXPECT_EQ(VarGet(VAR_RESULT), GetCurrentLevelCap());
    EXPECT_GT(VarGet(VAR_RESULT), 0);
}
