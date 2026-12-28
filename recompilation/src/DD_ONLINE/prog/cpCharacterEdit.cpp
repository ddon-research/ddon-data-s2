// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cpCharacterEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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
#include "nCharacterEdit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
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

inline cpCharacterEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCharacterEdit::MyDTI cpCharacterEdit::DTI("cpCharacterEdit", &::cpComponent::DTI, 1680ul, 0u, 0u);

MtObject* cpCharacterEdit::MyDTI::newInstance() const {
    return new (16u) cpCharacterEdit;
}

void* cpCharacterEdit::operator new(size_t sz, u32 align) {
    return cpCharacterEdit::getAllocator()->memAlloc(sz, align, cpCharacterEdit::DTI.getID());
}

cpCharacterEdit::cpCharacterEdit() {
    mpBodyModel = nullptr;
    mpMakeupModel = nullptr;
    mpHairModel = nullptr;
    mpBeardModel = nullptr;
    mpResource = nullptr;
    mpMuscleConstRes = nullptr;
    mpOrgJointPresetRes = nullptr;
    memset(mpFacialEditJointPreset, 0, sizeof(mpFacialEditJointPreset));
    memset(mpColorDef, 0, sizeof(mpColorDef));
    mpEquip = nullptr;
    memset(mpCnsEdit, 0, sizeof(mpCnsEdit));
    memset(mpCnsScaleFix, 0, sizeof(mpCnsScaleFix));
    mSleep = false;
    mSleepRno = 0u;
    mSleepTimer = 0u;
    mHeightScale = 1.0f;
    mHeadScale = 1.0f;
    mFlag = 0u;
    mpEyebrowTex = nullptr;
    mpMakeupTex = nullptr;
    mpScarTex = nullptr;
    mpVoice = nullptr;
    mpVoiceStream = nullptr;
    for (u32 i = 0; i < ARC_NUM; i++) {
        mArcTicket[i] = sArchiveManager::INVALID_TICKET;
        mArcLoadReq[i] = false;
        mIsArcReady[i] = false;
        mRequestedNo[i] = 0u;
    }
    mLoadMode = 0x80u;
    mIsBaking = false;
    mpJobFatAdjust = nullptr;
    mpCustomFatAdjust = nullptr;
    mpEventFatAdjust = nullptr;
    mFatAdjust = MtVector3::Zero;
    mFatAdjustTrans = MtVector3::Zero;
    mFatAdjustBlend = 0.0f;
    mThreshold = 0.0f;
    mUpdateBodyReq = false;
    mUpdateHairReq = false;
    mUpdateBeardReq = false;
    mUpdateEyePresetReq = false;
    mUpdateNosePresetReq = false;
    mUpdateMouthPresetReq = false;
    mUpdateEyebrowReq = false;
    mUpdateMakeupReq = false;
    mUpdateScarReq = false;
    mUpdateVoiceReq = false;
    mUpdateAllReq = false;
    mIsmNeedUpdateMatrixRetry = false;
}

__attribute__((noinline)) cpCharacterEdit::~cpCharacterEdit() {
    DDON_STUB("cpCharacterEdit::~cpCharacterEdit")
    /* stub */
}

void cpCharacterEdit::removeConstraint() {
    for (s32 i = 0; i < 134; i++) {
        if (mpCnsEdit[i] != nullptr) {
            mpCnsEdit[i]->remove();
            if (mpCnsEdit[i] != nullptr) {
                delete mpCnsEdit[i];
                mpCnsEdit[i] = nullptr;
            }
        }
    }
    for (s32 i = 0; i < 12; i++) {
        if (mpCnsScaleFix[i] != nullptr) {
            mpCnsScaleFix[i]->remove();
            if (mpCnsScaleFix[i] != nullptr) {
                delete mpCnsScaleFix[i];
                mpCnsScaleFix[i] = nullptr;
            }
        }
    }
}

void cpCharacterEdit::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpBodyModel = static_cast<uModel*>(pOwner);
}

void cpCharacterEdit::setResource(rCharacterEdit* pRes) {
    if (pRes == mpResource) {
        return;
    } else {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        if ((mFlag & 1u) != 0) {
            if (pRes == nullptr) {
                return;
            }
        }
        mpResource = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
        }
        return;
    }
}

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

void cpCharacterEdit::setup() {
    this->cpComponent::setup();
    const MtDTI& t0 = mpBodyModel->getDTI();
    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpBodyModel);
            if (pDDOModel != nullptr) {
                pDDOModel->mMayaScale = true;
                pDDOModel->mForceScale = true;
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

__attribute__((weak)) void cpCharacterEdit::createConstraint() {
    DDON_STUB("cpCharacterEdit::createConstraint")
    /* stub */
}

void cpCharacterEdit::adjustCOG(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    MtVector3 pos;
    pos.x = pJnt->mTrans.x * pCnsEdit->mTrans.x;
    pos.y = pJnt->mTrans.y * pCnsEdit->mTrans.y;
    pos.z = pJnt->mTrans.z * pCnsEdit->mTrans.z;
    pos = pos.transformCoord(pModel->getWorldMatrix(-1));
    pJnt->mWmat.m[3] = MtVector4(pos, 1.0f);
}

__attribute__((weak)) void cpCharacterEdit::adjustWeaponNull(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustWeaponNull")
    /* stub */
}

__attribute__((weak)) void cpCharacterEdit::adjustBody(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    DDON_STUB("cpCharacterEdit::adjustBody")
    /* stub */
}

void cpCharacterEdit::adjustFacial(uModel::Joint* pJnt, uModel* pModel, uCnsEdit* pCnsEdit) {
    u32 ParentIndex = pJnt->getParentIndex();
    MtMatrix PMat;
    PMat.identity();
    if (ParentIndex != 0xff) {
        uModel::Joint* pParentJnt = pModel->getJointFromIndex(ParentIndex);
        if (pParentJnt != nullptr) {
            PMat = pParentJnt->mWmat;
        }
    }
    
    MtVector3 trans = pJnt->mTrans - pCnsEdit->mOrgTrans;
    trans.x = trans.x + pCnsEdit->mTrans.x + pCnsEdit->mPresetTrans.x;
    trans.y = trans.y * pCnsEdit->mEyeAnimScaleY + pCnsEdit->mTrans.y + pCnsEdit->mPresetTrans.y;
    trans.z = trans.z + pCnsEdit->mTrans.z + pCnsEdit->mPresetTrans.z;
    
    MtVector3 scale = (pJnt->mScale - pCnsEdit->mOrgScl + pCnsEdit->mScl + pCnsEdit->mPresetScl) * mHeadScale;
    
    MtQuaternion quat = pCnsEdit->mPresetQuat * (pCnsEdit->mQuat * (pCnsEdit->mOrgQuat.inverse() * pJnt->mQuat));
    
    if (pJnt->getNo() == 106) {
        uCnsEdit* pBodyChin106 = mpCnsEdit[31];
        if (pBodyChin106 != nullptr) {
            scale.x *= pBodyChin106->mScl.x;
            scale.y *= pBodyChin106->mScl.y;
            scale.z *= pBodyChin106->mScl.z;
    
            trans.x += pBodyChin106->mTrans.x;
            trans.y = pBodyChin106->mTrans.y;
            trans.z += pBodyChin106->mTrans.z;
        }
    }
    
    MtMatrix wmat;
    wmat.setRotateQuaternion(quat);
    wmat = wmat * PMat;
    wmat.m[0].setLength(scale.x);
    wmat.m[1].setLength(scale.y);
    wmat.m[2].setLength(scale.z);
    wmat.m[3] = MtVector4(trans.transformCoord(PMat), 1.0f);
    pJnt->mWmat = wmat;
}

__attribute__((weak)) void cpCharacterEdit::move() {
    DDON_STUB("cpCharacterEdit::move")
    /* stub */
}

void cpCharacterEdit::updateAll() {
    if (mIsBaking) {
        if (mpBodyModel != nullptr) {
            rCharacterEdit* p_edit_res = mpResource;
            if (p_edit_res != nullptr) {
                cEditParam* p_edit_param = p_edit_res->mpEditParam;
                if (p_edit_param != nullptr) {
                    if (mIsArcReady[5]) {
                        if (!mIsArcReady[6]) {
                            if (findPresetPalette(static_cast<u32>(p_edit_param->mNosePresetNo), "character_edit_common", "RES_ID_PRESET_NOSE_EDT_PSET_PAL")) {
                                mRequestedNo[6] = static_cast<unsigned int>(p_edit_param->mNosePresetNo);
                                if (setupBakeingNosePreset()) {
                                    mIsArcReady[6] = true;
                                }
                            }
                        }
                    } else {
                        if (!findPresetPalette(static_cast<u32>(p_edit_param->mEyePresetNo), "character_edit_common", "RES_ID_PRESET_EYE_EDT_PSET_PAL")) {
                            if (!mIsArcReady[6]) {
                                if (findPresetPalette(static_cast<u32>(p_edit_param->mNosePresetNo), "character_edit_common", "RES_ID_PRESET_NOSE_EDT_PSET_PAL")) {
                                    mRequestedNo[6] = static_cast<unsigned int>(p_edit_param->mNosePresetNo);
                                    if (setupBakeingNosePreset()) {
                                        mIsArcReady[6] = true;
                                    }
                                }
                            }
                        } else {
                            mRequestedNo[5] = static_cast<unsigned int>(p_edit_param->mEyePresetNo);
                            if (!setupBakeingEyePreset()) {
                                if (!mIsArcReady[6]) {
                                    if (findPresetPalette(static_cast<u32>(p_edit_param->mNosePresetNo), "character_edit_common", "RES_ID_PRESET_NOSE_EDT_PSET_PAL")) {
                                        mRequestedNo[6] = static_cast<unsigned int>(p_edit_param->mNosePresetNo);
                                        if (setupBakeingNosePreset()) {
                                            mIsArcReady[6] = true;
                                        }
                                    }
                                }
                            } else {
                                mIsArcReady[5] = true;
                                if (!mIsArcReady[6]) {
                                    if (findPresetPalette(static_cast<u32>(p_edit_param->mNosePresetNo), "character_edit_common", "RES_ID_PRESET_NOSE_EDT_PSET_PAL")) {
                                        mRequestedNo[6] = static_cast<unsigned int>(p_edit_param->mNosePresetNo);
                                        if (setupBakeingNosePreset()) {
                                            mIsArcReady[6] = true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (!mIsArcReady[7]) {
                        if (findPresetPalette(static_cast<u32>(p_edit_param->mMouthPresetNo), "character_edit_common", "RES_ID_PRESET_MOUTH_EDT_PSET_PAL")) {
                            mRequestedNo[7] = static_cast<unsigned int>(p_edit_param->mMouthPresetNo);
                            if (setupBakeingMouthPreset()) {
                                mIsArcReady[7] = true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        requestArcLoad(5u);
        requestArcLoad(6u);
        requestArcLoad(7u);
        updateUnderwear();
        requestArcLoad(0u);
        requestArcLoad(1u);
        requestArcLoad(2u);
        requestArcLoad(3u);
        requestArcLoad(4u);
        requestArcLoad(8u);
    }
}

void cpCharacterEdit::updateBody(bool generate_body) {
    if (mpBodyModel == nullptr) {
        return;
    }
    rCharacterEdit* pEditRes = getResource();
    if (pEditRes == nullptr) {
        return;
    }
    pEditRes->addRef();
    cResource* pRes;
    MtStringEx<64> search_id;
    if (generate_body) {
        removeConstraint();
        u32 ModelID;
        if (pEditRes->mpEditParam->mBodyType == nCharacterEdit::FEMALE) {
            ModelID = rArchiveListArray::convSearchId("RES_ID_PL000000_01_MOD");
        } else {
            ModelID = rArchiveListArray::convSearchId("RES_ID_PL000000_00_MOD");
        }
        pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("Human"), ModelID, 1, false);
        if (pRes != nullptr) {
            mpBodyModel->setModel(static_cast<rModel*>(pRes));
            pRes->release();
            setResource(pEditRes);
            mSleep = false;
            mSleepRno = 0;
        }
        if (!mIsBaking && pEditRes->mpEditParam->mBodyType == nCharacterEdit::FEMALE) {
            cpTinyChain* pTinyChain = nullptr;
            if (mpBodyModel->isKindOf(uCharacter::DTI)) {
                uCharacter* pModel = static_cast<uCharacter*>(mpBodyModel);
                if (pModel != nullptr) {
                    pTinyChain = pModel->getCpTinyChain();
                }
            } else if (mpBodyModel->isKindOf(uMockUpModel::DTI)) {
                uMockUpModel* pModel = static_cast<uMockUpModel*>(mpBodyModel);
                if (pModel != nullptr) {
                    pTinyChain = pModel->mpTinyChain;
                }
            } else if (mpBodyModel->isKindOf(uDDOActorModelPl::DTI)) {
                uDDOActorModelPl* pModel = static_cast<uDDOActorModelPl*>(mpBodyModel);
                if (pModel != nullptr) {
                    pTinyChain = pModel->mpTinyChain;
                }
            }
            if (pTinyChain != nullptr) {
                rCnsTinyChain* pTinyChainRes = static_cast<rCnsTinyChain*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_PL000000_01_CTC", 1, false));
                if (pTinyChainRes != nullptr) {
                    pTinyChain->setCnsTinyChain(mpBodyModel, pTinyChainRes);
                    pTinyChain->setActive(true);
                    pTinyChainRes->release();
                }
            }
        }
        createConstraint();
    }
    pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_COLOR_SKIN_EDT_COLOR_DEF", 1, false);
    setColorDef(static_cast<rCharacterEditColorDef*>(pRes), 0);
    if (pRes != nullptr) { pRes->release(); }
    pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_COLOR_HAIR_EDT_COLOR_DEF", 1, false);
    setColorDef(static_cast<rCharacterEditColorDef*>(pRes), 1);
    if (pRes != nullptr) { pRes->release(); }
    pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_COLOR_MAKEUP_EDT_COLOR_DEF", 1, false);
    setColorDef(static_cast<rCharacterEditColorDef*>(pRes), 2);
    if (pRes != nullptr) { pRes->release(); }
    getResource()->mpEditParam->copyConstValue(pEditRes->mpEditParam->mBodyType);
    if (pEditRes->mpEditParam->mBodyType == 0) {
        pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_HUMAN_M_MUSCLE_EDT_MUSCLE", 1, false);
    } else {
        pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_HUMAN_F_MUSCLE_EDT_MUSCLE", 1, false);
    }
    setMuscleConstRes(static_cast<rCharacterEditMuscle*>(pRes));
    if (pRes != nullptr) { pRes->release(); }
    pRes = sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_FACIAL_NORMAL_JOINT_FEDT_JNTPRESET", 1, false);
    setOrgJointPresetRes(static_cast<rFacialEditJointPreset*>(pRes));
    if (pRes != nullptr) { pRes->release(); }
    updateAll();
    pEditRes->release();
}

__attribute__((weak)) void cpCharacterEdit::calcBodyEdit() {
    DDON_STUB("cpCharacterEdit::calcBodyEdit")
    /* stub */
}

void cpCharacterEdit::calcFacialEdit() {
    extern stFacialJntTbl EyePresetJntTbl[EYE_PRESET_NUM];
    extern stFacialJntTbl NosePresetJntTbl[NOSE_PRESET_NUM];
    extern stFacialJntTbl MouthPresetJntTbl[MOUTH_PRESET_NUM];
    
    if (mpBodyModel == nullptr) {
        return;
    }
    if (mpResource == nullptr) {
        return;
    }
    if (mpOrgJointPresetRes == nullptr) {
        return;
    }
    for (s32 i = 0; i < FACIAL_PARTS_PRESET_TYPE_NUM; ++i) {
        if (mpFacialEditJointPreset[i] == nullptr) {
            return;
        }
    }
    
    uCnsEdit* pCnsEdit;
    for (s32 i = 0; i < FACIAL_JOINT_NUM; ++i) {
        cFacialEditJointPreset* pPreset = mpOrgJointPresetRes->getData(i);
        pCnsEdit = mpCnsEdit[FACIAL_TOP + i];
        if (pCnsEdit != nullptr) {
            pCnsEdit->mOrgTrans = pPreset->mTrans;
            pCnsEdit->mOrgScl = pPreset->mScale;
            pCnsEdit->mOrgQuat = nDDOMath::calcQuaternionFromRotationXYZ(nDDOMath::deg2rad(pPreset->mRot));
    
            pCnsEdit->mPresetTrans = MtVector3::Zero;
            pCnsEdit->mPresetScl = MtVector3::Zero;
            pCnsEdit->mPresetQuat = MtQuaternion::Identity;
    
            pCnsEdit->mTrans = pPreset->mTrans;
            pCnsEdit->mScl = MtVector3::One;
            pCnsEdit->mQuat = MtQuaternion::Identity;
        }
    }
    
    for (s32 i = 0; i < EYE_PRESET_NUM; ++i) {
        cFacialEditJointPreset* pPreset = mpFacialEditJointPreset[FACIAL_PARTS_PRESET_TYPE_EYE]->getData(i);
        pCnsEdit = mpCnsEdit[EyePresetJntTbl[i].mCnsNo];
        if (pCnsEdit != nullptr) {
            pCnsEdit->mPresetTrans = pPreset->mTrans - pCnsEdit->mOrgTrans;
            pCnsEdit->mPresetScl = pPreset->mScale - pCnsEdit->mOrgScl;
            const MtQuaternion& presetRotation = nDDOMath::calcQuaternionFromRotationXYZ(nDDOMath::deg2rad(pPreset->mRot));
            pCnsEdit->mPresetQuat = pCnsEdit->mOrgQuat.inverse() * presetRotation;
        }
    }
    
    for (s32 i = 0; i < NOSE_PRESET_NUM; ++i) {
        cFacialEditJointPreset* pPreset = mpFacialEditJointPreset[FACIAL_PARTS_PRESET_TYPE_NOSE]->getData(i);
        pCnsEdit = mpCnsEdit[NosePresetJntTbl[i].mCnsNo];
        if (pCnsEdit != nullptr) {
            pCnsEdit->mPresetTrans = pPreset->mTrans - pCnsEdit->mOrgTrans;
            pCnsEdit->mPresetScl = pPreset->mScale - pCnsEdit->mOrgScl;
            const MtQuaternion& presetRotation = nDDOMath::calcQuaternionFromRotationXYZ(nDDOMath::deg2rad(pPreset->mRot));
            pCnsEdit->mPresetQuat = pCnsEdit->mOrgQuat.inverse() * presetRotation;
        }
    }
    
    for (s32 i = 0; i < MOUTH_PRESET_NUM; ++i) {
        cFacialEditJointPreset* pPreset = mpFacialEditJointPreset[FACIAL_PARTS_PRESET_TYPE_MOUTH]->getData(i);
        pCnsEdit = mpCnsEdit[MouthPresetJntTbl[i].mCnsNo];
        if (pCnsEdit != nullptr) {
            pCnsEdit->mPresetTrans = pPreset->mTrans - pCnsEdit->mOrgTrans;
            pCnsEdit->mPresetScl = pPreset->mScale - pCnsEdit->mOrgScl;
            const MtQuaternion& presetRotation = nDDOMath::calcQuaternionFromRotationXYZ(nDDOMath::deg2rad(pPreset->mRot));
            pCnsEdit->mPresetQuat = pCnsEdit->mOrgQuat.inverse() * presetRotation;
        }
    }
    
    calcHitai();
    calcMemoto();
    calcHoho();
    calcMe();
    calcMayu();
    calcMimi();
    calcMiken();
    calcUehoho();
    calcShitahoho();
    calcHana();
    calcKuchi();
    calcMaterial();
    
    calcEyeScale(EYE_089, EYE_089, EYE_ORG_089, EYE_093, EYE_ORG_093);
    calcEyeScale(EYE_090, EYE_090, EYE_ORG_090, EYE_092, EYE_ORG_092);
    calcEyeScale(EYE_092, EYE_090, EYE_ORG_090, EYE_092, EYE_ORG_092);
    calcEyeScale(EYE_093, EYE_089, EYE_ORG_089, EYE_093, EYE_ORG_093);
    
    calcEyeScale(EYE_096, EYE_096, EYE_ORG_096, EYE_100, EYE_ORG_100);
    calcEyeScale(EYE_097, EYE_097, EYE_ORG_097, EYE_099, EYE_ORG_099);
    calcEyeScale(EYE_099, EYE_097, EYE_ORG_097, EYE_099, EYE_ORG_099);
    calcEyeScale(EYE_100, EYE_096, EYE_ORG_096, EYE_100, EYE_ORG_100);
}

bool cpCharacterEdit::isLoading() {
    for (u32 i = 0; i < ARC_NUM; i++) {
        if (mArcLoadReq[i]) {
            return true;
        }
    }
    return false;
}

void cpCharacterEdit::waitArcLoad() {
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

__attribute__((weak)) void cpCharacterEdit::updateFatAdjust(uModel* pModel) {
    DDON_STUB("cpCharacterEdit::updateFatAdjust")
    /* stub */
}

void cpCharacterEdit::updatePtr() {
    cpComponent::updatePtr();
    if (mpBodyModel != nullptr) {
        if (!mpBodyModel->isEnable()) {
            mpBodyModel = nullptr;
        }
    }
    if (mpMakeupModel != nullptr) {
        if (!mpMakeupModel->isEnable()) {
            mpMakeupModel = nullptr;
        }
    }
    if (mpHairModel != nullptr) {
        if (!mpHairModel->isEnable()) {
            mpHairModel = nullptr;
        }
    }
    if (mpBeardModel != nullptr) {
        if (!mpBeardModel->isEnable()) {
            mpBeardModel = nullptr;
        }
    }
    for (s32 i = 0; i < 134; i++) {
        if (mpCnsEdit[i] != nullptr) {
            if (!mpCnsEdit[i]->isEnable()) {
                mpCnsEdit[i] = nullptr;
            }
        }
    }
}

void cpCharacterEdit::getMuscle(u32 MuscleConstIdx, MtVector3& fat, MtVector3& muscle) {
    MtVector3 scl;
    fat = MtVector3::One;
    muscle = MtVector3::One;
    if (mpMuscleConstRes != nullptr) {
        cEditParam& p = *mpResource->mpEditParam;
        cCharacterEditMuscle* pMuscleParam = mpMuscleConstRes->getData(MuscleConstIdx);
        if (pMuscleParam != nullptr) {
            if (p.mFat.mValue > 0.0f) {
                fat = pMuscleParam->mFatP * p.mFat.mValue + MtVector3::One * (1.0f - p.mFat.mValue);
            } else {
                fat = pMuscleParam->mFatM * -p.mFat.mValue + MtVector3::One * (1.0f + p.mFat.mValue);
            }
            muscle = pMuscleParam->mMuscle * p.mMuscle.mValue + MtVector3::One * (1.0f - p.mMuscle.mValue);
        }
    }
}

void cpCharacterEdit::calcMemoto() {
    f32 v0_1 = mpResource->mpEditParam->mMimijyouge.mValue;
    f32 v0_2 = mpResource->mpEditParam->mKannkaku.mValue;
    f32 v0_4 = mpResource->mpEditParam->mMabisasijyouge.mValue;
    f32 v0_3;
    if (v0_4 > 0.0f) {
        v0_3 = -v0_4;
    } else {
        v0_3 = v0_4 * -0.5f;
    }
    if (mpCnsEdit[69] != nullptr) {
        mpCnsEdit[69]->mTrans.y = (mpCnsEdit[69]->mTrans.y + (0.6f * v0_1)) + (1.1f * v0_4);
        mpCnsEdit[69]->mTrans.z = mpCnsEdit[69]->mTrans.z + (1.45f * v0_3);
        mpCnsEdit[69]->mScl.x = mpCnsEdit[69]->mScl.x + (0.2f * v0_2);
    }
    if (mpCnsEdit[70] != nullptr) {
        mpCnsEdit[70]->mTrans.x = mpCnsEdit[70]->mTrans.x + (-0.5f * v0_2);
        mpCnsEdit[70]->mTrans.y = (mpCnsEdit[70]->mTrans.y + (0.6f * v0_1)) + (1.25f * v0_4);
        mpCnsEdit[70]->mTrans.z = mpCnsEdit[70]->mTrans.z + (1.2f * v0_3);
    }
    if (mpCnsEdit[71] != nullptr) {
        mpCnsEdit[71]->mTrans.x = mpCnsEdit[71]->mTrans.x + (-0.5f * v0_2);
        mpCnsEdit[71]->mTrans.y = v0_4 + (mpCnsEdit[71]->mTrans.y + (0.6f * v0_1));
        mpCnsEdit[71]->mTrans.z = mpCnsEdit[71]->mTrans.z + (0.0f * v0_3);
    }
    if (mpCnsEdit[72] != nullptr) {
        mpCnsEdit[72]->mTrans.x = mpCnsEdit[72]->mTrans.x + (-0.5f * v0_2);
        mpCnsEdit[72]->mTrans.y = (mpCnsEdit[72]->mTrans.y + (0.6f * v0_1)) + (0.8f * v0_4);
        mpCnsEdit[72]->mTrans.z = mpCnsEdit[72]->mTrans.z + (0.0f * v0_3);
    }
    if (mpCnsEdit[73] != nullptr) {
        mpCnsEdit[73]->mTrans.x = mpCnsEdit[73]->mTrans.x + (0.5f * v0_2);
        mpCnsEdit[73]->mTrans.y = (mpCnsEdit[73]->mTrans.y + (0.6f * v0_1)) + (1.25f * v0_4);
        mpCnsEdit[73]->mTrans.z = mpCnsEdit[73]->mTrans.z + (1.2f * v0_3);
    }
    if (mpCnsEdit[74] != nullptr) {
        mpCnsEdit[74]->mTrans.x = mpCnsEdit[74]->mTrans.x + (0.5f * v0_2);
        mpCnsEdit[74]->mTrans.y = v0_4 + (mpCnsEdit[74]->mTrans.y + (0.6f * v0_1));
        mpCnsEdit[74]->mTrans.z = mpCnsEdit[74]->mTrans.z + (0.0f * v0_3);
    }
    if (mpCnsEdit[75] != nullptr) {
        mpCnsEdit[75]->mTrans.x = mpCnsEdit[75]->mTrans.x + (0.5f * v0_2);
        mpCnsEdit[75]->mTrans.y = (mpCnsEdit[75]->mTrans.y + (0.6f * v0_1)) + (0.8f * v0_4);
        mpCnsEdit[75]->mTrans.z = mpCnsEdit[75]->mTrans.z + (0.0f * v0_3);
    }
    if (mpCnsEdit[76] != nullptr) {
        mpCnsEdit[76]->mTrans.x = mpCnsEdit[76]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[76]->mTrans.y = mpCnsEdit[76]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[77] != nullptr) {
        mpCnsEdit[77]->mTrans.x = mpCnsEdit[77]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[77]->mTrans.y = mpCnsEdit[77]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[78] != nullptr) {
        mpCnsEdit[78]->mTrans.x = mpCnsEdit[78]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[78]->mTrans.y = mpCnsEdit[78]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[79] != nullptr) {
        mpCnsEdit[79]->mTrans.x = mpCnsEdit[79]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[79]->mTrans.y = mpCnsEdit[79]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[80] != nullptr) {
        mpCnsEdit[80]->mTrans.x = mpCnsEdit[80]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[80]->mTrans.y = mpCnsEdit[80]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[81] != nullptr) {
        mpCnsEdit[81]->mTrans.x = mpCnsEdit[81]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[81]->mTrans.y = mpCnsEdit[81]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[82] != nullptr) {
        mpCnsEdit[82]->mTrans.x = mpCnsEdit[82]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[82]->mTrans.y = mpCnsEdit[82]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[83] != nullptr) {
        mpCnsEdit[83]->mTrans.x = mpCnsEdit[83]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[83]->mTrans.y = mpCnsEdit[83]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[84] != nullptr) {
        mpCnsEdit[84]->mTrans.x = mpCnsEdit[84]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[84]->mTrans.y = mpCnsEdit[84]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[85] != nullptr) {
        mpCnsEdit[85]->mTrans.x = mpCnsEdit[85]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[85]->mTrans.y = mpCnsEdit[85]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[86] != nullptr) {
        mpCnsEdit[86]->mTrans.x = mpCnsEdit[86]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[86]->mTrans.y = mpCnsEdit[86]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[87] != nullptr) {
        mpCnsEdit[87]->mTrans.x = mpCnsEdit[87]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[87]->mTrans.y = mpCnsEdit[87]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[88] != nullptr) {
        mpCnsEdit[88]->mTrans.x = mpCnsEdit[88]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[88]->mTrans.y = mpCnsEdit[88]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[89] != nullptr) {
        mpCnsEdit[89]->mTrans.x = mpCnsEdit[89]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[89]->mTrans.y = mpCnsEdit[89]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[92] != nullptr) {
        mpCnsEdit[92]->mTrans.x = mpCnsEdit[92]->mTrans.x + (-0.95f * v0_2);
        mpCnsEdit[92]->mTrans.y = mpCnsEdit[92]->mTrans.y + (0.89f * v0_1);
    }
    if (mpCnsEdit[93] != nullptr) {
        mpCnsEdit[93]->mTrans.x = mpCnsEdit[93]->mTrans.x + (0.95f * v0_2);
        mpCnsEdit[93]->mTrans.y = mpCnsEdit[93]->mTrans.y + (0.89f * v0_1);
    }
    if (mpCnsEdit[110] != nullptr) {
        mpCnsEdit[110]->mScl.x = mpCnsEdit[110]->mScl.x + (0.15f * v0_2);
    }
    if (mpCnsEdit[111] != nullptr) {
        mpCnsEdit[111]->mTrans.y = (mpCnsEdit[111]->mTrans.y + (0.2f * v0_1)) + (0.8f * v0_4);
        mpCnsEdit[111]->mTrans.z = mpCnsEdit[111]->mTrans.z + (1.2f * v0_3);
        mpCnsEdit[111]->mScl.x = mpCnsEdit[111]->mScl.x + (0.1f * v0_2);
    }
    if (mpCnsEdit[112] != nullptr) {
        mpCnsEdit[112]->mTrans.x = mpCnsEdit[112]->mTrans.x + (-0.2f * v0_2);
        mpCnsEdit[112]->mTrans.y = mpCnsEdit[112]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[113] != nullptr) {
        mpCnsEdit[113]->mTrans.x = mpCnsEdit[113]->mTrans.x + (0.2f * v0_2);
        mpCnsEdit[113]->mTrans.y = mpCnsEdit[113]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[116] != nullptr) {
        mpCnsEdit[116]->mTrans.x = mpCnsEdit[116]->mTrans.x + (-0.6f * v0_2);
        mpCnsEdit[116]->mTrans.y = mpCnsEdit[116]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[117] != nullptr) {
        mpCnsEdit[117]->mTrans.x = mpCnsEdit[117]->mTrans.x + (0.6f * v0_2);
        mpCnsEdit[117]->mTrans.y = mpCnsEdit[117]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[120] != nullptr) {
        mpCnsEdit[120]->mTrans.y = (mpCnsEdit[120]->mTrans.y + (0.6f * v0_1)) + (0.4f * v0_4);
        mpCnsEdit[120]->mTrans.z = mpCnsEdit[120]->mTrans.z + (1.5f * v0_3);
        mpCnsEdit[120]->mScl.x = mpCnsEdit[120]->mScl.x + (0.1f * v0_2);
    }
    if (mpCnsEdit[121] != nullptr) {
        mpCnsEdit[121]->mTrans.y = mpCnsEdit[121]->mTrans.y + (0.18f * v0_1);
        mpCnsEdit[121]->mTrans.z = mpCnsEdit[121]->mTrans.z + (0.6f * v0_3);
        mpCnsEdit[121]->mScl.x = mpCnsEdit[121]->mScl.x + (0.1f * v0_2);
    }
    if (mpCnsEdit[124] != nullptr) {
        mpCnsEdit[124]->mTrans.x = mpCnsEdit[124]->mTrans.x + (-0.37f * v0_2);
        mpCnsEdit[124]->mTrans.y = mpCnsEdit[124]->mTrans.y + (0.6f * v0_1);
    }
    if (mpCnsEdit[125] != nullptr) {
        mpCnsEdit[125]->mTrans.x = mpCnsEdit[125]->mTrans.x + (0.37f * v0_2);
        mpCnsEdit[125]->mTrans.y = mpCnsEdit[125]->mTrans.y + (0.6f * v0_1);
    }
}

void cpCharacterEdit::calcHoho() {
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

void cpCharacterEdit::calcMe() {
    cEditParam& EditParam = *mpResource->mpEditParam;
    uCnsEdit* pCnsEdit;
    
    f32 HitomiOokisa = EditParam.mHitomiookisa.getValue();
    f32 MeOokisa = EditParam.mMeookisa.getValue();
    f32 Kaiten = EditParam.mMekaiten.getValue();
    
    pCnsEdit = mpCnsEdit[76];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += MeOokisa * -0.04;
        pCnsEdit->mTrans.y += MeOokisa * 0.02f;
        pCnsEdit->mTrans.z += MeOokisa * -0.36f;
        pCnsEdit->mScl.x += MeOokisa * 0.23f;
        pCnsEdit->mScl.y += MeOokisa * 0.23f;
        pCnsEdit->mScl.z += MeOokisa * 0.23f;
    }
    
    pCnsEdit = mpCnsEdit[77];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += MeOokisa * 0.3;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * -0.04f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -10.0f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[78];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * 0.09f;
        pCnsEdit->mTrans.x += MeOokisa * 0.13f;
        pCnsEdit->mTrans.y += Kaiten * -0.13f;
        pCnsEdit->mTrans.y += MeOokisa * 0.1f;
        pCnsEdit->mTrans.z += MeOokisa * 0.03f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[79];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * 0.1f;
        pCnsEdit->mTrans.x += MeOokisa * -0.15f;
        pCnsEdit->mTrans.y += Kaiten * 0.15f;
        pCnsEdit->mTrans.z += MeOokisa * 0.07f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[80];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * 0.05f;
        pCnsEdit->mTrans.x += MeOokisa * -0.3f;
        pCnsEdit->mTrans.y += Kaiten * 0.37f;
        pCnsEdit->mTrans.z += MeOokisa * -0.18f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[81];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * -0.09f;
        pCnsEdit->mTrans.x += MeOokisa * -0.11f;
        pCnsEdit->mTrans.y += Kaiten * 0.15f;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * -0.01f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[82];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * -0.15f;
        pCnsEdit->mTrans.x += MeOokisa * 0.1f;
        pCnsEdit->mTrans.y += Kaiten * -0.13f;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * 0.01f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[83];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += MeOokisa * 0.04f;
        pCnsEdit->mTrans.y += MeOokisa * 0.02f;
        pCnsEdit->mTrans.z += MeOokisa * -0.36f;
        pCnsEdit->mScl.x += MeOokisa * 0.23f;
        pCnsEdit->mScl.y += MeOokisa * 0.23f;
        pCnsEdit->mScl.z += MeOokisa * 0.23f;
    }
    
    pCnsEdit = mpCnsEdit[84];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += MeOokisa * -0.3f;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * -0.04f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 10.0f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[85];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * -0.09f;
        pCnsEdit->mTrans.x += MeOokisa * -0.13f;
        pCnsEdit->mTrans.y += Kaiten * -0.13f;
        pCnsEdit->mTrans.y += MeOokisa * 0.1f;
        pCnsEdit->mTrans.z += MeOokisa * 0.03f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[86];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * -0.1f;
        pCnsEdit->mTrans.x += MeOokisa * 0.15f;
        pCnsEdit->mTrans.y += Kaiten * 0.15f;
        pCnsEdit->mTrans.z += MeOokisa * 0.07f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[87];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * -0.05f;
        pCnsEdit->mTrans.x += MeOokisa * 0.3f;
        pCnsEdit->mTrans.y += Kaiten * 0.37f;
        pCnsEdit->mTrans.z += MeOokisa * -0.18f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[88];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * 0.09f;
        pCnsEdit->mTrans.x += MeOokisa * 0.11f;
        pCnsEdit->mTrans.y += Kaiten * 0.15f;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * -0.01f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[89];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.x += Kaiten * 0.15f;
        pCnsEdit->mTrans.x += MeOokisa * -0.1f;
        pCnsEdit->mTrans.y += Kaiten * -0.13f;
        pCnsEdit->mTrans.y += MeOokisa * -0.1f;
        pCnsEdit->mTrans.z += MeOokisa * 0.01f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 16.5f * 0.0174532942f);
    }
    
    pCnsEdit = mpCnsEdit[116];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.z += MeOokisa * -0.2f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * -6.0f * 0.0174532942f);
        pCnsEdit->mScl.x += MeOokisa * 0.14f;
        pCnsEdit->mScl.y += MeOokisa * 0.14f;
        pCnsEdit->mScl.z += MeOokisa * 0.14f;
    }
    
    pCnsEdit = mpCnsEdit[117];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mTrans.z += MeOokisa * -0.2f;
        pCnsEdit->mQuat = pCnsEdit->mQuat * nDDOMath::calcQuaternionFromRotationZ(Kaiten * 6.0f * 0.0174532942f);
        pCnsEdit->mScl.x += MeOokisa * 0.14f;
        pCnsEdit->mScl.y += MeOokisa * 0.14f;
        pCnsEdit->mScl.z += MeOokisa * 0.14f;
    }
    
    pCnsEdit = mpCnsEdit[118];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mScl.x += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.x += MeOokisa * 0.23f;
        pCnsEdit->mScl.y += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.y += MeOokisa * 0.23f;
        pCnsEdit->mScl.z += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.z += MeOokisa * 0.23f;
    }
    
    pCnsEdit = mpCnsEdit[119];
    if (pCnsEdit != nullptr) {
        pCnsEdit->mScl.x += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.x += MeOokisa * 0.23f;
        pCnsEdit->mScl.y += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.y += MeOokisa * 0.23f;
        pCnsEdit->mScl.z += HitomiOokisa * 0.3f;
        pCnsEdit->mScl.z += MeOokisa * 0.23f;
    }
}

void cpCharacterEdit::calcMimi() {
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
    s << MtProperty(static_cast<MtObject*>(this), "createConstraint", static_cast<MT_MFUNC>(&::cpCharacterEdit::createConstraint), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "removeConstraint", static_cast<MT_MFUNC>(&::cpCharacterEdit::removeConstraint), 0u);
}

static auto ddon_emit_0x01a58380 __attribute__((used)) = &cpCharacterEdit::getResource;

rCharacterEditMuscle* cpCharacterEdit::getMuscleConstRes() {
    return mpMuscleConstRes;
}

rFacialEditJointPreset* cpCharacterEdit::getOrgJointPresetRes() {
    return mpOrgJointPresetRes;
}

rFacialEditJointPreset* cpCharacterEdit::getFacialEditJointPresetRes(u32 type) {
    return mpFacialEditJointPreset[type];
}

u32 cpCharacterEdit::getFacialEditJointPresetResNum() {
    return 3;
}

void cpCharacterEdit::setFacialEditJointPresetResNum() {
}

static auto ddon_emit_0x01a583e0 __attribute__((used)) = &cpCharacterEdit::getColorDef;

u32 cpCharacterEdit::getColorDefNum() {
    return 3;
}

void cpCharacterEdit::setColorDefNum() {
}

static auto ddon_emit_0x01a58410 __attribute__((used)) = &cpCharacterEdit::getJobFatAdjust;

static auto ddon_emit_0x01a58420 __attribute__((used)) = &cpCharacterEdit::getCustomFatAdjust;

static auto ddon_emit_0x01a58430 __attribute__((used)) = &cpCharacterEdit::getEventFatAdjust;

rCharacterEdit* cpCharacterEdit::createBodyPresetResource(u32 body_type) {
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

void cpCharacterEdit::updateUnderwear() {
    if (mpBodyModel == nullptr) {
        return;
    }
    rCharacterEdit* pEditRes = getResource();
    if (pEditRes == nullptr) {
        return;
    }
    pEditRes->addRef();
    cResource* pRes = nullptr;
    switch (pEditRes->mpEditParam->mBodyType) {
        case 0: {
            pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_common"), rArchiveListArray::convSearchId("RES_ID_WL250012_00_MOD"), 1u, false);
            if (pRes != nullptr) {
                mpEquip->setUnderwear(nullptr);
                mpEquip->setUnderwear2(nullptr);
                uArmor* pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(pRes), nullptr);
                mpEquip->setUnderwear(pArmor);
                if (pArmor != nullptr) {
                    pArmor->onDDOModelFlag(2u);
                }
                pRes->release();
            }
            break;
        }
        case 1: {
            uArmor* pArmor = nullptr;
            pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_common"), rArchiveListArray::convSearchId("RES_ID_WL250012_01_MOD"), 1u, false);
            if (pRes != nullptr) {
                mpEquip->setUnderwear(nullptr);
                pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(pRes), nullptr);
                mpEquip->setUnderwear(pArmor);
                if (pArmor != nullptr) {
                    pArmor->onDDOModelFlag(2u);
                }
                pRes->release();
            }
            pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_common"), rArchiveListArray::convSearchId("RES_ID_WB240012_01_MOD"), 1u, false);
            if (pRes != nullptr) {
                mpEquip->setUnderwear2(nullptr);
                pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(pRes), nullptr);
                mpEquip->setUnderwear2(pArmor);
                if (pArmor != nullptr) {
                    pArmor->onDDOModelFlag(2u);
                }
                pRes->release();
            }
            break;
        }
    }
    mpEquip->setMakeup(nullptr);
    pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_common"), rArchiveListArray::convSearchId("RES_ID_MK120000_MOD"), 1u, false);
    if (pRes != nullptr) {
        uArmor* pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(pRes), nullptr);
        mpMakeupModel = pArmor;
        mpEquip->setMakeup(pArmor);
        if (pArmor != nullptr) {
            pArmor->onDDOModelFlag(2u);
        }
        pRes->release();
    }
    pEditRes->release();
}

bool cpCharacterEdit::findPresetPalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    bool result = false;
    rCharacterEditPresetPalette* pPalette = static_cast<rCharacterEditPresetPalette*>(sArchiveManager::getInstance()->createRes(
        rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId(search_name), sArchiveManager::ARC_LOAD_MODE_ONCE, false));
    result = findPresetPalette(No, pPalette);
    if (pPalette != nullptr) {
        pPalette->release();
    }
    return result;
}

bool cpCharacterEdit::setupBakeingEyePreset() {
    MtStringEx<64> arc_tag;
    arc_tag.format("eye%d_fedt_jntpreset", mRequestedNo[5]);
    ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
    sArchiveManager* t0 = sArchiveManager::getInstance();
    cResource* t1 = t0->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
    if (t1 != nullptr) {
        if ((t1->mState & 1u) != 0) {
            if (mpFacialEditJointPreset[0] != nullptr) {
                mpFacialEditJointPreset[0]->cResource::release();
                mpFacialEditJointPreset[0] = nullptr;
            }
            mpFacialEditJointPreset[0] = static_cast<rFacialEditJointPreset*>(t1);
            t1->addRef();
            t1->release();
            return true;
        }
        t1->release();
    }
    return false;
}

bool cpCharacterEdit::setupBakeingNosePreset() {
    MtStringEx<64> arc_tag;
    arc_tag.format("nose%d_fedt_jntpreset", mRequestedNo[6]);
    ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
    sArchiveManager* t0 = sArchiveManager::getInstance();
    cResource* t1 = t0->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
    if (t1 != nullptr) {
        if ((t1->mState & 1u) != 0) {
            if (mpFacialEditJointPreset[1] != nullptr) {
                mpFacialEditJointPreset[1]->cResource::release();
                mpFacialEditJointPreset[1] = nullptr;
            }
            mpFacialEditJointPreset[1] = static_cast<rFacialEditJointPreset*>(t1);
            t1->addRef();
            t1->release();
            return true;
        }
        t1->release();
    }
    return false;
}

bool cpCharacterEdit::setupBakeingMouthPreset() {
    MtStringEx<64> arc_tag;
    arc_tag.format("mouth%d_fedt_jntpreset", mRequestedNo[7]);
    ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
    sArchiveManager* t0 = sArchiveManager::getInstance();
    cResource* t1 = t0->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
    if (t1 != nullptr) {
        if ((t1->mState & 1u) != 0) {
            if (mpFacialEditJointPreset[2] != nullptr) {
                mpFacialEditJointPreset[2]->cResource::release();
                mpFacialEditJointPreset[2] = nullptr;
            }
            mpFacialEditJointPreset[2] = static_cast<rFacialEditJointPreset*>(t1);
            t1->addRef();
            t1->release();
            return true;
        }
        t1->release();
    }
    return false;
}

bool cpCharacterEdit::findModelPalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    bool result = false;
    rCharacterEditModelPalette* pPalette = static_cast<rCharacterEditModelPalette*>(sArchiveManager::getInstance()->createRes(
        rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId(search_name), sArchiveManager::ARC_LOAD_MODE_ONCE, false));
    result = findModelPalette(No, pPalette);
    if (pPalette != nullptr) {
        pPalette->release();
    }
    return result;
}

bool cpCharacterEdit::findTexturePalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    bool result = false;
    rCharacterEditTexturePalette* pPalette = static_cast<rCharacterEditTexturePalette*>(sArchiveManager::getInstance()->createRes(
        rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId(search_name), sArchiveManager::ARC_LOAD_MODE_ONCE, false));
    result = findTexturePalette(No, pPalette);
    if (pPalette != nullptr) {
        pPalette->release();
    }
    return result;
}

bool cpCharacterEdit::findVoicePalette(u32 No, MT_CTSTR arc_tag, MT_CTSTR search_name) {
    bool result = false;
    rCharacterEditVoicePalette* pPalette = static_cast<rCharacterEditVoicePalette*>(sArchiveManager::getInstance()->createRes(
        rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId(search_name), sArchiveManager::ARC_LOAD_MODE_ONCE, false));
    result = findVoicePalette(No, pPalette);
    if (pPalette != nullptr) {
        pPalette->release();
    }
    return result;
}

rCharacterEditVoicePalette* cpCharacterEdit::getVoicePalette(u8 bodyType, u32 unitType) const {
    MtString searchName;
    MtStringEx<32> strType;
    MtStringEx<32> strSex;
    strType = PaletteTypeName[unitType];
    strSex = bodyType == 0 ? "M" : "F";
    searchName.format("RES_ID_%s_%s_EDT_VOICE_PAL", strType.ptr(), strSex.ptr());
    return static_cast<rCharacterEditVoicePalette*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_common"), rArchiveListArray::convSearchId(searchName.ptr()), 1, false));
}

ARC_TAGID cpCharacterEdit::makeHairArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("hr10%04d_mod", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeBeardArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("bd11%04d_mod", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeEyebrowArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("pl000000_eyebrow_%02d_BM_dds", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeMakeupArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("mk120000_%03d_BM_dds", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeScarArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("mk120000_%03d_BM_dds", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeEyeArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("eye%d_fedt_jntpreset", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeNoseArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("nose%d_fedt_jntpreset", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

ARC_TAGID cpCharacterEdit::makeMouthArcTagId(s32 no) {
    MtStringEx<64> arc_tag;
    arc_tag.format("mouth%d_fedt_jntpreset", no);
    return rArchiveListArray::convTagId(&arc_tag.mStr[0]);
}

__attribute__((weak)) void cpCharacterEdit::requestArcLoad(u32 type) {
    DDON_STUB("cpCharacterEdit::requestArcLoad")
    /* stub */
}

bool cpCharacterEdit::setupHair() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("hr10%04d_mod", mRequestedNo[0]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* spill136 = sArchiveManager::getInstance();
                ARC_SEARCHID t1 = rArchiveListArray::convSearchId("RES_ID_MOD");
                cResource* t2 = spill136->createRes(arc_tag_id, t1, mLoadMode, false);
                if (t2 != nullptr) {
                    if (t2->isUsage()) {
                        sArchiveManager* t3 = sArchiveManager::getInstance();
                        rDeformWeightMap* pDwm = static_cast<rDeformWeightMap*>(t3->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_DWM"), 1u, false));
                        uArmor* pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(t2), pDwm);
                        if (pDwm != nullptr) {
                            pDwm->release();
                        }
                        mpHairModel = static_cast<uModel*>(pArmor);
                        mpEquip->setHair(pArmor);
                        if (pArmor != nullptr) {
                            pArmor->mDDOModelFlag = pArmor->mDDOModelFlag | 2u;
                        }
                        t2->release();
                        return true;
                    }
                    t2->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupBeard() {
    if (mpBodyModel != nullptr) {
        rCharacterEdit* pEditRes = mpResource;
        if (pEditRes != nullptr) {
            if (pEditRes->mpEditParam->mBodyType == 0) {
                MtStringEx<64> arc_tag;
                arc_tag.format("bd11%04d_mod", mRequestedNo[1]);
                ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
                u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
                if (t0 == 0) {
                    sArchiveManager* t1 = sArchiveManager::getInstance();
                    cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_MOD"), mLoadMode, false);
                    if (pRes != nullptr) {
                        if (pRes->isUsage()) {
                            uArmor* pArmor = uArmor::createArmorModel(mpBodyModel, static_cast<rModel*>(pRes), static_cast<rDeformWeightMap*>(nullptr));
                            mpBeardModel = static_cast<uModel*>(pArmor);
                            mpEquip->setBeard(pArmor);
                            if (pArmor != nullptr) {
                                pArmor->mDDOModelFlag = pArmor->mDDOModelFlag | 2u;
                            }
                            pRes->release();
                            return true;
                        }
                        pRes->release();
                    }
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupEyebrow() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("pl000000_eyebrow_%02d_BM_dds", mRequestedNo[2]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_DDS"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpEyebrowTex != nullptr) {
                            mpEyebrowTex->release();
                            mpEyebrowTex = nullptr;
                        }
                        mpEyebrowTex = static_cast<rTexture*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupMakeup() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("mk120000_%03d_BM_dds", mRequestedNo[3]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_DDS"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpMakeupTex != nullptr) {
                            mpMakeupTex->release();
                            mpMakeupTex = nullptr;
                        }
                        mpMakeupTex = static_cast<rTexture*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupScar() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("mk120000_%03d_BM_dds", mRequestedNo[4]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_DDS"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpScarTex != nullptr) {
                            mpScarTex->release();
                            mpScarTex = nullptr;
                        }
                        mpScarTex = static_cast<rTexture*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupEyePreset() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("eye%d_fedt_jntpreset", mRequestedNo[5]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpFacialEditJointPreset[0] != nullptr) {
                            mpFacialEditJointPreset[0]->cResource::release();
                            mpFacialEditJointPreset[0] = nullptr;
                        }
                        mpFacialEditJointPreset[0] = static_cast<rFacialEditJointPreset*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupNosePreset() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("nose%d_fedt_jntpreset", mRequestedNo[6]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpFacialEditJointPreset[1] != nullptr) {
                            mpFacialEditJointPreset[1]->cResource::release();
                            mpFacialEditJointPreset[1] = nullptr;
                        }
                        mpFacialEditJointPreset[1] = static_cast<rFacialEditJointPreset*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupMouthPreset() {
    if (mpBodyModel != nullptr) {
        if (mpResource != nullptr) {
            MtStringEx<64> arc_tag;
            arc_tag.format("mouth%d_fedt_jntpreset", mRequestedNo[7]);
            ARC_TAGID arc_tag_id = rArchiveListArray::convTagId(&arc_tag.mStr[0]);
            u32 t0 = sArchiveManager::getInstance()->getTagLoadState(arc_tag_id);
            if (t0 == 0) {
                sArchiveManager* t1 = sArchiveManager::getInstance();
                cResource* pRes = t1->createRes(arc_tag_id, rArchiveListArray::convSearchId("RES_ID_FEDT_JNTPRESET"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpFacialEditJointPreset[2] != nullptr) {
                            mpFacialEditJointPreset[2]->cResource::release();
                            mpFacialEditJointPreset[2] = nullptr;
                        }
                        mpFacialEditJointPreset[2] = static_cast<rFacialEditJointPreset*>(pRes);
                        pRes->addRef();
                        pRes->release();
                        return true;
                    }
                    pRes->release();
                }
            }
        }
    }
    return false;
}

bool cpCharacterEdit::setupVoice() {
    bool ret = false;
    cResource* pRes = nullptr;
    MtString arc_tag;
    
    if (mpResource == nullptr || mpResource->mpEditParam == nullptr) {
        return false;
    }
    
    if (mpResource->mpEditParam->mUnitType == 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->createPlVoiceArcStr(arc_tag, mpResource->mpEditParam->mBodyType, mRequestedNo[8]);
    } else if (mpResource->mpEditParam->mUnitType == 1) {
        static_cast<sSoundExt*>(sSound::getInstance())->createPawnVoiceArcStr(arc_tag, mpResource->mpEditParam->mBodyType, mRequestedNo[8], mpResource->mpEditParam->mPersonality);
    } else {
        return false;
    }
    
    if (sArchiveManager::getInstance()->getTagLoadState(rArchiveListArray::convTagId(arc_tag)) == 0) {
        pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId("RES_ID_PL_VOICE_SE"), mLoadMode, false);
        if (pRes != nullptr) {
            if (pRes->isUsage()) {
                if (mpVoice != nullptr) {
                    mpVoice->release();
                    mpVoice = nullptr;
                }
                mpVoice = static_cast<rSoundRequest*>(pRes);
                pRes->addRef();
                ret = true;
            }
            pRes->release();
        }
    
        if (mpResource != nullptr && mpResource->mpEditParam != nullptr) {
            if (mpResource->mpEditParam->mUnitType == 1) {
                pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(arc_tag), rArchiveListArray::convSearchId("RES_ID_PWVO"), mLoadMode, false);
                if (pRes != nullptr) {
                    if (pRes->isUsage()) {
                        if (mpVoiceStream != nullptr) {
                            mpVoiceStream->release();
                            mpVoiceStream = nullptr;
                        }
                        mpVoiceStream = static_cast<rSoundStreamRequest*>(pRes);
                        pRes->addRef();
                        ret = true;
                    }
                    pRes->release();
                }
            }
        }
    
        callbackSetupVoice();
    }
    
    return ret;
}

__attribute__((weak)) void cpCharacterEdit::randomFace() {
    DDON_STUB("cpCharacterEdit::randomFace")
    /* stub */
}

const MtDTI& cpCharacterEdit::getDTI() const {
    return cpCharacterEdit::DTI;
}

