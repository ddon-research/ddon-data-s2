// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sBrowser.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "Browser/cBrowserPS4_h.h"
#include "../../XFramework/cDraw.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/nDrawBuffer.h"
#include "../../XFramework/nDrawRasterizerState.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../XFramework/nDrawVertexBuffer.h"
#include "../../XFramework/rGUIFont.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser.h"
#include "../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser_common.h"
#include "../../generated/shared/texture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void elf_v_ZdlPv(void*) __asm__("_ZdlPv");

cBrowserRequest::~cBrowserRequest() {
    // Approximate from the ELF
}

const MtDTI& sBrowser::getDTI() const {
    return sBrowser::DTI;
}

void* sBrowser::operator new(size_t sz, u32 align) {
    return sBrowser::getAllocator()->memAlloc(sz, align, sBrowser::DTI.getID());
}

sBrowser::sBrowser() {
    DDON_STUB("sBrowser::sBrowser")
    /* stub */
}

__attribute__((noinline)) sBrowser::~sBrowser() {
    DDON_STUB("sBrowser::~sBrowser")
    /* stub */
}

__attribute__((weak)) void sBrowser::exec() {
    DDON_STUB("sBrowser::exec")
    /* stub */
}

__attribute__((weak)) void sBrowser::close() {
    DDON_STUB("sBrowser::close")
    /* stub */
}

__attribute__((weak)) void sBrowser::restart() {
    DDON_STUB("sBrowser::restart")
    /* stub */
}

void sBrowser::begin() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isBrowserInputEnable()) {
        return;
    }
    mIsInputEnableMenu = true;
}

__attribute__((weak)) void sBrowser::move() {
    DDON_STUB("sBrowser::move")
    /* stub */
}

__attribute__((weak)) void sBrowser::feedbackorder() {
}

__attribute__((weak)) void sBrowser::draw() {
    DDON_STUB("sBrowser::draw")
    /* stub */
}

__attribute__((weak)) void sBrowser::draw2(cDraw* pDraw, u32 param) {
    DDON_STUB("sBrowser::draw2")
    /* stub */
}

__attribute__((weak)) void sBrowser::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) void sBrowser::callJSFunction(MT_CTSTR func_str) {
    DDON_STUB("sBrowser::callJSFunction")
    /* stub */
}

bool sBrowser::isBusy() {
    if (mRequest.mLength == 0) {
        return mBrowserStatus != 3;
    } else {
        return true;
    }
}

__attribute__((weak)) int sBrowser::setupIMECore(const void* p) {
    DDON_STUB("sBrowser::setupIMECore")
    return {};
}

__attribute__((weak)) void sBrowser::moveIMECore() {
    // Approximate from the ELF
    if (!sKeyboardInterface::getInstance()->isBusy()) {
        memset(static_cast<void*>(&mOutputText_utf8[0]), 0, 6144ul);
        snprintf(reinterpret_cast<char*>(&mOutputText_utf8[0]), 6144ul, "%s", &sKeyboardInterface::getInstance()->mOutputText_utf8[0]);
        mOutputText_utf8Length = static_cast<unsigned int>(strlen(reinterpret_cast<const char*>(&mOutputText_utf8[0])));
        memset(static_cast<void*>(&mOutputText_sjis[0]), 0, 2048ul);
        MtCharset::convertUTF8toSJIS(&sKeyboardInterface::getInstance()->mOutputText_utf8[0], -1, reinterpret_cast<char*>(&mOutputText_sjis[0]), 2048);
        mOutputText_sjisLength = static_cast<unsigned int>(strlen(reinterpret_cast<const char*>(&mOutputText_sjis[0])));
        if (static_cast<const void*>(&mOutputText_sjis[0]) != static_cast<const void*>(mOutputText.ptr())) {
            if (mOutputText.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mOutputText.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mOutputText.value));
                    mOutputText.value = nullptr;
                    size_t t1 = strlen(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                        mOutputText.value = static_cast<MtString::STRING*>(t2);
                        mOutputText.value->ref = 1;
                        mOutputText.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mOutputText.value->str), reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                        getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    } else {
                        mOutputText.value = nullptr;
                        getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    }
                } else {
                    mOutputText.value = nullptr;
                    size_t t1 = strlen(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                        mOutputText.value = static_cast<MtString::STRING*>(t2);
                        mOutputText.value->ref = 1;
                        mOutputText.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mOutputText.value->str), reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                        getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    } else {
                        mOutputText.value = nullptr;
                        getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    }
                }
            } else {
                size_t t1 = strlen(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                if (static_cast<unsigned int>(t1) != 0) {
                    void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                    mOutputText.value = static_cast<MtString::STRING*>(t2);
                    mOutputText.value->ref = 1;
                    mOutputText.value->length = static_cast<unsigned int>(t1);
                    strcpy(reinterpret_cast<char*>(mOutputText.value->str), reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                    getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                } else {
                    mOutputText.value = nullptr;
                    getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
                }
            }
        } else {
            getBrowser()->ime_exit(reinterpret_cast<const char*>(&mOutputText_sjis[0]));
        }
    }
}

__attribute__((weak)) void sBrowser::setCursorPos(const MtPoint pos) {
    DDON_STUB("sBrowser::setCursorPos")
    /* stub */
}

__attribute__((weak)) bool sBrowser::loadFontData() {
    DDON_STUB("sBrowser::loadFontData")
    return {};
}

void sBrowser::releaseFontData() {
    // Approximate from the ELF
    if (mpBrowserFont[0] != nullptr) {
        elf_v_ZdlPv(mpBrowserFont[0]);
    }
    mpBrowserFont[0] = nullptr;
    MtMemory::mpAllocatorType[6]->memFree(mpBrowserFontBinary[0]);
    mpBrowserFontBinary[0] = nullptr;
    if (mpBrowserFont[1] != nullptr) {
        elf_v_ZdlPv(mpBrowserFont[1]);
    }
    mpBrowserFont[1] = nullptr;
    MtMemory::mpAllocatorType[6]->memFree(mpBrowserFontBinary[1]);
    mpBrowserFontBinary[1] = nullptr;
    if (mprGUIFont == nullptr) {
        return;
    }
    mprGUIFont->release();
    mprGUIFont = nullptr;
}

void sBrowser::setPut1Code(SNJ_BROWSER_BITMAP* dstbmp, int dstx, int dsty, int dstdrww, int dstdrwh, unsigned short cod, unsigned int col, const SNJ_BROWSER_RECT* clp, const SNJ_BROWSER_FONTINFO* fntinf, int* pResult) {
    *pResult = sBrowser::getInstance()->mIsSNJFontDisp;
}

void sBrowser::setJSCallback_jumpSetSizeByType(MtObject* pThis, sBrowser::JSCallback_jumpSetSizeByType pFunc) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpJSCallback_jumpSetSizeByType_this = pThis;
    mJSCallback_jumpSetSizeByType = pFunc;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sBrowser::callJSCallback_jumpSetSizeByType(s32& Width, s32& Height, MT_CTSTR TypeName, MT_CTSTR Url) {
    DDON_STUB("sBrowser::callJSCallback_jumpSetSizeByType")
    /* stub */
}

__attribute__((weak)) void sBrowser::callJSCallback_jumpSetSize(s32& Width, s32& Height, MT_CTSTR Url) {
    DDON_STUB("sBrowser::callJSCallback_jumpSetSize")
    /* stub */
}

__attribute__((weak)) void sBrowser::callJSCallback_jumpSetPos(s32& PosX, s32& PosY, MT_CTSTR Url) {
    DDON_STUB("sBrowser::callJSCallback_jumpSetPos")
    /* stub */
}

void sBrowser::setJSCallback_jumpSetPosSize(MtObject* pThis, sBrowser::JSCallback_jumpSetPosSize pFunc) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpJSCallback_jumpSetPosSize_this = pThis;
    mJSCallback_jumpSetPosSize = pFunc;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sBrowser::resetJSCallback_jumpSetPosSize() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpJSCallback_jumpSetPosSize_this = nullptr;
    mJSCallback_jumpSetPosSize = static_cast<sBrowser::JSCallback_jumpSetPosSize>(0);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sBrowser::callJSCallback_jumpSetPosSize(s32& PosX, s32& PosY, s32& Width, s32& Height, MT_CTSTR Url) {
    DDON_STUB("sBrowser::callJSCallback_jumpSetPosSize")
    /* stub */
}

__attribute__((weak)) bool sBrowser::getBrowserSizeFromType(MT_CTSTR TypeName, MtSize& Size) {
    DDON_STUB("sBrowser::getBrowserSizeFromType")
    return {};
}

__attribute__((weak)) void sBrowser::execCore() {
    DDON_STUB("sBrowser::execCore")
    /* stub */
}

__attribute__((weak)) void sBrowser::closeCore() {
    DDON_STUB("sBrowser::closeCore")
    /* stub */
}

int sBrowser::setupIME(const void* p) {
    sBrowser::getInstance()->setupIMECore(p);
    return 1;
}

void sBrowser::moveIME() {
    sBrowser::getInstance()->moveIMECore();
}

__attribute__((weak)) void sBrowser::drawIME() {
}

int sBrowser::setupError(int type, int kind) {
    sBrowser* t0 = sBrowser::getInstance();
    t0->mErrorType = type;
    t0->mErrorKind = kind;
    t0->mErrorCategory = t0->getBrowser()->get_error_category(type, kind);
    int t1 = t0->getBrowser()->get_error_flowtype(t0->getErrorType(), t0->getErrorKind());
    t0->mErrorFlowType = t1;
    if (t1 == 0) {
        t0->getBrowser()->err_exit();
    }
    return 1;
}

void sBrowser::moveError() {
    sBrowser* t0 = sBrowser::getInstance();
    if (t0->getErrorFlowType() != 0) {
        if (t0->getErrorFlowType() == 1) {
            t0->getBrowser()->err_exit();
        } else {
            if (t0->getErrorFlowType() == 2) {
                t0->getBrowser()->err_exit();
                t0->getBrowser()->goto_error_page(0);
            }
        }
    } else {
        t0->getBrowser()->err_exit();
    }
}

__attribute__((weak)) void sBrowser::drawError() {
}

int sBrowser::setupJSD(const void* p) {
    sBrowser::getInstance()->getBrowser()->jsd_exit(0, static_cast<char*>(nullptr));
    return 1;
}

__attribute__((weak)) void sBrowser::moveJSD() {
}

__attribute__((weak)) void sBrowser::drawJSD() {
}

sBrowser* sBrowser::mpInstance;

inline sBrowser::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBrowser::MyDTI sBrowser::DTI("sBrowser", &::cSystem::DTI, 43496ul, 0u, 0u);

__attribute__((weak)) MtObject* sBrowser::MyDTI::newInstance() const {
    DDON_STUB("sBrowser::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cBrowserRequest>::~MtTypedArray();

