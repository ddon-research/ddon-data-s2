# Input

How the client reads the player's hands: the pad's state as the rest of the game sees it each frame, the auto-repeat of held buttons, the sticks read as directions, the player's own key configuration, and vibration, which shakes the pad and the camera together. It belongs to the [input, camera, physics and animation](index.md) section.

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `sPad::Pad::readPad` and `sPad::cnvPS4Pad`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## The devices

Each device is a system: `sPad` for the pads, `sKeyboard` and `sMouse` for a keyboard and a mouse, each extended by the game (`sPadExt`, `sKeyboardExt`, `sMouseExt`, the [Ext classes](../../../reference/glossary.md#ext-class)), and `sHID` for other devices. Text entry goes through `sInputText` and `sIME` ([GUI](../gui.md)). The frame reads them all early, at `MOVE_PROFILE_030_MOVE_INPUTDEVICES`, so every unit that moves later in the frame sees the same input.

`sPad` holds four user pads (`mPad[4]`), four more for special controllers (`mPadSpec[4]`), and the system's remote control for remote play (`mPadSysRemoteControl`). A pad records what it is (`PAD_INFO`: its number, its kind, one of sixteen from a joypad to a PS4 pad, a guitar or a dance mat, `sPad::KIND`, and its abilities, such as analog sticks, vibration, pressure, motion sensors and a touch panel, the `ABILITY_…` bits). The confirm and cancel buttons are a setting (`mDecideButton`, `mCancelButton`: circle or cross), as the regions of the console differ.

## A pad's state each frame

The game does not ask "is the button down?" but reads a pad's six bit masks, each bit a button (`sPad::PAD_DATA`):

| Mask | Meaning |
| --- | --- |
| `On` | held now |
| `Old` | held in the previous frame |
| `Trg` | pressed this frame: held now and not before |
| `Rel` | released this frame: held before and not now |
| `Chg` | changed this frame, either way |
| `Rep` | pressed this frame, or repeating while held |

In IDA's decompilation of `cnvPS4Pad`, the conversion from the platform's read (`scePadReadState`) builds `On` from the platform's buttons, keeps the last frame's in `Old`, and derives the rest: `Trg = On & ~Old`, `Chg = On ^ Old`, `Rel = Chg & ~On`. A stick pushed past a quarter of its travel from the centre (below 0x40 or above 0xC0 of its 0 to 255 range) also sets a direction bit, so a menu can be steered with a stick as with the direction buttons. The sticks themselves become signed values of about ±32,767 (`Lx`, `Ly`, `Rx`, `Ry`, the vertical axes turned so that up is positive), the triggers keep their 0 to 255 depth (`Lz`, `Rz`), and the motion sensor's orientation, acceleration and angular velocity and up to two touches, scaled from the touch pad to the screen's size, are copied as they are. A pad that disconnects is cleared and its vibration stopped (IDA, `readPad`).

**Auto-repeat.** A held button repeats, as a held key does on a keyboard. Each of 24 buttons has a timer (`PAD_REPEAT::Timer[24]`) that grows by the frame's time while the button is held; when it reaches the start delay (`Start`) it is set back to `Next2` and the button's `Rep` bit is set for that frame, so the first repeat comes after `Start` and each next one after `Start − Next2`. A press always counts as a repeat (`Rep |= Trg`). `sPad::setRepeat(no, start, next)` (a rendered body) sets the two times.

Small movements of a stick near its centre are ignored within a dead zone (`PAD_FREE`: `Analog_free`, `Analog_cross_free`, and thresholds for pressure and triggers) *(the role is inferred from the names)*. The pad system sets the same values for every pad when it starts (IDA, `sPad::sPad`): `Analog_free` 0x3FFF (16,383, half a stick's travel), `Analog_cross_free` 86, `Press_free` 8 and `Trigger_free` 0x80 (half a trigger's 0 to 255 depth). Neither the pad's read nor its conversion compares a stick with them: the conversion uses its own fixed quarter-travel bounds for the direction bits, as above.

**The game's view of a pad.** Each frame `sPadExt::cPadInfo::update` (IDA) copies the pad's `On`, `Trg` and `Rel` masks as they are; it does not turn them into the game's button types. It keeps two timers of its own for a held button, counted in frames: a repeat (`Rep`) after 12 frames and then every 3, and a faster one (`acl`) after 42 frames and then every frame. The four directions are gathered from the direction buttons and the stick's direction bits into one direction set (`mBtnUDRL`), the buttons taking precedence, so a menu reads up, down, left and right whichever the player used. The sticks become −1 to 1 (divided by 32,767), the triggers 0 to 1 (divided by 255), and each button's pressure 0 or 1. While the game refuses input, the masks read as empty (`getBtnInfoOn`).

## The player's key configuration

The game maps actions to buttons through `sInputManager`. Each action is an `nKeyCustom::KB_CUSTOM`, and the player can assign it a key or a pad button with a modifier, such as a shoulder button held at the same time (`getCustomKeySetting`, `getCustomPadSetting`, `checkModifierKeyPad`, `checkModifierKeyKbm`). The skills of the current job are read through the same map (`getCustomKeySkillTrigger`, `getCustomKeySkillOn`, `getCustomKeySkillDerive`, set per job by `setJobId`), so a skill palette follows the player's own layout. The settings are written to and read from the player's save data (`writeData`, `readData`, with a version), and the option screen edits a copy that it applies, cancels or resets (`editApply`, `editCancel`, `editDefault`). The names the option screen shows come from the key configuration text table (`KeyConfigTextTable.kctt`). The manager also notices which kind of device the player last used (`checkDetectInputDevice`) and refuses game input while the pause menu is open (`isDisableInputGameByPauseMenu`, a rendered body).

## Vibration and the camera's shake

A vibration is a resource, [rVibration](../../../reference/resource-classes/effect/rVibration.md) (`.vib`, 165 files; on the files the magic `VIB\0` and the version 0x20110824), and each of its entries drives the pad and the camera at once. An entry has a pad part and a camera part (`VIB_INDEX`): the pad part gives the strong and the weak motor each a start rate, an end rate and a time (`VIB_PAD_SINGLE`), and the camera part a shake vector, a scale, a cycle, a time and a decay (`VIB_CAM_SINGLE`). Both fade with the distance from the view (`mViewPos`) to the source (`mVibPos`), from a start distance to an end distance (`VIB_COMMON`: `VibFadeStartDist`, `VibFadeEndDist`), so an explosion near the player rumbles and shakes the view, and one far away does not.

`sVibration` plays them: a request names the resource, an entry, a priority and the unit it comes from (`mpVibUnit`), and the system's controls work out the pad's motor rates and the camera's shake vector for each viewport (`VibControl`: `mPadHighVibRate`, `mPadLowVibRate`, `mCamVibVec`). The pad and the camera can each be switched off (`mPadVibrationEnable`, `mCameraVibrationEnable`), as the options allow. At the bottom, the pad runs two lists of eight steps per motor (`PAD_VIB`: `List_high[8]`, `List_low[8]`, each a time, a value and an increment), so a vibration ramps rather than jumps. Effects play vibrations through their effect lists ([rEffectList](../../../reference/resource-classes/effect/rEffectList.md)), and cut scenes through their schedulers.

## What is still unknown

- Where the game's own button types (`PAD_BTN_TYPE`) are made from the masks, and how long a hold must be for the game's hold actions: `sPadExt::cPadInfo::update` only repeats and gathers the masks (above), and the hold actions' own timers are not covered here.
- Whether any code reads the dead-zone values the pad system sets.

In IDA's decompilation, `sPad::sPad` sets the dead-zone values and `sPadExt::cPadInfo::update` keeps the masks, as described above; no file of the PC client's text dump names a dead-zone value.
