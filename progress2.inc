#if defined _progress2_included
    #endinput
#endif
#define _progress2_included

/*
    progress2 v3.0.0
    Original author: Flávio Toribio
    Version 2 maintainer: Southclaws
    Version 3 modernization: Giapp (vdgiapp)
*/

#if !defined _INC_open_mp && !defined _INC_a_samp
    #tryinclude <open.mp>
    #if !defined _INC_open_mp
        #include <a_samp>
    #endif
#endif

#include <PawnPlus>
#tryinclude <td-streamer-player>

#if defined _TDS_player_included || !defined _INC_open_mp
    #define P2_PlayerTextDrawColour PlayerTextDrawColor
    #define P2_PlayerTextDrawBoxColour PlayerTextDrawBoxColor
#else
    #define P2_PlayerTextDrawColour PlayerTextDrawColour
    #define P2_PlayerTextDrawBoxColour PlayerTextDrawBoxColour
#endif

#define PROGRESS2_VERSION "3.0.0"
#define P2_VERTICAL_BASELINE_RATIO (0.1)
#if !defined MAX_PLAYER_BARS
    #define MAX_PLAYER_BARS (MAX_PLAYER_TEXT_DRAWS / 4)
#endif

#define INVALID_PLAYER_BAR_VALUE (Float:0xFFFFFFFF)
#define INVALID_PLAYER_BAR_ID (PlayerBar:-1)

enum progressbar_direction
{
    BAR_DIRECTION_RIGHT,
    BAR_DIRECTION_LEFT,
    BAR_DIRECTION_HORIZONTAL_FROM_0,
    BAR_DIRECTION_UP,
    BAR_DIRECTION_DOWN,
    BAR_DIRECTION_VERTICAL_FROM_0,
    BAR_DIRECTION_HORIZONTAL_MIDDLE,
    BAR_DIRECTION_VERTICAL_MIDDLE
};

enum _:E_PROGRESS2_DATA
{
    bool:P2_VISIBLE,
    Float:P2_X,
    Float:P2_Y,
    Float:P2_WIDTH,
    Float:P2_HEIGHT,
    Float:P2_BORDER_LEFT,
    Float:P2_BORDER_TOP,
    Float:P2_BORDER_RIGHT,
    Float:P2_BORDER_BOTTOM,
    P2_BACK_COLOUR,
    P2_FILL_COLOUR,
    P2_MAIN_COLOUR,
    P2_SUB_COLOUR,
    bool:P2_OVERRIDE,
    Float:P2_MIN,
    Float:P2_MAX,
    Float:P2_VALUE,
    Float:P2_SUB_MIN,
    Float:P2_SUB_MAX,
    progressbar_direction:P2_DIRECTION,
    PlayerText:P2_BACK,
    PlayerText:P2_FILL,
    PlayerText:P2_SUB,
    PlayerText:P2_MAIN
};

enum _:E_PROGRESS2_RECT
{
    Float:P2_RECT_X,
    Float:P2_RECT_Y,
    Float:P2_RECT_W,
    Float:P2_RECT_H
};

static Pool:P2_Pools[MAX_PLAYERS];

static stock bool:P2_IsPlayerValid(playerid)
{
    return playerid >= 0 && playerid < MAX_PLAYERS;
}

static stock bool:P2_GetData(playerid, PlayerBar:barid, data[E_PROGRESS2_DATA])
{
    return P2_IsPlayerValid(playerid) && pool_valid(P2_Pools[playerid]) && pool_has(P2_Pools[playerid], _:barid) && pool_get_arr(P2_Pools[playerid], _:barid, data);
}

static stock bool:P2_SetData(playerid, PlayerBar:barid, const data[E_PROGRESS2_DATA])
{
    if (!P2_IsPlayerValid(playerid) || !pool_valid(P2_Pools[playerid]) || !pool_has(P2_Pools[playerid], _:barid))
    {
        return false;
    }
    pool_set_arr(P2_Pools[playerid], _:barid, data);
    return true;
}

static stock Float:P2_Clamp(Float:value, Float:minValue, Float:maxValue)
{
    if (value < minValue) return minValue;
    if (value > maxValue) return maxValue;
    return value;
}

static stock P2_Normalise(&Float:a, &Float:b)
{
    if (a > b)
    {
        new Float:temporary = a;
        a = b;
        b = temporary;
    }
}

static stock P2_DestroyTextDraws(playerid, data[E_PROGRESS2_DATA])
{
    if (data[P2_BACK] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, data[P2_BACK]);
    if (data[P2_FILL] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, data[P2_FILL]);
    if (data[P2_SUB] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, data[P2_SUB]);
    if (data[P2_MAIN] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, data[P2_MAIN]);
    data[P2_BACK] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_FILL] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_SUB] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_MAIN] = PlayerText:INVALID_TEXT_DRAW;
    return 1;
}

static stock PlayerText:P2_CreateBox(playerid, const rect[E_PROGRESS2_RECT], colour)
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, rect[P2_RECT_X], rect[P2_RECT_Y], "_");
    if (textdraw == PlayerText:INVALID_TEXT_DRAW) return textdraw;
    PlayerTextDrawTextSize(playerid, textdraw, rect[P2_RECT_X] + rect[P2_RECT_W], 0.0);
    PlayerTextDrawLetterSize(playerid, textdraw, 1.0, rect[P2_RECT_H] * 0.1);
    P2_PlayerTextDrawColour(playerid, textdraw, 0x00000000);
    new bool:hasArea = rect[P2_RECT_W] > 0.001 && rect[P2_RECT_H] > 0.001;
    PlayerTextDrawUseBox(playerid, textdraw, hasArea);
    P2_PlayerTextDrawBoxColour(playerid, textdraw, hasArea ? colour : 0x00000000);
    return textdraw;
}

#if defined _INC_open_mp || defined _TDS_player_included
static stock P2_UpdateBox(playerid, PlayerText:textdraw, const rect[E_PROGRESS2_RECT], colour)
{
    new bool:hasArea = rect[P2_RECT_W] > 0.001 && rect[P2_RECT_H] > 0.001;
    PlayerTextDrawSetPos(playerid, textdraw, rect[P2_RECT_X], rect[P2_RECT_Y]);
    PlayerTextDrawTextSize(playerid, textdraw, rect[P2_RECT_X] + rect[P2_RECT_W], 0.0);
    PlayerTextDrawLetterSize(playerid, textdraw, 1.0, rect[P2_RECT_H] * 0.1);
    P2_PlayerTextDrawColour(playerid, textdraw, 0x00000000);
    PlayerTextDrawUseBox(playerid, textdraw, hasArea);
    P2_PlayerTextDrawBoxColour(playerid, textdraw, hasArea ? colour : 0x00000000);
    return 1;
}
#endif

static stock bool:P2_ComputeRange(const data[E_PROGRESS2_DATA], Float:fromValue, Float:toValue, rect[E_PROGRESS2_RECT])
{
    new Float:range = data[P2_MAX] - data[P2_MIN];
    if (range <= 0.0) return false;
    fromValue = P2_Clamp(fromValue, data[P2_MIN], data[P2_MAX]);
    toValue = P2_Clamp(toValue, data[P2_MIN], data[P2_MAX]);
    new Float:fromRatio = (fromValue - data[P2_MIN]) / range;
    new Float:toRatio = (toValue - data[P2_MIN]) / range;
    P2_Normalise(fromRatio, toRatio);
    new Float:innerX = data[P2_X] + data[P2_BORDER_LEFT];
    new Float:innerY = data[P2_Y] + data[P2_BORDER_TOP];
    new Float:innerW = data[P2_WIDTH] - data[P2_BORDER_LEFT] - data[P2_BORDER_RIGHT];
    new Float:innerH = data[P2_HEIGHT] - data[P2_BORDER_TOP] - data[P2_BORDER_BOTTOM];
    switch (data[P2_DIRECTION])
    {
        case BAR_DIRECTION_RIGHT, BAR_DIRECTION_HORIZONTAL_FROM_0, BAR_DIRECTION_HORIZONTAL_MIDDLE:
        {
            rect[P2_RECT_X] = innerX + innerW * fromRatio;
            rect[P2_RECT_Y] = innerY;
            rect[P2_RECT_W] = innerW * (toRatio - fromRatio);
            rect[P2_RECT_H] = innerH;
        }
        case BAR_DIRECTION_LEFT:
        {
            rect[P2_RECT_X] = innerX + innerW * (1.0 - toRatio);
            rect[P2_RECT_Y] = innerY;
            rect[P2_RECT_W] = innerW * (toRatio - fromRatio);
            rect[P2_RECT_H] = innerH;
        }
        case BAR_DIRECTION_DOWN:
        {
            rect[P2_RECT_X] = innerX;
            rect[P2_RECT_Y] = innerY + innerH * fromRatio;
            rect[P2_RECT_W] = innerW;
            rect[P2_RECT_H] = innerH * (toRatio - fromRatio);
        }
        case BAR_DIRECTION_UP, BAR_DIRECTION_VERTICAL_FROM_0:
        {
            new Float:heightRatio = toRatio - fromRatio;
            rect[P2_RECT_X] = innerX;
            rect[P2_RECT_Y] = innerY + innerH * (1.0 - toRatio) - innerH * P2_VERTICAL_BASELINE_RATIO * (1.0 - heightRatio);
            rect[P2_RECT_W] = innerW;
            rect[P2_RECT_H] = innerH * heightRatio;
        }
        case BAR_DIRECTION_VERTICAL_MIDDLE:
        {
            rect[P2_RECT_X] = innerX;
            rect[P2_RECT_Y] = innerY + innerH * (1.0 - toRatio);
            rect[P2_RECT_W] = innerW;
            rect[P2_RECT_H] = innerH * (toRatio - fromRatio);
        }
        default: return false;
    }
    return true;
}

static stock bool:P2_Render(playerid, PlayerBar:barid)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return false;
    new bool:wasVisible = data[P2_VISIBLE];
    new backRect[E_PROGRESS2_RECT], fillRect[E_PROGRESS2_RECT], mainRect[E_PROGRESS2_RECT], subRect[E_PROGRESS2_RECT];
    backRect[P2_RECT_X] = data[P2_X];
    backRect[P2_RECT_Y] = data[P2_Y];
    backRect[P2_RECT_W] = data[P2_WIDTH];
    backRect[P2_RECT_H] = data[P2_HEIGHT];
    fillRect[P2_RECT_X] = data[P2_X] + data[P2_BORDER_LEFT];
    fillRect[P2_RECT_Y] = data[P2_Y] + data[P2_BORDER_TOP];
    fillRect[P2_RECT_W] = data[P2_WIDTH] - data[P2_BORDER_LEFT] - data[P2_BORDER_RIGHT];
    fillRect[P2_RECT_H] = data[P2_HEIGHT] - data[P2_BORDER_TOP] - data[P2_BORDER_BOTTOM];
    new Float:origin = data[P2_MIN];
    if (data[P2_DIRECTION] == BAR_DIRECTION_HORIZONTAL_FROM_0 || data[P2_DIRECTION] == BAR_DIRECTION_VERTICAL_FROM_0)
    {
        origin = P2_Clamp(0.0, data[P2_MIN], data[P2_MAX]);
    }
    else if (data[P2_DIRECTION] == BAR_DIRECTION_HORIZONTAL_MIDDLE || data[P2_DIRECTION] == BAR_DIRECTION_VERTICAL_MIDDLE)
    {
        new Float:middle = (data[P2_MIN] + data[P2_MAX]) * 0.5;
        new Float:distance = floatabs(data[P2_VALUE] - data[P2_MIN]) * 0.5;
        if (!P2_ComputeRange(data, middle - distance, middle + distance, mainRect)) return false;
    }
    if (data[P2_DIRECTION] != BAR_DIRECTION_HORIZONTAL_MIDDLE && data[P2_DIRECTION] != BAR_DIRECTION_VERTICAL_MIDDLE)
    {
        if (!P2_ComputeRange(data, origin, data[P2_VALUE], mainRect)) return false;
    }
    if (!P2_ComputeRange(data, data[P2_SUB_MIN], data[P2_SUB_MAX], subRect)) return false;
    if (data[P2_BACK] == PlayerText:INVALID_TEXT_DRAW)
    {
        data[P2_BACK] = P2_CreateBox(playerid, backRect, data[P2_BACK_COLOUR]);
        data[P2_FILL] = P2_CreateBox(playerid, fillRect, data[P2_FILL_COLOUR]);
        if (data[P2_OVERRIDE])
        {
            data[P2_MAIN] = P2_CreateBox(playerid, mainRect, data[P2_MAIN_COLOUR]);
            data[P2_SUB] = P2_CreateBox(playerid, subRect, data[P2_SUB_COLOUR]);
        }
        else
        {
            data[P2_SUB] = P2_CreateBox(playerid, subRect, data[P2_SUB_COLOUR]);
            data[P2_MAIN] = P2_CreateBox(playerid, mainRect, data[P2_MAIN_COLOUR]);
        }
        if (data[P2_BACK] == PlayerText:INVALID_TEXT_DRAW || data[P2_FILL] == PlayerText:INVALID_TEXT_DRAW || data[P2_SUB] == PlayerText:INVALID_TEXT_DRAW || data[P2_MAIN] == PlayerText:INVALID_TEXT_DRAW)
        {
            P2_DestroyTextDraws(playerid, data);
            P2_SetData(playerid, barid, data);
            return false;
        }
        P2_SetData(playerid, barid, data);
        if (wasVisible) ShowPlayerProgressBar(playerid, barid);
        return true;
    }
#if defined _INC_open_mp || defined _TDS_player_included
    P2_UpdateBox(playerid, data[P2_BACK], backRect, data[P2_BACK_COLOUR]);
    P2_UpdateBox(playerid, data[P2_FILL], fillRect, data[P2_FILL_COLOUR]);
    P2_UpdateBox(playerid, data[P2_SUB], subRect, data[P2_SUB_COLOUR]);
    P2_UpdateBox(playerid, data[P2_MAIN], mainRect, data[P2_MAIN_COLOUR]);
    if (wasVisible)
    {
        PlayerTextDrawShow(playerid, data[P2_BACK]);
        PlayerTextDrawShow(playerid, data[P2_FILL]);
        if (data[P2_OVERRIDE])
        {
            PlayerTextDrawShow(playerid, data[P2_MAIN]);
            PlayerTextDrawShow(playerid, data[P2_SUB]);
        }
        else
        {
            PlayerTextDrawShow(playerid, data[P2_SUB]);
            PlayerTextDrawShow(playerid, data[P2_MAIN]);
        }
    }
    return true;
#else
    if (wasVisible)
    {
        PlayerTextDrawHide(playerid, data[P2_BACK]);
        PlayerTextDrawHide(playerid, data[P2_FILL]);
        PlayerTextDrawHide(playerid, data[P2_SUB]);
        PlayerTextDrawHide(playerid, data[P2_MAIN]);
    }
    P2_DestroyTextDraws(playerid, data);
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
#endif
}

stock PlayerBar:CreatePlayerProgressBar(playerid, Float:x, Float:y, Float:width = 55.5, Float:height = 3.2, colour = 0xFF1C1CFF, Float:max = 100.0, progressbar_direction:direction = BAR_DIRECTION_RIGHT)
{
    if (!P2_IsPlayerValid(playerid) || !IsPlayerConnected(playerid) || width <= 2.4 || height <= 2.2 || max <= 0.0 || (direction < BAR_DIRECTION_RIGHT || direction > BAR_DIRECTION_VERTICAL_MIDDLE)) return INVALID_PLAYER_BAR_ID;
    if (!pool_valid(P2_Pools[playerid])) P2_Pools[playerid] = pool_new();
    if (!pool_valid(P2_Pools[playerid])) return INVALID_PLAYER_BAR_ID;
    new data[E_PROGRESS2_DATA];
    data[P2_VISIBLE] = false;
    data[P2_X] = x;
    data[P2_Y] = y;
    data[P2_WIDTH] = width;
    data[P2_HEIGHT] = height;
    data[P2_BORDER_LEFT] = 1.2;
    data[P2_BORDER_TOP] = 1.0;
    data[P2_BORDER_RIGHT] = 1.2;
    data[P2_BORDER_BOTTOM] = 1.2;
    data[P2_BACK_COLOUR] = 0x000000FF | (colour & 0x000000FF);
    data[P2_FILL_COLOUR] = (colour & 0xFFFFFF00) | ((colour & 0x000000FF) / 2);
    data[P2_MAIN_COLOUR] = colour;
    data[P2_SUB_COLOUR] = 0x00000000;
    data[P2_OVERRIDE] = false;
    data[P2_MIN] = 0.0;
    data[P2_MAX] = max;
    data[P2_VALUE] = 0.0;
    data[P2_SUB_MIN] = 0.0;
    data[P2_SUB_MAX] = 0.0;
    data[P2_DIRECTION] = direction;
    data[P2_BACK] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_FILL] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_SUB] = PlayerText:INVALID_TEXT_DRAW;
    data[P2_MAIN] = PlayerText:INVALID_TEXT_DRAW;
    new PlayerBar:barid = PlayerBar:pool_add_arr(P2_Pools[playerid], data);
    if (barid == INVALID_PLAYER_BAR_ID || !pool_has(P2_Pools[playerid], _:barid)) return INVALID_PLAYER_BAR_ID;
    if (!P2_Render(playerid, barid))
    {
        pool_remove(P2_Pools[playerid], _:barid);
        return INVALID_PLAYER_BAR_ID;
    }
    return barid;
}

stock bool:IsValidPlayerProgressBar(playerid, PlayerBar:barid)
{
    return P2_IsPlayerValid(playerid) && pool_valid(P2_Pools[playerid]) && pool_has(P2_Pools[playerid], _:barid);
}

stock bool:IsPlayerProgressBarVisible(playerid, PlayerBar:barid)
{
    new data[E_PROGRESS2_DATA];
    return P2_GetData(playerid, barid, data) && data[P2_VISIBLE];
}

stock ShowPlayerProgressBar(playerid, PlayerBar:barid)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[P2_VISIBLE] = true;
    PlayerTextDrawShow(playerid, data[P2_BACK]);
    PlayerTextDrawShow(playerid, data[P2_FILL]);
    if (data[P2_OVERRIDE])
    {
        PlayerTextDrawShow(playerid, data[P2_MAIN]);
        PlayerTextDrawShow(playerid, data[P2_SUB]);
    }
    else
    {
        PlayerTextDrawShow(playerid, data[P2_SUB]);
        PlayerTextDrawShow(playerid, data[P2_MAIN]);
    }
    return P2_SetData(playerid, barid, data);
}

stock HidePlayerProgressBar(playerid, PlayerBar:barid)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[P2_VISIBLE] = false;
    PlayerTextDrawHide(playerid, data[P2_BACK]);
    PlayerTextDrawHide(playerid, data[P2_FILL]);
    PlayerTextDrawHide(playerid, data[P2_SUB]);
    PlayerTextDrawHide(playerid, data[P2_MAIN]);
    return P2_SetData(playerid, barid, data);
}

stock DestroyPlayerProgressBar(playerid, PlayerBar:barid)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    if (data[P2_VISIBLE]) HidePlayerProgressBar(playerid, barid);
    P2_DestroyTextDraws(playerid, data);
    pool_remove(P2_Pools[playerid], _:barid);
    return 1;
}

stock DestroyAllPlayerProgressBars(playerid)
{
    if (!P2_IsPlayerValid(playerid)) return 0;
    if (!pool_valid(P2_Pools[playerid])) return 1;
    new data[E_PROGRESS2_DATA];
    for (new Iter:iterator = pool_iter(P2_Pools[playerid]); iter_inside(iterator); iter_move_next(iterator))
    {
        if (!iter_sizeof(iterator)) continue;
        iter_get_arr(iterator, data);
        if (data[P2_VISIBLE])
        {
            PlayerTextDrawHide(playerid, data[P2_BACK]);
            PlayerTextDrawHide(playerid, data[P2_FILL]);
            PlayerTextDrawHide(playerid, data[P2_SUB]);
            PlayerTextDrawHide(playerid, data[P2_MAIN]);
        }
        P2_DestroyTextDraws(playerid, data);
    }
    pool_delete(P2_Pools[playerid]);
    P2_Pools[playerid] = INVALID_POOL;
    return 1;
}

stock GetPlayerProgressBarPos(playerid, PlayerBar:barid, &Float:x, &Float:y)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    x = data[P2_X]; y = data[P2_Y];
    return 1;
}

stock SetPlayerProgressBarPos(playerid, PlayerBar:barid, Float:x, Float:y)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[P2_X] = x; data[P2_Y] = y;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock Float:GetPlayerProgressBarWidth(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_WIDTH] : INVALID_PLAYER_BAR_VALUE; }
stock Float:GetPlayerProgressBarHeight(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_HEIGHT] : INVALID_PLAYER_BAR_VALUE; }
stock GetPlayerProgressBarColour(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_MAIN_COLOUR] : 0; }
stock GetPlayerProgressBarBackColour(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_BACK_COLOUR] : 0; }
stock GetPlayerProgressBarFillColour(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_FILL_COLOUR] : 0; }
stock GetPlayerProgressBarMainColour(playerid, PlayerBar:barid) { return GetPlayerProgressBarColour(playerid, barid); }
stock GetPlayerProgressBarSubColour(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_SUB_COLOUR] : 0; }
stock Float:GetPlayerProgressBarMinValue(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_MIN] : INVALID_PLAYER_BAR_VALUE; }
stock Float:GetPlayerProgressBarMaxValue(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_MAX] : INVALID_PLAYER_BAR_VALUE; }
stock Float:GetPlayerProgressBarValue(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_VALUE] : INVALID_PLAYER_BAR_VALUE; }
stock Float:GetPlayerProgressBarSubMinValue(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_SUB_MIN] : INVALID_PLAYER_BAR_VALUE; }
stock Float:GetPlayerProgressBarSubMaxValue(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_SUB_MAX] : INVALID_PLAYER_BAR_VALUE; }
stock progressbar_direction:GetPlayerProgressBarDirection(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) ? data[P2_DIRECTION] : BAR_DIRECTION_RIGHT; }
stock bool:GetPlayerProgressBarOverride(playerid, PlayerBar:barid) { new data[E_PROGRESS2_DATA]; return P2_GetData(playerid, barid, data) && data[P2_OVERRIDE]; }

static stock P2_SetFloat(playerid, PlayerBar:barid, field, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[field] = _:value;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

static stock P2_SetColour(playerid, PlayerBar:barid, field, colour)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[field] = colour;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarWidth(playerid, PlayerBar:barid, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || value <= data[P2_BORDER_LEFT] + data[P2_BORDER_RIGHT]) return 0;
    return P2_SetFloat(playerid, barid, P2_WIDTH, value);
}

stock SetPlayerProgressBarHeight(playerid, PlayerBar:barid, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || value <= data[P2_BORDER_TOP] + data[P2_BORDER_BOTTOM]) return 0;
    return P2_SetFloat(playerid, barid, P2_HEIGHT, value);
}
stock SetPlayerProgressBarBackColour(playerid, PlayerBar:barid, colour) { return P2_SetColour(playerid, barid, P2_BACK_COLOUR, colour); }
stock SetPlayerProgressBarFillColour(playerid, PlayerBar:barid, colour) { return P2_SetColour(playerid, barid, P2_FILL_COLOUR, colour); }
stock SetPlayerProgressBarMainColour(playerid, PlayerBar:barid, colour) { return P2_SetColour(playerid, barid, P2_MAIN_COLOUR, colour); }
stock SetPlayerProgressBarSubColour(playerid, PlayerBar:barid, colour) { return P2_SetColour(playerid, barid, P2_SUB_COLOUR, colour); }

stock SetPlayerProgressBarColour(playerid, PlayerBar:barid, colour)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[P2_BACK_COLOUR] = 0x000000FF | (colour & 0x000000FF);
    data[P2_FILL_COLOUR] = (colour & 0xFFFFFF00) | ((colour & 0x000000FF) / 2);
    data[P2_MAIN_COLOUR] = colour;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarValue(playerid, PlayerBar:barid, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    data[P2_VALUE] = P2_Clamp(value, data[P2_MIN], data[P2_MAX]);
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarMinValue(playerid, PlayerBar:barid, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || value >= data[P2_MAX]) return 0;
    data[P2_MIN] = value;
    data[P2_VALUE] = P2_Clamp(data[P2_VALUE], data[P2_MIN], data[P2_MAX]);
    data[P2_SUB_MIN] = P2_Clamp(data[P2_SUB_MIN], data[P2_MIN], data[P2_MAX]);
    data[P2_SUB_MAX] = P2_Clamp(data[P2_SUB_MAX], data[P2_MIN], data[P2_MAX]);
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarMaxValue(playerid, PlayerBar:barid, Float:value)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || value <= data[P2_MIN]) return 0;
    data[P2_MAX] = value;
    data[P2_VALUE] = P2_Clamp(data[P2_VALUE], data[P2_MIN], data[P2_MAX]);
    data[P2_SUB_MIN] = P2_Clamp(data[P2_SUB_MIN], data[P2_MIN], data[P2_MAX]);
    data[P2_SUB_MAX] = P2_Clamp(data[P2_SUB_MAX], data[P2_MIN], data[P2_MAX]);
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarSubRange(playerid, PlayerBar:barid, Float:minValue, Float:maxValue)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    P2_Normalise(minValue, maxValue);
    data[P2_SUB_MIN] = P2_Clamp(minValue, data[P2_MIN], data[P2_MAX]);
    data[P2_SUB_MAX] = P2_Clamp(maxValue, data[P2_MIN], data[P2_MAX]);
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarSubMinValue(playerid, PlayerBar:barid, Float:value) { return SetPlayerProgressBarSubRange(playerid, barid, value, GetPlayerProgressBarSubMaxValue(playerid, barid)); }
stock SetPlayerProgressBarSubMaxValue(playerid, PlayerBar:barid, Float:value) { return SetPlayerProgressBarSubRange(playerid, barid, GetPlayerProgressBarSubMinValue(playerid, barid), value); }

stock GetPlayerProgressBarBorderSize(playerid, PlayerBar:barid, &Float:left, &Float:top, &Float:right, &Float:bottom)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    left = data[P2_BORDER_LEFT];
    top = data[P2_BORDER_TOP];
    right = data[P2_BORDER_RIGHT];
    bottom = data[P2_BORDER_BOTTOM];
    return 1;
}

stock SetPlayerProgressBarBorderSize(playerid, PlayerBar:barid, Float:left, Float:top, Float:right, Float:bottom)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || left < 0.0 || top < 0.0 || right < 0.0 || bottom < 0.0 || left + right >= data[P2_WIDTH] || top + bottom >= data[P2_HEIGHT]) return 0;
    data[P2_BORDER_LEFT] = left;
    data[P2_BORDER_TOP] = top;
    data[P2_BORDER_RIGHT] = right;
    data[P2_BORDER_BOTTOM] = bottom;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock GetPlayerProgressBarPadding(playerid, PlayerBar:barid, &Float:x, &Float:y)
{
    new Float:right, Float:bottom;
    return GetPlayerProgressBarBorderSize(playerid, barid, x, y, right, bottom);
}

stock SetPlayerProgressBarPadding(playerid, PlayerBar:barid, Float:x, Float:y)
{
    return SetPlayerProgressBarBorderSize(playerid, barid, x, y, x, y);
}

stock SetPlayerProgressBarDirection(playerid, PlayerBar:barid, progressbar_direction:direction)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data) || (direction < BAR_DIRECTION_RIGHT || direction > BAR_DIRECTION_VERTICAL_MIDDLE)) return 0;
    data[P2_DIRECTION] = direction;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

stock SetPlayerProgressBarOverride(playerid, PlayerBar:barid, bool:override)
{
    new data[E_PROGRESS2_DATA];
    if (!P2_GetData(playerid, barid, data)) return 0;
    if (data[P2_OVERRIDE] == override) return 1;
    new bool:wasVisible = data[P2_VISIBLE];
    if (wasVisible)
    {
        PlayerTextDrawHide(playerid, data[P2_BACK]);
        PlayerTextDrawHide(playerid, data[P2_FILL]);
        PlayerTextDrawHide(playerid, data[P2_SUB]);
        PlayerTextDrawHide(playerid, data[P2_MAIN]);
    }
    P2_DestroyTextDraws(playerid, data);
    data[P2_OVERRIDE] = override;
    P2_SetData(playerid, barid, data);
    return P2_Render(playerid, barid);
}

forward P2_OnPlayerDisconnect(playerid, reason);
public P2_OnPlayerDisconnect(playerid, reason)
{
    if (P2_IsPlayerValid(playerid) && pool_valid(P2_Pools[playerid])) DestroyAllPlayerProgressBars(playerid);
    return false;
}

forward public _pp@on_init@0P2();
public _pp@on_init@0P2()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++) P2_Pools[playerid] = INVALID_POOL;
    pawn_register_callback("OnPlayerDisconnect", "P2_OnPlayerDisconnect", handler_add_first);
}

forward public _pp@on_exit@0P2();
public _pp@on_exit@0P2()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (pool_valid(P2_Pools[playerid])) DestroyAllPlayerProgressBars(playerid);
    }
}
