# Weather and time

Every player on a server sees the same hour, the same weather and the same moon. The server keeps that clock and sends its schedules ahead; the client turns them into a sky, a light and a fog for the [stage](../../reference/glossary.md#stage) the player stands in. This page explains how: the small objects that hold the clock, the weather manager that reads them every frame, the files each stage gives it, and where the server's part ends and the client's begins. It assumes [Stages, travel and the area master](world.md) and the [network layers](../architecture/network/index.md).

How the sun, the sky lights and the sun's shadow are drawn and fade with the hour is explained in [Lighting and shadows](../architecture/rendering/lighting-and-shadows.md#the-time-of-day), and the fogs in [Post-processing and filters](../architecture/rendering/post-processing.md#the-fogs).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The weather's units (`sWeatherManager`, `cWeather*`, the weather and sky resources, the sky units, `cGameTime` and the clock GUI) hold 454 methods with code in 44 classes: 317 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 137 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). `sWeatherManager` has 125, 64 rendered; its drivers `updateWeatherTime`, `updateSkyParam`, `updateWeatherScript`, `updateLightParam` and `loadWeatherInfoTbl` are stubs, and so are the [packet](../../reference/glossary.md#packet) handlers. Where this page tells what one does, it cites [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF (corroboration only) and says so.

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| The time of day | | `S2C_TIME_UPDATE_NOTICE` (`CDataGameTime`: hour, minute, second, moon), the base of the clock (`CDataGameTimeBaseInfo`: `m_unGameTimeOneDayMin`, the real and game time it starts from) |
| The weather now, and its schedule | | `S2C_WEATHER_UPDATE_NOTICE` (`m_unWeatherID`), `S2C_WEATHER_LOOP_SCHEDULE_NTC` (`CDataWeatherLoop`: weather, seconds; `CDataWeatherSchedule`: weather, begin, end), `S2C_WEATHER_FORECAST_GET_RES` |
| The moon | | `S2C_MOON_LOOP_SCHEDULE_NTC` (`m_unMoonAgeLoopSec`, `CDataMoonSchedule`: age, begin, end) |
| What the weathers are | `weather/scr/sky/weathertbl.wta` ([rWeatherInfoTbl](../../reference/resource-classes/stage-and-map/rWeatherInfoTbl.md)) | |
| How a weather looks on a stage | per stage `scr/sky/`: `.wsi`, `.wtl`, `.wtf`, `.sky`, `.stc`; per stage `effect/wep/`: `.wep`, `.wte` | |
| What changes with the hour | the stage's light and lantern schedulers (`effect/sdl/`), the event schedulers' `_day` and `_night` | |

So the server owns the clock, the weather and the moon, and sends them; the client owns what each weather looks like on each stage, and blends from one to the next.

## The construction

Three layers share the work. The game object keeps the clock itself, the weather manager reads it and blends the stage's weathers, and the stage's sky units draw the result. This section describes each in turn, from the clock up.

The clock starts in **`sGame`**, the game object. It keeps the time, the weather and the moon in three small objects of the same shape: each holds a value and a pending request, and takes the request at its next update (`updateGameTime`, `updateGameWeather`, both rendered and proven equivalent to the ELF's code). The time is a `cGameTime`, the milliseconds of the day (`mMSec`), which a caller changes with `reqGameTime(msec)` or stops with `setGameTimePause`. The weather is a `cGameWeather` (`mWeatherID`, changed with `reqWeatherID(id)`), and the moon a `cGameMoonAge` (`mGameMoonAge`, changed with `reqMoonAge(age)`). Anything that wants the hour asks `sGame::getGameTime()`, which answers `mGameTime`'s milliseconds (IDA at 0x785930).

The values in `sGame` are only the present. The server's plan for the future arrives once and is kept on the game server's connection, in **`cSeedGameSvConnection::mpGameTimeWeatherMoonInfo : cGameTimeWeatherMoonInfo*`**. It holds the clock's base (`mBaseInfo : CDataGameTimeBaseInfo`), the weather's loop and schedule (`mWeatherLoops`, `mWeatherSchedules`), and the moon's loop length and schedule (`mMoonAgeLoopSec`, `mMoonSchedules`). IDA's decompilation of `OnPacket_S2C_GAME_TIME_GET_BASEINFO_RES` shows the handler copying the packet's members there.

The weather manager, **`sWeatherManager : cSystem`** (`sWeatherManager.h`), turns those values into a sky. It is the largest of the three layers, because it keeps everything a blend between two weathers needs:

- the weather table and the stage's weather files (`mpWeatherInfoTbl : res_ptr<rWeatherInfoTbl>`, `mpWeatherParamInfoTbl`, `mpWeatherStageInfo`, `mpWeatherParamEfcInfo`, `mpWeatherEffectParam`);
- the time it shows, which may follow the game's clock or run on its own (`mWeatherTime`, `mReqWeatherTime`, `mbSyncGameTime`, `mTimeScale`, `mbPause`);
- the weather now and the one before, with the blend between them (`mWeatherID`, `mWeatherIDOld`, `mReqWeatherID`, `mWeatherBlend`, `mpWeatherInfoNow`, `mpWeatherParamNow`, `mpWeatherParamOld`);
- the moon (`mWeatherMoonAge`, `mReqWeatherMoonAge`) and the blend between day and night (`mDayNightBlendRate`, with the phases `WEATHER_PHASE_DAY` and `NIGHT`);
- the units that draw the sky (`mpWeatherSky : uSkyExt*`, `mSkyClouds`, `mpSkyInfiniteLightMain`, `mpSkyStableShadow`, `mpSkySchdl : uScheduler*`);
- four weather scripts, for the effects and the sound of the weather now and the one before (`mWeatherScript[4]`);
- the indoor zones, where the sky dims (`mZoneIndoorListenerScr`, `Efc`, `Snd`);
- three overrides, each a `cCustomWeatherParam` (`mBlendWeather`, `mEventWeather`, `mQuestWeather`).

An override is how an event or a [quest](../../reference/glossary.md#quest) takes the sky from the server for a while. A **`cCustomWeatherParam`** carries a bit set saying what it overrides (`mCustomFlag`, one bit per `CUSTOM_WEATHER_FLAG`: the weather id, the time, shadows, light, fog, grass, the sun) and the values that replace the manager's (`mCustomWeatherID`, `mCustomWeatherTime`, `mCustomFogStart`, ...). An event sets its own override with `beginEventWeather` and clears it with `endEventWeather`, both rendered; a quest uses `beginQuestWeather`, `questWeather()` and `endQuestWeather`, also rendered.

Last comes the stage. **`aStage`** loads the stage's weather files (`loadResStageWeather`, `createStageWeatherScheduler(rScheduler*)`) and steps it (`moveWeather`). It also keeps the two schedulers that light the stage by the hour, the light and the lantern scheduler (`mpLightSchdl`, `mpLanternSchdl`), and the clock shown on screen (`mpGUIClock`).

## How the time and the weather advance

This section follows the clock from the server's first message to the sky the player sees: the schedules arrive at login, the server pushes changes as they happen, and every frame the weather manager turns the current time and weather into the stage's light.

```mermaid
--8<-- "diagrams/feature-weather-time.mmd"
```

1. **The server's clock.** The client asks for the base (`cNetGameServer::getGameTimeBaseInfo`, rendered, sends `C2S_GAME_TIME_GET_BASEINFO_REQ`; `aStage` declares `initGetGameTimeBaseInfo` and `moveGetGameTimeBaseInfo` for the wait, *[inferred](../../reference/glossary.md#inferred) from the names*); the answer's base, weather loop and schedule and moon schedule are kept in `cGameTimeWeatherMoonInfo`. `CDataGameTimeBaseInfo` gives the length of a game day in real minutes (`m_unGameTimeOneDayMin`), the calendar's lengths (`m_unGameTimeYearMonth`, `MonthDay`, `DayHour`, `WeekDay`, `MoonAge`) and a real time and a game time that match (`m_llOriginalRealTimeSec`, `m_llOriginalGameTimeSec`) *(the meanings inferred from the names; the code that reads the schedules is not read here)*.
2. **The pushes.** `S2C_TIME_UPDATE_NOTICE` sets the clock: its handler requests `3,600,000 × hour + 60,000 × minute + 1,000 × second` milliseconds and the moon age (`sGame::reqGameTime`, `reqMoonAge`); `S2C_WEATHER_UPDATE_NOTICE` requests its weather id (`sGame::reqWeatherID`) (IDA's decompilation of both handlers; the reconstruction's are stubs).
3. **Each frame.** `sWeatherManager::move` (rendered) runs `updateCustomWeather`, `updateWeatherTime`, the sun's direction, `updateSkyParam`, `updateWeatherScript`, `updateLightParam` and `updateWeatherParamBlend`, then sets the effects' time filter by the day and night blend (`sEffectExt::mTimeFilter` 1 below a blend of 0.5, else 2), then the indoor zones and the options.
4. **The time it shows.** `updateWeatherTime` (IDA at 0x86dbf0) takes a requested time, then either copies the game's clock (`mbSyncGameTime`: `mWeatherTime = sGame::getGameTime()`) or runs its own, adding `mDeltaTime / mFps × 16,000 × mTimeScale` milliseconds a frame and wrapping at 86,400,000; an event or a quest weather with a custom time replaces it. The time is the milliseconds of a 24-hour day: `getWeatherTimeHour` (rendered) is `(mWeatherTime / 1000 mod 86,400) / 3,600`. Run on its own, the clock makes 16 game seconds of each real second, a day in 90 minutes *(inferred: reading `mDeltaTime / mFps` as seconds)*; synced, it is the server's.
5. **The weather.** A requested id reaches `reqWeatherIDFix(id)` (rendered: id 1 when the stage has no weather table), and `setWeatherID(weatherID, blend)` (rendered) starts the blend from the old weather's parameters to the new one's; `isEnableWeatherIDOnStage(weatherID)` asks whether the stage describes it.

## The resources

Each stage brings its own sky and weathers; a few tables are shared by every stage. The table gives every class the weather reads, with its path and the code that reads it.

| Class | Files | Path | Who reads it |
| --- | --- | --- | --- |
| [rWeatherInfoTbl](../../reference/resource-classes/stage-and-map/rWeatherInfoTbl.md) | 1 | `weather/scr/sky/weathertbl.wta` | `sWeatherManager::loadWeatherInfoTbl`, `mpWeatherInfoTbl` |
| [rWeatherStageInfo](../../reference/resource-classes/stage-and-map/rWeatherStageInfo.md) | 299 in 293 stages | `stage/st<4>/st<4>/scr/sky/w_st_def.wsi` (62, with a sky), `w_st_no_sky.wsi` (235), `w_st_ce_def.wsi` (2, the character editor) | `setWeatherStageInfo`; it names the stage's sky, stars and model scheduler |
| [rWeatherParamInfoTbl](../../reference/resource-classes/stage-and-map/rWeatherParamInfoTbl.md) | 64 in 58 stages | `.../scr/sky/w_param_def.wtl`, `w_param_def_m.wtl`, `..._fin.wtl`, ... | `setWeatherParamInfoTbl`: per weather id its clouds, fog, light and sky parameters |
| [rWeatherFogInfo](../../reference/resource-classes/stage-and-map/rWeatherFogInfo.md) | 182 | `.../scr/sky/fog_def_{f,c,r}.wtf`, `fog_def_m_{f,c,r}.wtf`, ... | named by a `.wtl` entry's `FogParam` |
| [rSky](../../reference/resource-classes/stage-and-map/rSky.md), [rStarCatalog](../../reference/resource-classes/stage-and-map/rStarCatalog.md) | 64 each | `.../scr/sky/st_all_sky_F.sky`, `ddstar.stc` (60 stages, 3 editor rooms, the title) | named by the `.wsi`; `createSkyUnit`, `loadResStageWeatherSkyStar` |
| [rWeatherEffectParam](../../reference/resource-classes/effect/rWeatherEffectParam.md) | 412 | `stage/st<4>/st<4>/effect/wep/w_pd<3>_f.wep`, `w_rm<3>_<2>_f.wep`, `w_cm_{f,r}.wep`, ... | `setWeatherEffectParam`, `calcEffectColorParam` |
| [rWeatherParamEfcInfo](../../reference/resource-classes/effect/rWeatherParamEfcInfo.md) | 65 | `.../effect/wep/w_sky_def.wte`, `w_sky_rm<3>.wte`, `w_sky_pd<3>.wte`, `w_st<4>.wte` | `setWeatherParamEfcInfo` |
| [rScheduler](../../reference/resource-classes/event-and-camera/rScheduler.md) | 1,916 of 2,476 under `stage/` | `.../effect/sdl/la/s_la_cm.sdl` (290), `.../effect/sdl/li/s_li_cm.sdl` (289), `.../scr/pd/pd<3>/sdl/pd<3>_{f,l,m}<2>.sdl` (about 280 each), `rm<3>_{f,l,m}<2>.sdl`, `.../scr/sky/st_model_sdl.sdl` (62) | `aStage`'s schedulers (`mpLanternSchdl`, `mpLightSchdl`, `mpEffSchdl`), `sWeatherManager::createLightScheduler`, `mpSkySchdl` |
| [rZone](../../reference/resource-classes/stage-and-map/rZone.md) | of 3,141, the `_light<2>.zon` (180) and the indoor zones | `stage/pd<3>/.../pd<3>_light<2>.zon`, ... | `addLightZoneRes`, `addZoneIndoorRes` |

`.sky`, `.stc`, `.wta`, `.wep` and `.wte` have no JSON from [ddon-extractor](../../reference/glossary.md#ddon-extractor); their counts are the raw client's loose files.

**rScheduler belongs here, by its stage half.** By its name rScheduler could be the events'. Of its 2,476 files, 538 sit under `event/` (each event's `st<4>ev<3>_day.sdl`, `_night.sdl`, `_light<1>.sdl`) and stay with the events; the 1,916 under `stage/` are each stage's own: one light (`li`) and one lantern (`la`) scheduler per stage, the parts' and rooms' `f`, `l` and `m` schedulers, and the sky's model scheduler. `aStage` keeps them as `mpLightSchdl`, `mpLanternSchdl` and `mpEffSchdl`, and `sWeatherManager` creates the light scheduler (`createLightScheduler(rScheduler*)`) and drives the sky's (`mpSkySchdl`; `updateOptionSubSkySchdlUnitOff` turns its units off). A scheduler is a timeline, and the stage's are keyed to the time of day *(inferred: the members' names, `la` and `li` against `mpLanternSchdl` and `mpLightSchdl`, and the events' `_day` and `_night` pairs)*. So the stage's schedulers are the world's: they light the stage by the clock this page describes. That the timeline's frame is the weather time is not read in a body.

**Data classes.** The classes these files hold are under [Stage and map](../../reference/data-classes/stage-and-map/index.md) ([`nZone::cLayoutElement`](../../reference/data-classes/stage-and-map/nZone.cLayoutElement.md), [`cZoneLayout`](../../reference/data-classes/stage-and-map/cZoneLayout.md), [`cWeatherParam`](../../reference/data-classes/stage-and-map/cWeatherParam.md)), [Shared](../../reference/data-classes/shared/index.md) ([`cWeatherObjectRes`](../../reference/data-classes/shared/cWeatherObjectRes.md), [`cGridCollision`](../../reference/data-classes/shared/cGridCollision.md), [`cGridCollisionRegistInfo`](../../reference/data-classes/shared/cGridCollisionRegistInfo.md)) and [Effect](../../reference/data-classes/effect/index.md) ([`stEffectColorParam`](../../reference/data-classes/effect/stEffectColorParam.md), [`cEffectCorrectParam`](../../reference/data-classes/effect/cEffectCorrectParam.md), [`cWeatherParamEfcInfo`](../../reference/data-classes/effect/cWeatherParamEfcInfo.md)).

## Naming

The weather's files are found by the stage's number and the weather's: a reader who knows one stage's set can find any other's. The table gives each path and what names it.

| Path | Files | What names it |
| --- | --- | --- |
| `stage/st<4>/st<4>/scr/sky/w_st_*.wsi` | 299 | the stage number; `w_st_def` has a sky, `w_st_no_sky` none (the ELF's defaults `scr\sky\w_st_def`, `scr\sky\w_param_def`) |
| `.../scr/sky/w_param_def[_m][_fin][_noSunny...].wtl` | 64 | one table per stage; the weathers it describes: 1, 2 and 3 in 54, 2 and 3 in 10 |
| `.../scr/sky/fog_def[_m]_<w>.wtf` | 182 | the weather's letter: `f` for weather 1 (49 of its entries, the other 5 `fin`), `c` for 2 (53), `r` for 3 (53) |
| `.../effect/wep/w_<part>_<w>.wep` | 412 | the part (`pd<3>`, `rm<3>_<2>`, `cm`) and the weather's letter |

The weather ids are 1, 2 and 3: every `.wtl` entry's `WeatherID`, matched to its fog file's letter, `f`, `c` and `r`, and the ELF's strings `weather_fine`, `weather_cloudy` and `weather_rainy` read them as fine, cloudy and rainy *(inferred: the letters and the strings; DWARF names no enum of weather ids)*. `reqWeatherIDFix` falls back to 1.

## Types and categories

The weather's enums say how the client divides the day and the sky. They come from DWARF:

- **`sWeatherManager::WEATHER_PHASE`**: `DAY` 0, `NIGHT` 1; `getWeatherPhase()` answers it, and `sSoundManager::getStageBgmReqNo` and `sSoundManager::init` name `WEATHER_PHASE_DAY` in rendered bodies (the stage music by the phase, *inferred from the names*).
- **`CUSTOM_WEATHER_FLAG`**: the 14 things an override may set, from `ENABLE`, `ID` and `TIME` to `FOG`, `SUN_OFF`, `GRASS_FADE` and `DISABLE_SCRL_ZONE`.
- **`sEnvMapManager::MANAGE_ENVMAP`**: `ENVMAP_DEFAULT`, `ENVMAP_EFFECT`, the two environment maps the sky renders into (`setEnvMapRenderTarget`, `setEnvMapTexture`).
- **`nStage::STG_ZONE`**: `COLOR`, `WIND`, `GENE`, `LIGHT`, the stage zones the light, fog and wind follow.

The tables with their values: [World and weather enums](../../reference/world/enums.md).

## Client side and server side

Putting the pieces together, each side decides its own part of the sky, as far as the evidence reaches.

- **The server decides** the time, the weather and the moon, for every player at once *(inferred: one clock per server, `CDataGameTimeBaseInfo`'s original real and game times)*, and sends their schedules ahead. The ELF holds no server code; how it chooses a weather is outside it.
- **The client decides** how each weather looks on each stage (its files), how long a change takes (the blend), which stages have a sky at all, and when an event or a quest overrides the sky (`mEventWeather`, `mQuestWeather`: a quest's result commands and an event's parameters reach them, *inferred from the names*).
- **Where the evidence stops:** the reader of the weather and moon schedules, and how the time between two pushes advances when synced (`sGame`'s update), are not read here; the drivers that build the sky (`updateSkyParam`, `updateWeatherParamBlend`) are stubs.

## Two stages, file by file

### Stage 100, Lestania: a sky and three weathers

`stage/st0100/st0100/scr/sky/` holds `w_st_def.wsi` (the sky `scr\sky\st_all_sky_F` as `rSky`, the star catalogue `scr\sky\ddstar`, the star model and texture, the model scheduler `scr\sky\st_model_sdl`, two environment map colours), `w_param_def.wtl` with entries for weathers 1, 2 and 3 (weather 1: clouds from `scr\sky\sky_fineday`, the fog `scr\sky\fog_def_f`, the main light's intensity scale 3.0, a cloud height of 3,000), the fog curves `fog_def_f.wtf`, `fog_def_c.wtf` and `fog_def_r.wtf`, cloud, sun, moon and star textures, and `st_model_sdl.sdl`. When the server sends weather 3, the manager blends from the current entry to the third, and the fog to `fog_def_r`.

The [lobby](../../reference/glossary.md#lobby), stage 200, has the same set: `w_st_def.wsi`, a `w_param_def.wtl` and the three fog curves.

### Stage 500, the Hidell Catacombs: no sky

`stage/st0500/st0500/scr/sky/` holds only `w_st_no_sky.wsi` and a star texture, as 235 of the 299 stage infos say no sky, and no weather table: `reqWeatherIDFix` then sets weather 1 (its body: 1 when the stage has no `rWeatherParamInfoTbl`). The stage's light comes from its schedulers (`effect/sdl/li/s_li_cm.sdl`, `la/s_la_cm.sdl`), its one weather effect parameter set (`effect/wep/w_pd000_f.wep`, the parts dungeon `pd000` under weather `f`) and its zones (`effect/zon/pd/c_pd000_00.zon`; the sound zones `tri_`, `seg_`, `occ_pd000.zon`).

## Sources and method

- The classes, members and enums: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sWeatherManager.h`, `cGameTime.h`, `sEnvMapManager.h`, `nWeather.h`, `aStage.h`, `Protocol/PacketData/Weather.h`, `Protocol/UserSession/S2C.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: ddon-extractor's JSON in the dump and the raw client's loose files.
- Corroboration only: IDA's decompilation of the PS4 ELF (`sWeatherManager::updateWeatherTime`, `sGame::getGameTime`, the handlers of `S2C_TIME_UPDATE_NOTICE`, `S2C_WEATHER_UPDATE_NOTICE` and `S2C_GAME_TIME_GET_BASEINFO_RES`) and the ELF's strings.
