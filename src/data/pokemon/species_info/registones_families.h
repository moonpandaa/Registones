#ifdef __INTELLISENSE__
const struct SpeciesInfo gSpeciesInfoRegistones[] =
{
#endif

    // The plain Regi that Dr. Richards and Dr. Bruse wake up after gym 8.
    // It will evolve once, for good, into one of six forms. Those don't exist yet.
    [SPECIES_REGIMON] =
    {
        .baseHP        = 80,
        .baseAttack    = 80,
        .baseDefense   = 80,
        .baseSpeed     = 70,
        .baseSpAttack  = 80,
        .baseSpDefense = 80,
        .types = MON_TYPES(TYPE_NORMAL),
        .catchRate = 3,
        .expYield = 165,
        .evYield_HP = 1,
        .evYield_Defense = 1,
        .genderRatio = MON_GENDERLESS,
        .eggCycles = 80,
        .friendship = 35,
        .growthRate = GROWTH_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_CLEAR_BODY, ABILITY_NONE, ABILITY_STURDY },
        .bodyColor = BODY_COLOR_WHITE,
        .noFlip = TRUE,
        .speciesName = _("Regimon"),
        .cryId = CRY_GOLETT,
        .natDexNum = NATIONAL_DEX_REGIMON,
        .categoryName = _("Vessel"),
        .height = 8,
        .weight = 800,
        .description = COMPOUND_STRING(
            "A small stone Pokémon with a hollow in\n"
            "its chest. It is said to be waiting for\n"
            "one great power to fill it. Once it\n"
            "does, it will be changed forever."),
        .pokemonScale = 305,
        .pokemonOffset = 7,
        .trainerScale = 257,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Regimon,
        .frontPicSize = MON_COORDS_SIZE(56, 56),
        .frontPicYOffset = 7,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 20),
            ANIMCMD_FRAME(1, 30),
            ANIMCMD_FRAME(0, 20),
        ),
        .frontAnimId = ANIM_V_SHAKE,
        .backPic = gMonBackPic_Regimon,
        .backPicSize = MON_COORDS_SIZE(64, 56),
        .backPicYOffset = 8,
        .backAnimId = BACK_ANIM_H_SLIDE,
        .palette = gMonPalette_Regimon,
        .shinyPalette = gMonShinyPalette_Regimon,
        .iconSprite = gMonIcon_Regimon,
        .iconPalIndex = 2,
        .pokemonJumpType = PKMN_JUMP_TYPE_NONE,
        SHADOW(-1, 7, SHADOW_SIZE_M)
        FOOTPRINT(Regimon)
        OVERWORLD(
            sPicTable_Regimon,
            SIZE_32x32,
            SHADOW_SIZE_M,
            TRACKS_FOOT,
            sAnimTable_Following,
            gOverworldPalette_Regimon,
            gShinyOverworldPalette_Regimon
        )
        .isSubLegendary = TRUE,
        .isFrontierBanned = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,
        .levelUpLearnset = sRegimonLevelUpLearnset,
        .teachableLearnset = sRegigigasTeachableLearnset,
    },

#ifdef __INTELLISENSE__
};
#endif
