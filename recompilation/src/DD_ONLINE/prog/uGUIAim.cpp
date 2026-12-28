// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIAim.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpJob02.h"
#include "cpJob03.h"
#include "cpJob06.h"
#include "cpJob08.h"
#include "cpLockOnTargetManager.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIAim.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sRender.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void GUIAIM_TARGET_MARKER_SAFE_END(u32& targetMarkerId);

static const f32 MAGIC_BOW_SIGHT_COLORS1[3][4] = {
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1.656566p-1f, 0x1p+0f, 0x1.737374p-1f, 0x1p+0f},
};

static const f32 MAGIC_BOW_SIGHT_COLORS2[3][4] = {
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1.656566p-1f, 0x1p+0f, 0x1.737374p-1f, 0x1p+0f},
};

static const f32 DEFAULT_COLOR[4] = {
    0x1p+0f,
    0x1p+0f,
    0x1p+0f,
    0x1p+0f,
};

static const f32 MAGIC_BOW_MARKER_COLORS[3][4] = {
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1.656566p-1f, 0x1p+0f, 0x1.737374p-1f, 0x1p+0f},
};

static const f32 MAGIC_MARKER_COLORS[3][4] = {
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1.656566p-1f, 0x1p+0f, 0x1.737374p-1f, 0x1p+0f},
};

static const u32 ElementArcherMarkerSeqIds[3][3] = {
    {1000002, 1000006, 1000003},
    {2, 1, 3},
    {1000004, 1000007, 1000005},
};

static const u32 MagicMarkerSeqIds[3] = {
    2,
    1,
    3,
};

static const u32 SeekerMarkerSeqIds[3] = {
    2,
    1,
    0,
};

inline uGUIAim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAim::MyDTI uGUIAim::DTI("uGUIAim", &::uGUIBase::DTI, 3456ul, 0u, 0u);

MtObject* uGUIAim::MyDTI::newInstance() const {
    return new (16u) uGUIAim;
}

void* uGUIAim::operator new(size_t sz, u32 align) {
    return uGUIAim::getAllocator()->memAlloc(sz, align, uGUIAim::DTI.getID());
}

uGUIAim::~uGUIAim() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIAim::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_AIM_GUI"), 129u, 1458892618l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIAim::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7), true);
    setPlay(true);
    getCastInstance(mData.mpINST_Null, 2);
    getCastInstance(mData.mpINST_Null_all, 3);
    getCastInstance(mData.mpINST_fix_gauge00, 4);
    getCastObject(mData.mpOBJ_fix_gauge00_f_Null_distance, 4, 18);
    getCastObject(mData.mpOBJ_fix_gauge00_distance, 4, 17);
    getCastObject(mData.mpOBJ_fix_gauge00_distance_shadow, 4, 43);
    getCastObject(mData.mpOBJ_fix_gauge00_Null_blur, 4, 24);
    getCastObject(mData.mpOBJ_fix_gauge00_base, 4, 3);
    getCastObject(mData.mpOBJ_fix_gauge00_f_leftdown, 4, 7);
    getCastObject(mData.mpOBJ_fix_gauge00_f_lefttop, 4, 4);
    getCastObject(mData.mpOBJ_fix_gauge00_f_rightdown, 4, 6);
    getCastObject(mData.mpOBJ_fix_gauge00_f_righttop, 4, 5);
    getCastInstance(mData.mpINST_seaker, 6);
    getCastInstance(mData.mpINST_maker, 5);
    cGUIUtility::setVisible(mData.mpINST_maker, false);
    cGUIUtility::setExecute(mData.mpINST_maker, false);
    getCastInstance(mData.mpINST_earcher_reticle, 7);
    getCastInstance(mData.mpINST_fix_earcher_critical, 9);
    setInstanceExecuteTree(mData.mpINST_fix_earcher_critical, true);
    cGUIUtility::setVisible(mData.mpINST_fix_earcher_critical, false);
    cGUIUtility::setExecute(mData.mpINST_fix_earcher_critical, false);
    getCastInstance(mData.mpINST_earcher_maker, 8);
    cGUIUtility::setVisible(mData.mpINST_earcher_maker, false);
    cGUIUtility::setExecute(mData.mpINST_earcher_maker, false);
    getCastInstance(mData.mpINST_earcher_fullgage, 11);
    cGUIUtility::setVisible(mData.mpINST_earcher_fullgage, false);
    cGUIUtility::setExecute(mData.mpINST_earcher_fullgage, false);
    for (u32 i = 0; i < mTargetMarkers.size(); ++i) {
        mTargetMarkers[i].setup(this, mData.mpINST_maker, nullptr, mData.mpINST_earcher_maker);
    }
    setPlayingFlow(getFlow(3), true);
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
    cGUIUtility::setExecute(mData.mpINST_Null_all, false);
    setInstNull(mData.mpINST_Null, true);
    setNextFunc(&uGUIAim::updateInit);
}

void uGUIAim::cTargetMarker::setup(uGUIBase* guiBase, cGUIInstAnimation* pINST_maker, cGUIInstAnimation* pINST_seaker_maker, cGUIInstAnimation* pINST_earcher_maker) {
    if (guiBase != nullptr) {
        if (pINST_maker != nullptr) {
            cGUIInstance* t0 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_maker), pINST_maker->getParent());
            if ((mpINST_maker = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
                t0->setExecuteTree(true);
                mpINST_maker->setVisible(false);
                mpINST_maker->setExecute(false);
            }
            if (pINST_seaker_maker != nullptr) {
                cGUIInstance* t1 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_seaker_maker), pINST_seaker_maker->getParent());
                if ((mpINST_seaker_maker = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
                    t1->setExecuteTree(true);
                    mpINST_seaker_maker->setVisible(false);
                    mpINST_seaker_maker->setExecute(false);
                }
                if (pINST_earcher_maker != nullptr) {
                    cGUIInstance* t2 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_earcher_maker), pINST_earcher_maker->getParent());
                    if ((mpINST_earcher_maker = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                        t2->setExecuteTree(true);
                        mpINST_earcher_maker->setVisible(false);
                        mpINST_earcher_maker->setExecute(false);
                    }
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                } else {
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                }
            } else {
                if (pINST_earcher_maker != nullptr) {
                    cGUIInstance* t2 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_earcher_maker), pINST_earcher_maker->getParent());
                    if ((mpINST_earcher_maker = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                        t2->setExecuteTree(true);
                        mpINST_earcher_maker->setVisible(false);
                        mpINST_earcher_maker->setExecute(false);
                    }
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                } else {
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                }
            }
        } else {
            if (pINST_seaker_maker != nullptr) {
                cGUIInstance* t1 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_seaker_maker), pINST_seaker_maker->getParent());
                if ((mpINST_seaker_maker = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
                    t1->setExecuteTree(true);
                    mpINST_seaker_maker->setVisible(false);
                    mpINST_seaker_maker->setExecute(false);
                }
                if (pINST_earcher_maker != nullptr) {
                    cGUIInstance* t2 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_earcher_maker), pINST_earcher_maker->getParent());
                    if ((mpINST_earcher_maker = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                        t2->setExecuteTree(true);
                        mpINST_earcher_maker->setVisible(false);
                        mpINST_earcher_maker->setExecute(false);
                    }
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                } else {
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                }
            } else {
                if (pINST_earcher_maker != nullptr) {
                    cGUIInstance* t2 = guiBase->ManageDuplicate(static_cast<cGUIInstance*>(pINST_earcher_maker), pINST_earcher_maker->getParent());
                    if ((mpINST_earcher_maker = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                        t2->setExecuteTree(true);
                        mpINST_earcher_maker->setVisible(false);
                        mpINST_earcher_maker->setExecute(false);
                    }
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                } else {
                    mpINST_current = nullptr;
                    mState = STATE_NUM;
                }
            }
        }
    } else {
        mpINST_current = nullptr;
        mState = STATE_NUM;
    }
}

void uGUIAim::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAim::updateWait);
}

void uGUIAim::kill() {
    this->uGUIBase::kill();
}

void uGUIAim::move() {
    this->uGUIBase::move();
}

bool uGUIAim::fixCameraRelatedScreenPos() {
    for (u32 i = 0; i < TARGET_MARKER_NUM; i++) {
        mTargetMarkers[i].applyTargetPos();
    }
    return true;
}

void uGUIAim::adjustScale() {
    f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    switch (static_cast<unsigned int>(mMode - 2)) {
        case 0:
        {
            cGUIInstAnimation* t0 = mData.mpINST_seaker;
            if (t0 != nullptr) {
                t0->setScaleX(fScaleRate);
                t0->setScaleY(fScaleRate);
                t0->setScaleZ(fScaleRate);
            }
            break;
        }
        case 1:
        {
            cGUIInstAnimation* t1 = mData.mpINST_fix_gauge00;
            if (t1 != nullptr) {
                t1->setScaleX(fScaleRate);
                t1->setScaleY(fScaleRate);
                t1->setScaleZ(fScaleRate);
            }
            break;
        }
        case 2:
        {
            cGUIInstAnimation* t0 = mData.mpINST_seaker;
            if (t0 != nullptr) {
                t0->setScaleX(fScaleRate);
                t0->setScaleY(fScaleRate);
                t0->setScaleZ(fScaleRate);
            }
            break;
        }
        case 3:
        {
            cGUIInstAnimation* t2 = mData.mpINST_earcher_reticle;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
                cGUIInstAnimation* t3 = mData.mpINST_earcher_fullgage;
                if (t3 != nullptr) {
                    t3->setScaleX(fScaleRate);
                    t3->setScaleY(fScaleRate);
                    t3->setScaleZ(fScaleRate);
                    cGUIInstAnimation* t4 = mData.mpINST_fix_earcher_critical;
                    if (t4 != nullptr) {
                        t4->setScaleX(fScaleRate);
                        t4->setScaleY(fScaleRate);
                        t4->setScaleZ(fScaleRate);
                    }
                } else {
                    cGUIInstAnimation* t4 = mData.mpINST_fix_earcher_critical;
                    if (t4 != nullptr) {
                        t4->setScaleX(fScaleRate);
                        t4->setScaleY(fScaleRate);
                        t4->setScaleZ(fScaleRate);
                    }
                }
            } else {
                cGUIInstAnimation* t3 = mData.mpINST_earcher_fullgage;
                if (t3 != nullptr) {
                    t3->setScaleX(fScaleRate);
                    t3->setScaleY(fScaleRate);
                    t3->setScaleZ(fScaleRate);
                    cGUIInstAnimation* t4 = mData.mpINST_fix_earcher_critical;
                    if (t4 != nullptr) {
                        t4->setScaleX(fScaleRate);
                        t4->setScaleY(fScaleRate);
                        t4->setScaleZ(fScaleRate);
                    }
                } else {
                    cGUIInstAnimation* t4 = mData.mpINST_fix_earcher_critical;
                    if (t4 != nullptr) {
                        t4->setScaleX(fScaleRate);
                        t4->setScaleY(fScaleRate);
                        t4->setScaleZ(fScaleRate);
                    }
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUIAim::drawInfo(uPlayer* player) {
    DDON_STUB("uGUIAim::drawInfo")
    /* stub */
}

void uGUIAim::cTargetMarker::update(uPlayer* player) {
    cGUIInstAnimation* const current = mpINST_current;
    if (current != nullptr) {
        f32 current_frame = current->getCurrentFrame();
        switch (mState) {
        case STATE_FADE_IN:
            if (current->isAnimationEnd()) {
                mState = STATE_LOOP;
                current_frame = 0.0f;
            }
            break;
        case STATE_FADE_OUT:
            if (current->isAnimationEnd()) {
                current->setVisible(false);
                current->setExecute(false);
                mpINST_current = nullptr;
                mState = STATE_INVALID;
            }
            break;
        default:
            break;
        }
        if (mState != STATE_INVALID) {
            const u32 seq_id = GetSequenceId(mState, mTargetMarkerType, player);
            if (seq_id != 0 && current->getSequenceId() != seq_id) {
                current->setSequenceId(seq_id);
                current->setCurrentFrame(current_frame, false);
            }
        }
    }
}

void uGUIAim::updateWait() {
    uPlayer* const player = sPlayerManager::getInstance()->getMyPlayer();
    const MODE mode = CheckMode(player);
    if (mode != MODE_NONE) {
        mMode = mode;
        u32 flow = 2;
        switch (mode) {
        default:
        case MODE_LOCK_ON_MARKER:
            flow = 9;
            break;
        case MODE_JOB02:
        case MODE_JOB06_CS13_MANUAL:
        case MODE_JOB10:
            flow = 13;
            break;
        case MODE_JOB03:
            flow = 5;
            break;
        case MODE_JOB08:
            flow = 15;
            break;
        }
        cGUIUtility::setVisible(mData.mpINST_Null_all, true);
        cGUIUtility::setExecute(mData.mpINST_Null_all, true);
        setPlayingFlow(getFlow(flow), true);
        setNextFunc(&uGUIAim::updateIn);
    }
}

void uGUIAim::updateIn() {
    uPlayer* const player = sPlayerManager::getInstance()->getMyPlayer();
    drawInfo(player);
    if (isEndFlowAnimation(false)) {
        u32 flow = 2;
        switch (mMode) {
        case MODE_JOB02:
        case MODE_JOB06_CS13_MANUAL:
        case MODE_JOB10:
            flow = 12;
            break;
        case MODE_JOB03:
            flow = 3;
            break;
        case MODE_JOB08:
            flow = 16;
            break;
        default:
            flow = 4;
            break;
        }
        setPlayingFlow(getFlow(flow), true);
        setNextFunc(&uGUIAim::updateLoop);
    }
}

void uGUIAim::updateLoop() {
    uPlayer* const player = sPlayerManager::getInstance()->getMyPlayer();
    drawInfo(player);
    const MODE mode = CheckMode(player);
    if (mode != mMode) {
        u32 flow = 2;
        switch (mMode) {
        case MODE_JOB02:
        case MODE_JOB06_CS13_MANUAL:
        case MODE_JOB10:
            flow = 14;
            break;
        case MODE_JOB03:
            flow = 8;
            break;
        case MODE_JOB08:
            flow = 17;
            break;
        default:
            flow = 11;
            break;
        }
        setPlayingFlow(getFlow(flow), true);
        setNextFunc(&uGUIAim::updateEnd);
    }
}

void uGUIAim::updateEnd() {
    if (!isEndFlowAnimation(false)) {
        return;
    }
    mMode = MODE_NONE;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAim::updateWait);
    if (mData.mpINST_Null_all == nullptr) {
        return;
    }
    mData.mpINST_Null_all->setVisible(false);
    if (mData.mpINST_Null_all == nullptr) {
        return;
    }
    mData.mpINST_Null_all->setExecute(false);
}

void uGUIAim::onMagicBowShot() {
    mIsMagicBowShot = true;
}

u32 uGUIAim::setTargetMarker(nGUIAim::TARGET_MARKER_TYPE targetMarkerType, nDDOModel::LOCKON_TARGET_TYPE lockOnTargetType, const MtVector3& targetPos) {
    for (unsigned int i0_0 = 0; i0_0 <= 15u; i0_0 = i0_0 + 1u) {
        if (mTargetMarkers.elems[i0_0].mpINST_current != nullptr) {
            if (mTargetMarkers.elems[i0_0].mState == uGUIAim::cTargetMarker::STATE_NUM) {
                return !mTargetMarkers.elems[i0_0].start(targetMarkerType, lockOnTargetType, targetPos, mTargetMarkerScales) ? 0xFFFFFFFFu : i0_0;
            }
        } else {
            return !mTargetMarkers.elems[i0_0].start(targetMarkerType, lockOnTargetType, targetPos, mTargetMarkerScales) ? 0xFFFFFFFFu : i0_0;
        }
    }
    return 0xFFFFFFFF;
}

bool uGUIAim::cTargetMarker::start(nGUIAim::TARGET_MARKER_TYPE targetMarkerType, nDDOModel::LOCKON_TARGET_TYPE lockOnTargetType, const MtVector3& targetPos, const uGUIAim::TargetMarkerScales& targetMarkerScales) {
    bool is_start = false;
    cGUIInstAnimation* current = nullptr;
    const f32* color = nullptr;
    switch (targetMarkerType) {
    case nGUIAim::TARGET_MARKER_TYPE_WIRE:
        current = mpINST_seaker_maker;
        color = DEFAULT_COLOR;
        break;
    case nGUIAim::TARGET_MARKER_TYPE_MAGIC_BOW:
        current = mpINST_earcher_maker;
        color = DEFAULT_COLOR;
        if (lockOnTargetType >= 0 && lockOnTargetType < sizeof(MAGIC_BOW_MARKER_COLORS) / sizeof(MAGIC_BOW_MARKER_COLORS[0])) {
            color = MAGIC_BOW_MARKER_COLORS[lockOnTargetType];
        }
        break;
    default:
        current = mpINST_maker;
        color = DEFAULT_COLOR;
        if (lockOnTargetType >= 0 && lockOnTargetType < sizeof(MAGIC_MARKER_COLORS) / sizeof(MAGIC_MARKER_COLORS[0])) {
            color = MAGIC_MARKER_COLORS[lockOnTargetType];
        }
        break;
    }
    if (current != nullptr) {
        const u32 seq_id = GetSequenceId(STATE_FADE_IN, targetMarkerType, sPlayerManager::getInstance()->getMyPlayer());
        if (seq_id != 0) {
            if (color != nullptr) {
                current->setColorScale(MtVector4(color));
            }
            if (static_cast<u32>(targetMarkerType) < nGUIAim::TARGET_MARKER_TYPE_NUM) {
                const f32 scale = targetMarkerScales[targetMarkerType];
                current->setScaleX(scale);
                current->setScaleY(scale);
            }
            current->setExecute(true);
            current->setVisible(true);
            current->setSequenceId(seq_id);
            current->setCurrentFrame(0.0f, false);
            mpINST_current = current;
            mState = STATE_FADE_IN;
            mTargetMarkerType = targetMarkerType;
            mLockOnTargetType = lockOnTargetType;
            mTargetPos = targetPos;
            is_start = true;
        }
    }
    return is_start;
}

void uGUIAim::endTargetMarker(u32 targetMarkerId) {
    if (targetMarkerId < TARGET_MARKER_NUM) {
        uGUIAim::cTargetMarker& target_marker = mTargetMarkers[targetMarkerId];
        if (target_marker.isUsed()) {
            target_marker.end();
        }
    }
}

void uGUIAim::clearAllAimTargetMarkers() {
    for (u32 id = 0; id < TARGET_MARKER_NUM; id++) {
        uGUIAim::cTargetMarker& target_marker = mTargetMarkers[id];
        if (target_marker.isUsed()) {
            target_marker.end();
        }
    }
}

void uGUIAim::setTargetMarkerPos(u32 targetMarkerId, const MtVector3& pos) {
    if (targetMarkerId <= 15u) {
        if (mTargetMarkers.elems[targetMarkerId].mpINST_current != nullptr) {
            mTargetMarkers.elems[targetMarkerId].mTargetPos.x = pos.x;
            mTargetMarkers.elems[targetMarkerId].mTargetPos.y = pos.y;
            mTargetMarkers.elems[targetMarkerId].mTargetPos.z = pos.z;
            mTargetMarkers.elems[targetMarkerId].mTargetPos.pad_ = 0.0f;
        }
    }
}

bool uGUIAim::isValidTargetMarkerId(u32 targetMarkerId) const {
    if (targetMarkerId <= 15u) {
        if (mTargetMarkers.elems[targetMarkerId].mpINST_current != nullptr) {
            return mTargetMarkers.elems[targetMarkerId].mState != uGUIAim::cTargetMarker::STATE_NUM;
        }
    }
    return false;
}

void GUIAIM_TARGET_MARKER_SAFE_END(u32& targetMarkerId) {
    if ((targetMarkerId) == 0xFFFFFFFFu) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->endAimTargetMarker(targetMarkerId);
    targetMarkerId = 0xFFFFFFFF;
}

const MtDTI& uGUIAim::getDTI() const {
    return uGUIAim::DTI;
}

