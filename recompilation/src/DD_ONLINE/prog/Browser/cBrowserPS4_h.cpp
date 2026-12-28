// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "cBrowserPS4_h.h"
#include "../../../MT/MtAllocator.h"
#include "../../../MT/MtDTI.h"
#include "../../../MT/MtMemoryAllocator.h"
#include "../../../MT/MtObject.h"
#include "../../../MT/MtPrimitive2D.h"
#include "../../../MT/MtPropertyList.h"
#include "../../../MT/MtSynchronize.h"
#include "cBrowserApplicationTask.h"
#include "cBrowserRenderDevicePS4_h.h"
#include "../cGUIUtility.h"
#include "../../../generated/shared/lwgfxcontext.h"
#include "../../../XFramework/nDrawTexture.h"
#include "../sBrowser.h"
#include "../../../XFramework/sMain.h"
#include "../../../XFramework/sMouse.h"
#include "../sMouseExt.h"
#include "../../../XFramework/sPad.h"
#include "../../../XFramework/sRender.h"
#include "../../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser.h"
#include "../../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser_common.h"
#include "../../../generated/shared/texture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void snj_browser_add_launcher_jsfunctions(cBrowserPS4* brwser);
extern "C" void snj_browser_delete();
extern "C" void snj_browser_directx_delete(SNJ_BROWSER_DIRECTX* dx);
extern "C" void snj_browser_directx_draw(SNJ_BROWSER_DIRECTX* dx, int x, int y, int vw, int vh, void* rndtgt, float scale);
extern "C" void snj_browser_draw();
extern "C" void snj_browser_event_add_command_set_url(const char* url);
extern "C" int snj_browser_jsex_init();
extern "C" void snj_browser_system_errexit();
extern "C" int snj_browser_system_get_error_category(int typ, int knd);
extern "C" void snj_browser_system_goto_errorpage(int knd);
extern "C" void snj_browser_system_imeexit(const char* resstr, int reslen);
extern "C" void snj_browser_system_jsdexit(int ret, char* iptres);
extern "C" int snj_browser_system_pause(unsigned int flg);
extern "C" int snj_browser_system_set_errorpage(int knd, const char* url);
extern "C" int snj_browser_system_set_startpage(const char* url);

static int s_sclsiz[5] = {
    50,
    80,
    100,
    120,
    150,
};

const char* cBrowserPS4::mUserAgentTable[2][2] = {
    {"DDON-Viewer-GAME-PS4-HD/1.2", "DDON-Viewer-LAUNCHER-PS4-HD/1.2"},
    {"DDON-Viewer-GAME-PS4-SD/1.2", "DDON-Viewer-LAUNCHER-PS4-SD/1.2"},
};

MtObject* cBrowserPS4::MyDTI::newInstance() const {
    return new (16u) cBrowserPS4;
}

void* cBrowserPS4::operator new(size_t sz, u32 align) {
    return cBrowserPS4::getAllocator()->memAlloc(sz, align, cBrowserPS4::DTI.getID());
}

cBrowserPS4::cBrowserPS4() : mVeclocityCtr(0.0f), mVeclocityRate(0.0f), mValidDevice(VALID_DEVICE_PAD), mKeepJSString(10u) {
    m_brwtsk = new (16u) cBrowserApplicationTask(this);
    m_pRenderDevice = new (16u) cBrowserRenderDevicePS4();
    ::snj_browser_jsex_init();
    ::snj_browser_add_launcher_jsfunctions(this);
    reset_member();
}

__attribute__((noinline)) cBrowserPS4::~cBrowserPS4() {
    DDON_STUB("cBrowserPS4::~cBrowserPS4")
    /* stub */
}

void cBrowserPS4::finalize() {
    // Approximate from the ELF
    m_brwtsk->finalize();
    snj_browser_delete();
    snj_browser_directx_delete(&m_dx);
    m_pRenderDevice->finalize();
    m_dev.SetFragmentShader = nullptr;
    m_dev.SetVertexShader = nullptr;
    m_dev.ReleaseFragmentShader = nullptr;
    m_dev.ReleaseVertexShader = nullptr;
    m_dev.CreateFragmentShader = nullptr;
    m_dev.CreateVertexShader = nullptr;
    m_dev.ReleaseTexture = nullptr;
    m_dev.CreateTexture = nullptr;
    m_vel = 0.0f;
    m_accfrm = 0;
    m_texw = 0;
    m_texh = 0;
    m_dspw = 0;
    m_dsph = 0;
    m_dspx = 0;
    m_dspy = 0;
    m_ini = 0;
    m_flg = 0;
    m_memsiz = 0;
    m_memptr = nullptr;
    m_dx.port_handle = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 468) = 0;
    m_dx.vtxdcl = nullptr;
    m_dx.pixshd = nullptr;
    m_dx.vtxshd = nullptr;
    m_dx.tex = nullptr;
    m_dx.dev = nullptr;
    m_dx.tw = 0;
    m_dx.th = 0;
}

__attribute__((weak)) int cBrowserPS4::initialize(void* memptr, size_t memsiz, int x, int y, int vw, int vh, int tw, int th, unsigned int flg, int(*imeprcini)(const void*), void(*imeprcmov)(), void(*imeprcdrw)(), int(*errprcini)(int, int), void(*errprcmov)(), void(*errprcdrw)(), int(*jsdprcini)(const void*), void(*jsdprcmov)(), void(*jsdprcdrw)()) {
    DDON_STUB("cBrowserPS4::initialize")
    return {};
}

void cBrowserPS4::set_url(const char* url) {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_set_startpage(url);
}

void cBrowserPS4::set_error_url(int knd, const char* url) {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_set_errorpage(knd, url);
}

void cBrowserPS4::ime_exit(const char* str) {
    if (m_ini == 0) {
        return;
    }
    if (str != nullptr) {
        snj_browser_system_imeexit(str, static_cast<int>(static_cast<unsigned int>(strlen(str))));
    } else {
        snj_browser_system_imeexit(static_cast<const char*>(nullptr), 0);
    }
}

void cBrowserPS4::err_exit() {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_errexit();
}

void cBrowserPS4::jsd_exit(int ret, char* iptres) {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_jsdexit(ret, iptres);
}

__attribute__((weak)) void cBrowserPS4::move(const bool isControl, const bool isDispCursor) {
    DDON_STUB("cBrowserPS4::move")
    /* stub */
}

u32 cBrowserPS4::checkValidDevice() {
    if (mValidDevice == 1) {
        if (checkInputMouse()) {
            mValidDevice = 0;
            return 0;
        }
    } else {
        if (mValidDevice == 0) {
            if ((sPad::mpInstance)->sPad::isActive()) {
                if ((sPad::mpInstance)->mPad[0].Data.On != 0) {
                    mValidDevice = 1;
                    return 1;
                }
            }
            return 0;
        }
    }
    return mValidDevice;
}

bool cBrowserPS4::checkInputMouse() {
    sMouse::TYPE mouse_type = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
    if (sMouse::getInstance()->isActive()) {
        u64 t0 = sMouse::getInstance()->mState[mouse_type].pos.xy;
        u64 t1 = sBrowser::getInstance()->mPos.xy;
        s32 t2 = sBrowser::getInstance()->mSize.w;
        f32 t3 = cGUIUtility::getScaleForDefaultResolution(1.0f);
        if (static_cast<int>(t0) >= static_cast<int>(t1)) {
            if (static_cast<int>(t1 + static_cast<int>(t3 * static_cast<float>(t2))) >= static_cast<int>(t0)) {
                if (static_cast<int>((t1 >> 32) + static_cast<int>(t3 * static_cast<float>(t2))) >= static_cast<int>(t0 >> 32)) {
                    if (static_cast<int>(t0 >> 32) >= static_cast<int>(t1 >> 32)) {
                        if (sMouse::getInstance()->mState[mouse_type].ax == 0) {
                            if (sMouse::getInstance()->mState[mouse_type].ay == 0) {
                                if (sMouse::getInstance()->mState[mouse_type].az == 0) {
                                    return (static_cast<sMouseExt*>(sMouse::getInstance())->mStateExt.on | sMouse::getInstance()->mState[mouse_type].on) != 0;
                                }
                            }
                        }
                        return true;
                    }
                }
            }
        }
        return false;
    } else {
        return false;
    }
}

void cBrowserPS4::draw() {
    if (m_ini == 0) {
        return;
    }
    int t0 = m_dspx;
    int t1 = m_dspy;
    int t2 = m_dspw;
    int t3 = m_dsph;
    snj_browser_directx_draw(&m_dx, t0, t1, t2, t3, static_cast<void*>(nullptr), cGUIUtility::getScaleForDefaultResolution(1.0f));
    snj_browser_draw();
    m_brwtsk->draw();
}

__attribute__((weak)) bool cBrowserPS4::setDrawBuffer(void* pDst, u32 pitch, u32 width, u32 height, u32 bpp) {
    DDON_STUB("cBrowserPS4::setDrawBuffer")
    return {};
}

void cBrowserPS4::pause_end() {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_pause(0u);
}

void cBrowserPS4::add_js_function(const char* fncnam, SNJ_BROWSER_JSFUNC fnc) {
    // workaround
    extern void t0(char*, SNJ_BROWSER_JSFUNC) __asm__("snj_browser_jsex_add_function");
    t0(const_cast<char*>(fncnam), fnc);
}

int cBrowserPS4::get_error_category(int typ, int knd) {
    return snj_browser_system_get_error_category(typ, knd);
}

int cBrowserPS4::get_error_flowtype(int typ, int knd) {
    if (m_ini != 0) {
        switch (static_cast<unsigned int>(snj_browser_system_get_error_category(typ, knd))) {
            case 0:
            {
                return 1;
            }
            case 1:
            {
                return 1;
            }
            case 2:
            {
                return 2;
            }
            case 3:
            {
                return 2;
            }
            case 4:
            {
                return 1;
            }
            case 5:
            {
                return 1;
            }
            case 6:
            {
                return 0;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

void cBrowserPS4::goto_error_page(int knd) {
    if (m_ini == 0) {
        return;
    }
    snj_browser_system_goto_errorpage(knd);
}

void cBrowserPS4::call_js_function(const char* pFunctionStr) {
    if (scePthreadMutexLock(&mKeepJSString.mCS.mCSection) != 0) {
        abort();
    }
    strncpy(&mKeepJSString.mpStringBuff[mKeepJSString.mIndex].mString[0], pFunctionStr, 126ul);
    u32 t0 = mKeepJSString.mIndex;
    cBrowserKeepString::stString* t1 = mKeepJSString.mpStringBuff;
    if ((t0 + 1u) >= mKeepJSString.mKeepMaxNum) {
        mKeepJSString.mIndex = 0;
    } else {
        mKeepJSString.mIndex = t0 + 1u;
    }
    if (scePthreadMutexUnlock(&mKeepJSString.mCS.mCSection) != 0) {
        abort();
    }
    if ((&t1[t0]) == nullptr) {
        return;
    }
    snj_browser_event_add_command_set_url(&t1[t0].mString[0]);
}

MtObject* cBrowserKeepString::MyDTI::newInstance() const {
    return new (16u) cBrowserKeepString;
}

cBrowserKeepString::~cBrowserKeepString() {
    finalize();
}

const MtDTI& cBrowserKeepString::getDTI() const {
    return cBrowserKeepString::DTI;
}

const MtDTI& cBrowserPS4::getDTI() const {
    return cBrowserPS4::DTI;
}

inline cBrowserPS4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBrowserPS4::MyDTI cBrowserPS4::DTI("cBrowserPS4", &::MtObject::DTI, 576ul, 0u, 0u);

inline cBrowserKeepString::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBrowserKeepString::MyDTI cBrowserKeepString::DTI("cBrowserKeepString", &::MtObject::DTI, 32ul, 0u, 0u);

