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

MtObject* cEvaluationName::cEvaluation::MyDTI::newInstance() const {
    return new (16u) cEvaluation;
}

MtObject* cEvaluationName::cEvaluationData::MyDTI::newInstance() const {
    return new (16u) cEvaluationName::cEvaluationData;
}

MtObject* cEvaluationName::cEvaluationPoint::MyDTI::newInstance() const {
    return new (16u) ::cEvaluationName::cEvaluationPoint;
}

MtObject* cEvaluationName::cCalcEvaluation::MyDTI::newInstance() const {
    return new (16u) ::cEvaluationName::cCalcEvaluation;
}

void cEvaluationName::cEvaluationPoint::createProperty(MtPropertyList& s) {
}

MtUI* cEvaluationName::cEvaluationPoint::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void cEvaluationName::cEvaluationData::createProperty(MtPropertyList& s) {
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

cEvaluationName::cEvaluationData::~cEvaluationData() {
}

MtUI* cEvaluationName::cEvaluationData::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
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

uDDOModel* cEvaluationName::cEvaluation::getEvaHigh(u32 excludeFlag) {
    mTopEvaPoint = 0.0f;
    mpEvaTopObj = nullptr;
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        if (isEvaEnable(&mEvaList[i], excludeFlag)) {
            f32 newEvaPoint = 0.0f;
            for (u32 l = 0; l < cEvaluationData::POINTLIST_MAX; l++) {
                if (mEvaList[i].mEvaPointList[l].mEnable) {
                    newEvaPoint += mEvaList[i].mEvaPointList[l].mAddValue;
                }
            }
            newEvaPoint += mEvaList[i].mNeverAddValue;
            if (newEvaPoint > mTopEvaPoint) {
                mpEvaTopObj = mEvaList[i].mpObject;
                mTopEvaPoint = newEvaPoint;
            }
        }
    }
    return mpEvaTopObj;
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

void cEvaluationName::cEvaluation::createProperty(MtPropertyList& s) {
}

MtUI* cEvaluationName::cEvaluation::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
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

__attribute__((weak)) bool cEvaluationName::cEvaluation::addEvaluation(uDDOModel* pObjModel, u32 category, f32 addValue, f32 decValue, bool scription, bool isPlHosei, f32 neverAdd, bool ignoreAbility) {
    DDON_STUB("cEvaluationName::cEvaluation::addEvaluation")
    return {};
}

void cEvaluationName::cEvaluation::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpMyObj);
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        nDDOUtility::updateUnitPtr(&mEvaList[i].mpObject);
        if (mEvaList[i].mpObject == nullptr) {
            mEvaList[i].clr();
            mEvaList[i].clrAllPointDataList();
        }
    }
    nDDOUtility::updateUnitPtr(&mpEvaTopObj);
}

void cEvaluationName::cEvaluation::calcAllEvaValue() {
    MtAutoCriticalSection cs(&mCS);
    updateEvaSessionState();
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        if (mpMyObj) {
            if (!mEvaList[i].mpObject) {
                continue;
            }
            if ((mpMyObj->getWorldPos() - mEvaList[i].mpObject->getWorldPos()).length() >= 5000.0f) {
                mEvaList[i].mNeverAddValue += -1.0f;
                if (mEvaList[i].mNeverAddValue < 0.0f) {
                    mEvaList[i].mNeverAddValue = 0.0f;
                }
            }
        }
        if (!mEvaList[i].mpObject) {
            mEvaList[i].clrAllPointDataList();
            continue;
        }
        mEvaList[i].mEnable = true;
        if (!mEvaList[i].mpObject->getHpRoot()) {
            mEvaList[i].clrAllPointDataList();
            mEvaList[i].clr();
            continue;
        }
        if (mEvaList[i].mIsSessionLost) {
            mEvaList[i].clrAllPointDataList();
            mEvaList[i].mNeverAddValue = 0.0f;
            continue;
        }
        u32 enableCount = 0;
        for (u32 l = 0; l < cEvaluationData::POINTLIST_MAX; l++) {
            if (mEvaList[i].mEvaPointList[l].mEnable) {
                mEvaList[i].mEvaPointList[l].mAddValue -= mEvaList[i].mEvaPointList[l].mDecValue * sMain::getInstance()->getDeltaTime();
                if (mEvaList[i].mEvaPointList[l].mAddValue <= 0.0f) {
                    mEvaList[i].mEvaPointList[l].clr();
                } else {
                    enableCount++;
                }
            }
        }
        if (enableCount == 0 && mEvaList[i].mNeverAddValue <= 0.0f) {
            mEvaList[i].mNeverAddValue = 0.0f;
        }
    }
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

void cEvaluationName::cEvaluation::deleteCategory(uDDOModel* pObjModel, u32 category) {
    if (pObjModel == nullptr) {
        return;
    }
    MtAutoCriticalSection cs(&mCS);
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        if (mEvaList[i].mpObject == nullptr) {
            mEvaList[i].clrAllPointDataList();
            continue;
        }
        if (mEvaList[i].mpObject == pObjModel && category < cEvaluationPoint::CAT_MAX) {
            if (mEvaList[i].deleteCategory(category)) {
                u32 enableCount = 0;
                for (u32 l = 0; l < cEvaluationData::POINTLIST_MAX; l++) {
                    if (mEvaList[i].mEvaPointList[l].mEnable) {
                        enableCount++;
                        break;
                    }
                }
                if (enableCount == 0) {
                    mEvaList[i].mNeverAddValue = 0.0f;
                    break;
                }
            }
        }
    }
}

void cEvaluationName::cEvaluation::deleteCategory(u32 category) {
    if (category >= cEvaluationPoint::CAT_MAX) {
        return;
    }
    MtAutoCriticalSection cs(&mCS);
    for (u32 i = 0; i < EVADATALIST_MAX; i++) {
        mEvaList[i].deleteCategory(category);
        u32 enableCount = 0;
        for (u32 l = 0; l < cEvaluationData::POINTLIST_MAX; l++) {
            if (mEvaList[i].mEvaPointList[l].mEnable) {
                enableCount++;
                break;
            }
        }
        if (enableCount == 0) {
            mEvaList[i].mNeverAddValue = 0.0f;
        }
    }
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

void cEvaluationName::cCalcEvaluation::calcDistEvaluation(cEvaluationName::cEvaluation* pEva, const MtVector3& pos, MtArray* pList, bool evaCorpse) {
    if (pEva == nullptr) {
        return;
    }
    for (u32 i = 0; i < pList->length(); i++) {
        uDDOModel* pObjModel = static_cast<uDDOModel*>(pList->at(i));
        if (pObjModel == nullptr) {
            continue;
        }
        if (pObjModel->getHpRoot() == 0 || pEva->checkIsSessionLost(*pObjModel)) {
            continue;
        }
        MtVector3 evaPos = pObjModel->getWorldPos();
        MtVector3 disVec = evaPos - pos;
        f32 dis = disVec.length();
        if (dis > 1000.0f) {
            pEva->addEvaluation(pObjModel, cEvaluationPoint::CAT_DISTANCE, 0.0f, 0.0f, true, true, 0.0f, false);
        } else if (dis > 500.0f) {
            f32 per = (dis - 500.0f) / 1000.0f;
            pEva->addEvaluation(pObjModel, cEvaluationPoint::CAT_DISTANCE, fabsf((per - 1.0f) * 90.0f) + 10.0f, 0.0f, true, true, 0.0f, false);
        } else {
            pEva->addEvaluation(pObjModel, cEvaluationPoint::CAT_DISTANCE, 100.0f, 0.0f, true, true, 0.0f, false);
        }
    }
}

const MtDTI& cEvaluationName::cEvaluationPoint::getDTI() const {
    return cEvaluationName::cEvaluationPoint::DTI;
}

const MtDTI& cEvaluationName::cEvaluationData::getDTI() const {
    return cEvaluationName::cEvaluationData::DTI;
}

const MtDTI& cEvaluationName::cEvaluation::getDTI() const {
    return cEvaluationName::cEvaluation::DTI;
}

const MtDTI& cEvaluationName::cCalcEvaluation::getDTI() const {
    return cEvaluationName::cCalcEvaluation::DTI;
}

inline cEvaluationName::cEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluation::MyDTI cEvaluationName::cEvaluation::DTI("cEvaluation", &::MtObject::DTI, 12976ul, 0u, 0u);

inline cEvaluationName::cEvaluationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluationData::MyDTI cEvaluationName::cEvaluationData::DTI("cEvaluationData", &::MtObject::DTI, 808ul, 0u, 0u);

inline cEvaluationName::cEvaluationPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cEvaluationPoint::MyDTI cEvaluationName::cEvaluationPoint::DTI("cEvaluationPoint", &::MtObject::DTI, 24ul, 0u, 0u);

inline cEvaluationName::cCalcEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationName::cCalcEvaluation::MyDTI cEvaluationName::cCalcEvaluation::DTI("cCalcEvaluation", &::MtObject::DTI, 8ul, 0u, 0u);

