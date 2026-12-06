// Pokémon Emerald Champions: the Mauville collector's gift (src/mauville_gift.c).
#include "global.h"
#include "mauville_gift.h"
#include "test/test.h"

TEST("Mauville collector offers nothing below three badges")
{
    EXPECT_EQ(MauvilleGift_GetOffer(0, 0, 12345), SPECIES_NONE);
    EXPECT_EQ(MauvilleGift_GetOffer(2, 2, 12345), SPECIES_NONE);
}

TEST("Mauville collector always offers three different Pokemon")
{
    u32 badges, seed;
    for (badges = 3; badges <= 8; badges++)
    {
        for (seed = 0; seed < 2000; seed += 7)
        {
            u16 a = MauvilleGift_GetOffer(badges, 0, seed * 2654435761u);
            u16 b = MauvilleGift_GetOffer(badges, 1, seed * 2654435761u);
            u16 c = MauvilleGift_GetOffer(badges, 2, seed * 2654435761u);
            EXPECT_NE(a, SPECIES_NONE);
            EXPECT_NE(a, b);
            EXPECT_NE(a, c);
            EXPECT_NE(b, c);
        }
    }
}

TEST("Mauville collector offers pseudo-legendaries from five badges")
{
    u16 s = MauvilleGift_GetOffer(5, 0, 777);
    EXPECT(s == SPECIES_BAGON || s == SPECIES_BELDUM || s == SPECIES_DEINO || s == SPECIES_JANGMO_O || s == SPECIES_FRIGIBAX || s == SPECIES_DREEPY);
}
