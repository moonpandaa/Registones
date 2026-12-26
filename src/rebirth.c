#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "gpu_regs.h"
#include "main.h"
#include "pokemon.h"
#include "pokemon_animation.h"
#include "rebirth.h"
#include "sound.h"
#include "sprite.h"

// REBIRTH: what comes out of the machine when two REGIS become one creature.
// Every one of them has a film for its entrance and another one that never stops, from the front and from behind.
#include "data/rebirth.h"

#define FILM_TICKS       5  // screens per picture
#define ROAR_BEFORE_END  8  // pictures

// Each picture is packed against the one before it, and unpacks right over it. A flag byte comes first, then eight
// items: a byte as it is, or 11 bits of where to copy from and 5 bits of how much. What lies ahead of the write
// position is still the last picture. The first picture of a strip never looks ahead
struct Film
{
    u16 entranceCount;
    u16 loopCount;
    u32 offsets[];
};

struct Loop
{
    u16 species;
    u8 picture;
    u8 active:1;
    u8 misses:7;
    u32 sum;
};

static EWRAM_DATA u8 sFilmOfSprite[MAX_SPRITES + 1] = {0};
static EWRAM_DATA struct Loop sLoops[MAX_BATTLERS_COUNT] = {0};

const struct RebirthForm *GetRebirthForm(enum Species species)
{
    if (species < SPECIES_REBIRTH_START || species >= SPECIES_REBIRTH_START + REBIRTH_FORM_COUNT)
        return NULL;
    return &sRebirthForms[species - SPECIES_REBIRTH_START];
}

enum Species GetRebirthSpecies(enum Species anchor, enum Species partner)
{
    for (u32 i = 0; i < REBIRTH_FORM_COUNT; i++)
    {
        if (sRebirthForms[i].anchor == anchor && sRebirthForms[i].partner == partner)
            return SPECIES_REBIRTH_START + i;
    }
    return SPECIES_NONE;
}

ARM_FUNC static void UnpackPicture(const u8 *src, u8 *dest)
{
    u32 pos = 0;

    while (pos < MON_PIC_SIZE)
    {
        u32 flags = *src++;

        for (u32 i = 0; i < 8 && pos < MON_PIC_SIZE; i++, flags >>= 1)
        {
            if (flags & 1)
            {
                u32 item = src[0] | (src[1] << 8);
                u32 from = item & (MON_PIC_SIZE - 1);
                u32 length = (item >> 11) + 3;

                src += 2;
                if (length == 34)
                    length += *src++;
                if (from == pos)
                {
                    pos += length;
                    continue;
                }
                while (length-- != 0)
                    dest[pos++] = dest[from++];
            }
            else
            {
                dest[pos++] = *src++;
            }
        }
    }
}

static const struct Film *GetFilm(const struct RebirthForm *form, bool32 fromBehind)
{
    return (const struct Film *)(fromBehind ? form->back : form->front);
}

static void UnpackFilmPicture(const struct Film *film, u32 picture, u8 *dest)
{
    UnpackPicture((const u8 *)film + film->offsets[picture], dest);
}

// Any other row of 64x64 pictures that was packed by scripts/rebirth/game/strips.py. Each of them stands by itself
void UnpackStripPicture(const u8 *strip, u32 picture, u8 *dest)
{
    UnpackFilmPicture((const struct Film *)strip, picture, dest);
}

void LoadRebirthFirstPicture(enum Species species, bool32 fromBehind, u8 *dest)
{
    UnpackFilmPicture(GetFilm(GetRebirthForm(species), fromBehind), 0, dest);
}

// The entrance and then the endless part, one after the other in the same buffer
u32 LoadRebirthPicture(enum Species species, u32 picture, u8 *buffer)
{
    const struct Film *film = GetFilm(GetRebirthForm(species), FALSE);

    UnpackFilmPicture(film, picture, buffer);
    if (picture == film->entranceCount - ROAR_BEFORE_END)
        return REBIRTH_PICTURE_ROAR;
    if (picture == film->entranceCount - 1)
        return REBIRTH_PICTURE_LAST_OF_ENTRANCE;
    if (picture == film->entranceCount + film->loopCount - 1)
        return REBIRTH_PICTURE_LAST_OF_LOOP;
    return REBIRTH_PICTURE;
}

// The entry animation doesn't know whose it is, so this is told before it starts. 0 is nobody
void SetRebirthFilm(struct Sprite *sprite, enum Species species, bool32 fromBehind)
{
    sFilmOfSprite[sprite - gSprites] = (GetRebirthForm(species) == NULL) ? 0 : (species - SPECIES_REBIRTH_START) * 2 + fromBehind + 1;
}

#define sTimer   data[2]
#define sPicture data[3]

void Anim_FilmRebirth(struct Sprite *sprite)
{
    u32 id = sFilmOfSprite[sprite - gSprites];
    const struct RebirthForm *form;
    const struct Film *film;
    u8 *buffer = (u8 *)sprite->images[1].data; // the place of the second picture

    if (id == 0)
    {
        EndFilm(sprite);
        return;
    }
    form = &sRebirthForms[(id - 1) / 2];
    film = GetFilm(form, (id - 1) & 1);

    if (sprite->sTimer == 0)
    {
        if (sprite->sPicture == film->entranceCount)
        {
            EndFilm(sprite);
            return;
        }
        UnpackFilmPicture(film, sprite->sPicture, buffer);
        RequestSpriteCopy(buffer, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, MON_PIC_SIZE, FALSE, 0);
        // It calls out a second time when it has all of its shape
        if (gMain.inBattle && sprite->sPicture == film->entranceCount - ROAR_BEFORE_END)
            PlayRegiRoar(form->anchor);
    }
    if (++sprite->sTimer >= FILM_TICKS)
    {
        sprite->sTimer = 0;
        sprite->sPicture++;
    }
}

#undef sTimer
#undef sPicture

ARM_FUNC static bool32 IsSamePicture(const u32 *a, const u32 *b)
{
    for (u32 i = 0; i < MON_PIC_SIZE / 4; i += 4)
    {
        if (a[i] != b[i] || a[i + 1] != b[i + 1] || a[i + 2] != b[i + 2] || a[i + 3] != b[i + 3])
            return FALSE;
    }
    return TRUE;
}

ARM_FUNC static u32 SumPicture(const u32 *picture)
{
    u32 sum = 0;

    for (u32 i = 0; i < MON_PIC_SIZE / 4; i++)
        sum = sum * 3 + picture[i];
    return sum;
}

static void UpdateLoop(enum BattlerId battler)
{
    struct Loop *loop = &sLoops[battler];
    struct Sprite *sprite;
    const struct Film *film;
    const u32 *rest, *vram;
    u8 *buffer;
    enum Species species;

    if (gBattlerSpriteIds[battler] >= MAX_SPRITES)
        return;
    sprite = &gSprites[gBattlerSpriteIds[battler]];
    species = GetBattlerVisualSpecies(battler);
    if (!sprite->inUse || GetRebirthForm(species) == NULL || sprite->images != gMonSpritesGfxPtr->frameImages[GetBattlerPosition(battler)])
    {
        loop->active = FALSE;
        return;
    }

    film = GetFilm(GetRebirthForm(species), IsOnPlayerSide(battler));
    rest = (const u32 *)sprite->images[0].data;
    buffer = (u8 *)sprite->images[1].data;
    vram = (const u32 *)(OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP);

    // It goes on only from its own last picture. Whatever else is on screen, a substitute, its entrance
    // or what it transformed into, stays as it is until the resting picture is back
    if (loop->species != species || (loop->active && loop->sum != SumPicture((const u32 *)buffer)))
        loop->active = FALSE;
    if (loop->active && !IsSamePicture(vram, (const u32 *)buffer))
    {
        if (++loop->misses > 2)
            loop->active = FALSE;
        return;
    }
    if (!loop->active)
    {
        if (sprite->callback != SpriteCallbackDummy || !IsSamePicture(vram, rest))
            return;
        loop->species = species;
        loop->active = TRUE;
        loop->picture = 0;
        UnpackFilmPicture(film, film->entranceCount, buffer);
    }

    loop->misses = 0;
    if (++loop->picture >= film->loopCount)
        loop->picture = 0;
    UnpackFilmPicture(film, film->entranceCount + loop->picture, buffer);
    loop->sum = SumPicture((const u32 *)buffer);
    RequestSpriteCopy(buffer, (u8 *)vram, MON_PIC_SIZE, FALSE, 0);
}

// One battler per screen, so that two of them never cost time at once
void UpdateRebirthLoops(void)
{
    static EWRAM_DATA u8 sTimer = 0;

    if (++sTimer >= FILM_TICKS)
        sTimer = 0;
    if (sTimer < gBattlersCount && gMonSpritesGfxPtr != NULL)
        UpdateLoop(sTimer);
}
