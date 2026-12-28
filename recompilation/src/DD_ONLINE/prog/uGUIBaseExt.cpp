// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIBaseExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBaseExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBaseExt::MyDTI uGUIBaseExt::DTI("uGUIBaseExt", &::uGUIBase::DTI, 2304ul, 0u, 1u);

inline uGUIBaseExtHud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBaseExtHud::MyDTI uGUIBaseExtHud::DTI("uGUIBaseExtHud", &::uGUIBaseExt::DTI, 2320ul, 0u, 1u);

inline uGUIBaseExtWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBaseExtWindow::MyDTI uGUIBaseExtWindow::DTI("uGUIBaseExtWindow", &::uGUIBaseExt::DTI, 2304ul, 0u, 1u);

MtObject* uGUIBaseExt::MyDTI::newInstance() const {
    return nullptr;
}

uGUIBaseExt::~uGUIBaseExt() {
    releaseResources();
}

void uGUIBaseExt::releaseResources() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    releaseGMD();
    if (mResources.size() != 0) {
        u32 v0_0 = mResources.size();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mResources.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<cResource*>(mResources.getBuffer()[static_cast<int>(i0_3)])->release();
                mResources.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                v1_0 = mResources.size();
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResources.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResources.mpArray));
    }
    mResources.mpArray = nullptr;
    mResources.mBufsiz = 0;
    mResources.mLength = 0;
}

void uGUIBaseExt::setAutoShow(bool isAutoShow) {
    mFlags.IsAutoShow = isAutoShow;
}

bool uGUIBaseExt::isShowable() const {
    if (isAttachedResource()) {
        return mUpdateMode != UPDATE_MODE_SHOW;
    } else {
        return false;
    }
}

bool uGUIBaseExt::isShow() const {
    if (isAttachedResource()) {
        return mUpdateMode == UPDATE_MODE_SHOW;
    } else {
        return false;
    }
}

bool uGUIBaseExt::show() {
    if (isAttachedResource()) {
        if (mUpdateMode != UPDATE_MODE_SHOW) {
            mUpdateMode = UPDATE_MODE_SHOW;
            onShow();
            return true;
        } else {
            return mUpdateMode == UPDATE_MODE_SHOW;
        }
    } else {
        return false;
    }
}

bool uGUIBaseExt::hide() {
    bool is_hide = isHide();
    if (!is_hide) {
        if (isAttachedResource()) {
            setUpdateMode(UPDATE_MODE_HIDE);
            is_hide = true;
        }
    }
    return is_hide;
}

void uGUIBaseExt::pauseInput(bool isPauseInput) {
    onPauseInput(isPauseInput);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2248) = static_cast<unsigned char>(static_cast<int>(static_cast<unsigned int>(isPauseInput) * 4) | ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2248)) & 251));
}

MT_CTSTR uGUIBaseExt::getLoadArcTagName(u32 arcIndex) const {
    return "";
}

bool uGUIBaseExt::isLoadArcKeep(u32 arcIndex) const {
    return false;
}

const nGUIBaseExt::ResInfo* uGUIBaseExt::getGuiResInfo() const {
    return nullptr;
}

t64 uGUIBaseExt::getGuiResUpdateTime() const {
    return 0;
}

const nGUIBaseExt::ResInfo* uGUIBaseExt::getGmdResInfo(u32 gmdResIndex) const {
    return nullptr;
}

u32 uGUIBaseExt::getGmdResNum() const {
    return 0;
}

const nGUIBaseExt::ResInfo* uGUIBaseExt::getResInfo(u32 resIndex) const {
    return nullptr;
}

u32 uGUIBaseExt::getResNum() const {
    return 0;
}

cResource* uGUIBaseExt::getRes(u32 resIndex) const {
    if (resIndex < mResources.mLength) {
        return static_cast<cResource*>(mResources.mpArray[resIndex]);
    } else {
        return nullptr;
    }
}

void uGUIBaseExt::setupAfterLoad() {
}

bool uGUIBaseExt::isDrawable() const {
    return true;
}

void uGUIBaseExt::onSetup() {
}

void uGUIBaseExt::onKill() {
}

void uGUIBaseExt::onMoveInput() {
}

void uGUIBaseExt::onMoveEvent() {
}

void uGUIBaseExt::onShow() {
}

void uGUIBaseExt::onHide() {
}

void uGUIBaseExt::onPauseInput(bool isPauseInput) {
}

void uGUIBaseExt::onPauseDraw(bool isPauseDraw) {
}

void uGUIBaseExt::onUpdateShow() {
}

void uGUIBaseExt::onUpdateHide() {
}

void uGUIBaseExt::onAfterUpdate() {
}

bool uGUIBaseExt::loadArchive() {
    const bool is_loading = uGUIBase::loadArchive();
    if (is_loading) {
        for (u32 i = 0; i < 5; i++) {
            const ARC_TAGID arc_tag_id = getArcTag(i);
            if (arc_tag_id == 0) {
                continue;
            }
            const u32 tag_load_state = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (tag_load_state == 2 || tag_load_state == 4 || tag_load_state == 5) {
                end();
                break;
            }
        }
    }
    return is_loading;
}

bool uGUIBaseExt::loadResource() {
    const nGUIBaseExt::ResInfo* t0 = getGuiResInfo();
    if (t0 != nullptr) {
        const MT_CTSTR t1 = t0->mSearchName;
        t64 t2 = getGuiResUpdateTime();
        if (mpGUIRes == nullptr) {
            u32 t3 = getArcTag(0u);
            if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t3, rArchiveListArray::convSearchId(t1), 129u, t2))) == nullptr) {
                mpGUIRes;
                return false;
            }
        }
    }
    u32 t4 = getGmdResNum();
    if (((t4 <= 3u) ? t4 : 4u) != 0) {
        unsigned int i0_3 = 0;
        for (const u32 gmd_res_num = (t4 <= 3u) ? t4 : 4u;;) {
            const nGUIBaseExt::ResInfo* t5 = getGmdResInfo(i0_3);
            if (t5 != nullptr) {
                if (!loadGMDarc(rArchiveListArray::convTagId(t5->mArcTagName), t5->mSearchName, i0_3)) {
                    return false;
                }
            }
            if ((i0_3 + 1u) < gmd_res_num) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    const u32 other_res_num = getResNum();
    if (other_res_num != 0) {
        for (unsigned int i3_3 = 0;;) {
            const nGUIBaseExt::ResInfo* t6 = getResInfo(i3_3);
            if (t6 != nullptr) {
                ARC_TAGID t7 = rArchiveListArray::convTagId(t6->mArcTagName);
                if (mResources.getBuffer()[static_cast<int>(i3_3)] == nullptr) {
                    cResource* t8 = uiCreateResource(t7, rArchiveListArray::convSearchId(t6->mSearchName), 129u, 0l);
                    mResources.getBuffer()[static_cast<int>(i3_3)] = static_cast<MtObject*>(t8);
                    if (mResources.getBuffer()[static_cast<int>(i3_3)] == nullptr) {
                        return false;
                    }
                }
            }
            if ((i3_3 + 1u) < other_res_num) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

void uGUIBaseExt::setup() {
    MT_CTSTR t0 = getLoadArcTagName(0u);
    if (t0 != nullptr) {
        ARC_TAGID t1 = rArchiveListArray::convTagId(t0);
        setArcTag(t1, isLoadArcKeep(0u), false);
    }
    MT_CTSTR t2 = getLoadArcTagName(1u);
    if (t2 != nullptr) {
        ARC_TAGID t3 = rArchiveListArray::convTagId(t2);
        setArcTag(t3, isLoadArcKeep(1u), false);
    }
    MT_CTSTR t4 = getLoadArcTagName(2u);
    if (t4 != nullptr) {
        ARC_TAGID t5 = rArchiveListArray::convTagId(t4);
        setArcTag(t5, isLoadArcKeep(2u), false);
    }
    MT_CTSTR t6 = getLoadArcTagName(3u);
    if (t6 != nullptr) {
        ARC_TAGID t7 = rArchiveListArray::convTagId(t6);
        setArcTag(t7, isLoadArcKeep(3u), false);
    }
    MT_CTSTR t8 = getLoadArcTagName(4u);
    if (t8 != nullptr) {
        ARC_TAGID t9 = rArchiveListArray::convTagId(t8);
        setArcTag(t9, isLoadArcKeep(4u), false);
    }
    u32 t10 = getResNum();
    if (t10 != 0) {
        mResources.resize(t10);
    }
    this->uGUIBase::setup();
    if ((mFlags.IsFirstSetup & 1u) != 0) {
        onSetup();
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2248) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2248)) & 254;
    }
    if (isEndLoadResource()) {
        setupAfterLoad();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBaseExt::updateMain);
        if ((mFlags.IsAutoShow & 1u) != 0) {
            if (mUpdateMode != UPDATE_MODE_SHOW) {
                mUpdateMode = UPDATE_MODE_SHOW;
                onShow();
                return;
            }
        }
    }
}

void uGUIBaseExt::updateMain() {
    if (mUpdateMode == UPDATE_MODE_HIDE) {
        onUpdateHide();
    } else if (mUpdateMode == UPDATE_MODE_SHOW) {
        onUpdateShow();
    }
    onAfterUpdate();
    const bool is_draw = mUpdateMode != UPDATE_MODE_NONE && !mFlags.IsPauseDraw && isDrawable();
    setDraw(is_draw);
}

void uGUIBaseExt::kill() {
    this->uGUIBase::kill();
    releaseResources();
    onKill();
}

void uGUIBaseExt::moveInput() {
    if ((mBaseF & 64u) == 0) {
        return;
    }
    if (!isWindowActive()) {
        return;
    }
    if ((mFlags.IsPauseInput & 1u) != 0) {
        return;
    }
    if (!isAttachedResource()) {
        return;
    }
    if (mUpdateMode != UPDATE_MODE_SHOW) {
        return;
    }
    onMoveInput();
}

void uGUIBaseExt::moveEvent() {
    if ((mBaseF & 64u) == 0) {
        return;
    }
    if (!isWindowActive()) {
        return;
    }
    if ((mFlags.IsPauseInput & 1u) != 0) {
        return;
    }
    if (!isAttachedResource()) {
        return;
    }
    if (mUpdateMode != UPDATE_MODE_SHOW) {
        return;
    }
    onMoveEvent();
}

MtObject* uGUIBaseExtHud::MyDTI::newInstance() const {
    return nullptr;
}

uGUIBaseExtHud::uGUIBaseExtHud() : uGUIBaseExt(0, false), mAlpha(0.0f), mIsDrawable(false) {
    orBaseF(BASEF_HUD);
}

uGUIBaseExtHud::~uGUIBaseExtHud() {
}

void uGUIBaseExtHud::onSetupAfterLoad() {
}

void uGUIBaseExtHud::onShow() {
    cGUIInstNull* const inst_null_design = getInstNullDesign();
    cGUIUtility::setColorScale(inst_null_design, MtVector4(1.0f));
    setVisibleState(true);
}

void uGUIBaseExtHud::onHide() {
    mAlpha = 1.0f;
}

void uGUIBaseExtHud::onUpdateHide() {
    if (mAlpha > 0.0f) {
        f32 alpha = mAlpha * 0.6f;
        if (alpha < 0.1f) {
            cGUIInstNull* t0 = mpInstNullBase;
            if (t0 != nullptr) {
                t0->setVisible(false);
                t0->setExecute(false);
            }
            mIsDrawable = false;
            alpha = 0.0f;
        } else {
            cGUIInstNull* const inst_null_design = mpInstNullDesign;
            MtVector4 t1;
            t1.x = 1.0f;
            t1.y = 1.0f;
            t1.z = 1.0f;
            t1.w = alpha;
            if (inst_null_design != nullptr) {
                inst_null_design->setColorScale(t1);
            }
        }
        mAlpha = alpha;
    }
}

bool uGUIBaseExtHud::isDrawable() const {
    return mIsDrawable && (static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 1u) == 0;
}

void uGUIBaseExtHud::setupAfterLoad() {
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    onSetupAfterLoad();
    cGUIInstNull* t0 = getInstNull();
    if (t0 != nullptr) {
        t0->setVisible(false);
        t0->setExecute(false);
    }
    mIsDrawable = false;
}

MtObject* uGUIBaseExtWindow::MyDTI::newInstance() const {
    return nullptr;
}

uGUIBaseExtWindow::uGUIBaseExtWindow(u32 initFlags, bool isChatSubMenu) : uGUIBaseExt(initFlags, isChatSubMenu) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
}

uGUIBaseExtWindow::~uGUIBaseExtWindow() {
}

const MtDTI& uGUIBaseExt::getDTI() const {
    return uGUIBaseExt::DTI;
}

const MtDTI& uGUIBaseExtHud::getDTI() const {
    return uGUIBaseExtHud::DTI;
}

const MtDTI& uGUIBaseExtWindow::getDTI() const {
    return uGUIBaseExtWindow::DTI;
}

template MtTypedArray<cResource>::~MtTypedArray();

