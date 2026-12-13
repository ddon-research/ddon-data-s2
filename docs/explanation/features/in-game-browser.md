# The in-game browser

Some of the game's windows are web pages: the manual, the online shop's descriptions, the event banner, the GP shop's dialogs and the Caplink. The client draws them with a web browser built into the executable. This page says which browser it is, what it can load, which windows open it and at what size, and where each window's address comes from. A server that serves these pages has to fit an engine from the mid-2000s.

!!! warning "Partial"
    The class names and the openers are the PS4 build's ([DWARF](../../reference/glossary.md#dwarf) and its symbols). The engine, its settings and its sizes come from the PC 2.3 client's strings and [IDA](../../reference/glossary.md#ida)'s decompilation of both builds, which corroborate only. Several abilities of the engine are open and listed at the end.

## The engine

The browser is **NetFront 3.5** by ACCESS ("NetFront v3.5 SDK Rel.1.0"), linked into the executable; no browser library is loaded beside it. The game wraps it in its own classes: `sBrowser` runs it, `cBrowserWindows` and `cBrowserRenderDeviceWindows` give it a window and a texture, `cBrowserJSFunctionWindows` adds the game's script functions and `cBrowserMemoryManager` its memory; `rBrowserFont` loads the game's own fonts for it ([rBrowserFont](../../reference/resource-classes/gui-and-text/rBrowserFont.md)). An error page is built in, `file:///dat/browser-360/err0000-360.html`.

What the engine accepts follows from its age:

- **Transport:** plain HTTP, or HTTPS with SSL 2.0, SSL 3.0 or TLS 1.0 at most, and root certificates from about 2006 to 2010. A site that needs TLS 1.2, as most do today, does not load.
- **Text:** Shift_JIS, EUC-JP and UTF-8, taken from the response's `Content-Type` and from a page's `meta` element.
- **Scripts:** JavaScript with `alert`, `confirm` and `prompt`, of the ECMAScript 3 era *(inferred from the engine's date)*; cookies in `cookie.dat`.
- **Memory:** the browser gets one block of 10 to 15 MB for everything it loads.

The client identifies itself as `DDON-Viewer-GAME-WIN-HD/1.2`, or `-SD/1.2` on a screen less than 720 pixels high; whether the engine adds its own user agent to that is open.

## Which windows open it

Every window opens through one function, `sGUIExt::startBrowser(URL, x, y, width, height, ...)`, which gives the browser its page size in the GUI's 1280 × 720 space; the GUI's scale then stretches the picture on screen. The sizes below are those arguments:

| Window | Opened by | Size | Address |
| --- | --- | --- | --- |
| The manual | the game menu's Manual (`uGUIGameMenu::evSelectManual`) | 480 × 500 | URL type 1 |
| A GP shop category | `uGUIGPShop::manageExecBrowser` | 134 × 520 | the category's own URL id |
| A GP shop item, its other pages | the same | 480 × 500 | types 2, 3 (with the item), 8, 9, 10, 19 |
| A page a shop page opened | `uGUIGPShop::urlCallBack` | 750 × 500 | set by the page |
| The GP shop dialog | `uGUIGPShopDialog::moveEvent` | 480 × 500 | type 5 |
| The event banner | `sGUIExt::initEventBanner`, the game menu | 610 × 220 on a large screen, else 370 × 140 | type 17 |
| The Caplink | `uGUICaplinkTopMenu::setFlowId` | up to 850 × 416 | the Caplink's own addresses |

A page may resize its window through the game's script functions (`jumpSetSize`, `jumpSetSizeByType` with `bnr` 200 × 500, `win` 480 × 500, `winfull` 700 × 400 or `full` 1280 × 720) and close it with `ddoBrowserClose()`; the other functions the game adds deal with login tokens and buying from the online shop.

## Where the address comes from

The diagram follows the manual from the menu to the page. An arrow is a call or a request; the notes say what the client checks.

```mermaid
--8<-- "diagrams/feature-browser-open.mmd"
```

The address is never in the client's files. At login the login server sends a URL list in its settings (`m_LoginSetting.m_UrlInfoList`, [Game settings](game-settings.md)), each entry a type number and an address. `cGUIUtility::setURL(type, suffix)` takes the first entry of the wanted type and appends the suffix, such as an item's number; a type missing from the list gives an empty address. The GP shop's categories carry their own URL id (`CDataGPShopDisplayType::m_unInGameUrlID`), which is looked up in the same list. The game settings and a URL request (`S2C_URL_GET_LIST_RES`) carry URL lists too, which `setURL` does not read. No name for the types is in either build.

## When a page stays black

The window shows its page only once the engine's load progress reaches 100 and the page's texture is ready (`sGUIExt::setupBrowserDrawByLoadingState`, `uGUIBrowserBG::manageBrowserTex`); until then the window's dark ground shows. So a single resource of the page that never finishes loading, an image or a script, keeps the whole window black, even when the page itself was served. In a real 2.3 client, a modern page served with success stayed black in the manual's window, while the community's own test page rendered in the same window; which feature of the modern page stopped the load is open. A page for this browser is small, plain HTML 4.01 with simple CSS, declares its encoding in the `Content-Type` header and in an `http-equiv` meta element, fits 480 pixels across, and needs no script.

## What is still open

- The ECMAScript level, the image formats the engine decodes, and whether it reads HTML5's short `<meta charset>`.
- The user agent's final form.
- What stopped the modern page from loading.

## Sources and method

The engine's name, settings, encodings, TLS choices, script functions and user agents are strings of the PC 2.3 executable; the openers, their sizes and the URL lookup are IDA's decompilation of the PS4 build, with the PC's functions found by their strings and shapes. The black page was seen in a real 2.3 client against a web server whose log showed each page served once with success.
