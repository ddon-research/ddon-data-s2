// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpModelConst.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cConstModelParam.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpSequenceCtrl.h"
#include "nDDOUtility.h"
#include "rConstModelParam.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cModelConstInfo::getDTI() const {
    return cModelConstInfo::DTI;
}

inline cModelConstInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cModelConstInfo::MyDTI cModelConstInfo::DTI("cModelConstInfo", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cModelConstInfo::MyDTI::newInstance() const {
    return new (16u) cModelConstInfo;
}

const MtDTI& cpModelConst::getDTI() const {
    return cpModelConst::DTI;
}

void* cpModelConst::operator new(size_t sz, u32 align) {
    return cpModelConst::getAllocator()->memAlloc(sz, align, cpModelConst::DTI.getID());
}

cpModelConst::cpModelConst() : mpModel(nullptr) {
    mIsVisibleSeqActive = true;
    mpConstModelRes = nullptr;
    mSeqNoList.elems[0] = 17;
    mSeqNoList.elems[1] = 18;
    mSeqPageNo = 1;
}

cpModelConst::~cpModelConst() {
}

void cpModelConst::setup() {
    this->cpComponent::setup();
    if (mpModel == nullptr) {
        return;
    }
    mpModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpModelConst::update, "");
}

void cpModelConst::kill() {
    if (mConstInfoList.elems[0].mpConstModel != nullptr) {
        if (mConstInfoList.elems[0].mIsAutoKill) {
            mConstInfoList.elems[0].mpConstModel->kill();
        }
        mConstInfoList.elems[0].mpConstModel = nullptr;
    }
    mConstInfoList.elems[0].mpModel = nullptr;
    mConstInfoList.elems[0].mpCpModelConst = nullptr;
    if (mConstInfoList.elems[1].mpConstModel != nullptr) {
        if (mConstInfoList.elems[1].mIsAutoKill) {
            mConstInfoList.elems[1].mpConstModel->kill();
        }
        mConstInfoList.elems[1].mpConstModel = nullptr;
    }
    mConstInfoList.elems[1].mpModel = nullptr;
    mConstInfoList.elems[1].mpCpModelConst = nullptr;
    if (mpConstModelRes == nullptr) {
        return;
    }
    mpConstModelRes->release();
    mpConstModelRes = nullptr;
}

void cpModelConst::update() {
    updateVisibleSeqence();
}

void cpModelConst::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
    mConstInfoList.elems[0].mpModel = static_cast<uDDOModel*>(pOwner);
    mConstInfoList.elems[0].mpCpModelConst = this;
    mConstInfoList.elems[1].mpModel = static_cast<uDDOModel*>(pOwner);
    mConstInfoList.elems[1].mpCpModelConst = this;
}

void cpModelConst::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpModelConst::updateEfcHandle() {
}

void cpModelConst::setConstModelRes(rConstModelParam* pRes) {
    if (pRes == mpConstModelRes) {
        return;
    }
    if (mpConstModelRes != nullptr) {
        mpConstModelRes->release();
        mpConstModelRes = nullptr;
    }
    mpConstModelRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpModelConst::updateVisibleSeqence() {
    if (mIsVisibleSeqActive) {
        if (mConstInfoList.elems[0].mpConstModel != nullptr) {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[0].mpConstModel) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[0].mpConstModel) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    mConstInfoList.elems[0].mpConstModel->callbackChangeVisibleTrueToFalse();
                }
            }
        }
        if (mConstInfoList.elems[1].mpConstModel != nullptr) {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[1].mpConstModel) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[1].mpConstModel) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    mConstInfoList.elems[1].mpConstModel->callbackChangeVisibleTrueToFalse();
                }
            }
        }
        if (mpModel != nullptr) {
            if (mpModel->getSequenceCtrlPtr() != nullptr) {
                if (mpModel->getSequenceCtrlPtr()->checkSequence(static_cast<u32>(mSeqNoList.elems[0]), mSeqPageNo, MOT_BASE)) {
                    if (mConstInfoList.elems[0].mpConstModel != nullptr) {
                        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[0].mpConstModel) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[0].mpConstModel) + 16) = t2 & 0xFFFFBFFFu;
                        if ((t2 & 18439u) == 18434) {
                            mConstInfoList.elems[0].mpConstModel->callbackChangeVisibleTrueToFalse();
                        }
                    }
                }
                if (mpModel->getSequenceCtrlPtr()->checkSequence(static_cast<u32>(mSeqNoList.elems[1]), mSeqPageNo, MOT_BASE)) {
                    if (mConstInfoList.elems[1].mpConstModel != nullptr) {
                        unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[1].mpConstModel) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mConstInfoList.elems[1].mpConstModel) + 16) = t3 & 0xFFFFBFFFu;
                        if ((t3 & 18439u) == 18434) {
                            mConstInfoList.elems[1].mpConstModel->callbackChangeVisibleTrueToFalse();
                            return;
                        }
                    }
                }
            }
        }
    }
}

inline cpModelConst::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpModelConst::MyDTI cpModelConst::DTI("cpModelConst", &::cpComponent::DTI, 288ul, 0u, 0u);

MtObject* cpModelConst::MyDTI::newInstance() const {
    return new (16u) cpModelConst;
}

