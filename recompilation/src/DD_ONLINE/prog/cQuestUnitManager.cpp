// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cQuestUnitManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cSetInfoCoord.h"
#include "cSetInfoNpc.h"
#include "cSetInfoOm.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rOmParam.h"
#include "rQuestList.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestUnitGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestUnitGroup::MyDTI cQuestUnitGroup::DTI("cQuestUnitGroup", &::MtObject::DTI, 88ul, 0u, 0u);

inline cQuestUnitManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestUnitManager::MyDTI cQuestUnitManager::DTI("cQuestUnitManager", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cQuestUnitGroup::MyDTI::newInstance() const {
    return new (16u) cQuestUnitGroup;
}

cQuestUnitGroup::~cQuestUnitGroup() {
    release();
}

void cQuestUnitGroup::release() {
    if (mpGroup != nullptr) {
        if (mCtrlListOm.mLength != 0) {
            for (unsigned int i0_3 = 0;;) {
                MtObject* t0 = mCtrlListOm.getBuffer()[static_cast<int>(i0_3)];
                if (t0 != nullptr) {
                    if (static_cast<cOmControl*>(t0)->isEnableCtrl()) {
                        sOmManager::getInstance()->releaseOmCtrl(static_cast<cOmControl*>(t0));
                    }
                }
                mCtrlListOm.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                if ((i0_3 + 1u) < mCtrlListOm.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCtrlListNpc.mLength != 0) {
            u32 v3_0 = mCtrlListNpc.mLength;
            unsigned int i3_3 = 0;
            u32 v4_0;
            MtObject* * v4_1;
            for (;;) {
                if (mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    if (!static_cast<uControlNpc*>(mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)])->isEnable()) {
                        v4_0 = v3_0;
                    } else {
                        sControlManager::getInstance()->releaseUnit(static_cast<uControl*>(mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)]));
                        v4_0 = mCtrlListNpc.mLength;
                    }
                }
                v4_1 = mCtrlListNpc.getBuffer();
                v4_1[static_cast<int>(i3_3)] = nullptr;
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCtrlListOm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCtrlListOm.mpArray));
        }
        mCtrlListOm.mpArray = nullptr;
        mCtrlListOm.mBufsiz = 0;
        mCtrlListOm.mLength = 0;
        if (mCtrlListNpc.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCtrlListNpc.mpArray));
        }
        mCtrlListNpc.mpArray = nullptr;
        mCtrlListNpc.mBufsiz = 0;
        mCtrlListNpc.mLength = 0;
    }
}

void cQuestUnitGroup::move() {
    if (mpGroup == nullptr) {
        return;
    }
    for (u32 i = 0; i < mCtrlListOm.length(); i++) {
        cOmControl* pOm = mCtrlListOm[i];
        if (pOm != nullptr && !pOm->isEnableCtrl()) {
            mCtrlListOm.erase(pOm);
            i--;
        }
    }
    for (u32 i = 0; i < mCtrlListNpc.length(); i++) {
        uControlNpc* pNpc = mCtrlListNpc[i];
        if (pNpc != nullptr && !pNpc->isEnable()) {
            mCtrlListNpc.erase(pNpc);
            i--;
        }
    }
    for (u32 i = 0; i < mpGroup->mQusetSet.length(); i++) {
        cQuestSet* pSet = mpGroup->mQusetSet[i];
        if (pSet == nullptr) {
            continue;
        }
        if (pSet->mpSetInfo == nullptr) {
            continue;
        }
        switch (pSet->mKind) {
        case nLayout::U_OM:
            updateOm(pSet, i);
            break;
        case nLayout::U_NPC:
            updateNpc(pSet, i);
            break;
        }
    }
}

void cQuestUnitGroup::updateOm(cQuestSet* pSet, u32 idx) {
    if (mpGroup == nullptr) {
        return;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    cOmControl* pOm = sOmManager::getInstance()->getOmCtrl(uniqueId);
    if (mpGroup->getEraseCondition() != 0 && !sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getEraseCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pOm != nullptr) {
            sOmManager::getInstance()->releaseOmCtrl(pOm);
            mCtrlListOm.erase(pOm);
        }
        return;
    }
    if (mpGroup->getCondition() == 0 || sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pOm == nullptr) {
            pOm = createOm(pSet);
            if (pOm != nullptr) {
                mCtrlListOm.add(pOm);
            }
        }
    }
}

void cQuestUnitGroup::updateNpc(cQuestSet* pSet, u32 idx) {
    if (mpGroup == nullptr) {
        return;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    uControlNpc* pNpc = static_cast<uControlNpc*>(sControlManager::getInstance()->getUnitFromUniqueId(uniqueId));
    if (mpGroup->getEraseCondition() != 0 && !sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getEraseCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pNpc != nullptr) {
            sControlManager::getInstance()->releaseUnit(pNpc);
            mCtrlListNpc.erase(pNpc);
        }
        return;
    }
    if (mpGroup->getCondition() == 0 || sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pNpc == nullptr) {
            pNpc = createNpc(pSet);
            if (pNpc != nullptr) {
                mCtrlListNpc.add(pNpc);
            }
        }
    }
}

cOmControl* cQuestUnitGroup::createOm(cQuestSet* pSet) {
    if (pSet == nullptr) {
        return nullptr;
    }
    if (pSet->mpSetInfo == nullptr) {
        return nullptr;
    }
    if (!pSet->mpSetInfo->isKindOf(cSetInfoOm::DTI)) {
        return nullptr;
    }
    cSetInfoOm* psio = static_cast<cSetInfoOm*>(pSet->mpSetInfo);
    if (psio == nullptr) {
        return nullptr;
    }
    cOmParam* pOmParam = sOmManager::getInstance()->findOmParam(psio->mUnitID);
    if (pOmParam == nullptr) {
        return nullptr;
    }
    if (!pOmParam->chkVersion()) {
        return nullptr;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    for (u32 i = 0; i < mCtrlListOm.length(); i++) {
        cOmControl* p = mCtrlListOm[i];
        if (p != nullptr && p->mLot.mUniqueId == uniqueId) {
            return nullptr;
        }
    }
    if (pOmParam->mUseComponent & 0x800) {
        cContextInstance* pInst = sContextManager::getInstance()->searchContextOm(uniqueId);
        if (pInst == nullptr) {
            sContextManager::getInstance()->requestCreateContextInst(11, uniqueId, -1);
            return nullptr;
        }
        uControl* pCtrl = sSetManager::getInstance()->createControlInstance(48, uniqueId, 0);
        if (pCtrl != nullptr) {
            pCtrl->setContextInst(pInst);
            pCtrl->setSetPos(sWorldOffset::getInstance()->getOffsetPos(MtVector3(psio->mPosition)));
            pCtrl->setSetDir(psio->mAngle.y);
            pCtrl->setQuestId(mQuestId);
        }
    }
    if (psio->mAreaReleaseNo != 0) {
        if (sQuestManagerExt::getInstance()->isAreaRelease(psio->mAreaReleaseNo)) {
            if (psio->mAreaReleaseOFF) {
                return nullptr;
            }
        } else {
            if (psio->mAreaReleaseON) {
                return nullptr;
            }
        }
    }
    cOmControl* pOm = sOmManager::getInstance()->createOmCtrl(0, false, 0, -1);
    if (pOm == nullptr) {
        return nullptr;
    }
    MtQuaternion quat;
    MtMatrix mat;
    mat.setRotateZXY(MtVector3(psio->mAngle));
    quat.setRotationMatrix(mat);
    if (quat.w < 0.0f) {
        quat *= -1.0f;
    }
    pOm->mLot.mOmID = psio->mUnitID;
    pOm->mLot.mPos = psio->mPosition;
    pOm->mLot.mQuat = quat;
    pOm->mLot.mScale = psio->mScale;
    pOm->mLot.mLayoutId = nLayout::stLayoutID(sGame::getInstance()->getStageNo(), mpGroup->mGroupNo);
    pOm->mLot.mSetNo = pSet->mUnitNo;
    pOm->mLot.mpGroupParam = nullptr;
    pOm->mLot.mSplitId = nLayout::stSplitID();
    pOm->mLot.mUniqueId = uniqueId;
    pOm->mQuestNo = mQuestId;
    psio->applyParam(pOm->mLot);
    pOm->initLot();
    return pOm;
}

uControlNpc* cQuestUnitGroup::createNpc(cQuestSet* pSet) {
    if (pSet == nullptr) {
        return nullptr;
    }
    if (pSet->mpSetInfo == nullptr) {
        return nullptr;
    }
    if (!pSet->mpSetInfo->isKindOf(cSetInfoNpc::DTI)) {
        return nullptr;
    }
    cSetInfoNpc* psin = static_cast<cSetInfoNpc*>(pSet->mpSetInfo);
    if (psin == nullptr) {
        return nullptr;
    }
    u32 Version = 0x2020;
    if ((psin->getVersion() & 0x7fffffff) > Version) {
        return nullptr;
    }
    if (!sNpcManager::getInstance()->isExistNpc(psin->getNpcId())) {
        return nullptr;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    for (u32 i = 0; i < mCtrlListNpc.length(); i++) {
        uControlNpc* p = mCtrlListNpc[i];
        if (p != nullptr && p->getUnitParam() == uniqueId) {
            return nullptr;
        }
    }
    cContextInstNpc* pNpcInst = sContextManager::getInstance()->searchContextNpc(uniqueId);
    if (pNpcInst == nullptr) {
        sContextManager::getInstance()->requestCreateContextInst(10, uniqueId, -1);
        return nullptr;
    }
    uControlNpc* pNpc = static_cast<uControlNpc*>(sSetManager::getInstance()->createControlInstance(16, uniqueId, -1));
    if (pNpc == nullptr) {
        return nullptr;
    }
    pNpc->setQuestId(mQuestId);
    pNpc->setUseJobParamEx(sNpcManager::getInstance()->isNpcUseJobParamEx(sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo, mQuestId));
    pNpc->setContextInst(pNpcInst);
    pNpc->setLayoutId(nLayout::stLayoutID(sGame::getInstance()->getStageNo(), mpGroup->mGroupNo));
    pNpc->setSplitId(nLayout::stSplitID());
    pNpc->setSetNo(pSet->mUnitNo);
    pNpc->setGroupParam(nullptr);
    pNpc->setUnitInfo(0, uniqueId, 0);
    pNpc->getContextInterface().setStageNo(sGame::getInstance()->getStageNo());
    psin->applyInfo(pNpc);
    if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        pNpc->applyWorldOffset(sWorldOffset::getInstance()->getWorldAbsoluteOffset(), MtVector3::Zero);
    }
    return pNpc;
}

MtObject* cQuestUnitManager::MyDTI::newInstance() const {
    return new (16u) cQuestUnitManager;
}

void* cQuestUnitManager::operator new(size_t sz, u32 align) {
    return cQuestUnitManager::getAllocator()->memAlloc(sz, align, cQuestUnitManager::DTI.getID());
}

cQuestUnitManager::cQuestUnitManager() : mQuestId(0u), mStageNo(-1), mpQuestList(static_cast<rQuestList*>(nullptr)) {
}

cQuestUnitManager::~cQuestUnitManager() {
    release();
}

void cQuestUnitManager::release() {
    mQuestId = 0;
    mStageNo = 0;
    for (u32 i = 0; i < mGroupList.length(); i++) {
        cQuestUnitGroup* group = mGroupList[i];
        if (group != nullptr) {
            group->release();
        }
    }
    mGroupList.deleteAll(true);
    if (mpQuestList != nullptr) {
        mpQuestList->release();
        mpQuestList = nullptr;
    }
}

void cQuestUnitManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpQuestList", "resource", static_cast<void*>(&mpQuestList), 0u, 0u);
}

void cQuestUnitManager::init(u32 questId, s32 stageNo, rQuestList* pRes) {
    release();
    if (pRes) {
        mQuestId = questId;
        mStageNo = stageNo;
        mpQuestList = pRes;
        pRes->addRef();
        for (u32 i = 0; i < pRes->mQuestStage.length(); i++) {
            cQuestStage* stg = pRes->mQuestStage[i];
            if (stg && stg->mStageNo == sGame::getInstance()->mStageNo) {
                for (u32 j = 0; j < stg->mQuestGrp.length(); j++) {
                    cQuestGroup* gp = stg->mQuestGrp[j];
                    if (gp) {
                        cQuestUnitGroup* p = new (16u) cQuestUnitGroup;
                        if (p) {
                            p->init(gp, questId);
                            mGroupList.add(p);
                        }
                    }
                }
            }
        }
    }
}

void cQuestUnitManager::move() {
    u32 i = 0;
    if (mGroupList.mLength != 0) {
        do {
            if (mGroupList.getBuffer()[static_cast<int>(i)] != nullptr) {
                static_cast<cQuestUnitGroup*>(mGroupList.getBuffer()[static_cast<int>(i)])->move();
            }
            i += 1u;
        } while (i < mGroupList.mLength);
    }
}

const MtDTI& cQuestUnitGroup::getDTI() const {
    return cQuestUnitGroup::DTI;
}

const MtDTI& cQuestUnitManager::getDTI() const {
    return cQuestUnitManager::DTI;
}

template MtTypedArray<uControlNpc>::~MtTypedArray();

template MtTypedArray<cOmControl>::~MtTypedArray();

template MtTypedArray<cQuestUnitGroup>::~MtTypedArray();

