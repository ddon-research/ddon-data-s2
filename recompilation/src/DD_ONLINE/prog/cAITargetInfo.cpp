// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cAITargetInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAITargetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITargetInfo::MyDTI cAITargetInfo::DTI("cAITargetInfo", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cAITargetInfo::MyDTI::newInstance() const {
    return new (16u) cAITargetInfo;
}

const MtVector3& cAITargetInfo::getAITargetInfoOfsPos() const {
    if (mpTargetPoint.cGeneralPointPtr::operator const cGeneralPoint *() != nullptr) {
        return mpTargetPoint.cGeneralPointPtr::operator const cGeneralPoint *()->mPos;
    } else {
        return *((mpTargetUnit == nullptr) ? (&MtVector3::Zero) : (&mpTargetUnit->mPos));
    }
}

void cAITargetInfoArray::moveAITargetInfoArray(f32 deltatime) {
    MtObject* chk_own = mpChkFuncOwner;
    CheckFunc chk_func = mCheckFunc;
    void* p_chk_param = mpCheckEvaParam;
    MtObject* eva_own = mpEvaFuncOwner;
    EvaFunc eva_func = mEvaFunc;
    void* p_eva_param = mpEvaEvaParam;
    for (s32 i = static_cast<s32>(length()) - 1; i >= 0; i--) {
        cAITargetInfo* p_info = at(i);
        if (p_info != nullptr) {
            if (!(chk_own->*chk_func)(p_info, p_chk_param)) {
                p_info->mEnableFrame = 0.0f;
            }
            p_info->mEnableFrame -= deltatime;
            p_info->mEvaluation = calcEnvMinMax((eva_own->*eva_func)(p_info, this, deltatime, p_eva_param));
        }
    }
    sort(sortFunc, 0);
}

bool cAITargetInfoArray::sortFunc(const cAITargetInfo* pA, const cAITargetInfo* pB, u32) {
    return pB->mEvaluation > pA->mEvaluation;
}

void cAITargetInfoArray::updatePtr() {
    for (s32 i = static_cast<s32>(length()) - 1; i >= 0; i--) {
        cAITargetInfo* p_info = at(i);
        if (p_info == nullptr || !p_info->isEnableHitInfo()) {
            erase(i);
        }
    }
}

bool cAITargetInfoArray::checkFuncDef(cAITargetInfo* pTarget, void* pParam) {
    return true;
}

f32 cAITargetInfoArray::evaFuncDef(cAITargetInfo* pTarget, cAITargetInfoArray* pArray, f32 deltaTime, void* pParam) {
    return pTarget->mEvaluation - (pArray->mSubEvaluation * deltaTime);
}

cAITargetInfo* cAITargetInfoArray::findNear(const MtVector3& pos, f32 maxLen) {
    return findNearFunc(pos, static_cast<cAITargetInfoArray::CheckFuncStatic>(nullptr), static_cast<void*>(nullptr), maxLen);
}

cAITargetInfo* cAITargetInfoArray::findNearFunc(const MtVector3& pos, cAITargetInfoArray::CheckFuncStatic func, void* pParam, f32 maxLen) {
    cAITargetInfo* p_ret = nullptr;
    f32 ret_len = maxLen;
    for (s32 i = static_cast<s32>(length()) - 1; i >= 0; i--) {
        cAITargetInfo* p_info = at(i);
        if (!p_info->isEnableHitInfo()) {
            continue;
        }
        const MtVector3& target_pos = p_info->getAITargetInfoOfsPos();
        MtVector3 sub_pos = target_pos - pos;
        f32 len = sub_pos.length() - p_info->getAITargetInfRadius();
        if (len > ret_len) {
            continue;
        }
        if (func != nullptr && !func(p_info, pParam)) {
            continue;
        }
        ret_len = len;
        p_ret = p_info;
    }
    return p_ret;
}

void cAITargetInfoArray::addInfoUnit(uDDOModel* pUnit, f32 frame, f32 eva, bool isAddEva) {
    if (pUnit == nullptr) {
        return;
    }
    MtObject* chk_own = mpChkFuncOwner;
    CheckFunc chk_func = mCheckFunc;
    void* p_chk_param = mpCheckEvaParam;
    cAITargetInfo* p_info = findUnit(pUnit);
    if (p_info == nullptr) {
        p_info = new (16u) cAITargetInfo;
        if (p_info == nullptr) {
            return;
        }
        p_info->mpTargetUnit = pUnit;
        if (!(chk_own->*chk_func)(p_info, p_chk_param)) {
            delete p_info;
            return;
        }
        add(p_info);
    }
    p_info->mEnableFrame = frame;
    if (!isAddEva) {
        p_info->mEvaluation = calcEnvMinMax(eva);
    } else {
        p_info->mEvaluation = calcEnvMinMax(eva + p_info->mEvaluation);
    }
}

void cAITargetInfoArray::addInfoPoint(cGeneralPoint* pGp, f32 frame, f32 eva, bool isAddEva) {
    if (pGp == nullptr) {
        return;
    }
    cAITargetInfo* p_info = findPoint(pGp);
    if (p_info == nullptr) {
        p_info = new (16u) cAITargetInfo;
        if (p_info == nullptr) {
            return;
        }
        add(p_info);
        p_info->mpTargetPoint = pGp;
    }
    p_info->mEnableFrame = frame;
    if (!isAddEva) {
        p_info->mEvaluation = calcEnvMinMax(eva);
    } else {
        p_info->mEvaluation = calcEnvMinMax(eva + p_info->mEvaluation);
    }
}

uDDOModel* cAITargetInfoArray::getHitUnitCore(u32 idx) {
    if (idx < mLength) {
        cAITargetInfo* p_info = static_cast<cAITargetInfo*>(mpArray[idx]);
        if (p_info != nullptr) {
            return p_info->mpTargetUnit;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cGeneralPoint* cAITargetInfoArray::getHitPoint(u32 idx) {
    if (idx < mLength) {
        cAITargetInfo* p_info = static_cast<cAITargetInfo*>(mpArray[idx]);
        if (p_info != nullptr) {
            return p_info->mpTargetPoint.cGeneralPointPtr::operator cGeneralPoint *();
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

const MtDTI& cAITargetInfo::getDTI() const {
    return cAITargetInfo::DTI;
}

