// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIDogmaOrb.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "rGUIDogmaOrb.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
extern const u32 elf_org_inst_id_tbl_1bf7c00[9] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE15org_inst_id_tbl") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_tree_inst_id_tbl_1bf7c30[8] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE16tree_inst_id_tbl") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_category00_null_id_tbl_1bf7c50[10] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE22category00_null_id_tbl") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_category01_null_id_tbl_1bf7c80[10] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE22category01_null_id_tbl") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_category02_null_id_tbl_1bf7cb0[10] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE22category02_null_id_tbl") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_category03_null_id_tbl_1bf7ce0[10] __asm__("_ZZN12uGUIDogmaOrb11initScreen0EvE22category03_null_id_tbl") __attribute__((visibility("hidden")));

inline uGUIDogmaOrb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIDogmaOrb::MyDTI uGUIDogmaOrb::DTI("uGUIDogmaOrb", &::uGUIBase::DTI, 18576ul, 0u, 0u);

MtObject* uGUIDogmaOrb::MyDTI::newInstance() const {
    return new (16u) uGUIDogmaOrb;
}

bool uGUIDogmaOrb::isExitOrbDevote() {
    if (mIsPlayer) {
        return false;
    } else {
        return sContextManager::getInstance()->getMyPawnContext(static_cast<u32>(mPawnId), 0u) == nullptr;
    }
}

uGUIDogmaOrb::~uGUIDogmaOrb() {
    if (mpDialog != nullptr) {
        mpDialog->kill();
        mpDialog = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpEfcRes != nullptr) {
        mpEfcRes->release();
        mpEfcRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpCategoryGMDRes != nullptr) {
        mpCategoryGMDRes->release();
        mpCategoryGMDRes = nullptr;
    }
    if (mpExplainGMDRes != nullptr) {
        mpExplainGMDRes->release();
        mpExplainGMDRes = nullptr;
    }
    if (mpAbilityInfoGMDRes != nullptr) {
        mpAbilityInfoGMDRes->release();
        mpAbilityInfoGMDRes = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandle, 4);
    for (u32 type = 0; type < 2; ++type) {
        for (u32 scrn = 0; scrn < 4; ++scrn) {
            if (mpDogmaOrbTreeRes[type][scrn] != nullptr) {
                mpDogmaOrbTreeRes[type][scrn]->release();
                mpDogmaOrbTreeRes[type][scrn] = nullptr;
            }
            for (u32 idx = 0; idx < 4; ++idx) {
                if (mpDogmaOrbBranchRes[type][scrn][idx] != nullptr) {
                    mpDogmaOrbBranchRes[type][scrn][idx]->release();
                    mpDogmaOrbBranchRes[type][scrn][idx] = nullptr;
                }
            }
        }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->clearSpUIF(sGUIExt::SPUIF_DOGMAORB);
}

bool uGUIDogmaOrb::loadResource() {
    static const char dogmaorb_atree_res_tbl[4][32] = {
        "RES_ID_DGMORBRES_PL_1_TR_DGM", "RES_ID_DGMORBRES_PL_2_TR_DGM",
        "RES_ID_DGMORBRES_PL_3_TR_DGM", "RES_ID_DGMORBRES_PL_4_TR_DGM"
    };
    static const char dogmaorb_ptree_res_tbl[4][32] = {
        "RES_ID_DGMORBRES_PAWN_1_TR_DGM", "RES_ID_DGMORBRES_PAWN_2_TR_DGM",
        "RES_ID_DGMORBRES_PAWN_3_TR_DGM", "RES_ID_DGMORBRES_PAWN_4_TR_DGM"
    };
    static const char dogmaorb_abranch_res_tbl[4][4][32] = {
        {"RES_ID_DGMORBRES_PL_1_BR1_DGM", "RES_ID_DGMORBRES_PL_1_BR2_DGM", "RES_ID_DGMORBRES_PL_1_BR3_DGM", "RES_ID_DGMORBRES_PL_1_BR4_DGM"},
        {"RES_ID_DGMORBRES_PL_2_BR1_DGM", "RES_ID_DGMORBRES_PL_2_BR2_DGM", "RES_ID_DGMORBRES_PL_2_BR3_DGM", "RES_ID_DGMORBRES_PL_2_BR4_DGM"},
        {"RES_ID_DGMORBRES_PL_3_BR1_DGM", "RES_ID_DGMORBRES_PL_3_BR2_DGM", "RES_ID_DGMORBRES_PL_3_BR3_DGM", "RES_ID_DGMORBRES_PL_3_BR4_DGM"},
        {"RES_ID_DGMORBRES_PL_4_BR1_DGM", "RES_ID_DGMORBRES_PL_4_BR2_DGM", "RES_ID_DGMORBRES_PL_4_BR3_DGM", "RES_ID_DGMORBRES_PL_4_BR4_DGM"}
    };
    static const char dogmaorb_pbranch_res_tbl[4][4][36] = {
        {"RES_ID_DGMORBRES_PAWN_1_BR1_DGM", "RES_ID_DGMORBRES_PAWN_1_BR2_DGM", "RES_ID_DGMORBRES_PAWN_1_BR3_DGM", "RES_ID_DGMORBRES_PAWN_1_BR4_DGM"},
        {"RES_ID_DGMORBRES_PAWN_2_BR1_DGM", "RES_ID_DGMORBRES_PAWN_2_BR2_DGM", "RES_ID_DGMORBRES_PAWN_2_BR3_DGM", "RES_ID_DGMORBRES_PAWN_2_BR4_DGM"},
        {"RES_ID_DGMORBRES_PAWN_3_BR1_DGM", "RES_ID_DGMORBRES_PAWN_3_BR2_DGM", "RES_ID_DGMORBRES_PAWN_3_BR3_DGM", "RES_ID_DGMORBRES_PAWN_3_BR4_DGM"},
        {"RES_ID_DGMORBRES_PAWN_4_BR1_DGM", "RES_ID_DGMORBRES_PAWN_4_BR2_DGM", "RES_ID_DGMORBRES_PAWN_4_BR3_DGM", "RES_ID_DGMORBRES_PAWN_4_BR4_DGM"}
    };
    if (!mpGUIRes) {
        mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_DOGMA_ORB_GUI"), 0x81, 0x55e56ecd));
        if (!mpGUIRes) { return false; }
    }
    if (!mpEfcRes) {
        mpEfcRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 0x81, 0));
        if (!mpEfcRes) { return false; }
    }
    if (!mpGMDRes) {
        mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_CONSECRATE_ORB_GMD"), 0x81, 0));
        if (!mpGMDRes) { return false; }
    }
    if (!mpCategoryGMDRes) {
        mpCategoryGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_ORB_GAIN_PARAM_GMD"), 0x81, 0));
        if (!mpCategoryGMDRes) { return false; }
    }
    if (!mpExplainGMDRes) {
        mpExplainGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_ORB_GAIN_PARAM_INFO_GMD"), 0x81, 0));
        if (!mpExplainGMDRes) { return false; }
    }
    if (!mpAbilityInfoGMDRes) {
        mpAbilityInfoGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_ABILITY_INFO_GMD"), 0x81, 0));
        if (!mpAbilityInfoGMDRes) { return false; }
    }
    if (!mpSoundRes) {
        mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 0x81, 0));
        if (!mpSoundRes) { return false; }
    }
    for (u32 scrn = 0; scrn < 4; scrn++) {
        if (!mpDogmaOrbTreeRes[0][scrn]) {
            mpDogmaOrbTreeRes[0][scrn] = static_cast<rGUIDogmaOrb*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(dogmaorb_atree_res_tbl[scrn]), 0x81, 0));
            if (!mpDogmaOrbTreeRes[0][scrn]) { return false; }
        }
        if (!mpDogmaOrbTreeRes[1][scrn]) {
            mpDogmaOrbTreeRes[1][scrn] = static_cast<rGUIDogmaOrb*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(dogmaorb_ptree_res_tbl[scrn]), 0x81, 0));
            if (!mpDogmaOrbTreeRes[1][scrn]) { return false; }
        }
        for (u32 idx = 0; idx < 4; idx++) {
            if (!mpDogmaOrbBranchRes[0][scrn][idx]) {
                mpDogmaOrbBranchRes[0][scrn][idx] = static_cast<rGUIDogmaOrb*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(dogmaorb_abranch_res_tbl[scrn][idx]), 0x81, 0));
                if (!mpDogmaOrbBranchRes[0][scrn][idx]) { return false; }
            }
        }
        for (u32 idx = 0; idx < 4; idx++) {
            if (!mpDogmaOrbBranchRes[1][scrn][idx]) {
                mpDogmaOrbBranchRes[1][scrn][idx] = static_cast<rGUIDogmaOrb*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(dogmaorb_pbranch_res_tbl[scrn][idx]), 0x81, 0));
                if (!mpDogmaOrbBranchRes[1][scrn][idx]) { return false; }
            }
        }
    }
    return true;
}

void uGUIDogmaOrb::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpDialog);
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcHandle);
}

void uGUIDogmaOrb::setup() {
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    cHorizontalList* v2_10 = mpCtrl;
    if (v2_10 != nullptr) {
        u32 v2_0 = mControls.mLength;
        if (v2_0 != 0) {
            MtObject* * v2_1 = mControls.mpArray;
            unsigned int i2_3 = 0;
            u32 v5_0;
            unsigned int v5_11;
            unsigned int v6_1;
            u32 v6_2;
            unsigned int v6_3;
            for (;;) {
                if (v2_10 == v2_1[i2_3]) {
                    if (!mControls.mAutoDelete) {
                        v5_0 = v2_0;
                    } else {
                        delete v2_10;
                        v5_0 = mControls.mLength;
                    }
                    v5_11 = i2_3 + 1u;
                    if (v5_11 < v5_0) {
                        v6_1 = v5_11;
                        v6_2 = v5_0;
                        v6_3 = i2_3;
                        for (;;) {
                            mControls.mpArray[v6_3] = mControls.mpArray[v6_1];
                            if (v6_2 != (v6_1 + 1u)) {
                                v6_3 = v6_1;
                                v6_1 = v6_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v5_0 - 1u;
                    break;
                } else {
                    if ((i2_3 + 1u) < v2_0) {
                        i2_3 = i2_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v2_10;
    }
    cHorizontalList* t1 = this->uGUIBase::createControl<uGUIBase::cHorizontalList>(1, static_cast<const u32*>(nullptr), 1);
    if ((mpCtrl = t1) != nullptr) {
        t1->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorLRMove);
        t1->mpMessageEventData[3] = nullptr;
        t1->mAutoDispatch = true;
        cHorizontalList* t2 = mpCtrl;
        t2->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorLRMove);
        t2->mpMessageEventData[2] = nullptr;
        t2->mAutoDispatch = true;
        cHorizontalList* t3 = mpCtrl;
        t3->messageEvent[0] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorUDMove);
        t3->mpMessageEventData[0] = nullptr;
        t3->mAutoDispatch = true;
        cHorizontalList* t4 = mpCtrl;
        t4->messageEvent[1] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorUDMove);
        t4->mpMessageEventData[1] = nullptr;
        t4->mAutoDispatch = true;
        cHorizontalList* t5 = mpCtrl;
        t5->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorDecide);
        t5->mpMessageEventData[4] = nullptr;
        t5->mAutoDispatch = true;
        cHorizontalList* t6 = mpCtrl;
        t6->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCursorCancel);
        t6->mpMessageEventData[5] = nullptr;
        t6->mAutoDispatch = true;
        mpCtrl->setTrgLoop(true);
        mpCtrl->setCurrentPos(0, false);
        mpCtrl->setFocus(false);
    }
    cVerticalList* v11_10 = mpGaugeCtrl;
    if (v11_10 != nullptr) {
        u32 v11_0 = mControls.mLength;
        if (v11_0 != 0) {
            MtObject* * v11_1 = mControls.mpArray;
            unsigned int i11_3 = 0;
            u32 v14_0;
            unsigned int v14_11;
            unsigned int v15_1;
            u32 v15_2;
            unsigned int v15_3;
            for (;;) {
                if (v11_10 == v11_1[i11_3]) {
                    if (!mControls.mAutoDelete) {
                        v14_0 = v11_0;
                    } else {
                        delete v11_10;
                        v14_0 = mControls.mLength;
                    }
                    v14_11 = i11_3 + 1u;
                    if (v14_11 < v14_0) {
                        v15_1 = v14_11;
                        v15_2 = v14_0;
                        v15_3 = i11_3;
                        for (;;) {
                            mControls.mpArray[v15_3] = mControls.mpArray[v15_1];
                            if (v15_2 != (v15_1 + 1u)) {
                                v15_3 = v15_1;
                                v15_1 = v15_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v14_0 - 1u;
                    break;
                } else {
                    if ((i11_3 + 1u) < v11_0) {
                        i11_3 = i11_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v11_10;
    }
    cVerticalList* t7 = this->uGUIBase::createControl<uGUIBase::cVerticalList>(4, static_cast<const u32*>(nullptr), 1);
    if ((mpGaugeCtrl = t7) != nullptr) {
        t7->messageEvent[17] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlGaugeCursorRStick);
        t7->mpMessageEventData[17] = nullptr;
        t7->mAutoDispatch = true;
        cVerticalList* t8 = mpGaugeCtrl;
        t8->messageEvent[18] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlGaugeCursorRStick);
        t8->mpMessageEventData[18] = nullptr;
        t8->mAutoDispatch = true;
        cVerticalList* t9 = mpGaugeCtrl;
        t9->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlGaugeMouseDecide);
        t9->mpMessageEventData[37] = nullptr;
        t9->mAutoDispatch = true;
        mpGaugeCtrl->setTrgLoop(false);
        mpGaugeCtrl->setCurrentPos(0, false);
        mpGaugeCtrl->setFocus(false);
        mpGaugeCtrl->mCheckKeyNum = 21;
    }
    cHorizontalList* v20_10 = mpCircleCtrl;
    if (v20_10 != nullptr) {
        u32 v20_0 = mControls.mLength;
        if (v20_0 != 0) {
            MtObject* * v20_1 = mControls.mpArray;
            unsigned int i20_3 = 0;
            u32 v23_0;
            unsigned int v23_11;
            unsigned int v24_1;
            u32 v24_2;
            unsigned int v24_3;
            for (;;) {
                if (v20_10 == v20_1[i20_3]) {
                    if (!mControls.mAutoDelete) {
                        v23_0 = v20_0;
                    } else {
                        delete v20_10;
                        v23_0 = mControls.mLength;
                    }
                    v23_11 = i20_3 + 1u;
                    if (v23_11 < v23_0) {
                        v24_1 = v23_11;
                        v24_2 = v23_0;
                        v24_3 = i20_3;
                        for (;;) {
                            mControls.mpArray[v24_3] = mControls.mpArray[v24_1];
                            if (v24_2 != (v24_1 + 1u)) {
                                v24_3 = v24_1;
                                v24_1 = v24_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v23_0 - 1u;
                    break;
                } else {
                    if ((i20_3 + 1u) < v20_0) {
                        i20_3 = i20_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v20_10;
    }
    cHorizontalList* t10 = this->uGUIBase::createControl<uGUIBase::cHorizontalList>(8, static_cast<const u32*>(nullptr), 1);
    if ((mpCircleCtrl = t10) != nullptr) {
        t10->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorDecide);
        t10->mpMessageEventData[4] = nullptr;
        t10->mAutoDispatch = true;
        cHorizontalList* t11 = mpCircleCtrl;
        t11->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorCancel);
        t11->mpMessageEventData[5] = nullptr;
        t11->mAutoDispatch = true;
        cHorizontalList* t12 = mpCircleCtrl;
        t12->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorMove);
        t12->mpMessageEventData[3] = nullptr;
        t12->mAutoDispatch = true;
        cHorizontalList* t13 = mpCircleCtrl;
        t13->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorMove);
        t13->mpMessageEventData[2] = nullptr;
        t13->mAutoDispatch = true;
        cHorizontalList* t14 = mpCircleCtrl;
        t14->messageEvent[0] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorMove);
        t14->mpMessageEventData[0] = nullptr;
        t14->mAutoDispatch = true;
        cHorizontalList* t15 = mpCircleCtrl;
        t15->messageEvent[1] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorMove);
        t15->mpMessageEventData[1] = nullptr;
        t15->mAutoDispatch = true;
        cHorizontalList* t16 = mpCircleCtrl;
        t16->messageEvent[12] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorLRMove);
        t16->mpMessageEventData[12] = nullptr;
        t16->mAutoDispatch = true;
        cHorizontalList* t17 = mpCircleCtrl;
        t17->messageEvent[13] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorLRMove);
        t17->mpMessageEventData[13] = nullptr;
        t17->mAutoDispatch = true;
        cHorizontalList* t18 = mpCircleCtrl;
        t18->messageEvent[38] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryMouseSelect);
        t18->mpMessageEventData[38] = nullptr;
        t18->mAutoDispatch = true;
        cHorizontalList* t19 = mpCircleCtrl;
        t19->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryMouseDecide);
        t19->mpMessageEventData[37] = nullptr;
        t19->mAutoDispatch = true;
        mpCircleCtrl->setLoop(true);
        cHorizontalList* t20 = mpCircleCtrl;
        t20->mTabType = true;
        t20->setPresetSE(12u, 3u);
        t20->setPresetSE(13u, 3u);
        t20->setPresetSE(2u, 0u);
        t20->setPresetSE(3u, 0u);
        mpCircleCtrl->setCurrentPos(0, false);
        mpCircleCtrl->setFocus(false);
    }
    cVerticalList* v29_10 = mpTreeCtrl;
    if (v29_10 != nullptr) {
        u32 v29_0 = mControls.mLength;
        if (v29_0 != 0) {
            MtObject* * v29_1 = mControls.mpArray;
            unsigned int i29_3 = 0;
            u32 v32_0;
            unsigned int v32_11;
            unsigned int v33_1;
            u32 v33_2;
            unsigned int v33_3;
            for (;;) {
                if (v29_10 == v29_1[i29_3]) {
                    if (!mControls.mAutoDelete) {
                        v32_0 = v29_0;
                    } else {
                        delete v29_10;
                        v32_0 = mControls.mLength;
                    }
                    v32_11 = i29_3 + 1u;
                    if (v32_11 < v32_0) {
                        v33_1 = v32_11;
                        v33_2 = v32_0;
                        v33_3 = i29_3;
                        for (;;) {
                            mControls.mpArray[v33_3] = mControls.mpArray[v33_1];
                            if (v33_2 != (v33_1 + 1u)) {
                                v33_3 = v33_1;
                                v33_1 = v33_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v32_0 - 1u;
                    break;
                } else {
                    if ((i29_3 + 1u) < v29_0) {
                        i29_3 = i29_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v29_10;
    }
    cVerticalList* t21 = this->uGUIBase::createControl<uGUIBase::cVerticalList>(5, static_cast<const u32*>(nullptr), 1);
    if ((mpTreeCtrl = t21) != nullptr) {
        t21->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorDecide);
        t21->mpMessageEventData[4] = nullptr;
        t21->mAutoDispatch = true;
        cVerticalList* t22 = mpTreeCtrl;
        t22->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorCancel);
        t22->mpMessageEventData[5] = nullptr;
        t22->mAutoDispatch = true;
        cVerticalList* t23 = mpTreeCtrl;
        t23->messageEvent[0] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorTreeMove);
        t23->mpMessageEventData[0] = nullptr;
        t23->mAutoDispatch = true;
        cVerticalList* t24 = mpTreeCtrl;
        t24->messageEvent[1] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryCursorTreeMove);
        t24->mpMessageEventData[1] = nullptr;
        t24->mAutoDispatch = true;
        cVerticalList* t25 = mpTreeCtrl;
        t25->messageEvent[38] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryTreeMouseSelect);
        t25->mpMessageEventData[38] = nullptr;
        t25->mAutoDispatch = true;
        cVerticalList* t26 = mpTreeCtrl;
        t26->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIDogmaOrb::evCtrlCategoryTreeMouseDecide);
        t26->mpMessageEventData[37] = nullptr;
        t26->mAutoDispatch = true;
        mpTreeCtrl->setTrgLoop(true);
        mpTreeCtrl->setCurrentPos(0, false);
        mpTreeCtrl->setFocus(false);
    }
    initCommon();
    initScreenCmnInst(&mScreen[0], elf_org_inst_id_tbl_1bf7c00);
    initScreenTree(0, elf_tree_inst_id_tbl_1bf7c30);
    initScreenCircle(0, 0, elf_category00_null_id_tbl_1bf7c50);
    initScreenCircle(0, 1, elf_category01_null_id_tbl_1bf7c80);
    initScreenCircle(0, 2, elf_category02_null_id_tbl_1bf7cb0);
    initScreenCircle(0, 3, elf_category03_null_id_tbl_1bf7ce0);
    mScreen[0].SetFrame = 0.0f;
    initScreen1();
    initScreen2();
    initScreen3();
    initRequest();
    static_cast<sGUIExt*>(sGUI::getInstance())->reqChatNActive(true, false);
}

u32 uGUIDogmaOrb::evCtrlCursorLRMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mMode == 0) {
            switch (pMsg->reason) {
                case nGUIExt::BTN_START:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            return 1;
                        }
                        case 5:
                        {
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_DOWN:
                {
                    if (static_cast<unsigned int>(mCategoryPos) <= 5) {
                        if (((54u >> (mCategoryPos & 31)) & 1u) == 0) {
                            if (mCategoryPos == 0) {
                                mCategoryPos = 1;
                            } else {
                                if (mCategoryPos == 3) {
                                    mCategoryPos = 2;
                                }
                            }
                            setInputEvent(73u);
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        setInputEvent(73u);
                        return 1;
                    }
                    break;
                }
                case nGUIExt::TRG_LEFT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 1;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_RIGHT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 2;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                default:
                {
                    setInputEvent(73u);
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCursorUDMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mMode == 0) {
            switch (pMsg->reason) {
                case nGUIExt::BTN_START:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            return 1;
                        }
                        case 5:
                        {
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_DOWN:
                {
                    if (static_cast<unsigned int>(mCategoryPos) <= 5) {
                        if (((54u >> (mCategoryPos & 31)) & 1u) == 0) {
                            if (mCategoryPos == 0) {
                                mCategoryPos = 1;
                            } else {
                                if (mCategoryPos == 3) {
                                    mCategoryPos = 2;
                                }
                            }
                            setInputEvent(73u);
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        setInputEvent(73u);
                        return 1;
                    }
                    break;
                }
                case nGUIExt::TRG_LEFT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 1;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_RIGHT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 2;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                default:
                {
                    setInputEvent(73u);
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCursorDecide(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_DECIDE) {
            setInputEvent(69u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCursorCancel(cControl::Message* pMsg) {
    if (mpSoundRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    }
    mBaseF = mBaseF | 4u;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateExit);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlGaugeCursorRStick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpGaugeCtrl != nullptr) {
            if (pMsg->reason == nGUIExt::TRG_AR_DOWN) {
                mpGaugeCtrl->setCurrentPos(mpGaugeCtrl->getCurrentPos() - 1, false);
                setInputEvent(72u);
            } else {
                if (pMsg->reason == nGUIExt::BTN_END) {
                    mpGaugeCtrl->setCurrentPos(mpGaugeCtrl->getCurrentPos() + 1, false);
                    setInputEvent(72u);
                }
            }
            return 1;
        }
    }
    return 0;
}

u32 uGUIDogmaOrb::evCtrlGaugeMouseDecide(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpGaugeCtrl != nullptr) {
            mpGaugeCtrl->setCurrentPos(pMsg->mouse_hit_id, false);
            setInputEvent(71u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorDecide(cControl::Message* pMsg) {
    setInputEvent(75u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorCancel(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        setInputEvent(67u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpCircleCtrl != nullptr) {
            if (mCircleCursorMoveOfs == 0) {
                switch (mpCircleCtrl->getOldPos()) {
                    case 0:
                    {
                        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(1, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(7, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 1:
                    {
                        switch (pMsg->reason) {
                            case nGUIExt::BTN_START:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_DOWN:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_LEFT:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_RIGHT:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            default:
                            {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 2:
                    {
                        if (pMsg->reason == nGUIExt::TRG_DOWN) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(3, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::BTN_START) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(1, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 3:
                    {
                        if (static_cast<unsigned int>(pMsg->reason - 1) <= 1) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(4, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason != nGUIExt::BTN_START) {
                                if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                                    mCircleCursorMoveOfs = -1;
                                    mpCircleCtrl->setCurrentPos(2, false);
                                    setInputEvent(74u);
                                    return 1;
                                } else {
                                    mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                    return 1;
                                }
                            } else {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 4:
                    {
                        if (pMsg->reason == nGUIExt::TRG_LEFT) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(5, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(3, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 5:
                    {
                        switch (pMsg->reason) {
                            case nGUIExt::BTN_START:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(6, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_DOWN:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(4, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_LEFT:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(6, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_RIGHT:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(4, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            default:
                            {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        if (pMsg->reason == nGUIExt::BTN_START) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(7, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_DOWN) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(5, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 7:
                    {
                        if (pMsg->reason != nGUIExt::TRG_RIGHT) {
                            if (pMsg->reason != nGUIExt::BTN_START) {
                                if (static_cast<unsigned int>(pMsg->reason - 1) <= 1) {
                                    mCircleCursorMoveOfs = -1;
                                    mpCircleCtrl->setCurrentPos(6, false);
                                    setInputEvent(74u);
                                    return 1;
                                } else {
                                    mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                    return 1;
                                }
                            } else {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                        } else {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(0, false);
                            setInputEvent(74u);
                            return 1;
                        }
                        break;
                    }
                    default:
                    {
                        mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                        return 1;
                    }
                }
            } else {
                mpCircleCtrl->setCurrentPos(static_cast<s32>(((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) - ((((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) + (static_cast<unsigned int>(((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) + 8) >> 31) >> 29)) + 8u) & 0xFFFFFFF8u)) + 8u), false);
                setInputEvent(74u);
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorLRMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpCircleCtrl != nullptr) {
            if (pMsg->reason != nGUIExt::TRG_RB) {
                if (pMsg->reason == nGUIExt::TRG_LB) {
                    mpCircleCtrl->setCurrentPos(static_cast<s32>((mpCircleCtrl->mOldPos - (((mpCircleCtrl->mOldPos + (static_cast<unsigned int>((mpCircleCtrl->mOldPos + 7) >> 31) >> 29)) + 7u) & 0xFFFFFFF8u)) + 7u), false);
                    setInputEvent(74u);
                }
            } else {
                mpCircleCtrl->setCurrentPos(static_cast<s32>((mpCircleCtrl->mOldPos - (((mpCircleCtrl->mOldPos + (static_cast<unsigned int>((mpCircleCtrl->mOldPos + 9) >> 31) >> 29)) + 9u) & 0xFFFFFFF8u)) + 9u), false);
                setInputEvent(74u);
            }
            return 1;
        }
    }
    return 0;
}

u32 uGUIDogmaOrb::evCtrlCategoryMouseSelect(cControl::Message* pMsg) {
    if (pMsg == nullptr || mpCircleCtrl == nullptr) {
        return 0;
    }
    if (mMode == MODE_OPERATE_CATEGORY && mCategoryPos == pMsg->click_vol && pMsg->mouse_hit_id == mpCircleCtrl->getOldPos()) {
        return 1;
    }
    mCategoryPos = pMsg->click_vol;
    setInputEvent(INPUTEVENT_MOUSE_OPERATE_CATEGORY);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryMouseDecide(cControl::Message* pMsg) {
    mCategoryPos = pMsg->click_vol;
    setInputEvent(76u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorTreeMove(cControl::Message* pMsg) {
    setInputEvent(74u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryTreeMouseSelect(cControl::Message* pMsg) {
    if (mpTreeCtrl != nullptr) {
        if (mMode == 1) {
            if (mCategoryPos > 3) {
                if (pMsg->mouse_hit_id != mpTreeCtrl->mOldPos) {
                    mCategoryPos = 4;
                    setInputEvent(68u);
                }
            } else {
                mCategoryPos = 4;
                setInputEvent(68u);
            }
        } else {
            mCategoryPos = 4;
            setInputEvent(68u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryTreeMouseDecide(cControl::Message* pMsg) {
    mCategoryPos = 4;
    setInputEvent(76u);
    return 1;
}

void uGUIDogmaOrb::initCommon() {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(getInstance(219, false));
    cGUIObjMessage* pmsg;
    if (pinst != nullptr) {
        pmsg = static_cast<cGUIObjMessage*>(pinst->getObjectFromId(21));
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 13), 0, false);
        }
        applyCast(mpScreenBarAllPar, pinst->getObjectFromId(20));
        if (mpGaugeCtrl != nullptr) {
            mpGaugeCtrl->addMouseTouchListLight(pinst, getObjectFromId(pinst, 14), 0, -1);
            mpGaugeCtrl->addMouseTouchListLight(pinst, getObjectFromId(pinst, 41), 1, -1);
            mpGaugeCtrl->addMouseTouchListLight(pinst, getObjectFromId(pinst, 42), 2, -1);
            mpGaugeCtrl->addMouseTouchListLight(pinst, getObjectFromId(pinst, 43), 3, -1);
        }
    } else {
        mpScreenBarAllPar = nullptr;
    }
    getCastInstance(mpScreenBarNull, 218);
    mScreenBarBasePosX = mpScreenBarNull != nullptr ? mpScreenBarNull->getPositionX() : 0.0f;
    getCastInstance(mpScreenBar[0], 221);
    getCastInstance(mpScreenBar[1], 235);
    getCastInstance(mpScreenBar[2], 236);
    getCastInstance(mpScreenBar[3], 237);
    applyCast(mpScreenBarCursor, getInstance(220, false));
    if (mpScreenBarCursor != nullptr) {
        mScreenBarCursorBaseY = mpScreenBarCursor->getPositionY();
        if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
            pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(mpScreenBarCursor, 24));
            if (pmsg != nullptr) {
                nGUIExt::StringKeyCustomIconTag icon_tag;
                cGUIUtility::getPadIconTag(icon_tag, nKeyCustom::KEY_CUSTOM_RSTICK_UP, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
                setObjectMessage(pmsg, icon_tag, 0, false);
            }
        }
    } else {
        mScreenBarCursorBaseY = 0.0f;
    }
    mScreenBarCursorMoveDist = static_cast<f32>(getVariableInitParamS32FromId(9));
    getCastInstance(mpExplain, 217);
    mExplainBasePosX = mpExplain != nullptr ? mpExplain->getPositionX() : 0.0f;
    getCastInstance(mpExplainIcon, 223);
    getCastObject(mpExplainPrice, mpExplainIcon, 8);
    getCastInstance(pinst, 222);
    getCastObject(mpExplainTitle, pinst, 7);
    getCastObject(mpExplainMessage, pinst, 9);
    getCastObject(mpExplainNowTotalLv, pinst, 19);
    if (mpExplainNowTotalLv != nullptr) {
        setObjectMessage(mpExplainNowTotalLv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24), 0, false);
    }
    getCastObject(mpExplainNowTotalLvNum, pinst, 17);
    getCastObject(mpExplainGetTotalLv, pinst, 20);
    if (mpExplainGetTotalLv != nullptr) {
        setObjectMessage(mpExplainGetTotalLv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 25), 0, false);
    }
    getCastObject(mpExplainGetTotalLvNum, pinst, 18);
    setNoDispExplain();
    getCastInstance(mpNullHUD, 807);
    getCastInstance(mpDogmaOrbNamePlate, 809);
    getCastObject(pmsg, mpDogmaOrbNamePlate, 2);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8), 0, false);
    }
    getCastInstance(mpDogmaOrbNumPlate, 230);
    getCastObject(mpDogmaOrbNum, mpDogmaOrbNumPlate, 26);
    applyCast(mpCursor, getInstance(481, false));
    if (mpCursor != nullptr) {
        mpCursor->setVisible(false);
        mpCursor->setPriority(20);
    }
    getCastInstance(mpIconOpenL, 798);
    if (mpIconOpenL != nullptr) {
        mpIconOpenL->setVisible(false);
        mpIconOpenL->setExecute(false);
    }
    mGuide.setup(this, getInstance(791, false), 0.0f);
    mScreenSize = 720.0f;
    mAspect = static_cast<f32>(sRender::getInstance()->getScreenSize().w) / static_cast<f32>(sRender::getInstance()->getScreenSize().h);
    mMode = 0;
    mStatus = 0;
    mNowScreenNo = 0;
    mOldScreenNo = 0;
    mCategoryPos = 4;
}

void uGUIDogmaOrb::initScreen1() {
    static const u32 org_inst_id_tbl[9] = {
        524,
        531,
        532,
        799,
        537,
        535,
        800,
        536,
        538,
    };
    static const u32 tree_inst_id_tbl[8] = {
        526,
        527,
        528,
        529,
        530,
        577,
        525,
        777,
    };
    static const u32 category00_null_id_tbl[10] = {
        540,
        541,
        542,
        543,
        544,
        545,
        546,
        547,
        539,
        575,
    };
    static const u32 category01_null_id_tbl[10] = {
        549,
        550,
        551,
        552,
        553,
        554,
        555,
        556,
        548,
        576,
    };
    static const u32 category02_null_id_tbl[10] = {
        558,
        559,
        560,
        561,
        562,
        563,
        564,
        565,
        557,
        578,
    };
    static const u32 category03_null_id_tbl[10] = {
        567,
        568,
        569,
        570,
        571,
        572,
        573,
        574,
        566,
        579,
    };
    initScreenCmnInst(&mScreen[1], org_inst_id_tbl);
    initScreenTree(1, tree_inst_id_tbl);
    initScreenCircle(1, 0, category00_null_id_tbl);
    initScreenCircle(1, 1, category01_null_id_tbl);
    initScreenCircle(1, 2, category02_null_id_tbl);
    initScreenCircle(1, 3, category03_null_id_tbl);
    if (mScreen[1].pScreen != nullptr) {
        mScreen[1].pScreen->setPositionY(mScreen[1].pScreen->mPosition.y - mScreenSize);
    }
    mScreen[1].SetFrame = 1.0f;
}

void uGUIDogmaOrb::initScreen2() {
    static const u32 org_inst_id_tbl[9] = {
        580,
        587,
        588,
        799,
        593,
        591,
        800,
        592,
        594,
    };
    static const u32 tree_inst_id_tbl[8] = {
        582,
        583,
        584,
        585,
        586,
        633,
        581,
        778,
    };
    static const u32 category00_null_id_tbl[10] = {
        596,
        597,
        598,
        599,
        600,
        601,
        602,
        603,
        595,
        631,
    };
    static const u32 category01_null_id_tbl[10] = {
        605,
        606,
        607,
        608,
        609,
        610,
        611,
        612,
        604,
        632,
    };
    static const u32 category02_null_id_tbl[10] = {
        614,
        615,
        616,
        617,
        618,
        619,
        620,
        621,
        613,
        634,
    };
    static const u32 category03_null_id_tbl[10] = {
        623,
        624,
        625,
        626,
        627,
        628,
        629,
        630,
        622,
        635,
    };
    initScreenCmnInst(&mScreen[2], org_inst_id_tbl);
    initScreenTree(2, tree_inst_id_tbl);
    initScreenCircle(2, 0, category00_null_id_tbl);
    initScreenCircle(2, 1, category01_null_id_tbl);
    initScreenCircle(2, 2, category02_null_id_tbl);
    initScreenCircle(2, 3, category03_null_id_tbl);
    if (mScreen[2].pScreen != nullptr) {
        mScreen[2].pScreen->setPositionY(mScreen[2].pScreen->mPosition.y + (mScreenSize * -2.0f));
    }
    mScreen[2].SetFrame = 2.0f;
}

void uGUIDogmaOrb::initScreen3() {
    static const u32 org_inst_id_tbl[9] = {
        718,
        725,
        726,
        799,
        731,
        729,
        800,
        730,
        732,
    };
    static const u32 tree_inst_id_tbl[8] = {
        720,
        721,
        722,
        723,
        724,
        771,
        719,
        779,
    };
    static const u32 category00_null_id_tbl[10] = {
        734,
        735,
        736,
        737,
        738,
        739,
        740,
        741,
        733,
        769,
    };
    static const u32 category01_null_id_tbl[10] = {
        743,
        744,
        745,
        746,
        747,
        748,
        749,
        750,
        742,
        770,
    };
    static const u32 category02_null_id_tbl[10] = {
        752,
        753,
        754,
        755,
        756,
        757,
        758,
        759,
        751,
        772,
    };
    static const u32 category03_null_id_tbl[10] = {
        761,
        762,
        763,
        764,
        765,
        766,
        767,
        768,
        760,
        773,
    };
    initScreenCmnInst(&mScreen[3], org_inst_id_tbl);
    initScreenTree(3, tree_inst_id_tbl);
    initScreenCircle(3, 0, category00_null_id_tbl);
    initScreenCircle(3, 1, category01_null_id_tbl);
    initScreenCircle(3, 2, category02_null_id_tbl);
    initScreenCircle(3, 3, category03_null_id_tbl);
    if (mScreen[3].pScreen != nullptr) {
        mScreen[3].pScreen->setPositionY(mScreen[3].pScreen->mPosition.y + (mScreenSize * -3.0f));
    }
    mScreen[3].SetFrame = 3.0f;
}

void uGUIDogmaOrb::initRequest() {
    mStatus = 1;
    if (mIsPlayer) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetDogmaOrb(true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnDogmaOrb(static_cast<u32>(mPawnId), true));
    }
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
    updateGuide();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateWaitServer);
    mRoutine = 0;
}

void uGUIDogmaOrb::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatAlpha(1.0f);
    if (mIsPlayer) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetDogmaOrb(true));
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityCost(true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnDogmaOrb(static_cast<u32>(mPawnId), true));
    }
    if (mIsBuyNow) {
        sQuestManagerExt::getInstance()->notifyDogmaOrb();
    }
    this->uGUIBase::kill();
    if (mpDialog != nullptr) {
        mpDialog->kill();
        mpDialog = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandle, 4u);
}

void uGUIDogmaOrb::moveInput() {
    if (mpDialog != nullptr) {
        if (mpDialog->mResult != RESULT_EXIT) {
            return;
        } else {
            if (mpDialog->getChoicePos(-1) == 0) {
                setInputEvent(70u);
            }
            if (mpDialog != nullptr) {
                mpDialog->mEndType = 0;
                mpDialog->end();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            return;
        }
    } else {
        s32 savemoveofs = mCircleCursorMoveOfs;
        if (mStatus == 0) {
            if (mpCtrl != nullptr) {
                mpCtrl->execute();
            }
            if (mpGaugeCtrl != nullptr) {
                mpGaugeCtrl->execute();
            }
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->execute();
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->execute();
            }
        }
        if (savemoveofs != 0) {
            if ((mpCircleCtrl->mKeyInfoBuff[2] & 1) == 0) {
                if ((mpCircleCtrl->mKeyInfoBuff[3] & 1) == 0) {
                    if ((mpCircleCtrl->mKeyInfoBuff[0] & 1) == 0) {
                        if ((mpCircleCtrl->mKeyInfoBuff[1] & 1) == 0) {
                            mCircleCursorMoveOfs = 0;
                        }
                    }
                }
            }
        }
        return;
    }
}

__attribute__((weak)) void uGUIDogmaOrb::moveEvent() {
    DDON_STUB("uGUIDogmaOrb::moveEvent")
    /* stub */
}

void uGUIDogmaOrb::toOperateScreen() {
    mMode = MODE_OPERATE_SCREEN;
    for (u32 idx = 0; idx < CATEGORY_NUM; idx++) {
        updateCategoryFocusDisp(mNowScreenNo, idx);
    }
    updateScreenCursor();
    updateGuide();
    setCtrlStatus();
}

void uGUIDogmaOrb::updateScroll() {
    enum {
        RNO_INIT = 0,
        RNO_SCROLL = 1,
    };
    switch (mRoutine) {
    case RNO_INIT: {
        mRoutine = RNO_SCROLL;
        mCount = 10.0f;
        if (mpCursor != nullptr) {
            mpCursor->setVisible(false);
        }
        if (mpDogmaOrbNumPlate != nullptr) {
            mpDogmaOrbNumPlate->setVisible(false);
        }
        if (mpDogmaOrbNamePlate != nullptr) {
            mpDogmaOrbNamePlate->setVisible(false);
        }
        requestSe(4);
        break;
    }
    case RNO_SCROLL: {
        mCount -= sMain::getInstance()->getDeltaTime();
        if (mCount <= 0.0f) {
            mCount = 0.0f;
            mStatus = 0;
            setNextFunc(&uGUIDogmaOrb::updateWait);
            initCategoryCursorPos();
            updateScreenCursor();
            if (mpDogmaOrbNumPlate != nullptr) {
                mpDogmaOrbNumPlate->setVisible(true);
            }
            if (mpDogmaOrbNamePlate != nullptr) {
                mpDogmaOrbNamePlate->setVisible(true);
            }
            if (!isFreeScreen(static_cast<u32>(mNowScreenNo))) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 14),
                    1, nullptr, nullptr, 0, 0, true);
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            if (mScreen[i].pScreen != nullptr) {
                f32 ofs = mScreenSize * static_cast<f32>(mOldScreenNo - mNowScreenNo) * mCount / 10.0f;
                mScreen[i].pScreen->setPositionY(ofs + mScreenSize * static_cast<f32>(mNowScreenNo - i));
            }
        }
        if (mpScreenBarCursor != nullptr) {
            f32 ofs = mScreenBarCursorMoveDist * static_cast<f32>(mOldScreenNo - mNowScreenNo) * mCount / 10.0f;
            f32 bpos = mScreenBarCursorMoveDist * static_cast<f32>(mNowScreenNo) + mScreenBarCursorBaseY;
            f32 pos = ofs + bpos;
            mpScreenBarCursor->setPositionY(pos);
        }
        break;
    }
    }
    mgrMoveScreenX();
}

__attribute__((weak)) void uGUIDogmaOrb::updateCategoryFocusDisp(s32 ScreenNo, s32 CategoryNo) {
    DDON_STUB("uGUIDogmaOrb::updateCategoryFocusDisp")
    /* stub */
}

bool uGUIDogmaOrb::getSkillRequestServer() {
    if (mCategoryPos <= 3) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->devoteOrb(mScreen[mNowScreenNo].Circle[mCategoryPos].Icon[mpCircleCtrl->getCurrentPos()].ElementId);
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->devoteOrb(mScreen[mNowScreenNo].IconL[mpTreeCtrl->getCurrentPos()].ElementId);
}

void uGUIDogmaOrb::getSkillCallBack() {
    mStatus = 2;
    mpAnimInst = nullptr;
    mIsBuyNow = true;
    setNextFuncWithClearRoutine<uGUIDogmaOrb>(&uGUIDogmaOrb::updateWaitAnimation);
    if (mCategoryPos <= 3) {
        startGaugeUp();
    } else {
        requestSe(20u);
    }
    setGetSkillIcon();
    setSkillBuyed();
    updateBarPercent();
    updateDogmaOrbNum();
}

bool uGUIDogmaOrb::getPawnSkillRequestServer() {
    if (mCategoryPos <= 3) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->devotePawnOrb(static_cast<u32>(mPawnId), mScreen[mNowScreenNo].Circle[mCategoryPos].Icon[mpCircleCtrl->getCurrentPos()].ElementId);
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->devotePawnOrb(static_cast<u32>(mPawnId), mScreen[mNowScreenNo].IconL[mpTreeCtrl->getCurrentPos()].ElementId);
}

void uGUIDogmaOrb::evDecide() {
    if (!isFreeScreen(mNowScreenNo)) {
        sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
        pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 14), 1, nullptr, nullptr, 0, 0, true);
        return;
    }
    _SCRN_INST* pscrn = &mScreen[mNowScreenNo];
    if (mCategoryPos < CATEGORY_CIRCLE_NUM) {
        if (mpCircleCtrl != nullptr) {
            if (pscrn->Circle[mCategoryPos].Icon[mpCircleCtrl->getCurrentPos()].IsBuyed) {
                sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
                pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 9), 1, nullptr, nullptr, 0, 0, true);
                return;
            }
            if (!isBuyCircleSkill()) {
                sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
                pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 18), 1, nullptr, nullptr, 0, 0, true);
                return;
            }
            if (pscrn->Circle[mCategoryPos].Icon[mpCircleCtrl->getCurrentPos()].Price <= sItemManager::getInstance()->getDogma()) {
                setDialog();
                return;
            }
        }
        sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
        pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 15), 1, nullptr, nullptr, 0, 0, true);
    } else {
        if (mpTreeCtrl != nullptr) {
            if (pscrn->IconL[mpTreeCtrl->getCurrentPos()].IsBuyed) {
                sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
                pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 9), 1, nullptr, nullptr, 0, 0, true);
                return;
            }
            if (isBuyTreeSkill()) {
                setDialog();
                return;
            }
            sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
            if (mpTreeCtrl->getCurrentPos() == 0) {
                pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 16), 1, nullptr, nullptr, 0, 0, true);
            } else {
                pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 17), 1, nullptr, nullptr, 0, 0, true);
            }
            return;
        }
        sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
        pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 17), 1, nullptr, nullptr, 0, 0, true);
    }
}

__attribute__((weak)) void uGUIDogmaOrb::updateExplain() {
    DDON_STUB("uGUIDogmaOrb::updateExplain")
    /* stub */
}

void uGUIDogmaOrb::releaseCallBack() {
    setParam();
    
    for (u32 idx = 0; idx < SCREEN_NUM; ++idx) {
        initScreenDisp(idx);
    }
    
    updateDogmaOrbNum();
    updateBar();
    updateScreenCursor();
    startBGEffect();
    
    mStatus = STATUS_NONE;
    
    setVisible(true);
    
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    if (mpGaugeCtrl != nullptr) {
        mpGaugeCtrl->setFocus(true);
    }
    if (mpCircleCtrl != nullptr) {
        mpCircleCtrl->setFocus(true);
    }
    if (mpTreeCtrl != nullptr) {
        mpTreeCtrl->setFocus(true);
    }
    
    setCtrlStatus();
}

void uGUIDogmaOrb::setParam() {
    const cGUIExtNetMgr::DogmaOrbInfo* pinfo;
    if (mIsPlayer) {
        pinfo = static_cast<sGUIExt*>(sGUI::getInstance())->getDogmaOrbInfo();
    } else {
        pinfo = static_cast<sGUIExt*>(sGUI::getInstance())->getPawnDogmaOrbInfo();
    }
    for (u32 idx = 0; idx < SCREEN_NUM; idx++) {
        const cGUIExtNetMgr::DogmaOrbInfo* ppageinfo = &pinfo[idx];
        for (u32 branch_no = 0; branch_no < CATEGORY_CIRCLE_NUM; branch_no++) {
            for (u32 skill_no = 0; skill_no < CIRCLE_ICON_NUM; skill_no++) {
                mScreen[idx].Circle[branch_no].Icon[skill_no].IsBuyed = ppageinfo->Branch[branch_no].check(skill_no);
            }
        }
        for (u32 skill_no = 0; skill_no < TREE_ICON_NUM; skill_no++) {
            mScreen[idx].IconL[skill_no].IsBuyed = ppageinfo->Tree.check(skill_no);
        }
    }
}

void uGUIDogmaOrb::initScreenDisp(s32 ScreenNo) {
    initCategoryDisp(ScreenNo, 0);
    updateCategoryFocusDisp(ScreenNo, 0);
    initCategoryDisp(ScreenNo, 1);
    updateCategoryFocusDisp(ScreenNo, 1);
    initCategoryDisp(ScreenNo, 2);
    updateCategoryFocusDisp(ScreenNo, 2);
    initCategoryDisp(ScreenNo, 3);
    updateCategoryFocusDisp(ScreenNo, 3);
    initCategoryDisp(ScreenNo, 4);
    updateCategoryFocusDisp(ScreenNo, 4);
}

void uGUIDogmaOrb::startBGEffect() {
    sEffectExt::EfcParam param;
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpEfcRes, 0, param, static_cast<uDDOModel*>(nullptr), &mEfcHandle);
    if (mpEfcRes == nullptr) {
        return;
    }
    mpEfcRes->release();
    mpEfcRes = nullptr;
}

void uGUIDogmaOrb::setCtrlStatus() {
    if (mMode == 1) {
        if (mpCtrl != nullptr) {
            mpCtrl->mCtrlF = mpCtrl->mCtrlF | 8u;
        }
        if (mpGaugeCtrl != nullptr) {
            mpGaugeCtrl->mCtrlF = mpGaugeCtrl->mCtrlF | 8u;
        }
        if (mCategoryPos <= 3) {
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF | 8u;
            }
        } else {
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF | 8u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        if (mMode == 0) {
            if (mpCtrl != nullptr) {
                mpCtrl->mCtrlF = mpCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpGaugeCtrl != nullptr) {
                mpGaugeCtrl->mCtrlF = mpGaugeCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF | 8u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF | 8u;
            }
        }
    }
}

void uGUIDogmaOrb::updateWaitAnimation() {
    mgrMoveScreenX();
    if (mpAnimInst != nullptr) {
        if (!mpAnimInst->isAnimationEnd()) {
            return;
        }
    }
    if (isGetAllSkill(mNowScreenNo, mCategoryPos)) {
        mpAnimInst = setCircleGetAllSkill();
    }
    for (u32 screen = 0; screen < SCREEN_NUM; screen++) {
        for (u32 category = 0; category < CATEGORY_NUM; category++) {
            updateCategoryFocusDisp(screen, category);
        }
    }
    mStatus = STATUS_NONE;
    mpAnimInst = nullptr;
    setNextFuncWithClearRoutine<uGUIDogmaOrb>(&uGUIDogmaOrb::updateWait);
}

void uGUIDogmaOrb::startGaugeUp() {
    if (mpCircleCtrl == nullptr) {
        return;
    }
    _CIRCLE_INST* pcircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
    s32 no = mpCircleCtrl->getCurrentPos();
    if (!pcircle->IsFullGauge[no]) {
        pcircle->IsFullGauge[no] = true;
        if (pcircle->pGauge[no] != nullptr) {
            mpAnimInst = pcircle->pGauge[no];
            pcircle->pGauge[no]->setSequenceId(1000023u);
        }
    }
    no = (no + 1) % CIRCLE_GAUGE_NUM;
    if (!pcircle->IsFullGauge[no]) {
        pcircle->IsFullGauge[no] = true;
        if (pcircle->pGauge[no] != nullptr) {
            mpAnimInst = pcircle->pGauge[no];
            pcircle->pGauge[no]->setSequenceId(1000024u);
        }
    }
    requestSe(11u);
}

void uGUIDogmaOrb::setGetSkillIcon() {
    _ICON_INST& icon = mCategoryPos >= 4 ? mScreen[mNowScreenNo].IconL[mpTreeCtrl != nullptr ? mpTreeCtrl->getCurrentPos() : 0]
                                         : mScreen[mNowScreenNo].Circle[mCategoryPos].Icon[mpCircleCtrl != nullptr ? mpCircleCtrl->getCurrentPos() : 0];
    cGUIInstAnimation* const inst_icon_open = icon.pIconOpen;
    if (inst_icon_open != nullptr) {
        inst_icon_open->setVisible(true);
        inst_icon_open->setExecute(true);
        inst_icon_open->setSequenceId(5);
        inst_icon_open->setCurrentFrame(0.0f, true);
    }
}

void uGUIDogmaOrb::setSkillBuyed() {
    if (mCategoryPos < CATEGORY_CIRCLE_NUM) {
        _CIRCLE_INST* pcircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
        u32 pos = 0;
        if (mpCircleCtrl != nullptr) {
            pos = mpCircleCtrl->getCurrentPos();
        }
        pcircle->Icon[pos].IsBuyed = true;
        u32 type = pcircle->Icon[pos].Type;
        u32 value = pcircle->Icon[pos].AddNum;
        u32 id = pcircle->Icon[pos].TypeValue;
        if (type != 19) {
            if (value != 0) {
                MtString str;
                str.format("%d", value);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 19),
                    0,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1),
                    str,
                    0,
                    0,
                    true);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20),
                    0,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1),
                    nullptr,
                    0,
                    0,
                    true);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20),
                0,
                static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id),
                nullptr,
                0,
                0,
                true);
        }
    } else {
        _SCRN_INST* pscrn = &mScreen[mNowScreenNo];
        u32 pos = 0;
        if (mpTreeCtrl != nullptr) {
            pos = mpTreeCtrl->getCurrentPos();
        }
        pscrn->IconL[pos].IsBuyed = true;
        u32 type = pscrn->IconL[pos].Type;
        u32 value = pscrn->IconL[pos].AddNum;
        u32 id = pscrn->IconL[pos].TypeValue;
        if (type != 19) {
            if (value != 0) {
                MtString str;
                str.format("%d", value);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 19),
                    0,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1),
                    str,
                    0,
                    0,
                    true);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20),
                    0,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1),
                    nullptr,
                    0,
                    0,
                    true);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20),
                0,
                static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id),
                nullptr,
                0,
                0,
                true);
        }
    }
}

void uGUIDogmaOrb::updateBarPercent() {
    cGUIObjMessage* pmsg = nullptr;
    s32 point = 0;
    s32 allpoint = 0;
    
    for (u32 idx = 0; idx < 4; ++idx) {
        if (mpScreenBar[idx] == nullptr) {
            continue;
        }
    
        if (!isFreeScreen(idx)) {
            mpScreenBar[idx]->setSequenceId(1000020);
        }
    
        pmsg = static_cast<cGUIObjMessage*>(mpScreenBar[idx]->getObjectFromId(16));
        if (pmsg == nullptr) {
            continue;
        }
    
        point = getBuyedSkillNum(idx);
        allpoint += point;
        setMsgAnalyzerWork(0, (point * 100) / 37);
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5), 0, false);
    }
    
    if (mpScreenBarAllPar != nullptr) {
        setMsgAnalyzerWork(0, (allpoint * 100) / 148);
        setObjectMessage(mpScreenBarAllPar, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5), 0, false);
    }
}

void uGUIDogmaOrb::updateWait() {
    f32 t0 = mAimCounter;
    if (0.0f >= t0) {
    } else {
        mAimCounter = t0 - mDeltaTime;
        if (0.0f >= mAimCounter) {
            mPos.x = mAimPosX;
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - mAimPosX);
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mAimPosX);
                }
            }
        } else {
            mPos.x = mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f));
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                }
            }
        }
    }
    updatePointerPos();
}

void uGUIDogmaOrb::updatePointerPos() {
    if (mStatus != STATUS_NONE) {
        return;
    }
    MtVector2 pos = MtVector2::Zero;
    switch (mMode) {
        case MODE_OPERATE_SCREEN: {
            cGUIInstNull* const inst_null = mCategoryPos <= 3 ? mScreen[mNowScreenNo].Circle[mCategoryPos].pNull : mScreen[mNowScreenNo].pTreeCursorNull;
            if (inst_null != nullptr) {
                pos = cGUIUtility::getScreenPos(inst_null);
            }
            break;
        }
        case MODE_OPERATE_CATEGORY: {
            _ICON_INST& icon = mCategoryPos <= 3 ? mScreen[mNowScreenNo].Circle[mCategoryPos].Icon[mpCircleCtrl != nullptr ? mpCircleCtrl->mCurrentPos : 0]
                                                 : mScreen[mNowScreenNo].IconL[mpTreeCtrl != nullptr ? mpTreeCtrl->mCurrentPos : 0];
            cGUIObjNull* const obj_null = icon.IsBuyed ? icon.pNullPointerOpened : icon.pNullPointerClosed;
            if (obj_null != nullptr) {
                pos = cGUIUtility::getScreenPos(obj_null);
            }
            break;
        }
    }
    if (pos != MtVector2::Zero) {
        pos += MtVector2(mPos.x, mPos.y);
        setPointerPosReq(pos);
    }
}

void uGUIDogmaOrb::updateWaitServer() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
        return;
    }
    setOrbInfo(0u);
    setOrbInfo(1u);
    setOrbInfo(2u);
    setOrbInfo(3u);
    releaseCallBack();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateWait);
    mRoutine = 0;
}

void uGUIDogmaOrb::setOrbInfo(u32 PageNo) {
    rGUIDogmaOrb* ptreeinfo = nullptr;
    rGUIDogmaOrb** pbranchinfo = nullptr;
    
    if (mIsPlayer) {
        ptreeinfo = mpDogmaOrbTreeRes[0][PageNo];
        pbranchinfo = mpDogmaOrbBranchRes[0][PageNo];
    } else {
        ptreeinfo = mpDogmaOrbTreeRes[1][PageNo];
        pbranchinfo = mpDogmaOrbBranchRes[1][PageNo];
    }
    
    _SCRN_INST* pscrn = &mScreen[PageNo];
    
    for (u32 idx = 0; idx < ptreeinfo->getDataNum(); idx++) {
        pscrn->IconL[idx].SetFrame = static_cast<f32>(ptreeinfo->getData(idx)->mIconNo);
        pscrn->IconL[idx].ElementId = ptreeinfo->getData(idx)->mElementId;
        pscrn->IconL[idx].Price = ptreeinfo->getData(idx)->mRequireOrb;
        pscrn->IconL[idx].Type = ptreeinfo->getData(idx)->mParamType;
        pscrn->IconL[idx].TypeValue = ptreeinfo->getData(idx)->mParamId;
        pscrn->IconL[idx].AddNum = ptreeinfo->getData(idx)->mParamValue;
    }
    
    for (u32 category = 0; category < 4; category++) {
        _CIRCLE_INST* pcircle = &pscrn->Circle[category];
        for (u32 idx = 0; idx < pbranchinfo[category]->getDataNum(); idx++) {
            pcircle->Icon[idx].SetFrame = static_cast<f32>(pbranchinfo[category]->getData(idx)->mIconNo);
            pcircle->Icon[idx].ElementId = pbranchinfo[category]->getData(idx)->mElementId;
            pcircle->Icon[idx].Price = pbranchinfo[category]->getData(idx)->mRequireOrb;
            pcircle->Icon[idx].Type = pbranchinfo[category]->getData(idx)->mParamType;
            pcircle->Icon[idx].TypeValue = pbranchinfo[category]->getData(idx)->mParamId;
            pcircle->Icon[idx].AddNum = pbranchinfo[category]->getData(idx)->mParamValue;
        }
    }
}

void uGUIDogmaOrb::updateExit() {
    f32 t0 = mAimCounter;
    if (0.0f >= t0) {
    } else {
        mAimCounter = t0 - mDeltaTime;
        if (0.0f >= mAimCounter) {
            mPos.x = mAimPosX;
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - mAimPosX);
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mAimPosX);
                }
            }
        } else {
            mPos.x = mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f));
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                }
            }
        }
    }
    end();
}

cGUIInstAnimation* uGUIDogmaOrb::setCircleGetAllSkill() {
    if (mCategoryPos <= CATEGORY_POS_UR) {
        _CIRCLE_INST* pcircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
        pcircle->IsGetAllSkill = true;
        if (pcircle->pBG != nullptr) {
            s32 seqid = 0;
            switch (mNowScreenNo) {
                case CATEGORY_POS_UL:
                    seqid = 1000022;
                    break;
                case CATEGORY_POS_DL:
                    seqid = 1000025;
                    break;
                case CATEGORY_POS_DR:
                    seqid = 1000026;
                    break;
                case CATEGORY_POS_UR:
                    seqid = 1000027;
                    break;
                default:
                    return nullptr;
            }
            pcircle->pBG->setSequenceId(static_cast<u32>(seqid));
            requestSe(12u);
        }
        return pcircle->pBG;
    } else {
        _SCRN_INST* pscrn = &mScreen[mNowScreenNo];
        pscrn->IsGetTreeAllSkill = true;
        if (pscrn->pTree != nullptr) {
            s32 seqid = 0;
            switch (mNowScreenNo) {
                case CATEGORY_POS_UL:
                    seqid = 1000022;
                    break;
                case CATEGORY_POS_DL:
                    seqid = 1000025;
                    break;
                case CATEGORY_POS_DR:
                    seqid = 1000026;
                    break;
                case CATEGORY_POS_UR:
                    seqid = 1000027;
                    break;
                default:
                    return nullptr;
            }
            pscrn->pTree->setSequenceId(static_cast<u32>(seqid));
            pscrn->pTree->setCurrentFrame(pscrn->SetFrame, true);
            requestSe(21u);
        }
        return pscrn->pTree;
    }
}

void uGUIDogmaOrb::initScreenCmnInst(uGUIDogmaOrb::_SCRN_INST* pScrnInst, const u32* pInstIdTbl) {
    pScrnInst->pScreen = static_cast<cGUIInstNull*>(getInstance(*pInstIdTbl, false));
    cGUIInstance* t0 = getInstance(pInstIdTbl[1], false);
    if ((pScrnInst->IconLOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t0)) == nullptr) {
        cGUIInstance* t1 = getInstance(pInstIdTbl[2], false);
        if ((pScrnInst->IconLOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t1)) == nullptr) {
            cGUIInstance* t2 = getInstance(pInstIdTbl[3], false);
            if ((pScrnInst->IconLOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t2)) == nullptr) {
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            } else {
                t2->setVisible(false);
                pScrnInst->IconLOrg.pIconOpen->setExecute(false);
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            t1->setVisible(false);
            pScrnInst->IconLOrg.pIconOpened->setExecute(false);
            cGUIInstance* t2 = getInstance(pInstIdTbl[3], false);
            if ((pScrnInst->IconLOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t2)) == nullptr) {
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            } else {
                t2->setVisible(false);
                pScrnInst->IconLOrg.pIconOpen->setExecute(false);
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        t0->setVisible(false);
        pScrnInst->IconLOrg.pIconClosed->setExecute(false);
        cGUIInstance* t1 = getInstance(pInstIdTbl[2], false);
        if ((pScrnInst->IconLOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t1)) == nullptr) {
            cGUIInstance* t2 = getInstance(pInstIdTbl[3], false);
            if ((pScrnInst->IconLOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t2)) == nullptr) {
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            } else {
                t2->setVisible(false);
                pScrnInst->IconLOrg.pIconOpen->setExecute(false);
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            t1->setVisible(false);
            pScrnInst->IconLOrg.pIconOpened->setExecute(false);
            cGUIInstance* t2 = getInstance(pInstIdTbl[3], false);
            if ((pScrnInst->IconLOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t2)) == nullptr) {
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            } else {
                t2->setVisible(false);
                pScrnInst->IconLOrg.pIconOpen->setExecute(false);
                cGUIInstance* t3 = getInstance(pInstIdTbl[4], false);
                if ((pScrnInst->IconSOrg.pIconClosed = static_cast<cGUIInstAnimation*>(t3)) == nullptr) {
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                } else {
                    setInstanceExecuteTree(t3, false);
                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconClosed), false);
                    cGUIInstance* t4 = getInstance(pInstIdTbl[5], false);
                    if ((pScrnInst->IconSOrg.pIconOpened = static_cast<cGUIInstAnimation*>(t4)) == nullptr) {
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    } else {
                        t4->setVisible(false);
                        pScrnInst->IconSOrg.pIconOpened->setExecute(false);
                        cGUIInstance* t5 = getInstance(pInstIdTbl[6], false);
                        if ((pScrnInst->IconSOrg.pIconOpen = static_cast<cGUIInstAnimation*>(t5)) == nullptr) {
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        } else {
                            setInstanceExecuteTree(t5, false);
                            setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pIconOpen), false);
                            cGUIInstance* t6 = getInstance(pInstIdTbl[7], false);
                            if ((pScrnInst->IconSOrg.pPoint = static_cast<cGUIInstAnimation*>(t6)) == nullptr) {
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            } else {
                                setInstanceExecuteTree(t6, false);
                                setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->IconSOrg.pPoint), false);
                                cGUIInstance* t7 = getInstance(pInstIdTbl[8], false);
                                if ((pScrnInst->pGaugeOrg = static_cast<cGUIInstAnimation*>(t7)) != nullptr) {
                                    setInstanceExecuteTree(t7, false);
                                    setInstanceVisibleTree(static_cast<cGUIInstance*>(pScrnInst->pGaugeOrg), false);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uGUIDogmaOrb::initScreenTree(s32 ScreenNo, const u32* pInstIdTbl) {
    cGUIInstNull* pnull = nullptr;
    _SCRN_INST* pscrn = &mScreen[ScreenNo];
    
    getCastInstance(pscrn->pTree, pInstIdTbl[TREE_ICON_NUM]);
    getCastInstance(pscrn->pTreeNull, pInstIdTbl[TREE_ICON_NUM + 1]);
    getCastInstance(pscrn->pTreeCursorNull, pInstIdTbl[TREE_ICON_NUM + 2]);
    
    if (pscrn->IconLOrg.pIconClosed == nullptr ||
        pscrn->IconLOrg.pIconOpened == nullptr ||
        pscrn->IconLOrg.pIconOpen == nullptr ||
        mpIconOpenL == nullptr) {
        return;
    }
    
    for (u32 idx = 0; idx < TREE_ICON_NUM; idx++) {
        getCastInstance(pnull, pInstIdTbl[idx]);
        pscrn->IconL[idx].pNull = pnull;
        pscrn->IconL[idx].SetFrame = getIconLFrame(ScreenNo, static_cast<s32>(idx));
        if (pnull != nullptr) {
            applyCast(pscrn->IconL[idx].pIconClosed, ManageDuplicate(pscrn->IconLOrg.pIconClosed, pnull));
            applyCast(pscrn->IconL[idx].pIconOpened, ManageDuplicate(pscrn->IconLOrg.pIconOpened, pnull));
            if (idx == 0) {
                applyCast(pscrn->IconL[idx].pIconOpen, ManageDuplicate(mpIconOpenL, pnull));
            } else {
                applyCast(pscrn->IconL[idx].pIconOpen, ManageDuplicate(pscrn->IconLOrg.pIconOpen, pnull));
            }
        }
    
        getCastObject(pscrn->IconL[idx].pNullPointerClosed, pscrn->IconL[idx].pIconClosed, 15);
        getCastObject(pscrn->IconL[idx].pNullPointerOpened, pscrn->IconL[idx].pIconOpened, 15);
    
        if (mpTreeCtrl != nullptr) {
            mpTreeCtrl->addMouseTouchListLight(
                pscrn->IconL[idx].pIconClosed,
                getObjectFromId(pscrn->IconL[idx].pIconClosed, 11),
                static_cast<s32>(idx),
                -1);
            mpTreeCtrl->addMouseTouchListLight(
                pscrn->IconL[idx].pIconOpened,
                getObjectFromId(pscrn->IconL[idx].pIconOpened, 11),
                static_cast<s32>(idx),
                -1);
        }
    }
}

void uGUIDogmaOrb::initScreenCircle(s32 ScreenNo, s32 CircleNo, const u32* pInstIdTbl) {
    cGUIInstNull* pnull;
    _SCRN_INST* pscrn = &mScreen[ScreenNo];
    _CIRCLE_INST* pcategory = &pscrn->Circle[CircleNo];
    
    for (u32 idx = 0; idx < CIRCLE_GAUGE_NUM; ++idx) {
        pcategory->pGauge[idx] = nullptr;
    }
    
    getCastInstance(pcategory->pNull, pInstIdTbl[8]);
    getCastInstance(pcategory->pBG, pInstIdTbl[9]);
    
    if (pscrn->IconSOrg.pIconClosed == nullptr ||
        pscrn->IconSOrg.pIconOpened == nullptr ||
        pscrn->IconSOrg.pPoint == nullptr ||
        pscrn->pGaugeOrg == nullptr) {
        return;
    }
    
    for (u32 idx = 0; idx < CIRCLE_ICON_NUM; ++idx) {
        getCastInstance(pnull, pInstIdTbl[idx]);
        pcategory->Icon[idx].pNull = pnull;
        pcategory->Icon[idx].SetFrame = getIconSFrame(ScreenNo, CircleNo, idx);
        if (pnull != nullptr) {
            applyCast(pcategory->Icon[idx].pIconClosed, ManageDuplicate(pscrn->IconSOrg.pIconClosed, pnull));
            applyCast(pcategory->Icon[idx].pIconOpened, ManageDuplicate(pscrn->IconSOrg.pIconOpened, pnull));
            applyCast(pcategory->Icon[idx].pIconOpen, ManageDuplicate(pscrn->IconSOrg.pIconOpen, pnull));
            applyCast(pcategory->Icon[idx].pPoint, ManageDuplicate(pscrn->IconSOrg.pPoint, pnull));
            getCastObject(pcategory->Icon[idx].pNullPointerClosed, pcategory->Icon[idx].pIconClosed, 15);
            getCastObject(pcategory->Icon[idx].pNullPointerOpened, pcategory->Icon[idx].pIconOpened, 15);
        }
        if (mpCircleCtrl != nullptr) {
            mpCircleCtrl->addMouseTouchListLight(
                pcategory->Icon[idx].pIconClosed,
                getObjectFromId(pcategory->Icon[idx].pIconClosed, 22),
                idx,
                CircleNo);
            mpCircleCtrl->addMouseTouchListLight(
                pcategory->Icon[idx].pIconOpened,
                getObjectFromId(pcategory->Icon[idx].pIconOpened, 22),
                idx,
                CircleNo);
        }
    }
    
    for (u32 idx = 0; idx < CIRCLE_GAUGE_NUM; ++idx) {
        if (pcategory->pNull != nullptr) {
            applyCast(pcategory->pGauge[idx], ManageDuplicate(pscrn->pGaugeOrg, pcategory->pNull));
            if (pcategory->pGauge[idx] != nullptr) {
                setInstanceExecuteTree(pcategory->pGauge[idx], true);
                setInstanceVisibleTree(pcategory->pGauge[idx], true);
                pcategory->pGauge[idx]->setRotationZ(static_cast<f32>(idx * 45));
            }
        }
    }
}

void uGUIDogmaOrb::setDialog() {
    if (mpDialog != nullptr) {
        mpDialog->exitGUI();
    }
    mpDialog = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    
    if (mpCircleCtrl == nullptr || mpTreeCtrl == nullptr) {
        return;
    }
    
    u32 defPos = 0;
    
    mpDialog = new (16u) uGUISystemMsg(0, 0, false);
    if (mpDialog == nullptr) {
        return;
    }
    
    if (mCategoryPos < CATEGORY_CIRCLE_NUM) {
        _CIRCLE_INST* pcircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
        u32 type = pcircle->Icon[mpCircleCtrl->mCurrentPos].Type;
        u32 value = pcircle->Icon[mpCircleCtrl->mCurrentPos].AddNum;
        u32 id = pcircle->Icon[mpCircleCtrl->mCurrentPos].TypeValue;
        u32 price = static_cast<u32>(pcircle->Icon[mpCircleCtrl->mCurrentPos].Price);
    
        if (type != 19) {
            if (value != 0) {
                mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1), -1);
                mpDialog->setMsgAnalyzeWorkText(1, value, -1);
                mpDialog->setMsgAnalyzeWorkText(2, price, -1);
                if (isNoBuyCircleSkill()) {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3), -1);
                    defPos = 1;
                } else {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1), -1);
                    defPos = 0;
                }
            } else {
                mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1), -1);
                mpDialog->setMsgAnalyzeWorkText(1, price, -1);
                if (isNoBuyCircleSkill()) {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), -1);
                    defPos = 1;
                } else {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2), -1);
                    defPos = 0;
                }
            }
        } else {
            mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id), -1);
            mpDialog->setMsgAnalyzeWorkText(1, price, -1);
            if (isNoBuyCircleSkill()) {
                mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), -1);
                defPos = 1;
            } else {
                mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2), -1);
                defPos = 0;
            }
        }
    } else {
        _SCRN_INST* pscrn = &mScreen[mNowScreenNo];
        u32 type = pscrn->IconL[mpTreeCtrl->mCurrentPos].Type;
        u32 value = pscrn->IconL[mpTreeCtrl->mCurrentPos].AddNum;
        u32 id = pscrn->IconL[mpTreeCtrl->mCurrentPos].TypeValue;
    
        if (type != 19) {
            if (value != 0) {
                mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1), -1);
                mpDialog->setMsgAnalyzeWorkText(1, value, -1);
                if (mpTreeCtrl->mCurrentPos != 0) {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 11), -1);
                } else {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 21), -1);
                }
            } else {
                mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, type - 1), -1);
                if (mpTreeCtrl->mCurrentPos != 0) {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10), -1);
                } else {
                    mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12), -1);
                }
            }
        } else {
            mpDialog->setMsgAnalyzeWorkText(0, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id), -1);
            mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10), -1);
        }
    }
    
    mpDialog->setMode(uGUISystemMsg::MODE_YON);
    mpDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6), 0, nHuman::JOB_ID_NONE, -1, true);
    mpDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7), 0, nHuman::JOB_ID_NONE, -1, true);
    mpDialog->setDefaultChoicePos(defPos, -1);
    mpDialog->setCancelChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpDialog, getUnitGroup());
}

__attribute__((weak)) void uGUIDogmaOrb::initCategoryDisp(s32 ScreenNo, s32 CategoryNo) {
    if (CategoryNo < 4) {
        _CIRCLE_INST* pcategory = &mScreen[ScreenNo].Circle[CategoryNo];
        s32 getskillnum = 0;
        for (u32 idx = 0; idx < 8; idx++) {
            if (getIsBuyed(ScreenNo, CategoryNo, idx)) {
                getskillnum++;
            }
            initIconS(&pcategory->Icon[idx]);
        }
        if (getskillnum == 8) {
            pcategory->IsGetAllSkill = true;
        } else {
            pcategory->IsGetAllSkill = false;
        }
    } else {
        _SCRN_INST* pscrn = &mScreen[ScreenNo];
        s32 getskillnum = 0;
        for (u32 idx = 0; idx < 5; idx++) {
            if (getIsBuyed(ScreenNo, CategoryNo, idx)) {
                getskillnum++;
            }
        }
        if (getskillnum == 8) {
            pscrn->IsGetTreeAllSkill = true;
        } else {
            pscrn->IsGetTreeAllSkill = false;
        }
    }
}

void uGUIDogmaOrb::initIconS(uGUIDogmaOrb::_ICON_INST* pIconS) {
    if (pIconS->pPoint != nullptr) {
        cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(pIconS->pPoint->getObjectFromId(27u));
        if (pmsg != nullptr) {
            MtString str;
            str.format("%d", pIconS->Price);
            setObjectMessage(pmsg, str, 0u, false);
        }
    }
}

void uGUIDogmaOrb::updateGaugeDisp(s32 ScreenNo, s32 CategoryNo) {
    _CIRCLE_INST* pcategory = &mScreen[ScreenNo].Circle[CategoryNo];
    bool isfocus = mNowScreenNo == ScreenNo && mCategoryPos == CategoryNo && mMode == MODE_OPERATE_CATEGORY;
    for (u32 idx = 0; idx < 8; idx++) {
        if (pcategory->pGauge[idx] == nullptr) {
            continue;
        }
        if (isfocus) {
            if (pcategory->IsFullGauge[idx]) {
                pcategory->pGauge[idx]->setSequenceId(1);
            } else {
                pcategory->pGauge[idx]->setSequenceId(1000028);
            }
        } else {
            if (pcategory->IsFullGauge[idx]) {
                pcategory->pGauge[idx]->setSequenceId(1000038);
            } else {
                pcategory->pGauge[idx]->setSequenceId(1000037);
            }
        }
    }
}

void uGUIDogmaOrb::setCategoryCircleFocus(s32 ScreenNo, s32 CircleNo, bool IsFocus) {
    static const u32 bg_focus_seq_tbl[4] = {
        1000029,
        1000030,
        1000031,
        1000032,
    };
    static const u32 bg_unfocus_seq_tbl[4] = {
        1000033,
        1000034,
        1000035,
        1000036,
    };
    
    _CIRCLE_INST* pcategory = &mScreen[ScreenNo].Circle[CircleNo];
    
    if (pcategory->pBG != nullptr) {
        if (pcategory->IsGetAllSkill) {
            if (IsFocus) {
                pcategory->pBG->setSequenceId(bg_focus_seq_tbl[ScreenNo]);
            } else {
                pcategory->pBG->setSequenceId(bg_unfocus_seq_tbl[ScreenNo]);
            }
        } else {
            if (IsFocus) {
                pcategory->pBG->setSequenceId(4u);
            } else {
                pcategory->pBG->setSequenceId(6u);
            }
        }
    }
    
    if (isFreeScreen(static_cast<u32>(ScreenNo))) {
        if (IsFocus) {
            for (s32 idx = 0; idx < 8; ++idx) {
                if (mpCircleCtrl->getCurrentPos() != idx) {
                    setIconSSequence(&pcategory->Icon[idx], 4u);
                } else {
                    setIconSSequence(&pcategory->Icon[idx], 5u);
                }
            }
        } else {
            for (u32 idx = 0; idx < 8; ++idx) {
                setIconSSequence(&pcategory->Icon[idx], 6u);
            }
        }
    } else {
        for (u32 idx = 0; idx < 8; ++idx) {
            setIconSSequence(&pcategory->Icon[idx], 7u);
        }
    }
}

void uGUIDogmaOrb::setCategoryTreeFocus(s32 ScreenNo, bool IsFocus) {
    static const u32 bg_focus_seq_tbl[4] = {
        1000029,
        1000030,
        1000031,
        1000032,
    };
    static const u32 bg_unfocus_seq_tbl[4] = {
        1000033,
        1000034,
        1000035,
        1000036,
    };
    if (mScreen[ScreenNo].pTree == nullptr) {
        if (sQuestManagerExt::getInstance()->getOfferedChaliceNum() < static_cast<unsigned int>(ScreenNo)) {
            setIconLSequence(&mScreen[ScreenNo].IconL[0], 7u);
            setIconLSequence(&mScreen[ScreenNo].IconL[1], 7u);
            setIconLSequence(&mScreen[ScreenNo].IconL[2], 7u);
            setIconLSequence(&mScreen[ScreenNo].IconL[3], 7u);
            setIconLSequence(&mScreen[ScreenNo].IconL[4], 7u);
        } else {
            if (!IsFocus) {
                setIconLSequence(&mScreen[ScreenNo].IconL[0], 6u);
                setIconLSequence(&mScreen[ScreenNo].IconL[1], 6u);
                setIconLSequence(&mScreen[ScreenNo].IconL[2], 6u);
                setIconLSequence(&mScreen[ScreenNo].IconL[3], 6u);
                setIconLSequence(&mScreen[ScreenNo].IconL[4], 6u);
            } else {
                if (mpTreeCtrl->mCurrentPos != 0) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 4u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 5u);
                }
                if (mpTreeCtrl->mCurrentPos == 1) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 5u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 4u);
                }
                if (mpTreeCtrl->mCurrentPos == 2) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 5u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 4u);
                }
                if (mpTreeCtrl->mCurrentPos == 3) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 5u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 4u);
                }
                if (mpTreeCtrl->mCurrentPos == 4) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 5u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 4u);
                }
            }
        }
    } else {
        if (mScreen[ScreenNo].IsGetTreeAllSkill) {
            if (IsFocus) {
                mScreen[ScreenNo].pTree->setSequenceId(bg_focus_seq_tbl[ScreenNo]);
                mScreen[ScreenNo].pTree->setCurrentFrame(mScreen[ScreenNo].SetFrame, true);
                if (sQuestManagerExt::getInstance()->getOfferedChaliceNum() < static_cast<unsigned int>(ScreenNo)) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 7u);
                } else {
                    if (mpTreeCtrl->mCurrentPos != 0) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[0], 4u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[0], 5u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 1) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[1], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[1], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 2) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[2], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[2], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 3) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[3], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[3], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 4) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[4], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[4], 4u);
                    }
                }
            } else {
                mScreen[ScreenNo].pTree->setSequenceId(bg_unfocus_seq_tbl[ScreenNo]);
                mScreen[ScreenNo].pTree->setCurrentFrame(mScreen[ScreenNo].SetFrame, true);
                if (sQuestManagerExt::getInstance()->getOfferedChaliceNum() < static_cast<unsigned int>(ScreenNo)) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 7u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 6u);
                }
            }
        } else {
            if (IsFocus) {
                mScreen[ScreenNo].pTree->setSequenceId(4u);
                mScreen[ScreenNo].pTree->setCurrentFrame(mScreen[ScreenNo].SetFrame, true);
                if (sQuestManagerExt::getInstance()->getOfferedChaliceNum() < static_cast<unsigned int>(ScreenNo)) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 7u);
                } else {
                    if (mpTreeCtrl->mCurrentPos != 0) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[0], 4u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[0], 5u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 1) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[1], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[1], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 2) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[2], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[2], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 3) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[3], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[3], 4u);
                    }
                    if (mpTreeCtrl->mCurrentPos == 4) {
                        setIconLSequence(&mScreen[ScreenNo].IconL[4], 5u);
                    } else {
                        setIconLSequence(&mScreen[ScreenNo].IconL[4], 4u);
                    }
                }
            } else {
                mScreen[ScreenNo].pTree->setSequenceId(6u);
                mScreen[ScreenNo].pTree->setCurrentFrame(mScreen[ScreenNo].SetFrame, true);
                if (sQuestManagerExt::getInstance()->getOfferedChaliceNum() < static_cast<unsigned int>(ScreenNo)) {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 7u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 7u);
                } else {
                    setIconLSequence(&mScreen[ScreenNo].IconL[0], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[1], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[2], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[3], 6u);
                    setIconLSequence(&mScreen[ScreenNo].IconL[4], 6u);
                }
            }
        }
    }
}

void uGUIDogmaOrb::setIconSSequence(uGUIDogmaOrb::_ICON_INST* pIconS, u32 SeqId) {
    if (pIconS->IsBuyed) {
        if (pIconS->pIconClosed != nullptr) {
            pIconS->pIconClosed->setVisible(false);
            pIconS->pIconClosed->setExecute(false);
        }
        if (pIconS->pIconOpened != nullptr) {
            pIconS->pIconOpened->setVisible(true);
            pIconS->pIconOpened->setExecute(true);
            pIconS->pIconOpened->setSequenceId(SeqId);
            pIconS->pIconOpened->setCurrentFrame(pIconS->SetFrame, true);
        }
    } else {
        if (pIconS->pIconClosed != nullptr) {
            pIconS->pIconClosed->setVisible(true);
            pIconS->pIconClosed->setExecute(true);
            pIconS->pIconClosed->setSequenceId(SeqId);
            pIconS->pIconClosed->setCurrentFrame(pIconS->SetFrame, true);
        }
        if (pIconS->pIconOpened != nullptr) {
            pIconS->pIconOpened->setVisible(false);
            pIconS->pIconOpened->setExecute(false);
        }
    }
    if (pIconS->pPoint == nullptr) {
        return;
    }
    if (!pIconS->IsBuyed) {
        if (SeqId != 7) {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), true);
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), true);
            if (SeqId == 5) {
                if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                    pIconS->pPoint->setSequenceId(0xF4267u);
                } else {
                    pIconS->pPoint->setSequenceId(5u);
                }
            } else {
                if (SeqId == 4) {
                    if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                        pIconS->pPoint->setSequenceId(0xF4253u);
                    } else {
                        pIconS->pPoint->setSequenceId(4u);
                    }
                } else {
                    if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                        pIconS->pPoint->setSequenceId(0xF4255u);
                    } else {
                        pIconS->pPoint->setSequenceId(6u);
                    }
                }
            }
        } else {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
        }
    } else {
        setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
        setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
    }
}

void uGUIDogmaOrb::setIconLSequence(uGUIDogmaOrb::_ICON_INST* pIconL, u32 SeqId) {
    if (pIconL->IsBuyed) {
        if (pIconL->pIconClosed != nullptr) {
            pIconL->pIconClosed->setVisible(false);
            pIconL->pIconClosed->setExecute(false);
        }
        if (pIconL->pIconOpened != nullptr) {
            pIconL->pIconOpened->setVisible(true);
            pIconL->pIconOpened->setExecute(true);
            pIconL->pIconOpened->setSequenceId(SeqId);
            if (16.0f > pIconL->SetFrame) {
                pIconL->pIconOpened->setCurrentFrame(0.0f, true);
            } else {
                pIconL->pIconOpened->setCurrentFrame(1.0f, true);
            }
        }
    } else {
        if (pIconL->pIconClosed != nullptr) {
            pIconL->pIconClosed->setVisible(true);
            pIconL->pIconClosed->setExecute(true);
            pIconL->pIconClosed->setSequenceId(SeqId);
            pIconL->pIconClosed->setCurrentFrame(pIconL->SetFrame, true);
        }
        if (pIconL->pIconOpened != nullptr) {
            pIconL->pIconOpened->setVisible(false);
            pIconL->pIconOpened->setExecute(false);
        }
    }
}

s32 uGUIDogmaOrb::getBuyedSkillNum(s32 ScreenNo) {
    return (((((((((((((((((((((((((((((((((((mScreen[ScreenNo].Circle[0].Icon[0].IsBuyed + mScreen[ScreenNo].Circle[0].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[7].IsBuyed) + mScreen[ScreenNo].IconL[0].IsBuyed) + mScreen[ScreenNo].IconL[1].IsBuyed) + mScreen[ScreenNo].IconL[2].IsBuyed) + mScreen[ScreenNo].IconL[3].IsBuyed) + mScreen[ScreenNo].IconL[4].IsBuyed;
}

void uGUIDogmaOrb::updateGuide() {
    mGuide.clearGuide();
    if (mMode != 1) {
        return;
    }
    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
    if (mCategoryPos <= 3) {
        mGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_UP, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), nGUIExt::ICONTAGKB_4WAY, static_cast<MT_CTSTR>(nullptr), false);
        mGuide.addBtnIcon(1u, nKeyCustom::KEY_CUSTOM_UI_LB);
        mGuide.addBtnIcon(1u, nKeyCustom::KEY_CUSTOM_UI_RB);
    }
}

const MtDTI& uGUIDogmaOrb::getDTI() const {
    return uGUIDogmaOrb::DTI;
}

