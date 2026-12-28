// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uStageMyRoom.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Pawn.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEquipData.h"
#include "cFurniture.h"
#include "cFurnitureMenuFlow.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpEquip.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAnimalData.h"
#include "rArchiveListArray.h"
#include "rFurnitureData.h"
#include "rFurnitureItem.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sReward.h"
#include "../../XFramework/sUnit.h"
#include "sUnitManager.h"
#include "uAnimal.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uStageMyRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageMyRoom::MyDTI uStageMyRoom::DTI("uStageMyRoom", &::cUnit::DTI, 2400ul, 0u, 0u);

MtObject* uStageMyRoom::MyDTI::newInstance() const {
    return new (16u) uStageMyRoom;
}

void* uStageMyRoom::operator new(size_t sz, u32 align) {
    return uStageMyRoom::getAllocator()->memAlloc(sz, align, uStageMyRoom::DTI.getID());
}

uStageMyRoom::uStageMyRoom() : mPartnerPawnId(0u), mPartnerPawnSlot(0u), mPawnEva(static_cast<u8>(0xFF)), mIsUnitFade(false), mIsWarpIn(false), mIsPawnInParty(false), mIsRewardEditOK(false), mIsLikabilityMax(false), mIsAlreadyPass(false), mIsLayoutFurniture(false), mIsCraftFurniture(false), mpFurniture(static_cast<cFurniture*>(nullptr)), mpFurnitureLayoutName(static_cast<rGUIMessage*>(nullptr)), mpFurnitureGroupName(static_cast<rGUIMessage*>(nullptr)), mpFurnitureItem(static_cast<rFurnitureItem*>(nullptr)), mpFurnitureLayout(static_cast<rFurnitureLayout*>(nullptr)), mpFurnitureGroup(static_cast<rFurnitureGroup*>(nullptr)), mpFurnitureData(static_cast<rFurnitureData*>(nullptr)), mIsMoveMenu(false), mPlayBgmAcquirementNo(0u), mpAnimalData(static_cast<rAnimalData*>(nullptr)) {
    mPatternId = 5;
    mAnimalList.mAutoDelete = false;
}

uStageMyRoom::~uStageMyRoom() {
}

void uStageMyRoom::setup() {
    this->cUnit::mRno = this->cUnit::mRno & 0xFFFF0000u;
    mIsWarpIn = false;
    mIsPawnInParty = false;
    mIsRewardEditOK = false;
}

void uStageMyRoom::move() {
    if (this->cUnit::mRno0 == 1) {
        moveMain();
        uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
        if (t0 != nullptr) {
            if (t0->mpEquip != nullptr) {
                t0->mpEquip->setWeaponDisp(nWeapon::WPN_MODEL_ALL, false);
                t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 4u);
                t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 6u);
            }
        }
    } else {
        if (this->cUnit::mRno0 == 0) {
            initAnimal();
            this->cUnit::mRno0 = 1;
            uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
            if (t0 != nullptr) {
                if (t0->mpEquip != nullptr) {
                    t0->mpEquip->setWeaponDisp(nWeapon::WPN_MODEL_ALL, false);
                    t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 4u);
                    t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 6u);
                }
            }
        } else {
            uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
            if (t0 != nullptr) {
                if (t0->mpEquip != nullptr) {
                    t0->mpEquip->setWeaponDisp(nWeapon::WPN_MODEL_ALL, false);
                    t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 4u);
                    t0->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 6u);
                }
            }
        }
    }
}

void uStageMyRoom::moveMain() {
    if (!sArea::getInstance()->mpArea[2]->cArea::isInit()) {
        return;
    }
    movePartnerPawn();
    if (mpFurniture != nullptr) {
        mFurnitureMenuFlow.move(*mpFurniture);
        mpFurniture->move();
        bool t0 = mFurnitureMenuFlow.isMove();
        if (mIsMoveMenu != t0) {
            sOmManager::getInstance()->mOmCtrlFreq = !t0 ? 30u : 5u;
            mIsMoveMenu = t0;
        }
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x > 2040.0f) {
                if (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z > 60.0f) {
                    if (470.0f > sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(118u, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), false);
                    }
                }
            }
        }
    } else {
        bool t0 = mFurnitureMenuFlow.isMove();
        if (mIsMoveMenu != t0) {
            sOmManager::getInstance()->mOmCtrlFreq = !t0 ? 30u : 5u;
            mIsMoveMenu = t0;
        }
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x > 2040.0f) {
                if (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z > 60.0f) {
                    if (470.0f > sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(118u, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), false);
                    }
                }
            }
        }
    }
}

void uStageMyRoom::initAnimal() {
    MT_CHAR path[1024];
    snprintf(path, 1024, "scr\\st%04d\\etc\\st%04d", sGame::getInstance()->getStageNo(), sGame::getInstance()->getStageNo());
    mpAnimalData = static_cast<rAnimalData*>(sArchiveManager::getInstance()->createRes(rAnimalData::DTI, path, 1, false));
    createAnimal();
}

__attribute__((weak)) void uStageMyRoom::movePartnerPawn() {
    DDON_STUB("uStageMyRoom::movePartnerPawn")
    /* stub */
}

u32 uStageMyRoom::getMyRoomBgmListByIndex(u32 index) {
    if (index < mBgmAcquirementNoList.mLength) {
        return static_cast<CDataCommonU32*>(mBgmAcquirementNoList.mpArray[index])->m_unvalue;
    } else {
        return 0;
    }
}

u32 uStageMyRoom::getMyRoomBgmListCount() {
    return mBgmAcquirementNoList.mLength;
}

u32 uStageMyRoom::getMyRoomBgmNowPlayAbilityNumber() {
    return mPlayBgmAcquirementNo;
}

bool uStageMyRoom::setMyRoomOption(const CMyRoomOption& opt) {
    mPlayBgmAcquirementNo = opt.m_unBgmAcquirementNo;
    u32 len = opt.m_BgmAcquirementNoList.length();
    for (u32 i = 0; i < len; i++) {
        CDataCommonU32* pdata = new (16u) CDataCommonU32();
        pdata->m_unvalue = opt.m_BgmAcquirementNoList.at(i)->m_unvalue;
        mBgmAcquirementNoList.add(pdata);
    }
    return true;
}

void uStageMyRoom::kill() {
    releaseFurniture();
    if (mpAnimalData != nullptr) {
        mpAnimalData->release();
        mpAnimalData = nullptr;
    }
    clearAnimal();
    if (mBgmAcquirementNoList.mLength != 0) {
        u32 v0_0 = mBgmAcquirementNoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mBgmAcquirementNoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mBgmAcquirementNoList.mpArray[i0_3];
                v1_0 = mBgmAcquirementNoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mBgmAcquirementNoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mBgmAcquirementNoList.mpArray));
    }
    mBgmAcquirementNoList.mpArray = nullptr;
    mBgmAcquirementNoList.mBufsiz = 0;
    mBgmAcquirementNoList.mLength = 0;
    sOmManager::getInstance()->mOmCtrlFreq = 30;
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
}

void uStageMyRoom::releaseFurniture() {
    mFurnitureMenuFlow.end();
    if (mpFurnitureData != nullptr) {
        mpFurnitureData->release();
        mpFurnitureData = nullptr;
    }
    if (mpFurnitureGroup != nullptr) {
        mpFurnitureGroup->release();
        mpFurnitureGroup = nullptr;
    }
    if (mpFurnitureLayout != nullptr) {
        mpFurnitureLayout->release();
        mpFurnitureLayout = nullptr;
    }
    if (mpFurnitureItem != nullptr) {
        mpFurnitureItem->release();
        mpFurnitureItem = nullptr;
    }
    if (mpFurnitureGroupName != nullptr) {
        mpFurnitureGroupName->release();
        mpFurnitureGroupName = nullptr;
    }
    if (mpFurnitureLayoutName != nullptr) {
        mpFurnitureLayoutName->release();
        mpFurnitureLayoutName = nullptr;
    }
    if (mpFurniture != nullptr) {
        delete mpFurniture;
        mpFurniture = nullptr;
    }
}

void uStageMyRoom::updatePtr() {
    mFurnitureMenuFlow.updatePtr();
    for (u32 i = 0; i < mAnimalList.length(); i++) {
        uAnimal* anml = mAnimalList[i];
        if (anml != nullptr && !anml->isEnable()) {
            mAnimalList[i] = nullptr;
        }
    }
}

void uStageMyRoom::bootFurnitureMenu() {
    if (mpFurniture) {
        const u32 partner_pawn_id = getPartnerPawnId();
        const cPawnListParam *const pawn_list_param = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnListParamMyPawn(partner_pawn_id);
        if (pawn_list_param) {
            const CPawnListData &pawn_list_data = pawn_list_param->m_PawnListData;
            const MT_CTSTR pawn_name = pawn_list_param->m_wstrName;
            const u32 pawn_job_id = pawn_list_data.m_ucJob;
            const u32 pawn_job_level = pawn_list_data.m_unLevel;
            const u32 pawn_craft_level = pawn_list_data.m_unCraftRank;
            mFurnitureMenuFlow.start(*mpFurniture, mpFurnitureGroup, mpFurnitureGroupName, mpFurnitureLayout, mpFurnitureLayoutName, pawn_name, pawn_job_id, pawn_job_level, pawn_craft_level);
        }
    }
}

bool uStageMyRoom::isBootFurnitureMenu() const {
    return static_cast<const cFurnitureMenuFlow&>(mFurnitureMenuFlow).isMove();
}

bool uStageMyRoom::isRoomWearCamera() const {
    return static_cast<const cFurnitureMenuFlow&>(mFurnitureMenuFlow).isRoomWearCamera();
}

void uStageMyRoom::loadFurniture() {
    initFurniture();
    if (mpFurniture == nullptr) {
        return;
    }
    mpFurniture->init();
}

void uStageMyRoom::initFurniture() {
    MT_CHAR path[1024];
    snprintf(path, 1024ul, "scr\\st%04d\\etc\\st%04d", sGame::getInstance()->getStageNo(), sGame::getInstance()->getStageNo());
    mpFurnitureData = static_cast<rFurnitureData*>(sArchiveManager::getInstance()->createRes(rFurnitureData::DTI, path, 1u, false));
    mpFurnitureGroup = static_cast<rFurnitureGroup*>(sArchiveManager::getInstance()->createRes(rFurnitureGroup::DTI, "param\\furniture_group", 1u, false));
    mpFurnitureLayout = static_cast<rFurnitureLayout*>(sArchiveManager::getInstance()->createRes(rFurnitureLayout::DTI, "param\\furniture_layout", 1u, false));
    mpFurnitureItem = static_cast<rFurnitureItem*>(sArchiveManager::getInstance()->createRes(rFurnitureItem::DTI, "param\\furniture_item", 1u, false));
    mpFurnitureGroupName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rGUIMessage::DTI, "ui\\00_message\\common\\furniture_group_name", 1u, false));
    mpFurnitureLayoutName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rGUIMessage::DTI, "ui\\00_message\\common\\furniture_layout_name", 1u, false));
    if (mpFurniture != nullptr) {
        delete mpFurniture;
        mpFurniture = nullptr;
    }
    mpFurniture = new (16u) cFurniture;
}

bool uStageMyRoom::isSetOm(u32 om_id) {
    if (mpFurniture != nullptr) {
        return mpFurniture->isSetOm(om_id);
    } else {
        return false;
    }
}

void uStageMyRoom::checkRoomWear() {
    if (mpFurniture == nullptr) {
        return;
    }
    mpFurniture->setRoomWear();
}

void uStageMyRoom::checkRoomWearTrial() {
    if (mpFurniture == nullptr) {
        return;
    }
    mpFurniture->setRoomWearTrial();
}

void uStageMyRoom::clearAnimal() {
    for (u32 i = 0; i < mAnimalList.length(); i++) {
        uAnimal* anml = mAnimalList[i];
        if (anml != nullptr) {
            anml->kill();
            mAnimalList[i] = nullptr;
        }
    }
    mAnimalList.deleteAll(true);
    mPatternId = PATTERN_NONE;
}

__attribute__((weak)) void uStageMyRoom::createAnimalPtn(u32 pattern_id) {
    DDON_STUB("uStageMyRoom::createAnimalPtn")
    /* stub */
}

void uStageMyRoom::copyItemParam(cContextInstHm* pContext, bool isInit, u32 pawnId) {
    if (pawnId != 0 && pawnId != mPartnerPawnId) {
        return;
    }
    for (u32 i = 0; i < 7; i++) {
        cItemParam* pItemParam = const_cast<cItemParam*>(cContextInterface::getContextEquip(pContext).getEquipParam(i + 3, 1, true));
        if (pItemParam != nullptr) {
            if (isInit || i != 0) {
                mItemParam[1][i].copyParam(pItemParam);
            }
            if (i == 0) {
                mItemParamHead[1].copyParam(pItemParam);
            }
        }
        pItemParam = const_cast<cItemParam*>(cContextInterface::getContextEquip(pContext).getEquipParam(i + 3, 1, true));
        if (pItemParam != nullptr) {
            if (isInit || i != 0) {
                mItemParam[0][i].copyParam(pItemParam);
            }
            if (i == 0) {
                mItemParamHead[0].copyParam(pItemParam);
            }
        }
    }
}

void uStageMyRoom::setItemParam(u32 index, cItemParam* pItemParam, u32 type) {
    mItemParam[type][index].copyParam(pItemParam);
}

void uStageMyRoom::setItemParamHead(cItemParam* pItemParam, u32 type) {
    mItemParamHead[type].copyParam(pItemParam);
}

void uStageMyRoom::setFadeOutUnit(bool isFade) {
    if (mIsUnitFade == isFade) {
        return;
    }
    mIsUnitFade = isFade;
    uControlNpc* pCtrlNpc = getCtrlPartner();
    if (!pCtrlNpc) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pCtrlNpc->getObjModel());
    if (!pNpc) {
        return;
    }
    f32 rate = 0.0f;
    bool dispGauge = false;
    if (!isFade) {
        rate = 1.0f;
        dispGauge = true;
    }
    pNpc->startChangeTrp(rate, 30.0f);
    pNpc->setDispGauge(dispGauge);
    sPlayerManager::getInstance()->getMyPlayer()->startChangeTrp(rate, 30.0f);
}

const MtDTI& uStageMyRoom::getDTI() const {
    return uStageMyRoom::DTI;
}

template MtTypedArray<uAnimal>::~MtTypedArray();

