// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "sUnit.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nCollision { MtObject* copyObject(MtObject* pSrcObj, MtObject* pDestObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }
using u32 = unsigned int;
namespace nCollision { MtObject* createCloneObject(MtObject* pSrcObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }
using u16 = unsigned short;
namespace nCollision { u16 getAddonObjectVersion(MtObject* pObj); }

const MtDTI& nCollision::cAllocaterIntermediate::getDTI() const {
    return nCollision::cAllocaterIntermediate::DTI;
}

nCollision::cAllocaterIntermediate::cAllocaterIntermediate() {
}

nCollision::cAllocaterIntermediate::~cAllocaterIntermediate() {
}

MtObject* nCollision::cAllocaterIntermediate::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& nCollision::cScrCollisionMoveMatrix::getDTI() const {
    return nCollision::cScrCollisionMoveMatrix::DTI;
}

nCollision::cScrCollisionMoveMatrix::cScrCollisionMoveMatrix() {
    mFlgMoveEnable = false;
    mFlgMatResetSet = true;
    mFlgFirstSet = true;
    mFlgScaleSupport = false;
    for (u32 i = 0; i < 3; i++) {
        maFlgAllocateMatrix[i] = false;
        mpaMatrix[i] = &msMatIdentity;
        mpaMatrixInverse[i] = &msMatIdentity;
    }
}

nCollision::cScrCollisionMoveMatrix::~cScrCollisionMoveMatrix() {
    // Approximate from the ELF
    if (maFlgAllocateMatrix[0]) {
        MtMatrix* t0 = mpaMatrix[0];
        ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t0));
        mpaMatrix[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        mpaMatrixInverse[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        if (maFlgAllocateMatrix[1]) {
            MtMatrix* t1 = mpaMatrix[1];
            ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t1));
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        } else {
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        }
    } else {
        if (maFlgAllocateMatrix[1]) {
            MtMatrix* t1 = mpaMatrix[1];
            ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t1));
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        } else {
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        }
    }
}

u32 nCollision::cScrCollisionMoveMatrix::setMatrixForGame(const MtMatrix* pIntputMatrix, bool FlgResetSet, bool FlgAutoResetControl) {
    u32 ReturnCode = 0;
    if (pIntputMatrix == nullptr) {
        if (mFlgMoveEnable) {
            if (mFlgMatResetSet) {
                ReturnCode = 2;
            } else {
                ReturnCode = 4;
            }
        }
        initMatrixAll();
        return ReturnCode;
    }
    bool FlgNextResetSet = FlgResetSet;
    if (FlgAutoResetControl) {
        if (!FlgResetSet) {
        const __m128 t0 = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
        const __m128 t1 = _mm_set1_ps(1.1920929e-07f);
        const __m128 t2 = _mm_castsi128_ps(_mm_set1_epi32(1));
        const MtMatrix& t3 = *mpaMatrix[0];
        const __m128 t4 = _mm_cmple_ps(_mm_and_ps(_mm_sub_ps(_mm_loadu_ps(&pIntputMatrix->m[0].x), _mm_loadu_ps(&t3.m[0].x)), t0), t1);
        const __m128 t5 = _mm_cmple_ps(_mm_and_ps(_mm_sub_ps(_mm_loadu_ps(&pIntputMatrix->m[1].x), _mm_loadu_ps(&t3.m[1].x)), t0), t1);
        const __m128 t6 = _mm_cmple_ps(_mm_and_ps(_mm_sub_ps(_mm_loadu_ps(&pIntputMatrix->m[2].x), _mm_loadu_ps(&t3.m[2].x)), t0), t1);
        const __m128 t7 = _mm_cmple_ps(_mm_and_ps(_mm_sub_ps(_mm_loadu_ps(&pIntputMatrix->m[3].x), _mm_loadu_ps(&t3.m[3].x)), t0), t1);
        typedef s32 v4i __attribute__((vector_size(16)));
        const v4i t8 = reinterpret_cast<v4i>(_mm_and_ps(_mm_and_ps(_mm_and_ps(t7, t6), _mm_and_ps(t5, t4)), t2));
        FlgResetSet = t8[0] && t8[1] && t8[2] && t8[3];
        }
        FlgNextResetSet = FlgResetSet | mFlgFirstSet;
    }
    if (mFlgMoveEnable) {
        if ((mFlgMatResetSet && FlgNextResetSet) || (!mFlgMatResetSet && !FlgNextResetSet)) {
            ReturnCode = 0;
        } else if (mFlgMatResetSet && !FlgNextResetSet) {
            ReturnCode = 5;
        } else if (!mFlgMatResetSet && FlgNextResetSet) {
            ReturnCode = 6;
        }
    } else {
        if (FlgNextResetSet) {
            ReturnCode = 1;
        } else {
            ReturnCode = 3;
        }
    }
    mFlgMoveEnable = true;
    mFlgMatResetSet = FlgNextResetSet;
    if (FlgNextResetSet) {
        if (!FlgResetSet) {
            mFlgFirstSet = false;
        }
        setMatrixByID(*pIntputMatrix, 0u);
        for (u32 i = 1; i < 3; i++) {
            if (maFlgAllocateMatrix[i]) {
                freeMatrixByID(i);
            }
            mpaMatrix[i] = mpaMatrix[0];
            mpaMatrixInverse[i] = mpaMatrixInverse[0];
        }
    } else {
        allocMatrixByID(0u);
        allocMatrixByID(2u);
        MtMatrix* t10 = mpaMatrix[2];
        mpaMatrix[2] = mpaMatrix[0];
        mpaMatrix[0] = t10;
        MtMatrix* t11 = mpaMatrixInverse[2];
        mpaMatrixInverse[2] = mpaMatrixInverse[0];
        mpaMatrixInverse[0] = t11;
        setMatrixByID(*pIntputMatrix, 0u);
        const MtMatrix MatrixM = *mpaMatrix[2];
        const MtMatrix& MatrixO = MatrixM;
        const MtMatrix& MatrixN = *mpaMatrix[0];
        MtMatrix t9;
        t9.m[0] = MatrixN.m[0] - MatrixO.m[0];
        t9.m[1] = MatrixN.m[1] - MatrixO.m[1];
        t9.m[2] = MatrixN.m[2] - MatrixO.m[2];
        t9.m[3] = MatrixN.m[3] - MatrixO.m[3];
        const MtMatrix MatrixH = t9 * 0.5f + MatrixO;
        setMatrixByID(MatrixH, 1u);
    }
    return ReturnCode;
}

__attribute__((weak)) void nCollision::cScrCollisionMoveMatrix::setMatrixByID(const MtMatrix& InputMatrix, u32 id) {
    DDON_STUB("nCollision::cScrCollisionMoveMatrix::setMatrixByID")
    /* stub */
}

void nCollision::cScrCollisionMoveMatrix::freeMatrixByID(u32 id) {
    if (maFlgAllocateMatrix[id]) {
        MtMatrix* t0 = mpaMatrix[id];
        ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t0));
        maFlgAllocateMatrix[id] = false;
        mpaMatrix[id] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        mpaMatrixInverse[id] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
    } else {
        mpaMatrix[id] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        mpaMatrixInverse[id] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
    }
}

void nCollision::cScrCollisionMoveMatrix::initMatrixAll() {
    mFlgMoveEnable = false;
    mFlgMatResetSet = true;
    if (maFlgAllocateMatrix[0]) {
        MtMatrix* t0 = mpaMatrix[0];
        ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t0));
        maFlgAllocateMatrix[0] = false;
        mpaMatrix[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        mpaMatrixInverse[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        if (maFlgAllocateMatrix[1]) {
            MtMatrix* t1 = mpaMatrix[1];
            ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t1));
            maFlgAllocateMatrix[1] = false;
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                maFlgAllocateMatrix[2] = false;
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            } else {
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        } else {
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                maFlgAllocateMatrix[2] = false;
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            } else {
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        }
    } else {
        mpaMatrix[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        mpaMatrixInverse[0] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
        if (maFlgAllocateMatrix[1]) {
            MtMatrix* t1 = mpaMatrix[1];
            ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t1));
            maFlgAllocateMatrix[1] = false;
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                maFlgAllocateMatrix[2] = false;
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            } else {
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        } else {
            mpaMatrix[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            mpaMatrixInverse[1] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            if (maFlgAllocateMatrix[2]) {
                MtMatrix* t2 = mpaMatrix[2];
                ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memFree(static_cast<void*>(t2));
                maFlgAllocateMatrix[2] = false;
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            } else {
                mpaMatrix[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
                mpaMatrixInverse[2] = &::nCollision::cScrCollisionMoveMatrix::msMatIdentity;
            }
        }
    }
}

alignas(16) unsigned char nCollision_cScrCollisionMoveMatrix_msMatIdentity_bytes[64] __asm__("_ZN10nCollision23cScrCollisionMoveMatrix13msMatIdentityE") = {0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f};

MtObject* nCollision::cScrCollisionMoveMatrix::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cScrCollisionMoveMatrix;
}

const MtDTI& nCollision::cScrCommonFilter::getDTI() const {
    return nCollision::cScrCommonFilter::DTI;
}

nCollision::cScrCommonFilter::cScrCommonFilter() {
    mScrType = 0xFFFFFFFF;
    mScrGroup = 1;
    mScrGroupIndex = 0;
}

nCollision::cScrCommonFilter::~cScrCommonFilter() {
}

void nCollision::cScrCommonFilter::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mScrType", &mScrType, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "ScrGroup", reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::getScrGroup), reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::setScrGroupByBit), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "ScrGroup(Index)", reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::getScrGroupIndex), reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::setScrGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void nCollision::cScrCommonFilter::createPropertySupport(MtPropertyList& s, MtObject* pOwner, MT_CTSTR TypeName, MT_CTSTR GroupName, MT_CTSTR GroupNameIndex) {
    s << ::MtProperty(static_cast<MtObject*>(this), TypeName, &mScrType, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, GroupName, reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::getScrGroup), reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::setScrGroupByBit), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U8, GroupNameIndex, reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::getScrGroupIndex), reinterpret_cast<MT_MFUNC>(&::nCollision::cScrCommonFilter::setScrGroup), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b85450 __attribute__((used)) = &nCollision::cScrCommonFilter::getScrGroup;

static auto ddon_emit_0x01b85460 __attribute__((used)) = &nCollision::cScrCommonFilter::getScrGroupIndex;

void nCollision::cScrCommonFilter::setScrGroup(u8 NewGroupIndex) {
    if (NewGroupIndex <= 32) {
        mScrGroup = static_cast<unsigned int>(1ul << static_cast<unsigned long>(NewGroupIndex & 63));
    } else {
        mScrGroup = 1;
    }
    mScrGroupIndex = NewGroupIndex;
}

void nCollision::cScrCommonFilter::setScrGroupByBit(u32 GroupBit) {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    unsigned int v1_0;
    for (;;) {
        if (((static_cast<unsigned long>(GroupBit) >> static_cast<unsigned long>(i0_0 & 63u)) & 1ul) != 0) {
            v1_0 = i0_0;
            break;
        } else {
            if (static_cast<unsigned char>(i0_0 + 1u) <= 31) {
                i0_0 = i0_0 + 1u;
            } else {
                v1_0 = i0_0 + 1u;
                break;
            }
        }
    }
    mScrGroup = static_cast<unsigned int>(1ul << static_cast<unsigned long>(v1_0 & 63u));
    if (static_cast<unsigned char>(v1_0) == 32) {
        mScrGroupIndex = 0;
    } else {
        mScrGroupIndex = static_cast<unsigned char>(v1_0);
    }
}

nCollision::cScrCommonFilter& nCollision::cScrCommonFilter::operator=(const nCollision::cScrCommonFilter& src) {
    mScrType = src.mScrType;
    mScrGroup = src.mScrGroup;
    return *this;
}

MtObject* nCollision::cScrCommonFilter::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cScrCommonFilter;
}

const MtDTI& nCollision::uPreviewModel::getDTI() const {
    return nCollision::uPreviewModel::DTI;
}

void nCollision::uPreviewModel::move() {
    if (mpOwner != nullptr) {
        if (mpOwner->isEnableInstance()) {
            this->::uModel::move();
        } else {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17)) & 223;
            kill();
        }
    } else {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17)) & 223;
        kill();
    }
}

MtObject* nCollision::uPreviewModel::MyDTI::newInstance() const {
    return new (16u) ::nCollision::uPreviewModel;
}

const MtDTI& nCollisionUtil::cOwnerSystem::getDTI() const {
    return nCollisionUtil::cOwnerSystem::DTI;
}

nCollisionUtil::cOwnerSystem::cOwnerSystem() {
    mpOwner = nullptr;
    mFlgRegistedOwner = false;
    mFlgOwnerIsUnit = false;
}

nCollisionUtil::cOwnerSystem::~cOwnerSystem() {
}

void nCollisionUtil::cOwnerSystem::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "RegistOwner", &mFlgRegistedOwner, 1u, 0u);
}

bool nCollisionUtil::cOwnerSystem::isEnableOwner() const {
    if (!mFlgRegistedOwner) {
        return true;
    }
    if (mpOwner == nullptr || !mpOwner->isEnableInstance()) {
        return false;
    }
    if (mFlgOwnerIsUnit) {
        cUnit* pOwnerUnit = static_cast<cUnit*>(mpOwner);
        if (pOwnerUnit->getMoveLine() != NOT_CHAINED && pOwnerUnit->getBeFlag() >= cUnit::BEFLAG_PRE_DELETE) {
            return false;
        }
    }
    return true;
}

void nCollisionUtil::cOwnerSystem::registOwner(MtObject* pOwner) {
    if (pOwner != nullptr) {
        mpOwner = pOwner;
        mFlgRegistedOwner = true;
        mFlgOwnerIsUnit = MtObject::DTI == cUnit::DTI;
    }
}

void nCollisionUtil::cOwnerSystem::unregistOwner() {
    mpOwner = nullptr;
}

MtObject* nCollisionUtil::cOwnerSystem::getRegistOwner() const {
    return mpOwner;
}

MtObject* nCollisionUtil::cOwnerSystem::MyDTI::newInstance() const {
    return new (16u) ::nCollisionUtil::cOwnerSystem;
}

MtObject* nCollision::createCloneObject(MtObject* pSrcObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute) {
    if (pSrcObj != nullptr) {
        const MtDTI& t0 = pSrcObj->getDTI();
        MtObject* pDestObj = t0.newInstance();
        if (pDestObj != nullptr) {
            nCollision::copyObject(pSrcObj, pDestObj, FlgFastDtiCheck, SkipPropertyAttribute);
            return pDestObj;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) MtObject* nCollision::copyObject(MtObject* pSrcObj, MtObject* pDestObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute) {
    DDON_STUB("nCollision::copyObject")
    return nullptr;
}

u16 nCollision::getAddonObjectVersion(MtObject* pObj) {
    if (pObj != nullptr) {
        MtPropertyList s;
        pObj->createProperty(s);
        MtProperty* pProp = s.begin();
        if (pProp != nullptr) {
            if (((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pProp) + 8)) == 5) && (strcmp(reinterpret_cast<const char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pProp) + 0)), "ver") == 0)) {
                u16 t0 = pProp->getU16();
                return t0;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

inline nCollision::cAllocaterIntermediate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cAllocaterIntermediate::MyDTI nCollision::cAllocaterIntermediate::DTI("nCollision::cAllocaterIntermediate", &::MtObject::DTI, 8ul, 0u, 1u);

inline nCollision::cScrCommonFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrCommonFilter::MyDTI nCollision::cScrCommonFilter::DTI("nCollision::cScrCommonFilter", &::MtObject::DTI, 24ul, 0u, 0u);

inline nCollision::cScrCollisionMoveMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrCollisionMoveMatrix::MyDTI nCollision::cScrCollisionMoveMatrix::DTI("nCollision::cScrCollisionMoveMatrix", &::MtObject::DTI, 72ul, 0u, 0u);

inline nCollision::uPreviewModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::uPreviewModel::MyDTI nCollision::uPreviewModel::DTI("nCollision::uPreviewModel", &::uModel::DTI, 8048ul, 0u, 2u);

inline nCollisionUtil::cOwnerSystem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollisionUtil::cOwnerSystem::MyDTI nCollisionUtil::cOwnerSystem::DTI("nCollisionUtil::cOwnerSystem", &::MtObject::DTI, 24ul, 0u, 0u);

inline bool nCollision::cScrCollisionMoveMatrix::allocMatrixByID(u32 id) {
    if (maFlgAllocateMatrix[id]) {
        return false;
    }
    maFlgAllocateMatrix[id] = true;
    MtMatrix* pMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(nCollision::cScrCollisionMoveMatrix::DTI)->memAlloc(sizeof(MtMatrix) * 2, 16u));
    mpaMatrix[id] = pMatrix;
    mpaMatrixInverse[id] = pMatrix + 1;
    *mpaMatrix[id] = msMatIdentity;
    *mpaMatrixInverse[id] = msMatIdentity;
    return true;
}

inline void* nCollision::cScrCollisionMoveMatrix::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCollision::cScrCollisionMoveMatrix::DTI)->memAlloc(sz, align, ::nCollision::cScrCollisionMoveMatrix::DTI.::MtDTI::getID());
}

