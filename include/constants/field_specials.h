#ifndef GUARD_CONSTANTS_FIELD_SPECIALS_H
#define GUARD_CONSTANTS_FIELD_SPECIALS_H

// PC Locations
enum PCLocation
{
    PC_LOCATION_OTHER,
    PC_LOCATION_BRENDANS_HOUSE,
    PC_LOCATION_MAYS_HOUSE,
    PC_LOCATION_PLAYER_HOUSE_FRLG
};

// SS Tidal Locations
enum SSTidalLocation
{
    SS_TIDAL_LOCATION_CURRENTS,
    SS_TIDAL_LOCATION_SLATEPORT,
    SS_TIDAL_LOCATION_LILYCOVE,
    SS_TIDAL_LOCATION_ROUTE124,
    SS_TIDAL_LOCATION_ROUTE131,
};

enum SSTidalState
{
    SS_TIDAL_BOARD_SLATEPORT = 1,
    SS_TIDAL_DEPART_SLATEPORT,
    SS_TIDAL_HALFWAY_LILYCOVE,
    SS_TIDAL_LAND_LILYCOVE,
    SS_TIDAL_BOARD_LILYCOVE,
    SS_TIDAL_DEPART_LILYCOVE,
    SS_TIDAL_HALFWAY_SLATEPORT,
    SS_TIDAL_LAND_SLATEPORT,
    SS_TIDAL_EXIT_CURRENTS_RIGHT,
    SS_TIDAL_EXIT_CURRENTS_LEFT,
};

#define SS_TIDAL_MAX_STEPS 205

// Scrollable Multichoice Menus
enum ScrollMulti
{
    SCROLL_MULTI_NONE,
    SCROLL_MULTI_GLASS_WORKSHOP_VENDOR,
    SCROLL_MULTI_POKEMON_FAN_CLUB_RATER,
    SCROLL_MULTI_BF_EXCHANGE_CORNER_DECOR_VENDOR_1,
    SCROLL_MULTI_BF_EXCHANGE_CORNER_DECOR_VENDOR_2,
    SCROLL_MULTI_BF_EXCHANGE_CORNER_VITAMIN_VENDOR,
    SCROLL_MULTI_BF_EXCHANGE_CORNER_HOLD_ITEM_VENDOR,
    SCROLL_MULTI_BERRY_POWDER_VENDOR,
    SCROLL_MULTI_BF_RECEPTIONIST,
    SCROLL_MULTI_BF_MOVE_TUTOR_1,
    SCROLL_MULTI_BF_MOVE_TUTOR_2,
    SCROLL_MULTI_SS_TIDAL_DESTINATION,
    SCROLL_MULTI_BATTLE_TENT_RULES,
    SCROLL_MULTI_BADGES,
    SCROLL_MULTI_SILPHCO_FLOORS,
};

#define MAX_SCROLL_MULTI_ON_SCREEN 6
#define MAX_SCROLL_MULTI_LENGTH 16

// Dept Store Floor Numbers
enum DeptStoreFloorNumber
{
    DEPT_STORE_FLOORNUM_B4F,
    DEPT_STORE_FLOORNUM_B3F,
    DEPT_STORE_FLOORNUM_B2F,
    DEPT_STORE_FLOORNUM_B1F,
    DEPT_STORE_FLOORNUM_1F,
    DEPT_STORE_FLOORNUM_2F,
    DEPT_STORE_FLOORNUM_3F,
    DEPT_STORE_FLOORNUM_4F,
    DEPT_STORE_FLOORNUM_5F,
    DEPT_STORE_FLOORNUM_6F,
    DEPT_STORE_FLOORNUM_7F,
    DEPT_STORE_FLOORNUM_8F,
    DEPT_STORE_FLOORNUM_9F,
    DEPT_STORE_FLOORNUM_10F,
    DEPT_STORE_FLOORNUM_11F,
    DEPT_STORE_FLOORNUM_ROOFTOP,
};

// Lilycove Pokémon Trainer Fan Club
#define NUM_TRAINER_FAN_CLUB_MEMBERS  8

#define FANCLUB_GOT_FIRST_FANS 7
#define FANCLUB_MEMBER1        8
#define FANCLUB_MEMBER2        9
#define FANCLUB_MEMBER3        10
#define FANCLUB_MEMBER4        11
#define FANCLUB_MEMBER5        12
#define FANCLUB_MEMBER6        13
#define FANCLUB_MEMBER7        14
#define FANCLUB_MEMBER8        15

#define FANCOUNTER_DEFEATED_DRAKE    0
#define FANCOUNTER_BATTLED_AT_BASE   1
#define FANCOUNTER_FINISHED_CONTEST  2
#define FANCOUNTER_USED_BATTLE_TOWER 3

// Return values for DoDeoxysRockInteraction
enum DeoxysRockResult
{
    DEOXYS_ROCK_FAILED,
    DEOXYS_ROCK_PROGRESSED,
    DEOXYS_ROCK_SOLVED,
    DEOXYS_ROCK_COMPLETE,
};

enum {
    OPEN_PARTY_SCREEN,
    NO_PARTY_SCREEN
};

enum {
    CURRENT_POSITION,
    TEMPLATE_POSITION
};


enum RockSmashResult {
    ROCK_SMASH_NONE = 0,
    ROCK_SMASH_ENCOUNTER = 1,
    ROCK_SMASH_ITEM = 2,
};


// Registones: colours for DoStoneGlowEffect (VAR_0x8004)
#define STONE_GLOW_POWER    0
#define STONE_GLOW_SPACE    1
#define STONE_GLOW_REALITY  2
#define STONE_GLOW_SOUL     3
#define STONE_GLOW_MIND     4
#define STONE_GLOW_TIME     5
#define STONE_GLOW_VICTOR   6
#define STONE_GLOW_NONE     0xFF
#define STONE_GLOW_BROKEN_SKY 7 // not a stone: the light over EISEN CITY during the invasion

// Registones: for ChangeEclipseLight (VAR_0x8004), at the end of the path on MT. VOR
#define ECLIPSE_LIGHT_ORANGE  0 // the way it always is up there
#define ECLIPSE_LIGHT_PORTAL  1 // from when the eclipse opens until HE has lost
#define ECLIPSE_LIGHT_MORNING 2 // the sun is back

// Registones: is there a REGIMON that never evolved? (FindUnevolvedRegimon)
#define LONELY_REGIMON_NONE  0
#define LONELY_REGIMON_HERE  1
#define LONELY_REGIMON_IN_PC 2

// Registones: what the stone on MT. VOR thinks of the POKéMON it is shown (CheckGiftForTheStone)
#define GIFT_ACCEPTED     0
#define GIFT_CANCELLED    1
#define GIFT_EGG          2
#define GIFT_REGIMON      3
#define GIFT_TOO_FEW_LEFT 4
#define GIFT_NOT_MISSED   5

// Registones: how the bunker under the lab changes. See SetBunkerBlocks
#define BUNKER_BLOCKS_LIGHTS_OFF    0
#define BUNKER_BLOCKS_MISSION_BOARD 1
#define BUNKER_BLOCKS_BROKEN_CHAIR  2
#define BUNKER_BLOCKS_UNPLUGGED     3
#define BUNKER_BLOCKS_LIGHTS_ON     4

// Registones: what the big screen shows. See SetArnimFace
#define ARNIM_FACE_CALM     0
#define ARNIM_FACE_TALKING  1
#define ARNIM_FACE_SMILING  2
#define ARNIM_FACE_ANGRY    3
#define ARNIM_FACE_GLITCH   4
#define ARNIM_FACE_STATIC   5
#define ARNIM_FACE_OFF      6

// Registones: can this POKéMON learn a boss's ability from the HEADMASTER? See CheckPupil
#define PUPIL_ACCEPTED      0
#define PUPIL_CANCELLED     1
#define PUPIL_EGG           2
#define PUPIL_NO_LESSON     3
#define PUPIL_FORBIDDEN     4
#define PUPIL_ALREADY_KNOWS 5
#define PUPIL_MAIL          6
#define PUPIL_LAST_ONE      7

// Registones: how far along it is. See GetLessonState
#define LESSON_NOBODY   0
#define LESSON_STARTED  1
#define LESSON_HALFWAY  2
#define LESSON_FINISHED 3

// Registones: how the school in SALEM CITY and its steel copy change. See SetSchoolBlocks
#define SCHOOL_BLOCKS_EMPTY_SCHOOL       0
#define SCHOOL_BLOCKS_GATE_OPEN          1
#define SCHOOL_BLOCKS_STEAM_GONE         2
#define SCHOOL_BLOCKS_VAULT_OPEN         3
#define SCHOOL_BLOCKS_LOUDSPEAKER_BROKEN 4
#define SCHOOL_BLOCKS_FREEZER_OPEN       5
#define SCHOOL_BLOCKS_WAY_OUT            6
#define SCHOOL_BLOCKS_MACHINE_OFF        7

// Registones: what the headmaster finds. See BringOutHiddenGift
#define HIDDEN_GIFT_DONE    0
#define HIDDEN_GIFT_NONE    1
#define HIDDEN_GIFT_ALREADY 2
#define HIDDEN_GIFT_EGG     3

#endif // GUARD_CONSTANTS_FIELD_SPECIALS_H
