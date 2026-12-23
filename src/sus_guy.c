#include "global.h"
#include "event_data.h"
#include "item.h"
#include "malloc.h"
#include "money.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/items.h"

// Registones: the man behind the store. He buys powders and other strange things, one deal a visit
#define MAX_SUS_ITEMS  5

static const struct
{
    u16 item;
    u16 price;
} sSusItems[] =
{
    {ITEM_ENERGY_POWDER,  2000},
    {ITEM_HEAL_POWDER,    2000},
    {ITEM_SILVER_POWDER,  6000},
    {ITEM_BRIGHT_POWDER,  9000},
    {ITEM_STARDUST,       5000},
    {ITEM_STAR_PIECE,    13000},
    {ITEM_TINY_MUSHROOM,  2000},
    {ITEM_BIG_MUSHROOM,   8000},
    {ITEM_BALM_MUSHROOM, 18000},
    {ITEM_ENERGY_ROOT,    3500},
    {ITEM_REVIVAL_HERB,   7000},
    {ITEM_MENTAL_HERB,    5000},
    {ITEM_POWER_HERB,     5000},
    {ITEM_WHITE_HERB,     5000},
    {ITEM_SHOAL_SALT,     3000},
    {ITEM_BLACK_SLUDGE,   6000},
    {ITEM_LUMINOUS_MOSS,  5000},
    {ITEM_LAX_INCENSE,    7000},
    {ITEM_ODD_INCENSE,    7000},
};

// Everything he'd take, for the menu that the script opens after this. Returns how many kinds
u16 PushSusItems(void)
{
    u32 i, count = 0;

    for (i = 0; i < ARRAY_COUNT(sSusItems); i++)
    {
        u32 quantity = CountTotalItemQuantityInBag(sSusItems[i].item);

        if (quantity != 0)
        {
            struct ListMenuItem item;
            u8 *name = Alloc(40);
            u8 *end = CopyItemName(sSusItems[i].item, name);

            *end++ = CHAR_SPACE;
            *end++ = CHAR_x;
            ConvertIntToDecimalStringN(end, min(quantity, MAX_SUS_ITEMS), STR_CONV_MODE_LEFT_ALIGN, 1);
            item.name = name;
            item.id = i;
            MultichoiceDynamic_PushElement(item);
            count++;
        }
    }
    return count;
}

static u32 GetSusQuantity(void)
{
    return min(CountTotalItemQuantityInBag(sSusItems[gSpecialVar_0x8004].item), MAX_SUS_ITEMS);
}

// VAR_0x8004 = the line of the menu. Items in STR_VAR_1, money in STR_VAR_2
void BufferSusOffer(void)
{
    u32 quantity = GetSusQuantity();

    CopyItemNameHandlePlural(sSusItems[gSpecialVar_0x8004].item, gStringVar1, quantity);
    ConvertIntToDecimalStringN(gStringVar2, quantity * sSusItems[gSpecialVar_0x8004].price, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar3, quantity, STR_CONV_MODE_LEFT_ALIGN, 1);
}

void SellSusItems(void)
{
    u32 quantity = GetSusQuantity();

    RemoveBagItem(sSusItems[gSpecialVar_0x8004].item, quantity);
    AddMoney(&gSaveBlock1Ptr->money, quantity * sSusItems[gSpecialVar_0x8004].price);
}
