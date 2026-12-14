// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "sEffectExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../generated/shared/MtMathUtil.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cEffectOnce.h"
#include "../../XFramework/cParticleManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cZoneCategoryEffectExt.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerEffect.h"
#include "cZoneListenerMulti.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/rEffect2D.h"
#include "../../XFramework/rEffectList.h"
#include "rEffectProvider.h"
#include "rOutlineParamList.h"
#include "rTbl2.h"
#include "../../XFramework/rTexture.h"
#include "rWepCateResTbl.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uBaseEffect.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEfCam.h"
#include "../../XFramework/uEffect.h"
#include "../../XFramework/uEffect2D.h"
#include "uEffect2DExt.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cVfxLightInfluence::getDTI() const {
    return cVfxLightInfluence::DTI;
}

void cVfxLightInfluence::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLightIntensity", &mLightIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom1", &mCustom1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom2", &mCustom2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom3", &mCustom3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom4", &mCustom4, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom6", &mCustom6, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnv1", &mEnv1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnv2", &mEnv2, 0u, 0u);
}

inline cVfxLightInfluence::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cVfxLightInfluence::MyDTI cVfxLightInfluence::DTI("cVfxLightInfluence", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cVfxLightInfluence::MyDTI::newInstance() const {
    return new (16u) cVfxLightInfluence;
}

const MtDTI& rVfxLightInfluence::getDTI() const {
    return rVfxLightInfluence::DTI;
}

bool rVfxLightInfluence::loadData(MtDataReader& in, cVfxLightInfluence* pData) {
    nDDOIO::readData(in, pData->mLightIntensity);
    nDDOIO::readData(in, pData->mCustom1);
    nDDOIO::readData(in, pData->mCustom2);
    nDDOIO::readData(in, pData->mCustom3);
    nDDOIO::readData(in, pData->mCustom4);
    nDDOIO::readData(in, pData->mCustom6);
    nDDOIO::readData(in, pData->mEnv1);
    nDDOIO::readData(in, pData->mEnv2);
    return true;
}

MT_CTSTR rVfxLightInfluence::getExt() const {
    return "eli";
}

u32 rVfxLightInfluence::getDataVersion() const {
    return 3;
}

inline rVfxLightInfluence::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rVfxLightInfluence::MyDTI rVfxLightInfluence::DTI("rVfxLightInfluence", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rVfxLightInfluence::MyDTI::newInstance() const {
    return new (16u) rVfxLightInfluence;
}

const MtDTI& sEffectExt::getDTI() const {
    return sEffectExt::DTI;
}

void* sEffectExt::operator new(size_t sz, u32 align) {
    return sEffectExt::getAllocator()->memAlloc(sz, align, sEffectExt::DTI.getID());
}

__attribute__((noinline)) sEffectExt::~sEffectExt() {
    DDON_STUB("sEffectExt::~sEffectExt")
    /* stub */
}

void sEffectExt::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbHitWorld", &mbHitWorld, 0u, 0u);
    this->sEffect::createProperty(s);
}

__attribute__((weak)) void sEffectExt::move() {
    DDON_STUB("sEffectExt::move")
    /* stub */
}

MOVE_LINE sEffectExt::getEffectMoveLine() const {
    return LINE_24;
}

MOVE_LINE sEffectExt::getEffectEventMoveLine() const {
    return LINE_21;
}

MOVE_LINE sEffectExt::getEffectToolUnitMoveLine() const {
    return LINE_28;
}

MOVE_LINE sEffectExt::getEffectToolUnitEventMoveLine() const {
    return LINE_28;
}

MOVE_LINE sEffectExt::getEffectModelMoveLine() const {
    return LINE_22;
}

MOVE_LINE sEffectExt::getEffectModelEventMoveLine() const {
    return LINE_22;
}

MOVE_LINE sEffectExt::getEffectMultiFilterMoveLine() const {
    return LINE_27;
}

MOVE_LINE sEffectExt::getEffectFilterMoveLine() const {
    return LINE_27;
}

MOVE_LINE sEffectExt::getEffectFilterEventMoveLine() const {
    return LINE_27;
}

u64 sEffectExt::getEffectFilterUnitGroupBit() const {
    return 0x600008000080000;
}

MOVE_LINE sEffectExt::getEffectLightMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectLightEventMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectAdhesionMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectAdhesionEventMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectForceMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectForceEventMoveLine() const {
    return LINE_23;
}

uEffect* sEffectExt::newEffect() {
    return new (16u) uEffectExt;
}

uEffect2D* sEffectExt::newEffect2D() {
    return new (16u) uEffect2DExt;
}

__attribute__((weak)) cEfcHandle* sEffectExt::setEffect(rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setEffect(rEffectProvider* pEPV, s32 IndexNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setEffect")
    /* stub */
}

void sEffectExt::setTypeEffect(rEffectProvider* pEPV, u32 effectType, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    // Approximate from the ELF
    if (pEPV != nullptr) {
        u32 effectIndexSize = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEPV) + 136);
        if (effectIndexSize != 0) {
            int i0_10 = 0;
            unsigned long v1_4;
            unsigned long v1_7;
            int i1_9;
            unsigned long v2_4;
            unsigned long v2_7;
            for (;;) {
                if (i0_10 > -1) {
                    if (i0_10 < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEPV) + 136))) {
                        if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) != 0) {
                            u32 effectElementSize = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) + 16);
                            if (effectElementSize != 0) {
                                v1_4 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) + 8ul;
                                v1_7 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) + 16ul;
                                i1_9 = 0;
                                for (;;) {
                                    if (i1_9 <= -1) {
                                        v2_4 = v1_4;
                                        v2_7 = v1_7;
                                    } else {
                                        if (i1_9 >= static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_7) + 0))) {
                                            v2_4 = v1_4;
                                            v2_7 = v1_7;
                                        } else {
                                            if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_4) + 0)) + (static_cast<long>(i1_9) * 304)) == 0) {
                                                v2_4 = v1_4;
                                                v2_7 = v1_7;
                                            } else {
                                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_4) + 0)) + (static_cast<long>(i1_9) * 304)) + 88)) != effectType) {
                                                    v2_4 = v1_4;
                                                    v2_7 = v1_7;
                                                } else {
                                                    cEfcHandle* t0 = setEffect(pEPV, i0_10, i1_9, param, pOrigin);
                                                    if (pEffects == nullptr) {
                                                        v2_4 = v1_4;
                                                    } else {
                                                        if (t0 == nullptr) {
                                                            v2_4 = v1_4;
                                                        } else {
                                                            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 12);
                                                            if (t1 < t2) {
                                                                pEffects->mLength = t1 + 1u;
                                                                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(t1) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24))) + 0) = reinterpret_cast<unsigned long>(t0);
                                                            } else {
                                                                void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                                                                memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                                                                memcpy(t3, reinterpret_cast<const void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)), static_cast<size_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8)) * 8);
                                                                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)));
                                                                pEffects->mpArray = static_cast<MtObject* *>(t3);
                                                                pEffects->mBufsiz = t2 + 32u;
                                                                unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                                pEffects->mLength = t4 + 1u;
                                                                pEffects->mpArray[t4] = static_cast<MtObject*>(t0);
                                                            }
                                                            v2_4 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) + 8ul;
                                                        }
                                                    }
                                                    v2_7 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(i0_10) * 24)) + 16ul;
                                                }
                                            }
                                        }
                                    }
                                    if (effectElementSize != static_cast<unsigned int>(i1_9 + 1)) {
                                        v1_4 = v2_4;
                                        v1_7 = v2_7;
                                        i1_9 += 1;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEPV) + 136)) != static_cast<unsigned int>(i0_10 + 1)) {
                    i0_10 += 1;
                } else {
                    break;
                }
            }
        }
    }
}

void sEffectExt::setTypeEffect(rEffectProvider* pEPV, s32 indexNo, u32 effectType, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    // Approximate from the ELF
    if (pEPV != nullptr) {
        if (indexNo > -1) {
            if (indexNo < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEPV) + 136))) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) != 0) {
                    u32 effectElementSize = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16);
                    if (effectElementSize != 0) {
                        s32 v0_2 = indexNo;
                        unsigned long v0_3 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16ul;
                        unsigned long v0_8 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 8ul;
                        int i0_9 = 0;
                        unsigned int v1_2;
                        unsigned long v1_3;
                        unsigned long v1_8;
                        for (;;) {
                            if (i0_9 <= -1) {
                                v1_2 = v0_2;
                                v1_3 = v0_3;
                                v1_8 = v0_8;
                            } else {
                                if (i0_9 >= static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 0))) {
                                    v1_2 = v0_2;
                                    v1_3 = v0_3;
                                    v1_8 = v0_8;
                                } else {
                                    if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 0)) + (static_cast<long>(i0_9) * 304)) == 0) {
                                        v1_2 = v0_2;
                                        v1_3 = v0_3;
                                        v1_8 = v0_8;
                                    } else {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 0)) + (static_cast<long>(i0_9) * 304)) + 88)) != effectType) {
                                            v1_2 = v0_2;
                                            v1_3 = v0_3;
                                            v1_8 = v0_8;
                                        } else {
                                            cEfcHandle* t0 = setEffect(pEPV, v0_2, i0_9, param, pOrigin);
                                            if (pEffects == nullptr) {
                                                v1_2 = v0_2;
                                                v1_3 = v0_3;
                                            } else {
                                                if (t0 == nullptr) {
                                                    v1_2 = v0_2;
                                                    v1_3 = v0_3;
                                                } else {
                                                    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 12);
                                                    if (t1 < t2) {
                                                        pEffects->mLength = t1 + 1u;
                                                        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(t1) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24))) + 0) = reinterpret_cast<unsigned long>(t0);
                                                    } else {
                                                        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                                                        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                                                        memcpy(t3, reinterpret_cast<const void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)), static_cast<size_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8)) * 8);
                                                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)));
                                                        pEffects->mpArray = static_cast<MtObject* *>(t3);
                                                        pEffects->mBufsiz = t2 + 32u;
                                                        unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                        pEffects->mLength = t4 + 1u;
                                                        pEffects->mpArray[t4] = static_cast<MtObject*>(t0);
                                                    }
                                                    v1_2 = v0_2;
                                                    v1_3 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16ul;
                                                }
                                            }
                                            v1_8 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 8ul;
                                        }
                                    }
                                }
                            }
                            if (effectElementSize != static_cast<unsigned int>(i0_9 + 1)) {
                                v0_2 = v1_2;
                                v0_3 = v1_3;
                                v0_8 = v1_8;
                                i0_9 += 1;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) uEffectExt* sEffectExt::setEffectConst(rEffectList* pResource, uDDOModel* pParent, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    DDON_STUB("sEffectExt::setEffectConst")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setEffectConstParam(uEffectExt* pEffectUnit, uDDOModel* pParent, u32 rotType, s32 jointNo, const MtVector3& ofsPos, const MtVector3& ofsDir, u32 AxisType, u32 Order, bool isRotConst) {
    DDON_STUB("sEffectExt::setEffectConstParam")
    /* stub */
}

uEffectExt* sEffectExt::setEffectStayQuat(rEffectList* pResource, uDDOModel* pParent, const MtQuaternion& Quat, const MtVector3& Pos, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    // Approximate from the ELF
    uEffectExt* pEffectUnit = static_cast<uEffectExt*>(newEffect());
    if (pEffectUnit != nullptr) {
        pEffectUnit->setParam(pResource, group, material, Quat, Pos, 4u);
        pEffectUnit->setParentActor(pActor, true, true);
        sUnit::getInstance()->addBottom(MoveLine, static_cast<cUnit*>(pEffectUnit), static_cast<u64>(((custom & 0x10000u) == 0) ? ((static_cast<unsigned long>(sUnitExt::GPT_EFFECT) | static_cast<unsigned long>((custom & 1024u) * 0u)) | static_cast<unsigned long>((custom & 4096u) * 0u)) : (((static_cast<unsigned long>(sUnitExt::GPT_EFFECT) | static_cast<unsigned long>((custom & 1024u) * 0u)) | static_cast<unsigned long>((custom & 4096u) * 0u)) & 0xF9FFFFFFFFFFFFFFul)));
        MtVector3 frame72(pEffectUnit->getAngle());
        pEffectUnit->setAngle(frame72);
        return pEffectUnit;
    } else {
        return pEffectUnit;
    }
}

uEffectExt* sEffectExt::setEffectStayDir(rEffectList* pResource, uDDOModel* pParent, const MtVector3& Dir, const MtVector3& Pos, u32 AxisType, u32 Order, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    // Approximate from the ELF
    uEffectExt* pEffectUnit = static_cast<uEffectExt*>(newEffect());
    if (pEffectUnit != nullptr) {
        pEffectUnit->setParam(pResource, group, material, Dir, Pos, Order, AxisType);
        pEffectUnit->setParentActor(pActor, true, true);
        sUnit::getInstance()->addBottom(MoveLine, static_cast<cUnit*>(pEffectUnit), static_cast<u64>(((custom & 0x10000u) == 0) ? ((static_cast<unsigned long>(sUnitExt::GPT_EFFECT) | static_cast<unsigned long>((custom & 1024u) * 0u)) | static_cast<unsigned long>((custom & 4096u) * 0u)) : (((static_cast<unsigned long>(sUnitExt::GPT_EFFECT) | static_cast<unsigned long>((custom & 1024u) * 0u)) | static_cast<unsigned long>((custom & 4096u) * 0u)) & 0xF9FFFFFFFFFFFFFFul)));
        MtVector3 frame72(pEffectUnit->getAngle());
        pEffectUnit->setAngle(frame72);
        return pEffectUnit;
    } else {
        return pEffectUnit;
    }
}

__attribute__((weak)) void sEffectExt::setDeadEffect(uDDOModel* pDie, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setDeadEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setDamageEffect(const cDamageEffInfo* const dei) {
    DDON_STUB("sEffectExt::setDamageEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setArrowEffect(uDDOModel* pDmg, sEffectExt::EfcParam& paramOrg) {
    DDON_STUB("sEffectExt::setArrowEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::requestVisibleArrow(uDDOModel* pModel, bool isVisible) {
    DDON_STUB("sEffectExt::requestVisibleArrow")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setFootSmokeEffect(uDDOModel* pParent, u32 jointId, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setFootSmokeEffect")
    /* stub */
}

__attribute__((weak)) bool sEffectExt::setWaterRippleEffect(uDDOModel* pParent, const MtVector3& pos, f32 heightMin, f32 heightMax, bool runFlag) {
    DDON_STUB("sEffectExt::setWaterRippleEffect")
    return {};
}

__attribute__((weak)) void sEffectExt::setScrEffect(rEffectProvider* pResource, MtVector3& pos, s32 indexNo, MtTypedArray<cEfcHandle>* pEffects) {
    if (pResource != nullptr) {
        // workaround
        alignas(16) u8 t0[sizeof(EfcParam)];
        EfcParam* t1 = reinterpret_cast<EfcParam*>(t0);
        t1->mPosition = MtVector3::Zero;
        t1->mDirection = MtVector3::Zero;
        t1->mMaterialFlag = 0u;
        t1->mScale = MtVector3::One;
        t1->mJointNo = -1;
        t1->mMoveLine = LINE_21;
        t1->mpParent = nullptr;
        t1->mCorrectColor.rgba = 0u;
        t1->mLoopFrame = -1;
        t1->mAxisType = 6u;
        t1->mOrder = 4u;
        t1->mExclusionTraits = 0u;
        t1->mMotSync = 0u;
        t1->mMotSyncLeave = 0u;
        t1->mMotSyncFreeSpeed = 0u;
        t1->__Reserve__ = 0u;
        t1->mMotSyncStartFrame = 0.0f;
        t1->mMotSyncEndFrame = 0.0f;
        t1->mMotSyncMotionNo = 0xffffu;
        t1->mMotSyncBlendIndex = 0xffu;
        t1->mDispCtrlFlag = 0u;
        t1->mOptionFlag = EfcParam::EFC_OPTION_WORLD_ABSOLUTE_POS;
        t1->mPosition = pos;
        setTypeEffect(pResource, indexNo, 20u, *t1, nullptr, pEffects);
    }
}

__attribute__((weak)) void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, uDDOModel* pTargetWeapon, u32 elemType, bool isSub, MtTypedArray<cEfcHandle>* pEffects) {
    if (pUsePlayer != nullptr && pTargetWeapon != nullptr) {
        // workaround
        alignas(16) u8 t1[sizeof(EfcParam)];
        EfcParam& param = *reinterpret_cast<EfcParam*>(t1);
    
        param.mPosition = MtVector3::Zero;
        param.mDirection = MtVector3::Zero;
        param.mMaterialFlag = 0u;
        param.mScale = MtVector3::One;
        param.mOptionFlag = 0u;
        param.mMoveLine = LINE_21;
        param.mCorrectColor.rgba = 0u;
        param.mLoopFrame = -1;
        param.mAxisType = 6u;
        param.mOrder = 4u;
        param.mExclusionTraits = 0u;
        param.mMotSync = 0u;
        param.mMotSyncLeave = 0u;
        param.mMotSyncFreeSpeed = 0u;
        param.__Reserve__ = 0u;
        param.mMotSyncStartFrame = 0.0f;
        param.mMotSyncEndFrame = 0.0f;
        param.mMotSyncMotionNo = 0xffffu;
        param.mMotSyncBlendIndex = 0xffu;
        param.mDispCtrlFlag = 0u;
    
        param.mpParent = pTargetWeapon;
        param.mJointNo = -1;
        setEnchantEffect(pUsePlayer, param, elemType, isSub, pEffects);
    }
}

__attribute__((weak)) void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, u32 elemType, bool isSub, u32 jointNo, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setEnchantEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, sEffectExt::EfcParam& pEfcParam, u32 elemType, bool isSub, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setEnchantEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setWeaponAfterImageEffect(uDDOModel* pParent, uDDOModel* pWeapon, s32 jointNo, u32 elemType, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setWeaponAfterImageEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setTouchDownSmokeEffect(uDDOModel* pParent) {
    DDON_STUB("sEffectExt::setTouchDownSmokeEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setSequenceGeneralEffect(uDDOModel* pParent, u32 skillId, u32 efcType, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setSequenceGeneralEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setErosionPartsEffect(uDDOModel* pParent, u32 PartsNo, bool isBreak, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setErosionPartsEffect")
    /* stub */
}

void sEffectExt::setErosionPartsBreakEffect(uDDOModel* pParent, u32 PartsNo, MtTypedArray<cEfcHandle>* pEffects) {
    setErosionPartsEffect(pParent, PartsNo, true, pEffects);
}

void sEffectExt::setErosionPartsRegenerateEffect(uDDOModel* pParent, u32 PartsNo, MtTypedArray<cEfcHandle>* pEffects) {
    setErosionPartsEffect(pParent, PartsNo, false, pEffects);
}

__attribute__((weak)) s32 sEffectExt::getErosionScalesEpvIndex(rEffectProvider* pEpv) {
    DDON_STUB("sEffectExt::getErosionScalesEpvIndex")
    return {};
}

__attribute__((weak)) s32 sEffectExt::getErosionSuperCameraEpvIndex(rEffectProvider* pEpv) {
    DDON_STUB("sEffectExt::getErosionSuperCameraEpvIndex")
    return {};
}

cEfcHandle* sEffectExt::setCommonEffect(s32 IndexNo, s32 ElementNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, u32 comType) {
    if (mpCommonEPV[comType] != nullptr) {
        return setEffect(mpCommonEPV[comType], IndexNo, ElementNo, param, pOrigin);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) cEfcHandle* sEffectExt::setE2DEffect(rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setE2DEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setOcdEffect(uDDOModel* pParent, s32 jointNo, u32 OcdUID, bool isEnd, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setOcdEffect")
    /* stub */
}

void sEffectExt::setPartsbreakEffect(uDDOModel* pTarget, u32 PartsNo, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    if (PartsNo == 0) {
        return;
    }
    setInheritanceTypeEffect(pTarget, (PartsNo <= 9u) ? (PartsNo + 74u) : 75u, pEfcParam, pEffects);
}

void sEffectExt::setPartsrevivalEffect(uDDOModel* pTarget, u32 PartsNo, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    if (PartsNo == 0) {
        return;
    }
    setInheritanceTypeEffect(pTarget, (PartsNo <= 9u) ? (PartsNo + 83u) : 84u, pEfcParam, pEffects);
}

void sEffectExt::setAlwaysEffect(uDDOModel* pParent, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    setInheritanceTypeEffect(pParent, 16u, pEfcParam, pEffects);
}

__attribute__((weak)) void sEffectExt::setInheritanceTypeEffect(uDDOModel* pTarget, u32 EffectType, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setInheritanceTypeEffect")
    /* stub */
}

__attribute__((weak)) u32 sEffectExt::convertEpvMaterialGroupToElementType(u32 mateGrp) {
    DDON_STUB("sEffectExt::convertEpvMaterialGroupToElementType")
    return {};
}

__attribute__((weak)) void sEffectExt::getEffect(cEfcHandle* pHandle, MtTypedArray<uEffectExt>* pArray) {
    DDON_STUB("sEffectExt::getEffect")
    /* stub */
}

void sEffectExt::getEffect2D(cEfcHandle* pHandle, MtTypedArray<uEffect2DExt>* pArray) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        if (pHandle->UnitType == 1) {
            if (mpEffect2D != nullptr) {
                u64 v0_1 = pHandle->getUniqueID();
                uEffect2DExt* v0_0 = mpEffect2D;
                uEffect2DExt* v1_1;
                for (;;) {
                    if (v0_1 == v0_0->mUniqueID) {
                        if (v0_0 != nullptr) {
                            long unsigned int v1_0 = pHandle->GroupID[0];
                            v1_1 = v0_0;
                            for (;;) {
                                if (v1_0 != v1_1->mGroupID) {
                                    if (v1_1->mpGroupNext != nullptr) {
                                        v1_1 = v1_1->mpGroupNext;
                                    } else {
                                        break;
                                    }
                                } else {
                                    if (v1_1 != nullptr) {
                                        u32 t0 = pArray->mLength;
                                        u32 t1 = pArray->mBufsiz;
                                        if (t0 < t1) {
                                            pArray->mLength = t0 + 1u;
                                            pArray->mpArray[t0] = static_cast<MtObject*>(v1_1);
                                        } else {
                                            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                                            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                                            memcpy(t2, static_cast<const void*>(pArray->mpArray), static_cast<size_t>(pArray->mLength) * 8);
                                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pArray->mpArray));
                                            pArray->mpArray = static_cast<MtObject* *>(t2);
                                            pArray->mBufsiz = t1 + 32u;
                                            u32 t3 = pArray->mLength;
                                            pArray->mLength = t3 + 1u;
                                            pArray->mpArray[t3] = static_cast<MtObject*>(v1_1);
                                        }
                                    }
                                    return;
                                }
                            }
                        }
                    }
                    if (v0_0->mpNext != nullptr) {
                        v0_0 = v0_0->mpNext;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sEffectExt::getCameraEffect(cEfcHandle* pHandle, MtTypedArray<uEfCam>* pArray) {
    DDON_STUB("sEffectExt::getCameraEffect")
    /* stub */
}

void sEffectExt::endEffect(cEfcHandle* pHandle, u32 endType) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        const MtDTI& t0 = pHandle->getDTI();
        MT_CTSTR v0_1 = cEfcHandle::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (pHandle->getUnitType() != 3) {
                    if (pHandle->getUnitType() == 1) {
                        removeEffect2D(pHandle, 0u, endType);
                        pHandle->mpOwner = nullptr;
                    } else {
                        if (pHandle->getUnitType() == 0) {
                            removeEffect(pHandle, endType);
                            pHandle->mpOwner = nullptr;
                        }
                    }
                } else {
                    removeCameraEffect(pHandle, endType);
                    pHandle->mpOwner = nullptr;
                }
                return;
            }
        }
    }
}

void sEffectExt::endEffect(MtTypedArray<cEfcHandle>* pEffects, u32 endType) {
    // Approximate from the ELF
    u32 v2_0;
    if (pEffects->mLength == 0) {
        v2_0 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = pEffects->mpArray[i0_3];
            if (t0 != nullptr) {
                if (t0->isKindOf(cEfcHandle::DTI)) {
                    if (static_cast<cEfcHandle*>(t0)->getUnitType() != 3) {
                        if (static_cast<cEfcHandle*>(t0)->getUnitType() == 1) {
                            removeEffect2D(static_cast<cEfcHandle*>(t0), 0u, endType);
                            static_cast<cEfcHandle*>(t0)->mpOwner = nullptr;
                        } else {
                            if (static_cast<cEfcHandle*>(t0)->getUnitType() == 0) {
                                removeEffect(static_cast<cEfcHandle*>(t0), endType);
                                static_cast<cEfcHandle*>(t0)->mpOwner = nullptr;
                            }
                        }
                    } else {
                        removeCameraEffect(static_cast<cEfcHandle*>(t0), endType);
                        static_cast<cEfcHandle*>(t0)->mpOwner = nullptr;
                    }
                }
            }
            if ((i0_3 + 1u) < pEffects->mLength) {
                i0_3 += 1u;
            } else {
                v2_0 = pEffects->mLength;
                break;
            }
        }
    }
    if (pEffects->mAutoDelete) {
        u32 v6_0;
        if (v2_0 != 0) {
            u32 v3_0 = v2_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (pEffects->mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete pEffects->mpArray[i3_3];
                    v4_0 = pEffects->mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            v6_0 = v4_0;
        } else {
            v6_0 = 0;
        }
        memset(static_cast<void*>(pEffects->mpArray), 0, static_cast<size_t>(v6_0) * 8);
    }
    pEffects->mLength = 0;
}

__attribute__((weak)) bool sEffectExt::isInvalidHandle(cEfcHandle* pHandle) {
    DDON_STUB("sEffectExt::isInvalidHandle")
    return {};
}

void sEffectExt::setHandleOwner(cEfcHandle* pHandle, cUnit* pOwner) {
    if (pHandle == nullptr) {
        return;
    }
    pHandle->mpOwner = pOwner;
}

__attribute__((weak)) void sEffectExt::createCommonResource() {
    DDON_STUB("sEffectExt::createCommonResource")
    /* stub */
}

__attribute__((weak)) void sEffectExt::releaseCommonResource() {
    DDON_STUB("sEffectExt::releaseCommonResource")
    /* stub */
}

__attribute__((weak)) s32 sEffectExt::addEfcZone(rZone* pZone, u32 type, const MtVector3& pos) {
    DDON_STUB("sEffectExt::addEfcZone")
    return {};
}

__attribute__((weak)) void sEffectExt::releaseEfcZone(u32 handle, u32 type) {
    DDON_STUB("sEffectExt::releaseEfcZone")
    /* stub */
}

void sEffectExt::releaseEfcZoneAll() {
    // Approximate from the ELF
    mZoneStack[0].releaseZoneAll();
    mZoneStack[1].releaseZoneAll();
    mZoneStack[2].releaseZoneAll();
    if (mZoneEffectUnitLayoutArray.mAutoDelete) {
        u32 v3_0;
        if (mZoneEffectUnitLayoutArray.mLength != 0) {
            u32 v0_0 = mZoneEffectUnitLayoutArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mZoneEffectUnitLayoutArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mZoneEffectUnitLayoutArray.mpArray[i0_3];
                    v1_0 = mZoneEffectUnitLayoutArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mZoneEffectUnitLayoutArray.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mZoneEffectUnitLayoutArray.mLength = 0;
}

cZoneMultiStack* sEffectExt::getEfcZoneStack(u32 type) {
    if (type <= 2u) {
        return &mZoneStack[type];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sEffectExt::addZoneEffectProvider(rEffectProvider* pEpv, u32 handle) {
    DDON_STUB("sEffectExt::addZoneEffectProvider")
    /* stub */
}

__attribute__((weak)) void sEffectExt::eraseZoneEffectProvider(u32 handle) {
    DDON_STUB("sEffectExt::eraseZoneEffectProvider")
    /* stub */
}

__attribute__((weak)) void sEffectExt::updateZoneEffectUnit() {
    DDON_STUB("sEffectExt::updateZoneEffectUnit")
    /* stub */
}

bool sEffectExt::getZoneCheckPos(MtVector3& ckPos) {
    if (mUseZoneCheckPos) {
        ckPos.x = mZoneCheckPos.x;
        ckPos.y = mZoneCheckPos.y;
        ckPos.z = mZoneCheckPos.z;
        ckPos.pad_ = 0.0f;
        return true;
    } else {
        if (sPlayerManager::getInstance() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                ckPos.x = sPlayerManager::getInstance()->getMyPlayer()->mPos.x;
                ckPos.y = sPlayerManager::getInstance()->getMyPlayer()->mPos.y;
                ckPos.z = sPlayerManager::getInstance()->getMyPlayer()->mPos.z;
                ckPos.pad_ = 0.0f;
                return true;
            }
        }
        return false;
    }
}

bool sEffectExt::updateColorUpdateCount() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mColorUpdateCount <= 7u) {
        mColorUpdateCount = mColorUpdateCount + 1u;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return true;
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return false;
    }
}

__attribute__((weak)) u32 sEffectExt::getEffectAttributeBit(sCollision::TriangleInfo* pTriangle) {
    DDON_STUB("sEffectExt::getEffectAttributeBit")
    return {};
}

__attribute__((weak)) u32 sEffectExt::getCancelEfcAtrBit(u32 MaterialFlag, uDDOModel* pParent, rEffectProvider::EffectParam* pEfcParam, sCollision::TriangleInfo* pTriangle, bool isLandCheck) {
    DDON_STUB("sEffectExt::getCancelEfcAtrBit")
    return {};
}

__attribute__((weak)) u32 sEffectExt::getEnchantAttributeBit(uDDOModel* pParent) {
    DDON_STUB("sEffectExt::getEnchantAttributeBit")
    return {};
}

const cOutlineParam* sEffectExt::getOutlineParam(sEffectExt::OUTLINE no) {
    if (mprOutlineParamList != nullptr) {
        return mprOutlineParamList->getParam(no);
    } else {
        return nullptr;
    }
}

void sEffectExt::epvSetTimer(cEfcHandle* pHandle, u32 timer) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mStatus = t0->mStatus | 64u;
            t0->mTimer = timer;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mStatus = t1->mStatus | 64u;
            t1->mTimer = timer;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mStatus = t2->mStatus | 64u;
            t2->mTimer = timer;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mStatus = t3->mStatus | 64u;
            t3->mTimer = timer;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mStatus = t4->mStatus | 64u;
            t4->mTimer = timer;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mStatus = t5->mStatus | 64u;
            t5->mTimer = timer;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mStatus = t6->mStatus | 64u;
            t6->mTimer = timer;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mStatus = t7->mStatus | 64u;
            t7->mTimer = timer;
        }
    }
}

void sEffectExt::epvSetTransparency(cEfcHandle* pHandle, f32 rate) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mCorrectColorParam.mTransparency = static_cast<unsigned int>(static_cast<long>(256.0f * rate));
        }
        long v0_9 = static_cast<long>(256.0f * rate);
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
    }
}

void sEffectExt::epvSetPos(cEfcHandle* pHandle, const MtVector3& pos) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mPos.x = pos.x;
            t0->mPos.y = pos.y;
            t0->mPos.z = pos.z;
            t0->mPos.pad_ = 0.0f;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mPos.x = pos.x;
            t1->mPos.y = pos.y;
            t1->mPos.z = pos.z;
            t1->mPos.pad_ = 0.0f;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mPos.x = pos.x;
            t2->mPos.y = pos.y;
            t2->mPos.z = pos.z;
            t2->mPos.pad_ = 0.0f;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mPos.x = pos.x;
            t3->mPos.y = pos.y;
            t3->mPos.z = pos.z;
            t3->mPos.pad_ = 0.0f;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mPos.x = pos.x;
            t4->mPos.y = pos.y;
            t4->mPos.z = pos.z;
            t4->mPos.pad_ = 0.0f;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mPos.x = pos.x;
            t5->mPos.y = pos.y;
            t5->mPos.z = pos.z;
            t5->mPos.pad_ = 0.0f;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mPos.x = pos.x;
            t6->mPos.y = pos.y;
            t6->mPos.z = pos.z;
            t6->mPos.pad_ = 0.0f;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mPos.x = pos.x;
            t7->mPos.y = pos.y;
            t7->mPos.z = pos.z;
            t7->mPos.pad_ = 0.0f;
        }
    }
}

void sEffectExt::epvSetScale(cEfcHandle* pHandle, const MtVector3& scale) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mScale.x = scale.x;
            t0->mScale.y = scale.y;
            t0->mScale.z = scale.z;
            t0->mScale.pad_ = 0.0f;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mScale.x = scale.x;
            t1->mScale.y = scale.y;
            t1->mScale.z = scale.z;
            t1->mScale.pad_ = 0.0f;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mScale.x = scale.x;
            t2->mScale.y = scale.y;
            t2->mScale.z = scale.z;
            t2->mScale.pad_ = 0.0f;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mScale.x = scale.x;
            t3->mScale.y = scale.y;
            t3->mScale.z = scale.z;
            t3->mScale.pad_ = 0.0f;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mScale.x = scale.x;
            t4->mScale.y = scale.y;
            t4->mScale.z = scale.z;
            t4->mScale.pad_ = 0.0f;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mScale.x = scale.x;
            t5->mScale.y = scale.y;
            t5->mScale.z = scale.z;
            t5->mScale.pad_ = 0.0f;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mScale.x = scale.x;
            t6->mScale.y = scale.y;
            t6->mScale.z = scale.z;
            t6->mScale.pad_ = 0.0f;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mScale.x = scale.x;
            t7->mScale.y = scale.y;
            t7->mScale.z = scale.z;
            t7->mScale.pad_ = 0.0f;
        }
    }
}

__attribute__((weak)) void sEffectExt::epvSetTransparencyAll(cEfcHandle* pHandle, f32 rate) {
    DDON_STUB("sEffectExt::epvSetTransparencyAll")
    /* stub */
}

rEffectProvider* sEffectExt::getEpvResourceFromWeaponCategory(u32 wepCategory) {
    cWepCateResTbl* pRes = sGame::getInstance()->getWepCateResData(wepCategory);
    if (pRes != nullptr) {
        u64 resId = pRes->getEffcResId();
        if (resId != 0) {
            return static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes(resId, 1u, false));
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) uEffectExt* sEffectExt::getEffect(cEfcHandle* pHandle, u32 no) {
    DDON_STUB("sEffectExt::getEffect")
    return nullptr;
}

__attribute__((weak)) uEffect2DExt* sEffectExt::getEffect2D(cEfcHandle* pHandle, u32 no) {
    DDON_STUB("sEffectExt::getEffect2D")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* sEffectExt::addEffectUnit(const MtTypedArray<uEffectExt>& Array) {
    DDON_STUB("sEffectExt::addEffectUnit")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* sEffectExt::addEffect2DUnit(const MtTypedArray<uEffect2DExt>& Array) {
    DDON_STUB("sEffectExt::addEffect2DUnit")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* sEffectExt::addCameraEffectUnit(const MtTypedArray<uEffectExt>& Array) {
    DDON_STUB("sEffectExt::addCameraEffectUnit")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::removeEffect(cEfcHandle* pHandle, u32 no, u32 endType) {
    DDON_STUB("sEffectExt::removeEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::removeEffect2D(cEfcHandle* pHandle, u32 no, u32 endType) {
    DDON_STUB("sEffectExt::removeEffect2D")
    /* stub */
}

__attribute__((weak)) void sEffectExt::removeCameraEffect(cEfcHandle* pHandle, u32 no, u32 endType) {
    DDON_STUB("sEffectExt::removeCameraEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::removeEffect(cEfcHandle* pHandle, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    removeEffect(pHandle, 0u, endType);
    removeEffect(pHandle, 1u, endType);
    removeEffect(pHandle, 2u, endType);
    removeEffect(pHandle, 3u, endType);
    removeEffect(pHandle, 4u, endType);
    removeEffect(pHandle, 5u, endType);
    removeEffect(pHandle, 6u, endType);
    removeEffect(pHandle, 7u, endType);
}

__attribute__((weak)) void sEffectExt::removeCameraEffect(cEfcHandle* pHandle, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    removeCameraEffect(pHandle, 0u, endType);
    removeCameraEffect(pHandle, 1u, endType);
    removeCameraEffect(pHandle, 2u, endType);
    removeCameraEffect(pHandle, 3u, endType);
    removeCameraEffect(pHandle, 4u, endType);
    removeCameraEffect(pHandle, 5u, endType);
    removeCameraEffect(pHandle, 6u, endType);
    removeCameraEffect(pHandle, 7u, endType);
}

__attribute__((weak)) void sEffectExt::updateEfCamUnitList() {
    DDON_STUB("sEffectExt::updateEfCamUnitList")
    /* stub */
}

__attribute__((weak)) void sEffectExt::updateParentPtr() {
    DDON_STUB("sEffectExt::updateParentPtr")
    /* stub */
}

void sEffectExt::addInvalidHandle(cEfcHandle* pHandle) {
    // Approximate from the ELF
    cEfcHandle* v0_0;
    if (pHandle != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        if (mpInvalidHandle == nullptr) {
            mpInvalidHandle = pHandle;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        } else {
            v0_0 = mpInvalidHandle;
        }
    } else {
        return;
    }
    for (;;) {
        if (v0_0->mpNext != nullptr) {
            v0_0 = v0_0->mpNext;
        } else {
            break;
        }
    }
    v0_0->mpNext = pHandle;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sEffectExt::updateInvalidHandle() {
    // Approximate from the ELF
    cEfcHandle* v0_8;
    if (sMain::getInstance()->mSkip == 0) {
        if (!sMain::getInstance()->mPause) {
            if (mpInvalidHandle != nullptr) {
                v0_8 = mpInvalidHandle;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if (mpInvalidHandle != nullptr) {
            v0_8 = mpInvalidHandle;
        } else {
            return;
        }
    }
    cEfcHandle* v1_1;
    cEfcHandle* v1_0;
    for (;;) {
        cEfcHandle* v1_7 = v0_8->mpNext;
        cUnit* t0 = v0_8->getOwner();
        if (t0 != nullptr) {
            if ((t0->mBeFlag - 1u) <= 1u) {
                if (sUnit::getInstance() != nullptr) {
                    if ((sUnit::getInstance()->mMoveLine[t0->mMoveLine].mPause & 1u) == 0) {
                        if (sUnit::getInstance()->isGroupMove(t0)) {
                            if (((t0->mBeFlag & 7u) != 2) || ((t0->mUnitAttr & 1u) != 1)) {
                                goto region_76a720;
                            } else {
                                v1_0 = nullptr;
                                v1_1 = mpInvalidHandle;
                            }
                        } else {
                            goto region_76a720;
                        }
                    } else {
                        goto region_76a720;
                    }
                } else {
                    if (((t0->mBeFlag & 7u) != 2) || ((t0->mUnitAttr & 1u) != 1)) {
                        goto region_76a720;
                    } else {
                        v1_0 = nullptr;
                        v1_1 = mpInvalidHandle;
                    }
                }
            } else {
                v1_0 = nullptr;
                v1_1 = mpInvalidHandle;
            }
        } else {
            v1_0 = nullptr;
            v1_1 = mpInvalidHandle;
        }
        for (;;) {
            if (v1_1 == nullptr) {
                break;
            } else {
                if (v0_8 == v1_1) {
                    cEfcHandle* t1 = v0_8->mpNext;
                    if (v1_0 != nullptr) {
                        v1_0->mpNext = t1;
                    } else {
                        mpInvalidHandle = t1;
                    }
                    v0_8->mpNext = nullptr;
                    delete v0_8;
                    break;
                } else {
                    v1_0 = v1_1;
                    v1_1 = v1_1->mpNext;
                }
            }
        }
        region_76a720:;
        if (v1_7 != nullptr) {
            v0_8 = v1_7;
        } else {
            break;
        }
    }
}

rVfxLightInfluence* sEffectExt::getCommonELI() {
    return mpCommonELI;
}

__attribute__((weak)) u32 sEffectExt::getGroundInfo(sCollision::TriangleInfo* pInfo, const MtVector3& pos, f32 len, bool enableOM) {
    DDON_STUB("sEffectExt::getGroundInfo")
    return {};
}

__attribute__((weak)) MtQuaternion sEffectExt::calcQuat(const MtVector3& Angle, const MtQuaternion& Quat, u32 Order) {
    DDON_STUB("sEffectExt::calcQuat")
    __builtin_unreachable();
}

__attribute__((weak)) cEfcHandle* sEffectExt::setEflEffectEPV(rEffectProvider::EffectElement* pEfcElement, const MtVector3& camPos, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setEflEffectEPV")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* sEffectExt::setE2dEffectEPV(rEffectProvider::EffectElement* pEfcElement, const MtVector3& camPos, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setE2dEffectEPV")
    return nullptr;
}

__attribute__((weak)) sEffectExt::cEfcCameraQuakeData sEffectExt::getCameraQuakeParam(u32 type) {
    DDON_STUB("sEffectExt::getCameraQuakeParam")
    __builtin_unreachable();
}

__attribute__((weak)) void sEffectExt::processReduceFunc() {
    DDON_STUB("sEffectExt::processReduceFunc")
    /* stub */
}

__attribute__((weak)) uEffectExt* sEffectExt::getAbstractEffect(uEffectExt* AbstractUnit, MOVE_LINE ml, bool farFlag) {
    DDON_STUB("sEffectExt::getAbstractEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::processReduceStop() {
    DDON_STUB("sEffectExt::processReduceStop")
    /* stub */
}

__attribute__((weak)) MtVector3 sEffectExt::getOfsDir_setEffect(const sEffectExt::EfcParam& ProgEfcParam, const rEffectProvider::EffectParam* ResEfcParam, u32 SetType, u32 AxisType) {
    DDON_STUB("sEffectExt::getOfsDir_setEffect")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 sEffectExt::getScale_setEffect(u32 SetType, u32 RelationType, const sEffectExt::EfcParam& ProgEfcParam, const rEffectProvider::EffectParam* ResEfcParam, const uDDOModel* pParent) {
    DDON_STUB("sEffectExt::getScale_setEffect")
    __builtin_unreachable();
}

__attribute__((weak)) u32 sEffectExt::getEffectDependerKind_setEffect_Sub(uDDOModel* pCheckModel) {
    DDON_STUB("sEffectExt::getEffectDependerKind_setEffect_Sub")
    return {};
}

__attribute__((weak)) MtQuaternion sEffectExt::getSetEffectQuat_setEffect(u32 SetType, uDDOModel* pParent, u32 RotType, u32 JointNo) {
    DDON_STUB("sEffectExt::getSetEffectQuat_setEffect")
    __builtin_unreachable();
}

__attribute__((weak)) void sEffectExt::getGroundInfoPos_setEffect(MtVector3* Pos, u32 SetType, MtVector3& OfsPos, u32 OptionFlag, MtQuaternion& Quat) {
    DDON_STUB("sEffectExt::getGroundInfoPos_setEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::getGroundHitInfoTilt_setEffect(MtQuaternion* Quat, MtVector3* Dir, u32 SetType, bool LandDirEnable, u32 HitFlag, u32 AxisType, sCollision::TriangleInfo* Triangle) {
    DDON_STUB("sEffectExt::getGroundHitInfoTilt_setEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::getDrawRotate_setEffect(MtQuaternion* Quat, MtVector3* Dir, u32 SetType, u32 AxisType, u32 Order, MtVector3& OfsDir) {
    DDON_STUB("sEffectExt::getDrawRotate_setEffect")
    /* stub */
}

__attribute__((weak)) uEffectExt* sEffectExt::setEffectSubstance_setEffect(u32 SetType, uDDOModel* pParent, rEffectList* pResource, uDDOModel* pOrigin, MtQuaternion& Quat, MtVector3& Dir, MtVector3& Pos, u32 AxisType, u32 Order, u32 GroupFlag, u32 MaterialFlag, u32 CustomFlag, MOVE_LINE MoveLine) {
    DDON_STUB("sEffectExt::setEffectSubstance_setEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setEffectParamAfter_setEffect(u32 SetType, uEffectExt* pUnit, rEffectProvider::EffectParam* ResEfcParam, MtVector3& EfcScale, u32 LoopFrame, u32 CustomFlag, u32 relationFlag, bool IsQuakeCancel, u32 OptionFlag, u32 EffectDependerKind, const sEffectExt::EfcParam& pEfcParam) {
    DDON_STUB("sEffectExt::setEffectParamAfter_setEffect")
    /* stub */
}

__attribute__((weak)) MtVector3 sEffectExt::calcGroundHitTiltLimit(MtVector3& Normal) {
    DDON_STUB("sEffectExt::calcGroundHitTiltLimit")
    __builtin_unreachable();
}

__attribute__((weak)) void sEffectExt::setSubPositionTgtGene(uEffectExt* pTargetUnit, MtVector3& setPos, u32 TargetGeneIdx) {
    DDON_STUB("sEffectExt::setSubPositionTgtGene")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setSubPositionAllGene(cEfcHandle* pTargetHandle, MtVector3& setPos) {
    DDON_STUB("sEffectExt::setSubPositionAllGene")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setOthersTransparencyPercentage(sEffectExt::OPTION_OTHERS_EFC_TYPE type) {
    DDON_STUB("sEffectExt::setOthersTransparencyPercentage")
    /* stub */
}

__attribute__((weak)) void sEffectExt::addOnceRequestEffectTypeSuperErosionCamData(MtTypedArray<cEfcHandle>* pEffects, uEnemy* pEnemy) {
    DDON_STUB("sEffectExt::addOnceRequestEffectTypeSuperErosionCamData")
    /* stub */
}

__attribute__((weak)) void sEffectExt::relOnceRequestEffectTypeSuperErosionCamData(MtTypedArray<cEfcHandle>* pEffects, uEnemy* pEnemy) {
    DDON_STUB("sEffectExt::relOnceRequestEffectTypeSuperErosionCamData")
    /* stub */
}

bool sEffectExt::isDrawOnceRequestEffectTypeSuperErosionCamData(uEffectExt* pEffect) {
    if (pEffect != nullptr) {
        return mCRETSEC.isDraw(pEffect);
    } else {
        return false;
    }
}

inline sEffectExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::MyDTI sEffectExt::DTI("sEffectExt", &::sEffect::DTI, 2672ul, 0u, 0u);

MtObject* sEffectExt::MyDTI::newInstance() const {
    return new (16u) sEffectExt;
}

__attribute__((weak)) void sEffectExt::cStatusAilmentsTexture::createMap(const char* numPath) {
    DDON_STUB("sEffectExt::cStatusAilmentsTexture::createMap")
    /* stub */
}

__attribute__((weak)) void sEffectExt::cStatusAilmentsTexture::createSpecularMap(char* defPath) {
    alignas(32) char path[256] = {};
    static const char t1[] = {0x5f, 0x4d, 0x4d, 0};
    strcat(path, defPath);
    memcpy(path + strlen(path), t1, sizeof(t1));
    if (strstr(path, "_03_") != nullptr) {
        rTexture* pTex = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(
            rTexture::DTI, path, sArchiveManager::ARC_LOAD_MODE_ONCE, false));
        if (pTex != nullptr) {
            setSpecularMap(pTex);
            pTex->release();
        }
    }
}

const MtDTI& sEffectExt::cZoneEpvStack::getDTI() const {
    return sEffectExt::cZoneEpvStack::DTI;
}

sEffectExt::cZoneEpvStack::~cZoneEpvStack() {
    DDON_STUB("sEffectExt::cZoneEpvStack::~cZoneEpvStack")
    /* stub */
}

inline sEffectExt::cZoneEpvStack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEpvStack::MyDTI sEffectExt::cZoneEpvStack::DTI("sEffectExt::cZoneEpvStack", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sEffectExt::cZoneEpvStack::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sEffectExt::cZoneEpvStack;
}

const MtDTI& sEffectExt::cZoneEffectUnitLayout::getDTI() const {
    return sEffectExt::cZoneEffectUnitLayout::DTI;
}

inline sEffectExt::cZoneEffectUnitLayout::cZoneEffectUnitLayout() {
    memset(static_cast<void*>(&mZoneLayoutNum), 0, 2052ul);
    mHandle = cZoneLayout::INVALID_HANDLE;
}

sEffectExt::cZoneEffectUnitLayout::~cZoneEffectUnitLayout() {
    // Approximate from the ELF
    for (unsigned int i0_3 = 0; i0_3 != 256; i0_3 = i0_3 + 1u) {
        if (mpZoneEffectUnit.elems[i0_3] != nullptr) {
            delete mpZoneEffectUnit.elems[i0_3];
            mpZoneEffectUnit.elems[i0_3] = nullptr;
        }
    }
    mZoneLayoutNum = 0;
    mHandle = cZoneLayout::INVALID_HANDLE;
}

__attribute__((weak)) void sEffectExt::cZoneEffectUnitLayout::initZoneEffectUnitLayout(u32 handle) {
    DDON_STUB("sEffectExt::cZoneEffectUnitLayout::initZoneEffectUnitLayout")
    /* stub */
}

__attribute__((weak)) void sEffectExt::cZoneEffectUnitLayout::updateZoneEffectUnitLayout() {
    DDON_STUB("sEffectExt::cZoneEffectUnitLayout::updateZoneEffectUnitLayout")
    /* stub */
}

inline sEffectExt::cZoneEffectUnitLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEffectUnitLayout::MyDTI sEffectExt::cZoneEffectUnitLayout::DTI("sEffectExt::cZoneEffectUnitLayout", &::MtObject::DTI, 2064ul, 0u, 0u);

MtObject* sEffectExt::cZoneEffectUnitLayout::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cZoneEffectUnitLayout;
}

const MtDTI& sEffectExt::cZoneEffectUnit::getDTI() const {
    return sEffectExt::cZoneEffectUnit::DTI;
}

__attribute__((noinline)) sEffectExt::cZoneEffectUnit::~cZoneEffectUnit() {
    DDON_STUB("sEffectExt::cZoneEffectUnit::~cZoneEffectUnit")
    /* stub */
}

inline sEffectExt::cZoneEffectUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEffectUnit::MyDTI sEffectExt::cZoneEffectUnit::DTI("sEffectExt::cZoneEffectUnit", &::MtObject::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* sEffectExt::cZoneEffectUnit::MyDTI::newInstance() const {
    DDON_STUB("sEffectExt::cZoneEffectUnit::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sEffectExt::cEfcCameraQuakeData::getDTI() const {
    return sEffectExt::cEfcCameraQuakeData::DTI;
}

inline sEffectExt::cEfcCameraQuakeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeData::MyDTI sEffectExt::cEfcCameraQuakeData::DTI("sEffectExt::cEfcCameraQuakeData", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* sEffectExt::cEfcCameraQuakeData::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sEffectExt::cEfcCameraQuakeData;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataLarge::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataLarge::DTI;
}

inline sEffectExt::cEfcCameraQuakeDataLarge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataLarge::MyDTI sEffectExt::cEfcCameraQuakeDataLarge::DTI("sEffectExt::cEfcCameraQuakeDataLarge", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

MtObject* sEffectExt::cEfcCameraQuakeDataLarge::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sEffectExt::cEfcCameraQuakeDataLarge;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataMiddle::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataMiddle::DTI;
}

inline sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI sEffectExt::cEfcCameraQuakeDataMiddle::DTI("sEffectExt::cEfcCameraQuakeDataMiddle", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

MtObject* sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sEffectExt::cEfcCameraQuakeDataMiddle;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataSmall::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataSmall::DTI;
}

inline sEffectExt::cEfcCameraQuakeDataSmall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataSmall::MyDTI sEffectExt::cEfcCameraQuakeDataSmall::DTI("sEffectExt::cEfcCameraQuakeDataSmall", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

MtObject* sEffectExt::cEfcCameraQuakeDataSmall::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sEffectExt::cEfcCameraQuakeDataSmall;
}

__attribute__((weak)) void sEffectExt::EfcParam::setLocalPos(uDDOModel* pParent, s32 jointNo, const MtVector3& pos) {
    DDON_STUB("sEffectExt::EfcParam::setLocalPos")
    /* stub */
}

template MtTypedArray<sEffectExt::cZoneEffectUnitLayout>::~MtTypedArray();

template MtTypedArray<sEffectExt::cZoneEpvStack>::~MtTypedArray();

template MtTypedArray<uEfCam>::~MtTypedArray();

template cVfxLightInfluence* rTbl2<cVfxLightInfluence>::getData(unsigned int);

template bool rTbl2<cVfxLightInfluence>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cVfxLightInfluence>::loadCore(MtDataReader&);

template const cVfxLightInfluence* rTbl2<cVfxLightInfluence>::getData(unsigned int) const;

template unsigned int rTbl2<cVfxLightInfluence>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cVfxLightInfluence>::~rTbl2();

