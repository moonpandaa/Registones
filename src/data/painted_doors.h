// Written by scripts/cities/painted_doors.py: where the leaf of each painted door is, in pixels from the corner of its block

static const struct PaintedDoor sPaintedDoors[] =
{
    {1, 1, 15, 13, PAINTED_DOOR_SWING_RIGHT},
    {3, -2, 13, 13, PAINTED_DOOR_SWING_LEFT},
    {0, -6, 16, 12, PAINTED_DOOR_SLIDE},
    {1, -3, 15, 13, PAINTED_DOOR_SLIDE},
    {3, 1, 13, 13, PAINTED_DOOR_SWING_LEFT},
    {12, 1, 21, 13, PAINTED_DOOR_SWING_LEFT},
    {-4, 1, 5, 13, PAINTED_DOOR_SWING_LEFT},
    {10, -6, 22, 14, PAINTED_DOOR_DOUBLE},
    {-6, -6, 6, 14, PAINTED_DOOR_DOUBLE},
    {-3, 1, 19, 14, PAINTED_DOOR_SLIDE},
    {3, 0, 13, 13, PAINTED_DOOR_SWING_LEFT},
    {2, 0, 14, 13, PAINTED_DOOR_SWING_LEFT},
    {3, -4, 13, 13, PAINTED_DOOR_SWING_LEFT},
    {3, -5, 12, 13, PAINTED_DOOR_SWING_RIGHT},
    {4, -5, 14, 13, PAINTED_DOOR_SWING_LEFT},
    {3, -10, 14, 13, PAINTED_DOOR_SLIDE},
    {1, 1, 15, 13, PAINTED_DOOR_SLIDE},
    {1, -2, 15, 13, PAINTED_DOOR_SLIDE},
    {4, -16, 14, 13, PAINTED_DOOR_SWING_LEFT},
    {4, 1, 12, 11, PAINTED_DOOR_SWING_LEFT},
    {1, -3, 15, 14, PAINTED_DOOR_SWING_RIGHT},
    {11, 1, 21, 13, PAINTED_DOOR_SWING_LEFT},
    {-5, 1, 5, 13, PAINTED_DOOR_SWING_LEFT},
    {11, -1, 21, 13, PAINTED_DOOR_SWING_LEFT},
    {-5, -1, 5, 13, PAINTED_DOOR_SWING_LEFT},
    {9, -4, 23, 13, PAINTED_DOOR_SLIDE},
    {-7, -4, 7, 13, PAINTED_DOOR_SLIDE},
    {1, 0, 15, 13, PAINTED_DOOR_SLIDE},
    {2, -3, 14, 12, PAINTED_DOOR_SLIDE_ONE},
    {1, -3, 15, 14, PAINTED_DOOR_SWING_LEFT},
    {1, 8, 15, 15, PAINTED_DOOR_SLIDE},
    {4, 1, 13, 13, PAINTED_DOOR_SWING_LEFT},
    {11, -4, 21, 13, PAINTED_DOOR_SWING_LEFT},
    {-5, -4, 5, 13, PAINTED_DOOR_SWING_LEFT},
    {1, -4, 15, 14, PAINTED_DOOR_SWING_LEFT},
    {2, -3, 14, 13, PAINTED_DOOR_SWING_LEFT},
    {7, -21, 24, 12, PAINTED_DOOR_DOUBLE},
    {-9, -21, 8, 12, PAINTED_DOOR_DOUBLE},
    {4, 1, 12, 13, PAINTED_DOOR_SWING_LEFT},
};

#define PAINTED_DOOR(block, set, door, noise) {.metatileNum = block, .tileset = &set, .sound = noise, .size = DOOR_SIZE_PAINTED, .tiles = &sPaintedDoors[door]}

static const struct DoorGraphics sPaintedDoorGraphicsTable[] =
{
    PAINTED_DOOR(0x026, gTileset_Oaktown, 0, DOOR_SOUND_NORMAL), // DewfordTown
    PAINTED_DOOR(0x118, gTileset_Zandahr, 1, DOOR_SOUND_NORMAL), // FallarborTown
    PAINTED_DOOR(0x126, gTileset_Zandahr, 2, DOOR_SOUND_SLIDING), // FallarborTown
    PAINTED_DOOR(0x12A, gTileset_Zandahr, 3, DOOR_SOUND_SLIDING), // FallarborTown
    PAINTED_DOOR(0x020, gTileset_Alpenwald, 4, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x10B, gTileset_Alpenwald, 5, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x10C, gTileset_Alpenwald, 6, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x10F, gTileset_Alpenwald, 5, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x110, gTileset_Alpenwald, 6, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x113, gTileset_Alpenwald, 7, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x116, gTileset_Alpenwald, 8, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x11D, gTileset_Alpenwald, 5, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x11E, gTileset_Alpenwald, 6, DOOR_SOUND_NORMAL), // FortreeCity
    PAINTED_DOOR(0x0DB, gTileset_SalemCity, 9, DOOR_SOUND_SLIDING), // LilycoveCity
    PAINTED_DOOR(0x0E1, gTileset_SalemCity, 4, DOOR_SOUND_NORMAL), // LilycoveCity
    PAINTED_DOOR(0x0E6, gTileset_SalemCity, 10, DOOR_SOUND_NORMAL), // LilycoveCity
    PAINTED_DOOR(0x235, gTileset_SalemCity2, 11, DOOR_SOUND_NORMAL), // LilycoveCity
    PAINTED_DOOR(0x25D, gTileset_SalemCity2, 12, DOOR_SOUND_NORMAL), // LilycoveCity
    PAINTED_DOOR(0x034, gTileset_Brook, 13, DOOR_SOUND_NORMAL), // LittlerootTown
    PAINTED_DOOR(0x038, gTileset_Brook, 14, DOOR_SOUND_NORMAL), // LittlerootTown
    PAINTED_DOOR(0x06E, gTileset_Brook, 15, DOOR_SOUND_SLIDING), // LittlerootTown
    PAINTED_DOOR(0x0CB, gTileset_QueenCity, 0, DOOR_SOUND_NORMAL), // MauvilleCity
    PAINTED_DOOR(0x197, gTileset_QueenCity, 16, DOOR_SOUND_SLIDING), // MauvilleCity
    PAINTED_DOOR(0x041, gTileset_Westville, 3, DOOR_SOUND_SLIDING), // MossdeepCity
    PAINTED_DOOR(0x087, gTileset_Westville, 12, DOOR_SOUND_NORMAL), // MossdeepCity
    PAINTED_DOOR(0x0DC, gTileset_Westville, 12, DOOR_SOUND_NORMAL), // MossdeepCity
    PAINTED_DOOR(0x0F7, gTileset_Westville, 12, DOOR_SOUND_NORMAL), // MossdeepCity
    PAINTED_DOOR(0x188, gTileset_Westville, 17, DOOR_SOUND_SLIDING), // MossdeepCity
    PAINTED_DOOR(0x1F4, gTileset_Westville, 18, DOOR_SOUND_NORMAL), // MossdeepCity
    PAINTED_DOOR(0x036, gTileset_Bronx, 19, DOOR_SOUND_NORMAL), // OldaleTown
    PAINTED_DOOR(0x038, gTileset_Bronx, 19, DOOR_SOUND_NORMAL), // OldaleTown
    PAINTED_DOOR(0x039, gTileset_Bronx, 19, DOOR_SOUND_NORMAL), // OldaleTown
    PAINTED_DOOR(0x080, gTileset_Bronx, 4, DOOR_SOUND_NORMAL), // OldaleTown
    PAINTED_DOOR(0x021, gTileset_Octavia, 20, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0EB, gTileset_Octavia, 21, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0EC, gTileset_Octavia, 22, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0EF, gTileset_Octavia, 23, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0F0, gTileset_Octavia, 24, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0F4, gTileset_Octavia, 23, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0F5, gTileset_Octavia, 24, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0F8, gTileset_Octavia, 21, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0F9, gTileset_Octavia, 22, DOOR_SOUND_NORMAL), // PetalburgCity
    PAINTED_DOOR(0x0AA, gTileset_ExpoCity, 25, DOOR_SOUND_SLIDING), // RustboroCity
    PAINTED_DOOR(0x0AB, gTileset_ExpoCity, 26, DOOR_SOUND_SLIDING), // RustboroCity
    PAINTED_DOOR(0x10D, gTileset_ExpoCity, 27, DOOR_SOUND_SLIDING), // RustboroCity
    PAINTED_DOOR(0x1B6, gTileset_ExpoCity, 20, DOOR_SOUND_NORMAL), // RustboroCity
    PAINTED_DOOR(0x1D3, gTileset_ExpoCity, 28, DOOR_SOUND_SLIDING), // RustboroCity
    PAINTED_DOOR(0x216, gTileset_ExpoCity2, 29, DOOR_SOUND_NORMAL), // RustboroCity
    PAINTED_DOOR(0x25D, gTileset_ExpoCity2, 20, DOOR_SOUND_NORMAL), // RustboroCity
    PAINTED_DOOR(0x2DC, gTileset_ExpoCity2, 29, DOOR_SOUND_NORMAL), // RustboroCity
    PAINTED_DOOR(0x318, gTileset_ExpoCity2, 30, DOOR_SOUND_SLIDING), // RustboroCity
    PAINTED_DOOR(0x0AC, gTileset_Harbourton, 31, DOOR_SOUND_NORMAL), // SlateportCity
    PAINTED_DOOR(0x0B0, gTileset_Harbourton, 2, DOOR_SOUND_SLIDING), // SlateportCity
    PAINTED_DOOR(0x0B5, gTileset_Harbourton, 31, DOOR_SOUND_NORMAL), // SlateportCity
    PAINTED_DOOR(0x0EB, gTileset_Harbourton, 29, DOOR_SOUND_NORMAL), // SlateportCity
    PAINTED_DOOR(0x254, gTileset_Harbourton2, 32, DOOR_SOUND_NORMAL), // SlateportCity
    PAINTED_DOOR(0x255, gTileset_Harbourton2, 33, DOOR_SOUND_NORMAL), // SlateportCity
    PAINTED_DOOR(0x05D, gTileset_Eisen, 34, DOOR_SOUND_NORMAL), // SootopolisCity
    PAINTED_DOOR(0x082, gTileset_Eisen, 35, DOOR_SOUND_NORMAL), // SootopolisCity
    PAINTED_DOOR(0x035, gTileset_Cape, 2, DOOR_SOUND_SLIDING), // VerdanturfTown
    PAINTED_DOOR(0x041, gTileset_Cape, 3, DOOR_SOUND_SLIDING), // VerdanturfTown
    PAINTED_DOOR(0x061, gTileset_Cape, 3, DOOR_SOUND_SLIDING), // VerdanturfTown
    PAINTED_DOOR(0x0AD, gTileset_Cape, 12, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x0B8, gTileset_Cape, 12, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x0C3, gTileset_Cape, 36, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x0C4, gTileset_Cape, 37, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x102, gTileset_Cape, 38, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x104, gTileset_Cape, 38, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x106, gTileset_Cape, 38, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x108, gTileset_Cape, 38, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x10A, gTileset_Cape, 38, DOOR_SOUND_NORMAL), // VerdanturfTown
    PAINTED_DOOR(0x126, gTileset_Cape, 12, DOOR_SOUND_NORMAL), // VerdanturfTown
    {}
};
