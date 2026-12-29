# About the GUI

Every screen of the game, from the title to the game menu, is drawn by one GUI framework. A screen is a unit like any other, built from a layout file into trees of objects and instances, and its texts and fonts are resources of their own. This page explains how those parts work together, then how the game builds its menus on top and which code opens which screen. It assumes [units](game-logic.md#units-and-move-lines) and the [resource system](../resources/lifecycle.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. How a frame lays out and draws a screen rests mostly on structure.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## The pieces

| Piece | Classes | Where |
| --- | --- | --- |
| The system | `sGUI : cSystem`, `sGUIExt : sGUI` | [`XFramework/sGUI.h`](/recompilation/src/XFramework/sGUI.h), [`DD_ONLINE/prog/sGUIExt.h`](/recompilation/src/DD_ONLINE/prog/sGUIExt.h) |
| A screen | `uGUI : uCoord`, a unit; the game's `uGUIBase : uGUI` and 179 `uGUI*` classes such as `uGUIMenuComm` | [`XFramework/uGUI.h`](/recompilation/src/XFramework/uGUI.h), [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| Its data | `rGUI : cResource`, the layout a `uGUI` is built from | [`XFramework/rGUI.h`](/recompilation/src/XFramework/rGUI.h) |
| Objects | `cGUIObject` and its kinds: `cGUIObjRoot`, `cGUIObj2D`, `cGUIObjNull`, `cGUIObjPolygon`, `cGUIObjTexture`, `cGUIObjTextureSet`, `cGUIObjTextureRef`, `cGUIObjMessage`, `cGUIObjText`, `cGUIObjScissorMask`, `cGUIObjColorAdjust`, `cGUIObjChildAnimationRoot` | [`XFramework/cGUIObject.h`](/recompilation/src/XFramework/cGUIObject.h) |
| Instances | `cGUIInstance` and its kinds: `cGUIInstRoot`, `cGUIInstNull`, `cGUIInstScissorMask`, `cGUIInstAnimation`, `cGUIInstAnimVariable`, `cGUIInstAnimControl` | [`XFramework/cGUIInstance.h`](/recompilation/src/XFramework/cGUIInstance.h) |
| Variables | `cGUIVariable`, `cGUIVarInt`, `cGUIVarFloat` | [`XFramework/cGUIVariable.h`](/recompilation/src/XFramework/cGUIVariable.h) |
| Text | `rGUIFont`, `rGUIMessage` (message tables), `rGUIIconInfo`, `cGUIMessageAnalyzer`, `cGUIFontFilter`, `sSystemFont` | `XFramework/`, [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| Menus and dialogs | `cMenuBase` and 190 `cMenu*` classes, `sMenu`, `sDialogBase`, `sCommonDialog`, `sLayout` and `rLayout` | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/), [`XFramework/sCommonDialog.h`](/recompilation/src/XFramework/sCommonDialog.h) |
| Text input | `sInputText`, `sIME`, `sKeyboardInterface` | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |

## A screen is a unit

A `uGUI` derives from `uCoord`, so a screen lives on a move line and is stepped and drawn like any other unit. It holds its resource (`mpResource`, an `rGUI`, set by the virtual `setResource`), an instance tree (`mpInstanceRoot` and one list per instance kind) and the objects (one list per object kind, from `mpObjTextList` to `mpObjRootList`). One block of memory holds them all (`mpBatchMemAlloc`), and a screen can be duplicated from another (`pDuplicateInstance`, `mpDuplicateMemAllocBuffer`).

The diagram shows how the GUI's parts refer to each other. An arrow points from a holder to what it holds or reads.

```mermaid
--8<-- "diagrams/architecture-gui-parts.mmd"
```

Legend: blue, objects in memory (XFramework classes); amber, resources loaded from files.

The system, `sGUI`, owns what screens share: up to eight fonts (`mpFontArray[8]`), a layout, icon and ruby font, the icon table (`nGUI::ICON_INFO`), message-tag buffers (`nGUI::MTAG`), the class information for objects and instances (`nGUI::CLASS_INFO`), and the language ids (`nGUI::LANGUAGE`). The frame steps the GUI at `MOVE_PROFILE_290_MOVE_GUI`, finishes it at `550_END_GUI`, and updates the dynamic font at `570_UPDATEDYNAMICFONT_GUI` ([Main loop and threads](main-loop/frame.md)).

## The game's screens

The game puts its interface in `uGUIBase` subclasses (179 `uGUI*` classes that the reconstruction defines in [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)) and drives menus through `cMenuBase` (190 `cMenu*` classes, among them the session menus `cMenuCreateGameSession` and `cMenuJoinGameSession`). `uGUIBaseExt : uGUIBase` is the game's extension point. Executors such as `cGUIContentsExecutor`, `cGUIClanExecutor` and `cGUIControlMgr` derive from `cUIObject`.

### Who opens a screen

A screen opens when code creates it and puts it on a move line, or hands it to `sGUIExt`. The reconstruction's bodies show four ways: `sGUIExt::newSingletonMenu(&uGUIX::DTI)`, `sGUIExt::setSingletonMenu(uGUIX::DTI.newInstance())`, `cMenuBase::registerGUI(uGUIX::DTI, line, group)`, and `new uGUIX` followed by `sUnit::addBottom(line, unit, group)` or `mUnitWatcher.addUnit(unit, line, group)`. An opener counts as proven when its body is proven from the [ELF](../../reference/glossary.md#elf) or is a [recorded body](../../reference/glossary.md#recorded-body), written by hand, that is proven equivalent to the ELF's code again on every check: 33 such edges open 27 screens.

There is no state diagram of the screens. A screen joins a move line beside the one that opened it, several run at once, and no body shows a return or an exit edge, so states that exclude each other would be a claim without evidence.

The game menu is the largest hub. `sGUIExt::createGameMenu` makes `uGUIGameMenu` the singleton menu, and each of its `evSelect*` handlers adds one screen with `mUnitWatcher.addUnit(new …, 18u, sUnitExt::GPT_UI_SUB)`: on move line 18, in the sub-screen group, beside the menu itself.

The diagram shows the screens the game menu opens. An arrow points from the opener to the screen it creates, labelled with the method that does it.

```mermaid
--8<-- "diagrams/architecture-gui-game-menu.mmd"
```

Legend: green, the game's classes ([`DD_ONLINE/prog`](/recompilation/src/DD_ONLINE/prog)). Eight more handlers of `uGUIGameMenu` open screens too and are not drawn: the map, the options twice, the communication menu three times, the tutorial and the login bonus.

### The screen catalogue

The screens and their bases come to 232 `uGUI*` classes with a [DTI](../../reference/glossary.md#dti), the game's and the framework's; the reconstruction defines them. 40 of the 232 have an opener in a rendered body: 27 proven, and 13 only *[inferred](../../reference/glossary.md#inferred)* (an [approximate body](../../reference/glossary.md#approximate-body), or a factory that returns the screen to a caller not identified). `uGUIAnnounce`, for example, is opened by `sGUIExt::createEntryReadyAnnounce`. Of the other 192, 132 have a lead: a function whose body was not examined for openers calls the screen's constructor or loads its DTI. The other 60 have none. The [screen catalogue](../../reference/gui/screens.md) lists each class with its header and its opener.

## Resources

A screen's layout is an `rGUI` file; its texts come from `rGUIMessage` files; fonts are `rGUIFont`. The [PC client](../../reference/glossary.md#pc-client)'s `rGUI` and indexed `rGUIMessage` files differ from the PS4 layout and are translated ([PS4 and PC layouts](../resources/ps4-and-pc.md)). Each has its class page: [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md), [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md), [rGUIFont](../../reference/resource-classes/gui-and-text/rGUIFont.md) and, for the icon tables, [rGUIIconInfo](../../reference/resource-classes/gui-and-text/rGUIIconInfo.md).
