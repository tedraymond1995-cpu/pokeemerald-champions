#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "constants/opponents.h"
#include "pokemon.h"


u32 GetCurrentLevelCap(void)
{
    // Pokémon Emerald Champions level caps, in Run & Bun's gym order:
    // Brawly, Roxanne, Wattson, Norman, Flannery, Winona, Tate & Liza, Juan.
    // Each entry is the cap until that flag is set, so the list follows play order,
    // not badge numbers (Brawly's Knuckle Badge is FLAG_BADGE02_GET, for example).
    // Decided: 12 for the first boss, 16 for the Slateport museum, 20 for gym 1, 24 for gym 2,
    // 98 for the Elite Four. The rest is a draft. A trainer counts once their trainer flag is
    // set (defeated).
    // Story splits (Mt. Pyre, the hideouts, the post-gym-8 section) will add
    // their own story-flag entries in order.
    static const u32 sLevelCapFlagMap[][2] =
    {
        {TRAINER_FLAGS_START + TRAINER_GRUNT_PETALBURG_WOODS, 12}, // Aqua grunt in Petalburg Woods (first boss)
        {TRAINER_FLAGS_START + TRAINER_GRUNT_MUSEUM_2, 16}, // Back-to-back Aqua grunts, Slateport museum
        {FLAG_BADGE02_GET, 20}, // Brawly (Knuckle Badge)
        {FLAG_BADGE01_GET, 24}, // Roxanne (Stone Badge)
        {FLAG_BADGE03_GET, 30}, // Wattson (Dynamo Badge)
        {FLAG_BADGE05_GET, 38}, // Norman (Balance Badge)
        {TRAINER_FLAGS_START + TRAINER_COURTNEY_METEOR_FALLS, 42}, // Magma grunt and Courtney, Meteor Falls (Fallarbor split boss)
        {FLAG_BADGE04_GET, 46}, // Flannery (Heat Badge)
        {TRAINER_FLAGS_START + TRAINER_SHELLY_WEATHER_INSTITUTE, 50}, // Aqua Admin Shelly, Weather Institute (Pokémon Emerald Champions)
        {FLAG_BADGE06_GET, 55}, // Winona (Feather Badge)
        {TRAINER_FLAGS_START + TRAINER_GRUNT_MT_PYRE_4, 58}, // Aqua Admin Matt, Mt. Pyre summit (Pokémon Emerald Champions)
        {TRAINER_FLAGS_START + TRAINER_MAXIE_MAGMA_HIDEOUT, 60}, // Maxie, Magma Hideout (Pokémon Emerald Champions)
        {TRAINER_FLAGS_START + TRAINER_MATT, 62}, // Aqua Admin Matt, Aqua Hideout (Pokémon Emerald Champions)
        {FLAG_BADGE07_GET, 65}, // Tate & Liza (Mind Badge)
        {TRAINER_FLAGS_START + TRAINER_MAXIE_MOSSDEEP, 68}, // Maxie and Tabitha with Steven, Space Center (Pokémon Emerald Champions)
        {TRAINER_FLAGS_START + TRAINER_ARCHIE, 72}, // Archie, Seafloor Cavern (Pokémon Emerald Champions)
        {FLAG_BADGE08_GET, 75}, // Juan (Rain Badge)
        {TRAINER_FLAGS_START + TRAINER_KEVIN, 80}, // Lucian, Grimsley and Caitlin back to back, Pacifidlog (Pokémon Emerald Champions)
        {TRAINER_FLAGS_START + TRAINER_PAXTON, 85}, // Drayden, Sealed Chamber (Pokémon Emerald Champions)
        {TRAINER_FLAGS_START + TRAINER_WALLY_VR_1, 90}, // Wally, Victory Road (Pokémon Emerald Champions)
        {FLAG_IS_CHAMPION, 98}, // Elite Four and Champion
    };

    u32 i;

    if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
    {
        for (i = 0; i < ARRAY_COUNT(sLevelCapFlagMap); i++)
        {
            if (!FlagGet(sLevelCapFlagMap[i][0]))
                return sLevelCapFlagMap[i][1];
        }
    }
    else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
    {
        return VarGet(B_LEVEL_CAP_VARIABLE);
    }

    return MAX_LEVEL;
}

u32 GetSoftLevelCapExpValue(u32 level, u32 expValue)
{
    static const u32 sExpScalingDown[5] = { 4, 8, 16, 32, 64 };
    static const u32 sExpScalingUp[5]   = { 16, 8, 4, 2, 1 };

    u32 levelDifference;
    u32 currentLevelCap = GetCurrentLevelCap();

    if (B_EXP_CAP_TYPE == EXP_CAP_NONE)
        return expValue;

    if (level < currentLevelCap)
    {
        if (B_LEVEL_CAP_EXP_UP)
        {
            levelDifference = currentLevelCap - level;
            if (levelDifference > ARRAY_COUNT(sExpScalingUp) - 1)
                return expValue + (expValue / sExpScalingUp[ARRAY_COUNT(sExpScalingUp) - 1]);
            else
                return expValue + (expValue / sExpScalingUp[levelDifference]);
        }
        else
        {
            return expValue;
        }
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_HARD)
    {
        return 0;
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_SOFT)
    {
        levelDifference = level - currentLevelCap;
        if (levelDifference > ARRAY_COUNT(sExpScalingDown) - 1)
            return expValue / sExpScalingDown[ARRAY_COUNT(sExpScalingDown) - 1];
        else
            return expValue / sExpScalingDown[levelDifference];
    }
    else
    {
       return expValue;
    }
}

u32 GetCurrentEVCap(void)
{
    static const u16 sEvCapFlagMap[][2] = {
        // Define EV caps for each milestone
        {FLAG_BADGE01_GET, MAX_TOTAL_EVS *  1 / 17},
        {FLAG_BADGE02_GET, MAX_TOTAL_EVS *  3 / 17},
        {FLAG_BADGE03_GET, MAX_TOTAL_EVS *  5 / 17},
        {FLAG_BADGE04_GET, MAX_TOTAL_EVS *  7 / 17},
        {FLAG_BADGE05_GET, MAX_TOTAL_EVS *  9 / 17},
        {FLAG_BADGE06_GET, MAX_TOTAL_EVS * 11 / 17},
        {FLAG_BADGE07_GET, MAX_TOTAL_EVS * 13 / 17},
        {FLAG_BADGE08_GET, MAX_TOTAL_EVS * 15 / 17},
        {FLAG_IS_CHAMPION, MAX_TOTAL_EVS},
    };

    if (B_EV_CAP_TYPE == EV_CAP_FLAG_LIST)
    {
        for (u32 evCap = 0; evCap < ARRAY_COUNT(sEvCapFlagMap); evCap++)
        {
            if (!FlagGet(sEvCapFlagMap[evCap][0]))
                return sEvCapFlagMap[evCap][1];
        }
    }
    else if (B_EV_CAP_TYPE == EV_CAP_VARIABLE)
    {
        return VarGet(B_EV_CAP_VARIABLE);
    }
    else if (B_EV_CAP_TYPE == EV_CAP_NO_GAIN)
    {
        return 0;
    }

    return MAX_TOTAL_EVS;
}

// Pokémon Emerald Champions: lets scripts read the current level cap (Mega guards warn when they're over it)
void ScriptGetLevelCap(void)
{
    gSpecialVar_Result = GetCurrentLevelCap();
}
