# progress2

[![GitHub release](https://img.shields.io/github/v/release/vdgiapp/progress2)](https://github.com/vdgiapp/progress2/releases)

> Dynamic box-textdraw progress bars for SA-MP and open.mp.

![Horizontal bars](bars-horizontal.gif)
![Vertical bars](bars-vertical.gif)
![All bars](bars-all.gif)

Originally created by Flávio Toribio, maintained by Southclaws for version 2+, and modernized by Giapp (`vdgiapp`) for version 3.0. Version 3.0 adds dynamic PawnPlus storage, eight directions, sub-ranges, independent color layers and four-side borders while preserving the classic progress2 public API and box interface.

## Installation

```bash
sampctl package install vdgiapp/progress2
```

```pawn
#include <progress2>
```

## Requirements

- [PawnPlus](https://github.com/IS4Code/PawnPlus), including its runtime plugin.
- SA-MP or open.mp. The include auto-detects `<open.mp>` and falls back to `<a_samp>`.
- Optional: [samp-td-streamer](https://github.com/kristoisberg/samp-td-streamer). It is detected automatically with `#tryinclude` and removes the native player-textdraw allocation limit.

Without the optional streamer, every bar uses four native player textdraws and remains subject to the server/client textdraw limit.

## Quick start

```pawn
new PlayerBar:HealthBar[MAX_PLAYERS];

public OnPlayerConnect(playerid)
{
    HealthBar[playerid] = CreatePlayerProgressBar(
        playerid,
        240.0, 400.0,
        160.0, 14.0,
        0x35A7FFFF,
        100.0,
        BAR_DIRECTION_RIGHT
    );

    SetPlayerProgressBarValue(playerid, HealthBar[playerid], 75.0);
    ShowPlayerProgressBar(playerid, HealthBar[playerid]);
    return 1;
}
```

## Directions

```pawn
BAR_DIRECTION_RIGHT
BAR_DIRECTION_LEFT
BAR_DIRECTION_HORIZONTAL_FROM_0
BAR_DIRECTION_UP
BAR_DIRECTION_DOWN
BAR_DIRECTION_VERTICAL_FROM_0
BAR_DIRECTION_HORIZONTAL_MIDDLE
BAR_DIRECTION_VERTICAL_MIDDLE
```

`FROM_0` starts at mathematical zero when the configured range crosses zero. `FROM_MIDDLE` expands symmetrically from the geometric center: minimum is empty and maximum fills the whole bar.

## Main API

```pawn
PlayerBar:CreatePlayerProgressBar(playerid, Float:x, Float:y, Float:width = 55.5, Float:height = 3.2, colour = 0xFF1C1CFF, Float:max = 100.0, progressbar_direction:direction = BAR_DIRECTION_RIGHT);
DestroyPlayerProgressBar(playerid, PlayerBar:barid);
DestroyAllPlayerProgressBars(playerid);
bool:IsValidPlayerProgressBar(playerid, PlayerBar:barid);
bool:IsPlayerProgressBarVisible(playerid, PlayerBar:barid);
ShowPlayerProgressBar(playerid, PlayerBar:barid);
HidePlayerProgressBar(playerid, PlayerBar:barid);
```

## Geometry

```pawn
GetPlayerProgressBarPos(playerid, PlayerBar:barid, &Float:x, &Float:y);
SetPlayerProgressBarPos(playerid, PlayerBar:barid, Float:x, Float:y);
Float:GetPlayerProgressBarWidth(playerid, PlayerBar:barid);
SetPlayerProgressBarWidth(playerid, PlayerBar:barid, Float:width);
Float:GetPlayerProgressBarHeight(playerid, PlayerBar:barid);
SetPlayerProgressBarHeight(playerid, PlayerBar:barid, Float:height);
GetPlayerProgressBarBorderSize(playerid, PlayerBar:barid, &Float:left, &Float:top, &Float:right, &Float:bottom);
SetPlayerProgressBarBorderSize(playerid, PlayerBar:barid, Float:left, Float:top, Float:right, Float:bottom);
```

Compatibility padding API applies the same horizontal and vertical values to opposite sides:

```pawn
GetPlayerProgressBarPadding(playerid, PlayerBar:barid, &Float:x, &Float:y);
SetPlayerProgressBarPadding(playerid, PlayerBar:barid, Float:x, Float:y);
```

## Values and direction

```pawn
Float:GetPlayerProgressBarMinValue(playerid, PlayerBar:barid);
Float:GetPlayerProgressBarMaxValue(playerid, PlayerBar:barid);
Float:GetPlayerProgressBarValue(playerid, PlayerBar:barid);
SetPlayerProgressBarMinValue(playerid, PlayerBar:barid, Float:value);
SetPlayerProgressBarMaxValue(playerid, PlayerBar:barid, Float:value);
SetPlayerProgressBarValue(playerid, PlayerBar:barid, Float:value);
progressbar_direction:GetPlayerProgressBarDirection(playerid, PlayerBar:barid);
SetPlayerProgressBarDirection(playerid, PlayerBar:barid, progressbar_direction:direction);
```

## Sub-range and layer override

```pawn
Float:GetPlayerProgressBarSubMinValue(playerid, PlayerBar:barid);
Float:GetPlayerProgressBarSubMaxValue(playerid, PlayerBar:barid);
SetPlayerProgressBarSubMinValue(playerid, PlayerBar:barid, Float:value);
SetPlayerProgressBarSubMaxValue(playerid, PlayerBar:barid, Float:value);
SetPlayerProgressBarSubRange(playerid, PlayerBar:barid, Float:minValue, Float:maxValue);
bool:GetPlayerProgressBarOverride(playerid, PlayerBar:barid);
SetPlayerProgressBarOverride(playerid, PlayerBar:barid, bool:override);
```

Override recreates the two value layers so the sub-range is drawn over the main value.

## Colours

```pawn
GetPlayerProgressBarColour(playerid, PlayerBar:barid);
SetPlayerProgressBarColour(playerid, PlayerBar:barid, colour);
GetPlayerProgressBarBackColour(playerid, PlayerBar:barid);
SetPlayerProgressBarBackColour(playerid, PlayerBar:barid, colour);
GetPlayerProgressBarFillColour(playerid, PlayerBar:barid);
SetPlayerProgressBarFillColour(playerid, PlayerBar:barid, colour);
GetPlayerProgressBarMainColour(playerid, PlayerBar:barid);
SetPlayerProgressBarMainColour(playerid, PlayerBar:barid, colour);
GetPlayerProgressBarSubColour(playerid, PlayerBar:barid);
SetPlayerProgressBarSubColour(playerid, PlayerBar:barid, colour);
```

## Colour layers

Each bar contains four independent box layers:

1. `BackColour`: outer border.
2. `FillColour`: empty/background portion inside the border.
3. `MainColour`: current progress foreground.
4. `SubColour`: optional secondary range.

`SetPlayerProgressBarColour` retains the old theme behavior and derives border/background colors from the supplied main color. Use the individual setters when only one layer should change.

## Testing

`test.pwn` demonstrates all eight directions and runtime operations. Run it and use:

- `/p2value`: cycle progress values.
- `/p2signed`: test signed ranges crossing zero.
- `/p2override`: move the yellow sub range above/below the main progress.
- `/p2colour`: cycle the inner background color without changing main/sub colors.
- `/p2resize`: change size, position and asymmetric border sizes.
- `/p2hide`, `/p2show`, `/p2destroy`, `/p2reset`.

## Compatibility and migration

The original public API, `PlayerBar` tag, invalid constants and `MAX_PLAYER_BARS` symbol remain available. Storage is dynamic; `MAX_PLAYER_BARS` is retained only for source compatibility and is not used as an internal allocation limit.

Version 3.0 requires PawnPlus and no longer requires YSI. The optional textdraw streamer is detected automatically when installed. Bars are destroyed automatically on player disconnect and script unload through PawnPlus callbacks.

`SetPlayerProgressBarBorderSize` is a new four-side API. Existing code can continue using `SetPlayerProgressBarPadding(x, y)`, which applies equal left/right and top/bottom values.
