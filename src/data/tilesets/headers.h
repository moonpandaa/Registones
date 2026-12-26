#include "fieldmap.h"

// Whether a palette has a night version, located at ((x + 9) % 16).pal
#define SWAP_PAL(x) ((x) < NUM_PALS_IN_PRIMARY ? 1 << (x) : 1 << ((x) - NUM_PALS_IN_PRIMARY))

const struct Tileset gTileset_SecretBase =
{
    .isCompressed = FALSE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SecretBase,
    .palettes = gTilesetPalettes_SecretBase,
    .metatiles = gMetatiles_SecretBasePrimary,
    .metatileAttributes = gMetatileAttributes_SecretBasePrimary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseRedCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseRedCave,
    .palettes = gTilesetPalettes_SecretBaseRedCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset *const gTilesetPointer_SecretBase = &gTileset_SecretBase;
const struct Tileset *const gTilesetPointer_SecretBaseRedCave = &gTileset_SecretBaseRedCave;

#if !IS_FRLG

const struct Tileset gTileset_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_General,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Petalburg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Petalburg,
    .palettes = gTilesetPalettes_Petalburg,
    .metatiles = gMetatiles_Petalburg,
    .metatileAttributes = gMetatileAttributes_Petalburg,
    .callback = InitTilesetAnim_Petalburg,
};

const struct Tileset gTileset_Rustboro =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Rustboro,
    .palettes = gTilesetPalettes_Rustboro,
    .metatiles = gMetatiles_Rustboro,
    .metatileAttributes = gMetatileAttributes_Rustboro,
    .callback = InitTilesetAnim_Rustboro,
};

const struct Tileset gTileset_Dewford =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Dewford,
    .palettes = gTilesetPalettes_Dewford,
    .metatiles = gMetatiles_Dewford,
    .metatileAttributes = gMetatileAttributes_Dewford,
    .callback = InitTilesetAnim_Dewford,
};

const struct Tileset gTileset_Slateport =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Slateport,
    .palettes = gTilesetPalettes_Slateport,
    .metatiles = gMetatiles_Slateport,
    .metatileAttributes = gMetatileAttributes_Slateport,
    .callback = InitTilesetAnim_Slateport,
};

const struct Tileset gTileset_Mauville =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mauville,
    .palettes = gTilesetPalettes_Mauville,
    .metatiles = gMetatiles_Mauville,
    .metatileAttributes = gMetatileAttributes_Mauville,
    .callback = InitTilesetAnim_Mauville,
};

const struct Tileset gTileset_Lavaridge =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lavaridge,
    .palettes = gTilesetPalettes_Lavaridge,
    .metatiles = gMetatiles_Lavaridge,
    .metatileAttributes = gMetatileAttributes_Lavaridge,
    .callback = InitTilesetAnim_Lavaridge,
};

const struct Tileset gTileset_Fallarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fallarbor,
    .palettes = gTilesetPalettes_Fallarbor,
    .metatiles = gMetatiles_Fallarbor,
    .metatileAttributes = gMetatileAttributes_Fallarbor,
    .callback = InitTilesetAnim_Fallarbor,
};

const struct Tileset gTileset_Fortree =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fortree,
    .palettes = gTilesetPalettes_Fortree,
    .metatiles = gMetatiles_Fortree,
    .metatileAttributes = gMetatileAttributes_Fortree,
    .callback = InitTilesetAnim_Fortree,
};

const struct Tileset gTileset_Lilycove =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lilycove,
    .palettes = gTilesetPalettes_Lilycove,
    .metatiles = gMetatiles_Lilycove,
    .metatileAttributes = gMetatileAttributes_Lilycove,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_Mossdeep =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mossdeep,
    .palettes = gTilesetPalettes_Mossdeep,
    .metatiles = gMetatiles_Mossdeep,
    .metatileAttributes = gMetatileAttributes_Mossdeep,
    .callback = InitTilesetAnim_Mossdeep,
};

const struct Tileset gTileset_EverGrande =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EverGrande,
    .palettes = gTilesetPalettes_EverGrande,
    .metatiles = gMetatiles_EverGrande,
    .metatileAttributes = gMetatileAttributes_EverGrande,
    .callback = InitTilesetAnim_EverGrande,
};

const struct Tileset gTileset_Pacifidlog =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Pacifidlog,
    .palettes = gTilesetPalettes_Pacifidlog,
    .metatiles = gMetatiles_Pacifidlog,
    .metatileAttributes = gMetatileAttributes_Pacifidlog,
    .callback = InitTilesetAnim_Pacifidlog,
};

const struct Tileset gTileset_Sootopolis =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Sootopolis,
    .palettes = gTilesetPalettes_Sootopolis,
    .metatiles = gMetatiles_Sootopolis,
    .metatileAttributes = gMetatileAttributes_Sootopolis,
    .callback = InitTilesetAnim_Sootopolis,
};

const struct Tileset gTileset_BattleFrontierOutsideWest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideWest,
    .palettes = gTilesetPalettes_BattleFrontierOutsideWest,
    .metatiles = gMetatiles_BattleFrontierOutsideWest,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideWest,
    .callback = InitTilesetAnim_BattleFrontierOutsideWest,
};

const struct Tileset gTileset_BattleFrontierOutsideEast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideEast,
    .palettes = gTilesetPalettes_BattleFrontierOutsideEast,
    .metatiles = gMetatiles_BattleFrontierOutsideEast,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideEast,
    .callback = InitTilesetAnim_BattleFrontierOutsideEast,
};

const struct Tileset gTileset_Building =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_InsideBuilding,
    .palettes = gTilesetPalettes_InsideBuilding,
    .metatiles = gMetatiles_InsideBuilding,
    .metatileAttributes = gMetatileAttributes_InsideBuilding,
    .callback = InitTilesetAnim_Building,
};

const struct Tileset gTileset_Shop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Shop,
    .palettes = gTilesetPalettes_Shop,
    .metatiles = gMetatiles_Shop,
    .metatileAttributes = gMetatileAttributes_Shop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter,
    .palettes = gTilesetPalettes_PokemonCenter,
    .metatiles = gMetatiles_PokemonCenter,
    .metatileAttributes = gMetatileAttributes_PokemonCenter,
    .callback = NULL,
};

const struct Tileset gTileset_Cave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave,
    .palettes = gTilesetPalettes_Cave,
    .metatiles = gMetatiles_Cave,
    .metatileAttributes = gMetatileAttributes_Cave,
    .callback = InitTilesetAnim_Cave,
};

const struct Tileset gTileset_PokemonSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonSchool,
    .palettes = gTilesetPalettes_PokemonSchool,
    .metatiles = gMetatiles_PokemonSchool,
    .metatileAttributes = gMetatileAttributes_PokemonSchool,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonFanClub =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonFanClub,
    .palettes = gTilesetPalettes_PokemonFanClub,
    .metatiles = gMetatiles_PokemonFanClub,
    .metatileAttributes = gMetatileAttributes_PokemonFanClub,
    .callback = NULL,
};

const struct Tileset gTileset_Unused1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused1,
    .palettes = gTilesetPalettes_Unused1,
    .metatiles = gMetatiles_Unused1,
    .metatileAttributes = gMetatileAttributes_Unused1,
    .callback = NULL,
};

const struct Tileset gTileset_MeteorFalls =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MeteorFalls,
    .palettes = gTilesetPalettes_MeteorFalls,
    .metatiles = gMetatiles_MeteorFalls,
    .metatileAttributes = gMetatileAttributes_MeteorFalls,
    .callback = NULL,
};

const struct Tileset gTileset_OceanicMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OceanicMuseum,
    .palettes = gTilesetPalettes_OceanicMuseum,
    .metatiles = gMetatiles_OceanicMuseum,
    .metatileAttributes = gMetatileAttributes_OceanicMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub,
    .palettes = gTilesetPalettes_CableClub,
    .metatiles = gMetatiles_CableClub,
    .metatileAttributes = gMetatileAttributes_CableClub,
    .callback = NULL,
};

const struct Tileset gTileset_SeashoreHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeashoreHouse,
    .palettes = gTilesetPalettes_SeashoreHouse,
    .metatiles = gMetatiles_SeashoreHouse,
    .metatileAttributes = gMetatileAttributes_SeashoreHouse,
    .callback = NULL,
};

const struct Tileset gTileset_PrettyPetalFlowerShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PrettyPetalFlowerShop,
    .palettes = gTilesetPalettes_PrettyPetalFlowerShop,
    .metatiles = gMetatiles_PrettyPetalFlowerShop,
    .metatileAttributes = gMetatileAttributes_PrettyPetalFlowerShop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonDayCare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonDayCare,
    .palettes = gTilesetPalettes_PokemonDayCare,
    .metatiles = gMetatiles_PokemonDayCare,
    .metatileAttributes = gMetatileAttributes_PokemonDayCare,
    .callback = NULL,
};

const struct Tileset gTileset_Facility =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Facility,
    .palettes = gTilesetPalettes_Facility,
    .metatiles = gMetatiles_Facility,
    .metatileAttributes = gMetatileAttributes_Facility,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop,
    .palettes = gTilesetPalettes_BikeShop,
    .metatiles = gMetatiles_BikeShop,
    .metatileAttributes = gMetatileAttributes_BikeShop,
    .callback = InitTilesetAnim_BikeShop,
};

const struct Tileset gTileset_RusturfTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RusturfTunnel,
    .palettes = gTilesetPalettes_RusturfTunnel,
    .metatiles = gMetatiles_RusturfTunnel,
    .metatileAttributes = gMetatileAttributes_RusturfTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBrownCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBrownCave,
    .palettes = gTilesetPalettes_SecretBaseBrownCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseTree =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseTree,
    .palettes = gTilesetPalettes_SecretBaseTree,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseShrub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseShrub,
    .palettes = gTilesetPalettes_SecretBaseShrub,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBlueCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBlueCave,
    .palettes = gTilesetPalettes_SecretBaseBlueCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseYellowCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseYellowCave,
    .palettes = gTilesetPalettes_SecretBaseYellowCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_InsideOfTruck =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideOfTruck,
    .palettes = gTilesetPalettes_InsideOfTruck,
    .metatiles = gMetatiles_InsideOfTruck,
    .metatileAttributes = gMetatileAttributes_InsideOfTruck,
    .callback = NULL,
};

const struct Tileset gTileset_Unused2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused2,
    .palettes = gTilesetPalettes_Unused2,
    .metatiles = gMetatiles_Unused2,
    .metatileAttributes = gMetatileAttributes_Unused2,
    .callback = NULL,
};

const struct Tileset gTileset_Contest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Contest,
    .palettes = gTilesetPalettes_Contest,
    .metatiles = gMetatiles_Contest,
    .metatileAttributes = gMetatileAttributes_Contest,
    .callback = NULL,
};

const struct Tileset gTileset_LilycoveMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LilycoveMuseum,
    .palettes = gTilesetPalettes_LilycoveMuseum,
    .metatiles = gMetatiles_LilycoveMuseum,
    .metatileAttributes = gMetatileAttributes_LilycoveMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_BrendansMaysHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BrendansMaysHouse,
    .palettes = gTilesetPalettes_BrendansMaysHouse,
    .metatiles = gMetatiles_BrendansMaysHouse,
    .metatileAttributes = gMetatileAttributes_BrendansMaysHouse,
    .callback = NULL,
};

const struct Tileset gTileset_Lab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab,
    .palettes = gTilesetPalettes_Lab,
    .metatiles = gMetatiles_Lab,
    .metatileAttributes = gMetatileAttributes_Lab,
    .callback = NULL,
};

const struct Tileset gTileset_Underwater =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Underwater,
    .palettes = gTilesetPalettes_Underwater,
    .metatiles = gMetatiles_Underwater,
    .metatileAttributes = gMetatileAttributes_Underwater,
    .callback = InitTilesetAnim_Underwater,
};

const struct Tileset gTileset_PetalburgGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PetalburgGym,
    .palettes = gTilesetPalettes_PetalburgGym,
    .metatiles = gMetatiles_PetalburgGym,
    .metatileAttributes = gMetatileAttributes_PetalburgGym,
    .callback = NULL,
};

const struct Tileset gTileset_SootopolisGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SootopolisGym,
    .palettes = gTilesetPalettes_SootopolisGym,
    .metatiles = gMetatiles_SootopolisGym,
    .metatileAttributes = gMetatileAttributes_SootopolisGym,
    .callback = InitTilesetAnim_SootopolisGym,
};

const struct Tileset gTileset_GenericBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding,
    .palettes = gTilesetPalettes_GenericBuilding,
    .metatiles = gMetatiles_GenericBuilding,
    .metatileAttributes = gMetatileAttributes_GenericBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGameCorner,
    .palettes = gTilesetPalettes_MauvilleGameCorner,
    .metatiles = gMetatiles_MauvilleGameCorner,
    .metatileAttributes = gMetatileAttributes_MauvilleGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_RustboroGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RustboroGym,
    .palettes = gTilesetPalettes_RustboroGym,
    .metatiles = gMetatiles_RustboroGym,
    .metatileAttributes = gMetatileAttributes_RustboroGym,
    .callback = NULL,
};

const struct Tileset gTileset_DewfordGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DewfordGym,
    .palettes = gTilesetPalettes_DewfordGym,
    .metatiles = gMetatiles_DewfordGym,
    .metatileAttributes = gMetatileAttributes_DewfordGym,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGym,
    .palettes = gTilesetPalettes_MauvilleGym,
    .metatiles = gMetatiles_MauvilleGym,
    .metatileAttributes = gMetatileAttributes_MauvilleGym,
    .callback = InitTilesetAnim_MauvilleGym,
};

const struct Tileset gTileset_LavaridgeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavaridgeGym,
    .palettes = gTilesetPalettes_LavaridgeGym,
    .metatiles = gMetatiles_LavaridgeGym,
    .metatileAttributes = gMetatileAttributes_LavaridgeGym,
    .callback = NULL,
};

const struct Tileset gTileset_TrickHousePuzzle =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrickHousePuzzle,
    .palettes = gTilesetPalettes_TrickHousePuzzle,
    .metatiles = gMetatiles_TrickHousePuzzle,
    .metatileAttributes = gMetatileAttributes_TrickHousePuzzle,
    .callback = NULL,
};

const struct Tileset gTileset_FortreeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FortreeGym,
    .palettes = gTilesetPalettes_FortreeGym,
    .metatiles = gMetatiles_FortreeGym,
    .metatileAttributes = gMetatileAttributes_FortreeGym,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGym,
    .palettes = gTilesetPalettes_MossdeepGym,
    .metatiles = gMetatiles_MossdeepGym,
    .metatileAttributes = gMetatileAttributes_MossdeepGym,
    .callback = NULL,
};

const struct Tileset gTileset_InsideShip =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideShip,
    .palettes = gTilesetPalettes_InsideShip,
    .metatiles = gMetatiles_InsideShip,
    .metatileAttributes = gMetatileAttributes_InsideShip,
    .callback = NULL,
};

const struct Tileset gTileset_LeagueCain =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueCain,
    .palettes = gTilesetPalettes_LeagueCain,
    .metatiles = gMetatiles_LeagueCain,
    .metatileAttributes = gMetatileAttributes_LeagueCain,
    .callback = InitTilesetAnim_LeagueCain,
};

const struct Tileset gTileset_LeagueHela =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueHela,
    .palettes = gTilesetPalettes_LeagueHela,
    .metatiles = gMetatiles_LeagueHela,
    .metatileAttributes = gMetatileAttributes_LeagueHela,
    .callback = InitTilesetAnim_LeagueHela,
};

const struct Tileset gTileset_LeagueArmageddon =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueArmageddon,
    .palettes = gTilesetPalettes_LeagueArmageddon,
    .metatiles = gMetatiles_LeagueArmageddon,
    .metatileAttributes = gMetatileAttributes_LeagueArmageddon,
    .callback = InitTilesetAnim_LeagueArmageddon,
};

const struct Tileset gTileset_SalemSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SalemSchool,
    .palettes = gTilesetPalettes_SalemSchool,
    .metatiles = gMetatiles_SalemSchool,
    .metatileAttributes = gMetatileAttributes_SalemSchool,
    .callback = InitTilesetAnim_SalemSchool,
};

const struct Tileset gTileset_StrikesSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_StrikesSchool,
    .palettes = gTilesetPalettes_StrikesSchool,
    .metatiles = gMetatiles_StrikesSchool,
    .metatileAttributes = gMetatileAttributes_StrikesSchool,
    .callback = InitTilesetAnim_StrikesSchool,
};

const struct Tileset gTileset_RoundRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoundRoom,
    .palettes = gTilesetPalettes_RoundRoom,
    .metatiles = gMetatiles_RoundRoom,
    .metatileAttributes = gMetatileAttributes_RoundRoom,
    .callback = InitTilesetAnim_RoundRoom,
};

const struct Tileset gTileset_Bunker =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Bunker,
    .palettes = gTilesetPalettes_Bunker,
    .metatiles = gMetatiles_Bunker,
    .metatileAttributes = gMetatileAttributes_Bunker,
    .callback = InitTilesetAnim_Bunker,
};

const struct Tileset gTileset_StillWater =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_StillWater,
    .palettes = gTilesetPalettes_StillWater,
    .metatiles = gMetatiles_StillWater,
    .metatileAttributes = gMetatileAttributes_StillWater,
    .callback = NULL,
};

const struct Tileset gTileset_StillWaterFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_StillWaterFar,
    .palettes = gTilesetPalettes_StillWaterFar,
    .metatiles = gMetatiles_StillWaterFar,
    .metatileAttributes = gMetatileAttributes_StillWaterFar,
    .callback = NULL,
};

const struct Tileset gTileset_PathEnd =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_PathEnd,
    .palettes = gTilesetPalettes_PathEnd,
    .metatiles = gMetatiles_PathEnd,
    .metatileAttributes = gMetatileAttributes_PathEnd,
    .callback = NULL,
};

const struct Tileset gTileset_PathEndFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PathEndFar,
    .palettes = gTilesetPalettes_PathEndFar,
    .metatiles = gMetatiles_PathEndFar,
    .metatileAttributes = gMetatileAttributes_PathEndFar,
    .callback = NULL,
};

const struct Tileset gTileset_Dinner =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Dinner,
    .palettes = gTilesetPalettes_Dinner,
    .metatiles = gMetatiles_Dinner,
    .metatileAttributes = gMetatileAttributes_Dinner,
    .callback = NULL,
};

const struct Tileset gTileset_DinnerFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DinnerFar,
    .palettes = gTilesetPalettes_DinnerFar,
    .metatiles = gMetatiles_DinnerFar,
    .metatileAttributes = gMetatileAttributes_DinnerFar,
    .callback = NULL,
};

const struct Tileset gTileset_WadePage1 =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WadePage1,
    .palettes = gTilesetPalettes_WadePage1,
    .metatiles = gMetatiles_WadePage1,
    .metatileAttributes = gMetatileAttributes_WadePage1,
    .callback = NULL,
};

const struct Tileset gTileset_WadePage1Far =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WadePage1Far,
    .palettes = gTilesetPalettes_WadePage1Far,
    .metatiles = gMetatiles_WadePage1Far,
    .metatileAttributes = gMetatileAttributes_WadePage1Far,
    .callback = NULL,
};

const struct Tileset gTileset_WadeLava =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WadeLava,
    .palettes = gTilesetPalettes_WadeLava,
    .metatiles = gMetatiles_WadeLava,
    .metatileAttributes = gMetatileAttributes_WadeLava,
    .callback = NULL,
};

const struct Tileset gTileset_WadeLavaFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WadeLavaFar,
    .palettes = gTilesetPalettes_WadeLavaFar,
    .metatiles = gMetatiles_WadeLavaFar,
    .metatileAttributes = gMetatileAttributes_WadeLavaFar,
    .callback = NULL,
};

const struct Tileset gTileset_WadeWrong =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WadeWrong,
    .palettes = gTilesetPalettes_WadeWrong,
    .metatiles = gMetatiles_WadeWrong,
    .metatileAttributes = gMetatileAttributes_WadeWrong,
    .callback = NULL,
};

const struct Tileset gTileset_WadeWrongFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WadeWrongFar,
    .palettes = gTilesetPalettes_WadeWrongFar,
    .metatiles = gMetatiles_WadeWrongFar,
    .metatileAttributes = gMetatileAttributes_WadeWrongFar,
    .callback = NULL,
};

const struct Tileset gTileset_WadeMaze =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WadeMaze,
    .palettes = gTilesetPalettes_WadeMaze,
    .metatiles = gMetatiles_WadeMaze,
    .metatileAttributes = gMetatileAttributes_WadeMaze,
    .callback = NULL,
};

const struct Tileset gTileset_WadeMazeFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WadeMazeFar,
    .palettes = gTilesetPalettes_WadeMazeFar,
    .metatiles = gMetatiles_WadeMazeFar,
    .metatileAttributes = gMetatileAttributes_WadeMazeFar,
    .callback = NULL,
};

const struct Tileset gTileset_WadeCastle =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WadeCastle,
    .palettes = gTilesetPalettes_WadeCastle,
    .metatiles = gMetatiles_WadeCastle,
    .metatileAttributes = gMetatileAttributes_WadeCastle,
    .callback = NULL,
};

const struct Tileset gTileset_WadeCastleFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WadeCastleFar,
    .palettes = gTilesetPalettes_WadeCastleFar,
    .metatiles = gMetatiles_WadeCastleFar,
    .metatileAttributes = gMetatileAttributes_WadeCastleFar,
    .callback = NULL,
};

// Blacklist room: RoomScarlet
const struct Tileset gTileset_RoomScarlet =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomScarlet,
    .palettes = gTilesetPalettes_RoomScarlet,
    .metatiles = gMetatiles_RoomScarlet,
    .metatileAttributes = gMetatileAttributes_RoomScarlet,
    .callback = InitTilesetAnim_RoomScarlet,
};

const struct Tileset gTileset_RoomScarletFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomScarletFar,
    .palettes = gTilesetPalettes_RoomScarletFar,
    .metatiles = gMetatiles_RoomScarletFar,
    .metatileAttributes = gMetatileAttributes_RoomScarletFar,
    .callback = NULL,
};

// end of RoomScarlet

const struct Tileset gTileset_Sanctum =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Sanctum,
    .palettes = gTilesetPalettes_Sanctum,
    .metatiles = gMetatiles_Sanctum,
    .metatileAttributes = gMetatileAttributes_Sanctum,
    .callback = NULL,
};

const struct Tileset gTileset_SanctumFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SanctumFar,
    .palettes = gTilesetPalettes_SanctumFar,
    .metatiles = gMetatiles_SanctumFar,
    .metatileAttributes = gMetatileAttributes_SanctumFar,
    .callback = NULL,
};

const struct Tileset gTileset_SanctumHall =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SanctumHall,
    .palettes = gTilesetPalettes_SanctumHall,
    .metatiles = gMetatiles_SanctumHall,
    .metatileAttributes = gMetatileAttributes_SanctumHall,
    .callback = NULL,
};

const struct Tileset gTileset_SanctumHallFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SanctumHallFar,
    .palettes = gTilesetPalettes_SanctumHallFar,
    .metatiles = gMetatiles_SanctumHallFar,
    .metatileAttributes = gMetatileAttributes_SanctumHallFar,
    .callback = NULL,
};

const struct Tileset gTileset_SanctumDoors =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SanctumDoors,
    .palettes = gTilesetPalettes_SanctumDoors,
    .metatiles = gMetatiles_SanctumDoors,
    .metatileAttributes = gMetatileAttributes_SanctumDoors,
    .callback = NULL,
};

const struct Tileset gTileset_SanctumDoorsFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SanctumDoorsFar,
    .palettes = gTilesetPalettes_SanctumDoorsFar,
    .metatiles = gMetatiles_SanctumDoorsFar,
    .metatileAttributes = gMetatileAttributes_SanctumDoorsFar,
    .callback = NULL,
};

const struct Tileset gTileset_PimmLab =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_PimmLab,
    .palettes = gTilesetPalettes_PimmLab,
    .metatiles = gMetatiles_PimmLab,
    .metatileAttributes = gMetatileAttributes_PimmLab,
    .callback = NULL,
};

const struct Tileset gTileset_PimmLabFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PimmLabFar,
    .palettes = gTilesetPalettes_PimmLabFar,
    .metatiles = gMetatiles_PimmLabFar,
    .metatileAttributes = gMetatileAttributes_PimmLabFar,
    .callback = NULL,
};

const struct Tileset gTileset_AntHill =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_AntHill,
    .palettes = gTilesetPalettes_AntHill,
    .metatiles = gMetatiles_AntHill,
    .metatileAttributes = gMetatileAttributes_AntHill,
    .callback = NULL,
};

const struct Tileset gTileset_AntHillFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AntHillFar,
    .palettes = gTilesetPalettes_AntHillFar,
    .metatiles = gMetatiles_AntHillFar,
    .metatileAttributes = gMetatileAttributes_AntHillFar,
    .callback = NULL,
};

const struct Tileset gTileset_AntNest =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_AntNest,
    .palettes = gTilesetPalettes_AntNest,
    .metatiles = gMetatiles_AntNest,
    .metatileAttributes = gMetatileAttributes_AntNest,
    .callback = NULL,
};

const struct Tileset gTileset_AntNestFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AntNestFar,
    .palettes = gTilesetPalettes_AntNestFar,
    .metatiles = gMetatiles_AntNestFar,
    .metatileAttributes = gMetatileAttributes_AntNestFar,
    .callback = NULL,
};

const struct Tileset gTileset_Mixtape =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Mixtape,
    .palettes = gTilesetPalettes_Mixtape,
    .metatiles = gMetatiles_Mixtape,
    .metatileAttributes = gMetatileAttributes_Mixtape,
    .callback = NULL,
};

const struct Tileset gTileset_MixtapeFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MixtapeFar,
    .palettes = gTilesetPalettes_MixtapeFar,
    .metatiles = gMetatiles_MixtapeFar,
    .metatileAttributes = gMetatileAttributes_MixtapeFar,
    .callback = NULL,
};

const struct Tileset gTileset_EgoGarden =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_EgoGarden,
    .palettes = gTilesetPalettes_EgoGarden,
    .metatiles = gMetatiles_EgoGarden,
    .metatileAttributes = gMetatileAttributes_EgoGarden,
    .callback = NULL,
};

const struct Tileset gTileset_EgoGardenFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EgoGardenFar,
    .palettes = gTilesetPalettes_EgoGardenFar,
    .metatiles = gMetatiles_EgoGardenFar,
    .metatileAttributes = gMetatileAttributes_EgoGardenFar,
    .callback = NULL,
};

const struct Tileset gTileset_EgoCore =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_EgoCore,
    .palettes = gTilesetPalettes_EgoCore,
    .metatiles = gMetatiles_EgoCore,
    .metatileAttributes = gMetatileAttributes_EgoCore,
    .callback = NULL,
};

const struct Tileset gTileset_EgoCoreFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EgoCoreFar,
    .palettes = gTilesetPalettes_EgoCoreFar,
    .metatiles = gMetatiles_EgoCoreFar,
    .metatileAttributes = gMetatileAttributes_EgoCoreFar,
    .callback = NULL,
};

// Blacklist room: TombThen
const struct Tileset gTileset_TombThen =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_TombThen,
    .palettes = gTilesetPalettes_TombThen,
    .metatiles = gMetatiles_TombThen,
    .metatileAttributes = gMetatileAttributes_TombThen,
    .callback = InitTilesetAnim_TombThen,
};

const struct Tileset gTileset_TombThenFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TombThenFar,
    .palettes = gTilesetPalettes_TombThenFar,
    .metatiles = gMetatiles_TombThenFar,
    .metatileAttributes = gMetatileAttributes_TombThenFar,
    .callback = NULL,
};

// end of TombThen

// Blacklist room: TombNow
const struct Tileset gTileset_TombNow =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_TombNow,
    .palettes = gTilesetPalettes_TombNow,
    .metatiles = gMetatiles_TombNow,
    .metatileAttributes = gMetatileAttributes_TombNow,
    .callback = NULL,
};

const struct Tileset gTileset_TombNowFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TombNowFar,
    .palettes = gTilesetPalettes_TombNowFar,
    .metatiles = gMetatiles_TombNowFar,
    .metatileAttributes = gMetatileAttributes_TombNowFar,
    .callback = NULL,
};

// end of TombNow

// Blacklist room: StrongholdStopped
const struct Tileset gTileset_StrongholdStopped =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_StrongholdStopped,
    .palettes = gTilesetPalettes_StrongholdStopped,
    .metatiles = gMetatiles_StrongholdStopped,
    .metatileAttributes = gMetatileAttributes_StrongholdStopped,
    .callback = NULL,
};

const struct Tileset gTileset_StrongholdStoppedFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_StrongholdStoppedFar,
    .palettes = gTilesetPalettes_StrongholdStoppedFar,
    .metatiles = gMetatiles_StrongholdStoppedFar,
    .metatileAttributes = gMetatileAttributes_StrongholdStoppedFar,
    .callback = NULL,
};

// end of StrongholdStopped

// Blacklist room: StrongholdRunning
const struct Tileset gTileset_StrongholdRunning =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_StrongholdRunning,
    .palettes = gTilesetPalettes_StrongholdRunning,
    .metatiles = gMetatiles_StrongholdRunning,
    .metatileAttributes = gMetatileAttributes_StrongholdRunning,
    .callback = InitTilesetAnim_StrongholdRunning,
};

const struct Tileset gTileset_StrongholdRunningFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_StrongholdRunningFar,
    .palettes = gTilesetPalettes_StrongholdRunningFar,
    .metatiles = gMetatiles_StrongholdRunningFar,
    .metatileAttributes = gMetatileAttributes_StrongholdRunningFar,
    .callback = NULL,
};

// end of StrongholdRunning

// Blacklist room: CenturionsArena
const struct Tileset gTileset_CenturionsArena =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_CenturionsArena,
    .palettes = gTilesetPalettes_CenturionsArena,
    .metatiles = gMetatiles_CenturionsArena,
    .metatileAttributes = gMetatileAttributes_CenturionsArena,
    .callback = InitTilesetAnim_CenturionsArena,
};

const struct Tileset gTileset_CenturionsArenaFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CenturionsArenaFar,
    .palettes = gTilesetPalettes_CenturionsArenaFar,
    .metatiles = gMetatiles_CenturionsArenaFar,
    .metatileAttributes = gMetatileAttributes_CenturionsArenaFar,
    .callback = NULL,
};

// end of CenturionsArena

// Blacklist room: HouseAtTheEnd
const struct Tileset gTileset_HouseAtTheEnd =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HouseAtTheEnd,
    .palettes = gTilesetPalettes_HouseAtTheEnd,
    .metatiles = gMetatiles_HouseAtTheEnd,
    .metatileAttributes = gMetatileAttributes_HouseAtTheEnd,
    .callback = InitTilesetAnim_HouseAtTheEnd,
};

const struct Tileset gTileset_HouseAtTheEndFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HouseAtTheEndFar,
    .palettes = gTilesetPalettes_HouseAtTheEndFar,
    .metatiles = gMetatiles_HouseAtTheEndFar,
    .metatileAttributes = gMetatileAttributes_HouseAtTheEndFar,
    .callback = NULL,
};

// end of HouseAtTheEnd

// Blacklist room: TheVoid
const struct Tileset gTileset_TheVoid =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_TheVoid,
    .palettes = gTilesetPalettes_TheVoid,
    .metatiles = gMetatiles_TheVoid,
    .metatileAttributes = gMetatileAttributes_TheVoid,
    .callback = InitTilesetAnim_TheVoid,
};

const struct Tileset gTileset_TheVoidFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TheVoidFar,
    .palettes = gTilesetPalettes_TheVoidFar,
    .metatiles = gMetatiles_TheVoidFar,
    .metatileAttributes = gMetatileAttributes_TheVoidFar,
    .callback = NULL,
};

// end of TheVoid

// Blacklist room: TheOldKitchen
const struct Tileset gTileset_TheOldKitchen =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_TheOldKitchen,
    .palettes = gTilesetPalettes_TheOldKitchen,
    .metatiles = gMetatiles_TheOldKitchen,
    .metatileAttributes = gMetatileAttributes_TheOldKitchen,
    .callback = InitTilesetAnim_TheOldKitchen,
};

const struct Tileset gTileset_TheOldKitchenFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TheOldKitchenFar,
    .palettes = gTilesetPalettes_TheOldKitchenFar,
    .metatiles = gMetatiles_TheOldKitchenFar,
    .metatileAttributes = gMetatileAttributes_TheOldKitchenFar,
    .callback = NULL,
};

// end of TheOldKitchen

// Blacklist room: ClothingStore
const struct Tileset gTileset_ClothingStore =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_ClothingStore,
    .palettes = gTilesetPalettes_ClothingStore,
    .metatiles = gMetatiles_ClothingStore,
    .metatileAttributes = gMetatileAttributes_ClothingStore,
    .callback = NULL,
};

const struct Tileset gTileset_ClothingStoreFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ClothingStoreFar,
    .palettes = gTilesetPalettes_ClothingStoreFar,
    .metatiles = gMetatiles_ClothingStoreFar,
    .metatileAttributes = gMetatileAttributes_ClothingStoreFar,
    .callback = NULL,
};

// end of ClothingStore

// Blacklist room: RoomMasters
const struct Tileset gTileset_RoomMasters =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomMasters,
    .palettes = gTilesetPalettes_RoomMasters,
    .metatiles = gMetatiles_RoomMasters,
    .metatileAttributes = gMetatileAttributes_RoomMasters,
    .callback = InitTilesetAnim_RoomMasters,
};

const struct Tileset gTileset_RoomMastersFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomMastersFar,
    .palettes = gTilesetPalettes_RoomMastersFar,
    .metatiles = gMetatiles_RoomMastersFar,
    .metatileAttributes = gMetatileAttributes_RoomMastersFar,
    .callback = NULL,
};

// end of RoomMasters

// Blacklist room: RoomErik
const struct Tileset gTileset_RoomErik =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomErik,
    .palettes = gTilesetPalettes_RoomErik,
    .metatiles = gMetatiles_RoomErik,
    .metatileAttributes = gMetatileAttributes_RoomErik,
    .callback = InitTilesetAnim_RoomErik,
};

const struct Tileset gTileset_RoomErikFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomErikFar,
    .palettes = gTilesetPalettes_RoomErikFar,
    .metatiles = gMetatiles_RoomErikFar,
    .metatileAttributes = gMetatileAttributes_RoomErikFar,
    .callback = NULL,
};

// end of RoomErik

// Blacklist room: RoomOtto
const struct Tileset gTileset_RoomOtto =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomOtto,
    .palettes = gTilesetPalettes_RoomOtto,
    .metatiles = gMetatiles_RoomOtto,
    .metatileAttributes = gMetatileAttributes_RoomOtto,
    .callback = InitTilesetAnim_RoomOtto,
};

const struct Tileset gTileset_RoomOttoFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomOttoFar,
    .palettes = gTilesetPalettes_RoomOttoFar,
    .metatiles = gMetatiles_RoomOttoFar,
    .metatileAttributes = gMetatileAttributes_RoomOttoFar,
    .callback = NULL,
};

// end of RoomOtto

// Blacklist room: RoomEddy
const struct Tileset gTileset_RoomEddy =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomEddy,
    .palettes = gTilesetPalettes_RoomEddy,
    .metatiles = gMetatiles_RoomEddy,
    .metatileAttributes = gMetatileAttributes_RoomEddy,
    .callback = InitTilesetAnim_RoomEddy,
};

const struct Tileset gTileset_RoomEddyFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomEddyFar,
    .palettes = gTilesetPalettes_RoomEddyFar,
    .metatiles = gMetatiles_RoomEddyFar,
    .metatileAttributes = gMetatileAttributes_RoomEddyFar,
    .callback = NULL,
};

// end of RoomEddy

// Blacklist room: RoomEddyCrypt
const struct Tileset gTileset_RoomEddyCrypt =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomEddyCrypt,
    .palettes = gTilesetPalettes_RoomEddyCrypt,
    .metatiles = gMetatiles_RoomEddyCrypt,
    .metatileAttributes = gMetatileAttributes_RoomEddyCrypt,
    .callback = InitTilesetAnim_RoomEddyCrypt,
};

const struct Tileset gTileset_RoomEddyCryptFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomEddyCryptFar,
    .palettes = gTilesetPalettes_RoomEddyCryptFar,
    .metatiles = gMetatiles_RoomEddyCryptFar,
    .metatileAttributes = gMetatileAttributes_RoomEddyCryptFar,
    .callback = NULL,
};

// end of RoomEddyCrypt

// Blacklist room: RoomMagnus
const struct Tileset gTileset_RoomMagnus =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomMagnus,
    .palettes = gTilesetPalettes_RoomMagnus,
    .metatiles = gMetatiles_RoomMagnus,
    .metatileAttributes = gMetatileAttributes_RoomMagnus,
    .callback = InitTilesetAnim_RoomMagnus,
};

const struct Tileset gTileset_RoomMagnusFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomMagnusFar,
    .palettes = gTilesetPalettes_RoomMagnusFar,
    .metatiles = gMetatiles_RoomMagnusFar,
    .metatileAttributes = gMetatileAttributes_RoomMagnusFar,
    .callback = NULL,
};

// end of RoomMagnus

// Blacklist room: RoomMagnusPit
const struct Tileset gTileset_RoomMagnusPit =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomMagnusPit,
    .palettes = gTilesetPalettes_RoomMagnusPit,
    .metatiles = gMetatiles_RoomMagnusPit,
    .metatileAttributes = gMetatileAttributes_RoomMagnusPit,
    .callback = InitTilesetAnim_RoomMagnusPit,
};

const struct Tileset gTileset_RoomMagnusPitFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomMagnusPitFar,
    .palettes = gTilesetPalettes_RoomMagnusPitFar,
    .metatiles = gMetatiles_RoomMagnusPitFar,
    .metatileAttributes = gMetatileAttributes_RoomMagnusPitFar,
    .callback = NULL,
};

// end of RoomMagnusPit

// Blacklist room: RoomFlint
const struct Tileset gTileset_RoomFlint =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomFlint,
    .palettes = gTilesetPalettes_RoomFlint,
    .metatiles = gMetatiles_RoomFlint,
    .metatileAttributes = gMetatileAttributes_RoomFlint,
    .callback = InitTilesetAnim_RoomFlint,
};

const struct Tileset gTileset_RoomFlintFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomFlintFar,
    .palettes = gTilesetPalettes_RoomFlintFar,
    .metatiles = gMetatiles_RoomFlintFar,
    .metatileAttributes = gMetatileAttributes_RoomFlintFar,
    .callback = NULL,
};

// end of RoomFlint

// Blacklist room: RoomSchmidt
const struct Tileset gTileset_RoomSchmidt =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomSchmidt,
    .palettes = gTilesetPalettes_RoomSchmidt,
    .metatiles = gMetatiles_RoomSchmidt,
    .metatileAttributes = gMetatileAttributes_RoomSchmidt,
    .callback = InitTilesetAnim_RoomSchmidt,
};

const struct Tileset gTileset_RoomSchmidtFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomSchmidtFar,
    .palettes = gTilesetPalettes_RoomSchmidtFar,
    .metatiles = gMetatiles_RoomSchmidtFar,
    .metatileAttributes = gMetatileAttributes_RoomSchmidtFar,
    .callback = NULL,
};

// end of RoomSchmidt

// Blacklist room: RoomCitadelHall
const struct Tileset gTileset_RoomCitadelHall =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomCitadelHall,
    .palettes = gTilesetPalettes_RoomCitadelHall,
    .metatiles = gMetatiles_RoomCitadelHall,
    .metatileAttributes = gMetatileAttributes_RoomCitadelHall,
    .callback = InitTilesetAnim_RoomCitadelHall,
};

const struct Tileset gTileset_RoomCitadelHallFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomCitadelHallFar,
    .palettes = gTilesetPalettes_RoomCitadelHallFar,
    .metatiles = gMetatiles_RoomCitadelHallFar,
    .metatileAttributes = gMetatileAttributes_RoomCitadelHallFar,
    .callback = NULL,
};

// end of RoomCitadelHall

// Blacklist room: RoomCitadelWalk
const struct Tileset gTileset_RoomCitadelWalk =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomCitadelWalk,
    .palettes = gTilesetPalettes_RoomCitadelWalk,
    .metatiles = gMetatiles_RoomCitadelWalk,
    .metatileAttributes = gMetatileAttributes_RoomCitadelWalk,
    .callback = InitTilesetAnim_RoomCitadelWalk,
};

const struct Tileset gTileset_RoomCitadelWalkFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomCitadelWalkFar,
    .palettes = gTilesetPalettes_RoomCitadelWalkFar,
    .metatiles = gMetatiles_RoomCitadelWalkFar,
    .metatileAttributes = gMetatileAttributes_RoomCitadelWalkFar,
    .callback = NULL,
};

// end of RoomCitadelWalk

// Blacklist room: RoomCitadelGate
const struct Tileset gTileset_RoomCitadelGate =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomCitadelGate,
    .palettes = gTilesetPalettes_RoomCitadelGate,
    .metatiles = gMetatiles_RoomCitadelGate,
    .metatileAttributes = gMetatileAttributes_RoomCitadelGate,
    .callback = NULL,
};

const struct Tileset gTileset_RoomCitadelGateFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomCitadelGateFar,
    .palettes = gTilesetPalettes_RoomCitadelGateFar,
    .metatiles = gMetatiles_RoomCitadelGateFar,
    .metatileAttributes = gMetatileAttributes_RoomCitadelGateFar,
    .callback = NULL,
};

// end of RoomCitadelGate

// Blacklist room: LabHall
const struct Tileset gTileset_LabHall =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_LabHall,
    .palettes = gTilesetPalettes_LabHall,
    .metatiles = gMetatiles_LabHall,
    .metatileAttributes = gMetatileAttributes_LabHall,
    .callback = InitTilesetAnim_LabHall,
};

const struct Tileset gTileset_LabHallFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LabHallFar,
    .palettes = gTilesetPalettes_LabHallFar,
    .metatiles = gMetatiles_LabHallFar,
    .metatileAttributes = gMetatileAttributes_LabHallFar,
    .callback = NULL,
};

// end of LabHall

// Blacklist room: LabExperiment
const struct Tileset gTileset_LabExperiment =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_LabExperiment,
    .palettes = gTilesetPalettes_LabExperiment,
    .metatiles = gMetatiles_LabExperiment,
    .metatileAttributes = gMetatileAttributes_LabExperiment,
    .callback = InitTilesetAnim_LabExperiment,
};

const struct Tileset gTileset_LabExperimentFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LabExperimentFar,
    .palettes = gTilesetPalettes_LabExperimentFar,
    .metatiles = gMetatiles_LabExperimentFar,
    .metatileAttributes = gMetatileAttributes_LabExperimentFar,
    .callback = NULL,
};

// end of LabExperiment

// Blacklist room: RoomAtlantisHome
const struct Tileset gTileset_RoomAtlantisHome =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_RoomAtlantisHome,
    .palettes = gTilesetPalettes_RoomAtlantisHome,
    .metatiles = gMetatiles_RoomAtlantisHome,
    .metatileAttributes = gMetatileAttributes_RoomAtlantisHome,
    .callback = InitTilesetAnim_RoomAtlantisHome,
};

const struct Tileset gTileset_RoomAtlantisHomeFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RoomAtlantisHomeFar,
    .palettes = gTilesetPalettes_RoomAtlantisHomeFar,
    .metatiles = gMetatiles_RoomAtlantisHomeFar,
    .metatileAttributes = gMetatileAttributes_RoomAtlantisHomeFar,
    .callback = NULL,
};

// end of RoomAtlantisHome

// Blacklist room: ShipyardNight
const struct Tileset gTileset_ShipyardNight =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_ShipyardNight,
    .palettes = gTilesetPalettes_ShipyardNight,
    .metatiles = gMetatiles_ShipyardNight,
    .metatileAttributes = gMetatileAttributes_ShipyardNight,
    .callback = InitTilesetAnim_ShipyardNight,
};

const struct Tileset gTileset_ShipyardNightFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ShipyardNightFar,
    .palettes = gTilesetPalettes_ShipyardNightFar,
    .metatiles = gMetatiles_ShipyardNightFar,
    .metatileAttributes = gMetatileAttributes_ShipyardNightFar,
    .callback = NULL,
};

// end of ShipyardNight

// Blacklist room: EveryChair
const struct Tileset gTileset_EveryChair =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_EveryChair,
    .palettes = gTilesetPalettes_EveryChair,
    .metatiles = gMetatiles_EveryChair,
    .metatileAttributes = gMetatileAttributes_EveryChair,
    .callback = InitTilesetAnim_EveryChair,
};

const struct Tileset gTileset_EveryChairFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EveryChairFar,
    .palettes = gTilesetPalettes_EveryChairFar,
    .metatiles = gMetatiles_EveryChairFar,
    .metatileAttributes = gMetatileAttributes_EveryChairFar,
    .callback = NULL,
};

// end of EveryChair

// Blacklist room: ThePit
const struct Tileset gTileset_ThePit =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_ThePit,
    .palettes = gTilesetPalettes_ThePit,
    .metatiles = gMetatiles_ThePit,
    .metatileAttributes = gMetatileAttributes_ThePit,
    .callback = InitTilesetAnim_ThePit,
};

const struct Tileset gTileset_ThePitFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ThePitFar,
    .palettes = gTilesetPalettes_ThePitFar,
    .metatiles = gMetatiles_ThePitFar,
    .metatileAttributes = gMetatileAttributes_ThePitFar,
    .callback = NULL,
};

// end of ThePit

// Blacklist room: VictorsCastle
const struct Tileset gTileset_VictorsCastle =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_VictorsCastle,
    .palettes = gTilesetPalettes_VictorsCastle,
    .metatiles = gMetatiles_VictorsCastle,
    .metatileAttributes = gMetatileAttributes_VictorsCastle,
    .callback = InitTilesetAnim_VictorsCastle,
};

const struct Tileset gTileset_VictorsCastleFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VictorsCastleFar,
    .palettes = gTilesetPalettes_VictorsCastleFar,
    .metatiles = gMetatiles_VictorsCastleFar,
    .metatileAttributes = gMetatileAttributes_VictorsCastleFar,
    .callback = NULL,
};

// end of VictorsCastle

// Blacklist room: QuietRooms
const struct Tileset gTileset_QuietRooms =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_QuietRooms,
    .palettes = gTilesetPalettes_QuietRooms,
    .metatiles = gMetatiles_QuietRooms,
    .metatileAttributes = gMetatileAttributes_QuietRooms,
    .callback = InitTilesetAnim_QuietRooms,
};

const struct Tileset gTileset_QuietRoomsFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_QuietRoomsFar,
    .palettes = gTilesetPalettes_QuietRoomsFar,
    .metatiles = gMetatiles_QuietRoomsFar,
    .metatileAttributes = gMetatileAttributes_QuietRoomsFar,
    .callback = NULL,
};

// end of QuietRooms

// Blacklist room: Gala
const struct Tileset gTileset_Gala =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Gala,
    .palettes = gTilesetPalettes_Gala,
    .metatiles = gMetatiles_Gala,
    .metatileAttributes = gMetatileAttributes_Gala,
    .callback = InitTilesetAnim_Gala,
};

const struct Tileset gTileset_GalaFar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GalaFar,
    .palettes = gTilesetPalettes_GalaFar,
    .metatiles = gMetatiles_GalaFar,
    .metatileAttributes = gMetatileAttributes_GalaFar,
    .callback = NULL,
};

// end of Gala

const struct Tileset gTileset_LeagueRotron =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueRotron,
    .palettes = gTilesetPalettes_LeagueRotron,
    .metatiles = gMetatiles_LeagueRotron,
    .metatileAttributes = gMetatileAttributes_LeagueRotron,
    .callback = InitTilesetAnim_LeagueRotron,
};

const struct Tileset gTileset_LeagueNathaniel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueNathaniel,
    .palettes = gTilesetPalettes_LeagueNathaniel,
    .metatiles = gMetatiles_LeagueNathaniel,
    .metatileAttributes = gMetatileAttributes_LeagueNathaniel,
    .callback = InitTilesetAnim_LeagueNathaniel,
};

const struct Tileset gTileset_EliteFour =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EliteFour,
    .palettes = gTilesetPalettes_EliteFour,
    .metatiles = gMetatiles_EliteFour,
    .metatileAttributes = gMetatileAttributes_EliteFour,
    .callback = InitTilesetAnim_EliteFour,
};

const struct Tileset gTileset_BattleFrontier =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontier,
    .palettes = gTilesetPalettes_BattleFrontier,
    .metatiles = gMetatiles_BattleFrontier,
    .metatileAttributes = gMetatileAttributes_BattleFrontier,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePalace =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePalace,
    .palettes = gTilesetPalettes_BattlePalace,
    .metatiles = gMetatiles_BattlePalace,
    .metatileAttributes = gMetatileAttributes_BattlePalace,
    .callback = NULL,
};

const struct Tileset gTileset_BattleDome =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleDome,
    .palettes = gTilesetPalettes_BattleDome,
    .metatiles = gMetatiles_BattleDome,
    .metatileAttributes = gMetatileAttributes_BattleDome,
    .callback = InitTilesetAnim_BattleDome,
};

const struct Tileset gTileset_BattleFactory =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFactory,
    .palettes = gTilesetPalettes_BattleFactory,
    .metatiles = gMetatiles_BattleFactory,
    .metatileAttributes = gMetatileAttributes_BattleFactory,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePike =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePike,
    .palettes = gTilesetPalettes_BattlePike,
    .metatiles = gMetatiles_BattlePike,
    .metatileAttributes = gMetatileAttributes_BattlePike,
    .callback = NULL,
};

const struct Tileset gTileset_BattleArena =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleArena,
    .palettes = gTilesetPalettes_BattleArena,
    .metatiles = gMetatiles_BattleArena,
    .metatileAttributes = gMetatileAttributes_BattleArena,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePyramid =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePyramid,
    .palettes = gTilesetPalettes_BattlePyramid,
    .metatiles = gMetatiles_BattlePyramid,
    .metatileAttributes = gMetatileAttributes_BattlePyramid,
    .callback = InitTilesetAnim_BattlePyramid,
};

const struct Tileset gTileset_MirageTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MirageTower,
    .palettes = gTilesetPalettes_MirageTower,
    .metatiles = gMetatiles_MirageTower,
    .metatileAttributes = gMetatileAttributes_MirageTower,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGameCorner,
    .palettes = gTilesetPalettes_MossdeepGameCorner,
    .metatiles = gMetatiles_MossdeepGameCorner,
    .metatileAttributes = gMetatileAttributes_MossdeepGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor,
    .palettes = gTilesetPalettes_IslandHarbor,
    .metatiles = gMetatiles_IslandHarbor,
    .metatileAttributes = gMetatileAttributes_IslandHarbor,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerHill =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerHill,
    .palettes = gTilesetPalettes_TrainerHill,
    .metatiles = gMetatiles_TrainerHill,
    .metatileAttributes = gMetatileAttributes_TrainerHill,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock,
    .palettes = gTilesetPalettes_NavelRock,
    .metatiles = gMetatiles_NavelRock,
    .metatileAttributes = gMetatileAttributes_NavelRock,
    .callback = NULL,
};

const struct Tileset gTileset_BattleFrontierRankingHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierRankingHall,
    .palettes = gTilesetPalettes_BattleFrontierRankingHall,
    .metatiles = gMetatiles_BattleFrontierRankingHall,
    .metatileAttributes = gMetatileAttributes_BattleFrontierRankingHall,
    .callback = NULL,
};

const struct Tileset gTileset_BattleTent =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleTent,
    .palettes = gTilesetPalettes_BattleTent,
    .metatiles = gMetatiles_BattleTent,
    .metatileAttributes = gMetatileAttributes_BattleTent,
    .callback = NULL,
};

const struct Tileset gTileset_MysteryEventsHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MysteryEventsHouse,
    .palettes = gTilesetPalettes_MysteryEventsHouse,
    .metatiles = gMetatiles_MysteryEventsHouse,
    .metatileAttributes = gMetatileAttributes_MysteryEventsHouse,
    .callback = NULL,
};

const struct Tileset gTileset_UnionRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnionRoom,
    .palettes = gTilesetPalettes_UnionRoom,
    .metatiles = gMetatiles_UnionRoom,
    .metatileAttributes = gMetatileAttributes_UnionRoom,
    .callback = NULL,
};

#else

// FRLG tilesets
const struct Tileset gTileset_BuildingFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Building_Frlg,
    .palettes = gTilesetPalettes_Building_Frlg,
    .metatiles = gMetatiles_Building_Frlg,
    .metatileAttributes = gMetatileAttributes_Building_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_General_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General_Frlg,
    .palettes = gTilesetPalettes_General_Frlg,
    .metatiles = gMetatiles_General_Frlg,
    .metatileAttributes = gMetatileAttributes_General_Frlg,
    .callback = InitTilesetAnim_General_Frlg,
};

const struct Tileset gTileset_PalletTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PalletTown,
    .palettes = gTilesetPalettes_PalletTown,
    .metatiles = gMetatiles_PalletTown,
    .metatileAttributes = gMetatileAttributes_PalletTown,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianCity,
    .palettes = gTilesetPalettes_ViridianCity,
    .metatiles = gMetatiles_ViridianCity,
    .metatileAttributes = gMetatileAttributes_ViridianCity,
    .callback = NULL,
};

const struct Tileset gTileset_PewterCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterCity,
    .palettes = gTilesetPalettes_PewterCity,
    .metatiles = gMetatiles_PewterCity,
    .metatileAttributes = gMetatileAttributes_PewterCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCity,
    .palettes = gTilesetPalettes_CeruleanCity,
    .metatiles = gMetatiles_CeruleanCity,
    .metatileAttributes = gMetatileAttributes_CeruleanCity,
    .callback = NULL,
};

const struct Tileset gTileset_LavenderTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavenderTown,
    .palettes = gTilesetPalettes_LavenderTown,
    .metatiles = gMetatiles_LavenderTown,
    .metatileAttributes = gMetatileAttributes_LavenderTown,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionCity,
    .palettes = gTilesetPalettes_VermilionCity,
    .metatiles = gMetatiles_VermilionCity,
    .metatileAttributes = gMetatileAttributes_VermilionCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeladonCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonCity,
    .palettes = gTilesetPalettes_CeladonCity,
    .metatiles = gMetatiles_CeladonCity,
    .metatileAttributes = gMetatileAttributes_CeladonCity,
    .callback = InitTilesetAnim_CeladonCity,
};

const struct Tileset gTileset_FuchsiaCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaCity,
    .palettes = gTilesetPalettes_FuchsiaCity,
    .metatiles = gMetatiles_FuchsiaCity,
    .metatileAttributes = gMetatileAttributes_FuchsiaCity,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarIsland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarIsland,
    .palettes = gTilesetPalettes_CinnabarIsland,
    .metatiles = gMetatiles_CinnabarIsland,
    .metatileAttributes = gMetatileAttributes_CinnabarIsland,
    .callback = NULL,
};

const struct Tileset gTileset_IndigoPlateau =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndigoPlateau,
    .palettes = gTilesetPalettes_IndigoPlateau,
    .metatiles = gMetatiles_IndigoPlateau,
    .metatileAttributes = gMetatileAttributes_IndigoPlateau,
    .callback = NULL,
};

const struct Tileset gTileset_SaffronCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronCity,
    .palettes = gTilesetPalettes_SaffronCity,
    .metatiles = gMetatiles_SaffronCity,
    .metatileAttributes = gMetatileAttributes_SaffronCity,
    .callback = NULL,
};

const struct Tileset gTileset_Mart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mart,
    .palettes = gTilesetPalettes_Mart,
    .metatiles = gMetatiles_Mart,
    .metatileAttributes = gMetatileAttributes_Mart,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenterFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter_Frlg,
    .palettes = gTilesetPalettes_PokemonCenter_Frlg,
    .metatiles = gMetatiles_PokemonCenter_Frlg,
    .metatileAttributes = gMetatileAttributes_PokemonCenter_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Cave_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave_Frlg,
    .palettes = gTilesetPalettes_Cave_Frlg,
    .metatiles = gMetatiles_Cave_Frlg,
    .metatileAttributes = gMetatileAttributes_Cave_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Museum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Museum,
    .palettes = gTilesetPalettes_Museum,
    .metatiles = gMetatiles_Museum,
    .metatileAttributes = gMetatileAttributes_Museum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub_Frlg =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub_Frlg,
    .palettes = gTilesetPalettes_CableClub_Frlg,
    .metatiles = gMetatiles_CableClub_Frlg,
    .metatileAttributes = gMetatileAttributes_CableClub_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop_Frlg,
    .palettes = gTilesetPalettes_BikeShop_Frlg,
    .metatiles = gMetatiles_BikeShop_Frlg,
    .metatileAttributes = gMetatileAttributes_BikeShop_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding1,
    .palettes = gTilesetPalettes_GenericBuilding1,
    .metatiles = gMetatiles_GenericBuilding1,
    .metatileAttributes = gMetatileAttributes_GenericBuilding1,
    .callback = NULL,
};

const struct Tileset gTileset_Lab_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab_Frlg,
    .palettes = gTilesetPalettes_Lab_Frlg,
    .metatiles = gMetatiles_Lab_Frlg,
    .metatileAttributes = gMetatileAttributes_Lab_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_FuchsiaGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaGym,
    .palettes = gTilesetPalettes_FuchsiaGym,
    .metatiles = gMetatiles_FuchsiaGym,
    .metatileAttributes = gMetatileAttributes_FuchsiaGym,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianGym,
    .palettes = gTilesetPalettes_ViridianGym,
    .metatiles = gMetatiles_ViridianGym,
    .metatileAttributes = gMetatileAttributes_ViridianGym,
    .callback = NULL,
};

const struct Tileset gTileset_HoennBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HoennBuilding,
    .palettes = gTilesetPalettes_HoennBuilding,
    .metatiles = gMetatiles_HoennBuilding,
    .metatileAttributes = gMetatileAttributes_HoennBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_GameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GameCorner,
    .palettes = gTilesetPalettes_GameCorner,
    .metatiles = gMetatiles_GameCorner,
    .metatileAttributes = gMetatileAttributes_GameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_PewterGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterGym,
    .palettes = gTilesetPalettes_PewterGym,
    .metatiles = gMetatiles_PewterGym,
    .metatileAttributes = gMetatileAttributes_PewterGym,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanGym,
    .palettes = gTilesetPalettes_CeruleanGym,
    .metatiles = gMetatiles_CeruleanGym,
    .metatileAttributes = gMetatileAttributes_CeruleanGym,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionGym,
    .palettes = gTilesetPalettes_VermilionGym,
    .metatiles = gMetatiles_VermilionGym,
    .metatileAttributes = gMetatileAttributes_VermilionGym,
    .callback = InitTilesetAnim_VermilionGym,
};

const struct Tileset gTileset_CeladonGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonGym,
    .palettes = gTilesetPalettes_CeladonGym,
    .metatiles = gMetatiles_CeladonGym,
    .metatileAttributes = gMetatileAttributes_CeladonGym,
    .callback = InitTilesetAnim_CeladonGym,
};

const struct Tileset gTileset_SaffronGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronGym,
    .palettes = gTilesetPalettes_SaffronGym,
    .metatiles = gMetatiles_SaffronGym,
    .metatileAttributes = gMetatileAttributes_SaffronGym,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarGym,
    .palettes = gTilesetPalettes_CinnabarGym,
    .metatiles = gMetatiles_CinnabarGym,
    .metatileAttributes = gMetatileAttributes_CinnabarGym,
    .callback = NULL,
};

const struct Tileset gTileset_SSAnne =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SSAnne,
    .palettes = gTilesetPalettes_SSAnne,
    .metatiles = gMetatiles_SSAnne,
    .metatileAttributes = gMetatileAttributes_SSAnne,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianForest,
    .palettes = gTilesetPalettes_ViridianForest,
    .metatiles = gMetatiles_ViridianForest,
    .metatileAttributes = gMetatileAttributes_ViridianForest,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse1,
    .palettes = gTilesetPalettes_UnusedGatehouse1,
    .metatiles = gMetatiles_UnusedGatehouse1,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse1,
    .callback = NULL,
};

const struct Tileset gTileset_RockTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RockTunnel,
    .palettes = gTilesetPalettes_RockTunnel,
    .metatiles = gMetatiles_RockTunnel,
    .metatileAttributes = gMetatileAttributes_RockTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_DiglettsCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DiglettsCave,
    .palettes = gTilesetPalettes_DiglettsCave,
    .metatiles = gMetatiles_DiglettsCave,
    .metatileAttributes = gMetatileAttributes_DiglettsCave,
    .callback = NULL,
};

const struct Tileset gTileset_SeafoamIslands =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeafoamIslands,
    .palettes = gTilesetPalettes_SeafoamIslands,
    .metatiles = gMetatiles_SeafoamIslands,
    .metatileAttributes = gMetatileAttributes_SeafoamIslands,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse2,
    .palettes = gTilesetPalettes_UnusedGatehouse2,
    .metatiles = gMetatiles_UnusedGatehouse2,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse2,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCave,
    .palettes = gTilesetPalettes_CeruleanCave,
    .metatiles = gMetatiles_CeruleanCave,
    .metatileAttributes = gMetatileAttributes_CeruleanCave,
    .callback = NULL,
};

const struct Tileset gTileset_DepartmentStore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DepartmentStore,
    .palettes = gTilesetPalettes_DepartmentStore,
    .metatiles = gMetatiles_DepartmentStore,
    .metatileAttributes = gMetatileAttributes_DepartmentStore,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding2,
    .palettes = gTilesetPalettes_GenericBuilding2,
    .metatiles = gMetatiles_GenericBuilding2,
    .metatileAttributes = gMetatileAttributes_GenericBuilding2,
    .callback = NULL,
};

const struct Tileset gTileset_PowerPlant =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlant,
    .palettes = gTilesetPalettes_PowerPlant,
    .metatiles = gMetatiles_PowerPlant,
    .metatileAttributes = gMetatileAttributes_PowerPlant,
    .callback = NULL,
};

const struct Tileset gTileset_SeaCottage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeaCottage,
    .palettes = gTilesetPalettes_SeaCottage,
    .metatiles = gMetatiles_SeaCottage,
    .metatileAttributes = gMetatileAttributes_SeaCottage,
    .callback = NULL,
};

const struct Tileset gTileset_SilphCo =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_SilphCo,
    .metatileAttributes = gMetatileAttributes_SilphCo,
    .callback = InitTilesetAnim_SilphCo,
};

const struct Tileset gTileset_UndergroundPath =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UndergroundPath,
    .palettes = gTilesetPalettes_UndergroundPath,
    .metatiles = gMetatiles_UndergroundPath,
    .metatileAttributes = gMetatileAttributes_UndergroundPath,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonTower,
    .palettes = gTilesetPalettes_PokemonTower,
    .metatiles = gMetatiles_PokemonTower,
    .metatileAttributes = gMetatileAttributes_PokemonTower,
    .callback = NULL,
};

const struct Tileset gTileset_SafariZoneBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SafariZoneBuilding,
    .palettes = gTilesetPalettes_SafariZoneBuilding,
    .metatiles = gMetatiles_SafariZoneBuilding,
    .metatileAttributes = gMetatileAttributes_SafariZoneBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonMansion =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonMansion,
    .palettes = gTilesetPalettes_PokemonMansion,
    .metatiles = gMetatiles_PokemonMansion,
    .metatileAttributes = gMetatileAttributes_PokemonMansion,
    .callback = NULL,
};

const struct Tileset gTileset_RestaurantHotel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RestaurantHotel,
    .palettes = gTilesetPalettes_RestaurantHotel,
    .metatiles = gMetatiles_RestaurantHotel,
    .metatileAttributes = gMetatileAttributes_RestaurantHotel,
    .callback = NULL,
};

const struct Tileset gTileset_School =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_School,
    .palettes = gTilesetPalettes_School,
    .metatiles = gMetatiles_School,
    .metatileAttributes = gMetatileAttributes_School,
    .callback = NULL,
};

const struct Tileset gTileset_FanClubDaycare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FanClubDaycare,
    .palettes = gTilesetPalettes_FanClubDaycare,
    .metatiles = gMetatiles_FanClubDaycare,
    .metatileAttributes = gMetatileAttributes_FanClubDaycare,
    .callback = NULL,
};

const struct Tileset gTileset_Condominiums =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_Condominiums,
    .metatileAttributes = gMetatileAttributes_Condominiums,
    .callback = NULL,
};

const struct Tileset gTileset_BurgledHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BurgledHouse,
    .palettes = gTilesetPalettes_BurgledHouse,
    .metatiles = gMetatiles_BurgledHouse,
    .metatileAttributes = gMetatileAttributes_BurgledHouse,
    .callback = NULL,
};

const struct Tileset gTileset_MtEmber =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MtEmber,
    .palettes = gTilesetPalettes_MtEmber,
    .metatiles = gMetatiles_MtEmber,
    .metatileAttributes = gMetatileAttributes_MtEmber,
    .callback = InitTilesetAnim_MtEmber,
};

const struct Tileset gTileset_BerryForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BerryForest,
    .palettes = gTilesetPalettes_BerryForest,
    .metatiles = gMetatiles_BerryForest,
    .metatileAttributes = gMetatileAttributes_BerryForest,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock_Frlg,
    .palettes = gTilesetPalettes_NavelRock_Frlg,
    .metatiles = gMetatiles_NavelRock_Frlg,
    .metatileAttributes = gMetatileAttributes_NavelRock_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_TanobyRuins =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyRuins,
    .palettes = gTilesetPalettes_TanobyRuins,
    .metatiles = gMetatiles_TanobyRuins,
    .metatileAttributes = gMetatileAttributes_TanobyRuins,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands123 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands123,
    .palettes = gTilesetPalettes_SeviiIslands123,
    .metatiles = gMetatiles_SeviiIslands123,
    .metatileAttributes = gMetatileAttributes_SeviiIslands123,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands45 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands45,
    .palettes = gTilesetPalettes_SeviiIslands45,
    .metatiles = gMetatiles_SeviiIslands45,
    .metatileAttributes = gMetatileAttributes_SeviiIslands45,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands67 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands67,
    .palettes = gTilesetPalettes_SeviiIslands67,
    .metatiles = gMetatiles_SeviiIslands67,
    .metatileAttributes = gMetatileAttributes_SeviiIslands67,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerTower,
    .palettes = gTilesetPalettes_TrainerTower,
    .metatiles = gMetatiles_TrainerTower,
    .metatileAttributes = gMetatileAttributes_TrainerTower,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor_Frlg,
    .palettes = gTilesetPalettes_IslandHarbor_Frlg,
    .metatiles = gMetatiles_IslandHarbor_Frlg,
    .metatileAttributes = gMetatileAttributes_IslandHarbor_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonLeague =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonLeague,
    .palettes = gTilesetPalettes_PokemonLeague,
    .metatiles = gMetatiles_PokemonLeague,
    .metatileAttributes = gMetatileAttributes_PokemonLeague,
    .callback = NULL,
};

const struct Tileset gTileset_HallOfFame =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HallOfFame,
    .palettes = gTilesetPalettes_HallOfFame,
    .metatiles = gMetatiles_HallOfFame,
    .metatileAttributes = gMetatileAttributes_HallOfFame,
    .callback = NULL,
};

#endif // IS_FRLG

// Registones: ONYX and the pile of stones (scripts/wake/room_power.py)
const struct Tileset gTileset_WakingCave =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_WakingCave,
    .palettes = gTilesetPalettes_WakingCave,
    .metatiles = gMetatiles_WakingCave,
    .metatileAttributes = gMetatileAttributes_WakingCave,
    .callback = NULL,
};

const struct Tileset gTileset_WakingCaveLit =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WakingCaveLit,
    .palettes = gTilesetPalettes_WakingCaveLit,
    .metatiles = gMetatiles_WakingCaveLit,
    .metatileAttributes = gMetatileAttributes_WakingCaveLit,
    .callback = NULL,
};

const struct Tileset gTileset_QueenCity =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_QueenCity,
    .palettes = gTilesetPalettes_QueenCity,
    .metatiles = gMetatiles_QueenCity,
    .metatileAttributes = gMetatileAttributes_QueenCity,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_QueenCity2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_QueenCity2,
    .palettes = gTilesetPalettes_QueenCity2,
    .metatiles = gMetatiles_QueenCity2,
    .metatileAttributes = gMetatileAttributes_QueenCity2,
    .callback = NULL,
};

const struct Tileset gTileset_ExpoCity =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_ExpoCity,
    .palettes = gTilesetPalettes_ExpoCity,
    .metatiles = gMetatiles_ExpoCity,
    .metatileAttributes = gMetatileAttributes_ExpoCity,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_ExpoCity2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ExpoCity2,
    .palettes = gTilesetPalettes_ExpoCity2,
    .metatiles = gMetatiles_ExpoCity2,
    .metatileAttributes = gMetatileAttributes_ExpoCity2,
    .callback = NULL,
};

const struct Tileset gTileset_Oaktown =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Oaktown,
    .palettes = gTilesetPalettes_Oaktown,
    .metatiles = gMetatiles_Oaktown,
    .metatileAttributes = gMetatileAttributes_Oaktown,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Oaktown2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Oaktown2,
    .palettes = gTilesetPalettes_Oaktown2,
    .metatiles = gMetatiles_Oaktown2,
    .metatileAttributes = gMetatileAttributes_Oaktown2,
    .callback = NULL,
};

const struct Tileset gTileset_Harbourton =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Harbourton,
    .palettes = gTilesetPalettes_Harbourton,
    .metatiles = gMetatiles_Harbourton,
    .metatileAttributes = gMetatileAttributes_Harbourton,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Harbourton2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Harbourton2,
    .palettes = gTilesetPalettes_Harbourton2,
    .metatiles = gMetatiles_Harbourton2,
    .metatileAttributes = gMetatileAttributes_Harbourton2,
    .callback = NULL,
};

const struct Tileset gTileset_Frisco =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Frisco,
    .palettes = gTilesetPalettes_Frisco,
    .metatiles = gMetatiles_Frisco,
    .metatileAttributes = gMetatileAttributes_Frisco,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Frisco2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Frisco2,
    .palettes = gTilesetPalettes_Frisco2,
    .metatiles = gMetatiles_Frisco2,
    .metatileAttributes = gMetatileAttributes_Frisco2,
    .callback = NULL,
};

const struct Tileset gTileset_Octavia =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Octavia,
    .palettes = gTilesetPalettes_Octavia,
    .metatiles = gMetatiles_Octavia,
    .metatileAttributes = gMetatileAttributes_Octavia,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Octavia2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Octavia2,
    .palettes = gTilesetPalettes_Octavia2,
    .metatiles = gMetatiles_Octavia2,
    .metatileAttributes = gMetatileAttributes_Octavia2,
    .callback = NULL,
};

const struct Tileset gTileset_Alpenwald =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Alpenwald,
    .palettes = gTilesetPalettes_Alpenwald,
    .metatiles = gMetatiles_Alpenwald,
    .metatileAttributes = gMetatileAttributes_Alpenwald,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Alpenwald2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Alpenwald2,
    .palettes = gTilesetPalettes_Alpenwald2,
    .metatiles = gMetatiles_Alpenwald2,
    .metatileAttributes = gMetatileAttributes_Alpenwald2,
    .callback = NULL,
};

const struct Tileset gTileset_SalemCity =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SalemCity,
    .palettes = gTilesetPalettes_SalemCity,
    .metatiles = gMetatiles_SalemCity,
    .metatileAttributes = gMetatileAttributes_SalemCity,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_SalemCity2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SalemCity2,
    .palettes = gTilesetPalettes_SalemCity2,
    .metatiles = gMetatiles_SalemCity2,
    .metatileAttributes = gMetatileAttributes_SalemCity2,
    .callback = NULL,
};

const struct Tileset gTileset_Westville =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Westville,
    .palettes = gTilesetPalettes_Westville,
    .metatiles = gMetatiles_Westville,
    .metatileAttributes = gMetatileAttributes_Westville,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Westville2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Westville2,
    .palettes = gTilesetPalettes_Westville2,
    .metatiles = gMetatiles_Westville2,
    .metatileAttributes = gMetatileAttributes_Westville2,
    .callback = NULL,
};

const struct Tileset gTileset_Eisen =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Eisen,
    .palettes = gTilesetPalettes_Eisen,
    .metatiles = gMetatiles_Eisen,
    .metatileAttributes = gMetatileAttributes_Eisen,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Eisen2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Eisen2,
    .palettes = gTilesetPalettes_Eisen2,
    .metatiles = gMetatiles_Eisen2,
    .metatileAttributes = gMetatileAttributes_Eisen2,
    .callback = NULL,
};

const struct Tileset gTileset_Zandahr =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Zandahr,
    .palettes = gTilesetPalettes_Zandahr,
    .metatiles = gMetatiles_Zandahr,
    .metatileAttributes = gMetatileAttributes_Zandahr,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Zandahr2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Zandahr2,
    .palettes = gTilesetPalettes_Zandahr2,
    .metatiles = gMetatiles_Zandahr2,
    .metatileAttributes = gMetatileAttributes_Zandahr2,
    .callback = NULL,
};

const struct Tileset gTileset_Cape =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Cape,
    .palettes = gTilesetPalettes_Cape,
    .metatiles = gMetatiles_Cape,
    .metatileAttributes = gMetatileAttributes_Cape,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Cape2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cape2,
    .palettes = gTilesetPalettes_Cape2,
    .metatiles = gMetatiles_Cape2,
    .metatileAttributes = gMetatileAttributes_Cape2,
    .callback = NULL,
};

const struct Tileset gTileset_Bronx =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Bronx,
    .palettes = gTilesetPalettes_Bronx,
    .metatiles = gMetatiles_Bronx,
    .metatileAttributes = gMetatileAttributes_Bronx,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Bronx2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Bronx2,
    .palettes = gTilesetPalettes_Bronx2,
    .metatiles = gMetatiles_Bronx2,
    .metatileAttributes = gMetatileAttributes_Bronx2,
    .callback = NULL,
};

const struct Tileset gTileset_Brook =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Brook,
    .palettes = gTilesetPalettes_Brook,
    .metatiles = gMetatiles_Brook,
    .metatileAttributes = gMetatileAttributes_Brook,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Brook2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Brook2,
    .palettes = gTilesetPalettes_Brook2,
    .metatiles = gMetatiles_Brook2,
    .metatileAttributes = gMetatileAttributes_Brook2,
    .callback = NULL,
};

const struct Tileset gTileset_Atlantis =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Atlantis,
    .palettes = gTilesetPalettes_Atlantis,
    .metatiles = gMetatiles_Atlantis,
    .metatileAttributes = gMetatileAttributes_Atlantis,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Atlantis2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Atlantis2,
    .palettes = gTilesetPalettes_Atlantis2,
    .metatiles = gMetatiles_Atlantis2,
    .metatileAttributes = gMetatileAttributes_Atlantis2,
    .callback = NULL,
};

const struct Tileset gTileset_Citadel =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Citadel,
    .palettes = gTilesetPalettes_Citadel,
    .metatiles = gMetatiles_Citadel,
    .metatileAttributes = gMetatileAttributes_Citadel,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Citadel2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Citadel2,
    .palettes = gTilesetPalettes_Citadel2,
    .metatiles = gMetatiles_Citadel2,
    .metatileAttributes = gMetatileAttributes_Citadel2,
    .callback = NULL,
};
