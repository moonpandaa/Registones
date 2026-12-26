// Registones: made by scripts/entrance/moves.py
static const u32 sMoveMasters1[] = INCGFX_U32("graphics/boss_intros/move_masters_1.png", ".4bpp.smol");
static const u32 sMoveMasters2[] = INCGFX_U32("graphics/boss_intros/move_masters_2.png", ".4bpp.smol");
static const u32 sMoveMasters3[] = INCGFX_U32("graphics/boss_intros/move_masters_3.png", ".4bpp.smol");
static const u32 sMoveMasters4[] = INCGFX_U32("graphics/boss_intros/move_masters_4.png", ".4bpp.smol");
static const u32 sMoveMasters5[] = INCGFX_U32("graphics/boss_intros/move_masters_5.png", ".4bpp.smol");
static const u32 sMoveMasters6[] = INCGFX_U32("graphics/boss_intros/move_masters_6.png", ".4bpp.smol");
static const u32 sMoveMasters7[] = INCGFX_U32("graphics/boss_intros/move_masters_7.png", ".4bpp.smol");
static const u32 sMoveMasters8[] = INCGFX_U32("graphics/boss_intros/move_masters_8.png", ".4bpp.smol");
static const u32 sMoveMasters9[] = INCGFX_U32("graphics/boss_intros/move_masters_9.png", ".4bpp.smol");
static const u32 *const sFramesMasters[] = {sMoveMasters1, sMoveMasters2, sMoveMasters3, sMoveMasters4, sMoveMasters5, sMoveMasters6, sMoveMasters7, sMoveMasters8, sMoveMasters9};
static const struct BossFrame sStepsMasters[] =
{
    {5, 8},
    {6, 16},
    {7, 4, SE_M_RAZOR_WIND2},
    {8, 5},
    {0, 6},
    {9, 5, SE_M_DETECT},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const u32 sMoveErik1[] = INCGFX_U32("graphics/boss_intros/move_erik_1.png", ".4bpp.smol");
static const u32 sMoveErik2[] = INCGFX_U32("graphics/boss_intros/move_erik_2.png", ".4bpp.smol");
static const u32 sMoveErik3[] = INCGFX_U32("graphics/boss_intros/move_erik_3.png", ".4bpp.smol");
static const u32 sMoveErik4[] = INCGFX_U32("graphics/boss_intros/move_erik_4.png", ".4bpp.smol");
static const u32 sMoveErik5[] = INCGFX_U32("graphics/boss_intros/move_erik_5.png", ".4bpp.smol");
static const u32 sMoveErik6[] = INCGFX_U32("graphics/boss_intros/move_erik_6.png", ".4bpp.smol");
static const u32 sMoveErik7[] = INCGFX_U32("graphics/boss_intros/move_erik_7.png", ".4bpp.smol");
static const u32 *const sFramesErik[] = {sMoveErik1, sMoveErik2, sMoveErik3, sMoveErik4, sMoveErik5, sMoveErik6, sMoveErik7};
static const struct BossFrame sStepsErik[] =
{
    {5, 5, SE_M_THUNDERBOLT2},
    {6, 5},
    {7, 5},
    {5, 5},
    {6, 5},
    {7, 6},
    {0, 6},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 7},
};
static const u32 sMoveFlint1[] = INCGFX_U32("graphics/boss_intros/move_flint_1.png", ".4bpp.smol");
static const u32 sMoveFlint2[] = INCGFX_U32("graphics/boss_intros/move_flint_2.png", ".4bpp.smol");
static const u32 sMoveFlint3[] = INCGFX_U32("graphics/boss_intros/move_flint_3.png", ".4bpp.smol");
static const u32 sMoveFlint4[] = INCGFX_U32("graphics/boss_intros/move_flint_4.png", ".4bpp.smol");
static const u32 sMoveFlint5[] = INCGFX_U32("graphics/boss_intros/move_flint_5.png", ".4bpp.smol");
static const u32 sMoveFlint6[] = INCGFX_U32("graphics/boss_intros/move_flint_6.png", ".4bpp.smol");
static const u32 sMoveFlint7[] = INCGFX_U32("graphics/boss_intros/move_flint_7.png", ".4bpp.smol");
static const u32 sMoveFlint8[] = INCGFX_U32("graphics/boss_intros/move_flint_8.png", ".4bpp.smol");
static const u32 sMoveFlint9[] = INCGFX_U32("graphics/boss_intros/move_flint_9.png", ".4bpp.smol");
static const u32 sMoveFlint10[] = INCGFX_U32("graphics/boss_intros/move_flint_10.png", ".4bpp.smol");
static const u32 sMoveFlint11[] = INCGFX_U32("graphics/boss_intros/move_flint_11.png", ".4bpp.smol");
static const u32 sMoveFlint12[] = INCGFX_U32("graphics/boss_intros/move_flint_12.png", ".4bpp.smol");
static const u32 sMoveFlint13[] = INCGFX_U32("graphics/boss_intros/move_flint_13.png", ".4bpp.smol");
static const u32 sMoveFlint14[] = INCGFX_U32("graphics/boss_intros/move_flint_14.png", ".4bpp.smol");
static const u32 sMoveFlint15[] = INCGFX_U32("graphics/boss_intros/move_flint_15.png", ".4bpp.smol");
static const u32 *const sFramesFlint[] = {sMoveFlint1, sMoveFlint2, sMoveFlint3, sMoveFlint4, sMoveFlint5, sMoveFlint6, sMoveFlint7, sMoveFlint8, sMoveFlint9, sMoveFlint10, sMoveFlint11, sMoveFlint12, sMoveFlint13, sMoveFlint14, sMoveFlint15};
static const struct BossFrame sStepsFlint[] =
{
    {5, 6},
    {6, 14},
    {7, 6, SE_M_SAND_TOMB},
    {8, 6},
    {7, 5},
    {8, 8},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardFlint[] =
{
    {9, 10},
    {10, 10},
    {9, 10},
    {10, 10},
    {11, 26, SE_M_LOCK_ON},
    {12, 6, SE_M_SAND_TOMB, CARD_SHAKE},
    {13, 6},
    {14, 6, 0, CARD_SHAKE},
    {15, 6},
    {0, 10},
    {6, 8},
    {7, 10, SE_M_SAND_TOMB, CARD_SHAKE},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 12},
};
static const u32 sMoveEddy1[] = INCGFX_U32("graphics/boss_intros/move_eddy_1.png", ".4bpp.smol");
static const u32 sMoveEddy2[] = INCGFX_U32("graphics/boss_intros/move_eddy_2.png", ".4bpp.smol");
static const u32 sMoveEddy3[] = INCGFX_U32("graphics/boss_intros/move_eddy_3.png", ".4bpp.smol");
static const u32 sMoveEddy4[] = INCGFX_U32("graphics/boss_intros/move_eddy_4.png", ".4bpp.smol");
static const u32 sMoveEddy5[] = INCGFX_U32("graphics/boss_intros/move_eddy_5.png", ".4bpp.smol");
static const u32 sMoveEddy6[] = INCGFX_U32("graphics/boss_intros/move_eddy_6.png", ".4bpp.smol");
static const u32 sMoveEddy7[] = INCGFX_U32("graphics/boss_intros/move_eddy_7.png", ".4bpp.smol");
static const u32 sMoveEddy8[] = INCGFX_U32("graphics/boss_intros/move_eddy_8.png", ".4bpp.smol");
static const u32 sMoveEddy9[] = INCGFX_U32("graphics/boss_intros/move_eddy_9.png", ".4bpp.smol");
static const u32 sMoveEddy10[] = INCGFX_U32("graphics/boss_intros/move_eddy_10.png", ".4bpp.smol");
static const u32 sMoveEddy11[] = INCGFX_U32("graphics/boss_intros/move_eddy_11.png", ".4bpp.smol");
static const u32 sMoveEddy12[] = INCGFX_U32("graphics/boss_intros/move_eddy_12.png", ".4bpp.smol");
static const u32 sMoveEddy13[] = INCGFX_U32("graphics/boss_intros/move_eddy_13.png", ".4bpp.smol");
static const u32 sMoveEddy14[] = INCGFX_U32("graphics/boss_intros/move_eddy_14.png", ".4bpp.smol");
static const u32 sMoveEddy15[] = INCGFX_U32("graphics/boss_intros/move_eddy_15.png", ".4bpp.smol");
static const u32 sMoveEddy16[] = INCGFX_U32("graphics/boss_intros/move_eddy_16.png", ".4bpp.smol");
static const u32 *const sFramesEddy[] = {sMoveEddy1, sMoveEddy2, sMoveEddy3, sMoveEddy4, sMoveEddy5, sMoveEddy6, sMoveEddy7, sMoveEddy8, sMoveEddy9, sMoveEddy10, sMoveEddy11, sMoveEddy12, sMoveEddy13, sMoveEddy14, sMoveEddy15, sMoveEddy16};
static const struct BossFrame sStepsEddy[] =
{
    {5, 5},
    {6, 5, SE_M_ACID_ARMOR},
    {7, 8},
    {8, 8},
    {7, 8},
    {8, 8},
    {6, 5},
    {5, 5},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 8},
};
static const struct BossFrame sCardEddy[] =
{
    {9, 16},
    {10, 12},
    {9, 12},
    {11, 8, SE_M_ACID_ARMOR},
    {12, 7},
    {13, 7, 0, CARD_SHAKE},
    {14, 7},
    {15, 7, SE_M_ACID_ARMOR},
    {16, 8},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 9},
};
static const u32 sMoveOtto1[] = INCGFX_U32("graphics/boss_intros/move_otto_1.png", ".4bpp.smol");
static const u32 sMoveOtto2[] = INCGFX_U32("graphics/boss_intros/move_otto_2.png", ".4bpp.smol");
static const u32 sMoveOtto3[] = INCGFX_U32("graphics/boss_intros/move_otto_3.png", ".4bpp.smol");
static const u32 sMoveOtto4[] = INCGFX_U32("graphics/boss_intros/move_otto_4.png", ".4bpp.smol");
static const u32 sMoveOtto5[] = INCGFX_U32("graphics/boss_intros/move_otto_5.png", ".4bpp.smol");
static const u32 sMoveOtto6[] = INCGFX_U32("graphics/boss_intros/move_otto_6.png", ".4bpp.smol");
static const u32 sMoveOtto7[] = INCGFX_U32("graphics/boss_intros/move_otto_7.png", ".4bpp.smol");
static const u32 sMoveOtto8[] = INCGFX_U32("graphics/boss_intros/move_otto_8.png", ".4bpp.smol");
static const u32 sMoveOtto9[] = INCGFX_U32("graphics/boss_intros/move_otto_9.png", ".4bpp.smol");
static const u32 sMoveOtto10[] = INCGFX_U32("graphics/boss_intros/move_otto_10.png", ".4bpp.smol");
static const u32 sMoveOtto11[] = INCGFX_U32("graphics/boss_intros/move_otto_11.png", ".4bpp.smol");
static const u32 sMoveOtto12[] = INCGFX_U32("graphics/boss_intros/move_otto_12.png", ".4bpp.smol");
static const u32 sMoveOtto13[] = INCGFX_U32("graphics/boss_intros/move_otto_13.png", ".4bpp.smol");
static const u32 sMoveOtto14[] = INCGFX_U32("graphics/boss_intros/move_otto_14.png", ".4bpp.smol");
static const u32 sMoveOtto15[] = INCGFX_U32("graphics/boss_intros/move_otto_15.png", ".4bpp.smol");
static const u32 *const sFramesOtto[] = {sMoveOtto1, sMoveOtto2, sMoveOtto3, sMoveOtto4, sMoveOtto5, sMoveOtto6, sMoveOtto7, sMoveOtto8, sMoveOtto9, sMoveOtto10, sMoveOtto11, sMoveOtto12, sMoveOtto13, sMoveOtto14, sMoveOtto15};
static const struct BossFrame sStepsOtto[] =
{
    {5, 6, SE_M_LOCK_ON},
    {6, 12},
    {7, 5, SE_M_VITAL_THROW2},
    {8, 5},
    {7, 8},
    {8, 5},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardOtto[] =
{
    {9, 14, SE_M_VITAL_THROW2},
    {10, 9, SE_M_VITAL_THROW2},
    {11, 14},
    {10, 9, SE_M_VITAL_THROW2},
    {9, 12},
    {12, 8},
    {13, 6, SE_M_RAZOR_WIND2},
    {14, 6, SE_M_EARTHQUAKE, CARD_SHAKE},
    {15, 8},
    {0, 10},
    {5, 6, SE_M_LOCK_ON},
    {6, 8},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 12},
};
static const u32 sMoveSchmidt1[] = INCGFX_U32("graphics/boss_intros/move_schmidt_1.png", ".4bpp.smol");
static const u32 sMoveSchmidt2[] = INCGFX_U32("graphics/boss_intros/move_schmidt_2.png", ".4bpp.smol");
static const u32 sMoveSchmidt3[] = INCGFX_U32("graphics/boss_intros/move_schmidt_3.png", ".4bpp.smol");
static const u32 sMoveSchmidt4[] = INCGFX_U32("graphics/boss_intros/move_schmidt_4.png", ".4bpp.smol");
static const u32 sMoveSchmidt5[] = INCGFX_U32("graphics/boss_intros/move_schmidt_5.png", ".4bpp.smol");
static const u32 sMoveSchmidt6[] = INCGFX_U32("graphics/boss_intros/move_schmidt_6.png", ".4bpp.smol");
static const u32 sMoveSchmidt7[] = INCGFX_U32("graphics/boss_intros/move_schmidt_7.png", ".4bpp.smol");
static const u32 sMoveSchmidt8[] = INCGFX_U32("graphics/boss_intros/move_schmidt_8.png", ".4bpp.smol");
static const u32 sMoveSchmidt9[] = INCGFX_U32("graphics/boss_intros/move_schmidt_9.png", ".4bpp.smol");
static const u32 sMoveSchmidt10[] = INCGFX_U32("graphics/boss_intros/move_schmidt_10.png", ".4bpp.smol");
static const u32 sMoveSchmidt11[] = INCGFX_U32("graphics/boss_intros/move_schmidt_11.png", ".4bpp.smol");
static const u32 sMoveSchmidt12[] = INCGFX_U32("graphics/boss_intros/move_schmidt_12.png", ".4bpp.smol");
static const u32 sMoveSchmidt13[] = INCGFX_U32("graphics/boss_intros/move_schmidt_13.png", ".4bpp.smol");
static const u32 sMoveSchmidt14[] = INCGFX_U32("graphics/boss_intros/move_schmidt_14.png", ".4bpp.smol");
static const u32 sMoveSchmidt15[] = INCGFX_U32("graphics/boss_intros/move_schmidt_15.png", ".4bpp.smol");
static const u32 sMoveSchmidt16[] = INCGFX_U32("graphics/boss_intros/move_schmidt_16.png", ".4bpp.smol");
static const u32 sMoveSchmidt17[] = INCGFX_U32("graphics/boss_intros/move_schmidt_17.png", ".4bpp.smol");
static const u32 sMoveSchmidt18[] = INCGFX_U32("graphics/boss_intros/move_schmidt_18.png", ".4bpp.smol");
static const u32 sMoveSchmidt19[] = INCGFX_U32("graphics/boss_intros/move_schmidt_19.png", ".4bpp.smol");
static const u32 sMoveSchmidt20[] = INCGFX_U32("graphics/boss_intros/move_schmidt_20.png", ".4bpp.smol");
static const u32 sMoveSchmidt21[] = INCGFX_U32("graphics/boss_intros/move_schmidt_21.png", ".4bpp.smol");
static const u32 *const sFramesSchmidt[] = {sMoveSchmidt1, sMoveSchmidt2, sMoveSchmidt3, sMoveSchmidt4, sMoveSchmidt5, sMoveSchmidt6, sMoveSchmidt7, sMoveSchmidt8, sMoveSchmidt9, sMoveSchmidt10, sMoveSchmidt11, sMoveSchmidt12, sMoveSchmidt13, sMoveSchmidt14, sMoveSchmidt15, sMoveSchmidt16, sMoveSchmidt17, sMoveSchmidt18, sMoveSchmidt19, sMoveSchmidt20, sMoveSchmidt21};
static const struct BossFrame sStepsSchmidt[] =
{
    {5, 6, SE_M_COSMIC_POWER},
    {6, 5},
    {5, 5},
    {6, 5},
    {5, 5},
    {6, 8},
    {5, 6},
    {1, 10},
    {2, 10},
    {3, 10},
    {4, 10},
    {BOSS_LOOP, 7},
};
static const struct BossFrame sCardSchmidt[] =
{
    {7, 16},
    {8, 12},
    {7, 8},
    {9, 16},
    {10, 10, SE_M_RAZOR_WIND2},
    {11, 7},
    {12, 7},
    {13, 7, SE_M_RAZOR_WIND2},
    {14, 9},
    {15, 6},
    {16, 5},
    {17, 5},
    {18, 6, SE_M_COSMIC_POWER, CARD_SHAKE},
    {19, 6},
    {18, 6},
    {19, 6},
    {20, 12},
    {21, 12},
    {BOSS_LOOP, 16},
};
static const u16 sPaletteSchmidt[] = {RGB(14, 24, 20), RGB(0, 0, 0), RGB(2, 2, 3), RGB(4, 4, 6), RGB(12, 1, 4), RGB(8, 8, 11), RGB(20, 3, 5), RGB(27, 7, 6), RGB(22, 14, 11), RGB(6, 15, 27), RGB(31, 16, 12), RGB(12, 21, 31), RGB(31, 27, 25), RGB(29, 22, 18), RGB(25, 30, 31), RGB(31, 31, 31)};
static const u32 sMoveScarlet1[] = INCGFX_U32("graphics/boss_intros/move_scarlet_1.png", ".4bpp.smol");
static const u32 sMoveScarlet2[] = INCGFX_U32("graphics/boss_intros/move_scarlet_2.png", ".4bpp.smol");
static const u32 sMoveScarlet3[] = INCGFX_U32("graphics/boss_intros/move_scarlet_3.png", ".4bpp.smol");
static const u32 sMoveScarlet4[] = INCGFX_U32("graphics/boss_intros/move_scarlet_4.png", ".4bpp.smol");
static const u32 sMoveScarlet5[] = INCGFX_U32("graphics/boss_intros/move_scarlet_5.png", ".4bpp.smol");
static const u32 sMoveScarlet6[] = INCGFX_U32("graphics/boss_intros/move_scarlet_6.png", ".4bpp.smol");
static const u32 sMoveScarlet7[] = INCGFX_U32("graphics/boss_intros/move_scarlet_7.png", ".4bpp.smol");
static const u32 sMoveScarlet8[] = INCGFX_U32("graphics/boss_intros/move_scarlet_8.png", ".4bpp.smol");
static const u32 sMoveScarlet9[] = INCGFX_U32("graphics/boss_intros/move_scarlet_9.png", ".4bpp.smol");
static const u32 sMoveScarlet10[] = INCGFX_U32("graphics/boss_intros/move_scarlet_10.png", ".4bpp.smol");
static const u32 sMoveScarlet11[] = INCGFX_U32("graphics/boss_intros/move_scarlet_11.png", ".4bpp.smol");
static const u32 sMoveScarlet12[] = INCGFX_U32("graphics/boss_intros/move_scarlet_12.png", ".4bpp.smol");
static const u32 sMoveScarlet13[] = INCGFX_U32("graphics/boss_intros/move_scarlet_13.png", ".4bpp.smol");
static const u32 *const sFramesScarlet[] = {sMoveScarlet1, sMoveScarlet2, sMoveScarlet3, sMoveScarlet4, sMoveScarlet5, sMoveScarlet6, sMoveScarlet7, sMoveScarlet8, sMoveScarlet9, sMoveScarlet10, sMoveScarlet11, sMoveScarlet12, sMoveScarlet13};
static const struct BossFrame sStepsScarlet[] =
{
    {5, 6, SE_M_MOONLIGHT},
    {6, 6},
    {7, 6},
    {6, 6},
    {7, 6},
    {5, 6},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardScarlet[] =
{
    {8, 12, 0, CARD_GRAY},
    {9, 12, 0, CARD_GRAY},
    {8, 10, 0, CARD_GRAY},
    {10, 5, SE_M_TELEPORT},
    {8, 10, 0, CARD_GRAY},
    {11, 5, SE_M_TELEPORT},
    {13, 5, 0, CARD_GRAY},
    {12, 5, SE_M_MOONLIGHT, CARD_SHAKE},
    {5, 6},
    {6, 7},
    {7, 7},
    {6, 7},
    {7, 7},
    {6, 7},
    {11, 5, SE_M_TELEPORT},
    {13, 5, 0, CARD_GRAY},
    {10, 5, 0, CARD_GRAY},
    {8, 14, 0, CARD_GRAY},
    {9, 14, 0, CARD_GRAY},
    {BOSS_LOOP, 17},
};
static const u32 sMoveMagnus1[] = INCGFX_U32("graphics/boss_intros/move_magnus_1.png", ".4bpp.smol");
static const u32 sMoveMagnus2[] = INCGFX_U32("graphics/boss_intros/move_magnus_2.png", ".4bpp.smol");
static const u32 sMoveMagnus3[] = INCGFX_U32("graphics/boss_intros/move_magnus_3.png", ".4bpp.smol");
static const u32 sMoveMagnus4[] = INCGFX_U32("graphics/boss_intros/move_magnus_4.png", ".4bpp.smol");
static const u32 sMoveMagnus5[] = INCGFX_U32("graphics/boss_intros/move_magnus_5.png", ".4bpp.smol");
static const u32 sMoveMagnus6[] = INCGFX_U32("graphics/boss_intros/move_magnus_6.png", ".4bpp.smol");
static const u32 sMoveMagnus7[] = INCGFX_U32("graphics/boss_intros/move_magnus_7.png", ".4bpp.smol");
static const u32 sMoveMagnus8[] = INCGFX_U32("graphics/boss_intros/move_magnus_8.png", ".4bpp.smol");
static const u32 sMoveMagnus9[] = INCGFX_U32("graphics/boss_intros/move_magnus_9.png", ".4bpp.smol");
static const u32 sMoveMagnus10[] = INCGFX_U32("graphics/boss_intros/move_magnus_10.png", ".4bpp.smol");
static const u32 sMoveMagnus11[] = INCGFX_U32("graphics/boss_intros/move_magnus_11.png", ".4bpp.smol");
static const u32 sMoveMagnus12[] = INCGFX_U32("graphics/boss_intros/move_magnus_12.png", ".4bpp.smol");
static const u32 sMoveMagnus13[] = INCGFX_U32("graphics/boss_intros/move_magnus_13.png", ".4bpp.smol");
static const u32 sMoveMagnus14[] = INCGFX_U32("graphics/boss_intros/move_magnus_14.png", ".4bpp.smol");
static const u32 sMoveMagnus15[] = INCGFX_U32("graphics/boss_intros/move_magnus_15.png", ".4bpp.smol");
static const u32 sMoveMagnus16[] = INCGFX_U32("graphics/boss_intros/move_magnus_16.png", ".4bpp.smol");
static const u32 sMoveMagnus17[] = INCGFX_U32("graphics/boss_intros/move_magnus_17.png", ".4bpp.smol");
static const u32 sMoveMagnus18[] = INCGFX_U32("graphics/boss_intros/move_magnus_18.png", ".4bpp.smol");
static const u32 sMoveMagnus19[] = INCGFX_U32("graphics/boss_intros/move_magnus_19.png", ".4bpp.smol");
static const u32 *const sFramesMagnus[] = {sMoveMagnus1, sMoveMagnus2, sMoveMagnus3, sMoveMagnus4, sMoveMagnus5, sMoveMagnus6, sMoveMagnus7, sMoveMagnus8, sMoveMagnus9, sMoveMagnus10, sMoveMagnus11, sMoveMagnus12, sMoveMagnus13, sMoveMagnus14, sMoveMagnus15, sMoveMagnus16, sMoveMagnus17, sMoveMagnus18, sMoveMagnus19};
static const struct BossFrame sStepsMagnus[] =
{
    {5, 5, SE_M_DOUBLE_TEAM},
    {6, 5},
    {5, 5},
    {6, 5},
    {7, 10},
    {5, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardMagnus[] =
{
    {8, 14},
    {9, 6},
    {10, 6},
    {11, 8},
    {12, 6, SE_M_DOUBLE_TEAM, CARD_GRIP},
    {13, 6},
    {12, 6},
    {13, 6},
    {14, 8, SE_M_COSMIC_POWER, CARD_THROW},
    {15, 17},
    {16, 10, SE_M_RAZOR_WIND2},
    {15, 11},
    {16, 10, SE_M_RAZOR_WIND2},
    {17, 10},
    {18, 12},
    {19, 12},
    {18, 12},
    {19, 12},
    {BOSS_LOOP, 14},
};
static const u32 sMoveCain1[] = INCGFX_U32("graphics/boss_intros/move_cain_1.png", ".4bpp.smol");
static const u32 sMoveCain2[] = INCGFX_U32("graphics/boss_intros/move_cain_2.png", ".4bpp.smol");
static const u32 sMoveCain3[] = INCGFX_U32("graphics/boss_intros/move_cain_3.png", ".4bpp.smol");
static const u32 sMoveCain4[] = INCGFX_U32("graphics/boss_intros/move_cain_4.png", ".4bpp.smol");
static const u32 sMoveCain5[] = INCGFX_U32("graphics/boss_intros/move_cain_5.png", ".4bpp.smol");
static const u32 sMoveCain6[] = INCGFX_U32("graphics/boss_intros/move_cain_6.png", ".4bpp.smol");
static const u32 sMoveCain7[] = INCGFX_U32("graphics/boss_intros/move_cain_7.png", ".4bpp.smol");
static const u32 sMoveCain8[] = INCGFX_U32("graphics/boss_intros/move_cain_8.png", ".4bpp.smol");
static const u32 sMoveCain9[] = INCGFX_U32("graphics/boss_intros/move_cain_9.png", ".4bpp.smol");
static const u32 sMoveCain10[] = INCGFX_U32("graphics/boss_intros/move_cain_10.png", ".4bpp.smol");
static const u32 sMoveCain11[] = INCGFX_U32("graphics/boss_intros/move_cain_11.png", ".4bpp.smol");
static const u32 sMoveCain12[] = INCGFX_U32("graphics/boss_intros/move_cain_12.png", ".4bpp.smol");
static const u32 sMoveCain13[] = INCGFX_U32("graphics/boss_intros/move_cain_13.png", ".4bpp.smol");
static const u32 sMoveCain14[] = INCGFX_U32("graphics/boss_intros/move_cain_14.png", ".4bpp.smol");
static const u32 sMoveCain15[] = INCGFX_U32("graphics/boss_intros/move_cain_15.png", ".4bpp.smol");
static const u32 sMoveCain16[] = INCGFX_U32("graphics/boss_intros/move_cain_16.png", ".4bpp.smol");
static const u32 sMoveCain17[] = INCGFX_U32("graphics/boss_intros/move_cain_17.png", ".4bpp.smol");
static const u32 *const sFramesCain[] = {sMoveCain1, sMoveCain2, sMoveCain3, sMoveCain4, sMoveCain5, sMoveCain6, sMoveCain7, sMoveCain8, sMoveCain9, sMoveCain10, sMoveCain11, sMoveCain12, sMoveCain13, sMoveCain14, sMoveCain15, sMoveCain16, sMoveCain17};
static const struct BossFrame sStepsCain[] =
{
    {4, 8},
    {5, 12},
    {6, 4, SE_M_EARTHQUAKE},
    {7, 6},
    {1, 8},
    {4, 6},
    {5, 6},
    {6, 4, SE_M_EARTHQUAKE},
    {7, 8},
    {0, 10},
    {1, 10},
    {2, 10},
    {1, 10},
    {BOSS_LOOP, 9},
};
static const struct BossFrame sCardCain[] =
{
    {8, 16},
    {9, 12, SE_M_EARTHQUAKE, CARD_SHAKE},
    {10, 14, SE_M_EARTHQUAKE, CARD_SHAKE},
    {11, 6, SE_M_EXPLOSION, CARD_SHAKE},
    {12, 6},
    {13, 6, 0, CARD_SHAKE},
    {14, 7, 0, CARD_SHAKE},
    {15, 8, SE_M_EARTHQUAKE, CARD_SHAKE},
    {16, 12},
    {17, 12},
    {BOSS_LOOP, 8},
};
static const u32 sMoveHela1[] = INCGFX_U32("graphics/boss_intros/move_hela_1.png", ".4bpp.smol");
static const u32 sMoveHela2[] = INCGFX_U32("graphics/boss_intros/move_hela_2.png", ".4bpp.smol");
static const u32 sMoveHela3[] = INCGFX_U32("graphics/boss_intros/move_hela_3.png", ".4bpp.smol");
static const u32 sMoveHela4[] = INCGFX_U32("graphics/boss_intros/move_hela_4.png", ".4bpp.smol");
static const u32 sMoveHela5[] = INCGFX_U32("graphics/boss_intros/move_hela_5.png", ".4bpp.smol");
static const u32 sMoveHela6[] = INCGFX_U32("graphics/boss_intros/move_hela_6.png", ".4bpp.smol");
static const u32 sMoveHela7[] = INCGFX_U32("graphics/boss_intros/move_hela_7.png", ".4bpp.smol");
static const u32 *const sFramesHela[] = {sMoveHela1, sMoveHela2, sMoveHela3, sMoveHela4, sMoveHela5, sMoveHela6, sMoveHela7};
static const struct BossFrame sStepsHela[] =
{
    {5, 6, SE_M_NIGHTMARE},
    {6, 6},
    {7, 6},
    {6, 6},
    {7, 9},
    {5, 6},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const u32 sMoveArmageddon1[] = INCGFX_U32("graphics/boss_intros/move_armageddon_1.png", ".4bpp.smol");
static const u32 sMoveArmageddon2[] = INCGFX_U32("graphics/boss_intros/move_armageddon_2.png", ".4bpp.smol");
static const u32 sMoveArmageddon3[] = INCGFX_U32("graphics/boss_intros/move_armageddon_3.png", ".4bpp.smol");
static const u32 sMoveArmageddon4[] = INCGFX_U32("graphics/boss_intros/move_armageddon_4.png", ".4bpp.smol");
static const u32 sMoveArmageddon5[] = INCGFX_U32("graphics/boss_intros/move_armageddon_5.png", ".4bpp.smol");
static const u32 sMoveArmageddon6[] = INCGFX_U32("graphics/boss_intros/move_armageddon_6.png", ".4bpp.smol");
static const u32 sMoveArmageddon7[] = INCGFX_U32("graphics/boss_intros/move_armageddon_7.png", ".4bpp.smol");
static const u32 sMoveArmageddon8[] = INCGFX_U32("graphics/boss_intros/move_armageddon_8.png", ".4bpp.smol");
static const u32 sMoveArmageddon9[] = INCGFX_U32("graphics/boss_intros/move_armageddon_9.png", ".4bpp.smol");
static const u32 sMoveArmageddon10[] = INCGFX_U32("graphics/boss_intros/move_armageddon_10.png", ".4bpp.smol");
static const u32 sMoveArmageddon11[] = INCGFX_U32("graphics/boss_intros/move_armageddon_11.png", ".4bpp.smol");
static const u32 sMoveArmageddon12[] = INCGFX_U32("graphics/boss_intros/move_armageddon_12.png", ".4bpp.smol");
static const u32 sMoveArmageddon13[] = INCGFX_U32("graphics/boss_intros/move_armageddon_13.png", ".4bpp.smol");
static const u32 sMoveArmageddon14[] = INCGFX_U32("graphics/boss_intros/move_armageddon_14.png", ".4bpp.smol");
static const u32 sMoveArmageddon15[] = INCGFX_U32("graphics/boss_intros/move_armageddon_15.png", ".4bpp.smol");
static const u32 sMoveArmageddon16[] = INCGFX_U32("graphics/boss_intros/move_armageddon_16.png", ".4bpp.smol");
static const u32 sMoveArmageddon17[] = INCGFX_U32("graphics/boss_intros/move_armageddon_17.png", ".4bpp.smol");
static const u32 *const sFramesArmageddon[] = {sMoveArmageddon1, sMoveArmageddon2, sMoveArmageddon3, sMoveArmageddon4, sMoveArmageddon5, sMoveArmageddon6, sMoveArmageddon7, sMoveArmageddon8, sMoveArmageddon9, sMoveArmageddon10, sMoveArmageddon11, sMoveArmageddon12, sMoveArmageddon13, sMoveArmageddon14, sMoveArmageddon15, sMoveArmageddon16, sMoveArmageddon17};
static const struct BossFrame sStepsArmageddon[] =
{
    {4, 8, SE_M_SWAGGER},
    {5, 6},
    {4, 4},
    {5, 5},
    {6, 5},
    {5, 4},
    {6, 5},
    {7, 16, SE_M_EARTHQUAKE},
    {6, 5},
    {5, 5},
    {0, 10},
    {1, 10},
    {2, 10},
    {3, 10},
    {BOSS_LOOP, 10},
};
static const struct BossFrame sCardArmageddon[] =
{
    {8, 7},
    {9, 7},
    {10, 7, SE_M_ACID_ARMOR},
    {11, 9},
    {12, 9},
    {13, 9, SE_M_ACID_ARMOR},
    {14, 12},
    {15, 8},
    {16, 8},
    {17, 8, SE_M_ACID_ARMOR},
    {0, 10},
    {4, 6},
    {5, 8, SE_M_EARTHQUAKE, CARD_SHAKE},
    {0, 10},
    {1, 10},
    {BOSS_LOOP, 13},
};
static const u32 sMoveRotron1[] = INCGFX_U32("graphics/boss_intros/move_rotron_1.png", ".4bpp.smol");
static const u32 sMoveRotron2[] = INCGFX_U32("graphics/boss_intros/move_rotron_2.png", ".4bpp.smol");
static const u32 sMoveRotron3[] = INCGFX_U32("graphics/boss_intros/move_rotron_3.png", ".4bpp.smol");
static const u32 sMoveRotron4[] = INCGFX_U32("graphics/boss_intros/move_rotron_4.png", ".4bpp.smol");
static const u32 sMoveRotron5[] = INCGFX_U32("graphics/boss_intros/move_rotron_5.png", ".4bpp.smol");
static const u32 sMoveRotron6[] = INCGFX_U32("graphics/boss_intros/move_rotron_6.png", ".4bpp.smol");
static const u32 sMoveRotron7[] = INCGFX_U32("graphics/boss_intros/move_rotron_7.png", ".4bpp.smol");
static const u32 sMoveRotron8[] = INCGFX_U32("graphics/boss_intros/move_rotron_8.png", ".4bpp.smol");
static const u32 sMoveRotron9[] = INCGFX_U32("graphics/boss_intros/move_rotron_9.png", ".4bpp.smol");
static const u32 sMoveRotron10[] = INCGFX_U32("graphics/boss_intros/move_rotron_10.png", ".4bpp.smol");
static const u32 sMoveRotron11[] = INCGFX_U32("graphics/boss_intros/move_rotron_11.png", ".4bpp.smol");
static const u32 sMoveRotron12[] = INCGFX_U32("graphics/boss_intros/move_rotron_12.png", ".4bpp.smol");
static const u32 sMoveRotron13[] = INCGFX_U32("graphics/boss_intros/move_rotron_13.png", ".4bpp.smol");
static const u32 sMoveRotron14[] = INCGFX_U32("graphics/boss_intros/move_rotron_14.png", ".4bpp.smol");
static const u32 sMoveRotron15[] = INCGFX_U32("graphics/boss_intros/move_rotron_15.png", ".4bpp.smol");
static const u32 sMoveRotron16[] = INCGFX_U32("graphics/boss_intros/move_rotron_16.png", ".4bpp.smol");
static const u32 sMoveRotron17[] = INCGFX_U32("graphics/boss_intros/move_rotron_17.png", ".4bpp.smol");
static const u32 sMoveRotron18[] = INCGFX_U32("graphics/boss_intros/move_rotron_18.png", ".4bpp.smol");
static const u32 sMoveRotron19[] = INCGFX_U32("graphics/boss_intros/move_rotron_19.png", ".4bpp.smol");
static const u32 sMoveRotron20[] = INCGFX_U32("graphics/boss_intros/move_rotron_20.png", ".4bpp.smol");
static const u32 sMoveRotron21[] = INCGFX_U32("graphics/boss_intros/move_rotron_21.png", ".4bpp.smol");
static const u32 sMoveRotron22[] = INCGFX_U32("graphics/boss_intros/move_rotron_22.png", ".4bpp.smol");
static const u32 sMoveRotron23[] = INCGFX_U32("graphics/boss_intros/move_rotron_23.png", ".4bpp.smol");
static const u32 sMoveRotron24[] = INCGFX_U32("graphics/boss_intros/move_rotron_24.png", ".4bpp.smol");
static const u32 sMoveRotron25[] = INCGFX_U32("graphics/boss_intros/move_rotron_25.png", ".4bpp.smol");
static const u32 *const sFramesRotron[] = {sMoveRotron1, sMoveRotron2, sMoveRotron3, sMoveRotron4, sMoveRotron5, sMoveRotron6, sMoveRotron7, sMoveRotron8, sMoveRotron9, sMoveRotron10, sMoveRotron11, sMoveRotron12, sMoveRotron13, sMoveRotron14, sMoveRotron15, sMoveRotron16, sMoveRotron17, sMoveRotron18, sMoveRotron19, sMoveRotron20, sMoveRotron21, sMoveRotron22, sMoveRotron23, sMoveRotron24, sMoveRotron25};
static const struct BossFrame sStepsRotron[] =
{
    {9, 26, 0, BOSS_FROM_START},
    {10, 5, SE_M_LOCK_ON},
    {9, 12},
    {11, 3, SE_M_VICEGRIP},
    {9, 3},
    {11, 3},
    {12, 4, SE_M_TELEPORT},
    {13, 4},
    {14, 5, SE_M_VICEGRIP},
    {15, 5, SE_M_VICEGRIP},
    {16, 5, SE_M_VICEGRIP},
    {17, 5, SE_M_VICEGRIP},
    {18, 6, SE_M_HARDEN},
    {19, 22},
    {20, 4, SE_M_LOCK_ON},
    {19, 5},
    {20, 14},
    {21, 14, SE_M_LOCK_ON},
    {22, 12, SE_M_CHARGE},
    {23, 4, SE_M_HYPER_BEAM2},
    {24, 4},
    {25, 5},
    {23, 4},
    {24, 4},
    {25, 5},
    {24, 5},
    {25, 7},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 27},
};
static const struct BossFrame sCardRotron[] =
{
    {0, 10},
    {5, 8, SE_M_LOCK_ON},
    {6, 8},
    {7, 6, SE_M_SCREECH, CARD_GLITCH},
    {8, 6},
    {7, 6},
    {8, 6, SE_M_SCREECH, CARD_GLITCH},
    {7, 6},
    {0, 110, SE_M_HYPER_BEAM2, CARD_HACK},
    {BOSS_LOOP, 8},
};
static const u32 sMoveNathaniel1[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_1.png", ".4bpp.smol");
static const u32 sMoveNathaniel2[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_2.png", ".4bpp.smol");
static const u32 sMoveNathaniel3[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_3.png", ".4bpp.smol");
static const u32 sMoveNathaniel4[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_4.png", ".4bpp.smol");
static const u32 sMoveNathaniel5[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_5.png", ".4bpp.smol");
static const u32 sMoveNathaniel6[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_6.png", ".4bpp.smol");
static const u32 sMoveNathaniel7[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_7.png", ".4bpp.smol");
static const u32 sMoveNathaniel8[] = INCGFX_U32("graphics/boss_intros/move_nathaniel_8.png", ".4bpp.smol");
static const u32 *const sFramesNathaniel[] = {sMoveNathaniel1, sMoveNathaniel2, sMoveNathaniel3, sMoveNathaniel4, sMoveNathaniel5, sMoveNathaniel6, sMoveNathaniel7, sMoveNathaniel8};
static const struct BossFrame sStepsNathaniel[] =
{
    {3, 4},
    {4, 4},
    {5, 7},
    {4, 4},
    {3, 4},
    {0, 8},
    {6, 4, SE_M_TELEPORT},
    {7, 4},
    {0, 4},
    {7, 4},
    {8, 4},
    {0, 10},
    {0, 14},
    {1, 14},
    {2, 14},
    {1, 14},
    {BOSS_LOOP, 12},
};
static const u32 sMoveTimely1[] = INCGFX_U32("graphics/boss_intros/move_timely_1.png", ".4bpp.smol");
static const u32 sMoveTimely2[] = INCGFX_U32("graphics/boss_intros/move_timely_2.png", ".4bpp.smol");
static const u32 sMoveTimely3[] = INCGFX_U32("graphics/boss_intros/move_timely_3.png", ".4bpp.smol");
static const u32 sMoveTimely4[] = INCGFX_U32("graphics/boss_intros/move_timely_4.png", ".4bpp.smol");
static const u32 sMoveTimely5[] = INCGFX_U32("graphics/boss_intros/move_timely_5.png", ".4bpp.smol");
static const u32 sMoveTimely6[] = INCGFX_U32("graphics/boss_intros/move_timely_6.png", ".4bpp.smol");
static const u32 sMoveTimely7[] = INCGFX_U32("graphics/boss_intros/move_timely_7.png", ".4bpp.smol");
static const u32 sMoveTimely8[] = INCGFX_U32("graphics/boss_intros/move_timely_8.png", ".4bpp.smol");
static const u32 *const sFramesTimely[] = {sMoveTimely1, sMoveTimely2, sMoveTimely3, sMoveTimely4, sMoveTimely5, sMoveTimely6, sMoveTimely7, sMoveTimely8};
static const struct BossFrame sStepsTimely[] =
{
    {3, 4},
    {4, 4},
    {5, 7},
    {4, 4},
    {3, 4},
    {0, 8},
    {6, 4, SE_M_TELEPORT},
    {7, 4},
    {0, 4},
    {7, 4},
    {8, 4},
    {0, 10},
    {0, 14},
    {1, 14},
    {2, 14},
    {1, 14},
    {BOSS_LOOP, 12},
};
static const u32 sMoveThanatos1[] = INCGFX_U32("graphics/boss_intros/move_thanatos_1.png", ".4bpp.smol");
static const u32 sMoveThanatos2[] = INCGFX_U32("graphics/boss_intros/move_thanatos_2.png", ".4bpp.smol");
static const u32 sMoveThanatos3[] = INCGFX_U32("graphics/boss_intros/move_thanatos_3.png", ".4bpp.smol");
static const u32 sMoveThanatos4[] = INCGFX_U32("graphics/boss_intros/move_thanatos_4.png", ".4bpp.smol");
static const u32 sMoveThanatos5[] = INCGFX_U32("graphics/boss_intros/move_thanatos_5.png", ".4bpp.smol");
static const u32 sMoveThanatos6[] = INCGFX_U32("graphics/boss_intros/move_thanatos_6.png", ".4bpp.smol");
static const u32 sMoveThanatos7[] = INCGFX_U32("graphics/boss_intros/move_thanatos_7.png", ".4bpp.smol");
static const u32 *const sFramesThanatos[] = {sMoveThanatos1, sMoveThanatos2, sMoveThanatos3, sMoveThanatos4, sMoveThanatos5, sMoveThanatos6, sMoveThanatos7};
static const struct BossFrame sStepsThanatos[] =
{
    {4, 10},
    {5, 8, SE_M_COSMIC_POWER},
    {6, 5},
    {7, 5},
    {6, 5},
    {7, 5},
    {6, 5},
    {7, 8},
    {5, 6},
    {4, 6},
    {0, 11},
    {1, 11},
    {2, 11},
    {3, 11},
    {BOSS_LOOP, 10},
};
static const u32 sMoveSchmidtSkull1[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_1.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull2[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_2.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull3[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_3.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull4[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_4.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull5[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_5.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull6[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_6.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull7[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_7.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull8[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_8.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull9[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_9.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull10[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_10.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull11[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_11.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull12[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_12.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull13[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_13.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull14[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_14.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull15[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_15.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull16[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_16.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull17[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_17.png", ".4bpp.smol");
static const u32 sMoveSchmidtSkull18[] = INCGFX_U32("graphics/boss_intros/move_schmidt_skull_18.png", ".4bpp.smol");
static const u32 *const sFramesSchmidtSkull[] = {sMoveSchmidtSkull1, sMoveSchmidtSkull2, sMoveSchmidtSkull3, sMoveSchmidtSkull4, sMoveSchmidtSkull5, sMoveSchmidtSkull6, sMoveSchmidtSkull7, sMoveSchmidtSkull8, sMoveSchmidtSkull9, sMoveSchmidtSkull10, sMoveSchmidtSkull11, sMoveSchmidtSkull12, sMoveSchmidtSkull13, sMoveSchmidtSkull14, sMoveSchmidtSkull15, sMoveSchmidtSkull16, sMoveSchmidtSkull17, sMoveSchmidtSkull18};
static const struct BossFrame sStepsSchmidtSkull[] =
{
    {5, 7, SE_M_FLAME_WHEEL},
    {6, 7},
    {7, 7},
    {6, 7},
    {7, 8},
    {5, 7},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardSchmidtSkull[] =
{
    {8, 11},
    {9, 11},
    {10, 11},
    {11, 11},
    {8, 11},
    {9, 11},
    {12, 9, SE_M_NIGHTMARE},
    {13, 9},
    {14, 9},
    {15, 11, SE_M_FLAME_WHEEL},
    {16, 11},
    {17, 11},
    {18, 11},
    {15, 11},
    {BOSS_LOOP, 10},
};
static const u32 sMoveStrike1[] = INCGFX_U32("graphics/boss_intros/move_strike_1.png", ".4bpp.smol");
static const u32 sMoveStrike2[] = INCGFX_U32("graphics/boss_intros/move_strike_2.png", ".4bpp.smol");
static const u32 sMoveStrike3[] = INCGFX_U32("graphics/boss_intros/move_strike_3.png", ".4bpp.smol");
static const u32 sMoveStrike4[] = INCGFX_U32("graphics/boss_intros/move_strike_4.png", ".4bpp.smol");
static const u32 sMoveStrike5[] = INCGFX_U32("graphics/boss_intros/move_strike_5.png", ".4bpp.smol");
static const u32 sMoveStrike6[] = INCGFX_U32("graphics/boss_intros/move_strike_6.png", ".4bpp.smol");
static const u32 sMoveStrike7[] = INCGFX_U32("graphics/boss_intros/move_strike_7.png", ".4bpp.smol");
static const u32 sMoveStrike8[] = INCGFX_U32("graphics/boss_intros/move_strike_8.png", ".4bpp.smol");
static const u32 *const sFramesStrike[] = {sMoveStrike1, sMoveStrike2, sMoveStrike3, sMoveStrike4, sMoveStrike5, sMoveStrike6, sMoveStrike7, sMoveStrike8};
static const struct BossFrame sStepsStrike[] =
{
    {5, 5},
    {6, 12},
    {7, 4, SE_M_RAZOR_WIND2},
    {8, 5},
    {0, 6},
    {6, 6},
    {7, 4, SE_M_RAZOR_WIND2},
    {8, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 8},
};
static const u32 sMoveCorbys1[] = INCGFX_U32("graphics/boss_intros/move_corbys_1.png", ".4bpp.smol");
static const u32 sMoveCorbys2[] = INCGFX_U32("graphics/boss_intros/move_corbys_2.png", ".4bpp.smol");
static const u32 sMoveCorbys3[] = INCGFX_U32("graphics/boss_intros/move_corbys_3.png", ".4bpp.smol");
static const u32 sMoveCorbys4[] = INCGFX_U32("graphics/boss_intros/move_corbys_4.png", ".4bpp.smol");
static const u32 sMoveCorbys5[] = INCGFX_U32("graphics/boss_intros/move_corbys_5.png", ".4bpp.smol");
static const u32 sMoveCorbys6[] = INCGFX_U32("graphics/boss_intros/move_corbys_6.png", ".4bpp.smol");
static const u32 sMoveCorbys7[] = INCGFX_U32("graphics/boss_intros/move_corbys_7.png", ".4bpp.smol");
static const u32 sMoveCorbys8[] = INCGFX_U32("graphics/boss_intros/move_corbys_8.png", ".4bpp.smol");
static const u32 *const sFramesCorbys[] = {sMoveCorbys1, sMoveCorbys2, sMoveCorbys3, sMoveCorbys4, sMoveCorbys5, sMoveCorbys6, sMoveCorbys7, sMoveCorbys8};
static const struct BossFrame sStepsCorbys[] =
{
    {5, 12},
    {6, 4, SE_M_RAZOR_WIND2},
    {7, 5},
    {0, 6},
    {8, 8, SE_M_DETECT},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 5},
};
static const struct BossFrame sCardCorbys[] =
{
    {0, 12},
    {5, 10, SE_M_SWAGGER},
    {6, 8, SE_M_RAZOR_WIND2, CARD_CUT},
    {7, 8},
    {8, 8},
    {0, 10},
    {1, 10},
    {2, 10},
    {BOSS_LOOP, 5},
};
static const u32 sMoveProxy1[] = INCGFX_U32("graphics/boss_intros/move_proxy_1.png", ".4bpp.smol");
static const u32 sMoveProxy2[] = INCGFX_U32("graphics/boss_intros/move_proxy_2.png", ".4bpp.smol");
static const u32 sMoveProxy3[] = INCGFX_U32("graphics/boss_intros/move_proxy_3.png", ".4bpp.smol");
static const u32 sMoveProxy4[] = INCGFX_U32("graphics/boss_intros/move_proxy_4.png", ".4bpp.smol");
static const u32 sMoveProxy5[] = INCGFX_U32("graphics/boss_intros/move_proxy_5.png", ".4bpp.smol");
static const u32 sMoveProxy6[] = INCGFX_U32("graphics/boss_intros/move_proxy_6.png", ".4bpp.smol");
static const u32 sMoveProxy7[] = INCGFX_U32("graphics/boss_intros/move_proxy_7.png", ".4bpp.smol");
static const u32 *const sFramesProxy[] = {sMoveProxy1, sMoveProxy2, sMoveProxy3, sMoveProxy4, sMoveProxy5, sMoveProxy6, sMoveProxy7};
static const struct BossFrame sStepsProxy[] =
{
    {5, 5, SE_M_THUNDERBOLT2},
    {6, 4},
    {7, 4},
    {5, 4},
    {6, 4},
    {7, 5},
    {6, 4},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 7},
};
static const u32 sMoveOnyx1[] = INCGFX_U32("graphics/boss_intros/move_onyx_1.png", ".4bpp.smol");
static const u32 sMoveOnyx2[] = INCGFX_U32("graphics/boss_intros/move_onyx_2.png", ".4bpp.smol");
static const u32 sMoveOnyx3[] = INCGFX_U32("graphics/boss_intros/move_onyx_3.png", ".4bpp.smol");
static const u32 sMoveOnyx4[] = INCGFX_U32("graphics/boss_intros/move_onyx_4.png", ".4bpp.smol");
static const u32 sMoveOnyx5[] = INCGFX_U32("graphics/boss_intros/move_onyx_5.png", ".4bpp.smol");
static const u32 sMoveOnyx6[] = INCGFX_U32("graphics/boss_intros/move_onyx_6.png", ".4bpp.smol");
static const u32 *const sFramesOnyx[] = {sMoveOnyx1, sMoveOnyx2, sMoveOnyx3, sMoveOnyx4, sMoveOnyx5, sMoveOnyx6};
static const struct BossFrame sStepsOnyx[] =
{
    {3, 12},
    {4, 5},
    {5, 4, SE_M_EARTHQUAKE},
    {6, 6},
    {4, 5},
    {5, 4, SE_M_EARTHQUAKE},
    {6, 14},
    {0, 11},
    {1, 11},
    {2, 11},
    {1, 11},
    {BOSS_LOOP, 7},
};
static const struct BossFrame sCardOnyx[] =
{
    {0, 10},
    {3, 12, SE_M_SWAGGER},
    {4, 8},
    {5, 10, SE_M_EARTHQUAKE, CARD_SMASH},
    {6, 8},
    {5, 8},
    {6, 8},
    {5, 8},
    {6, 10},
    {BOSS_LOOP, 7},
};
static const u32 sMoveNuclea1[] = INCGFX_U32("graphics/boss_intros/move_nuclea_1.png", ".4bpp.smol");
static const u32 sMoveNuclea2[] = INCGFX_U32("graphics/boss_intros/move_nuclea_2.png", ".4bpp.smol");
static const u32 sMoveNuclea3[] = INCGFX_U32("graphics/boss_intros/move_nuclea_3.png", ".4bpp.smol");
static const u32 sMoveNuclea4[] = INCGFX_U32("graphics/boss_intros/move_nuclea_4.png", ".4bpp.smol");
static const u32 sMoveNuclea5[] = INCGFX_U32("graphics/boss_intros/move_nuclea_5.png", ".4bpp.smol");
static const u32 sMoveNuclea6[] = INCGFX_U32("graphics/boss_intros/move_nuclea_6.png", ".4bpp.smol");
static const u32 sMoveNuclea7[] = INCGFX_U32("graphics/boss_intros/move_nuclea_7.png", ".4bpp.smol");
static const u32 *const sFramesNuclea[] = {sMoveNuclea1, sMoveNuclea2, sMoveNuclea3, sMoveNuclea4, sMoveNuclea5, sMoveNuclea6, sMoveNuclea7};
static const struct BossFrame sStepsNuclea[] =
{
    {4, 4, SE_M_RAZOR_WIND2},
    {5, 4},
    {6, 5},
    {5, 4},
    {7, 6, SE_M_RAZOR_WIND2},
    {4, 4},
    {6, 6, SE_M_THUNDERBOLT2},
    {5, 4},
    {0, 10},
    {1, 10},
    {3, 10},
    {2, 10},
    {BOSS_LOOP, 8},
};
static const u32 sMoveIvory1[] = INCGFX_U32("graphics/boss_intros/move_ivory_1.png", ".4bpp.smol");
static const u32 sMoveIvory2[] = INCGFX_U32("graphics/boss_intros/move_ivory_2.png", ".4bpp.smol");
static const u32 sMoveIvory3[] = INCGFX_U32("graphics/boss_intros/move_ivory_3.png", ".4bpp.smol");
static const u32 sMoveIvory4[] = INCGFX_U32("graphics/boss_intros/move_ivory_4.png", ".4bpp.smol");
static const u32 sMoveIvory5[] = INCGFX_U32("graphics/boss_intros/move_ivory_5.png", ".4bpp.smol");
static const u32 sMoveIvory6[] = INCGFX_U32("graphics/boss_intros/move_ivory_6.png", ".4bpp.smol");
static const u32 sMoveIvory7[] = INCGFX_U32("graphics/boss_intros/move_ivory_7.png", ".4bpp.smol");
static const u32 sMoveIvory8[] = INCGFX_U32("graphics/boss_intros/move_ivory_8.png", ".4bpp.smol");
static const u32 *const sFramesIvory[] = {sMoveIvory1, sMoveIvory2, sMoveIvory3, sMoveIvory4, sMoveIvory5, sMoveIvory6, sMoveIvory7, sMoveIvory8};
static const struct BossFrame sStepsIvory[] =
{
    {5, 7, SE_M_PSYBEAM},
    {6, 12},
    {7, 3, SE_M_RAZOR_WIND2},
    {8, 8},
    {6, 7},
    {5, 7},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const struct BossFrame sCardIvory[] =
{
    {0, 10},
    {5, 10, SE_M_PSYBEAM, CARD_LIFT},
    {6, 10},
    {5, 10},
    {6, 10},
    {5, 10},
    {6, 10},
    {7, 8, SE_M_RAZOR_WIND2, CARD_FLICK},
    {8, 8},
    {7, 8},
    {6, 10},
    {5, 10},
    {BOSS_LOOP, 10},
};
static const u32 sMoveCaptain1[] = INCGFX_U32("graphics/boss_intros/move_captain_1.png", ".4bpp.smol");
static const u32 sMoveCaptain2[] = INCGFX_U32("graphics/boss_intros/move_captain_2.png", ".4bpp.smol");
static const u32 sMoveCaptain3[] = INCGFX_U32("graphics/boss_intros/move_captain_3.png", ".4bpp.smol");
static const u32 sMoveCaptain4[] = INCGFX_U32("graphics/boss_intros/move_captain_4.png", ".4bpp.smol");
static const u32 sMoveCaptain5[] = INCGFX_U32("graphics/boss_intros/move_captain_5.png", ".4bpp.smol");
static const u32 sMoveCaptain6[] = INCGFX_U32("graphics/boss_intros/move_captain_6.png", ".4bpp.smol");
static const u32 sMoveCaptain7[] = INCGFX_U32("graphics/boss_intros/move_captain_7.png", ".4bpp.smol");
static const u32 *const sFramesCaptain[] = {sMoveCaptain1, sMoveCaptain2, sMoveCaptain3, sMoveCaptain4, sMoveCaptain5, sMoveCaptain6, sMoveCaptain7};
static const struct BossFrame sStepsCaptain[] =
{
    {3, 10},
    {4, 4, SE_M_RAZOR_WIND2},
    {5, 7, SE_M_VITAL_THROW2},
    {4, 4},
    {0, 6},
    {6, 5, SE_M_DETECT},
    {7, 5},
    {0, 12},
    {1, 12},
    {0, 12},
    {2, 12},
    {BOSS_LOOP, 7},
};
static const u32 sMoveSilva1[] = INCGFX_U32("graphics/boss_intros/move_silva_1.png", ".4bpp.smol");
static const u32 sMoveSilva2[] = INCGFX_U32("graphics/boss_intros/move_silva_2.png", ".4bpp.smol");
static const u32 sMoveSilva3[] = INCGFX_U32("graphics/boss_intros/move_silva_3.png", ".4bpp.smol");
static const u32 sMoveSilva4[] = INCGFX_U32("graphics/boss_intros/move_silva_4.png", ".4bpp.smol");
static const u32 sMoveSilva5[] = INCGFX_U32("graphics/boss_intros/move_silva_5.png", ".4bpp.smol");
static const u32 sMoveSilva6[] = INCGFX_U32("graphics/boss_intros/move_silva_6.png", ".4bpp.smol");
static const u32 sMoveSilva7[] = INCGFX_U32("graphics/boss_intros/move_silva_7.png", ".4bpp.smol");
static const u32 sMoveSilva8[] = INCGFX_U32("graphics/boss_intros/move_silva_8.png", ".4bpp.smol");
static const u32 sMoveSilva9[] = INCGFX_U32("graphics/boss_intros/move_silva_9.png", ".4bpp.smol");
static const u32 sMoveSilva10[] = INCGFX_U32("graphics/boss_intros/move_silva_10.png", ".4bpp.smol");
static const u32 sMoveSilva11[] = INCGFX_U32("graphics/boss_intros/move_silva_11.png", ".4bpp.smol");
static const u32 sMoveSilva12[] = INCGFX_U32("graphics/boss_intros/move_silva_12.png", ".4bpp.smol");
static const u32 sMoveSilva13[] = INCGFX_U32("graphics/boss_intros/move_silva_13.png", ".4bpp.smol");
static const u32 sMoveSilva14[] = INCGFX_U32("graphics/boss_intros/move_silva_14.png", ".4bpp.smol");
static const u32 sMoveSilva15[] = INCGFX_U32("graphics/boss_intros/move_silva_15.png", ".4bpp.smol");
static const u32 sMoveSilva16[] = INCGFX_U32("graphics/boss_intros/move_silva_16.png", ".4bpp.smol");
static const u32 sMoveSilva17[] = INCGFX_U32("graphics/boss_intros/move_silva_17.png", ".4bpp.smol");
static const u32 sMoveSilva18[] = INCGFX_U32("graphics/boss_intros/move_silva_18.png", ".4bpp.smol");
static const u32 sMoveSilva19[] = INCGFX_U32("graphics/boss_intros/move_silva_19.png", ".4bpp.smol");
static const u32 sMoveSilva20[] = INCGFX_U32("graphics/boss_intros/move_silva_20.png", ".4bpp.smol");
static const u32 sMoveSilva21[] = INCGFX_U32("graphics/boss_intros/move_silva_21.png", ".4bpp.smol");
static const u32 sMoveSilva22[] = INCGFX_U32("graphics/boss_intros/move_silva_22.png", ".4bpp.smol");
static const u32 sMoveSilva23[] = INCGFX_U32("graphics/boss_intros/move_silva_23.png", ".4bpp.smol");
static const u32 sMoveSilva24[] = INCGFX_U32("graphics/boss_intros/move_silva_24.png", ".4bpp.smol");
static const u32 *const sFramesSilva[] = {sMoveSilva1, sMoveSilva2, sMoveSilva3, sMoveSilva4, sMoveSilva5, sMoveSilva6, sMoveSilva7, sMoveSilva8, sMoveSilva9, sMoveSilva10, sMoveSilva11, sMoveSilva12, sMoveSilva13, sMoveSilva14, sMoveSilva15, sMoveSilva16, sMoveSilva17, sMoveSilva18, sMoveSilva19, sMoveSilva20, sMoveSilva21, sMoveSilva22, sMoveSilva23, sMoveSilva24};
static const struct BossFrame sStepsSilva[] =
{
    {4, 5, SE_M_COSMIC_POWER},
    {5, 5},
    {6, 5},
    {7, 5},
    {8, 5},
    {0, 8},
    {4, 4},
    {5, 4},
    {6, 4},
    {7, 4},
    {8, 4},
    {0, 9},
    {1, 9},
    {2, 9},
    {3, 9},
    {BOSS_LOOP, 11},
};
static const struct BossFrame sCardSilva[] =
{
    {9, 12, 0, 0, -26, -34},
    {10, 6, SE_M_DETECT, 0, -26, -34},
    {11, 9, 0, 0, -26, -34},
    {10, 5, 0, 0, -24, -34},
    {12, 12, SE_M_FLY, 0, 30, -18},
    {13, 16, 0, 0, 120, -40},
    {9, 12, 0, 0, 120, 0},
    {14, 11, SE_M_FLY, 0, 30, 4},
    {15, 8, SE_M_COSMIC_POWER, CARD_SPACE, -44, 10},
    {14, 14, 0, 0, -128, 22},
    {9, 24, 0, 0, -128, 30},
    {16, 12, SE_M_FLY, 0, -90, 30},
    {17, 12, 0, 0, -50, 16},
    {18, 8, 0, 0, -42, 14},
    {19, 12, 0, 0, -44, 18},
    {21, 6, SE_M_COSMIC_POWER, 0, -44, 18},
    {22, 6, 0, 0, -44, 18},
    {23, 6, 0, 0, -44, 18},
    {19, 18, 0, 0, -44, 15},
    {24, 18, 0, 0, -44, 18},
    {BOSS_LOOP, 18},
};
static const u32 sMoveVenom1[] = INCGFX_U32("graphics/boss_intros/move_venom_1.png", ".4bpp.smol");
static const u32 sMoveVenom2[] = INCGFX_U32("graphics/boss_intros/move_venom_2.png", ".4bpp.smol");
static const u32 sMoveVenom3[] = INCGFX_U32("graphics/boss_intros/move_venom_3.png", ".4bpp.smol");
static const u32 sMoveVenom4[] = INCGFX_U32("graphics/boss_intros/move_venom_4.png", ".4bpp.smol");
static const u32 sMoveVenom5[] = INCGFX_U32("graphics/boss_intros/move_venom_5.png", ".4bpp.smol");
static const u32 sMoveVenom6[] = INCGFX_U32("graphics/boss_intros/move_venom_6.png", ".4bpp.smol");
static const u32 sMoveVenom7[] = INCGFX_U32("graphics/boss_intros/move_venom_7.png", ".4bpp.smol");
static const u32 sMoveVenom8[] = INCGFX_U32("graphics/boss_intros/move_venom_8.png", ".4bpp.smol");
static const u32 *const sFramesVenom[] = {sMoveVenom1, sMoveVenom2, sMoveVenom3, sMoveVenom4, sMoveVenom5, sMoveVenom6, sMoveVenom7, sMoveVenom8};
static const struct BossFrame sStepsVenom[] =
{
    {5, 5},
    {6, 5, SE_M_ACID_ARMOR},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {5, 5},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 7},
};
static const u32 sMoveCarnage1[] = INCGFX_U32("graphics/boss_intros/move_carnage_1.png", ".4bpp.smol");
static const u32 sMoveCarnage2[] = INCGFX_U32("graphics/boss_intros/move_carnage_2.png", ".4bpp.smol");
static const u32 sMoveCarnage3[] = INCGFX_U32("graphics/boss_intros/move_carnage_3.png", ".4bpp.smol");
static const u32 sMoveCarnage4[] = INCGFX_U32("graphics/boss_intros/move_carnage_4.png", ".4bpp.smol");
static const u32 sMoveCarnage5[] = INCGFX_U32("graphics/boss_intros/move_carnage_5.png", ".4bpp.smol");
static const u32 sMoveCarnage6[] = INCGFX_U32("graphics/boss_intros/move_carnage_6.png", ".4bpp.smol");
static const u32 sMoveCarnage7[] = INCGFX_U32("graphics/boss_intros/move_carnage_7.png", ".4bpp.smol");
static const u32 sMoveCarnage8[] = INCGFX_U32("graphics/boss_intros/move_carnage_8.png", ".4bpp.smol");
static const u32 *const sFramesCarnage[] = {sMoveCarnage1, sMoveCarnage2, sMoveCarnage3, sMoveCarnage4, sMoveCarnage5, sMoveCarnage6, sMoveCarnage7, sMoveCarnage8};
static const struct BossFrame sStepsCarnage[] =
{
    {5, 10},
    {6, 4, SE_M_RAZOR_WIND2},
    {7, 4},
    {8, 6},
    {5, 5},
    {6, 4, SE_M_RAZOR_WIND2},
    {7, 4},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 7},
};
static const u32 sMoveNorman1[] = INCGFX_U32("graphics/boss_intros/move_norman_1.png", ".4bpp.smol");
static const u32 sMoveNorman2[] = INCGFX_U32("graphics/boss_intros/move_norman_2.png", ".4bpp.smol");
static const u32 sMoveNorman3[] = INCGFX_U32("graphics/boss_intros/move_norman_3.png", ".4bpp.smol");
static const u32 sMoveNorman4[] = INCGFX_U32("graphics/boss_intros/move_norman_4.png", ".4bpp.smol");
static const u32 sMoveNorman5[] = INCGFX_U32("graphics/boss_intros/move_norman_5.png", ".4bpp.smol");
static const u32 sMoveNorman6[] = INCGFX_U32("graphics/boss_intros/move_norman_6.png", ".4bpp.smol");
static const u32 sMoveNorman7[] = INCGFX_U32("graphics/boss_intros/move_norman_7.png", ".4bpp.smol");
static const u32 sMoveNorman8[] = INCGFX_U32("graphics/boss_intros/move_norman_8.png", ".4bpp.smol");
static const u32 sMoveNorman9[] = INCGFX_U32("graphics/boss_intros/move_norman_9.png", ".4bpp.smol");
static const u32 sMoveNorman10[] = INCGFX_U32("graphics/boss_intros/move_norman_10.png", ".4bpp.smol");
static const u32 sMoveNorman11[] = INCGFX_U32("graphics/boss_intros/move_norman_11.png", ".4bpp.smol");
static const u32 sMoveNorman12[] = INCGFX_U32("graphics/boss_intros/move_norman_12.png", ".4bpp.smol");
static const u32 sMoveNorman13[] = INCGFX_U32("graphics/boss_intros/move_norman_13.png", ".4bpp.smol");
static const u32 sMoveNorman14[] = INCGFX_U32("graphics/boss_intros/move_norman_14.png", ".4bpp.smol");
static const u32 sMoveNorman15[] = INCGFX_U32("graphics/boss_intros/move_norman_15.png", ".4bpp.smol");
static const u32 *const sFramesNorman[] = {sMoveNorman1, sMoveNorman2, sMoveNorman3, sMoveNorman4, sMoveNorman5, sMoveNorman6, sMoveNorman7, sMoveNorman8, sMoveNorman9, sMoveNorman10, sMoveNorman11, sMoveNorman12, sMoveNorman13, sMoveNorman14, sMoveNorman15};
static const struct BossFrame sStepsNorman[] =
{
    {5, 6},
    {1, 5},
    {5, 6},
    {6, 5, SE_M_FLAME_WHEEL},
    {7, 5},
    {6, 5},
    {7, 5},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 7},
};
static const struct BossFrame sCardNorman[] =
{
    {8, 9},
    {9, 8},
    {8, 8},
    {10, 7, SE_M_FLAME_WHEEL},
    {8, 6},
    {10, 7},
    {11, 8},
    {12, 16, SE_M_SWAGGER},
    {13, 7, SE_M_VITAL_THROW2, CARD_PUMPKIN},
    {14, 16},
    {15, 16},
    {14, 16},
    {15, 16},
    {14, 16},
    {BOSS_LOOP, 12},
};
static const u32 sMoveMax1[] = INCGFX_U32("graphics/boss_intros/move_max_1.png", ".4bpp.smol");
static const u32 sMoveMax2[] = INCGFX_U32("graphics/boss_intros/move_max_2.png", ".4bpp.smol");
static const u32 sMoveMax3[] = INCGFX_U32("graphics/boss_intros/move_max_3.png", ".4bpp.smol");
static const u32 sMoveMax4[] = INCGFX_U32("graphics/boss_intros/move_max_4.png", ".4bpp.smol");
static const u32 sMoveMax5[] = INCGFX_U32("graphics/boss_intros/move_max_5.png", ".4bpp.smol");
static const u32 sMoveMax6[] = INCGFX_U32("graphics/boss_intros/move_max_6.png", ".4bpp.smol");
static const u32 sMoveMax7[] = INCGFX_U32("graphics/boss_intros/move_max_7.png", ".4bpp.smol");
static const u32 *const sFramesMax[] = {sMoveMax1, sMoveMax2, sMoveMax3, sMoveMax4, sMoveMax5, sMoveMax6, sMoveMax7};
static const struct BossFrame sStepsMax[] =
{
    {5, 4, SE_M_THUNDERBOLT2},
    {6, 4},
    {7, 4},
    {5, 4},
    {6, 4},
    {7, 5},
    {6, 4},
    {1, 6},
    {2, 6},
    {3, 6},
    {4, 6},
    {BOSS_LOOP, 7},
};
static const u32 sMoveNamoor1[] = INCGFX_U32("graphics/boss_intros/move_namoor_1.png", ".4bpp.smol");
static const u32 sMoveNamoor2[] = INCGFX_U32("graphics/boss_intros/move_namoor_2.png", ".4bpp.smol");
static const u32 sMoveNamoor3[] = INCGFX_U32("graphics/boss_intros/move_namoor_3.png", ".4bpp.smol");
static const u32 sMoveNamoor4[] = INCGFX_U32("graphics/boss_intros/move_namoor_4.png", ".4bpp.smol");
static const u32 sMoveNamoor5[] = INCGFX_U32("graphics/boss_intros/move_namoor_5.png", ".4bpp.smol");
static const u32 sMoveNamoor6[] = INCGFX_U32("graphics/boss_intros/move_namoor_6.png", ".4bpp.smol");
static const u32 sMoveNamoor7[] = INCGFX_U32("graphics/boss_intros/move_namoor_7.png", ".4bpp.smol");
static const u32 *const sFramesNamoor[] = {sMoveNamoor1, sMoveNamoor2, sMoveNamoor3, sMoveNamoor4, sMoveNamoor5, sMoveNamoor6, sMoveNamoor7};
static const struct BossFrame sStepsNamoor[] =
{
    {5, 5, SE_M_SURF},
    {6, 5},
    {7, 5},
    {6, 5},
    {7, 7},
    {5, 5},
    {1, 7},
    {2, 7},
    {3, 7},
    {4, 7},
    {BOSS_LOOP, 6},
};
static const u32 sMoveImmortal1[] = INCGFX_U32("graphics/boss_intros/move_immortal_1.png", ".4bpp.smol");
static const u32 sMoveImmortal2[] = INCGFX_U32("graphics/boss_intros/move_immortal_2.png", ".4bpp.smol");
static const u32 sMoveImmortal3[] = INCGFX_U32("graphics/boss_intros/move_immortal_3.png", ".4bpp.smol");
static const u32 sMoveImmortal4[] = INCGFX_U32("graphics/boss_intros/move_immortal_4.png", ".4bpp.smol");
static const u32 sMoveImmortal5[] = INCGFX_U32("graphics/boss_intros/move_immortal_5.png", ".4bpp.smol");
static const u32 sMoveImmortal6[] = INCGFX_U32("graphics/boss_intros/move_immortal_6.png", ".4bpp.smol");
static const u32 sMoveImmortal7[] = INCGFX_U32("graphics/boss_intros/move_immortal_7.png", ".4bpp.smol");
static const u32 sMoveImmortal8[] = INCGFX_U32("graphics/boss_intros/move_immortal_8.png", ".4bpp.smol");
static const u32 *const sFramesImmortal[] = {sMoveImmortal1, sMoveImmortal2, sMoveImmortal3, sMoveImmortal4, sMoveImmortal5, sMoveImmortal6, sMoveImmortal7, sMoveImmortal8};
static const struct BossFrame sStepsImmortal[] =
{
    {5, 5, SE_M_TELEPORT},
    {6, 5},
    {7, 5},
    {8, 5},
    {5, 5},
    {6, 5},
    {7, 5},
    {8, 6},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 8},
};
static const u32 sMovePharaoh1[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_1.png", ".4bpp.smol");
static const u32 sMovePharaoh2[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_2.png", ".4bpp.smol");
static const u32 sMovePharaoh3[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_3.png", ".4bpp.smol");
static const u32 sMovePharaoh4[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_4.png", ".4bpp.smol");
static const u32 sMovePharaoh5[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_5.png", ".4bpp.smol");
static const u32 sMovePharaoh6[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_6.png", ".4bpp.smol");
static const u32 sMovePharaoh7[] = INCGFX_U32("graphics/boss_intros/move_pharaoh_7.png", ".4bpp.smol");
static const u32 *const sFramesPharaoh[] = {sMovePharaoh1, sMovePharaoh2, sMovePharaoh3, sMovePharaoh4, sMovePharaoh5, sMovePharaoh6, sMovePharaoh7};
static const struct BossFrame sStepsPharaoh[] =
{
    {3, 8},
    {4, 5, SE_M_VITAL_THROW2},
    {5, 5},
    {6, 5},
    {7, 5},
    {6, 5},
    {7, 5},
    {4, 5},
    {0, 11},
    {1, 11},
    {2, 11},
    {0, 11},
    {BOSS_LOOP, 8},
};
static const u32 sMoveCenturion1[] = INCGFX_U32("graphics/boss_intros/move_centurion_1.png", ".4bpp.smol");
static const u32 sMoveCenturion2[] = INCGFX_U32("graphics/boss_intros/move_centurion_2.png", ".4bpp.smol");
static const u32 sMoveCenturion3[] = INCGFX_U32("graphics/boss_intros/move_centurion_3.png", ".4bpp.smol");
static const u32 sMoveCenturion4[] = INCGFX_U32("graphics/boss_intros/move_centurion_4.png", ".4bpp.smol");
static const u32 sMoveCenturion5[] = INCGFX_U32("graphics/boss_intros/move_centurion_5.png", ".4bpp.smol");
static const u32 sMoveCenturion6[] = INCGFX_U32("graphics/boss_intros/move_centurion_6.png", ".4bpp.smol");
static const u32 sMoveCenturion7[] = INCGFX_U32("graphics/boss_intros/move_centurion_7.png", ".4bpp.smol");
static const u32 *const sFramesCenturion[] = {sMoveCenturion1, sMoveCenturion2, sMoveCenturion3, sMoveCenturion4, sMoveCenturion5, sMoveCenturion6, sMoveCenturion7};
static const struct BossFrame sStepsCenturion[] =
{
    {0, 6},
    {5, 4, SE_M_RAZOR_WIND2},
    {6, 4},
    {7, 4},
    {5, 4},
    {6, 4},
    {7, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 7},
};
static const u32 sMoveConqueror1[] = INCGFX_U32("graphics/boss_intros/move_conqueror_1.png", ".4bpp.smol");
static const u32 sMoveConqueror2[] = INCGFX_U32("graphics/boss_intros/move_conqueror_2.png", ".4bpp.smol");
static const u32 sMoveConqueror3[] = INCGFX_U32("graphics/boss_intros/move_conqueror_3.png", ".4bpp.smol");
static const u32 sMoveConqueror4[] = INCGFX_U32("graphics/boss_intros/move_conqueror_4.png", ".4bpp.smol");
static const u32 sMoveConqueror5[] = INCGFX_U32("graphics/boss_intros/move_conqueror_5.png", ".4bpp.smol");
static const u32 sMoveConqueror6[] = INCGFX_U32("graphics/boss_intros/move_conqueror_6.png", ".4bpp.smol");
static const u32 sMoveConqueror7[] = INCGFX_U32("graphics/boss_intros/move_conqueror_7.png", ".4bpp.smol");
static const u32 sMoveConqueror8[] = INCGFX_U32("graphics/boss_intros/move_conqueror_8.png", ".4bpp.smol");
static const u32 *const sFramesConqueror[] = {sMoveConqueror1, sMoveConqueror2, sMoveConqueror3, sMoveConqueror4, sMoveConqueror5, sMoveConqueror6, sMoveConqueror7, sMoveConqueror8};
static const struct BossFrame sStepsConqueror[] =
{
    {5, 6, SE_M_COSMIC_POWER},
    {6, 5},
    {7, 5},
    {8, 5},
    {6, 5},
    {7, 5},
    {8, 6},
    {5, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 8},
};
static const u32 sMoveTheVoid1[] = INCGFX_U32("graphics/boss_intros/move_the_void_1.png", ".4bpp.smol");
static const u32 sMoveTheVoid2[] = INCGFX_U32("graphics/boss_intros/move_the_void_2.png", ".4bpp.smol");
static const u32 sMoveTheVoid3[] = INCGFX_U32("graphics/boss_intros/move_the_void_3.png", ".4bpp.smol");
static const u32 sMoveTheVoid4[] = INCGFX_U32("graphics/boss_intros/move_the_void_4.png", ".4bpp.smol");
static const u32 sMoveTheVoid5[] = INCGFX_U32("graphics/boss_intros/move_the_void_5.png", ".4bpp.smol");
static const u32 sMoveTheVoid6[] = INCGFX_U32("graphics/boss_intros/move_the_void_6.png", ".4bpp.smol");
static const u32 sMoveTheVoid7[] = INCGFX_U32("graphics/boss_intros/move_the_void_7.png", ".4bpp.smol");
static const u32 sMoveTheVoid8[] = INCGFX_U32("graphics/boss_intros/move_the_void_8.png", ".4bpp.smol");
static const u32 sMoveTheVoid9[] = INCGFX_U32("graphics/boss_intros/move_the_void_9.png", ".4bpp.smol");
static const u32 sMoveTheVoid10[] = INCGFX_U32("graphics/boss_intros/move_the_void_10.png", ".4bpp.smol");
static const u32 sMoveTheVoid11[] = INCGFX_U32("graphics/boss_intros/move_the_void_11.png", ".4bpp.smol");
static const u32 sMoveTheVoid12[] = INCGFX_U32("graphics/boss_intros/move_the_void_12.png", ".4bpp.smol");
static const u32 sMoveTheVoid13[] = INCGFX_U32("graphics/boss_intros/move_the_void_13.png", ".4bpp.smol");
static const u32 sMoveTheVoid14[] = INCGFX_U32("graphics/boss_intros/move_the_void_14.png", ".4bpp.smol");
static const u32 *const sFramesTheVoid[] = {sMoveTheVoid1, sMoveTheVoid2, sMoveTheVoid3, sMoveTheVoid4, sMoveTheVoid5, sMoveTheVoid6, sMoveTheVoid7, sMoveTheVoid8, sMoveTheVoid9, sMoveTheVoid10, sMoveTheVoid11, sMoveTheVoid12, sMoveTheVoid13, sMoveTheVoid14};
static const struct BossFrame sStepsTheVoid[] =
{
    {5, 20},
    {6, 8},
    {7, 5, SE_M_NIGHTMARE},
    {8, 6},
    {7, 5},
    {8, 14},
    {6, 6},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 7},
};
static const struct BossFrame sCardTheVoid[] =
{
    {9, 14},
    {10, 7},
    {11, 7},
    {12, 14},
    {13, 6},
    {12, 10, SE_M_FAINT_ATTACK, CARD_ERASE},
    {13, 6},
    {12, 9, SE_M_FAINT_ATTACK, CARD_ERASE},
    {13, 6},
    {12, 8, SE_M_FAINT_ATTACK, CARD_ERASE},
    {13, 6},
    {12, 8, SE_M_FAINT_ATTACK, CARD_ERASE},
    {13, 6},
    {12, 14, SE_M_NIGHTMARE, CARD_ERASE},
    {12, 18},
    {14, 6},
    {12, 12},
    {14, 6},
    {12, 14},
    {BOSS_LOOP, 18},
};
static const u32 sMoveVictor1[] = INCGFX_U32("graphics/boss_intros/move_victor_1.png", ".4bpp.smol");
static const u32 sMoveVictor2[] = INCGFX_U32("graphics/boss_intros/move_victor_2.png", ".4bpp.smol");
static const u32 sMoveVictor3[] = INCGFX_U32("graphics/boss_intros/move_victor_3.png", ".4bpp.smol");
static const u32 sMoveVictor4[] = INCGFX_U32("graphics/boss_intros/move_victor_4.png", ".4bpp.smol");
static const u32 sMoveVictor5[] = INCGFX_U32("graphics/boss_intros/move_victor_5.png", ".4bpp.smol");
static const u32 sMoveVictor6[] = INCGFX_U32("graphics/boss_intros/move_victor_6.png", ".4bpp.smol");
static const u32 sMoveVictor7[] = INCGFX_U32("graphics/boss_intros/move_victor_7.png", ".4bpp.smol");
static const u32 sMoveVictor8[] = INCGFX_U32("graphics/boss_intros/move_victor_8.png", ".4bpp.smol");
static const u32 *const sFramesVictor[] = {sMoveVictor1, sMoveVictor2, sMoveVictor3, sMoveVictor4, sMoveVictor5, sMoveVictor6, sMoveVictor7, sMoveVictor8};
static const struct BossFrame sStepsVictor[] =
{
    {5, 6, SE_M_COSMIC_POWER},
    {6, 6},
    {7, 5},
    {8, 5},
    {7, 5},
    {8, 5},
    {7, 5},
    {6, 5},
    {5, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 9},
};
static const struct BossFrame sCardVictor[] =
{
    {0, 10},
    {5, 8, SE_M_COSMIC_POWER},
    {6, 7},
    {7, 6, SE_M_MOONLIGHT, CARD_HEX},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 8},
    {7, 8},
    {8, 8},
    {7, 8},
    {8, 8},
    {7, 8},
    {BOSS_LOOP, 19},
};
static const u32 sMoveKaiser1[] = INCGFX_U32("graphics/boss_intros/move_kaiser_1.png", ".4bpp.smol");
static const u32 sMoveKaiser2[] = INCGFX_U32("graphics/boss_intros/move_kaiser_2.png", ".4bpp.smol");
static const u32 sMoveKaiser3[] = INCGFX_U32("graphics/boss_intros/move_kaiser_3.png", ".4bpp.smol");
static const u32 sMoveKaiser4[] = INCGFX_U32("graphics/boss_intros/move_kaiser_4.png", ".4bpp.smol");
static const u32 sMoveKaiser5[] = INCGFX_U32("graphics/boss_intros/move_kaiser_5.png", ".4bpp.smol");
static const u32 sMoveKaiser6[] = INCGFX_U32("graphics/boss_intros/move_kaiser_6.png", ".4bpp.smol");
static const u32 sMoveKaiser7[] = INCGFX_U32("graphics/boss_intros/move_kaiser_7.png", ".4bpp.smol");
static const u32 sMoveKaiser8[] = INCGFX_U32("graphics/boss_intros/move_kaiser_8.png", ".4bpp.smol");
static const u32 *const sFramesKaiser[] = {sMoveKaiser1, sMoveKaiser2, sMoveKaiser3, sMoveKaiser4, sMoveKaiser5, sMoveKaiser6, sMoveKaiser7, sMoveKaiser8};
static const struct BossFrame sStepsKaiser[] =
{
    {5, 6, SE_M_COSMIC_POWER},
    {6, 6},
    {7, 5},
    {8, 5},
    {7, 5},
    {8, 5},
    {7, 5},
    {6, 5},
    {5, 5},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 9},
};
static const struct BossFrame sCardKaiser[] =
{
    {0, 10},
    {5, 8, SE_M_COSMIC_POWER},
    {6, 7},
    {7, 6, SE_M_MOONLIGHT, CARD_HEX},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 6},
    {7, 6},
    {8, 8},
    {7, 8},
    {8, 8},
    {7, 8},
    {8, 8},
    {7, 8},
    {BOSS_LOOP, 19},
};
static const u32 sMoveStern1[] = INCGFX_U32("graphics/boss_intros/move_stern_1.png", ".4bpp.smol");
static const u32 sMoveStern2[] = INCGFX_U32("graphics/boss_intros/move_stern_2.png", ".4bpp.smol");
static const u32 sMoveStern3[] = INCGFX_U32("graphics/boss_intros/move_stern_3.png", ".4bpp.smol");
static const u32 sMoveStern4[] = INCGFX_U32("graphics/boss_intros/move_stern_4.png", ".4bpp.smol");
static const u32 sMoveStern5[] = INCGFX_U32("graphics/boss_intros/move_stern_5.png", ".4bpp.smol");
static const u32 sMoveStern6[] = INCGFX_U32("graphics/boss_intros/move_stern_6.png", ".4bpp.smol");
static const u32 sMoveStern7[] = INCGFX_U32("graphics/boss_intros/move_stern_7.png", ".4bpp.smol");
static const u32 *const sFramesStern[] = {sMoveStern1, sMoveStern2, sMoveStern3, sMoveStern4, sMoveStern5, sMoveStern6, sMoveStern7};
static const struct BossFrame sStepsStern[] =
{
    {4, 5, SE_M_LOCK_ON},
    {5, 6},
    {6, 5},
    {5, 6},
    {6, 5},
    {7, 6},
    {4, 5},
    {0, 11},
    {1, 11},
    {2, 11},
    {3, 11},
    {BOSS_LOOP, 7},
};
static const u32 sMoveAldrich1[] = INCGFX_U32("graphics/boss_intros/move_aldrich_1.png", ".4bpp.smol");
static const u32 sMoveAldrich2[] = INCGFX_U32("graphics/boss_intros/move_aldrich_2.png", ".4bpp.smol");
static const u32 sMoveAldrich3[] = INCGFX_U32("graphics/boss_intros/move_aldrich_3.png", ".4bpp.smol");
static const u32 sMoveAldrich4[] = INCGFX_U32("graphics/boss_intros/move_aldrich_4.png", ".4bpp.smol");
static const u32 sMoveAldrich5[] = INCGFX_U32("graphics/boss_intros/move_aldrich_5.png", ".4bpp.smol");
static const u32 sMoveAldrich6[] = INCGFX_U32("graphics/boss_intros/move_aldrich_6.png", ".4bpp.smol");
static const u32 sMoveAldrich7[] = INCGFX_U32("graphics/boss_intros/move_aldrich_7.png", ".4bpp.smol");
static const u32 sMoveAldrich8[] = INCGFX_U32("graphics/boss_intros/move_aldrich_8.png", ".4bpp.smol");
static const u32 *const sFramesAldrich[] = {sMoveAldrich1, sMoveAldrich2, sMoveAldrich3, sMoveAldrich4, sMoveAldrich5, sMoveAldrich6, sMoveAldrich7, sMoveAldrich8};
static const struct BossFrame sStepsAldrich[] =
{
    {5, 5, SE_M_FLAME_WHEEL},
    {6, 5},
    {7, 5},
    {8, 5},
    {7, 5},
    {8, 5},
    {6, 5},
    {5, 5},
    {1, 7},
    {2, 7},
    {3, 7},
    {4, 7},
    {BOSS_LOOP, 8},
};
static const u32 sMoveWilson1[] = INCGFX_U32("graphics/boss_intros/move_wilson_1.png", ".4bpp.smol");
static const u32 sMoveWilson2[] = INCGFX_U32("graphics/boss_intros/move_wilson_2.png", ".4bpp.smol");
static const u32 sMoveWilson3[] = INCGFX_U32("graphics/boss_intros/move_wilson_3.png", ".4bpp.smol");
static const u32 sMoveWilson4[] = INCGFX_U32("graphics/boss_intros/move_wilson_4.png", ".4bpp.smol");
static const u32 sMoveWilson5[] = INCGFX_U32("graphics/boss_intros/move_wilson_5.png", ".4bpp.smol");
static const u32 sMoveWilson6[] = INCGFX_U32("graphics/boss_intros/move_wilson_6.png", ".4bpp.smol");
static const u32 sMoveWilson7[] = INCGFX_U32("graphics/boss_intros/move_wilson_7.png", ".4bpp.smol");
static const u32 *const sFramesWilson[] = {sMoveWilson1, sMoveWilson2, sMoveWilson3, sMoveWilson4, sMoveWilson5, sMoveWilson6, sMoveWilson7};
static const struct BossFrame sStepsWilson[] =
{
    {3, 8},
    {4, 4},
    {5, 8, SE_M_VITAL_THROW2},
    {4, 4},
    {6, 5, SE_M_EARTHQUAKE},
    {7, 8},
    {0, 13},
    {1, 13},
    {2, 13},
    {1, 13},
    {BOSS_LOOP, 6},
};
static const u32 sMoveNumberTwo1[] = INCGFX_U32("graphics/boss_intros/move_number_two_1.png", ".4bpp.smol");
static const u32 sMoveNumberTwo2[] = INCGFX_U32("graphics/boss_intros/move_number_two_2.png", ".4bpp.smol");
static const u32 sMoveNumberTwo3[] = INCGFX_U32("graphics/boss_intros/move_number_two_3.png", ".4bpp.smol");
static const u32 sMoveNumberTwo4[] = INCGFX_U32("graphics/boss_intros/move_number_two_4.png", ".4bpp.smol");
static const u32 sMoveNumberTwo5[] = INCGFX_U32("graphics/boss_intros/move_number_two_5.png", ".4bpp.smol");
static const u32 sMoveNumberTwo6[] = INCGFX_U32("graphics/boss_intros/move_number_two_6.png", ".4bpp.smol");
static const u32 sMoveNumberTwo7[] = INCGFX_U32("graphics/boss_intros/move_number_two_7.png", ".4bpp.smol");
static const u32 *const sFramesNumberTwo[] = {sMoveNumberTwo1, sMoveNumberTwo2, sMoveNumberTwo3, sMoveNumberTwo4, sMoveNumberTwo5, sMoveNumberTwo6, sMoveNumberTwo7};
static const struct BossFrame sStepsNumberTwo[] =
{
    {5, 10},
    {6, 4, SE_M_RAZOR_WIND2},
    {7, 6},
    {5, 6},
    {6, 4, SE_M_RAZOR_WIND2},
    {7, 6},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 6},
};
static const u32 sMoveLoki1[] = INCGFX_U32("graphics/boss_intros/move_loki_1.png", ".4bpp.smol");
static const u32 sMoveLoki2[] = INCGFX_U32("graphics/boss_intros/move_loki_2.png", ".4bpp.smol");
static const u32 sMoveLoki3[] = INCGFX_U32("graphics/boss_intros/move_loki_3.png", ".4bpp.smol");
static const u32 sMoveLoki4[] = INCGFX_U32("graphics/boss_intros/move_loki_4.png", ".4bpp.smol");
static const u32 sMoveLoki5[] = INCGFX_U32("graphics/boss_intros/move_loki_5.png", ".4bpp.smol");
static const u32 sMoveLoki6[] = INCGFX_U32("graphics/boss_intros/move_loki_6.png", ".4bpp.smol");
static const u32 sMoveLoki7[] = INCGFX_U32("graphics/boss_intros/move_loki_7.png", ".4bpp.smol");
static const u32 sMoveLoki8[] = INCGFX_U32("graphics/boss_intros/move_loki_8.png", ".4bpp.smol");
static const u32 *const sFramesLoki[] = {sMoveLoki1, sMoveLoki2, sMoveLoki3, sMoveLoki4, sMoveLoki5, sMoveLoki6, sMoveLoki7, sMoveLoki8};
static const struct BossFrame sStepsLoki[] =
{
    {5, 5, SE_M_DOUBLE_TEAM},
    {6, 5},
    {7, 6},
    {6, 5},
    {5, 5},
    {0, 6},
    {8, 8, SE_M_DETECT},
    {1, 9},
    {2, 9},
    {3, 9},
    {4, 9},
    {BOSS_LOOP, 7},
};
static const u32 sMoveJamesMasked1[] = INCGFX_U32("graphics/boss_intros/move_james_masked_1.png", ".4bpp.smol");
static const u32 sMoveJamesMasked2[] = INCGFX_U32("graphics/boss_intros/move_james_masked_2.png", ".4bpp.smol");
static const u32 sMoveJamesMasked3[] = INCGFX_U32("graphics/boss_intros/move_james_masked_3.png", ".4bpp.smol");
static const u32 sMoveJamesMasked4[] = INCGFX_U32("graphics/boss_intros/move_james_masked_4.png", ".4bpp.smol");
static const u32 sMoveJamesMasked5[] = INCGFX_U32("graphics/boss_intros/move_james_masked_5.png", ".4bpp.smol");
static const u32 sMoveJamesMasked6[] = INCGFX_U32("graphics/boss_intros/move_james_masked_6.png", ".4bpp.smol");
static const u32 *const sFramesJamesMasked[] = {sMoveJamesMasked1, sMoveJamesMasked2, sMoveJamesMasked3, sMoveJamesMasked4, sMoveJamesMasked5, sMoveJamesMasked6};
static const struct BossFrame sStepsJamesMasked[] =
{
    {3, 6},
    {4, 6, SE_M_VITAL_THROW2},
    {5, 8},
    {6, 5},
    {4, 5},
    {3, 5},
    {0, 11},
    {1, 11},
    {2, 11},
    {0, 11},
    {BOSS_LOOP, 6},
};
static const u32 sMoveJamesSoldier1[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_1.png", ".4bpp.smol");
static const u32 sMoveJamesSoldier2[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_2.png", ".4bpp.smol");
static const u32 sMoveJamesSoldier3[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_3.png", ".4bpp.smol");
static const u32 sMoveJamesSoldier4[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_4.png", ".4bpp.smol");
static const u32 sMoveJamesSoldier5[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_5.png", ".4bpp.smol");
static const u32 sMoveJamesSoldier6[] = INCGFX_U32("graphics/boss_intros/move_james_soldier_6.png", ".4bpp.smol");
static const u32 *const sFramesJamesSoldier[] = {sMoveJamesSoldier1, sMoveJamesSoldier2, sMoveJamesSoldier3, sMoveJamesSoldier4, sMoveJamesSoldier5, sMoveJamesSoldier6};
static const struct BossFrame sStepsJamesSoldier[] =
{
    {3, 6},
    {4, 6, SE_M_VITAL_THROW2},
    {5, 8},
    {6, 5},
    {4, 5},
    {3, 5},
    {0, 11},
    {1, 11},
    {2, 11},
    {0, 11},
    {BOSS_LOOP, 6},
};
static const u32 sMoveJames1[] = INCGFX_U32("graphics/boss_intros/move_james_1.png", ".4bpp.smol");
static const u32 sMoveJames2[] = INCGFX_U32("graphics/boss_intros/move_james_2.png", ".4bpp.smol");
static const u32 *const sFramesJames[] = {sMoveJames1, sMoveJames2};
static const struct BossFrame sStepsJames[] =
{
    {0, 14},
    {1, 14},
    {BOSS_LOOP, 0},
};
static const u32 sMoveSentinel1[] = INCGFX_U32("graphics/boss_intros/move_sentinel_1.png", ".4bpp.smol");
static const u32 sMoveSentinel2[] = INCGFX_U32("graphics/boss_intros/move_sentinel_2.png", ".4bpp.smol");
static const u32 sMoveSentinel3[] = INCGFX_U32("graphics/boss_intros/move_sentinel_3.png", ".4bpp.smol");
static const u32 sMoveSentinel4[] = INCGFX_U32("graphics/boss_intros/move_sentinel_4.png", ".4bpp.smol");
static const u32 sMoveSentinel5[] = INCGFX_U32("graphics/boss_intros/move_sentinel_5.png", ".4bpp.smol");
static const u32 *const sFramesSentinel[] = {sMoveSentinel1, sMoveSentinel2, sMoveSentinel3, sMoveSentinel4, sMoveSentinel5};
static const struct BossFrame sStepsSentinel[] =
{
    {3, 5, SE_M_LOCK_ON},
    {4, 5},
    {5, 6},
    {3, 5},
    {4, 5},
    {5, 6},
    {0, 11},
    {1, 11},
    {2, 11},
    {0, 11},
    {BOSS_LOOP, 6},
};
static const u32 sMoveKaisersScarlet1[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_1.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet2[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_2.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet3[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_3.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet4[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_4.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet5[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_5.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet6[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_6.png", ".4bpp.smol");
static const u32 sMoveKaisersScarlet7[] = INCGFX_U32("graphics/boss_intros/move_kaisers_scarlet_7.png", ".4bpp.smol");
static const u32 *const sFramesKaisersScarlet[] = {sMoveKaisersScarlet1, sMoveKaisersScarlet2, sMoveKaisersScarlet3, sMoveKaisersScarlet4, sMoveKaisersScarlet5, sMoveKaisersScarlet6, sMoveKaisersScarlet7};
static const struct BossFrame sStepsKaisersScarlet[] =
{
    {5, 6, SE_M_MOONLIGHT},
    {6, 6},
    {7, 6},
    {6, 6},
    {7, 6},
    {5, 6},
    {1, 8},
    {2, 8},
    {3, 8},
    {4, 8},
    {BOSS_LOOP, 6},
};

static const struct BossIntro sBossIntros[] =
{
    {TRAINER_PIC_LEADER_ROXANNE, 0, RGB(9, 14, 25), COMPOUND_STRING("NO. 8 ON THE BLACKLIST"), sFramesMasters, sStepsMasters},
    {TRAINER_PIC_LEADER_BRAWLY, 0, RGB(26, 17, 5), COMPOUND_STRING("NO. 7 ON THE BLACKLIST"), sFramesErik, sStepsErik},
    {TRAINER_PIC_LEADER_WATTSON, 0, RGB(22, 16, 8), COMPOUND_STRING("NO. 6 ON THE BLACKLIST"), sFramesFlint, sStepsFlint, sCardFlint},
    {TRAINER_PIC_LEADER_FLANNERY, 0, RGB(12, 12, 17), COMPOUND_STRING("NO. 5 ON THE BLACKLIST"), sFramesEddy, sStepsEddy, sCardEddy},
    {TRAINER_PIC_LEADER_NORMAN, 0, RGB(15, 19, 7), COMPOUND_STRING("NO. 4 ON THE BLACKLIST"), sFramesOtto, sStepsOtto, sCardOtto},
    {TRAINER_PIC_LEADER_GIOVANNI_FRLG, 0, RGB(7, 16, 27), COMPOUND_STRING("NO. 3 ON THE BLACKLIST"), sFramesSchmidt, sStepsSchmidt, sCardSchmidt, sPaletteSchmidt},
    {TRAINER_PIC_LEADER_TATE_AND_LIZA, 0, RGB(24, 4, 9), COMPOUND_STRING("NO. 2 ON THE BLACKLIST"), sFramesScarlet, sStepsScarlet, sCardScarlet},
    {TRAINER_PIC_LEADER_JUAN, 0, RGB(17, 9, 19), COMPOUND_STRING("NO. 1 ON THE BLACKLIST"), sFramesMagnus, sStepsMagnus, sCardMagnus},
    {TRAINER_PIC_CAIN, 0, RGB(25, 7, 5), COMPOUND_STRING("ELITE FOUR   NOTHING STOPS HIM"), sFramesCain, sStepsCain, sCardCain},
    {TRAINER_PIC_HELA, 0, RGB(4, 17, 11), COMPOUND_STRING("ELITE FOUR   QUEEN OF THE DEAD"), sFramesHela, sStepsHela},
    {TRAINER_PIC_ARMAGEDDON, 0, RGB(8, 13, 25), COMPOUND_STRING("ELITE FOUR   THE FIRST ONE"), sFramesArmageddon, sStepsArmageddon, sCardArmageddon},
    {TRAINER_PIC_ROTRON, 0, RGB(22, 5, 6), COMPOUND_STRING("ELITE FOUR   THERE ARE NO STRINGS ON ME"), sFramesRotron, sStepsRotron, sCardRotron},
    {TRAINER_PIC_NATHANIEL, 0, RGB(13, 9, 22), COMPOUND_STRING("THE CHAMPION   THE LAST ONE LEFT"), sFramesNathaniel, sStepsNathaniel},
    {TRAINER_PIC_NATHANIEL, TRAINER_STEVEN, RGB(7, 9, 17), COMPOUND_STRING("HE KNOWS HOW THIS ENDS"), sFramesTimely, sStepsTimely},
    {TRAINER_PIC_THANATOS, 0, RGB(15, 9, 22), COMPOUND_STRING("BALANCE HAS COME FOR YOU"), sFramesThanatos, sStepsThanatos},
    {TRAINER_PIC_SCHMIDT_SKULL, 0, RGB(24, 11, 4), COMPOUND_STRING("THE SOULKEEPER"), sFramesSchmidtSkull, sStepsSchmidtSkull, sCardSchmidtSkull},
    {TRAINER_PIC_STRIKE, 0, RGB(14, 16, 8), COMPOUND_STRING("HE HATES WHAT HE FEARS"), sFramesStrike, sStepsStrike},
    {TRAINER_PIC_MAGMA_ADMIN, 0, RGB(18, 5, 7), COMPOUND_STRING("THE BLACK HAND"), sFramesCorbys, sStepsCorbys, sCardCorbys},
    {TRAINER_PIC_MAGMA_LEADER_MAXIE, 0, RGB(7, 12, 24), COMPOUND_STRING("THE BLACK HAND"), sFramesProxy, sStepsProxy},
    {TRAINER_PIC_AQUA_ADMIN_M, 0, RGB(13, 15, 9), COMPOUND_STRING("THE BLACK HAND"), sFramesOnyx, sStepsOnyx, sCardOnyx},
    {TRAINER_PIC_AQUA_ADMIN_F, 0, RGB(26, 15, 5), COMPOUND_STRING("THE BLACK HAND"), sFramesNuclea, sStepsNuclea},
    {TRAINER_PIC_IVORY, 0, RGB(13, 12, 21), COMPOUND_STRING("THE BLACK HAND"), sFramesIvory, sStepsIvory, sCardIvory},
    {TRAINER_PIC_CAPTAIN, 0, RGB(22, 6, 7), COMPOUND_STRING("HE WAS NEVER ON OUR SIDE"), sFramesCaptain, sStepsCaptain},
    {TRAINER_PIC_SILVA, 0, RGB(11, 14, 22), COMPOUND_STRING("HERALD OF THE END"), sFramesSilva, sStepsSilva, sCardSilva},
    {TRAINER_PIC_SIX_VENOM, 0, RGB(9, 9, 16), COMPOUND_STRING("EDDY IS NOT HOME"), sFramesVenom, sStepsVenom},
    {TRAINER_PIC_CARNAGE, 0, RGB(23, 3, 5), COMPOUND_STRING("NOBODY IS SAFE"), sFramesCarnage, sStepsCarnage},
    {TRAINER_PIC_SIX_NORMAN, 0, RGB(12, 20, 7), COMPOUND_STRING("THE G IS FOR GOBLIN"), sFramesNorman, sStepsNorman, sCardNorman},
    {TRAINER_PIC_SIX_MAX, 0, RGB(6, 15, 27), COMPOUND_STRING("LIGHTS OUT"), sFramesMax, sStepsMax},
    {TRAINER_PIC_NAMOOR, 0, RGB(4, 17, 16), COMPOUND_STRING("KING OF THE DEEP"), sFramesNamoor, sStepsNamoor},
    {TRAINER_PIC_IMMORTAL, 0, RGB(13, 8, 20), COMPOUND_STRING("THE ONE WHO NEVER DIED"), sFramesImmortal, sStepsImmortal},
    {TRAINER_PIC_PHARAOH, 0, RGB(26, 20, 6), COMPOUND_STRING("THE PHARAOH"), sFramesPharaoh, sStepsPharaoh},
    {TRAINER_PIC_CENTURION, 0, RGB(21, 5, 5), COMPOUND_STRING("ROME NEVER FELL"), sFramesCenturion, sStepsCenturion},
    {TRAINER_PIC_CONQUEROR, 0, RGB(13, 7, 23), COMPOUND_STRING("HE HAS ALREADY WON"), sFramesConqueror, sStepsConqueror},
    {TRAINER_PIC_THE_VOID, 0, RGB(9, 9, 13), COMPOUND_STRING(""), sFramesTheVoid, sStepsTheVoid, sCardTheVoid},
    {TRAINER_PIC_VICTOR, 0, RGB(4, 15, 8), COMPOUND_STRING("THE IRON KING"), sFramesVictor, sStepsVictor, sCardVictor},
    {TRAINER_PIC_KAISER, 0, RGB(25, 18, 6), COMPOUND_STRING("THE WORLD IS HIS NOW"), sFramesKaiser, sStepsKaiser, sCardKaiser},
    {TRAINER_PIC_STERN, 0, RGB(11, 19, 8), COMPOUND_STRING("THE LEADER"), sFramesStern, sStepsStern},
    {TRAINER_PIC_ALDRICH, 0, RGB(28, 12, 4), COMPOUND_STRING("BETTER THAN EVER"), sFramesAldrich, sStepsAldrich},
    {TRAINER_PIC_WILSON, 0, RGB(19, 19, 23), COMPOUND_STRING("I AM THE ILL INTENT"), sFramesWilson, sStepsWilson},
    {TRAINER_PIC_NUMBER_TWO, 0, RGB(18, 7, 6), COMPOUND_STRING(""), sFramesNumberTwo, sStepsNumberTwo},
    {TRAINER_PIC_LOKI, 0, RGB(5, 17, 9), COMPOUND_STRING("GOD OF MISCHIEF"), sFramesLoki, sStepsLoki},
    {TRAINER_PIC_JAMES_MASKED, 0, RGB(11, 12, 16), COMPOUND_STRING("YOU KNOW THOSE EYES"), sFramesJamesMasked, sStepsJamesMasked},
    {TRAINER_PIC_JAMES_SOLDIER, 0, RGB(15, 9, 20), COMPOUND_STRING(""), sFramesJamesSoldier, sStepsJamesSoldier},
    {TRAINER_PIC_JAMES, 0, RGB(5, 11, 21), NULL, sFramesJames, sStepsJames},
    {TRAINER_PIC_SENTINEL, 0, RGB(17, 10, 25), COMPOUND_STRING("BUILT TO HUNT"), sFramesSentinel, sStepsSentinel},
    {TRAINER_PIC_LEADER_TATE_AND_LIZA, TRAINER_KAISERS_SCARLET, RGB(18, 5, 17), COMPOUND_STRING(""), sFramesKaisersScarlet, sStepsKaisersScarlet},
};
