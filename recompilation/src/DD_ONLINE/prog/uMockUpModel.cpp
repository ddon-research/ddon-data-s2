// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <system_error>
#include "uMockUpModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cActList.h"
#include "cAction.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEquip.h"
#include "cpIKCtrl.h"
#include "cpJointEx2.h"
#include "cpMotionFilter.h"
#include "cpPivotCtrl.h"
#include "cpRootComponent.h"
#include "cpTinyChain.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../XFramework/nMotion.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rIKCtrl.h"
#include "rItemList.h"
#include "rJointEx2.h"
#include "rMotionFilter.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "sContextManager.h"
#include "sItemManager.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cMockActPauseStop::getDTI() const {
    return cMockActPauseStop::DTI;
}

void cMockActPauseStop::init() {
    this->cAction::init();
}

void cMockActPauseStop::move() {
    this->cAction::move();
    if (this->cAction::mRno0 != 0) {
        return;
    }
    cpActionManager* t0 = mpActMgr;
    u32 motNo = t0->mActExParam.mUParam[1];
    if (motNo != 0xFFFF) {
        mpModel->setDDOMotion(MOT_BASE, motNo, true, 1u, t0->mActExParam.mFParam[1], 0.0f, 1.0f);
        mpModel->setDDOMotion(MOT_BLEND3, (motNo & 0xFFFFF1FFu) | 3072u, false, 0u, 0.0f, 0.0f, 1.0f);
        mpModel->setMotionFrame(0u, t0->mActExParam.mFParam[0]);
        mpModel->setMotionFrame(3u, t0->mActExParam.mFParam[0]);
        mpModel->setMotionSpeed(0u, 0.0f);
        mpModel->setMotionSpeed(3u, 0.0f);
    }
}

void cMockActPauseStop::final() {
    this->cAction::final();
}

MtObject* cMockActPauseStop::MyDTI::newInstance() const {
    return new (16u) cMockActPauseStop;
}

const MtDTI& cMockActWait::getDTI() const {
    return cMockActWait::DTI;
}

cMockActWait::~cMockActWait() {
}

void cMockActWait::init() {
    this->cAction::init();
}

void cMockActWait::move() {
    this->cAction::move();
    switch (this->cAction::mRno0) {
        case 0:
        {
            unsigned int t0 = mpActMgr->mActExParam.mUParam[0];
            u32 OldActNo = mpModel->getActMgrPtr()->getActionNoOld();
            mWaitMotionEnd = false;
            if (OldActNo != 0xFFFFFFFFu) {
                if (t0 != 1) {
                    const cActParam* pActParamOld = mpModel->getActMgrPtr()->getActParam(OldActNo);
                    if (pActParamOld != nullptr) {
                        if (pActParamOld->getParam2() != 0xFFFF) {
                            mpModel->setDDOMotion(MOT_BASE, pActParamOld->getParam2(), true, 1u, 10.0f, 0.0f, 1.0f);
                            mWaitMotionEnd = true;
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        }
                    } else {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    }
                } else {
                    const cActParam* t3 = mpModel->getActMgrPtr()->getActParam();
                    if (t3 != nullptr) {
                        mpModel->setDDOMotion(MOT_BASE, t3->getParam0(), true, 1u, 0.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = 3;
                    } else {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    }
                }
            } else {
                const cActParam* t3 = mpModel->getActMgrPtr()->getActParam();
                if (t3 != nullptr) {
                    mpModel->setDDOMotion(MOT_BASE, t3->getParam0(), true, 1u, 0.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = 3;
                } else {
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            break;
        }
        case 1:
        {
            if (mWaitMotionEnd) {
                if (mpModel->mMotion[0].isMotionEnd()) {
                    mWaitMotionEnd = false;
                    const cActParam* t1 = mpModel->getActMgrPtr()->getActParam();
                    if (t1 != nullptr) {
                        if (t1->getParam1() != 0xFFFF) {
                            mpModel->setDDOMotion(MOT_BASE, t1->getParam1(), true, 1u, 10.0f, 0.0f, 1.0f);
                            mWaitMotionEnd = true;
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        }
                    } else {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    }
                }
            } else {
                mWaitMotionEnd = false;
                const cActParam* t1 = mpModel->getActMgrPtr()->getActParam();
                if (t1 != nullptr) {
                    if (t1->getParam1() != 0xFFFF) {
                        mpModel->setDDOMotion(MOT_BASE, t1->getParam1(), true, 1u, 10.0f, 0.0f, 1.0f);
                        mWaitMotionEnd = true;
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    } else {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    }
                } else {
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            break;
        }
        case 2:
        {
            if (mWaitMotionEnd) {
                if (mpModel->mMotion[0].isMotionEnd()) {
                    const cActParam* t2 = mpModel->getActMgrPtr()->getActParam();
                    if (t2 != nullptr) {
                        mpModel->setDDOMotion(MOT_BASE, t2->getParam0(), true, 1u, 10.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    }
                }
            } else {
                const cActParam* t2 = mpModel->getActMgrPtr()->getActParam();
                if (t2 != nullptr) {
                    mpModel->setDDOMotion(MOT_BASE, t2->getParam0(), true, 1u, 10.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            break;
        }
        case 3:
        {
            endAction();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cMockActWait::final() {
    this->cAction::final();
}

MtObject* cMockActWait::MyDTI::newInstance() const {
    return new (16u) cMockActWait;
}

const MtDTI& uMockUpModel::getDTI() const {
    return uMockUpModel::DTI;
}

uMockUpModel::uMockUpModel() {
    mKeyFrameNum = 10;
    mpCharacterEdit = nullptr;
    mpTinyChain = nullptr;
    mpMotionFilter = nullptr;
    mpJointEx2 = nullptr;
    mpEquip = nullptr;
    setRCNEnable(true);
    setFromTextureCalcTangent(true);
    for (u32 i = 0; i < 15; ++i) {
        uMockUpModel::stRequest& req = mReq[i];
        req.mTicket = sArchiveManager::INVALID_TICKET;
        req.mIsLoading = false;
        req.mIsOff = false;
    }
    mIsMannequinMode = false;
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    if (pContext != nullptr) {
        mSex = cContextInterface::getSex(pContext) & 1;
    } else {
        mSex = 0;
    }
    mpResource = nullptr;
    mSetInitAction = false;
    mIsGrassWind = false;
    mSimResetReq = false;
    mUpdateBodyReq = false;
    mpIKCtrl = nullptr;
    mpMotionParam = nullptr;
    mIsStartPause = false;
    mStartPauseMotNo = 0;
    mStartPauseMotFrame = 0.0f;
    mStartPauseMotHokan = -1.0f;
    mFrameCount = 0;
}

uMockUpModel::~uMockUpModel() {
    for (u32 i = 0; i < 15; i++) {
        if (mReq[i].mTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(mReq[i].mTicket);
            mReq[i].mTicket = sArchiveManager::INVALID_TICKET;
        }
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (mpMotionParam != nullptr) {
        mpMotionParam->release();
        mpMotionParam = nullptr;
    }
}

__attribute__((weak)) void uMockUpModel::createComponent() {
    DDON_STUB("uMockUpModel::createComponent")
    /* stub */
}

void uMockUpModel::setupComponentPtr() {
    this->uDDOModel::setupComponentPtr();
    mpCharacterEdit = static_cast<cpCharacterEdit*>(mComponentMgr.find(cpCharacterEdit::DTI, true));
    mpTinyChain = static_cast<cpTinyChain*>(mComponentMgr.find(cpTinyChain::DTI, true));
    mpMotionFilter = static_cast<cpMotionFilter*>(mComponentMgr.find(cpMotionFilter::DTI, true));
    mpJointEx2 = static_cast<cpJointEx2*>(mComponentMgr.find(cpJointEx2::DTI, true));
    mpEquip = static_cast<cpEquip*>(mComponentMgr.find(cpEquip::DTI, true));
    mpIKCtrl = static_cast<cpIKCtrl*>(mComponentMgr.find(cpIKCtrl::DTI, true));
}

__attribute__((weak)) void uMockUpModel::setup() {
    DDON_STUB("uMockUpModel::setup")
    /* stub */
}

void uMockUpModel::move() {
    // Approximate from the ELF
    mpPivotCtrl->before();
    mMayaScale = true;
    mForceScale = true;
    if (mUpdateBodyReq) {
        updateBody(true);
        mUpdateBodyReq = false;
    }
    updateEquipLoad();
    if (mpCharacterEdit != nullptr) {
        if (mpMotionFilter != nullptr) {
            if (mpCharacterEdit->mpResource != nullptr) {
                if (mpCharacterEdit->mpResource->mpEditParam != nullptr) {
                    mpMotionFilter->mSex = mpCharacterEdit->mpResource->mpEditParam->mBodyType;
                    mpMotionFilter->setManWoman(mpCharacterEdit->mpResource->mpEditParam->mMotionFilter.getValue());
                    mpMotionFilter->update();
                }
            }
        }
    }
    updateArmIK();
    this->uDDOModel::move();
    if (mpJointEx2 != nullptr) {
        mpJointEx2->update();
    }
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->updateIKHandle();
    }
    if (mSimResetReq) {
        mSimResetReq = false;
        if (mpEquip != nullptr) {
            mpEquip->resetSimulation();
        }
        if (mpTinyChain != nullptr) {
            mpTinyChain->reset();
        }
    }
    if (mpEquip != nullptr) {
        mpEquip->setGrassWind(mIsGrassWind);
    }
    mpPivotCtrl->after();
    requestCommandCacheReset();
    if (mFrameCount != 10) {
        mFrameCount = mFrameCount + 1u;
    }
}

void uMockUpModel::after() {
    if (mpEquip != nullptr) {
        uWeapon* pWpn;
        for (u32 i = 0; i < 4; i++) {
            pWpn = mpEquip->getWeapon(i);
            if (pWpn != nullptr) {
                pWpn->callbackUpdateMatrix();
            }
        }
        pWpn = mpEquip->getLantern();
        if (pWpn != nullptr) {
            pWpn->callbackUpdateMatrix();
        }
    }
    // workaround
    if ((mDDOModelFlag & 1) != 0) {
        setDisp(true);
    }
}

void uMockUpModel::updateBody(bool SetInitAction) {
    if (mpCharacterEdit != nullptr) {
        if (mpMotionFilter != nullptr) {
            mpMotionFilter->removeConstraint();
        }
        if (mpIKCtrl != nullptr) {
            mpIKCtrl->deleteConstraint();
        }
        mpCharacterEdit->updateBody(true);
        if (mpCharacterEdit->mpResource != nullptr) {
            if (mpCharacterEdit->mpResource->mpEditParam != nullptr) {
                if (mpCharacterEdit->mpResource->mpEditParam->mBodyType != 0) {
                    mSex = 1;
                } else {
                    mSex = 0;
                }
            }
        }
    }
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->init();
    }
    if ((mpMotionFilter = static_cast<cpMotionFilter*>(mComponentMgr.find(cpMotionFilter::DTI, true))) != nullptr) {
        cResource* t0 = sArchiveManager::getInstance()->createRes("Human", "RES_ID_MOTION_FILTER_MOT_FILTER", 1u, false);
        if (t0 != nullptr) {
            mpMotionFilter->setResource(static_cast<rMotionFilter*>(t0));
            t0->release();
        }
        mpMotionFilter->init();
    }
    mSetInitAction = SetInitAction;
    if (mpCharacterEdit != nullptr) {
        if (!mpCharacterEdit->mIsBaking) {
            setMotionEx(3u, 3302u, 0.0f, 0.0f, 1.0f, 0u);
        }
    }
    mSimResetReq = true;
}

void uMockUpModel::updateMotion() {
    moveMotion();
}

void uMockUpModel::updateMatrix() {
    updateLocalMatrix();
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->updateChestMatrix(mpIKCtrl->mChestMat);
    }
    if (mpCharacterEdit != nullptr) {
        if (mpCharacterEdit->isNeedUpdateMatrixRetry()) {
            updateWorldMatrix();
        }
    }
    updateWorldMatrix();
}

__attribute__((weak)) void uMockUpModel::updateArmIK() {
    DDON_STUB("uMockUpModel::updateArmIK")
    /* stub */
}

void uMockUpModel::setupEdit(rCharacterEdit* pRes) {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    mpCharacterEdit->setResource(pRes);
    mpCharacterEdit->updateBody(true);
    if (pRes != nullptr) {
        if (pRes->mpEditParam != nullptr) {
            mSex = static_cast<u32>(pRes->mpEditParam->mBodyType != 0);
        }
    }
    mFrameCount = 0;
}

void uMockUpModel::setupEdit(cCharacterData::stCharacterEdit* pStCharacterEdit) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    
    mpResource = new (16u) rCharacterEdit;
    if (mpResource == nullptr || mpResource->mpEditParam == nullptr) {
        return;
    }
    mpResource->mpEditParam->copyFromCharacterData(pStCharacterEdit);
    
    if (mpCharacterEdit == nullptr) {
        return;
    }
    rCharacterEdit* t1 = mpResource;
    mpCharacterEdit->setResource(t1);
    mpCharacterEdit->updateBody(true);
    if (t1 != nullptr && t1->mpEditParam != nullptr) {
        mSex = static_cast<u32>(t1->mpEditParam->mBodyType != 0);
    }
    mFrameCount = 0;
}

void uMockUpModel::requestLoadEquip(u32 itemId, s32 color, const cItemParam* pItemParam) {
    stItemData itemData(itemId, color, pItemParam);
    requestLoadEquip(itemData);
}

void uMockUpModel::requestLoadEquip(const uMockUpModel::stItemData& itemData) {
    requestLoadEquipCore(itemData);
    updateEquipLoad();
}

void uMockUpModel::requestLoadEquipCore(const uMockUpModel::stItemData& itemData) {
    // workaround
    const_cast<uMockUpModel::stItemData&>(itemData).mSex = static_cast<u8>(mSex);
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemData.mId);
    if (pParam == nullptr) {
        return;
    }
    if (pParam->getItemCategory() != rItemList::CATEGORY_ARMS) {
        return;
    }
    const nCharacterData::EQUIP_CATEGORY cate = static_cast<nCharacterData::EQUIP_CATEGORY>(pParam->getEquipCategory());
    nCharacterData::EQUIP_SLOT_TYPE equipSlot = cEquipData::convEquipCateToSlotType(cate);
    switch (equipSlot) {
    case nCharacterData::EQUIP_SLOT_JEWELRY1:
    case nCharacterData::EQUIP_SLOT_JEWELRY2:
    case nCharacterData::EQUIP_SLOT_JEWELRY3:
    case nCharacterData::EQUIP_SLOT_JEWELRY4:
    case nCharacterData::EQUIP_SLOT_JEWELRY5:
        return;
    default:
        break;
    }
    const u8 sex = pParam->getSex() == 1 ? static_cast<u8>(mSex) : (pParam->getSex() == 2 ? 0 : 1);
    if (sex != mSex) {
        removeEquip(equipSlot);
        return;
    }
    const u16 index = cEquipData::convEquipCateToIndex(equipSlot);
    uMockUpModel::stRequest& req = mReq[index];
    if (req.mIsLoading) {
        req.mIsOff = false;
        req.mNextItem.init();
        if (itemData.isDifference(req.mLoadingItem)) {
            req.mNextItem.copy(itemData);
        }
    } else if (itemData.isDifference(req.mNowItem)) {
        cWeaponResTable* pWepRes = cPlayerLoadManager::getWeaponArcTagEx(itemData.mId, mSex);
        const ARC_TAGID arc_tag = pWepRes != nullptr ? rArchiveListArray::convTagId(pWepRes->getArcTag()) : 0;
        if (arc_tag == 0) {
            return;
        }
        if (req.mTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(req.mTicket);
            req.mTicket = sArchiveManager::INVALID_TICKET;
        }
        req.mTicket = sArchiveManager::getInstance()->IssueTicket();
        if (req.mTicket == sArchiveManager::INVALID_TICKET) {
            return;
        }
        sArchiveManager::getInstance()->addTagEx(req.mTicket, arc_tag);
        sArchiveManager::getInstance()->attestationTicket(req.mTicket);
        req.mLoadingItem.copy(itemData);
        req.mIsOff = false;
        req.mIsLoading = true;
    }
}

void uMockUpModel::removeEquip(u8 category) {
    if (!resetEquipReq(category)) {
        return;
    }
    mpEquip->removeEquip(static_cast<const nCharacterData::EQUIP_SLOT_TYPE>(category));
}

bool uMockUpModel::resetEquipReq(u8 category) {
    // Approximate from the ELF
    const u32 index = cEquipData::convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category));
    if (mReq[index].mIsLoading) {
        mReq[index].mIsOff = false;
        mReq[index].mNextItem.mId = 0;
        mReq[index].mNextItem.mCraftElementItemNo[2] = 0;
        mReq[index].mNextItem.mCraftElementItemNo[3] = 0;
        mReq[index].mNextItem.mCraftElementItemNo[0] = 0;
        mReq[index].mNextItem.mCraftElementItemNo[1] = 0;
        mReq[index].mNextItem.mUID[56] = 0;
        mReq[index].mNextItem.mUID[57] = 0;
        mReq[index].mNextItem.mUID[58] = 0;
        mReq[index].mNextItem.mUID[59] = 0;
        mReq[index].mNextItem.mUID[60] = 0;
        mReq[index].mNextItem.mUID[61] = 0;
        mReq[index].mNextItem.mUID[62] = 0;
        mReq[index].mNextItem.mUID[63] = 0;
        mReq[index].mNextItem.mUID[48] = 0;
        mReq[index].mNextItem.mUID[49] = 0;
        mReq[index].mNextItem.mUID[50] = 0;
        mReq[index].mNextItem.mUID[51] = 0;
        mReq[index].mNextItem.mUID[52] = 0;
        mReq[index].mNextItem.mUID[53] = 0;
        mReq[index].mNextItem.mUID[54] = 0;
        mReq[index].mNextItem.mUID[55] = 0;
        mReq[index].mNextItem.mUID[40] = 0;
        mReq[index].mNextItem.mUID[41] = 0;
        mReq[index].mNextItem.mUID[42] = 0;
        mReq[index].mNextItem.mUID[43] = 0;
        mReq[index].mNextItem.mUID[44] = 0;
        mReq[index].mNextItem.mUID[45] = 0;
        mReq[index].mNextItem.mUID[46] = 0;
        mReq[index].mNextItem.mUID[47] = 0;
        mReq[index].mNextItem.mUID[32] = 0;
        mReq[index].mNextItem.mUID[33] = 0;
        mReq[index].mNextItem.mUID[34] = 0;
        mReq[index].mNextItem.mUID[35] = 0;
        mReq[index].mNextItem.mUID[36] = 0;
        mReq[index].mNextItem.mUID[37] = 0;
        mReq[index].mNextItem.mUID[38] = 0;
        mReq[index].mNextItem.mUID[39] = 0;
        mReq[index].mNextItem.mUID[24] = 0;
        mReq[index].mNextItem.mUID[25] = 0;
        mReq[index].mNextItem.mUID[26] = 0;
        mReq[index].mNextItem.mUID[27] = 0;
        mReq[index].mNextItem.mUID[28] = 0;
        mReq[index].mNextItem.mUID[29] = 0;
        mReq[index].mNextItem.mUID[30] = 0;
        mReq[index].mNextItem.mUID[31] = 0;
        mReq[index].mNextItem.mUID[16] = 0;
        mReq[index].mNextItem.mUID[17] = 0;
        mReq[index].mNextItem.mUID[18] = 0;
        mReq[index].mNextItem.mUID[19] = 0;
        mReq[index].mNextItem.mUID[20] = 0;
        mReq[index].mNextItem.mUID[21] = 0;
        mReq[index].mNextItem.mUID[22] = 0;
        mReq[index].mNextItem.mUID[23] = 0;
        mReq[index].mNextItem.mUID[8] = 0;
        mReq[index].mNextItem.mUID[9] = 0;
        mReq[index].mNextItem.mUID[10] = 0;
        mReq[index].mNextItem.mUID[11] = 0;
        mReq[index].mNextItem.mUID[12] = 0;
        mReq[index].mNextItem.mUID[13] = 0;
        mReq[index].mNextItem.mUID[14] = 0;
        mReq[index].mNextItem.mUID[15] = 0;
        mReq[index].mNextItem.mUID[0] = 0;
        mReq[index].mNextItem.mUID[1] = 0;
        mReq[index].mNextItem.mUID[2] = 0;
        mReq[index].mNextItem.mUID[3] = 0;
        mReq[index].mNextItem.mUID[4] = 0;
        mReq[index].mNextItem.mUID[5] = 0;
        mReq[index].mNextItem.mUID[6] = 0;
        mReq[index].mNextItem.mUID[7] = 0;
        mReq[index].mNextItem.mColor = -1;
        mReq[index].mNextItem.mSex = 0xFF;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mReq[index].mTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mReq[index].mTicket);
            mReq[index].mTicket = t0;
            mReq[index].mIsLoading = false;
            if (mReq[index].mNowItem.mId != 0) {
                cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
                if (t0 != t1) {
                    sArchiveManager::getInstance()->returnTicket(t0);
                    mReq[index].mTicket = t1;
                }
                mReq[index].mNowItem.mId = 0;
                mReq[index].mNowItem.mCraftElementItemNo[2] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[3] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[0] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[1] = 0;
                mReq[index].mNowItem.mUID[56] = 0;
                mReq[index].mNowItem.mUID[57] = 0;
                mReq[index].mNowItem.mUID[58] = 0;
                mReq[index].mNowItem.mUID[59] = 0;
                mReq[index].mNowItem.mUID[60] = 0;
                mReq[index].mNowItem.mUID[61] = 0;
                mReq[index].mNowItem.mUID[62] = 0;
                mReq[index].mNowItem.mUID[63] = 0;
                mReq[index].mNowItem.mUID[48] = 0;
                mReq[index].mNowItem.mUID[49] = 0;
                mReq[index].mNowItem.mUID[50] = 0;
                mReq[index].mNowItem.mUID[51] = 0;
                mReq[index].mNowItem.mUID[52] = 0;
                mReq[index].mNowItem.mUID[53] = 0;
                mReq[index].mNowItem.mUID[54] = 0;
                mReq[index].mNowItem.mUID[55] = 0;
                mReq[index].mNowItem.mUID[40] = 0;
                mReq[index].mNowItem.mUID[41] = 0;
                mReq[index].mNowItem.mUID[42] = 0;
                mReq[index].mNowItem.mUID[43] = 0;
                mReq[index].mNowItem.mUID[44] = 0;
                mReq[index].mNowItem.mUID[45] = 0;
                mReq[index].mNowItem.mUID[46] = 0;
                mReq[index].mNowItem.mUID[47] = 0;
                mReq[index].mNowItem.mUID[32] = 0;
                mReq[index].mNowItem.mUID[33] = 0;
                mReq[index].mNowItem.mUID[34] = 0;
                mReq[index].mNowItem.mUID[35] = 0;
                mReq[index].mNowItem.mUID[36] = 0;
                mReq[index].mNowItem.mUID[37] = 0;
                mReq[index].mNowItem.mUID[38] = 0;
                mReq[index].mNowItem.mUID[39] = 0;
                mReq[index].mNowItem.mUID[24] = 0;
                mReq[index].mNowItem.mUID[25] = 0;
                mReq[index].mNowItem.mUID[26] = 0;
                mReq[index].mNowItem.mUID[27] = 0;
                mReq[index].mNowItem.mUID[28] = 0;
                mReq[index].mNowItem.mUID[29] = 0;
                mReq[index].mNowItem.mUID[30] = 0;
                mReq[index].mNowItem.mUID[31] = 0;
                mReq[index].mNowItem.mUID[16] = 0;
                mReq[index].mNowItem.mUID[17] = 0;
                mReq[index].mNowItem.mUID[18] = 0;
                mReq[index].mNowItem.mUID[19] = 0;
                mReq[index].mNowItem.mUID[20] = 0;
                mReq[index].mNowItem.mUID[21] = 0;
                mReq[index].mNowItem.mUID[22] = 0;
                mReq[index].mNowItem.mUID[23] = 0;
                mReq[index].mNowItem.mUID[8] = 0;
                mReq[index].mNowItem.mUID[9] = 0;
                mReq[index].mNowItem.mUID[10] = 0;
                mReq[index].mNowItem.mUID[11] = 0;
                mReq[index].mNowItem.mUID[12] = 0;
                mReq[index].mNowItem.mUID[13] = 0;
                mReq[index].mNowItem.mUID[14] = 0;
                mReq[index].mNowItem.mUID[15] = 0;
                mReq[index].mNowItem.mUID[0] = 0;
                mReq[index].mNowItem.mUID[1] = 0;
                mReq[index].mNowItem.mUID[2] = 0;
                mReq[index].mNowItem.mUID[3] = 0;
                mReq[index].mNowItem.mUID[4] = 0;
                mReq[index].mNowItem.mUID[5] = 0;
                mReq[index].mNowItem.mUID[6] = 0;
                mReq[index].mNowItem.mUID[7] = 0;
                mReq[index].mNowItem.mColor = -1;
                mReq[index].mNowItem.mSex = 0xFF;
                return true;
            }
        } else {
            mReq[index].mIsLoading = false;
            if (mReq[index].mNowItem.mId != 0) {
                cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
                if (mReq[index].mTicket != t1) {
                    sArchiveManager::getInstance()->returnTicket(mReq[index].mTicket);
                    mReq[index].mTicket = t1;
                }
                mReq[index].mNowItem.mId = 0;
                mReq[index].mNowItem.mCraftElementItemNo[2] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[3] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[0] = 0;
                mReq[index].mNowItem.mCraftElementItemNo[1] = 0;
                mReq[index].mNowItem.mUID[56] = 0;
                mReq[index].mNowItem.mUID[57] = 0;
                mReq[index].mNowItem.mUID[58] = 0;
                mReq[index].mNowItem.mUID[59] = 0;
                mReq[index].mNowItem.mUID[60] = 0;
                mReq[index].mNowItem.mUID[61] = 0;
                mReq[index].mNowItem.mUID[62] = 0;
                mReq[index].mNowItem.mUID[63] = 0;
                mReq[index].mNowItem.mUID[48] = 0;
                mReq[index].mNowItem.mUID[49] = 0;
                mReq[index].mNowItem.mUID[50] = 0;
                mReq[index].mNowItem.mUID[51] = 0;
                mReq[index].mNowItem.mUID[52] = 0;
                mReq[index].mNowItem.mUID[53] = 0;
                mReq[index].mNowItem.mUID[54] = 0;
                mReq[index].mNowItem.mUID[55] = 0;
                mReq[index].mNowItem.mUID[40] = 0;
                mReq[index].mNowItem.mUID[41] = 0;
                mReq[index].mNowItem.mUID[42] = 0;
                mReq[index].mNowItem.mUID[43] = 0;
                mReq[index].mNowItem.mUID[44] = 0;
                mReq[index].mNowItem.mUID[45] = 0;
                mReq[index].mNowItem.mUID[46] = 0;
                mReq[index].mNowItem.mUID[47] = 0;
                mReq[index].mNowItem.mUID[32] = 0;
                mReq[index].mNowItem.mUID[33] = 0;
                mReq[index].mNowItem.mUID[34] = 0;
                mReq[index].mNowItem.mUID[35] = 0;
                mReq[index].mNowItem.mUID[36] = 0;
                mReq[index].mNowItem.mUID[37] = 0;
                mReq[index].mNowItem.mUID[38] = 0;
                mReq[index].mNowItem.mUID[39] = 0;
                mReq[index].mNowItem.mUID[24] = 0;
                mReq[index].mNowItem.mUID[25] = 0;
                mReq[index].mNowItem.mUID[26] = 0;
                mReq[index].mNowItem.mUID[27] = 0;
                mReq[index].mNowItem.mUID[28] = 0;
                mReq[index].mNowItem.mUID[29] = 0;
                mReq[index].mNowItem.mUID[30] = 0;
                mReq[index].mNowItem.mUID[31] = 0;
                mReq[index].mNowItem.mUID[16] = 0;
                mReq[index].mNowItem.mUID[17] = 0;
                mReq[index].mNowItem.mUID[18] = 0;
                mReq[index].mNowItem.mUID[19] = 0;
                mReq[index].mNowItem.mUID[20] = 0;
                mReq[index].mNowItem.mUID[21] = 0;
                mReq[index].mNowItem.mUID[22] = 0;
                mReq[index].mNowItem.mUID[23] = 0;
                mReq[index].mNowItem.mUID[8] = 0;
                mReq[index].mNowItem.mUID[9] = 0;
                mReq[index].mNowItem.mUID[10] = 0;
                mReq[index].mNowItem.mUID[11] = 0;
                mReq[index].mNowItem.mUID[12] = 0;
                mReq[index].mNowItem.mUID[13] = 0;
                mReq[index].mNowItem.mUID[14] = 0;
                mReq[index].mNowItem.mUID[15] = 0;
                mReq[index].mNowItem.mUID[0] = 0;
                mReq[index].mNowItem.mUID[1] = 0;
                mReq[index].mNowItem.mUID[2] = 0;
                mReq[index].mNowItem.mUID[3] = 0;
                mReq[index].mNowItem.mUID[4] = 0;
                mReq[index].mNowItem.mUID[5] = 0;
                mReq[index].mNowItem.mUID[6] = 0;
                mReq[index].mNowItem.mUID[7] = 0;
                mReq[index].mNowItem.mColor = -1;
                mReq[index].mNowItem.mSex = 0xFF;
                return true;
            }
        }
        return false;
    } else {
        if (mReq[index].mNowItem.mId != 0) {
            cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
            if (mReq[index].mTicket != t1) {
                sArchiveManager::getInstance()->returnTicket(mReq[index].mTicket);
                mReq[index].mTicket = t1;
            }
            mReq[index].mNowItem.mId = 0;
            mReq[index].mNowItem.mCraftElementItemNo[2] = 0;
            mReq[index].mNowItem.mCraftElementItemNo[3] = 0;
            mReq[index].mNowItem.mCraftElementItemNo[0] = 0;
            mReq[index].mNowItem.mCraftElementItemNo[1] = 0;
            mReq[index].mNowItem.mUID[56] = 0;
            mReq[index].mNowItem.mUID[57] = 0;
            mReq[index].mNowItem.mUID[58] = 0;
            mReq[index].mNowItem.mUID[59] = 0;
            mReq[index].mNowItem.mUID[60] = 0;
            mReq[index].mNowItem.mUID[61] = 0;
            mReq[index].mNowItem.mUID[62] = 0;
            mReq[index].mNowItem.mUID[63] = 0;
            mReq[index].mNowItem.mUID[48] = 0;
            mReq[index].mNowItem.mUID[49] = 0;
            mReq[index].mNowItem.mUID[50] = 0;
            mReq[index].mNowItem.mUID[51] = 0;
            mReq[index].mNowItem.mUID[52] = 0;
            mReq[index].mNowItem.mUID[53] = 0;
            mReq[index].mNowItem.mUID[54] = 0;
            mReq[index].mNowItem.mUID[55] = 0;
            mReq[index].mNowItem.mUID[40] = 0;
            mReq[index].mNowItem.mUID[41] = 0;
            mReq[index].mNowItem.mUID[42] = 0;
            mReq[index].mNowItem.mUID[43] = 0;
            mReq[index].mNowItem.mUID[44] = 0;
            mReq[index].mNowItem.mUID[45] = 0;
            mReq[index].mNowItem.mUID[46] = 0;
            mReq[index].mNowItem.mUID[47] = 0;
            mReq[index].mNowItem.mUID[32] = 0;
            mReq[index].mNowItem.mUID[33] = 0;
            mReq[index].mNowItem.mUID[34] = 0;
            mReq[index].mNowItem.mUID[35] = 0;
            mReq[index].mNowItem.mUID[36] = 0;
            mReq[index].mNowItem.mUID[37] = 0;
            mReq[index].mNowItem.mUID[38] = 0;
            mReq[index].mNowItem.mUID[39] = 0;
            mReq[index].mNowItem.mUID[24] = 0;
            mReq[index].mNowItem.mUID[25] = 0;
            mReq[index].mNowItem.mUID[26] = 0;
            mReq[index].mNowItem.mUID[27] = 0;
            mReq[index].mNowItem.mUID[28] = 0;
            mReq[index].mNowItem.mUID[29] = 0;
            mReq[index].mNowItem.mUID[30] = 0;
            mReq[index].mNowItem.mUID[31] = 0;
            mReq[index].mNowItem.mUID[16] = 0;
            mReq[index].mNowItem.mUID[17] = 0;
            mReq[index].mNowItem.mUID[18] = 0;
            mReq[index].mNowItem.mUID[19] = 0;
            mReq[index].mNowItem.mUID[20] = 0;
            mReq[index].mNowItem.mUID[21] = 0;
            mReq[index].mNowItem.mUID[22] = 0;
            mReq[index].mNowItem.mUID[23] = 0;
            mReq[index].mNowItem.mUID[8] = 0;
            mReq[index].mNowItem.mUID[9] = 0;
            mReq[index].mNowItem.mUID[10] = 0;
            mReq[index].mNowItem.mUID[11] = 0;
            mReq[index].mNowItem.mUID[12] = 0;
            mReq[index].mNowItem.mUID[13] = 0;
            mReq[index].mNowItem.mUID[14] = 0;
            mReq[index].mNowItem.mUID[15] = 0;
            mReq[index].mNowItem.mUID[0] = 0;
            mReq[index].mNowItem.mUID[1] = 0;
            mReq[index].mNowItem.mUID[2] = 0;
            mReq[index].mNowItem.mUID[3] = 0;
            mReq[index].mNowItem.mUID[4] = 0;
            mReq[index].mNowItem.mUID[5] = 0;
            mReq[index].mNowItem.mUID[6] = 0;
            mReq[index].mNowItem.mUID[7] = 0;
            mReq[index].mNowItem.mColor = -1;
            mReq[index].mNowItem.mSex = 0xFF;
            return true;
        } else {
            return false;
        }
    }
}

bool uMockUpModel::isComplete() {
    // Approximate from the ELF
    bool b2_0;
    if (mFrameCount == 0) {
        b2_0 = false;
    } else {
        unsigned int i0_0 = 0;
        bool* v0_1 = &mReq[0].mIsLoading;
        unsigned int v1_0;
        for (;;) {
            if (!(*v0_1)) {
                if ((i0_0 + 1u) <= 14u) {
                    i0_0 += 1u;
                    v0_1 += 288;
                } else {
                    v1_0 = i0_0 + 1u;
                    break;
                }
            } else {
                b2_0 = false;
                return b2_0;
            }
        }
        if (mpCharacterEdit != nullptr) {
            if (mpCharacterEdit->isLoading()) {
                b2_0 = false;
            } else {
                b2_0 = true;
            }
        } else {
            b2_0 = true;
        }
    }
    return b2_0;
}

void uMockUpModel::setDisp(bool isDisp) {
    changeDrawModelFlag(1u, isDisp);
    if (mpEquip != nullptr) {
        if (mpEquip->getWeapon(0u) != nullptr) {
            mpEquip->getWeapon(0u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getWeapon(1u) != nullptr) {
            mpEquip->getWeapon(1u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getWeapon(2u) != nullptr) {
            mpEquip->getWeapon(2u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getWeapon(3u) != nullptr) {
            mpEquip->getWeapon(3u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(0u) != nullptr) {
            mpEquip->getArmor(0u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(1u) != nullptr) {
            mpEquip->getArmor(1u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(2u) != nullptr) {
            mpEquip->getArmor(2u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(3u) != nullptr) {
            mpEquip->getArmor(3u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(4u) != nullptr) {
            mpEquip->getArmor(4u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(5u) != nullptr) {
            mpEquip->getArmor(5u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getArmor(6u) != nullptr) {
            mpEquip->getArmor(6u)->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getHair() != nullptr) {
            mpEquip->getHair()->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getBeard() != nullptr) {
            mpEquip->getBeard()->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getMakeup() != nullptr) {
            mpEquip->getMakeup()->changeDrawModelFlag(1u, isDisp);
        }
        if (mpEquip->getLantern() != nullptr) {
            mpEquip->getLantern()->changeDrawModelFlag(1u, isDisp);
            return;
        }
    }
}

void uMockUpModel::setMannequinEquip(u32 itemId, s32 color, cItemParam* pParam) {
    mIsMannequinMode = true;
    for (unsigned int i0_3 = 1; i0_3 != 16; i0_3 += 1u) {
        if (resetEquipReq(static_cast<unsigned char>(i0_3))) {
            mpEquip->removeEquip(static_cast<const nCharacterData::EQUIP_SLOT_TYPE>(i0_3));
        }
    }
    cpComponent* t0 = mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true);
    if (t0 != nullptr) {
        static_cast<cpDDMrlMgr*>(t0)->requestBlackModel();
    }
    requestLoadEquip(itemId, color, pParam);
    if (mpEquip->getHair() != nullptr) {
        uArmor* t1 = mpEquip->getHair();
        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16) = t2 & 0xFFFFBFFFu;
        if ((t2 & 18439u) == 18434) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    if (mpEquip->getBeard() != nullptr) {
        uArmor* t3 = mpEquip->getBeard();
        unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 16) = t4 & 0xFFFFBFFFu;
        if ((t4 & 18439u) == 18434) {
            t3->callbackChangeVisibleTrueToFalse();
        }
    }
    if (mpEquip->getMakeup() != nullptr) {
        uArmor* t5 = mpEquip->getMakeup();
        unsigned int t6 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t5) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t5) + 16) = t6 & 0xFFFFBFFFu;
        if ((t6 & 18439u) == 18434) {
            t5->callbackChangeVisibleTrueToFalse();
        }
    }
    setMotionSpeed(0u, 0.0f);
}

void uMockUpModel::resetSimulation() {
    mSimResetReq = true;
}

void uMockUpModel::setMotionParam(rMotionParam* pMotParam) {
    if (mpMotionParam != nullptr) {
        mpMotionParam->release();
        mpMotionParam = nullptr;
    }
    if (pMotParam == nullptr) {
        return;
    }
    mpMotionParam = pMotParam;
    pMotParam->addRef();
}

bool uMockUpModel::setEmotionList() {
    cResource* pRes = sArchiveManager::getInstance()->createRes("Human", "RES_ID_M0000_EMO_LMT", 1u, false);
    if (pRes != nullptr) {
        setMotionList(static_cast<rMotionList*>(pRes), 6u);
        pRes->release();
        return true;
    } else {
        return false;
    }
}

void uMockUpModel::setStopPauseAction(u32 motNo, f32 frame, f32 hokan) {
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if (mSex != 0) {
        getActMgrPtr()->setAction(9u, false, 0u, motNo, 0u, 0u, frame, hokan, 0.0f, 0.0f);
    } else {
        getActMgrPtr()->setAction(4u, false, 0u, motNo, 0u, 0u, frame, hokan, 0.0f, 0.0f);
    }
}

f32 uMockUpModel::getMotionMaxFrame(u32 motNo) const {
    nMotion::MOTION_INFO* pInfo = getMotionInfo(motNo);
    if (pInfo != nullptr) {
        return static_cast<float>(pInfo->frame_num);
    } else {
        return -1.0f;
    }
}

void uMockUpModel::setEquipFromEquipData(const cEquipData& equipData) {
    mEquipData = equipData;
    if (cEquipData::getEquipCategoryNum() != 0) {
        for (unsigned int i0_3 = 0;;) {
            nCharacterData::EQUIP_SLOT_TYPE t0 = cEquipData::convIndexToEquipCate(i0_3);
            const cItemParam* t1 = equipData.getEquipParam(static_cast<unsigned char>(t0), static_cast<u8>(1), true);
            if (t1 != nullptr) {
                if (t1->getItemNo() != 0) {
                    requestLoadEquip(t1->getItemNo(), t1->mColorNo, t1);
                } else {
                    if (resetEquipReq(static_cast<unsigned char>(t0))) {
                        mpEquip->removeEquip(static_cast<const nCharacterData::EQUIP_SLOT_TYPE>(static_cast<unsigned char>(t0)));
                    }
                }
            }
            if ((i0_3 + 1u) < cEquipData::getEquipCategoryNum()) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void uMockUpModel::setEquip(const uMockUpModel::stItemData& itemData) {
    DDON_STUB("uMockUpModel::setEquip")
    /* stub */
}

void uMockUpModel::changeEquipFromContext(const cContextInstHm* pContext, u32 option) {
    changeEquipFromEquipData(cContextInterface::getContextEquipConst(pContext), option);
}

void uMockUpModel::changeEquipFromCharaData(const nCharacterData::stEquipData& charaData, u32 option) {
    cEquipData equipData;
    equipData.setEquipFromCharacterData(charaData);
    changeEquipFromEquipData(equipData, option);
}

void uMockUpModel::changeEquipFromEquipData(const cEquipData& equipData, u32 option) {
    stItemData itemIdTable[15];
    for (u32 i = 0; i < 15; i++) {
        const u8 category = equipData.convIndexToEquipCate(i);
        const cItemParam* pParamVis = equipData.getEquipParam(category, 1, true);
        if (pParamVis != nullptr) {
            itemIdTable[i].setData(pParamVis->getItemNo(), pParamVis->mColorNo, pParamVis);
        }
    }
    for (u32 i = 0; i < 15; i++) {
        const stItemData& itemData = itemIdTable[i];
        const nCharacterData::EQUIP_SLOT_TYPE category = equipData.convIndexToEquipCate(i);
        if (itemData.mId == 0) {
            removeEquip(category);
            continue;
        }
        if (category == nCharacterData::EQUIP_SLOT_ARMOR_HELM && (option & 1)) {
            removeEquip(category);
            continue;
        }
        requestLoadEquip(itemData);
    }
}

void uMockUpModel::resetEquipReqAll() {
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(0u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(1u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(2u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(3u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(4u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(5u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(6u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(7u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(8u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(9u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(10u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(11u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(12u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(13u)));
    resetEquipReq(static_cast<unsigned char>(cEquipData::convIndexToEquipCate(14u)));
}

__attribute__((weak)) void uMockUpModel::updateEquipLoad() {
    DDON_STUB("uMockUpModel::updateEquipLoad")
    /* stub */
}

MtObject* uMockUpModel::MyDTI::newInstance() const {
    return new (16u) uMockUpModel;
}

inline uMockUpModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMockUpModel::MyDTI uMockUpModel::DTI("uMockUpModel", &::uDDOModel::DTI, 18480ul, 0u, 0u);

inline cMockActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMockActWait::MyDTI cMockActWait::DTI("cMockActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cMockActPauseStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMockActPauseStop::MyDTI cMockActPauseStop::DTI("cMockActPauseStop", &::cAction::DTI, 40ul, 0u, 0u);

