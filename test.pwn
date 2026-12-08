#include <a_samp>
#include <progress2>

new PlayerBar:TestBars[MAX_PLAYERS][8];
new TestMode[MAX_PLAYERS];
new BackgroundMode[MAX_PLAYERS];
new Float:VerticalValue;
new Float:VerticalStep = 0.02;

main() {}

forward AnimateVerticalBars();
public AnimateVerticalBars()
{
    VerticalValue += VerticalStep;
    if (VerticalValue >= 1.0)
    {
        VerticalValue = 1.0;
        VerticalStep = -0.02;
    }
    else if (VerticalValue <= 0.0)
    {
        VerticalValue = 0.0;
        VerticalStep = 0.02;
    }

    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid)) continue;
        SetPlayerProgressBarValue(playerid, TestBars[playerid][3], VerticalValue);
        SetPlayerProgressBarValue(playerid, TestBars[playerid][5], VerticalValue);
        SetPlayerProgressBarValue(playerid, TestBars[playerid][7], VerticalValue);
    }
    return 1;
}

public OnGameModeInit()
{
    SetTimer("AnimateVerticalBars", 20, true);
    return 1;
}

ShowProgress2Test(playerid)
{
    DestroyAllPlayerProgressBars(playerid);

    TestBars[playerid][0] = CreatePlayerProgressBar(playerid, 80.0, 100.0, 220.0, 18.0, 0x35A7FFFF, 100.0, BAR_DIRECTION_RIGHT);
    TestBars[playerid][1] = CreatePlayerProgressBar(playerid, 340.0, 100.0, 220.0, 18.0, 0xFF5544FF, 100.0, BAR_DIRECTION_LEFT);
    TestBars[playerid][2] = CreatePlayerProgressBar(playerid, 80.0, 150.0, 220.0, 18.0, 0x55DD88FF, 100.0, BAR_DIRECTION_HORIZONTAL_FROM_0);
    TestBars[playerid][3] = CreatePlayerProgressBar(playerid, 170.0, 210.0, 24.0, 150.0, 0xFFAA33FF, 1.0, BAR_DIRECTION_UP);
    TestBars[playerid][4] = CreatePlayerProgressBar(playerid, 300.0, 210.0, 24.0, 150.0, 0xAA66FFFF, 100.0, BAR_DIRECTION_DOWN);
    TestBars[playerid][5] = CreatePlayerProgressBar(playerid, 430.0, 210.0, 24.0, 150.0, 0x44DDDDFF, 1.0, BAR_DIRECTION_VERTICAL_FROM_0);
    TestBars[playerid][6] = CreatePlayerProgressBar(playerid, 80.0, 400.0, 220.0, 18.0, 0xFF66AAFF, 100.0, BAR_DIRECTION_HORIZONTAL_MIDDLE);
    TestBars[playerid][7] = CreatePlayerProgressBar(playerid, 550.0, 210.0, 24.0, 150.0, 0x99FF55FF, 1.0, BAR_DIRECTION_VERTICAL_MIDDLE);

    for (new index; index < 8; index++)
    {
        new bool:unitRange = index == 3 || index == 5 || index == 7;
        SetPlayerProgressBarValue(playerid, TestBars[playerid][index], unitRange ? 0.0 : 70.0);
        SetPlayerProgressBarSubRange(playerid, TestBars[playerid][index], unitRange ? 0.25 : 40.0, unitRange ? 0.75 : 90.0);
        SetPlayerProgressBarSubColour(playerid, TestBars[playerid][index], 0xFFFF00FF);
        ShowPlayerProgressBar(playerid, TestBars[playerid][index]);
    }

    TestMode[playerid] = 0;
    BackgroundMode[playerid] = 0;
    SendClientMessage(playerid, -1, "/p2value, /p2signed, /p2override, /p2colour, /p2resize, /p2hide, /p2show, /p2destroy, /p2reset");
    return 1;
}

public OnPlayerConnect(playerid)
{
    ShowProgress2Test(playerid);
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/p2value", true))
    {
        TestMode[playerid] = (TestMode[playerid] + 25) % 125;
        for (new index; index < 8; index++) SetPlayerProgressBarValue(playerid, TestBars[playerid][index], float(TestMode[playerid]));
        return 1;
    }
    if (!strcmp(cmdtext, "/p2signed", true))
    {
        SetPlayerProgressBarMinValue(playerid, TestBars[playerid][2], -100.0);
        SetPlayerProgressBarValue(playerid, TestBars[playerid][2], -60.0);
        SetPlayerProgressBarSubRange(playerid, TestBars[playerid][2], 20.0, 70.0);
        SetPlayerProgressBarMinValue(playerid, TestBars[playerid][5], -100.0);
        SetPlayerProgressBarValue(playerid, TestBars[playerid][5], -60.0);
        SetPlayerProgressBarSubRange(playerid, TestBars[playerid][5], 20.0, 70.0);
        return 1;
    }
    if (!strcmp(cmdtext, "/p2override", true))
    {
        new bool:override = !GetPlayerProgressBarOverride(playerid, TestBars[playerid][0]);
        for (new index; index < 8; index++) SetPlayerProgressBarOverride(playerid, TestBars[playerid][index], override);
        SendClientMessage(playerid, -1, override ? "Override ON: yellow sub bar is above main." : "Override OFF: main bar is above yellow sub bar.");
        return 1;
    }
    if (!strcmp(cmdtext, "/p2colour", true))
    {
        static const BackgroundColours[] = {0x222222FF, 0x004400FF, 0x440000FF, 0x000044FF};
        BackgroundMode[playerid] = (BackgroundMode[playerid] + 1) % sizeof BackgroundColours;
        for (new index; index < 8; index++) SetPlayerProgressBarFillColour(playerid, TestBars[playerid][index], BackgroundColours[BackgroundMode[playerid]]);
        return 1;
    }
    if (!strcmp(cmdtext, "/p2resize", true))
    {
        SetPlayerProgressBarWidth(playerid, TestBars[playerid][0], 350.0);
        SetPlayerProgressBarHeight(playerid, TestBars[playerid][1], 30.0);
        SetPlayerProgressBarBorderSize(playerid, TestBars[playerid][0], 3.0, 2.0, 3.0, 2.0);
        SetPlayerProgressBarPos(playerid, TestBars[playerid][1], 210.0, 400.0);
        return 1;
    }
    if (!strcmp(cmdtext, "/p2hide", true))
    {
        for (new index; index < 8; index++) HidePlayerProgressBar(playerid, TestBars[playerid][index]);
        return 1;
    }
    if (!strcmp(cmdtext, "/p2show", true))
    {
        for (new index; index < 8; index++) ShowPlayerProgressBar(playerid, TestBars[playerid][index]);
        return 1;
    }
    if (!strcmp(cmdtext, "/p2destroy", true)) return DestroyAllPlayerProgressBars(playerid);
    if (!strcmp(cmdtext, "/p2reset", true)) return ShowProgress2Test(playerid);
    return 0;
}

public OnPlayerDisconnect(playerid, reason)
{
    return 1;
}
