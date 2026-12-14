// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "cpCharacterEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "cBakeModel.h"
#include "cDelegate.h"
#include "cEditParam.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpTinyChain.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawTexture.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rCharacterEditColorDef.h"
#include "rCharacterEditModelPalette.h"
#include "rCharacterEditMuscle.h"
#include "rCharacterEditPresetPalette.h"
#include "rCharacterEditTexturePalette.h"
#include "rCharacterEditVoicePalette.h"
#include "../../XFramework/rCnsTinyChain.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rFacialEditJointPreset.h"
#include "rFatAdjust.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uCnsEdit.h"
#include "uCnsScaleFix.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uMockUpModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MT_CTSTR PaletteName[4] = {
    "PL",
    "PL",
    "NPC",
    "NPC_ONE",
};

static const MT_CTSTR PaletteTypeName[4] = {
    "HM",
    "PW",
    "HM",
    "HM",
};

u32 BodyJntNo[37] = {
    0,
    1,
    2,
    3,
    4,
    5,
    54,
    6,
    7,
    8,
    56,
    9,
    55,
    10,
    11,
    12,
    57,
    66,
    67,
    68,
    69,
    13,
    14,
    15,
    16,
    70,
    18,
    19,
    20,
    71,
    105,
    106,
    150,
    151,
    152,
    153,
    154,
};

u32 FacialJntNo[65] = {
    80,
    81,
    82,
    83,
    84,
    85,
    86,
    87,
    88,
    89,
    90,
    91,
    92,
    93,
    94,
    95,
    96,
    97,
    98,
    99,
    100,
    101,
    102,
    103,
    104,
    105,
    106,
    107,
    108,
    109,
    110,
    111,
    112,
    113,
    114,
    115,
    116,
    117,
    118,
    119,
    120,
    200,
    201,
    202,
    203,
    204,
    205,
    206,
    207,
    208,
    209,
    210,
    211,
    212,
    213,
    214,
    215,
    216,
    217,
    218,
    219,
    220,
    221,
    222,
    223,
};

const MtDTI& cpCharacterEdit::getDTI() const {
    return cpCharacterEdit::DTI;
}

void* cpCharacterEdit::operator new(size_t sz, u32 align) {
    return cpCharacterEdit::getAllocator()->memAlloc(sz, align, cpCharacterEdit::DTI.getID());
}

cpCharacterEdit::cpCharacterEdit() {
    DDON_STUB("cpCharacterEdit::cpCharacterEdit")
    /* stub */
}

__attribute__((noinline)) cpCharacterEdit::~cpCharacterEdit() {
    DDON_STUB("cpCharacterEdit::~cpCharacterEdit")
    /* stub */
}

void cpCharacterEdit::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpBodyModel = static_cast<uModel*>(pOwner);
}

void cpCharacterEdit::setup() {
    // Approximate from the ELF
    this->cpComponent::setup();
    const MtDTI& t0 = mpBodyModel->getDTI();
    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            uModel* t1 = mpBodyModel;
            if (t1 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 8832) = 1;
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 8833) = 1;
            }
            mpJobFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_JOB_FAT_ADJUST", 1u, false));
            mpCustomFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_CUSTOM_FAT_ADJUST", 1u, false));
            mpEventFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_EVENT_FAT_ADJUST", 1u, false));
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    mpJobFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_JOB_FAT_ADJUST", 1u, false));
    mpCustomFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_CUSTOM_FAT_ADJUST", 1u, false));
    mpEventFatAdjust = static_cast<rFatAdjust*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_EVENT_FAT_ADJUST", 1u, false));
}

__attribute__((weak)) void cpCharacterEdit::move() {
    DDON_STUB("cpCharacterEdit::move")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::updatePtr() {
    DDON_STUB("cpCharacterEdit::updatePtr")
    /* stub */
}

void cpCharacterEdit::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpBodyModel", reinterpret_cast<MtObject* *>(&mpBodyModel), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getResource), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpMuscleConstRes", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getMuscleConstRes), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setMuscleConstRes), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpOrgJointPresetRes", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getOrgJointPresetRes), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setOrgJointPresetRes), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpFacialEditJointPresetRes", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getFacialEditJointPresetRes), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setFacialEditJointPresetRes), 32u, reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getFacialEditJointPresetResNum), static_cast<MT_MFUNC>(&::cpCharacterEdit::setFacialEditJointPresetResNum));
    s << MtProperty(static_cast<MtObject*>(this), "mpColorDef", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getColorDef), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setColorDef), 32u, reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getColorDefNum), static_cast<MT_MFUNC>(&::cpCharacterEdit::setColorDefNum));
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsEdit", reinterpret_cast<MtObject* *>(&mpCnsEdit[0]), 32u, 134u);
    s << MtProperty(static_cast<MtObject*>(this), "mSleep", &mSleep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSleepRno", &mSleepRno, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightScale", &mHeightScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlag", &mFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsArcReady", &mIsArcReady[0], 32u, 9u);
    s << MtProperty(static_cast<MtObject*>(this), "mpJobFatAdjust", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getJobFatAdjust), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setJobFatAdjust), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpCustomFatAdjust", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getCustomFatAdjust), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setCustomFatAdjust), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpEventFatAdjust", "resource", reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::getEventFatAdjust), reinterpret_cast<MT_MFUNC>(&::cpCharacterEdit::setEventFatAdjust), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFatAdjust", &mFatAdjust, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFatAdjustTrans", &mFatAdjustTrans, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFatAdjustBlend", &mFatAdjustBlend, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "createConstraint", static_cast<MT_MFUNC>(&::cpCharacterEdit::createConstraint), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "removeConstraint", static_cast<MT_MFUNC>(&::cpCharacterEdit::removeConstraint), 10u);
}

__attribute__((weak)) void cpCharacterEdit::setResource(rCharacterEdit* pRes) {
    DDON_STUB("cpCharacterEdit::setResource")
    /* stub */
}

static auto ddon_emit_0x01a58380 __attribute__((used)) = &cpCharacterEdit::getResource;

void cpCharacterEdit::setJobFatAdjust(rFatAdjust* pRes) {
    if (mpJobFatAdjust != nullptr) {
        mpJobFatAdjust->release();
        mpJobFatAdjust = nullptr;
    }
    mpJobFatAdjust = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

static auto ddon_emit_0x01a58410 __attribute__((used)) = &cpCharacterEdit::getJobFatAdjust;

void cpCharacterEdit::setCustomFatAdjust(rFatAdjust* pRes) {
    if (mpCustomFatAdjust != nullptr) {
        mpCustomFatAdjust->release();
        mpCustomFatAdjust = nullptr;
    }
    mpCustomFatAdjust = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

static auto ddon_emit_0x01a58420 __attribute__((used)) = &cpCharacterEdit::getCustomFatAdjust;

void cpCharacterEdit::setEventFatAdjust(rFatAdjust* pRes) {
    if (mpEventFatAdjust != nullptr) {
        mpEventFatAdjust->release();
        mpEventFatAdjust = nullptr;
    }
    mpEventFatAdjust = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

static auto ddon_emit_0x01a58430 __attribute__((used)) = &cpCharacterEdit::getEventFatAdjust;

__attribute__((weak)) void cpCharacterEdit::updateBody(bool generate_body) {
    DDON_STUB("cpCharacterEdit::updateBody")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::updateUnderwear() {
    DDON_STUB("cpCharacterEdit::updateUnderwear")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::updateAll() {
    DDON_STUB("cpCharacterEdit::updateAll")
    /* stub */
}

rCharacterEdit* cpCharacterEdit::createBodyPresetResource(u32 body_type) {
    // Approximate from the ELF
    u32 PresetID = rArchiveListArray::convSearchId("RES_ID_HUMAN_M_PRESET_EDT");
    if (body_type == 1) {
        ARC_SEARCHID t0 = rArchiveListArray::convSearchId("RES_ID_HUMAN_F_PRESET_EDT");
        sArchiveManager* t1 = sArchiveManager::getInstance();
        return static_cast<rCharacterEdit*>(t1->createRes(rArchiveListArray::convTagId("character_edit_common"), t0, 1u, false));
    } else {
        if (body_type == 0) {
            ARC_SEARCHID t0 = rArchiveListArray::convSearchId("RES_ID_HUMAN_M_PRESET_EDT");
            sArchiveManager* t1 = sArchiveManager::getInstance();
            return static_cast<rCharacterEdit*>(t1->createRes(rArchiveListArray::convTagId("character_edit_common"), t0, 1u, false));
        } else {
            sArchiveManager* t1 = sArchiveManager::getInstance();
            return static_cast<rCharacterEdit*>(t1->createRes(rArchiveListArray::convTagId("character_edit_common"), PresetID, 1u, false));
        }
    }
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeHairArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeHairArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeBeardArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeBeardArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeEyebrowArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeEyebrowArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeMakeupArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeMakeupArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeScarArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeScarArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeEyeArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeEyeArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeNoseArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeNoseArcTagId")
    return {};
}

__attribute__((weak)) ARC_TAGID cpCharacterEdit::makeMouthArcTagId(s32 no) {
    DDON_STUB("cpCharacterEdit::makeMouthArcTagId")
    return {};
}

__attribute__((weak)) void cpCharacterEdit::randomFace() {
    DDON_STUB("cpCharacterEdit::randomFace")
    /* stub */
}

__attribute__((weak)) bool cpCharacterEdit::findModelPalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    DDON_STUB("cpCharacterEdit::findModelPalette")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::findPresetPalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    DDON_STUB("cpCharacterEdit::findPresetPalette")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::findTexturePalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    DDON_STUB("cpCharacterEdit::findTexturePalette")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::findVoicePalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    DDON_STUB("cpCharacterEdit::findVoicePalette")
    return {};
}

__attribute__((weak)) rCharacterEditVoicePalette* cpCharacterEdit::getVoicePalette(u8 bodyType, u32 unitType) const {
    DDON_STUB("cpCharacterEdit::getVoicePalette")
    return nullptr;
}

bool cpCharacterEdit::isLoading() {
    // Approximate from the ELF
    u32 i = 0;
    bool* p2 = &mArcLoadReq[0];
    do {
        if (*p2) {
            return true;
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 8u);
    return false;
}

static auto ddon_emit_0x01a583e0 __attribute__((used)) = &cpCharacterEdit::getColorDef;

void cpCharacterEdit::setMuscleConstRes(rCharacterEditMuscle* pRes) {
    if (mpMuscleConstRes != nullptr) {
        mpMuscleConstRes->release();
        mpMuscleConstRes = nullptr;
    }
    mpMuscleConstRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

rCharacterEditMuscle* cpCharacterEdit::getMuscleConstRes() {
    return mpMuscleConstRes;
}

void cpCharacterEdit::setOrgJointPresetRes(rFacialEditJointPreset* pRes) {
    if (mpOrgJointPresetRes != nullptr) {
        mpOrgJointPresetRes->release();
        mpOrgJointPresetRes = nullptr;
    }
    mpOrgJointPresetRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

rFacialEditJointPreset* cpCharacterEdit::getOrgJointPresetRes() {
    return mpOrgJointPresetRes;
}

void cpCharacterEdit::setFacialEditJointPresetRes(rFacialEditJointPreset* pRes, u32 type) {
    if (mpFacialEditJointPreset[type] != nullptr) {
        mpFacialEditJointPreset[type]->cResource::release();
        mpFacialEditJointPreset[type] = nullptr;
    }
    mpFacialEditJointPreset[type] = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

rFacialEditJointPreset* cpCharacterEdit::getFacialEditJointPresetRes(u32 type) {
    return mpFacialEditJointPreset[type];
}

__attribute__((weak)) void cpCharacterEdit::setFacialEditJointPresetResNum() {
}

u32 cpCharacterEdit::getFacialEditJointPresetResNum() {
    return 3;
}

void cpCharacterEdit::setColorDef(rCharacterEditColorDef* pRes, u32 type) {
    if (mpColorDef[type] != nullptr) {
        mpColorDef[type]->cResource::release();
        mpColorDef[type] = nullptr;
    }
    mpColorDef[type] = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

__attribute__((weak)) void cpCharacterEdit::setColorDefNum() {
}

u32 cpCharacterEdit::getColorDefNum() {
    return 3;
}

__attribute__((weak)) void cpCharacterEdit::calcBodyEdit() {
    DDON_STUB("cpCharacterEdit::calcBodyEdit")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::calcFacialEdit() {
    DDON_STUB("cpCharacterEdit::calcFacialEdit")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::calcMemoto() {
    DDON_STUB("cpCharacterEdit::calcMemoto")
    /* stub */
}

void cpCharacterEdit::calcHoho() {
    // Approximate from the ELF
    f32 v0_2 = mpResource->mpEditParam->mHanakuchijyouge.mValue;
    f32 v0_3 = mpResource->mpEditParam->mAgosakihaba.mValue;
    f32 v0_1 = mpResource->mpEditParam->mAgozengo.mValue;
    f32 v0_4 = mpResource->mpEditParam->mAgosakijyouge.mValue;
    if (mpCnsEdit[90] != nullptr) {
        mpCnsEdit[90]->mTrans.y = mpCnsEdit[90]->mTrans.y + (v0_2 * -1.08f);
        mpCnsEdit[90]->mTrans.z = mpCnsEdit[90]->mTrans.z + (v0_1 * 0.5f);
    }
    if (mpCnsEdit[91] != nullptr) {
        mpCnsEdit[91]->mTrans.y = mpCnsEdit[91]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[91]->mTrans.z = mpCnsEdit[91]->mTrans.z + (0.5f * v0_1);
    }
    if (mpCnsEdit[92] != nullptr) {
        mpCnsEdit[92]->mTrans.y = mpCnsEdit[92]->mTrans.y + (-0.14f * v0_2);
        mpCnsEdit[92]->mTrans.z = mpCnsEdit[92]->mTrans.z + (0.1f * v0_1);
    }
    if (mpCnsEdit[93] != nullptr) {
        mpCnsEdit[93]->mTrans.y = static_cast<float>((-0.14 * static_cast<double>(v0_2)) + static_cast<double>(mpCnsEdit[93]->mTrans.y));
        mpCnsEdit[93]->mTrans.z = mpCnsEdit[93]->mTrans.z + (0.1f * v0_1);
    }
    if (mpCnsEdit[94] != nullptr) {
        mpCnsEdit[94]->mTrans.y = mpCnsEdit[94]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[94]->mTrans.z = mpCnsEdit[94]->mTrans.z + (1.4f * v0_1);
    }
    if (mpCnsEdit[95] != nullptr) {
        mpCnsEdit[95]->mTrans.y = (mpCnsEdit[95]->mTrans.y + (-1.08f * v0_2)) + (-1.4f * v0_4);
        mpCnsEdit[95]->mTrans.z = (mpCnsEdit[95]->mTrans.z + (1.4f * v0_1)) + (-0.03f * v0_4);
    }
    if (mpCnsEdit[96] != nullptr) {
        mpCnsEdit[96]->mTrans.y = mpCnsEdit[96]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[96]->mTrans.z = mpCnsEdit[96]->mTrans.z + (1.25f * v0_1);
    }
    if (mpCnsEdit[97] != nullptr) {
        mpCnsEdit[97]->mTrans.y = mpCnsEdit[97]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[97]->mTrans.z = mpCnsEdit[97]->mTrans.z + (1.25f * v0_1);
    }
    if (mpCnsEdit[98] != nullptr) {
        mpCnsEdit[98]->mTrans.y = mpCnsEdit[98]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[98]->mTrans.z = mpCnsEdit[98]->mTrans.z + (1.25f * v0_1);
    }
    if (mpCnsEdit[121] != nullptr) {
        mpCnsEdit[121]->mTrans.z = mpCnsEdit[121]->mTrans.z + (0.1f * v0_1);
    }
    if (mpCnsEdit[122] != nullptr) {
        mpCnsEdit[122]->mTrans.y = mpCnsEdit[122]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[122]->mTrans.z = mpCnsEdit[122]->mTrans.z + (0.5f * v0_1);
    }
    if (mpCnsEdit[123] != nullptr) {
        mpCnsEdit[123]->mTrans.y = mpCnsEdit[123]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[123]->mTrans.z = mpCnsEdit[123]->mTrans.z + (0.9f * v0_1);
    }
    if (mpCnsEdit[124] != nullptr) {
        mpCnsEdit[124]->mTrans.y = mpCnsEdit[124]->mTrans.y + (-0.14f * v0_2);
        mpCnsEdit[124]->mTrans.z = mpCnsEdit[124]->mTrans.z + (0.2f * v0_1);
    }
    if (mpCnsEdit[125] != nullptr) {
        mpCnsEdit[125]->mTrans.y = mpCnsEdit[125]->mTrans.y + (-0.14f * v0_2);
        mpCnsEdit[125]->mTrans.z = mpCnsEdit[125]->mTrans.z + (0.2f * v0_1);
    }
    if (mpCnsEdit[126] != nullptr) {
        mpCnsEdit[126]->mTrans.y = mpCnsEdit[126]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[126]->mTrans.z = mpCnsEdit[126]->mTrans.z + (0.9f * v0_1);
    }
    if (mpCnsEdit[127] != nullptr) {
        mpCnsEdit[127]->mTrans.y = mpCnsEdit[127]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[127]->mTrans.z = mpCnsEdit[127]->mTrans.z + (0.9f * v0_1);
    }
    if (mpCnsEdit[128] != nullptr) {
        mpCnsEdit[128]->mTrans.y = mpCnsEdit[128]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[128]->mTrans.z = mpCnsEdit[128]->mTrans.z + (0.7f * v0_1);
    }
    if (mpCnsEdit[129] != nullptr) {
        mpCnsEdit[129]->mTrans.y = mpCnsEdit[129]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[129]->mTrans.z = mpCnsEdit[129]->mTrans.z + (0.7f * v0_1);
    }
    if (mpCnsEdit[131] != nullptr) {
        mpCnsEdit[131]->mTrans.y = mpCnsEdit[131]->mTrans.y + (-2.28f * v0_4);
        mpCnsEdit[131]->mTrans.z = mpCnsEdit[131]->mTrans.z + (1.36f * v0_4);
        mpCnsEdit[131]->mScl.x = mpCnsEdit[131]->mScl.x + (0.67f * v0_3);
    }
    if (mpCnsEdit[132] != nullptr) {
        mpCnsEdit[132]->mTrans.y = mpCnsEdit[132]->mTrans.y + (-1.08f * v0_2);
        mpCnsEdit[132]->mTrans.z = mpCnsEdit[132]->mTrans.z + (1.25f * v0_1);
    }
}

__attribute__((weak)) void cpCharacterEdit::calcMe() {
    DDON_STUB("cpCharacterEdit::calcMe")
    /* stub */
}

void cpCharacterEdit::calcMimi() {
    // Approximate from the ELF
    cEditParam& EditParam = *mpResource->mpEditParam;
    f32 Ookisa = EditParam.mMimiookisa.mValue;
    f32 Muki = EditParam.mMimimuki.mValue;
    f32 Elf = EditParam.mElfmimi.mValue;
    uCnsEdit* t0 = mpCnsEdit[112];
    if (t0 != nullptr) {
        t0->mQuat.w = _FSin(0.5f * (0.017453294f * (Muki * 35.0f)), 1u, 0);
        float t1 = _FSin(0.5f * (0.017453294f * (Muki * 35.0f)), 0u, 0);
        t0->mQuat.x = MtVector3::AxisY.x * t1;
        t0->mQuat.y = MtVector3::AxisY.y * t1;
        t0->mQuat.z = MtVector3::AxisY.z * t1;
        t0->mScl.x = t0->mScl.x + (Ookisa * 0.3f);
        t0->mScl.y = t0->mScl.y + (Ookisa * 0.3f);
        t0->mScl.z = t0->mScl.z + (Ookisa * 0.3f);
        uCnsEdit* t2 = mpCnsEdit[113];
        if (t2 != nullptr) {
            t2->mQuat.w = _FSin(0.5f * (0.017453294f * (Muki * -35.0f)), 1u, 0);
            float t3 = _FSin(0.5f * (0.017453294f * (Muki * -35.0f)), 0u, 0);
            t2->mQuat.x = MtVector3::AxisY.x * t3;
            t2->mQuat.y = MtVector3::AxisY.y * t3;
            t2->mQuat.z = MtVector3::AxisY.z * t3;
            t2->mScl.x = t2->mScl.x + (Ookisa * 0.3f);
            t2->mScl.y = t2->mScl.y + (Ookisa * 0.3f);
            t2->mScl.z = t2->mScl.z + (Ookisa * 0.3f);
            if (mpCnsEdit[114] != nullptr) {
                mpCnsEdit[114]->mTrans.x = mpCnsEdit[114]->mTrans.x + (Elf * -3.05f);
                mpCnsEdit[114]->mTrans.y = mpCnsEdit[114]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[114]->mTrans.z = mpCnsEdit[114]->mTrans.z + (Elf * -3.98f);
            }
            if (mpCnsEdit[115] != nullptr) {
                mpCnsEdit[115]->mTrans.x = mpCnsEdit[115]->mTrans.x + (Elf * 3.05f);
                mpCnsEdit[115]->mTrans.y = mpCnsEdit[115]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[115]->mTrans.z = mpCnsEdit[115]->mTrans.z + (Elf * -3.98f);
            }
        } else {
            if (mpCnsEdit[114] != nullptr) {
                mpCnsEdit[114]->mTrans.x = mpCnsEdit[114]->mTrans.x + (Elf * -3.05f);
                mpCnsEdit[114]->mTrans.y = mpCnsEdit[114]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[114]->mTrans.z = mpCnsEdit[114]->mTrans.z + (Elf * -3.98f);
            }
            if (mpCnsEdit[115] != nullptr) {
                mpCnsEdit[115]->mTrans.x = mpCnsEdit[115]->mTrans.x + (Elf * 3.05f);
                mpCnsEdit[115]->mTrans.y = mpCnsEdit[115]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[115]->mTrans.z = mpCnsEdit[115]->mTrans.z + (Elf * -3.98f);
            }
        }
    } else {
        uCnsEdit* t2 = mpCnsEdit[113];
        if (t2 != nullptr) {
            t2->mQuat.w = _FSin(0.5f * (0.017453294f * (Muki * -35.0f)), 1u, 0);
            float t3 = _FSin(0.5f * (0.017453294f * (Muki * -35.0f)), 0u, 0);
            t2->mQuat.x = MtVector3::AxisY.x * t3;
            t2->mQuat.y = MtVector3::AxisY.y * t3;
            t2->mQuat.z = MtVector3::AxisY.z * t3;
            t2->mScl.x = t2->mScl.x + (Ookisa * 0.3f);
            t2->mScl.y = t2->mScl.y + (Ookisa * 0.3f);
            t2->mScl.z = t2->mScl.z + (Ookisa * 0.3f);
            if (mpCnsEdit[114] != nullptr) {
                mpCnsEdit[114]->mTrans.x = mpCnsEdit[114]->mTrans.x + (Elf * -3.05f);
                mpCnsEdit[114]->mTrans.y = mpCnsEdit[114]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[114]->mTrans.z = mpCnsEdit[114]->mTrans.z + (Elf * -3.98f);
            }
            if (mpCnsEdit[115] != nullptr) {
                mpCnsEdit[115]->mTrans.x = mpCnsEdit[115]->mTrans.x + (Elf * 3.05f);
                mpCnsEdit[115]->mTrans.y = mpCnsEdit[115]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[115]->mTrans.z = mpCnsEdit[115]->mTrans.z + (Elf * -3.98f);
            }
        } else {
            if (mpCnsEdit[114] != nullptr) {
                mpCnsEdit[114]->mTrans.x = mpCnsEdit[114]->mTrans.x + (Elf * -3.05f);
                mpCnsEdit[114]->mTrans.y = mpCnsEdit[114]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[114]->mTrans.z = mpCnsEdit[114]->mTrans.z + (Elf * -3.98f);
            }
            if (mpCnsEdit[115] != nullptr) {
                mpCnsEdit[115]->mTrans.x = mpCnsEdit[115]->mTrans.x + (Elf * 3.05f);
                mpCnsEdit[115]->mTrans.y = mpCnsEdit[115]->mTrans.y + (Elf * 2.83f);
                mpCnsEdit[115]->mTrans.z = mpCnsEdit[115]->mTrans.z + (Elf * -3.98f);
            }
        }
    }
}

void cpCharacterEdit::calcUehoho() {
    cEditParam& EditParam = *mpResource->mpEditParam;
    f32 Ryou = EditParam.mHohoboneryou.mValue;
    f32 Jyouge = EditParam.mHohobonejyouge.mValue;
    if (mpCnsEdit[92] != nullptr) {
        mpCnsEdit[92]->mTrans.x = mpCnsEdit[92]->mTrans.x + (Ryou * -2.71f);
        mpCnsEdit[92]->mTrans.y = mpCnsEdit[92]->mTrans.y + (Jyouge * -1.24f);
        mpCnsEdit[92]->mTrans.z = mpCnsEdit[92]->mTrans.z + (Ryou * 1.22f);
    }
    if (mpCnsEdit[93] != nullptr) {
        mpCnsEdit[93]->mTrans.x = mpCnsEdit[93]->mTrans.x + (Ryou * 2.71f);
        mpCnsEdit[93]->mTrans.y = mpCnsEdit[93]->mTrans.y + (Jyouge * -1.24f);
        mpCnsEdit[93]->mTrans.z = mpCnsEdit[93]->mTrans.z + (Ryou * 1.22f);
    }
    if (mpCnsEdit[124] != nullptr) {
        mpCnsEdit[124]->mTrans.y = mpCnsEdit[124]->mTrans.y + (Jyouge * -0.556f);
        mpCnsEdit[124]->mTrans.z = mpCnsEdit[124]->mTrans.z + (Ryou * 0.39f);
    }
    if (mpCnsEdit[125] == nullptr) {
        return;
    }
    mpCnsEdit[125]->mTrans.y = mpCnsEdit[125]->mTrans.y + (Jyouge * -0.556f);
    mpCnsEdit[125]->mTrans.z = mpCnsEdit[125]->mTrans.z + (Ryou * 0.39f);
}

void cpCharacterEdit::calcShitahoho() {
    cEditParam& EditParam = *mpResource->mpEditParam;
    f32 Niku = EditParam.mHohoniku.mValue;
    f32 Jyouge = EditParam.mErahonejyouge.mValue;
    f32 haba = EditParam.mErahonehaba.mValue;
    if (mpCnsEdit[126] != nullptr) {
        mpCnsEdit[126]->mTrans.x = mpCnsEdit[126]->mTrans.x + (Niku * -0.6f);
        mpCnsEdit[126]->mTrans.y = (mpCnsEdit[126]->mTrans.y + (Niku * -0.24f)) + (Jyouge * -0.4f);
        mpCnsEdit[126]->mTrans.z = mpCnsEdit[126]->mTrans.z + (Niku + Niku);
    }
    if (mpCnsEdit[127] != nullptr) {
        mpCnsEdit[127]->mTrans.x = mpCnsEdit[127]->mTrans.x + (Niku * 0.6f);
        mpCnsEdit[127]->mTrans.y = (mpCnsEdit[127]->mTrans.y + (Niku * -0.24f)) + (Jyouge * -0.4f);
        mpCnsEdit[127]->mTrans.z = mpCnsEdit[127]->mTrans.z + (Niku + Niku);
    }
    if (mpCnsEdit[128] != nullptr) {
        mpCnsEdit[128]->mTrans.x = mpCnsEdit[128]->mTrans.x + (Niku * -3.17f);
        mpCnsEdit[128]->mTrans.y = (mpCnsEdit[128]->mTrans.y + (Niku * -1.95f)) + (Jyouge * -0.4f);
        mpCnsEdit[128]->mTrans.z = mpCnsEdit[128]->mTrans.z + (Niku * 1.8f);
    }
    if (mpCnsEdit[129] != nullptr) {
        mpCnsEdit[129]->mTrans.x = mpCnsEdit[129]->mTrans.x + (Niku * 3.17f);
        mpCnsEdit[129]->mTrans.y = (mpCnsEdit[129]->mTrans.y + (Niku * -1.95f)) + (Jyouge * -0.4f);
        mpCnsEdit[129]->mTrans.z = mpCnsEdit[129]->mTrans.z + (Niku * 1.8f);
    }
    if (mpCnsEdit[130] == nullptr) {
        return;
    }
    mpCnsEdit[130]->mTrans.y = mpCnsEdit[130]->mTrans.y + (Jyouge * -2.85f);
    mpCnsEdit[130]->mScl.x = mpCnsEdit[130]->mScl.x + (haba * 0.4f);
}

__attribute__((weak)) void cpCharacterEdit::calcHana() {
    DDON_STUB("cpCharacterEdit::calcHana")
    /* stub */
}

void cpCharacterEdit::calcKuchi() {
    // Approximate from the ELF
    f32 v0_1 = mpResource->mpEditParam->mKuchihaba.mValue;
    f32 v0_2 = mpResource->mpEditParam->mKuchiatsusa.mValue;
    if (mpCnsEdit[96] != nullptr) {
        mpCnsEdit[96]->mTrans.x = mpCnsEdit[96]->mTrans.x + (v0_1 * -0.54f);
    }
    if (mpCnsEdit[97] != nullptr) {
        mpCnsEdit[97]->mScl.x = mpCnsEdit[97]->mScl.x + (0.32f * v0_1);
    }
    if (mpCnsEdit[98] != nullptr) {
        mpCnsEdit[98]->mTrans.x = mpCnsEdit[98]->mTrans.x + (0.54f * v0_1);
    }
    if (mpCnsEdit[99] != nullptr) {
        mpCnsEdit[99]->mTrans.y = mpCnsEdit[99]->mTrans.y + (0.48f * v0_2);
    }
    if (mpCnsEdit[100] != nullptr) {
        mpCnsEdit[100]->mTrans.y = mpCnsEdit[100]->mTrans.y + (0.48f * v0_2);
        mpCnsEdit[100]->mScl.x = mpCnsEdit[100]->mScl.x + (0.32f * v0_1);
    }
    if (mpCnsEdit[101] != nullptr) {
        mpCnsEdit[101]->mTrans.y = mpCnsEdit[101]->mTrans.y + (0.48f * v0_2);
    }
    if (mpCnsEdit[102] != nullptr) {
        mpCnsEdit[102]->mTrans.x = mpCnsEdit[102]->mTrans.x + (-0.78f * v0_1);
    }
    if (mpCnsEdit[103] != nullptr) {
        mpCnsEdit[103]->mTrans.x = mpCnsEdit[103]->mTrans.x + (0.78f * v0_1);
    }
    if (mpCnsEdit[104] != nullptr) {
        mpCnsEdit[104]->mTrans.x = mpCnsEdit[104]->mTrans.x + (-0.27f * v0_1);
    }
    if (mpCnsEdit[105] != nullptr) {
        mpCnsEdit[105]->mScl.x = mpCnsEdit[105]->mScl.x + (0.28f * v0_1);
    }
    if (mpCnsEdit[106] != nullptr) {
        mpCnsEdit[106]->mTrans.x = mpCnsEdit[106]->mTrans.x + (0.27f * v0_1);
    }
    if (mpCnsEdit[107] != nullptr) {
        mpCnsEdit[107]->mTrans.y = mpCnsEdit[107]->mTrans.y + (-0.57f * v0_2);
    }
    if (mpCnsEdit[108] != nullptr) {
        mpCnsEdit[108]->mTrans.y = mpCnsEdit[108]->mTrans.y + (-0.57f * v0_2);
        mpCnsEdit[108]->mScl.x = mpCnsEdit[108]->mScl.x + (0.28f * v0_1);
    }
    if (mpCnsEdit[109] != nullptr) {
        mpCnsEdit[109]->mTrans.y = mpCnsEdit[109]->mTrans.y + (-0.57f * v0_2);
    }
    if (mpCnsEdit[126] != nullptr) {
        mpCnsEdit[126]->mTrans.x = mpCnsEdit[126]->mTrans.x + (-0.45f * v0_1);
    }
    if (mpCnsEdit[127] != nullptr) {
        mpCnsEdit[127]->mTrans.x = mpCnsEdit[127]->mTrans.x + (0.45f * v0_1);
    }
    if (mpCnsEdit[132] != nullptr) {
        mpCnsEdit[132]->mScl.x = mpCnsEdit[132]->mScl.x + (0.16f * v0_1);
    }
    if (mpCnsEdit[133] != nullptr) {
        mpCnsEdit[133]->mScl.x = mpCnsEdit[133]->mScl.x + (0.11f * v0_1);
    }
}

__attribute__((weak)) void cpCharacterEdit::calcMaterial() {
    DDON_STUB("cpCharacterEdit::calcMaterial")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::getMuscle(u32 MuscleConstIdx, MtVector3& fat, MtVector3& muscle) {
    DDON_STUB("cpCharacterEdit::getMuscle")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::adjustCOG(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustCOG")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::adjustBody(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustBody")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::adjustWeaponNull(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustWeaponNull")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::adjustFacial(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustFacial")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::updateFatAdjust(uModel* pModel) {
    DDON_STUB("cpCharacterEdit::updateFatAdjust")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::createConstraint() {
    DDON_STUB("cpCharacterEdit::createConstraint")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::removeConstraint() {
    DDON_STUB("cpCharacterEdit::removeConstraint")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::requestArcLoad(u32 type) {
    DDON_STUB("cpCharacterEdit::requestArcLoad")
    /* stub */
}

void cpCharacterEdit::waitArcLoad() {
    // Approximate from the ELF
    for (u32 i = 0; i != 9; i = i + 1u) {
        if (mArcLoadReq[i]) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket[i])) {
                mArcLoadReq[i] = false;
                mIsArcReady[i] = true;
                switch (i) {
                    case 0:
                    {
                        setupHair();
                        break;
                    }
                    case 1:
                    {
                        setupBeard();
                        break;
                    }
                    case 2:
                    {
                        setupEyebrow();
                        break;
                    }
                    case 3:
                    {
                        setupMakeup();
                        break;
                    }
                    case 4:
                    {
                        setupScar();
                        break;
                    }
                    case 5:
                    {
                        setupEyePreset();
                        break;
                    }
                    case 6:
                    {
                        setupNosePreset();
                        break;
                    }
                    case 7:
                    {
                        setupMouthPreset();
                        break;
                    }
                    case 8:
                    {
                        setupVoice();
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool cpCharacterEdit::setupHair() {
    DDON_STUB("cpCharacterEdit::setupHair")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupBeard() {
    DDON_STUB("cpCharacterEdit::setupBeard")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupEyePreset() {
    DDON_STUB("cpCharacterEdit::setupEyePreset")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupNosePreset() {
    DDON_STUB("cpCharacterEdit::setupNosePreset")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupMouthPreset() {
    DDON_STUB("cpCharacterEdit::setupMouthPreset")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupEyebrow() {
    DDON_STUB("cpCharacterEdit::setupEyebrow")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupMakeup() {
    DDON_STUB("cpCharacterEdit::setupMakeup")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupScar() {
    DDON_STUB("cpCharacterEdit::setupScar")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupVoice() {
    DDON_STUB("cpCharacterEdit::setupVoice")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupBakeingEyePreset() {
    DDON_STUB("cpCharacterEdit::setupBakeingEyePreset")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupBakeingNosePreset() {
    DDON_STUB("cpCharacterEdit::setupBakeingNosePreset")
    return {};
}

__attribute__((weak)) bool cpCharacterEdit::setupBakeingMouthPreset() {
    DDON_STUB("cpCharacterEdit::setupBakeingMouthPreset")
    return {};
}

inline cpCharacterEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCharacterEdit::MyDTI cpCharacterEdit::DTI("cpCharacterEdit", &::cpComponent::DTI, 1680ul, 0u, 0u);

__attribute__((weak)) MtObject* cpCharacterEdit::MyDTI::newInstance() const {
    DDON_STUB("cpCharacterEdit::MyDTI::newInstance")
    return nullptr;
}

