// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpShlConditionJob10.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpShlCondition.h"
#include "cpjob10.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlComponentCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamCompConditionJob10Cs08::getDTI() const {
    return cShlParamCompConditionJob10Cs08::DTI;
}

const MtDTI& cShlParamCompConditionJob10Cs08::getComponentDTI() const {
    return cpShlConditionJob10Cs08::DTI;
}

MtUI* cShlParamCompConditionJob10Cs08::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cShlParamCompConditionJob10Cs08::MyDTI::newInstance() const {
    return new (16u) cShlParamCompConditionJob10Cs08;
}

const MtDTI& cpShlConditionJob10Cs08::getDTI() const {
    return cpShlConditionJob10Cs08::DTI;
}

nObjCondition::IMMUNE_BOOST_LV cpShlConditionJob10Cs08::getBoostLv() const {
    static const nObjCondition::IMMUNE_BOOST_LV BOOST_LV_TABLE[2][2] = {
        {nObjCondition::IMMUNE_BOOST_LV_1, nObjCondition::IMMUNE_BOOST_LV_2},
        {nObjCondition::IMMUNE_BOOST_LV_1, nObjCondition::IMMUNE_BOOST_LV_2},
    };
    uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(mpOwner->cast(uShlComponentCtrl::DTI));
    if (pShl == nullptr) {
        return nObjCondition::IMMUNE_BOOST_LV_0;
    }
    uHuman* pHuman = static_cast<uHuman*>(pShl->getOwner()->cast(uHuman::DTI));
    if (pHuman == nullptr) {
        return nObjCondition::IMMUNE_BOOST_LV_0;
    }
    nObjCondition::IMMUNE_BOOST_LV boostLv = nObjCondition::IMMUNE_BOOST_LV_0;
    if (pHuman->getJob() == nHuman::JOB_ID_10) {
        u32 isBoost = 0;
        u32 isChargeMax = 0;
        if (pHuman->mpJob10->getBoostMode() == 2) {
            isBoost = 1;
        }
        if (pHuman->mpJob10->getCs08ChargeRateCache() == 1.0f) {
            isChargeMax = 1;
        }
        boostLv = BOOST_LV_TABLE[isBoost][isChargeMax];
    }
    return boostLv;
}

MtObject* cpShlConditionJob10Cs08::MyDTI::newInstance() const {
    return new (16u) cpShlConditionJob10Cs08;
}

inline cpShlConditionJob10Cs08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlConditionJob10Cs08::MyDTI cpShlConditionJob10Cs08::DTI("cpShlConditionJob10Cs08", &::cpShlCustomCondition::DTI, 128ul, 0u, 0u);

inline cShlParamCompConditionJob10Cs08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompConditionJob10Cs08::MyDTI cShlParamCompConditionJob10Cs08::DTI("cShlParamCompConditionJob10Cs08", &::cShlParamCompCustomCondition::DTI, 104ul, 0u, 0u);

