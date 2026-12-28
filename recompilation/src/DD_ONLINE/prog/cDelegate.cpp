// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cDelegate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cDelegateBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDelegateBase::MyDTI cDelegateBase::DTI("cDelegateBase", &::MtObject::DTI, 8ul, 0u, 0u);

inline cDelegateBase::cNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDelegateBase::cNode::MyDTI cDelegateBase::cNode::DTI("cDelegateBase::cNode", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cDelegateBase::MyDTI::newInstance() const {
    return new (16u) cDelegateBase;
}

void cDelegateBase::operator delete(void* p_addr) {
    cDelegateBase::getAllocator()->memFree(p_addr);
}

MtObject* cDelegateBase::cNode::MyDTI::newInstance() const {
    return new (16u) cDelegateBase::cNode;
}

void* cDelegateBase::cNode::operator new[](size_t sz, u32 align) {
    return cDelegateBase::cNode::getAllocator()->memAlloc(sz, align, cDelegateBase::cNode::DTI.getID());
}

void cDelegateBase::cNode::operator delete(void* p_addr) {
    cDelegateBase::cNode::getAllocator()->memFree(p_addr);
}

void cDelegateBase::cNode::operator delete[](void* p_addr) {
    cDelegateBase::cNode::getAllocator()->memFree(p_addr);
}

const MtDTI& cDelegateBase::cNode::getDTI() const {
    return cDelegateBase::cNode::DTI;
}

const MtDTI& cDelegateBase::getDTI() const {
    return cDelegateBase::DTI;
}

void cDelegateCore<void, void(MtObject::*)()>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)()>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)()>* pNewArray = new (16u) cNodeT<void(MtObject::*)()>[size];
        cNodeT<void(MtObject::*)()>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(cpActionManager*)>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<void, void(MtObject::*)(int)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<unsigned int, unsigned int(MtObject::*)()>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<unsigned int(MtObject::*)()>[size];
        mArrayLength = size;
    } else {
        cNodeT<unsigned int(MtObject::*)()>* pNewArray = new (16u) cNodeT<unsigned int(MtObject::*)()>[size];
        cNodeT<unsigned int(MtObject::*)()>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<unsigned int, unsigned int(MtObject::*)()>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<void, void(MtObject::*)()>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<bool, bool(MtObject::*)()>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<void, void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>[size];
        cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(sCollision::TriangleInfo&)>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<void, void(MtObject::*)(const MtVector3&)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<void, void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>[size];
        cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(cUnitDieInfo&)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<MtVector3, MtVector3(MtObject::*)()>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<MtVector3(MtObject::*)()>[size];
        mArrayLength = size;
    } else {
        cNodeT<MtVector3(MtObject::*)()>* pNewArray = new (16u) cNodeT<MtVector3(MtObject::*)()>[size];
        cNodeT<MtVector3(MtObject::*)()>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(cpInput*)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<void, void(MtObject::*)(cpInput*)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(cpInput*)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(cpInput*)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(cpInput*)>[size];
        cNodeT<void(MtObject::*)(cpInput*)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

__attribute__((weak)) void cDelegateCore<void, void(MtObject::*)()>::shrink() {
    DDON_STUB("cDelegateCore<void, void(MtObject::*)()>::shrink")
    /* stub */
}

cDelegateCore<bool, bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<bool, bool(MtObject::*)(int)>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<bool, bool(MtObject::*)(nKeyCommand::stGenericParam&)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<void, void(MtObject::*)(cUnitDieInfo&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(cUnitDieInfo&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(cUnitDieInfo&)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(cUnitDieInfo&)>[size];
        cNodeT<void(MtObject::*)(cUnitDieInfo&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<void, void(MtObject::*)(cpActionManager*)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(cpActionManager*)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(cpActionManager*)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(cpActionManager*)>[size];
        cNodeT<void(MtObject::*)(cpActionManager*)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<unsigned int, unsigned int(MtObject::*)(MtVector3&, MtVector3&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>* pNewArray = new (16u) cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>[size];
        cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(cWallHitInfo&)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<bool, bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>[size];
        mArrayLength = size;
    } else {
        cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>* pNewArray = new (16u) cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>[size];
        cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>::~cDelegateCore() {
    delete[] mpArray;
}

__attribute__((weak)) void cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::shrink() {
    DDON_STUB("cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::shrink")
    /* stub */
}

void cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(uDDOModel*)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(uDDOModel*)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(uDDOModel*)>[size];
        cNodeT<void(MtObject::*)(uDDOModel*)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<void, void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>[size];
        cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<void, void(MtObject::*)(int)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(int)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(int)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(int)>[size];
        cNodeT<void(MtObject::*)(int)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<MtVector3, MtVector3(MtObject::*)()>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<void, void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<void, void(MtObject::*)(cWallHitInfo&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(cWallHitInfo&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(cWallHitInfo&)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(cWallHitInfo&)>[size];
        cNodeT<void(MtObject::*)(cWallHitInfo&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::~cDelegateCore() {
    delete[] mpArray;
}

cDelegateCore<unsigned int, unsigned int(MtObject::*)(MtVector3&, MtVector3&)>::~cDelegateCore() {
    delete[] mpArray;
}

void cDelegateCore<bool, bool(MtObject::*)(nKeyCommand::stGenericParam&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>* pNewArray = new (16u) cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>[size];
        cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<bool, bool(MtObject::*)(int)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<bool(MtObject::*)(int)>[size];
        mArrayLength = size;
    } else {
        cNodeT<bool(MtObject::*)(int)>* pNewArray = new (16u) cNodeT<bool(MtObject::*)(int)>[size];
        cNodeT<bool(MtObject::*)(int)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<bool, bool(MtObject::*)()>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<bool(MtObject::*)()>[size];
        mArrayLength = size;
    } else {
        cNodeT<bool(MtObject::*)()>* pNewArray = new (16u) cNodeT<bool(MtObject::*)()>[size];
        cNodeT<bool(MtObject::*)()>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<void, void(MtObject::*)(const MtVector3&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(const MtVector3&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(const MtVector3&)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(const MtVector3&)>[size];
        cNodeT<void(MtObject::*)(const MtVector3&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

void cDelegateCore<void, void(MtObject::*)(sCollision::TriangleInfo&)>::resize(u32 size) {
    if (mpArray == nullptr) {
        mpArray = new (16u) cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>[size];
        mArrayLength = size;
    } else {
        cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>* pNewArray = new (16u) cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>[size];
        cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>* pOldArray = mpArray;
        for (u32 i = 0; i < mArrayLength && i < size; i++) {
            pNewArray[i].mpThis = pOldArray[i].mpThis;
            pNewArray[i].mpFunc = pOldArray[i].mpFunc;
            pNewArray[i].mFuncName = pOldArray[i].mFuncName;
        }
        delete[] pOldArray;
        mpArray = pNewArray;
        mArrayLength = size;
    }
}

cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::~cDelegateCore() {
    delete[] mpArray;
}

