// Pokémon Emerald Champions: the Mauville collector's gift ("The Waiting Game", build mode, 5 Dec 2026).
// A collector in Mauville gives one Pokémon, once. The more badges the player holds when claiming it,
// the better the pool; he offers three Pokémon from it and the player takes one (or waits).
// The three offers come from the save's trainer ID and the badge count, so talking again can't reroll them.
// The Pokémon's level is 60% of the current level cap, like a honey tree, and it gets 3 perfect IVs.
#include "global.h"
#include "caps.h"
#include "event_data.h"
#include "mauville_gift.h"
#include "new_game.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/species.h"

static const u16 sPoolThreeBadges[] = {
    SPECIES_SKARMORY, SPECIES_MAWILE, SPECIES_SABLEYE, SPECIES_ABSOL, SPECIES_DRUDDIGON, SPECIES_SIGILYPH,
};
static const u16 sPoolFourBadges[] = {
    SPECIES_AXEW, SPECIES_HONEDGE, SPECIES_LARVESTA, SPECIES_CUFANT, SPECIES_MIMIKYU, SPECIES_ROTOM,
};
static const u16 sPoolFiveBadges[] = {
    SPECIES_BAGON, SPECIES_BELDUM, SPECIES_DEINO, SPECIES_JANGMO_O, SPECIES_FRIGIBAX, SPECIES_DREEPY,
};

u32 MauvilleGift_CountBadges(void)
{
    u32 i, count = 0;
    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
    {
        if (FlagGet(i))
            count++;
    }
    return count;
}

// The index-th of three different offers for this badge count; SPECIES_NONE below three badges.
u16 MauvilleGift_GetOffer(u32 badges, u32 index, u32 seed)
{
    const u16 *pool;
    u32 size, first, step;

    if (badges < 3)
        return SPECIES_NONE;
    if (badges == 3)
        pool = sPoolThreeBadges, size = ARRAY_COUNT(sPoolThreeBadges);
    else if (badges == 4)
        pool = sPoolFourBadges, size = ARRAY_COUNT(sPoolFourBadges);
    else
        pool = sPoolFiveBadges, size = ARRAY_COUNT(sPoolFiveBadges);

    seed = seed * 2654435761u + badges * 40503u;
    first = (seed >> 8) % size;
    // Every pool has 6 Pokémon; a step of 1, 2, 4 or 5 gives three different slots (3 would repeat).
    step = 1 + ((seed >> 20) % (size - 1));
    if (step * 2 == size)
        step = 1;
    return pool[(first + index * step) % size];
}

// Special: VAR_0x8004-6 get the three offers (SPECIES_NONE below three badges), VAR_0x8007 the level,
// VAR_0x8008 the badge count.
void MauvilleGift_Roll(void)
{
    u32 badges = MauvilleGift_CountBadges();
    u32 seed = GetTrainerId(gSaveBlock2Ptr->playerTrainerId);
    u32 level = GetCurrentLevelCap() * 60 / 100;

    gSpecialVar_0x8004 = MauvilleGift_GetOffer(badges, 0, seed);
    gSpecialVar_0x8005 = MauvilleGift_GetOffer(badges, 1, seed);
    gSpecialVar_0x8006 = MauvilleGift_GetOffer(badges, 2, seed);
    gSpecialVar_0x8007 = level < 5 ? 5 : level;
    gSpecialVar_0x8008 = badges;
}
