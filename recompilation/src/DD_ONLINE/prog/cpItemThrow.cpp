// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpItemThrow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "sArchiveManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uJobEquip.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand ItemHoldCommandJob[3] = {
    {4294967295, 4294967295, 28, 1, 0, 1, 0, 65535, 65535, 4, 152, 0, 255, false},
    {4294967295, 4294967295, 28, 1, 0, 2, 0, 65535, 65535, 4, 152, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

const MtDTI& cpItemThrow::getDTI() const {
    return cpItemThrow::DTI;
}

void* cpItemThrow::operator new(size_t sz, u32 align) {
    return cpItemThrow::getAllocator()->memAlloc(sz, align, cpItemThrow::DTI.getID());
}

cpItemThrow::cpItemThrow() {
    mIsItemMode = false;
    mIsRequestThrowAct = false;
    mpItemModel = nullptr;
    mpHuman = nullptr;
    mThrowItemUId = "";
    mItemReqKeepTime = 0.0f;
    mThrowItemId = 0;
    mBackUpItemTblList.elems[3] = nullptr;
    mBackUpItemTblList.elems[2] = nullptr;
    mBackUpItemTblList.elems[1] = nullptr;
    mBackUpItemTblList.elems[0] = nullptr;
}

cpItemThrow::~cpItemThrow() {
}

void cpItemThrow::setup() {
    this->cpComponent::setup();
}

void cpItemThrow::kill() {
}

void cpItemThrow::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpHuman = static_cast<uHuman*>(pOwner);
}

void cpItemThrow::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpHuman != nullptr) {
        if (!mpHuman->isEnable()) {
            mpHuman = nullptr;
        }
    }
    if (mpItemModel == nullptr) {
        return;
    }
    if (mpItemModel->isEnable()) {
        return;
    }
    mpItemModel = nullptr;
}

bool cpItemThrow::requestThrowItem(u32 id, MT_CTSTR uid) {
    if (!mIsItemMode) {
        if (!mIsRequestThrowAct && !sPlayerManager::getInstance()->isItemSeal(mpHuman)) {
            mThrowItemId = id;
            mThrowItemUId = uid;
            mIsRequestThrowAct = true;
            mItemReqKeepTime = 90.0f;
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void cpItemThrow::checkItemMode() {
    DDON_STUB("cpItemThrow::checkItemMode")
    /* stub */
}

MT_CTSTR cpItemThrow::getNowThrowItemUId() const {
    if (!mIsItemMode && !mIsRequestThrowAct) {
        return "";
    }
    return mThrowItemUId;
}

void cpItemThrow::changeCommandItemTbl() {
    if (mpHuman->mpKeyCommand == nullptr) {
        return;
    }
    mBackUpItemTblList.elems[0] = mpHuman->mpKeyCommand->mpCommandTbl[0];
    mBackUpItemTblList.elems[1] = mpHuman->mpKeyCommand->mpCommandTbl[1];
    mBackUpItemTblList.elems[2] = mpHuman->mpKeyCommand->mpCommandTbl[2];
    mBackUpItemTblList.elems[3] = mpHuman->mpKeyCommand->mpCommandTbl[3];
    mpHuman->mpKeyCommand->setCommandTbl(0, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(1, ItemHoldCommandJob);
}

void cpItemThrow::offItemMode() {
    if (mpHuman == nullptr) {
        return;
    }
    mIsItemMode = false;
    cContextInterface::subCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2));
    cpKeyCommand* pCpKeyCommand = mpHuman->mpKeyCommand;
    if (pCpKeyCommand == nullptr) {
        return;
    }
    pCpKeyCommand->setCommandTbl(0, mBackUpItemTblList.elems[0]);
    pCpKeyCommand->setCommandTbl(1, mBackUpItemTblList.elems[1]);
    pCpKeyCommand->setCommandTbl(2, mBackUpItemTblList.elems[2]);
    pCpKeyCommand->setCommandTbl(3, mBackUpItemTblList.elems[3]);
}

void cpItemThrow::createItemOmModel() {
    releaseItemModel();
    rModel* pMod = nullptr;
    MtVector3 angle(50.0f, 0.0f, 0.0f);
    MtVector3 offset(-10.0f, -3.0f, 5.0f);
    switch (mThrowItemId) {
    case 52:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR0", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9400:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR10", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9399:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR8", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9393:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR2", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9394:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR3", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9395:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR4", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9396:
        angle = MtVector3::Zero;
        offset = MtVector3(-10.0f, -5.0f, 2.0f);
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR5", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9398:
        angle = MtVector3(0.0f, 0.0f, 0.0f);
        offset = MtVector3(-10.0f, -3.0f, -1.0f);
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR7", "SHL_MOD_GR_I0", 1, false));
        break;
    case 9397:
        angle = MtVector3(0.0f, 0.0f, -90.0f);
        offset = MtVector3(-8.0f, -8.0f, 2.0f);
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR9", "SHL_MOD_GR_I0", 1, false));
        break;
    default:
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes("SHL_common_GR0", "SHL_MOD_GR_I0", 1, false));
        break;
    }
    angle.x *= 0.0174532942f;
    angle.y *= 0.0174532942f;
    angle.z *= 0.0174532942f;
    if (pMod != nullptr) {
        mpItemModel = static_cast<uDDOModel*>(sUnitManager::newDDOModel(uJobEquip::DTI, nullptr).mpUnit);
        mpItemModel->setModel(pMod);
        mpItemModel->setParentFlags(0);
        mpItemModel->setParentFlags(1);
        mpItemModel->setParent(mpHuman, 8);
        mpItemModel->setPos(offset);
        mpItemModel->setAngle(angle);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(mpHuman->getMoveLine())), mpItemModel, sUnitExt::GPT_PLAYER_SUB1);
        mpHuman->addSpecialEquipArray(mpItemModel);
        pMod->release();
    }
}

void cpItemThrow::releaseItemModel() {
    // Approximate from the ELF
    uDDOModel* v0_3 = mpItemModel;
    if (v0_3 != nullptr) {
        uHuman* v0_4 = mpHuman;
        u32 v0_0 = v0_4->mSpecialEquipArray.mLength;
        uDDOModel* v6_4;
        if (v0_0 == 0) {
            v6_4 = v0_3;
        } else {
            MtObject* * v0_1 = v0_4->mSpecialEquipArray.mpArray;
            unsigned int i0_2 = 0;
            u32 v3_0;
            unsigned int v3_8;
            unsigned int v4_1;
            u32 v4_2;
            unsigned int v4_3;
            for (;;) {
                if (v0_3 == v0_1[i0_2]) {
                    if (!v0_4->mSpecialEquipArray.mAutoDelete) {
                        v3_0 = v0_0;
                    } else {
                        delete v0_3;
                        v3_0 = v0_4->mSpecialEquipArray.mLength;
                    }
                    v3_8 = i0_2 + 1u;
                    if (v3_8 < v3_0) {
                        v4_1 = v3_8;
                        v4_2 = v3_0;
                        v4_3 = i0_2;
                        for (;;) {
                            v0_4->mSpecialEquipArray.mpArray[v4_3] = v0_4->mSpecialEquipArray.mpArray[v4_1];
                            if (v4_2 != (v4_1 + 1u)) {
                                v4_3 = v4_1;
                                v4_1 = v4_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    v0_4->mSpecialEquipArray.mLength = v3_0 - 1u;
                    v6_4 = mpItemModel;
                    break;
                } else {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        v6_4 = v0_3;
                        break;
                    }
                }
            }
        }
        sUnit::getInstance()->remove(static_cast<cUnit*>(v6_4));
        if (mpItemModel != nullptr) {
            delete mpItemModel;
            mpItemModel = nullptr;
        }
    }
}

inline cpItemThrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpItemThrow::MyDTI cpItemThrow::DTI("cpItemThrow", &::cpComponent::DTI, 152ul, 0u, 0u);

MtObject* cpItemThrow::MyDTI::newInstance() const {
    return new (16u) cpItemThrow;
}

