// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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

const MtDTI& uStageMyRoom::getDTI() const {
    return uStageMyRoom::DTI;
}

void* uStageMyRoom::operator new(size_t sz, u32 align) {
    return uStageMyRoom::getAllocator()->memAlloc(sz, align, uStageMyRoom::DTI.getID());
}

uStageMyRoom::uStageMyRoom() : mPartnerPawnId(0u), mPartnerPawnSlot(0u), mPawnEva(static_cast<u8>(0xFF)), mIsUnitFade(false), mIsWarpIn(false), mIsPawnInParty(false), mIsRewardEditOK(false), mIsLikabilityMax(false), mIsAlreadyPass(false), mIsLayoutFurniture(false), mIsCraftFurniture(false), mpFurniture(static_cast<cFurniture*>(nullptr)), mpFurnitureLayoutName(static_cast<rGUIMessage*>(nullptr)), mpFurnitureGroupName(static_cast<rGUIMessage*>(nullptr)), mpFurnitureItem(static_cast<rFurnitureItem*>(nullptr)), mpFurnitureLayout(static_cast<rFurnitureLayout*>(nullptr)), mpFurnitureGroup(static_cast<rFurnitureGroup*>(nullptr)), mpFurnitureData(static_cast<rFurnitureData*>(nullptr)), mIsMoveMenu(false), mPlayBgmAcquirementNo(0u), mpAnimalData(static_cast<rAnimalData*>(nullptr)) {
    mPatternId = 5;
    mAnimalList.mAutoDelete = false;
}

__attribute__((noinline)) uStageMyRoom::~uStageMyRoom() {
    DDON_STUB("uStageMyRoom::~uStageMyRoom")
    /* stub */
}

void uStageMyRoom::setup() {
    this->cUnit::mRno = this->cUnit::mRno & 0xFFFF0000u;
    mIsWarpIn = false;
    mIsPawnInParty = false;
    mIsRewardEditOK = false;
}

__attribute__((weak)) void uStageMyRoom::move() {
    DDON_STUB("uStageMyRoom::move")
    /* stub */
}

void uStageMyRoom::kill() {
    // Approximate from the ELF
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

void uStageMyRoom::updatePtr() {
    // Approximate from the ELF
    mFurnitureMenuFlow.updatePtr();
    u32 v0_0 = mAnimalList.mLength;
    if (v0_0 != 0) {
        for (unsigned int i0_1 = 0;;) {
            if (mAnimalList.getBuffer()[static_cast<int>(i0_1)] != nullptr) {
                if (!static_cast<cUnit*>(mAnimalList.getBuffer()[static_cast<int>(i0_1)])->isEnable()) {
                    mAnimalList.getBuffer()[static_cast<int>(i0_1)] = nullptr;
                }
            }
            if ((i0_1 + 1u) < v0_0) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void uStageMyRoom::moveMain() {
    DDON_STUB("uStageMyRoom::moveMain")
    /* stub */
}

__attribute__((weak)) void uStageMyRoom::copyItemParam(cContextInstHm* pContext, bool isInit, u32 pawnId) {
    DDON_STUB("uStageMyRoom::copyItemParam")
    /* stub */
}

__attribute__((weak)) void uStageMyRoom::setItemParam(u32 index, cItemParam* pItemParam, u32 type) {
    DDON_STUB("uStageMyRoom::setItemParam")
    /* stub */
}

void uStageMyRoom::setItemParamHead(cItemParam* pItemParam, u32 type) {
    mItemParamHead[type].copyParam(pItemParam);
}

__attribute__((weak)) void uStageMyRoom::setFadeOutUnit(bool isFade) {
    DDON_STUB("uStageMyRoom::setFadeOutUnit")
    /* stub */
}

__attribute__((weak)) void uStageMyRoom::movePartnerPawn() {
    DDON_STUB("uStageMyRoom::movePartnerPawn")
    /* stub */
}

void uStageMyRoom::loadFurniture() {
    initFurniture();
    if (mpFurniture == nullptr) {
        return;
    }
    mpFurniture->init();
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

__attribute__((weak)) void uStageMyRoom::bootFurnitureMenu() {
    DDON_STUB("uStageMyRoom::bootFurnitureMenu")
    /* stub */
}

bool uStageMyRoom::isBootFurnitureMenu() const {
    return static_cast<const cFurnitureMenuFlow&>(mFurnitureMenuFlow).isMove();
}

bool uStageMyRoom::isRoomWearCamera() const {
    return static_cast<const cFurnitureMenuFlow&>(mFurnitureMenuFlow).isRoomWearCamera();
}

__attribute__((weak)) bool uStageMyRoom::setMyRoomOption(const CMyRoomOption& opt) {
    DDON_STUB("uStageMyRoom::setMyRoomOption")
    return {};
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

__attribute__((weak)) void uStageMyRoom::initFurniture() {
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

__attribute__((weak)) void uStageMyRoom::releaseFurniture() {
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

__attribute__((weak)) void uStageMyRoom::initAnimal() {
    DDON_STUB("uStageMyRoom::initAnimal")
    /* stub */
}

__attribute__((weak)) void uStageMyRoom::clearAnimal() {
    // Approximate from the ELF
    if (mAnimalList.mLength == 0) {
        if (mAnimalList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnimalList.mpArray));
        }
        mAnimalList.mpArray = nullptr;
        mAnimalList.mBufsiz = 0;
        mAnimalList.mLength = 0;
        mPatternId = 5;
        return;
    } else {
        u32 v0_0 = mAnimalList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAnimalList.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<uAnimal*>(mAnimalList.getBuffer()[static_cast<int>(i0_3)])->kill();
                mAnimalList.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                v1_0 = mAnimalList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 == 0) {
            if (mAnimalList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnimalList.mpArray));
            }
            mAnimalList.mpArray = nullptr;
            mAnimalList.mBufsiz = 0;
            mAnimalList.mLength = 0;
            mPatternId = 5;
            return;
        } else {
            u32 v3_0 = v1_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mAnimalList.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mAnimalList.mpArray[i3_3];
                    v4_0 = mAnimalList.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            if (mAnimalList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnimalList.mpArray));
            }
            mAnimalList.mpArray = nullptr;
            mAnimalList.mBufsiz = 0;
            mAnimalList.mLength = 0;
            mPatternId = 5;
            return;
        }
    }
}

__attribute__((weak)) void uStageMyRoom::createAnimalPtn(u32 pattern_id) {
    DDON_STUB("uStageMyRoom::createAnimalPtn")
    /* stub */
}

inline uStageMyRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageMyRoom::MyDTI uStageMyRoom::DTI("uStageMyRoom", &::cUnit::DTI, 2400ul, 0u, 0u);

MtObject* uStageMyRoom::MyDTI::newInstance() const {
    return new (16u) uStageMyRoom;
}

template MtTypedArray<uAnimal>::~MtTypedArray();

