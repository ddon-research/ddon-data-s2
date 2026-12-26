// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "cEvaluation.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharParamEnemy.h"
#include "rEvaluationTable.h"
#include "../../XFramework/sMain.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEvaluationName::cCalcEvaluation::getDTI() const {
    return cEvaluationName::cCalcEvaluation::DTI;
}

void cEvaluationName::cCalcEvaluation::calcDistEvaluation(cEvaluationName::cEvaluation* pEva, const MtVector3& pos, MtArray* pList, bool evaCorpse) {
    // Approximate from the ELF
    if (pEva != nullptr) {
        if (pList->mLength != 0) {
            unsigned int i0_8 = 0;
            unsigned int i1_1;
            uDDOModel* * v1_2;
            for (;;) {
                MtObject* v1_3 = pList->mpArray[i0_8];
                if (v1_3 != nullptr) {
                    if (static_cast<uDDOModel*>(v1_3)->getHpRoot() != 0) {
                        i1_1 = 0;
                        v1_2 = &pEva->mEvaList[0].mpObject;
                        for (;;) {
                            if (v1_3 != (*v1_2)) {
                                if ((i1_1 + 1u) <= 15u) {
                                    i1_1 = i1_1 + 1u;
                                    v1_2 += 101;
                                } else {
                                    uDDOModel* pObjModel = static_cast<uDDOModel*>(v1_3);
                                    if (!::cContextInterface::isSessionLost(pObjModel->mContextInterface.mpContextInstance)) {
                                        if (::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z))) > 1000.0f) {
                                            pEva->addEvaluation(pObjModel, 4u, 0.0f, 0.0f, true, true, 0.0f, false);
                                        } else {
                                            if (::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z))) > 500.0f) {
                                                pEva->addEvaluation(pObjModel, 4u, 10.0f + ::__builtin_fabsf(90.0f * (-1.0f + ((-500.0f + ::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z)))) / 1000.0f))), 0.0f, true, true, 0.0f, false);
                                            } else {
                                                pEva->addEvaluation(pObjModel, 4u, 100.0f, 0.0f, true, true, 0.0f, false);
                                            }
                                        }
                                    }
                                    break;
                                }
                            } else {
                                if (!pEva->mEvaList[i1_1].mIsSessionLost) {
                                    uDDOModel* pObjModel = static_cast<uDDOModel*>(v1_3);
                                    if (::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z))) > 1000.0f) {
                                        pEva->addEvaluation(pObjModel, 4u, 0.0f, 0.0f, true, true, 0.0f, false);
                                    } else {
                                        if (::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z))) > 500.0f) {
                                            pEva->addEvaluation(pObjModel, 4u, 10.0f + ::__builtin_fabsf(90.0f * (-1.0f + ((-500.0f + ::__builtin_sqrtf((((static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x) * (static_cast<uCoord*>(v1_3)->getWorldPos().x - pos.x)) + ((static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y) * (static_cast<uCoord*>(v1_3)->getWorldPos().y - pos.y))) + ((static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z) * (static_cast<uCoord*>(v1_3)->getWorldPos().z - pos.z)))) / 1000.0f))), 0.0f, true, true, 0.0f, false);
                                        } else {
                                            pEva->addEvaluation(pObjModel, 4u, 100.0f, 0.0f, true, true, 0.0f, false);
                                        }
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
                if ((i0_8 + 1u) < pList->mLength) {
                    i0_8 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

MtObject* cEvaluationName::cCalcEvaluation::MyDTI::newInstance() const {
    return new (16u) ::cEvaluationName::cCalcEvaluation;
}

const MtDTI& cEvaluationName::cEvaluation::getDTI() const {
    return cEvaluationName::cEvaluation::DTI;
}

cEvaluationName::cEvaluation::cEvaluation() {
    mpMyObj = nullptr;
    mpEvaTopObj = nullptr;
    mpEvaluationTableRes = nullptr;
    mTopEvaPoint = 0.0f;
    mCatDamageRate = 0.0f;
}

cEvaluationName::cEvaluation::~cEvaluation() {
    if (mpEvaluationTableRes != nullptr) {
        mpEvaluationTableRes->release();
        mpEvaluationTableRes = nullptr;
    }
}

void cEvaluationName::cEvaluation::createProperty(MtPropertyList& s) {
}

MtUI* cEvaluationName::cEvaluation::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

__attribute__((weak)) uDDOModel* cEvaluationName::cEvaluation::getEvaHigh(u32 excludeFlag) {
    DDON_STUB("cEvaluationName::cEvaluation::getEvaHigh")
    return nullptr;
}

f32 cEvaluationName::cEvaluation::getUnitEvaPoint(uDDOModel* pMod, u32 categoryNo) {
    if (pMod == nullptr) {
        return 0.0f;
    }
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        cEvaluationData* pEvaData = &mEvaList[i];
        if (!pEvaData->mEnable) {
            continue;
        }
        if (pEvaData->mpObject != pMod) {
            continue;
        }
        f32 point = 0.0f;
        for (u32 k = 0; k < 32; k++) {
            if (!pEvaData->mEvaPointList[k].mEnable) {
                continue;
            }
            if (categoryNo != cEvaluationPoint::CAT_UNKNOWN && pEvaData->mEvaPointList[k].mCategory != categoryNo) {
                continue;
            }
            point += pEvaData->mEvaPointList[k].mAddValue;
        }
        if (categoryNo == cEvaluationPoint::CAT_UNKNOWN || categoryNo == cEvaluationPoint::CAT_SPECIAL) {
            point += pEvaData->mNeverAddValue;
        }
        return point;
    }
    return 0.0f;
}

__attribute__((weak)) void cEvaluationName::cEvaluation::deleteCategory(uDDOModel* pObjModel, u32 category) {
    DDON_STUB("cEvaluationName::cEvaluation::deleteCategory")
    /* stub */
}

void cEvaluationName::cEvaluation::deleteCategory(u32 category) {
    // Approximate from the ELF
    if (category > 17u) {
        return;
    } else {
        if (::scePthreadMutexLock(&mCS.mCSection) == 0) {
            bool* v0_1 = &mEvaList[0].mEvaPointList[0].mEnable;
            unsigned int i0_2 = 0;
            cEvaluationName::cEvaluationPoint* p1_0;
            unsigned int i1_1;
            bool* v4_0;
            unsigned int i4_2;
            for (;;) {
                p1_0 = &mEvaList[i0_2].mEvaPointList[0];
                i1_1 = 0;
                for (;;) {
                    if (p1_0->mEnable) {
                        if (p1_0->mCategory == category) {
                            p1_0->mCategory = 0;
                            p1_0->mAddValue = 0.0f;
                            p1_0->mDecValue = 0.0f;
                            p1_0->mEnable = false;
                        }
                    }
                    if (i1_1 != 31) {
                        p1_0 += 1;
                        i1_1 = i1_1 + 1u;
                    } else {
                        break;
                    }
                }
                v4_0 = v0_1;
                i4_2 = 0;
                for (;;) {
                    if (*v4_0) {
                        break;
                    } else {
                        if ((i4_2 + 1u) <= 31u) {
                            v4_0 += 24;
                            i4_2 += 1u;
                        } else {
                            mEvaList[i0_2].mNeverAddValue = 0.0f;
                            break;
                        }
                    }
                }
                if ((i0_2 + 1u) != 16) {
                    v0_1 += 808;
                    i0_2 = i0_2 + 1u;
                } else {
                    break;
                }
            }
            if (::scePthreadMutexUnlock(&mCS.mCSection) == 0) {
                return;
            }
        }
    }
    ::abort();
}

void cEvaluationName::cEvaluation::deleteCategoryAll(uDDOModel* pObjModel) {
    deleteCategory(pObjModel, 0u);
    deleteCategory(pObjModel, 1u);
    deleteCategory(pObjModel, 2u);
    deleteCategory(pObjModel, 3u);
    deleteCategory(pObjModel, 4u);
    deleteCategory(pObjModel, 5u);
    deleteCategory(pObjModel, 6u);
    deleteCategory(pObjModel, 7u);
    deleteCategory(pObjModel, 8u);
    deleteCategory(pObjModel, 9u);
    deleteCategory(pObjModel, 10u);
    deleteCategory(pObjModel, 11u);
    deleteCategory(pObjModel, 12u);
    deleteCategory(pObjModel, 13u);
    deleteCategory(pObjModel, 14u);
    deleteCategory(pObjModel, 15u);
    deleteCategory(pObjModel, 16u);
    deleteCategory(pObjModel, 17u);
}

__attribute__((weak)) bool cEvaluationName::cEvaluation::addEvaluation(uDDOModel* pObjModel, u32 category, f32 addValue, f32 decValue, bool scription, bool isPlHosei, f32 neverAdd, bool ignoreAbility) {
    DDON_STUB("cEvaluationName::cEvaluation::addEvaluation")
    return {};
}

bool cEvaluationName::cEvaluation::addEvaluationLimitHeight(uDDOModel* pObjModel, u32 category, f32 addValue, f32 decValue, bool scription, bool isPlHosei, f32 neverAdd, bool ignoreAbility, f32 height) {
    if (!mpMyObj || !pObjModel) {
        return false;
    }
    
    f32 heightDif = pObjModel->mWmat.m[3].y - mpMyObj->mWmat.m[3].y;
    reinterpret_cast<u32&>(heightDif) &= 0x7fffffffu;
    
    if (height >= heightDif) {
        return addEvaluation(pObjModel, category, addValue, decValue, scription, isPlHosei, neverAdd, ignoreAbility);
    }
    return false;
}

void cEvaluationName::cEvaluation::updatePtr() {
    // Approximate from the ELF
    if (mpMyObj != nullptr) {
        if (!mpMyObj->isEnable()) {
            mpMyObj = nullptr;
        }
    }
    u32 i = 0;
    unsigned int i1_0;
    cEvaluationName::cEvaluationPoint* p1_1;
    for (;;) {
        if (mEvaList[i].mpObject != nullptr) {
            if (mEvaList[i].mpObject->isEnable()) {
                goto region_1dfa41;
            } else {
                mEvaList[i].mpObject = nullptr;
                mEvaList[i].mEnable = true;
                mEvaList[i].mpObject = nullptr;
                mEvaList[i].mNeverAddValue = 0.0f;
                mEvaList[i].mIsSessionLost = true;
                mEvaList[i].mSessionStateUpdateTimer = 0.0f;
                i1_0 = 0;
                p1_1 = &mEvaList[i].mEvaPointList[0];
            }
        } else {
            mEvaList[i].mEnable = true;
            mEvaList[i].mpObject = nullptr;
            mEvaList[i].mNeverAddValue = 0.0f;
            mEvaList[i].mIsSessionLost = true;
            mEvaList[i].mSessionStateUpdateTimer = 0.0f;
            i1_0 = 0;
            p1_1 = &mEvaList[i].mEvaPointList[0];
        }
        for (;;) {
            p1_1->mCategory = 0;
            p1_1->mAddValue = 0.0f;
            p1_1->mDecValue = 0.0f;
            p1_1->mEnable = false;
            if (i1_0 != 31) {
                i1_0 = i1_0 + 1u;
                p1_1 += 1;
            } else {
                break;
            }
        }
        region_1dfa41:;
        if ((i + 1u) != 16) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mpEvaTopObj != nullptr) {
        if (!mpEvaTopObj->isEnable()) {
            mpEvaTopObj = nullptr;
        }
    }
}

__attribute__((weak)) void cEvaluationName::cEvaluation::calcAllEvaValue() {
    DDON_STUB("cEvaluationName::cEvaluation::calcAllEvaValue")
    /* stub */
}

void cEvaluationName::cEvaluation::perNeverEvaValue(MtObject* pSrcObject, f32 perData) {
    if (::scePthreadMutexLock(&mCS.mCSection) == 0) {
        for (u32 i = 0;;) {
            if (pSrcObject == mEvaList[i].mpObject) {
                mEvaList[i].mNeverAddValue = mEvaList[i].mNeverAddValue * perData;
                if (0.0f >= mEvaList[i].mNeverAddValue) {
                    mEvaList[i].mNeverAddValue = 0.0f;
                }
            }
            if (i != 15) {
                i = i + 1u;
            } else {
                break;
            }
        }
        if (::scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    }
    ::abort();
}

void cEvaluationName::cEvaluation::setResource(rEvaluationTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEvaluationTableRes != nullptr) {
        mpEvaluationTableRes->release();
        mpEvaluationTableRes = nullptr;
    }
    mpEvaluationTableRes = pRes;
    pRes->addRef();
}

cEvaluationName::cEvaluation::EVALUATION_RESULT cEvaluationName::cEvaluation::getCategoryData(u32 categorys) {
    cEvaluationName::cEvaluation::EVALUATION_RESULT resultdata;
    resultdata.mEvalutionCategoryEizokuHosei = 0.0f;
    resultdata.mEvalutionCategoryDecPer = 0.0f;
    resultdata.mEvalutionCategoryHosei = 0.0f;
    resultdata.mEvalutionCategory = 0;
    resultdata.mEvalutionCategoryMax = 0;
    if (mpEvaluationTableRes != nullptr) {
        if (mpEvaluationTableRes->getDataNum() != 0) {
            for (unsigned int i0_3 = 0;;) {
                cEvaluationTable* t0 = mpEvaluationTableRes->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mEvalutionCategory == categorys) {
                        resultdata.mEvalutionCategory = categorys;
                        resultdata.mEvalutionCategoryMax = t0->mEvalutionCategoryMax;
                        resultdata.mEvalutionCategoryDecPer = t0->mEvalutionCategoryDecPer;
                        resultdata.mEvalutionCategoryHosei = t0->mEvalutionCategoryHosei;
                        resultdata.mEvalutionCategoryEizokuHosei = t0->mEvalutionCategoryEizokuHosei;
                        return resultdata;
                    }
                }
                if ((i0_3 + 1u) < mpEvaluationTableRes->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return resultdata;
}

f32 cEvaluationName::cEvaluation::getCategoryMax(rEvaluationTable* pRes, u32 categorys) {
    if (pRes != nullptr) {
        for (u32 i = 0; i < pRes->getDataNum(); i++) {
            cEvaluationTable* pResData = pRes->getData(i);
            if (pResData != nullptr && pResData->mEvalutionCategory == categorys) {
                return static_cast<f32>(pResData->mEvalutionCategoryMax);
            }
        }
    }
    switch (categorys) {
        case cEvaluationPoint::CAT_DAMAGE:
            return 350.0f;
        case cEvaluationPoint::CAT_DAMAGEREACT:
            return 500.0f;
        case cEvaluationPoint::CAT_DAMAGE_EX:
            return 1000.0f;
        case cEvaluationPoint::CAT_DISTANCE:
            return 100.0f;
        case cEvaluationPoint::CAT_PROVO:
            return 300.0f;
        case cEvaluationPoint::CAT_MAGIC_HEAL:
            return 400.0f;
        case cEvaluationPoint::CAT_ITEM:
            return 1000.0f;
        case cEvaluationPoint::CAT_NPC:
            return 1000.0f;
        case cEvaluationPoint::CAT_OBJ:
            return 1000.0f;
        case cEvaluationPoint::CAT_ENEMY_1:
            return 1000.0f;
        case cEvaluationPoint::CAT_MAGIC_DMG:
            return 500.0f;
        case cEvaluationPoint::CAT_DAMAGE2:
            return 350.0f;
        case cEvaluationPoint::CAT_SPECIAL:
            return 150.0f;
        case cEvaluationPoint::CAT_YOJINOBORI_DMG:
            return 350.0f;
        case cEvaluationPoint::CAT_ENEMY_TARGET:
            return 500.0f;
    }
    return 100.0f;
}

MtObject* cEvaluationName::cEvaluation::MyDTI::newInstance() const {
    return new (16u) cEvaluation;
}

const MtDTI& cEvaluationName::cEvaluationData::getDTI() const {
    return cEvaluationName::cEvaluationData::DTI;
}

cEvaluationName::cEvaluationData::~cEvaluationData() {
}

void cEvaluationName::cEvaluationData::createProperty(MtPropertyList& s) {
}

MtUI* cEvaluationName::cEvaluationData::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

__attribute__((weak)) MtObject* cEvaluationName::cEvaluationData::MyDTI::newInstance() const {
    DDON_STUB("cEvaluationName::cEvaluationData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cEvaluationName::cEvaluationPoint::getDTI() const {
    return cEvaluationName::cEvaluationPoint::DTI;
}

void cEvaluationName::cEvaluationPoint::createProperty(MtPropertyList& s) {
}

MtUI* cEvaluationName::cEvaluationPoint::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* cEvaluationName::cEvaluationPoint::MyDTI::newInstance() const {
    return new (16u) ::cEvaluationName::cEvaluationPoint;
}

inline cEvaluationName::cEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluation::MyDTI cEvaluationName::cEvaluation::DTI("cEvaluation", &::MtObject::DTI, 12976ul, 0u, 0u);

inline cEvaluationName::cEvaluationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluationData::MyDTI cEvaluationName::cEvaluationData::DTI("cEvaluationData", &::MtObject::DTI, 808ul, 0u, 0u);

inline cEvaluationName::cEvaluationPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluationPoint::MyDTI cEvaluationName::cEvaluationPoint::DTI("cEvaluationPoint", &::MtObject::DTI, 24ul, 0u, 0u);

inline cEvaluationName::cCalcEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cCalcEvaluation::MyDTI cEvaluationName::cCalcEvaluation::DTI("cCalcEvaluation", &::MtObject::DTI, 8ul, 0u, 0u);

