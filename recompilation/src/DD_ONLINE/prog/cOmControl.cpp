// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "cOmControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cOmComponent.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "cZoneUnitCtrl.h"
#include "cpComponent.h"
#include "cpLayout.h"
#include "cpOmGather.h"
#include "cpTransparencyCtrl.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../XFramework/rAIFSM.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rGUIMessage.h"
#include "rLayoutGroupParam.h"
#include "rOmParam.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uOmInstancing.h"
#include "uOmModel.h"
#include "uOmSwingModel.h"
#include "uPlayer.h"
#include "uSoundGenerator.h"
#include "uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOmControl::getDTI() const {
    return cOmControl::DTI;
}

void* cOmControl::operator new(size_t sz, u32 align) {
    return cOmControl::getAllocator()->memAlloc(sz, align, cOmControl::DTI.getID());
}

cOmControl::cOmControl() {
    DDON_STUB("cOmControl::cOmControl")
    /* stub */
}

__attribute__((noinline)) cOmControl::~cOmControl() {
    DDON_STUB("cOmControl::~cOmControl")
    /* stub */
}

__attribute__((weak)) void cOmControl::move() {
    DDON_STUB("cOmControl::move")
    /* stub */
}

bool cOmControl::isEnableCtrl() const {
    return mRnoState == 0;
}

void cOmControl::reqKillCtrl() {
    if (mRnoState != 0) {
        return;
    }
    mRnoState = 1;
}

void cOmControl::initLot() {
    // Approximate from the ELF
    mOmID = mLot.mOmID;
    if (static_cast<unsigned int>(mLot.mOmID - 603000) > 1) {
        if (mLot.mOmID == 522350) {
            if (!mLot.mbWaitBowlOfLife) {
                sOmManager::getInstance()->add603000(this);
                const cOmParam* param = sOmManager::getInstance()->findOmParam(mOmID);
                if (param != nullptr) {
                    if ((param->mUseComponent & 1024u) != 0) {
                        sOmManager::getInstance()->addWarpList(static_cast<MtObject*>(this));
                    }
                }
                if (static_cast<unsigned int>(mLot.mOmID - 510430) <= 2) {
                    mbHasLink = true;
                    sOmManager::getInstance()->linkLink(this);
                } else {
                    if (mLot.mOmID == 522550) {
                        mbHasCtrl = true;
                        sOmManager::getInstance()->linkControl(this);
                    }
                }
            } else {
                const cOmParam* param = sOmManager::getInstance()->findOmParam(mLot.mOmID);
                if (param != nullptr) {
                    if ((param->mUseComponent & 1024u) != 0) {
                        sOmManager::getInstance()->addWarpList(static_cast<MtObject*>(this));
                    }
                }
                if (static_cast<unsigned int>(mLot.mOmID - 510430) <= 2) {
                    mbHasLink = true;
                    sOmManager::getInstance()->linkLink(this);
                } else {
                    if (mLot.mOmID == 522550) {
                        mbHasCtrl = true;
                        sOmManager::getInstance()->linkControl(this);
                    }
                }
            }
        } else {
            const cOmParam* param = sOmManager::getInstance()->findOmParam(mLot.mOmID);
            if (param != nullptr) {
                if ((param->mUseComponent & 1024u) != 0) {
                    sOmManager::getInstance()->addWarpList(static_cast<MtObject*>(this));
                }
            }
            if (static_cast<unsigned int>(mLot.mOmID - 510430) <= 2) {
                mbHasLink = true;
                sOmManager::getInstance()->linkLink(this);
            } else {
                if (mLot.mOmID == 522550) {
                    mbHasCtrl = true;
                    sOmManager::getInstance()->linkControl(this);
                }
            }
        }
    } else {
        sOmManager::getInstance()->add603000(this);
        const cOmParam* param = sOmManager::getInstance()->findOmParam(mOmID);
        if (param != nullptr) {
            if ((param->mUseComponent & 1024u) != 0) {
                sOmManager::getInstance()->addWarpList(static_cast<MtObject*>(this));
            }
        }
        if (static_cast<unsigned int>(mLot.mOmID - 510430) <= 2) {
            mbHasLink = true;
            sOmManager::getInstance()->linkLink(this);
        } else {
            if (mLot.mOmID == 522550) {
                mbHasCtrl = true;
                sOmManager::getInstance()->linkControl(this);
            }
        }
    }
}

__attribute__((weak)) MtVector3 cOmControl::getWorldPos() const {
    DDON_STUB("cOmControl::getWorldPos")
    __builtin_unreachable();
}

__attribute__((weak)) void cOmControl::moveArc(bool isIns) {
    DDON_STUB("cOmControl::moveArc")
    /* stub */
}

__attribute__((weak)) void cOmControl::createUnit() {
    DDON_STUB("cOmControl::createUnit")
    /* stub */
}

__attribute__((weak)) void cOmControl::killUnit() {
    DDON_STUB("cOmControl::killUnit")
    /* stub */
}

__attribute__((weak)) void cOmControl::reqkillUnit() {
    DDON_STUB("cOmControl::reqkillUnit")
    /* stub */
}

__attribute__((weak)) void cOmControl::createInsUnit() {
    DDON_STUB("cOmControl::createInsUnit")
    /* stub */
}

__attribute__((weak)) void cOmControl::killInsUnit() {
    if (!mbOmInsAdd) {
        return;
    }
    
    mCS.lock();
    uOmSwingInstancing* puins = mbTree
        ? sOmManager::getInstance()->getTreeInsUnit(mOmID)
        : sOmManager::getInstance()->getOmInsUnit(mOmID);
    if (puins != nullptr) {
        bool remain = puins->delInstance(mLot.mUniqueId);
        if (!remain) {
            if (mbTree) {
                sOmManager::getInstance()->deleteTreeInsUnit(puins);
            } else {
                sOmManager::getInstance()->deleteOmInsUnit(puins);
            }
        }
    }
    mCS.unlock();
    eraseSbc();
    mbOmInsAdd = false;
}

__attribute__((weak)) void cOmControl::initSbc() {
    DDON_STUB("cOmControl::initSbc")
    /* stub */
}

__attribute__((weak)) void cOmControl::eraseSbc() {
    DDON_STUB("cOmControl::eraseSbc")
    /* stub */
}

__attribute__((weak)) void cOmControl::moveSbc() {
    DDON_STUB("cOmControl::moveSbc")
    /* stub */
}

bool cOmControl::hasSBC() {
    // Approximate from the ELF
    if (mpOmParam == nullptr) {
        return false;
    }
    if ((mpOmParam->mUseComponent & 0xA040000u) != 0) {
        return false;
    }
    if (mLot.mbNoSbc) {
        return false;
    }
    const cResPath<rCollision>* p1 = &mpOmParam->mrCollision[0][0];
    u32 index = 0;
    do {
        if (p1->mId != 0) {
            return true;
        }
        p1 += static_cast<int>(1);
        index += 1u;
    } while (index <= 1u);
    return false;
}

__attribute__((weak)) void cOmControl::updateSbc(MtMatrix& mtx) {
    DDON_STUB("cOmControl::updateSbc")
    /* stub */
}

void cOmControl::setActiveSbc(bool act, u32 type, u32 index, u32 parts) {
        if (type >= 2 || index >= 2) {
            return;
        }
        sCollision::SBC_HANDLE handle = mhSbc[type][index];
        if (handle == 0xFFFFFFFFu) {
            return;
        }
        sCollision::getInstance()->setPartsActiveID(handle, parts, act);
}

void cOmControl::setActiveScrSbc(bool act) {
    if (mhSbc[0][0] == 0xFFFFFFFFu) {
        return;
    }
    sCollision::getInstance()->setPartsActiveID(mhSbc[0][0], 0xFFFFFFFFu, act);
}

void cOmControl::setActiveEfcSbc(bool act) {
    if (mhSbc[1][0] == 0xFFFFFFFFu) {
        return;
    }
    sCollision::getInstance()->setPartsActiveID(mhSbc[1][0], 0xFFFFFFFFu, act);
}

void cOmControl::setActiveAllSbcParts(bool act) {
    // Approximate from the ELF
    unsigned int v0_10 = mhSbc[0][0];
    if (v0_10 != 0xFFFFFFFFu) {
        sCollision* t0 = sCollision::getInstance();
        if (v0_10 < t0->getSbcSize()) {
            if (t0->mSbcArray.mpArray[v0_10] != nullptr) {
                u32 num = static_cast<sCollision::Sbc*>(t0->mSbcArray.mpArray[v0_10])->getPartsNum();
                if (num != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v0_10, i0_3, act);
                        if (num != (i0_3 + 1u)) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v2_10 = mhSbc[0][1];
    if (v2_10 != 0xFFFFFFFFu) {
        sCollision* t1 = sCollision::getInstance();
        if (v2_10 < t1->getSbcSize()) {
            if (t1->mSbcArray.mpArray[v2_10] != nullptr) {
                u32 v2_11 = static_cast<sCollision::Sbc*>(t1->mSbcArray.mpArray[v2_10])->getPartsNum();
                if (v2_11 != 0) {
                    for (unsigned int i2_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v2_10, i2_3, act);
                        if (v2_11 != (i2_3 + 1u)) {
                            i2_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v4_10 = mhSbc[1][0];
    if (v4_10 != 0xFFFFFFFFu) {
        sCollision* t2 = sCollision::getInstance();
        if (v4_10 < t2->getSbcSize()) {
            if (t2->mSbcArray.mpArray[v4_10] != nullptr) {
                u32 v4_11 = static_cast<sCollision::Sbc*>(t2->mSbcArray.mpArray[v4_10])->getPartsNum();
                if (v4_11 != 0) {
                    for (unsigned int i4_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v4_10, i4_3, act);
                        if (v4_11 != (i4_3 + 1u)) {
                            i4_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v6_11 = mhSbc[1][1];
    if (v6_11 != 0xFFFFFFFFu) {
        sCollision* t3 = sCollision::getInstance();
        if (v6_11 < t3->getSbcSize()) {
            if (t3->mSbcArray.mpArray[v6_11] != nullptr) {
                u32 v6_10 = static_cast<sCollision::Sbc*>(t3->mSbcArray.mpArray[v6_11])->getPartsNum();
                if (v6_10 != 0) {
                    for (unsigned int i6_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v6_11, i6_3, act);
                        if (v6_10 != (i6_3 + 1u)) {
                            i6_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

const cOmParam* cOmControl::getOmParam() const {
    return sOmManager::getInstance()->findOmParam(mOmID);
}

u32 cOmControl::getCtrlState() {
    return mCtrlState;
}

void cOmControl::setCtrlState(u32 v) {
    mCtrlState = v;
}

__attribute__((weak)) void cOmControl::moveCtrl() {
    DDON_STUB("cOmControl::moveCtrl")
    /* stub */
}

__attribute__((weak)) void cOmControl::moveCtrlEmKill() {
    DDON_STUB("cOmControl::moveCtrlEmKill")
    /* stub */
}

__attribute__((weak)) void cOmControl::moveCtrlNext(cOmControl* ph) {
    DDON_STUB("cOmControl::moveCtrlNext")
    /* stub */
}

__attribute__((weak)) void cOmControl::moveLink() {
    DDON_STUB("cOmControl::moveLink")
    /* stub */
}

void cOmControl::sendPacket(InsValue packet) {
    const u32 PacketU32 = reinterpret_cast<const u32&>(packet);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isSessionOnline(0)) {
        COmData value;
        value.m_ulKey = mLot.mUniqueId;
        value.m_ulValue = PacketU32;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOmInstantKeyValue(value);
        mCommunicateData.mbReceive = true;
        mPacket = packet;
    }
}

__attribute__((weak)) void cOmControl::exchangePacket(InsValue packet) {
    const u32 PacketU32 = reinterpret_cast<const u32&>(packet);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isSessionOnline(0)) {
        COmData value;
        value.m_ulKey = mLot.mUniqueId;
        value.m_ulValue = PacketU32;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->exchangeOmInstantKeyValue(value);
    }
}

cGatherItemList* cOmControl::getGatherItemList() {
    // Approximate from the ELF
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getGatherItemList();
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

u32 cOmControl::getItemGetInfoNum() {
    // Approximate from the ELF
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getItemGetInfoNum();
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return 0;
}

ItemGetInfo* cOmControl::getItemGetInfo(u32 idx) {
    // Approximate from the ELF
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getItemGetInfo(idx);
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) cpOmGather* cOmControl::getcpOmGather() {
    DDON_STUB("cOmControl::getcpOmGather")
    return nullptr;
}

__attribute__((weak)) void cOmControl::moveMapIcon() {
    DDON_STUB("cOmControl::moveMapIcon")
    /* stub */
}

__attribute__((weak)) void cOmControl::initZone() {
    DDON_STUB("cOmControl::initZone")
    /* stub */
}

__attribute__((weak)) bool cOmControl::isNoZonePL(bool isLoad) {
    DDON_STUB("cOmControl::isNoZonePL")
    return {};
}

inline cOmControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmControl::MyDTI cOmControl::DTI("cOmControl", &::MtObject::DTI, 928ul, 0u, 0u);

__attribute__((weak)) MtObject* cOmControl::MyDTI::newInstance() const {
    DDON_STUB("cOmControl::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cOmControl::InputLot::getDTI() const {
    return cOmControl::InputLot::DTI;
}

cOmControl::InputLot::InputLot() {
    DDON_STUB("cOmControl::InputLot::InputLot")
    /* stub */
}

cOmControl::InputLot::~InputLot() {
}

inline cOmControl::InputLot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmControl::InputLot::MyDTI cOmControl::InputLot::DTI("cOmControl::InputLot", &::MtObject::DTI, 656ul, 0u, 0u);

__attribute__((weak)) MtObject* cOmControl::InputLot::MyDTI::newInstance() const {
    DDON_STUB("cOmControl::InputLot::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cOmTreeControl::getDTI() const {
    return cOmTreeControl::DTI;
}

void* cOmTreeControl::operator new(size_t sz, u32 align) {
    return cOmTreeControl::getAllocator()->memAlloc(sz, align, cOmTreeControl::DTI.getID());
}

cOmTreeControl::cOmTreeControl() {
    DDON_STUB("cOmTreeControl::cOmTreeControl")
    /* stub */
}

cOmTreeControl::~cOmTreeControl() {
    DDON_STUB("cOmTreeControl::~cOmTreeControl")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::move() {
    DDON_STUB("cOmTreeControl::move")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::moveArc(bool isIns) {
    DDON_STUB("cOmTreeControl::moveArc")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::createInsUnit() {
    DDON_STUB("cOmTreeControl::createInsUnit")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::killInsUnit() {
    if (!mbOmInsAdd) {
        return;
    }
    mCS.lock();
    uOmSwingInstancing* puins = sOmManager::getInstance()->getTreeInsUnit(mOmID);
    if (puins != nullptr) {
        bool remain = puins->delInstance(mUniqueId);
        if (!remain) {
            sOmManager::getInstance()->deleteTreeInsUnit(puins);
        }
    }
    mCS.unlock();
    eraseSbc();
    mbOmInsAdd = false;
}

__attribute__((weak)) void cOmTreeControl::initSbc() {
    DDON_STUB("cOmTreeControl::initSbc")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::eraseSbc() {
    DDON_STUB("cOmTreeControl::eraseSbc")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::moveSbc() {
    DDON_STUB("cOmTreeControl::moveSbc")
    /* stub */
}

__attribute__((weak)) void cOmTreeControl::updateSbc(MtMatrix& mtx) {
    if (!mbEnableSBC) {
        return;
    }
    
    sCollision::getInstance()->lockSystem();
    for (u32 type = 0; type < 2; ++type) {
        const u32 ctype = type == 0 ? sCollision::TYPE_00 : sCollision::TYPE_01;
        for (u32 index = 0; index < 2; ++index) {
            const sCollision::SBC_HANDLE handle = mhSbc[type][index];
            if (handle != sCollision::INVALID_HANDLE) {
                sCollision::getInstance()->setMatrixAll(handle, &mtx, true);
                sCollision::getInstance()->setType(handle, ctype);
            }
        }
    }
    sCollision::getInstance()->unlockSystem();
}

inline cOmTreeControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmTreeControl::MyDTI cOmTreeControl::DTI("cOmTreeControl", &::MtObject::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* cOmTreeControl::MyDTI::newInstance() const {
    DDON_STUB("cOmTreeControl::MyDTI::newInstance")
    return nullptr;
}

