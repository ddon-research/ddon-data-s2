# Event files

Every loose file of the event and scenario classes in the client's raw tree (`nativePC/rom/`, build 02030004), by path pattern: digits are folded to `N`, one `N` per digit. Each archive entry has such a loose twin, so the counts are the files the archives hold ([Events, cutscenes and the scenario](../../explanation/features/events.md)).

The [stages](../glossary.md#stage)' own schedulers (every `stage/` pattern of rScheduler) are the world's, described in [Weather and time](../../explanation/features/weather.md); the event schedulers are the `event/` patterns (538 files) and the two under `menu/event/`.

Generated from the client's files; do not edit by hand.

## By class and path

<!-- feature:events-files begin -->
| Class | Extension | Loose files | Path pattern | Files |
| --- | --- | --- | --- | --- |
| rEventParam | `.evp` | 1 | `base/event/event_list.evp` | 1 |
| rScenario | `.sce` | 232 | `stage/stNNNN/stNNNN/scr/stNNNN/etc/stNNNN_door.sce` | 105 |
|  |  |  | `stage/stNNNN/stNNNN/scr/stNNNN/etc/stNNNN_fsm.sce` | 59 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/stNNNN/etc/stNNNN_fsm_NN.sce` | 58 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/stNNNN/etc/stNNNN_door_NN.sce` | 10 |
| rScheduler | `.sdl` | 2476 | `stage/stNNNN/stNNNN/effect/sdl/la/s_la_cm.sdl` | 290 |
|  |  |  | `stage/stNNNN/stNNNN/effect/sdl/li/s_li_cm.sdl` | 289 |
|  |  |  | `stage/stNNNN/stNNNN/scr/pd/pdNNN/sdl/pdNNN_fNN.sdl` | 280 |
|  |  |  | `event/stNNNN/stNNNNevNNN/event/stNNNN/evNNN/sdl/stNNNNevNNN_day.sdl` | 184 |
|  |  |  | `event/stNNNN/stNNNNevNNN/event/stNNNN/evNNN/sdl/stNNNNevNNN_night.sdl` | 184 |
|  |  |  | `stage/pdNNN/pdNNN_verN_NN/scr/pd/pdNNN/sdl/pdNNN_mNN.sdl` | 184 |
|  |  |  | `stage/pdNNN/pdNNN_verN_NN/scr/pd/pdNNN/sdl/pdNNN_lNN.sdl` | 183 |
|  |  |  | `event/stNNNN/stNNNNevNNN/event/stNNNN/evNNN/stNNNNevNNN_lightN.sdl` | 121 |
|  |  |  | `stage/stNNNN/stNNNN/scr/rm/rmNNN/sdl/rmNNN_lNN.sdl` | 109 |
|  |  |  | `stage/stNNNN/stNNNN/scr/rm/rmNNN/sdl/rmNNN_mNN.sdl` | 109 |
|  |  |  | `stage/pdNNN/pdNNN_NN/scr/pd/pdNNN/sdl/pdNNN_lNN.sdl` | 102 |
|  |  |  | `stage/pdNNN/pdNNN_NN/scr/pd/pdNNN/sdl/pdNNN_mNN.sdl` | 102 |
|  |  |  | `stage/stNNNN/stNNNN/scr/rm/rmNNN/sdl/rmNNN_fNN.sdl` | 90 |
|  |  |  | `stage/stNNNN/stNNNN/scr/sky/st_model_sdl.sdl` | 60 |
|  |  |  | `event/stNNNN/stNNNNevNNN/event/stNNNN/evNNN/stNNNNevNNN.sdl` | 49 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/fd/sdl/jaNNN_mNN.sdl` | 17 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/fd/sdl/maNNN_mNN.sdl` | 12 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/fd/sdl/maNNN_lNN.sdl` | 11 |
|  |  |  | `stage/stNNNN/stNNNN/scr/lb/lbNNN/sdl/lbNNN_lNN.sdl` | 8 |
|  |  |  | `stage/stNNNN/stNNNN/scr/lb/lbNNN/sdl/lbNNN_mNN.sdl` | 8 |
|  |  |  | `stage/stNNNN/stNNNN/scr/pd/pdNNN/sdl/pdNNN_lNN_stNNN.sdl` | 8 |
|  |  |  | `stage/edit/character_edit_NNN/scr/ce/ceNNN/sdl/ceNNN_fNN.sdl` | 5 |
|  |  |  | `stage/edit/character_edit_NNN/scr/ce/ceNNN/sdl/ceNNN_lNN.sdl` | 5 |
|  |  |  | `stage/stNNNN/stNNNN/scr/lb/lbNNN/sdl/lbNNN_fNN.sdl` | 5 |
|  |  |  | `stage/stNNNN/stNNNN/scr/sfd/sfdNNN/sdl/sfdNNN_mNN.sdl` | 5 |
|  |  |  | `stage/stNNNN/stNNNN_NNNNN/scr/sfd/sfdNNN/sdl/sfdNNN_lNN.sdl` | 5 |
|  |  |  | `stage/stNNNN/stNNNN_NNNNN/scr/sfd/sfdNNN/sdl/sfdNNN_mNN.sdl` | 5 |
|  |  |  | `stage/edit/character_edit_NNN/scr/ce/ceNNN/sdl/ceNNN_oNN.sdl` | 4 |
|  |  |  | `stage/stNNNN/stNNNN/effect/sdl/li/s_li_stNNNN.sdl` | 4 |
|  |  |  | `stage/edit/character_edit_NNN/scr/ce/ceNNN/sdl/ceNNN_mNN.sdl` | 3 |
|  |  |  | `stage/stNNNN/stNNNN/scr/fd/sdl/fdNNN_mNN.sdl` | 3 |
|  |  |  | `menu/event/stNNNN/evNNN/stNNNNevNNN.sdl` | 2 |
|  |  |  | `stage/edit/character_edit_NNN/scr/sky/st_model_ce_sdl.sdl` | 2 |
|  |  |  | `stage/stNNNN/stNNNN/scr/fd/sdl/fdNNN_fNN.sdl` | 2 |
|  |  |  | `stage/stNNNN/stNNNN/scr/sfd/sfdNNN/sdl/sfdNNN_lNN.sdl` | 2 |
|  |  |  | `base/fade/fade_in.sdl` | 1 |
|  |  |  | `base/fade/fade_out.sdl` | 1 |
|  |  |  | `base/fade/white_in.sdl` | 1 |
|  |  |  | `base/fade/white_out.sdl` | 1 |
|  |  |  | `fade/fade/fade_in.sdl` | 1 |
|  |  |  | `fade/fade/fade_out.sdl` | 1 |
|  |  |  | `fade/fade/white_in.sdl` | 1 |
|  |  |  | `fade/fade/white_out.sdl` | 1 |
|  |  |  | `launcher/fade/fade/fade_in.sdl` | 1 |
|  |  |  | `launcher/fade/fade/fade_out.sdl` | 1 |
|  |  |  | `launcher/ui/l_gui_cmn/fade/fade_in.sdl` | 1 |
|  |  |  | `launcher/ui/l_gui_cmn/fade/fade_out.sdl` | 1 |
|  |  |  | `launcher/ui/l_gui_cmn/fade/white_in.sdl` | 1 |
|  |  |  | `launcher/ui/l_gui_cmn/fade/white_out.sdl` | 1 |
|  |  |  | `stage/edit/character_edit_NNN/scr/lb/lbNNN/sdl/lbNNN_mNN.sdl` | 1 |
|  |  |  | `stage/edit/character_edit_NNN/scr/rm/rmNNN/sdl/rmNNN_mNN.sdl` | 1 |
|  |  |  | `stage/edit/character_edit_NNN/scr/sky/st_model_sdl.sdl` | 1 |
|  |  |  | `stage/stNNNN/stNNNN_NN/scr/fd/sdl/jaNNN_lNN.sdl` | 1 |
|  |  |  | `title/etc/title.sdl` | 1 |
|  |  |  | `title/etc/titleN.sdl` | 1 |
|  |  |  | `title/scr/sky/st_model_sdl.sdl` | 1 |
|  |  |  | `ui/GUIField/ui/NN_hud/anger_break.sdl` | 1 |
|  |  |  | `ui/uGUIGaugeEnemyBoss/ui/NN_hud/anger_break.sdl` | 1 |
|  |  |  | `ui/uGUITitle/event/stNNNN/evNNN/stNNNNevNNN.sdl` | 1 |
| rCameraList | `.lcm` | 37 | `event/stNNNN/stNNNNevNNN/event/stNNNN/evNNN/list/camera/camera.lcm` | 37 |
| rPrologueHmStatus | `.phs` | 1 | `game_common/param/prologue_status.phs` | 1 |
<!-- feature:events-files end -->

## The event list

`base/event/event_list.evp` (rEventParam), through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON:

| Measure | Count |
| --- | --- |
| Entries | 235, in 62 stages |
| `TYPE_FSM`, `TYPE_CUTIN`, `TYPE_MOVIE` | 188, 35, 12 |
| `mFname` patterns | `event\stN\evN\fsm\stNevN` (all 188 FSM events), `event\stN\evN\stNevN` (the 47 others) |
| Flag bits set | `FLAG_LIGHT1` 7, `FLAG_DUMMY` 1, `FLAG_NO_PARTY` 44, `FLAG_CHG_SUB_MIXER` 38, `FLAG_ON_BTL_BGM` 1 |
| Light control | `LIGHT_CTRL_NONE` 217, `LIGHT_CTRL_ALL` 13, `LIGHT_CTRL_ONLY_NIGHT` 5 |
| Stage objects named | 32 in 12 entries: `OM_CTRL_NO_DISP` 27, `OM_CTRL_UPDATE` 5 |
| Sub-mixer set; start fade; end fade | 37; 2; 3 |
| `mQuestId` other than 0 | 0 |
| Event archives `event/st<4>/st<4>ev<3>.arc` | 239; 234 entries have one, `st0100ev155` has none, and `st0200ev109`, `st0201ev109`, `st0570ev000`, `st0570ev005`, `st0920ev000` have no entry |

## The scenario files

The 232 `.sce` files hold 436 entries: the 115 door files 131 `SCENARIO_TASK_DOOR` entries, each with a `cScenarioArg_AreaJump` target; the 117 FSM files 302 `SCENARIO_TASK_FSM` entries and 3 with no parameters; 6 entries carry an FSM list.

| Boot type | Door files | FSM files |
| --- | --- | --- |
| `SCENARIO_BOOT_TRIGGER` | 130 | 21 |
| `SCENARIO_BOOT_BTN_ONCE` | 1 | |
| `SCENARIO_BOOT_ONCE` | | 280 |
| `SCENARIO_BOOT_NO_AREA` | | 3 |
| `SCENARIO_BOOT_DURING` | | 1 |
