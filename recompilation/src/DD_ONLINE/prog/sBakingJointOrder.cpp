// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <kernel.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sBakingJointOrder.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtThread.h"
#include "cBakeModel.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpCharacterEdit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nDrawCommandCache.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rModel.h"
#include "sFlag.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sScene.h"
#include "../../XFramework/sUnit.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModelPl.h"
#include "uHuman.h"
#include "uMockUpModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

BakedQueue::BakedQueue() {
    mBakeState = static_cast<BAKED_STATE::DECL>(0);
    mpOrderUnit = nullptr;
    mLock = 0;
    mSolidModelNum = 0;
    mSoftModelNum = 0;
    mPriority = 0;
    for (u32 i = 0; i < 6; ++i) {
        mpCache[i] = nullptr;
    }
    mpInfoCallBack = nullptr;
    mpOwnerProtectUnit = nullptr;
    mCacheLock = 0;
}

BakedQueue::~BakedQueue() {
    DDON_STUB("BakedQueue::~BakedQueue")
    /* stub */
}

__attribute__((weak)) void sBakingJointOrder::asyncBakeJointOrder() {
    DDON_STUB("sBakingJointOrder::asyncBakeJointOrder")
    /* stub */
}

void sBakingJointOrder::syncBakeJointOrder() {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    for (BakedQueue* p0_2 = &mBakeModelQueue[0]; i0_0 <= 159u; i0_0 = i0_0 + 1u, p0_2 += 1) {
        if (p0_2->getState() == BakedQueue::BAKED_STATE::SYNC) {
            mBakeModelQueue[i0_0].mpInfoCallBack->setRenewalEnvelope();
            p0_2->mBakeState = static_cast<volatile BakedQueue::BAKED_STATE::DECL>(8);
            mBakeModelQueue[i0_0].mpOrderUnit->resetAllMaterial();
            return;
        }
    }
}

const MtDTI& sBakingJointOrder::getDTI() const {
    return sBakingJointOrder::DTI;
}

void* sBakingJointOrder::operator new(size_t sz, u32 align) {
    return sBakingJointOrder::getAllocator()->memAlloc(sz, align, sBakingJointOrder::DTI.getID());
}

sBakingJointOrder::sBakingJointOrder() {
    mpInstance = this;
    mpSemaphore = new MtSemaphore(0, MAX_BAKE_MODELS_NUM, nullptr);
    mTerminateBakeJointThread = false;
    mpBakeJointThread = new (16u) BakeJointThread(this);
    mpBakeJointThread->setPriority(710);
    mpBakeJointThread->resume();
    const u32 large_size = 4194304;
    const u32 small_size = 2097152;
    mpConvertAllocator = getAllocator()->memAlloc(large_size, 16);
    mpBakeModelAllocator = getAllocator()->memAlloc(small_size, 16);
    nCEnvelope::setConvertEnvelopeLargeAllocator(mpConvertAllocator, large_size);
    nCEnvelope::setConvertEnvelopeSmallAllocator(mpBakeModelAllocator, small_size);
    memset(maDeleteUnits, 0, sizeof(maDeleteUnits));
    mIsEnableBakingJoint = true;
    mIsBusy = false;
    setThreadSafe(true);
}

__attribute__((noinline)) sBakingJointOrder::~sBakingJointOrder() {
    DDON_STUB("sBakingJointOrder::~sBakingJointOrder")
    /* stub */
}

void sBakingJointOrder::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnableBakingJoint", &mIsEnableBakingJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "maDeleteUnits", reinterpret_cast<MtObject* *>(&maDeleteUnits[0]), 32u, 320u);
}

MtUI* sBakingJointOrder::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sBakingJointOrder::reset() {
}

void sBakingJointOrder::move() {
}

void sBakingJointOrder::createMenu(MtPropertyList& s) {
}

bool sBakingJointOrder::addBakeQueue(sBakingJointOrder::BAKE_HANDLE& handle, uModel* powner, cpBakeJoint* pcallback) {
    if (handle != INVALID_BAKE_HANDLE) {
        return false;
    }
    lock();
    for (u32 i = 0; i < MAX_BAKE_MODELS_NUM; i++) {
        if (!mBakeModelQueue[i].isLock() && mBakeModelQueue[i].lock()) {
            handle = i;
            mBakeModelQueue[i].mpInfoCallBack = pcallback;
            mBakeModelQueue[i].mpOwnerProtectUnit = powner;
            for (u32 k = 0; k < BakedQueue::MAX_SOFT_MODELS_NUM; k++) {
                if (mBakeModelQueue[i].mpCache[k] != nullptr) {
                    mBakeModelQueue[i].mpCache[k]->release();
                    mBakeModelQueue[i].mpCache[k] = nullptr;
                }
            }
            unlock();
            return true;
        }
    }
    unlock();
    return false;
}

void sBakingJointOrder::returnBakeQueue(const sBakingJointOrder::BAKE_HANDLE index) {
    if (index == 0xFFFFFFFFu) {
        return;
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        if (mBakeModelQueue[index].mLock == 1) {
            if (mBakeModelQueue[index].mBakeState != static_cast<volatile BakedQueue::BAKED_STATE::DECL>(0)) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            } else {
                if (mBakeModelQueue[index].mLock == 1) {
                    if (sceAtomicCompareAndSwap32Relaxed(&mBakeModelQueue[index].mLock, 1, 0) == 1) {
                        mBakeModelQueue[index].mpInfoCallBack = nullptr;
                        mBakeModelQueue[index].mpOrderUnit = nullptr;
                    }
                }
            }
        }
        if (!(mThreadSafe || (cSystem::mJobSafe))) {
            return;
        } else {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
            return;
        }
    }
}

bool sBakingJointOrder::setBakeModel(const sBakingJointOrder::BAKE_HANDLE handle, rModel* pBaseModel) {
    if (handle == INVALID_BAKE_HANDLE) {
        return false;
    }
    BakedQueue* pbq = &mBakeModelQueue[handle];
    if (pbq->mLock != BakedQueue::LOCK_FLAG::LOCK) {
        return false;
    }
    cBakeModel* t1 = &pbq->mBakingBaseModel;
    u8* t2 = reinterpret_cast<u8*>(t1);
    // workaround
    *reinterpret_cast<volatile u32*>(t2 + 0x8) = 0;
    *reinterpret_cast<rModel::PRIMITIVE_INFO* volatile*>(t2 + 0x38) = nullptr;
    *reinterpret_cast<volatile u32*>(t2 + 0x40) = 0;
    u8* t3 = t2 + 0x1a0;
    u8* t4 = t2 + 0x5a8;
    u8* t5 = t2 + 0xa28;
    *reinterpret_cast<volatile u32*>(t2 + 0x30) = 0;
    *reinterpret_cast<u8* volatile*>(t2 + 0x28) = nullptr;
    *reinterpret_cast<nDraw::IndexBuffer* volatile*>(t2 + 0x20) = nullptr;
    *reinterpret_cast<nDraw::VertexBuffer* volatile*>(t2 + 0x18) = nullptr;
    *reinterpret_cast<rModel* volatile*>(t2 + 0x10) = nullptr;
    *reinterpret_cast<volatile u32*>(t2 + 0x58) = 0;
    *reinterpret_cast<nDraw::Material** volatile*>(t2 + 0x50) = nullptr;
    *reinterpret_cast<nDraw::Material** volatile*>(t2 + 0x48) = nullptr;
    memset(t3, 0, 0x401);
    memset(t4, 0, 0x480);
    memset(t5, 0xff, 0x180);
    *reinterpret_cast<f32*>(t2 + 0x80) = 1.0f;
    t1->setModel(pBaseModel, true);
    return true;
}

bool sBakingJointOrder::setBakeSolidModels(const sBakingJointOrder::BAKE_HANDLE handle, uModel* pCallerUnit, rModel* * mpaSolidModels, const u32 models_num) {
    BakedQueue* pbq;
    u32 i;
    if (handle != 0xFFFFFFFFu) {
        pbq = &mBakeModelQueue[handle];
        if (pbq->isLock()) {
            for (i = models_num; i != 0; --i) {
                pbq->mSolidModels[models_num - i].initialize();
                pbq->mSolidModels[models_num - i].setModel(*mpaSolidModels++, true);
                pbq->mSolidModels[models_num - i].setConvertJointTable(pCallerUnit);
            }
            pbq->mSolidModelNum = models_num;
            return true;
        }
    }
    return false;
}

bool sBakingJointOrder::setBakeSoftModels(const sBakingJointOrder::BAKE_HANDLE handle, uModel* pCallerUnit, rModel* * mpaSoftModels, const u32 models_num) {
    // Approximate from the ELF
    u32 v2_0;
    if (handle != 0xFFFFFFFFu) {
        if (mBakeModelQueue[handle].mLock == 1) {
            if (models_num != 0) {
                rModel* * p0_3 = mpaSoftModels;
                u32 v0_8 = models_num;
                for (cBakeModelEx* p0_9 = &mBakeModelQueue[handle].mSoftModels[0];;) {
                    p0_9->initialize();
                    p0_9->setModel(*p0_3, true);
                    p0_9->mpCallBack = mBakeModelQueue[handle].mpInfoCallBack;
                    p0_9->mpCallerUnit = pCallerUnit;
                    p0_9->setConvertJointTable(pCallerUnit);
                    p0_9->setCustomSimSoftBody(&(*p0_3)->::cResource::mPath[0], &mBakeModelQueue[handle], pCallerUnit);
                    if ((v0_8 - 1u) != 0) {
                        p0_3 += 1;
                        v0_8 += 0xFFFFFFFFu;
                        p0_9 += 1;
                    } else {
                        break;
                    }
                }
            }
            mBakeModelQueue[handle].mSoftModelNum = models_num;
            v2_0 = (models_num & 0xFFFFFF00u) | 1u;
        } else {
            v2_0 = 0;
        }
    } else {
        v2_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v2_0));
}

bool sBakingJointOrder::orderBakeQueue(const sBakingJointOrder::BAKE_HANDLE handle, uModel* pOriginModel, sBakingJointOrder::ORDER_PRIORITY::DECL priority) {
    if (handle != 0xFFFFFFFFu) {
        if (mBakeModelQueue[handle].mLock == 1) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            if (mBakeModelQueue[handle].mBakeState != static_cast<volatile BakedQueue::BAKED_STATE::DECL>(0)) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return false;
            } else {
                mBakeModelQueue[handle].mpOrderUnit = pOriginModel;
                mBakeModelQueue[handle].mPriority = static_cast<u32>(priority);
                mBakeModelQueue[handle].mBakeState = static_cast<volatile BakedQueue::BAKED_STATE::DECL>(1);
                sceKernelSignalSema(mpSemaphore->mHandle, 1);
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sBakingJointOrder::execBakeQueue(const sBakingJointOrder::BAKE_HANDLE handle, uModel* pOriginModel, sBakingJointOrder::ORDER_PRIORITY::DECL priority) {
    if (handle == 0xffffffffu) {
        return false;
    }
    BakedQueue* pbq = &mBakeModelQueue[handle];
    rModel* pModel = pOriginModel->getModel();
    uModel* pmod;
    cpCharacterEdit* pCharEdit = nullptr;
    if (pOriginModel->isKindOf(uHuman::DTI)) {
        uHuman* pHuman = static_cast<uHuman*>(pOriginModel);
        if (pHuman != nullptr) {
            pCharEdit = pHuman->mpCharacterEdit;
        }
    }
    if (pOriginModel->isKindOf(uDDOActorModelPl::DTI)) {
        uDDOActorModelPl* pActor = static_cast<uDDOActorModelPl*>(pOriginModel);
        if (pActor != nullptr) {
            pCharEdit = pActor->mpCharacterEdit;
        }
    }
    if (pCharEdit != nullptr) {
        uMockUpModel* pMockUpModel = static_cast<uMockUpModel*>(sUnitManager::newDDOModel(uMockUpModel::DTI, nullptr).mpUnit);
        if (pMockUpModel == nullptr || pMockUpModel->mpCharacterEdit == nullptr) {
            return false;
        }
        pMockUpModel->mpCharacterEdit->setBaking();
        pMockUpModel->mpCharacterEdit->setResource(pCharEdit->getResource());
        pMockUpModel->updateBody(true);
        pMockUpModel->setup();
        pMockUpModel->move();
        pmod = pMockUpModel;
    } else {
        pmod = new (16u) uModel;
        if (pmod != nullptr) {
            pmod->setModel(pModel);
        }
    }
    if (pmod == nullptr) {
        return false;
    }
    pmod->setVisible(false);
    pbq->mpInfoCallBack->setBakeMotion(pmod);
    pmod->updateJointDependency();
    pmod->moveMotion();
    pmod->updateLocalMatrix();
    pmod->updateWorldMatrix();
    if (pModel == nullptr || !pModel->isEnableInstance() || pModel->isIntermediate()) {
        delete pmod;
        return false;
    }
    pbq->mpInfoCallBack->buildJointIndexTable();
    pbq->mBakingBaseModel.buildJointIndexTable(pmod);
    for (u32 i = 0; i < pbq->mSolidModelNum; i++) {
        pbq->mSolidModels[i].buildJointIndexTable(pmod);
    }
    for (u32 i = 0; i < pbq->mSoftModelNum; i++) {
        pbq->mSoftModels[i].buildJointIndexTable(pmod);
    }
    if (!pOriginModel->isEnable()) {
        delete pmod;
        return false;
    }
    pbq->mBakingBaseModel.buildBakeJointsVertex(pbq->mpInfoCallBack, pmod, false);
    for (u32 i = 0; i < pbq->mSolidModelNum; i++) {
        pbq->mSolidModels[i].buildBakeJointsVertex(pbq->mpInfoCallBack, pmod, false);
    }
    for (u32 i = 0; i < pbq->mSoftModelNum; i++) {
        pbq->mSoftModels[i].buildBakeJointsVertex(pbq->mpInfoCallBack, pmod, true);
    }
    buildInverseMatrix(pbq);
    for (u32 i = 0; i < pbq->mSoftModelNum; i++) {
        pbq->mSoftModels[i].convertSoftBody();
    }
    delete pmod;
    pbq->mBakeState = BakedQueue::BAKED_STATE::SYNC;
    return true;
}

__attribute__((weak)) bool sBakingJointOrder::releaseBakeQueue(const sBakingJointOrder::BAKE_HANDLE index) {
    DDON_STUB("sBakingJointOrder::releaseBakeQueue")
    return {};
}

__attribute__((weak)) void sBakingJointOrder::setCommonStateModelOrder(cDraw* pdraw, uModel* punit, cpBakeJoint* pcallback) {
    DDON_STUB("sBakingJointOrder::setCommonStateModelOrder")
    /* stub */
}

__attribute__((weak)) void sBakingJointOrder::drawBakingModelOrder(cDraw* pdraw, uModel* punit, const sBakingJointOrder::BAKE_HANDLE handle) {
    DDON_STUB("sBakingJointOrder::drawBakingModelOrder")
    /* stub */
}

bool sBakingJointOrder::isBaked(const sBakingJointOrder::BAKE_HANDLE index) {
    if (index != 0xFFFFFFFFu) {
        return mBakeModelQueue[index].mBakeState == static_cast<volatile BakedQueue::BAKED_STATE::DECL>(8);
    } else {
        return false;
    }
}

__attribute__((weak)) void sBakingJointOrder::buildInverseMatrix(BakedQueue* pbq) {
    DDON_STUB("sBakingJointOrder::buildInverseMatrix")
    /* stub */
}

void sBakingJointOrder::removeProtectUnits(cUnit* punit) {
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sBakingJointOrder::checkProtectUnits() {
    DDON_STUB("sBakingJointOrder::checkProtectUnits")
    /* stub */
}

void sBakingJointOrder::addDeleteUnitsQueue(cUnit* punit) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    cUnit* * p0_0 = &maDeleteUnits[0];
    for (unsigned int i0_1 = 0; i0_1 <= 319u; p0_0 += 1, i0_1 += 1u) {
        if ((*p0_0) == nullptr) {
            *p0_0 = punit;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sBakingJointOrder::checkDeleteUnits() {
    lock();
    for (u32 i = 0; i < MAX_PROTECT_UNITS_NUM; i++) {
        cUnit* pd = maDeleteUnits[i];
        if (pd != nullptr) {
            for (u32 q = 0; q < MAX_BAKE_MODELS_NUM; q++) {
                if (mBakeModelQueue[q].isLock()) {
                    if (mBakeModelQueue[q].mpInfoCallBack->getOwnerUnit() == pd) {
                        switch (mBakeModelQueue[q].getState()) {
                        case BakedQueue::BAKED_STATE::NONE:
                        case BakedQueue::BAKED_STATE::BAKED:
                            releaseBakeQueue(q);
                            returnBakeQueue(q);
                            delete maDeleteUnits[i];
                            maDeleteUnits[i] = nullptr;
                            break;
                        default:
                            break;
                        }
                        break;
                    }
                }
            }
        }
    }
    unlock();
}

void sBakingJointOrder::terminateThread() {
    mTerminateBakeJointThread = true;
    sceKernelSignalSema(mpSemaphore->mHandle, 1);
    if (mpBakeJointThread != nullptr) {
        delete mpBakeJointThread;
        mpBakeJointThread = nullptr;
        MtSemaphore* t1 = mpSemaphore;
        if (t1 != nullptr) {
            sceKernelDeleteSema(t1->mHandle);
            ::operator delete(static_cast<void*>(t1));
            mpSemaphore = nullptr;
        }
    } else {
        MtSemaphore* t1 = mpSemaphore;
        if (t1 != nullptr) {
            sceKernelDeleteSema(t1->mHandle);
            ::operator delete(static_cast<void*>(t1));
            mpSemaphore = nullptr;
        }
    }
}

void sBakingJointOrder::flushAllCache() {
    u32 i;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        i = 0;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        } else {
            i = 0;
        }
    }
    for (;;) {
        if (mBakeModelQueue[i].mpCache[0] != nullptr) {
            mBakeModelQueue[i].mpCache[0]->release();
            mBakeModelQueue[i].mpCache[0] = nullptr;
        }
        if (mBakeModelQueue[i].mpCache[1] != nullptr) {
            mBakeModelQueue[i].mpCache[1]->release();
            mBakeModelQueue[i].mpCache[1] = nullptr;
        }
        if (mBakeModelQueue[i].mpCache[2] != nullptr) {
            mBakeModelQueue[i].mpCache[2]->release();
            mBakeModelQueue[i].mpCache[2] = nullptr;
        }
        if (mBakeModelQueue[i].mpCache[3] != nullptr) {
            mBakeModelQueue[i].mpCache[3]->release();
            mBakeModelQueue[i].mpCache[3] = nullptr;
        }
        if (mBakeModelQueue[i].mpCache[4] != nullptr) {
            mBakeModelQueue[i].mpCache[4]->release();
            mBakeModelQueue[i].mpCache[4] = nullptr;
        }
        if (mBakeModelQueue[i].mpCache[5] != nullptr) {
            mBakeModelQueue[i].mpCache[5]->release();
            mBakeModelQueue[i].mpCache[5] = nullptr;
        }
        if (i != 159) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

sBakingJointOrder* sBakingJointOrder::mpInstance;

inline sBakingJointOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBakingJointOrder::MyDTI sBakingJointOrder::DTI("sBakingJointOrder", &::cSystem::DTI, 0x8B9240ul, 0u, 0u);

MtObject* sBakingJointOrder::MyDTI::newInstance() const {
    return new (16u) sBakingJointOrder;
}

void sBakingJointOrder::BakeJointThread::execute(void* pcontext) {
    mpBJSystem->asyncBakeJointOrder();
}

