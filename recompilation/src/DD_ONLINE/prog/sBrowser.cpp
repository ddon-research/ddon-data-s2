// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIFont.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sRender.h"
#include "../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser.h"
#include "../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser_common.h"
#include "../../generated/shared/texture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceVideoOutCursorDisable(int32_t, int32_t);
extern "C" void snj_browser_cursor_set_pos(int x, int y);

cBrowserRequest::~cBrowserRequest() {
}

const MtDTI& sBrowser::getDTI() const {
    return sBrowser::DTI;
}

void* sBrowser::operator new(size_t sz, u32 align) {
    return sBrowser::getAllocator()->memAlloc(sz, align, sBrowser::DTI.getID());
}

sBrowser::~sBrowser() {
    close();
    if (mpFontVertex != nullptr) {
        mpFontVertex->release();
        mpFontVertex = nullptr;
    }
    mRequest.deleteAll(true);
    closeCore();
    releaseFontData();
    if (mArcTichet != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTichet);
        mArcTichet = sArchiveManager::INVALID_TICKET;
    }
    mpRSS->release();
    if (mpBuffer != nullptr) {
        getAllocator()->memFree(mpBuffer);
        mpBuffer = nullptr;
    }
}

void sBrowser::exec() {
    lock();
    cBrowserRequest* pReq = new cBrowserRequest(BROWSER_REQ_EXEC, BROWSER_STATUS_REQ_EXEC);
    if (pReq != nullptr) {
        mRequest.add(pReq);
    }
    unlock();
}

void sBrowser::close() {
    lock();
    cBrowserRequest* pReq = new cBrowserRequest(BROWSER_REQ_CLOSE, BROWSER_STATUS_REQ_CLOSE);
    if (pReq != nullptr) {
        mRequest.add(pReq);
    }
    setTextureAccessEnable(false);
    unlock();
}

void sBrowser::restart() {
    lock();
    cBrowserRequest* pReq = new cBrowserRequest(BROWSER_REQ_RESTART, BROWSER_STATUS_REQ_RESTART);
    if (pReq != nullptr) {
        mRequest.add(pReq);
    }
    unlock();
}

void sBrowser::begin() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isBrowserInputEnable()) {
        return;
    }
    mIsInputEnableMenu = true;
}

void sBrowser::move() {
    lock();
    cBrowserRequest* pReq = nullptr;
    mBrowserRequest = BROWSER_REQ_NONE;
    if (mRequest.length() != 0) {
        pReq = mRequest[0];
        mBrowserRequest = pReq->getRequest();
        if (mBrowserRequest == BROWSER_REQ_CALL_JS_FUNC) {
            if (mpBrowser != nullptr && pReq != nullptr) {
                mpBrowser->call_js_function(pReq->mString.ptr());
            }
        }
    }
    switch (mRno) {
    case BROWSER_RNO_IDLE:
        mBrowserStatus = BROWSER_STATUS_CLOSE;
        if (mBrowserRequest == BROWSER_REQ_EXEC || mBrowserRequest == BROWSER_REQ_RESTART) {
            execCore();
            mBrowserStatus = BROWSER_STATUS_EXEC;
            mRno = BROWSER_RNO_MOVE;
        }
        break;
    case BROWSER_RNO_MOVE:
    case BROWSER_RNO_FEEDBACK:
        mBrowserStatus = BROWSER_STATUS_EXEC;
        if (mpBrowser != nullptr) {
            bool is_input_enable = mIsInputEnableMenu && mIsInputEnable;
            mpBrowser->move(is_input_enable, mIsCursorDraw);
            setDrawBufferAlpha();
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isDispBrowser()) {
            setPos(static_cast<sGUIExt*>(sGUI::getInstance())->getBrowserDispPos());
        }
        switch (mBrowserRequest) {
        case BROWSER_REQ_CLOSE:
            closeCore();
            mBrowserStatus = BROWSER_STATUS_CLOSE;
            mRno = BROWSER_RNO_IDLE;
            break;
        case BROWSER_REQ_RESTART:
            closeCore();
            mBrowserStatus = BROWSER_STATUS_CLOSE;
            mRno = BROWSER_RNO_RESTART;
            break;
        }
        break;
    case BROWSER_RNO_RESTART:
        execCore();
        mBrowserStatus = BROWSER_STATUS_EXEC;
        mRno = BROWSER_RNO_MOVE;
        break;
    }
    if (pReq != nullptr) {
        mRequest.erase(pReq);
    }
    mBrowserRequest = BROWSER_REQ_NONE;
    mIsInputEnableMenu = static_cast<sGUIExt*>(sGUI::getInstance())->isBrowserInputEnable();
    unlock();
}

void sBrowser::feedbackorder() {
}

void sBrowser::draw() {
    if (mIsCursorDraw) {
        if (mpBrowser != nullptr) {
            mpBrowser->draw();
        }
    } else {
        sceVideoOutCursorDisable(sRender::getInstance()->mVideoOutHandle, 0);
    }
}

void sBrowser::draw2(cDraw* pDraw, u32 param) {
    if (mpBrowser == nullptr) {
        return;
    }
    if (pDraw->mContext.drawmode != 1) {
        return;
    }
    if (mpDrawTexture == nullptr || !mIsDraw) {
        return;
    }
    pDraw->setDrawPass(nDraw::PASS_SCREEN, false);
    pDraw->setDrawPriority(mDrawPrioBase);
    pDraw->setTechnique(0x9e494b58, 1, 0);
    pDraw->setInputLayout(0xb65d6076, 0);
    pDraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    pDraw->setBlendState(0x4d2c8185, MtColor::White);
    pDraw->setDepthStencilState(0xeab421b8, 0);
    pDraw->setTexture(0x0af34338, mpDrawTexture);
    pDraw->setRasterizerState(0x490b91c1);
    pDraw->beginDraw();
    VERTEX* pVtx = static_cast<VERTEX*>(pDraw->drawUP(6, sizeof(VERTEX)));
    if (pVtx != nullptr) {
        pVtx[0].x = pVtx[2].x = pVtx[4].x = static_cast<f32>(mPos.x) / 1280.0f * 2.0f - 1.0f;
        pVtx[1].x = pVtx[3].x = pVtx[5].x = (static_cast<f32>(mPos.x) + static_cast<f32>(mSize.w)) / 1280.0f * 2.0f - 1.0f;
        pVtx[0].y = pVtx[1].y = pVtx[3].y = static_cast<f32>(mPos.y) / 720.0f * -2.0f + 1.0f;
        pVtx[2].y = pVtx[4].y = pVtx[5].y = (static_cast<f32>(mPos.y) + static_cast<f32>(mSize.h)) / 720.0f * -2.0f + 1.0f;
        pVtx[0].u = pVtx[2].u = pVtx[4].u = 0.0f;
        pVtx[1].u = pVtx[3].u = pVtx[5].u = 1.0f;
        pVtx[0].v = pVtx[1].v = pVtx[3].v = 0.0f;
        pVtx[2].v = pVtx[4].v = pVtx[5].v = 1.0f;
        pVtx[0].color = pVtx[1].color = pVtx[2].color = pVtx[3].color = pVtx[4].color = pVtx[5].color = 0xFFFFFFFF;
    }
    pDraw->endDraw();
}

void sBrowser::createProperty(MtPropertyList& s) {
}

void sBrowser::callJSFunction(MT_CTSTR func_str) {
    lock();
    cBrowserRequest* pReq = new cBrowserRequest(BROWSER_REQ_CALL_JS_FUNC, BROWSER_STATUS_REQ_CALL_JS_FUNC);
    pReq->getStringParam().format("javascript:%s", func_str);
    if (pReq != nullptr) {
        mRequest.add(pReq);
    }
    unlock();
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

void sBrowser::moveIMECore() {
    if (sKeyboardInterface::getInstance()->isBusy()) {
        return;
    }
    memset(mOutputText_utf8, 0, sizeof(mOutputText_utf8));
    snprintf(reinterpret_cast<char*>(mOutputText_utf8), sizeof(mOutputText_utf8), "%s", sKeyboardInterface::getInstance()->getResultText());
    mOutputText_utf8Length = strlen(reinterpret_cast<char*>(mOutputText_utf8));
    memset(mOutputText_sjis, 0, sizeof(mOutputText_sjis));
    MtCharset::convertUTF8toSJIS(sKeyboardInterface::getInstance()->getResultText(), -1, reinterpret_cast<char*>(mOutputText_sjis), sizeof(mOutputText_sjis));
    mOutputText_sjisLength = strlen(reinterpret_cast<char*>(mOutputText_sjis));
    mOutputText.copy(reinterpret_cast<char*>(mOutputText_sjis));
    getBrowser()->ime_exit(reinterpret_cast<char*>(mOutputText_sjis));
}

void sBrowser::setCursorPos(const MtPoint pos) {
    snj_browser_cursor_set_pos(pos.x, pos.y);
}

bool sBrowser::loadFontData() {
    const MT_CTSTR font_data[2][2] = {
        {"browser_font_ps4", "RES_ID_FONTJPN00_DDS"},
        {"browser_font_ps4", "RES_ID_FONTJPN01_DDS"},
    };
    for (u32 i = 0; i < 2; i++) {
        mprBrowserFont[i] = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(font_data[i][0], font_data[i][1], 1, false));
        if (mprBrowserFont[i] != nullptr) {
            nDraw::MAPPED_TEXTURE lr = mprBrowserFont[i]->getHandle()->map(0, nDraw::MAP_READ, nullptr);
            u16* psrc = static_cast<u16*>(lr.pdata);
            const u32 buffer_size = mprBrowserFont[i]->getSize();
            mpBrowserFontBinary[i] = MtMemory::getAllocator(6)->memAlloc(buffer_size, 256);
            memcpy(mpBrowserFontBinary[i], psrc, buffer_size);
            mprBrowserFont[i]->getHandle()->unmap(0);
            sce::Gnm::Texture* ptex = new sce::Gnm::Texture();
            ptex->setWidthMinus1(mprBrowserFont[i]->getWidth() - 1);
            ptex->setHeightMinus1(mprBrowserFont[i]->getHeight() - 1);
            ptex->setPitchMinus1(mprBrowserFont[i]->getWidth() * 2 - 1);
            ptex->setBaseAddress(mpBrowserFontBinary[i]);
            mBrowserFontDataSize[i] = buffer_size;
            mpBrowserFont[i] = ptex;
        }
    }
    mprGUIFont = static_cast<rGUIFont*>(sArchiveManager::getInstance()->createRes("browser_font_ps4", "RES_ID_DDO_FONT_JPN_GFD", 1, false));
    return true;
}

void sBrowser::releaseFontData() {
    if (mpBrowserFont[0] != nullptr) {
        ::operator delete(mpBrowserFont[0]);
    }
    mpBrowserFont[0] = nullptr;
    MtMemory::mpAllocatorType[6]->memFree(mpBrowserFontBinary[0]);
    mpBrowserFontBinary[0] = nullptr;
    if (mpBrowserFont[1] != nullptr) {
        ::operator delete(mpBrowserFont[1]);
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

void sBrowser::callJSCallback_jumpSetSizeByType(s32& Width, s32& Height, MT_CTSTR TypeName, MT_CTSTR Url) {
    lock();
    if (mJSCallback_jumpSetSizeByType != nullptr && mpJSCallback_jumpSetSizeByType_this != nullptr) {
        (mpJSCallback_jumpSetSizeByType_this->*mJSCallback_jumpSetSizeByType)(Width, Height, TypeName, Url);
    }
    unlock();
}

void sBrowser::callJSCallback_jumpSetSize(s32& Width, s32& Height, MT_CTSTR Url) {
    lock();
    if (mJSCallback_jumpSetSize != nullptr && mpJSCallback_jumpSetSize_this != nullptr) {
        (mpJSCallback_jumpSetSize_this->*mJSCallback_jumpSetSize)(Width, Height, Url);
    }
    unlock();
}

void sBrowser::callJSCallback_jumpSetPos(s32& PosX, s32& PosY, MT_CTSTR Url) {
    lock();
    if (mJSCallback_jumpSetPos != nullptr && mpJSCallback_jumpSetPos_this != nullptr) {
        (mpJSCallback_jumpSetPos_this->*mJSCallback_jumpSetPos)(PosX, PosY, Url);
    }
    unlock();
}

void sBrowser::setJSCallback_jumpSetPosSize(MtObject* pThis, sBrowser::JSCallback_jumpSetPosSize pFunc) {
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

void sBrowser::callJSCallback_jumpSetPosSize(s32& PosX, s32& PosY, s32& Width, s32& Height, MT_CTSTR Url) {
    lock();
    if (mJSCallback_jumpSetPosSize != nullptr && mpJSCallback_jumpSetPosSize_this != nullptr) {
        (mpJSCallback_jumpSetPosSize_this->*mJSCallback_jumpSetPosSize)(PosX, PosY, Width, Height, Url);
    }
    unlock();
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

void sBrowser::drawIME() {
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

void sBrowser::drawError() {
}

int sBrowser::setupJSD(const void* p) {
    sBrowser::getInstance()->getBrowser()->jsd_exit(0, static_cast<char*>(nullptr));
    return 1;
}

void sBrowser::moveJSD() {
}

void sBrowser::drawJSD() {
}

sBrowser* sBrowser::mpInstance;

inline sBrowser::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBrowser::MyDTI sBrowser::DTI("sBrowser", &::cSystem::DTI, 43496ul, 0u, 0u);

MtObject* sBrowser::MyDTI::newInstance() const {
    return new (16u) sBrowser;
}

template MtTypedArray<cBrowserRequest>::~MtTypedArray();

