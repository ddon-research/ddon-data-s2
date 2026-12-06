// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "sAreaExt.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtFilePath.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "aCharacterEdit.h"
#include "aLobby.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cStageCtrl.h"
#include "../../XFramework/rArchive.h"
#include "rStageInfo.h"
#include "rStageList.h"
#include "rStageToSpot.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sShader2.h"
#include "sWorldOffset.h"
#include "uSoundOcclusion.h"
#include "uStageJoint.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sAreaExt::getDTI() const {
    return sAreaExt::DTI;
}

void* sAreaExt::operator new(size_t sz, u32 align) {
    return sAreaExt::getAllocator()->memAlloc(sz, align, sAreaExt::DTI.getID());
}

sAreaExt::sAreaExt() {
    DDON_STUB("sAreaExt::sAreaExt")
    /* stub */
}

sAreaExt::~sAreaExt() {
    DDON_STUB("sAreaExt::~sAreaExt")
    /* stub */
}

cArea* sAreaExt::getCurrentArea() const {
    if (mAreaPt != 0) {
        return mpArea[mAreaPt - 1u];
    } else {
        return mpArea[0];
    }
}

__attribute__((weak)) aStage* sAreaExt::getCurrentStage() const {
    DDON_STUB("sAreaExt::getCurrentStage")
    return nullptr;
}

void sAreaExt::createMenu(MtPropertyList& s) {
    addMenuDDO(s, &mAreaInfo[0]);
    s << MtProperty(static_cast<MtObject*>(this), "Reload", static_cast<MT_MFUNC>(&::sAreaExt::reloadViaMenu), 10u);
}

void sAreaExt::loadResource() {
    if (mpStageList != nullptr) {
        mpStageList->release();
        mpStageList = nullptr;
    }
    mpStageList = static_cast<rStageList*>(sArchiveManager::getInstance()->createRes(rStageList::DTI, "scr\\stage_list", 1u, false));
}

__attribute__((weak)) void sAreaExt::move() {
    DDON_STUB("sAreaExt::move")
    /* stub */
}

__attribute__((weak)) void sAreaExt::reload() {
    DDON_STUB("sAreaExt::reload")
    /* stub */
}

__attribute__((weak)) void sAreaExt::reloadViaMenu() {
    DDON_STUB("sAreaExt::reloadViaMenu")
    /* stub */
}

void sAreaExt::jump(const MtDTI& dti) {
    // Approximate from the ELF
    sArchiveManager::getInstance()->setArcLoadMode(0u);
    MT_CTSTR v0_0 = aCharacterEditGame::DTI.mName;
    if (v0_0 != dti.mName) {
        for (const MtDTI* v0_1 = &dti;;) {
            if (v0_1->mpParent == nullptr) {
                this->sArea::jump(dti);
                return;
            } else {
                if (v0_0 != v0_1->mpParent->mName) {
                    v0_1 = v0_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    jumpStage(160, 0);
}

void sAreaExt::jumpViaMenu(const MtDTI& dti) {
    this->sArea::jump(dti);
}

void sAreaExt::jumpStage(s32 stageNo) {
    jumpStage(stageNo, 0);
}

__attribute__((weak)) void sAreaExt::jumpStage(s32 stageNo, s32 posNo) {
    DDON_STUB("sAreaExt::jumpStage")
    /* stub */
}

void sAreaExt::jumpStage(const MtDTI& dti, s32 stageNo, s32 posNo) {
    // Approximate from the ELF
    rStageList* v0_3 = getStageList();
    if (v0_3 != nullptr) {
        if (v0_3->getNum() != 0) {
            for (unsigned int i0_10 = 0;;) {
                if (v0_3->getInfo(i0_10)->mStageNo == static_cast<unsigned int>(stageNo)) {
                    if (sGame::getInstance() != nullptr) {
                        sGame::getInstance()->mGuardData.mReqStageNo = stageNo;
                        sGame::getInstance()->mGuardData.mReqStartPosNo = posNo;
                    }
                    this->sArea::jump(dti);
                    return;
                } else {
                    if ((i0_10 + 1u) < v0_3->getNum()) {
                        i0_10 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) s32 sAreaExt::getLobbyJumpPosNo() {
    DDON_STUB("sAreaExt::getLobbyJumpPosNo")
    return {};
}

bool sAreaExt::isAreaLoading() const {
    // Approximate from the ELF
    return static_cast<bool>(mLoadingInfo.data & 1u);
}

__attribute__((weak)) bool sAreaExt::isLobby() const {
    DDON_STUB("sAreaExt::isLobby")
    return {};
}

bool sAreaExt::isLobby(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->isLobby(stgNo);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sAreaExt::isField() const {
    DDON_STUB("sAreaExt::isField")
    return {};
}

bool sAreaExt::isField(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->isField(stgNo);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sAreaExt::isLestaniaStage() const {
    DDON_STUB("sAreaExt::isLestaniaStage")
    return {};
}

bool sAreaExt::isLestaniaStage(s32 stageNo) const {
    // Approximate from the ELF
    return static_cast<unsigned int>(stageNo - 100) <= 2;
}

__attribute__((weak)) bool sAreaExt::isSafeArea() const {
    DDON_STUB("sAreaExt::isSafeArea")
    return {};
}

__attribute__((weak)) bool sAreaExt::isJobActArea() const {
    DDON_STUB("sAreaExt::isJobActArea")
    return {};
}

bool sAreaExt::isJobActArea(s32 stgNo) const {
    // Approximate from the ELF
    if (getStageList() != nullptr) {
        if ((getStageList()->getStageType(stgNo) | 2u) == 3) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) bool sAreaExt::isInBase() const {
    DDON_STUB("sAreaExt::isInBase")
    return {};
}

__attribute__((weak)) bool sAreaExt::isInBaseArea() const {
    DDON_STUB("sAreaExt::isInBaseArea")
    return {};
}

__attribute__((weak)) bool sAreaExt::isStage() const {
    DDON_STUB("sAreaExt::isStage")
    return {};
}

__attribute__((weak)) bool sAreaExt::isClanBaseArea(s32 stgNo) {
    DDON_STUB("sAreaExt::isClanBaseArea")
    return {};
}

u32 sAreaExt::getStageType(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->getStageType(stgNo);
    } else {
        return 0;
    }
}

u32 sAreaExt::getStageMsgId(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->getStageMsgId(stgNo);
    } else {
        return 0;
    }
}

s32 sAreaExt::convertStageId(s32 stgNo) const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer() != nullptr) {
        return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(static_cast<u32>(stgNo)));
    } else {
        return 0;
    }
}

s32 sAreaExt::convertStageIndex(s32 stgNo) const {
    // Approximate from the ELF
    unsigned int v2_9;
    if (stgNo <= 99) {
        v2_9 = 0xFFFFFFFF;
    } else {
        rStageList* list = getStageList();
        if (list == nullptr) {
            v2_9 = 0xFFFFFFFF;
        } else {
            if (list->getNum() == 0) {
                v2_9 = 0xFFFFFFFF;
            } else {
                for (unsigned int i0_3 = 0;;) {
                    if (list->getInfo(i0_3)->mStageNo != static_cast<unsigned int>(stgNo)) {
                        if ((i0_3 + 1u) < list->getNum()) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    } else {
                        v2_9 = i0_3;
                        return static_cast<s32>(v2_9);
                    }
                }
                v2_9 = 0xFFFFFFFF;
            }
        }
    }
    return static_cast<s32>(v2_9);
}

bool sAreaExt::isExistStage(s32 stgNo) const {
    // Approximate from the ELF
    rStageList* list = getStageList();
    bool b2_0;
    if (list == nullptr) {
        b2_0 = false;
    } else {
        if (list->getNum() == 0) {
            b2_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                if (list->getInfo(i0_3)->mStageNo == static_cast<unsigned int>(stgNo)) {
                    b2_0 = true;
                    return b2_0;
                } else {
                    if ((i0_3 + 1u) < list->getNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            b2_0 = false;
        }
    }
    return b2_0;
}

__attribute__((weak)) bool sAreaExt::isPartsStage() {
    DDON_STUB("sAreaExt::isPartsStage")
    return {};
}

__attribute__((weak)) bool sAreaExt::isPartsUsage() {
    DDON_STUB("sAreaExt::isPartsUsage")
    return {};
}

__attribute__((weak)) u32 sAreaExt::getPartsNum() {
    DDON_STUB("sAreaExt::getPartsNum")
    return {};
}

__attribute__((weak)) u32 sAreaExt::getPartsSize(u32 index) {
    DDON_STUB("sAreaExt::getPartsSize")
    return {};
}

__attribute__((weak)) MT_CTSTR sAreaExt::getPartsFileName(u32 index) {
    DDON_STUB("sAreaExt::getPartsFileName")
    return {};
}

__attribute__((weak)) s32 sAreaExt::getPartsGroupNo(u32 index) {
    DDON_STUB("sAreaExt::getPartsGroupNo")
    return {};
}

__attribute__((weak)) u32 sAreaExt::getStageAreaNo(MtVector3& pos) {
    DDON_STUB("sAreaExt::getStageAreaNo")
    return {};
}

__attribute__((weak)) uSoundOcclusion* sAreaExt::getSoundOcclusion() {
    DDON_STUB("sAreaExt::getSoundOcclusion")
    return nullptr;
}

bool sAreaExt::isRandomStage() {
    return false;
}

bool sAreaExt::isMatchJumpArea(const MtDTI* dti) const {
    return dti == mpJumpArea;
}

__attribute__((weak)) u8 sAreaExt::getRecommendLevel(s32 stgNo) const {
    DDON_STUB("sAreaExt::getRecommendLevel")
    return {};
}

bool sAreaExt::isDisableCreateCharacter(s32 stgNo) const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(stgNo - 150) <= 10) {
        return static_cast<bool>((1027ul >> static_cast<unsigned long>(static_cast<unsigned char>(stgNo + 106) & 31)) & 1ul);
    } else {
        return false;
    }
}

void sAreaExt::setReadyBit(u32 index) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, static_cast<s32>(index));
}

bool sAreaExt::checkReadyBit(u32 index) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->isNotifySync(mReadyBit, static_cast<s32>(index));
}

void sAreaExt::createProperty(MtPropertyList& s) {
    this->sArea::createProperty(s);
}

__attribute__((weak)) void sAreaExt::addMenuDDO(MtPropertyList& s, sArea::AreaInfo* pinfo) {
    DDON_STUB("sAreaExt::addMenuDDO")
    /* stub */
}

__attribute__((weak)) void sAreaExt::updateLoadingInfo() {
    DDON_STUB("sAreaExt::updateLoadingInfo")
    /* stub */
}

inline sAreaExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAreaExt::MyDTI sAreaExt::DTI("sAreaExt", &::sArea::DTI, 28832ul, 0u, 0u);

__attribute__((weak)) MtObject* sAreaExt::MyDTI::newInstance() const {
    DDON_STUB("sAreaExt::MyDTI::newInstance")
    return nullptr;
}

