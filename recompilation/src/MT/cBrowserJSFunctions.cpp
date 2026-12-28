// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtPrimitive2D.h"
#include "MtString.h"
#include "../DD_ONLINE/prog/Browser/cBrowserPS4_h.h"
#include "../DD_ONLINE/prog/sBrowser.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" void snj_browser_cursor_set_pos(int x, int y);
extern "C" int snj_browser_jsex_check(void* eng);
extern "C" int snj_browser_jsex_get_int(void* eng, void* argv, int n, int* num);
extern "C" int snj_browser_jsex_get_string(void* eng, void* argv, int n, char* dst, int dstsiz);
extern "C" int snj_browser_jsex_get_string_memsize(void* eng, void* argv, int n);
extern "C" void snj_browser_jsex_return_bool(void* eng, int num);
extern "C" void snj_browser_jsex_return_null(void* eng);
extern "C" void snj_browser_jsex_return_string(void* eng, char* s);
extern "C" void snj_browser_jsex_return_void(void* eng);

static void getClientId(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z11getClientIdPvPS_S0_S_");
static void endCogAuth(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z10endCogAuthPvPS_S0_S_");
static void buyItemFromOnlineShop(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z21buyItemFromOnlineShopPvPS_S0_S_");
static void setOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z15setOnetimeTokenPvPS_S0_S_");
static void endOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z15endOnetimeTokenPvPS_S0_S_");
static void getOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z15getOnetimeTokenPvPS_S0_S_");
static void setLoginServerHost(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z18setLoginServerHostPvPS_S0_S_");
static void setLoginServerPort(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z18setLoginServerPortPvPS_S0_S_");
static void jumpSetSize(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z11jumpSetSizePvPS_S0_S_");
static void jumpSetPos(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z10jumpSetPosPvPS_S0_S_");
static void jumpSetPosSize(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z14jumpSetPosSizePvPS_S0_S_");
static void jumpSetSizeByType(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z17jumpSetSizeByTypePvPS_S0_S_");
static void saveCOGID(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z9saveCOGIDPvPS_S0_S_");
static void loadCOGID(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z9loadCOGIDPvPS_S0_S_");
static void ddoBrowserClose(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z15ddoBrowserClosePvPS_S0_S_");
static void ddoBrowserCursorPosition(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z24ddoBrowserCursorPositionPvPS_S0_S_");
static void setCharacterToken(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z17setCharacterTokenPvPS_S0_S_");
static void getCharacterToken(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z17getCharacterTokenPvPS_S0_S_");
static void setCogLoginSkip(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z15setCogLoginSkipPvPS_S0_S_");
static void isCogLoginSkip(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z14isCogLoginSkipPvPS_S0_S_");
static void setOnetimeTokenSub(void* eng, void* * obj, void* * fnc, void* argv) __asm__("_Z18setOnetimeTokenSubPvPS_S0_S_");
static __attribute__((used)) void getClientId(void* eng, void* * obj, void* * fnc, void* argv) {
    snj_browser_jsex_return_string(eng, const_cast<char*>("nGIzy3qJo2fqLOgZI3Bv4UwZZ3LqKCUW"));
}

static __attribute__((used)) void endCogAuth(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 0);
    if (siz <= 0) {
        ::snj_browser_jsex_return_void(eng);
        return;
    }
    char* ptr = new (std::nothrow) char[siz];
    if (::snj_browser_jsex_get_string(eng, argv, 0, ptr, siz) == 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] ptr;
        return;
    }
    sBrowser::getInstance()->setCOGAuthKey(ptr);
    ::snj_browser_jsex_return_void(eng);
    sBrowser::getInstance()->close();
    delete[] ptr;
}

static __attribute__((used)) void buyItemFromOnlineShop(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int item_id;
    snj_browser_jsex_get_int(eng, argv, 0, &item_id);
    snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void setOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) {
    DDON_STUB("setOnetimeToken")
    /* stub */
}

static __attribute__((used)) void endOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) {
    DDON_STUB("endOnetimeToken")
    /* stub */
}

static __attribute__((used)) void getOnetimeToken(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    ::snj_browser_jsex_return_string(eng, const_cast<char*>(sBrowser::getInstance()->getOnetimeToken()));
}

static __attribute__((used)) void setLoginServerHost(void* eng, void* * obj, void* * fnc, void* argv) {
    DDON_STUB("setLoginServerHost")
    /* stub */
}

static __attribute__((used)) void setLoginServerPort(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int port;
    if (snj_browser_jsex_get_int(eng, argv, 0, &port) != 0) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sBrowser::getInstance()) + 43296) = static_cast<unsigned int>(port);
        snj_browser_jsex_return_void(eng);
    } else {
        snj_browser_jsex_return_null(eng);
    }
}

static __attribute__((used)) void jumpSetSize(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int w;
    if (::snj_browser_jsex_get_int(eng, argv, 0, &w) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int h;
    if (::snj_browser_jsex_get_int(eng, argv, 1, &h) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 2);
    if (siz > 0) {
        char* p_url = new (std::nothrow) char[siz];
        if (::snj_browser_jsex_get_string(eng, argv, 2, p_url, siz) == 0) {
            ::snj_browser_jsex_return_void(eng);
            delete[] p_url;
            return;
        }
        sBrowser::getInstance()->callJSCallback_jumpSetSize(w, h, p_url);
        sBrowser::getInstance()->setSize(MtSize(w, h));
        sBrowser::getInstance()->setSize2(MtSize(w, h));
        sBrowser::getInstance()->setURL(p_url);
        sBrowser::getInstance()->restart();
        delete[] p_url;
    }
    ::snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void jumpSetPos(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int x;
    if (::snj_browser_jsex_get_int(eng, argv, 0, &x) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int y;
    if (::snj_browser_jsex_get_int(eng, argv, 1, &y) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 2);
    if (siz > 0) {
        char* p_url = new (std::nothrow) char[siz];
        if (::snj_browser_jsex_get_string(eng, argv, 2, p_url, siz) == 0) {
            ::snj_browser_jsex_return_void(eng);
            delete[] p_url;
            return;
        }
        sBrowser::getInstance()->callJSCallback_jumpSetPos(x, y, p_url);
        sBrowser::getInstance()->setPos(MtPoint(x, y));
        sBrowser::getInstance()->setURL(p_url);
        sBrowser::getInstance()->restart();
        delete[] p_url;
    }
    ::snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void jumpSetPosSize(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int x;
    if (::snj_browser_jsex_get_int(eng, argv, 0, &x) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int y;
    if (::snj_browser_jsex_get_int(eng, argv, 1, &y) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int w;
    if (::snj_browser_jsex_get_int(eng, argv, 2, &w) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int h;
    if (::snj_browser_jsex_get_int(eng, argv, 3, &h) == 0) {
        ::snj_browser_jsex_return_null(eng);
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 4);
    if (siz > 0) {
        char* p_url = new (std::nothrow) char[siz];
        if (::snj_browser_jsex_get_string(eng, argv, 4, p_url, siz) == 0) {
            ::snj_browser_jsex_return_void(eng);
            delete[] p_url;
            return;
        }
        sBrowser::getInstance()->callJSCallback_jumpSetPosSize(x, y, w, h, p_url);
        sBrowser::getInstance()->setPos(MtPoint(x, y));
        sBrowser::getInstance()->setSize(MtSize(w, h));
        sBrowser::getInstance()->setSize2(MtSize(w, h));
        sBrowser::getInstance()->setURL(p_url);
        sBrowser::getInstance()->restart();
        delete[] p_url;
    }
    ::snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void jumpSetSizeByType(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 0);
    if (siz <= 0) {
        ::snj_browser_jsex_return_void(eng);
        return;
    }
    char* p_type = new (std::nothrow) char[siz];
    if (::snj_browser_jsex_get_string(eng, argv, 0, p_type, siz) == 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] p_type;
        return;
    }
    siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 1);
    if (siz <= 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] p_type;
        return;
    }
    char* p_url = new (std::nothrow) char[siz];
    if (::snj_browser_jsex_get_string(eng, argv, 1, p_url, siz) == 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] p_type;
        delete[] p_url;
        return;
    }
    MtSize size;
    sBrowser::getInstance()->getBrowserSizeFromType(p_type, size);
    sBrowser::getInstance()->callJSCallback_jumpSetSizeByType(size.w, size.h, p_type, p_url);
    sBrowser::getInstance()->setSize(size);
    sBrowser::getInstance()->setSize2(size);
    sBrowser::getInstance()->setURL(p_url);
    sBrowser::getInstance()->restart();
    ::snj_browser_jsex_return_void(eng);
    delete[] p_type;
    delete[] p_url;
}

static __attribute__((used)) void saveCOGID(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 0);
    if (siz <= 0) {
        ::snj_browser_jsex_return_void(eng);
        return;
    }
    char* p_cogid = new (std::nothrow) char[siz];
    if (::snj_browser_jsex_get_string(eng, argv, 0, p_cogid, siz) == 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] p_cogid;
        return;
    }
    sBrowser::getInstance()->setSaveCOGID(p_cogid);
    ::snj_browser_jsex_return_void(eng);
    delete[] p_cogid;
}

static __attribute__((used)) void loadCOGID(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    MT_CTSTR cogid_string = sBrowser::getInstance()->getSaveCOGID();
    MtString js_function_str;
    js_function_str.format("setCOGID('%s');", cogid_string);
    sBrowser::getInstance()->callJSFunction(js_function_str);
    ::snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void ddoBrowserClose(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    sBrowser::getInstance()->close();
    snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void ddoBrowserCursorPosition(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int x;
    snj_browser_jsex_get_int(eng, argv, 0, &x);
    int y;
    snj_browser_jsex_get_int(eng, argv, 1, &y);
    snj_browser_cursor_set_pos(x, y);
    snj_browser_jsex_return_void(eng);
}

static __attribute__((used)) void setCharacterToken(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int siz = ::snj_browser_jsex_get_string_memsize(eng, argv, 0);
    if (siz <= 0) {
        ::snj_browser_jsex_return_void(eng);
        return;
    }
    char* ptr = new (std::nothrow) char[siz];
    if (::snj_browser_jsex_get_string(eng, argv, 0, ptr, siz) == 0) {
        ::snj_browser_jsex_return_void(eng);
        delete[] ptr;
        return;
    }
    sBrowser::getInstance()->setCharacterToken(ptr);
    ::snj_browser_jsex_return_void(eng);
    delete[] ptr;
}

static __attribute__((used)) void getCharacterToken(void* eng, void* * obj, void* * fnc, void* argv) {
    if (::snj_browser_jsex_check(eng) == 0) {
        return;
    }
    ::snj_browser_jsex_return_string(eng, const_cast<char*>(sBrowser::getInstance()->getCharacterToken()));
}

static __attribute__((used)) void setCogLoginSkip(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    int isSkip;
    if (snj_browser_jsex_get_int(eng, argv, 0, &isSkip) != 0) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sBrowser::getInstance()) + 43311) = static_cast<unsigned char>(isSkip != 0);
        snj_browser_jsex_return_void(eng);
    } else {
        snj_browser_jsex_return_null(eng);
    }
}

static __attribute__((used)) void isCogLoginSkip(void* eng, void* * obj, void* * fnc, void* argv) {
    if (snj_browser_jsex_check(eng) == 0) {
        return;
    }
    snj_browser_jsex_return_bool(eng, *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sBrowser::getInstance()) + 43311));
}

static __attribute__((used)) void setOnetimeTokenSub(void* eng, void* * obj, void* * fnc, void* argv) {
    DDON_STUB("setOnetimeTokenSub")
    /* stub */
}

