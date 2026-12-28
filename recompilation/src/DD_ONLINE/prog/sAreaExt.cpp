// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

inline sAreaExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAreaExt::MyDTI sAreaExt::DTI("sAreaExt", &::sArea::DTI, 28832ul, 0u, 0u);

MtObject* sAreaExt::MyDTI::newInstance() const {
    return new (16u) sAreaExt;
}

void* sAreaExt::operator new(size_t sz, u32 align) {
    return sAreaExt::getAllocator()->memAlloc(sz, align, sAreaExt::DTI.getID());
}

sAreaExt::sAreaExt() : mPostponeFrames(0xfffffffd), mpAppendShaderPackageTable(), mpStageList(nullptr), mGrassReceiverFrame(0), mIsAreaJumpSync(false), mReadyBit(0), mIsBaseOld(false) {
}

sAreaExt::~sAreaExt() {
    for (s32 i = 7; i >= 0; i--) {
        if (mpArea[i] != nullptr) {
            mpArea[i]->final();
            delete mpArea[i];
            mpArea[i] = nullptr;
        }
    }
    if (mpAppendShaderPackageTable[0] != nullptr) {
        getAllocator()->memFree(mpAppendShaderPackageTable[0]);
        mpAppendShaderPackageTable[0] = nullptr;
    }
    if (mpStageList != nullptr) {
        mpStageList->release();
        mpStageList = nullptr;
    }
}

void sAreaExt::createProperty(MtPropertyList& s) {
    this->sArea::createProperty(s);
}

cArea* sAreaExt::getCurrentArea() const {
    if (mAreaPt != 0) {
        return mpArea[mAreaPt - 1u];
    } else {
        return mpArea[0];
    }
}

aStage* sAreaExt::getCurrentStage() const {
    cArea* pArea = getCurrentArea();
    aStage* pStage = nullptr;
    if (pArea != nullptr) {
        pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    }
    return pStage;
}

void sAreaExt::createMenu(MtPropertyList& s) {
    addMenuDDO(s, &mAreaInfo[0]);
    s << MtProperty(static_cast<MtObject*>(this), "Reload", static_cast<MT_MFUNC>(&::sAreaExt::reloadViaMenu), 0u);
}

void sAreaExt::addMenuDDO(MtPropertyList& s, sArea::AreaInfo* pinfo) {
    if (pinfo != nullptr) {
        for (sArea::AreaInfo* p = pinfo->getChild(); p != nullptr; p = p->getNext()) {
            const MtDTI& dti = p->getAreaDTI();
            if (!dti.isHide()) {
                if (p->getChild() != nullptr) {
                    addMenuDDO(s, p);
                } else {
                    s << MtProperty(this, p->getName(), reinterpret_cast<MT_MFUNC64>(&sAreaExt::jumpViaMenu), 0, reinterpret_cast<u64>(&dti));
                }
            }
        }
    }
}

void sAreaExt::reload() {
    u32 v0_0 = mAreaPt;
    cArea* * v0_1;
    if (v0_0 != 0) {
        v0_1 = &mpArea[v0_0 - 1u];
    } else {
        v0_1 = &mpArea[0];
    }
    if ((*v0_1) == nullptr) {
        return;
    }
    cArea* * v2_2;
    if (v0_0 != 0) {
        v2_2 = &mpArea[v0_0 - 1u];
    } else {
        v2_2 = &mpArea[0];
    }
    (*v2_2)->getDTI();
}

void sAreaExt::reloadViaMenu() {
    u32 v0_0 = mAreaPt;
    cArea* * v0_1;
    if (v0_0 != 0) {
        v0_1 = &mpArea[v0_0 - 1u];
    } else {
        v0_1 = &mpArea[0];
    }
    if ((*v0_1) == nullptr) {
        return;
    }
    cArea* * v2_2;
    if (v0_0 != 0) {
        v2_2 = &mpArea[v0_0 - 1u];
    } else {
        v2_2 = &mpArea[0];
    }
    (*v2_2)->getDTI();
}

bool sAreaExt::isLobby() const {
    cArea* pArea = getCurrentArea();
    if (pArea == nullptr) {
        return false;
    }
    aStage* pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    if (pStage == nullptr) {
        return false;
    }
    return pStage->isLobby();
}

bool sAreaExt::isLobby(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->isLobby(stgNo);
    } else {
        return false;
    }
}

bool sAreaExt::isField() const {
    cArea* pArea = getCurrentArea();
    if (pArea == nullptr) {
        return false;
    }
    aStage* pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    if (pStage == nullptr) {
        return false;
    }
    return pStage->isField();
}

bool sAreaExt::isField(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->isField(stgNo);
    } else {
        return false;
    }
}

bool sAreaExt::isLestaniaStage() const {
    const aStage* pStage = getCurrentStage();
    if (pStage == nullptr) {
        return false;
    }
    return isLestaniaStage(pStage->getStageNo());
}

bool sAreaExt::isLestaniaStage(s32 stageNo) const {
    return static_cast<unsigned int>(stageNo - 100) <= 2;
}

bool sAreaExt::isSafeArea() const {
    cArea* pArea = getCurrentArea();
    if (pArea == nullptr) {
        return false;
    }
    aStage* pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    if (pStage == nullptr) {
        return false;
    }
    return pStage->isSafeArea();
}

bool sAreaExt::isJobActArea() const {
    if (!isSafeArea() && !isLobby()) {
        return true;
    }
    return false;
}

bool sAreaExt::isJobActArea(s32 stgNo) const {
    if (getStageList() != nullptr) {
        if ((getStageList()->getStageType(stgNo) | 2u) == 3) {
            return false;
        }
    }
    return true;
}

u32 sAreaExt::getStageType(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->getStageType(stgNo);
    } else {
        return 0;
    }
}

bool sAreaExt::isInBase() const {
    cArea* pArea = getCurrentArea();
    if (pArea == nullptr) {
        return false;
    }
    aStage* pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    if (pStage == nullptr) {
        return false;
    }
    if (pStage->isLobby()) {
        return false;
    }
    if (!pStage->isInit() || !pStage->isBase()) {
        return false;
    }
    return !mIsBaseOld;
}

bool sAreaExt::isInBaseArea() const {
    cArea* pArea = getCurrentArea();
    if (pArea == nullptr) {
        return false;
    }
    aStage* pStage = static_cast<aStage*>(pArea->cast(aStage::DTI));
    if (pStage == nullptr) {
        return false;
    }
    if (pStage->isLobby()) {
        return false;
    }
    if (!pStage->isInit() || pStage->mIsBase) {
        return false;
    }
    return pStage->getNowBaseId() != 0 && pStage->mLastBaseId != pStage->getNowBaseId();
}

bool sAreaExt::isStage() const {
    cArea* pArea = getCurrentArea();
    if (pArea != nullptr) {
        return pArea->cast(aStage::DTI) != nullptr;
    }
    return false;
}

bool sAreaExt::isClanBaseArea(s32 stgNo) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        u32 id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(stgNo);
        const CGameSetting& setting = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetGameSettingPacket()->m_GameSetting;
        for (u32 i = 0; i < setting.m_ClanBaseStageList.length(); i++) {
            if (setting.m_ClanBaseStageList[i]->m_unvalue == id) {
                return true;
            }
        }
    }
    return false;
}

u32 sAreaExt::getStageMsgId(s32 stgNo) const {
    if (getStageList() != nullptr) {
        return getStageList()->getStageMsgId(stgNo);
    } else {
        return 0;
    }
}

void sAreaExt::loadResource() {
    if (mpStageList != nullptr) {
        mpStageList->release();
        mpStageList = nullptr;
    }
    mpStageList = static_cast<rStageList*>(sArchiveManager::getInstance()->createRes(rStageList::DTI, "scr\\stage_list", 1u, false));
}

void sAreaExt::move() {
    if (mpAppendShaderPackageTable[0] == nullptr) {
        const u32 nArea = mAreaNum;
        mpAppendShaderPackageTable[0] = static_cast<bool*>(getAllocator()->memAlloc(nArea * 3, 16));
        memset(mpAppendShaderPackageTable[0], 0, nArea * 3);
        mpAppendShaderPackageTable[1] = mpAppendShaderPackageTable[0] + nArea;
        mpAppendShaderPackageTable[2] = mpAppendShaderPackageTable[1] + nArea;
        MT_CHAR tpath[64];
        MT_CHAR fullpath[1024];
        for (u32 i = 0; i < nArea; i++) {
            if (mAreaInfo[i].getAreaDTI().isAbstract()) {
                continue;
            }
            cArea* pArea = static_cast<cArea*>(mAreaInfo[i].getAreaDTI().newInstance());
            aStage* stage = static_cast<aStage*>(pArea->cast(aStage::DTI));
            snprintf(tpath, sizeof(tpath), "sa_append\\%s\\%s_append", sShader2::getInstance()->getProfile(sRender::getInstance()->getFeatureLevel()), pArea->getShaderSegment());
            sResource::getInstance()->getFullPath(fullpath, rArchive::DTI, tpath);
            mpAppendShaderPackageTable[0][i] = MtFile::isExist(fullpath);
            if (pArea != nullptr) {
                delete pArea;
            }
        }
    }
    updateLoadingInfo();
    sArea::move();
}

__attribute__((weak)) void sAreaExt::updateLoadingInfo() {
    DDON_STUB("sAreaExt::updateLoadingInfo")
    /* stub */
}

void sAreaExt::jump(const MtDTI& dti) {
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

void sAreaExt::jumpStage(s32 stageNo) {
    jumpStage(stageNo, 0);
}

void sAreaExt::jumpViaMenu(const MtDTI& dti) {
    this->sArea::jump(dti);
}

void sAreaExt::jumpStage(s32 stageNo, s32 posNo) {
    if (mpStageList != nullptr && mpStageList->isLobby(stageNo)) {
        jumpStage(aLobby::DTI, stageNo, posNo);
    } else if (stageNo == 160) {
        jumpStage(aCharacterEditGame::DTI, stageNo, posNo);
    } else {
        jumpStage(aStage::DTI, stageNo, posNo);
    }
}

void sAreaExt::jumpStage(const MtDTI& dti, s32 stageNo, s32 posNo) {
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

bool sAreaExt::isExistStage(s32 stgNo) const {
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

s32 sAreaExt::getLobbyJumpPosNo() {
    static const s32 lobbyJumpPosNo[17] = {
        7,
        8,
        9,
        10,
        11,
        30,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        38,
        39,
        40,
        41,
    };
    return lobbyJumpPosNo[MtRandom::instance.nrand() % 17u];
}

bool sAreaExt::isAreaLoading() const {
    return static_cast<bool>(mLoadingInfo.data & 1u);
}

s32 sAreaExt::convertStageId(s32 stgNo) const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer() != nullptr) {
        return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(static_cast<u32>(stgNo)));
    } else {
        return 0;
    }
}

s32 sAreaExt::convertStageIndex(s32 stgNo) const {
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

bool sAreaExt::isPartsStage() {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return false;
    }
    if (pStg->getStageInfo() == nullptr) {
        return false;
    }
    return pStg->getStageInfo()->isCustom() || pStg->getStageInfo()->isRand();
}

bool sAreaExt::isPartsUsage() {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return false;
    }
    uStagePartsCtrl* pCtrl = pStg->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return false;
    }
    return pCtrl->isSetup();
}

u32 sAreaExt::getPartsNum() {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = pStg->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    return sGame::getInstance()->getStageCtrl().getAreaNum();
}

u32 sAreaExt::getPartsSize(u32 index) {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = pStg->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    s32 areaNo = -1;
    cStageCtrl::Area* pArea = sGame::getInstance()->getStageCtrl().getArea(index);
    if (pArea != nullptr) {
        areaNo = pArea->mAreaNo;
    }
    if (areaNo < 0) {
        return 0;
    }
    return pCtrl->getAreaSize(areaNo);
}

MT_CTSTR sAreaExt::getPartsFileName(u32 index) {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return nullptr;
    }
    uStagePartsCtrl* pCtrl = pStg->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return nullptr;
    }
    s32 areaNo;
    cStageCtrl::Area* pArea = sGame::getInstance()->getStageCtrl().getArea(index);
    if (pArea == nullptr) {
        return nullptr;
    }
    areaNo = pArea->mAreaNo;
    if (areaNo < 0) {
        return nullptr;
    }
    if (pCtrl->getMdlSdlPath(areaNo) != nullptr) {
        MtFilePath path(pCtrl->getMdlSdlPath(areaNo));
        return strstr(pCtrl->getMdlSdlPath(areaNo), path.getFileName());
    }
    return nullptr;
}

s32 sAreaExt::getPartsGroupNo(u32 index) {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = pStg->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    s32 groupNo = -1;
    cStageCtrl::Area* pArea = sGame::getInstance()->getStageCtrl().getArea(index);
    if (pArea != nullptr) {
        groupNo = pArea->mGroupNo;
    }
    return groupNo;
}

u32 sAreaExt::getStageAreaNo(MtVector3& pos) {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return 0;
    }
    uStageJointCtrl* pJntCtrl = pStg->getStageJointCtrl();
    if (pJntCtrl != nullptr) {
        MtVector3 real_pos = sWorldOffset::getInstance()->getRealPos(pos);
        return pJntCtrl->getInsideAreaNo(real_pos);
    }
    uStagePartsCtrl* pPtsCtrl = pStg->getStagePartsCtrl();
    if (pPtsCtrl != nullptr) {
        s32 x = 0;
        s32 z = 0;
        pPtsCtrl->calcPartsArea(pos, x, z);
        return z;
    }
    return 0;
}

uSoundOcclusion* sAreaExt::getSoundOcclusion() {
    aStage* pStg = getCurrentStage();
    if (pStg == nullptr) {
        return nullptr;
    }
    uStageJointCtrl* pJntCtrl = pStg->getStageJointCtrl();
    if (pJntCtrl != nullptr) {
        return pJntCtrl->getSoundOcclusion();
    }
    uStagePartsCtrl* pPtsCtrl = pStg->getStagePartsCtrl();
    if (pPtsCtrl != nullptr) {
        return pPtsCtrl->getSoundOcclusion();
    }
    return nullptr;
}

bool sAreaExt::isRandomStage() {
    return false;
}

bool sAreaExt::isMatchJumpArea(const MtDTI* dti) const {
    return dti == mpJumpArea;
}

u8 sAreaExt::getRecommendLevel(s32 stgNo) const {
    if (mpStageList == nullptr) {
        return 0;
    }
    rStageList::Info* pInfo = mpStageList->searchInfo(stgNo);
    if (pInfo == nullptr) {
        cStageToSpot* pData = sGame::getInstance()->getStageToSpot(stgNo);
        if (pData != nullptr) {
            return pData->mRecommendLevel;
        }
        return 0;
    }
    return pInfo->mRecommendLevel;
}

bool sAreaExt::isDisableCreateCharacter(s32 stgNo) const {
    stgNo -= 150;
    if (static_cast<unsigned int>(stgNo) <= 10) {
        return static_cast<bool>((1027u >> stgNo) & 1u);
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

const MtDTI& sAreaExt::getDTI() const {
    return sAreaExt::DTI;
}

