# About the GUI

How the client draws its interface: the GUI system, the GUI unit and the object and instance trees it builds from an `rGUI` resource, the fonts and messages, and the game's menus on top. For readers who know [units](game-logic.md#units-and-move-lines) and the [resource system](../resources/lifecycle.md).

!!! warning "Partial"
    The classes and their links are DWARF declarations. Of the GUI code's methods with code in the reconstruction bundle of 2026-11-28 (the `sGUI`, `uGUI`, `rGUI`, `cGUI`, `nGUI`, menu, layout, dialog and font files), 6,732 of 10,892 have bodies. How a frame lays out and draws a screen rests mostly on structure.

## The pieces

| Piece | Classes | Where |
| --- | --- | --- |
| The system | `sGUI : cSystem`, `sGUIExt : sGUI` | `XFramework/sGUI.h`, `DD_ONLINE/prog/sGUIExt.h` |
| A screen | `uGUI : uCoord`, a unit; the game's `uGUIBase : uGUI` and 179 `uGUI*` classes such as `uGUIMenuComm` | `XFramework/uGUI.h`, `DD_ONLINE/prog/` |
| Its data | `rGUI : cResource`, the layout a `uGUI` is built from | `XFramework/rGUI.h` |
| Objects | `cGUIObject` and its kinds: `cGUIObjRoot`, `cGUIObj2D`, `cGUIObjNull`, `cGUIObjPolygon`, `cGUIObjTexture`, `cGUIObjTextureSet`, `cGUIObjTextureRef`, `cGUIObjMessage`, `cGUIObjText`, `cGUIObjScissorMask`, `cGUIObjColorAdjust`, `cGUIObjChildAnimationRoot` | `XFramework/cGUIObject.h` |
| Instances | `cGUIInstance` and its kinds: `cGUIInstRoot`, `cGUIInstNull`, `cGUIInstScissorMask`, `cGUIInstAnimation`, `cGUIInstAnimVariable`, `cGUIInstAnimControl` | `XFramework/cGUIInstance.h` |
| Variables | `cGUIVariable`, `cGUIVarInt`, `cGUIVarFloat` | `XFramework/cGUIVariable.h` |
| Text | `rGUIFont`, `rGUIMessage` (message tables), `rGUIIconInfo`, `cGUIMessageAnalyzer`, `cGUIFontFilter`, `sSystemFont` | `XFramework/`, `DD_ONLINE/prog/` |
| Menus and dialogs | `cMenuBase` and 190 `cMenu*` classes, `sMenu`, `sDialogBase`, `sCommonDialog`, `sLayout` and `rLayout` | `DD_ONLINE/prog/`, `XFramework/sCommonDialog.h` |
| Text input | `sInputText`, `sIME`, `sKeyboardInterface` | `DD_ONLINE/prog/` |

## A screen is a unit

A `uGUI` derives from `uCoord`, so a screen lives on a move line and is stepped and drawn like any other unit. It holds its resource (`mpResource`, an `rGUI`, set by the virtual `setResource`), an instance tree (`mpInstanceRoot` and one list per instance kind) and the objects (one list per object kind, from `mpObjTextList` to `mpObjRootList`). One block of memory holds them all (`mpBatchMemAlloc`), and a screen can be duplicated from another (`pDuplicateInstance`, `mpDuplicateMemAllocBuffer`).

The question the diagram answers: how do the GUI's parts refer to each other? An arrow points from a holder to what it holds or reads.

```mermaid
flowchart LR
    sgui@{ shape: rect, label: "sGUI<br>fonts, icons, tag buffers" }
    ugui@{ shape: rect, label: "uGUI (a unit)" }
    rgui@{ shape: doc, label: "rGUI resource" }
    inst@{ shape: procs, label: "cGUIInstance tree<br>root, null, animation, scissor" }
    obj@{ shape: procs, label: "cGUIObject lists<br>2D, polygon, texture, message, text" }
    font@{ shape: doc, label: "rGUIFont, rGUIMessage" }
    class sgui,ugui,inst,obj fw
    class rgui,font res
    classDef fw fill:#dbeafe,stroke:#1d4ed8,color:#0c1a3d
    classDef res fill:#fef3c7,stroke:#b45309,color:#451a03
    ugui --> rgui
    ugui --> inst
    ugui --> obj
    sgui --> font
    obj --> font
```

Legend: blue, objects in memory (XFramework classes); amber, resources loaded from files.

The system, `sGUI`, owns what screens share: up to eight fonts (`mpFontArray[8]`), a layout, icon and ruby font, the icon table (`nGUI::ICON_INFO`), message-tag buffers (`nGUI::MTAG`), the class information for objects and instances (`nGUI::CLASS_INFO`), and the language ids (`nGUI::LANGUAGE`). The frame steps the GUI at `MOVE_PROFILE_290_MOVE_GUI`, finishes it at `550_END_GUI`, and updates the dynamic font at `570_UPDATEDYNAMICFONT_GUI` ([Main loop and threads](main-loop.md#the-order-of-a-frame)).

## The game's screens

The game puts its interface in `uGUIBase` subclasses (179 `uGUI*` classes in `DD_ONLINE/prog/`) and drives menus through `cMenuBase` (190 `cMenu*` classes, among them the session menus `cMenuCreateGameSession` and `cMenuJoinGameSession`). `uGUIBaseExt : uGUIBase` is the game's extension point. Executors such as `cGUIContentsExecutor`, `cGUIClanExecutor` and `cGUIControlMgr` derive from `cUIObject`.

## Resources

A screen's layout is an `rGUI` file; its texts come from `rGUIMessage` files; fonts are `rGUIFont`. The PC client's `rGUI` and indexed `rGUIMessage` files differ from the PS4 layout and are translated ([PS4 and PC layouts](../resources/ps4-and-pc.md)). The per-class pages will come with the [resource classes](../../reference/resource-classes/index.md).
