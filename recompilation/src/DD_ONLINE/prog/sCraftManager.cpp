// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sCraftManager.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/UserSession/Effect.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cCraftPlusItem.h"
#include "cCraftRecipe.h"
#include "cCraftSkill.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCraftCapPass.h"
#include "rCraftElementExp.h"
#include "rCraftQuality.h"
#include "rCraftRecipe.h"
#include "rCraftSkillCost.h"
#include "rCraftSkillSpd.h"
#include "rCraftUpGradeExp.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
extern const u32 elf_support_pawn_1bf33a8[3] __asm__("_ZZN13sCraftManager14cCraftPawnCtrl25startCraftSkillAnalyzeReqEN6nCraft12E_CRAFT_TYPEEE12support_pawn") __attribute__((visibility("hidden")));

const MtDTI& sCraftManager::getDTI() const {
    return sCraftManager::DTI;
}

void* sCraftManager::operator new(size_t sz, u32 align) {
    return sCraftManager::getAllocator()->memAlloc(sz, align, sCraftManager::DTI.getID());
}

sCraftManager::sCraftManager() {
    sCraftManager::mpInstance = this;
    mRno = 0;
    mState = 0;
    mResult = RESULT_NONE;
    mRecordRecipeList.setAutoDelete(true);
    mCreateItemList.setAutoDelete(true);
    mAddItemList.setAutoDelete(true);
    for (u32 i = 0; i < 10; i++) {
        mProcessItemList[i].setAutoDelete(true);
    }
    mCraftMenuType = MENU_TYPE_NONE;
    mIsSupportSelectting = false;
    mNoticeList.setAutoDelete(true);
    mNoticeList.reserve(10);
    setItemGradeMax(4);
    mCraftColorRegulateState = COLOR_REGULATE_STATE_NONE;
    mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_NONE;
    mpCraftExp = nullptr;
    mpCraftColorExp = nullptr;
    mpCraftElementExp = nullptr;
    mpCraftupGradeExp = nullptr;
    mpCraftCap = nullptr;
    mIsCreateRecipeItem = false;
    mResultCreateRecipeItem = RESULT_WAIT;
    mIsRecordRecipe = false;
    mResultRecordRecipe = RESULT_WAIT;
    mRecipeNo = 0;
    mIsCreateItem = false;
    resetKickParty();
    mRequest.setAutoDelete(true);
    mDesignateList.setAutoDelete(true);
    mBaggageReqTimer = 0.0f;
    mMaterialCache = 0;
}

__attribute__((noinline)) sCraftManager::~sCraftManager() {
    DDON_STUB("sCraftManager::~sCraftManager")
    /* stub */
}

void sCraftManager::init() {
    mMaterialCache = 0;
}

void sCraftManager::move() {
    mCraftCtrl.moveCraftProgressList();
    if (mState != 3) {
        return;
    }
    mResult = RESULT_EXIT;
}

void sCraftManager::reset() {
    mCraftCtrl.mRecipeId = 0;
    mCraftRecipe.clearRecipeList();
    if (mRequest.mLength != 0) {
        u32 v0_0 = mRequest.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mRequest.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mRequest.mpArray[i0_3];
                v1_0 = mRequest.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRequest.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRequest.mpArray));
    }
    mRequest.mpArray = nullptr;
    mRequest.mBufsiz = 0;
    mRequest.mLength = 0;
}

MtTypedArray<CDataCommonU32>& sCraftManager::getCraftCreateRecipeList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CreatedReicpeList;
}

void sCraftManager::loadCommonCraftResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("game_common");
    mCraftPlusItem.setQualityResource(static_cast<rCraftQuality*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_CRAFT_QUALITY_CQR"), 1u, false)));
}

void sCraftManager::releaseCommonCraftResource() {
    mCraftPlusItem.releaseQualityResource();
}

void sCraftManager::loadCraftResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("craft_common");
    rCraftSkillSpd* pSpd = static_cast<rCraftSkillSpd*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_SKILL_SPD"), 1u, false));
    if (pSpd == nullptr) {
        sArchiveManager* t2 = sArchiveManager::getInstance();
        ARC_TAGID t3 = rArchiveListArray::convTagId("craft_common");
        rCraftSkillCost* pCost = static_cast<rCraftSkillCost*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SKILL_COST"), 1u, false));
        if (pCost == nullptr) {
            mCraftRecipe.mRecipeType = cCraftRecipe::RECIPE_TYPE_CREATE;
            mCraftRecipeUpGrade.mRecipeType = cCraftRecipe::RECIPE_TYPE_UPGRADE;
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("craft_common");
            rCraftCapPass* pCapRes = static_cast<rCraftCapPass*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_CRAF_CAP_CCP"), 1u, false));
            if (pCapRes == nullptr) {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            } else {
                mpCraftCap = pCapRes;
                pCapRes->addRef();
                pCapRes->release();
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            }
        } else {
            mCraftSkill.setCostResource(pCost);
            pCost->release();
            mCraftRecipe.mRecipeType = cCraftRecipe::RECIPE_TYPE_CREATE;
            mCraftRecipeUpGrade.mRecipeType = cCraftRecipe::RECIPE_TYPE_UPGRADE;
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("craft_common");
            rCraftCapPass* pCapRes = static_cast<rCraftCapPass*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_CRAF_CAP_CCP"), 1u, false));
            if (pCapRes == nullptr) {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            } else {
                mpCraftCap = pCapRes;
                pCapRes->addRef();
                pCapRes->release();
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            }
        }
    } else {
        mCraftSkill.setSpdResource(pSpd);
        pSpd->release();
        sArchiveManager* t2 = sArchiveManager::getInstance();
        ARC_TAGID t3 = rArchiveListArray::convTagId("craft_common");
        rCraftSkillCost* pCost = static_cast<rCraftSkillCost*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SKILL_COST"), 1u, false));
        if (pCost == nullptr) {
            mCraftRecipe.mRecipeType = cCraftRecipe::RECIPE_TYPE_CREATE;
            mCraftRecipeUpGrade.mRecipeType = cCraftRecipe::RECIPE_TYPE_UPGRADE;
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("craft_common");
            rCraftCapPass* pCapRes = static_cast<rCraftCapPass*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_CRAF_CAP_CCP"), 1u, false));
            if (pCapRes == nullptr) {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            } else {
                mpCraftCap = pCapRes;
                pCapRes->addRef();
                pCapRes->release();
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            }
        } else {
            mCraftSkill.setCostResource(pCost);
            pCost->release();
            mCraftRecipe.mRecipeType = cCraftRecipe::RECIPE_TYPE_CREATE;
            mCraftRecipeUpGrade.mRecipeType = cCraftRecipe::RECIPE_TYPE_UPGRADE;
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("craft_common");
            rCraftCapPass* pCapRes = static_cast<rCraftCapPass*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_CRAF_CAP_CCP"), 1u, false));
            if (pCapRes == nullptr) {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            } else {
                mpCraftCap = pCapRes;
                pCapRes->addRef();
                pCapRes->release();
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("craft_common");
                rCraftUpGradeExp* pExpRes = static_cast<rCraftUpGradeExp*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_CRAFT_UPGRADE_EXP_CUEX"), 1u, false));
                if (pExpRes == nullptr) {
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                } else {
                    mpCraftupGradeExp = pExpRes;
                    pExpRes->addRef();
                    pExpRes->release();
                    sArchiveManager* t8 = sArchiveManager::getInstance();
                    ARC_TAGID t9 = rArchiveListArray::convTagId("craft_common");
                    rCraftElementExp* pEleExpRes = static_cast<rCraftElementExp*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_CRAFT_ELEMENT_EXP_CEE"), 1u, false));
                    if (pEleExpRes == nullptr) {
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    } else {
                        mpCraftElementExp = pEleExpRes;
                        pEleExpRes->addRef();
                        pEleExpRes->release();
                        sArchiveManager* t10 = sArchiveManager::getInstance();
                        ARC_TAGID t11 = rArchiveListArray::convTagId("craft_common");
                        rCraftElementExp* pColExpRes = static_cast<rCraftElementExp*>(t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_CRAFT_COLOR_EXP_CEE"), 1u, false));
                        if (pColExpRes == nullptr) {
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        } else {
                            mpCraftColorExp = pColExpRes;
                            pColExpRes->addRef();
                            pColExpRes->release();
                            sArchiveManager* t12 = sArchiveManager::getInstance();
                            ARC_TAGID t13 = rArchiveListArray::convTagId("craft_common");
                            rCraftElementExp* pCraftExpRes = static_cast<rCraftElementExp*>(t12->createRes(t13, rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 1u, false));
                            if (pCraftExpRes != nullptr) {
                                mpCraftExp = pCraftExpRes;
                                pCraftExpRes->addRef();
                                pCraftExpRes->release();
                            }
                        }
                    }
                }
            }
        }
    }
}

void sCraftManager::releaseCraftResource() {
    mCraftSkill.releaseSpdResource();
    mCraftSkill.releaseCostResource();
    if (mpCraftCap != nullptr) {
        mpCraftCap->release();
        mpCraftCap = nullptr;
    }
    if (mpCraftupGradeExp != nullptr) {
        mpCraftupGradeExp->release();
        mpCraftupGradeExp = nullptr;
    }
    if (mpCraftElementExp != nullptr) {
        mpCraftElementExp->release();
        mpCraftElementExp = nullptr;
    }
    if (mpCraftColorExp != nullptr) {
        mpCraftColorExp->release();
        mpCraftColorExp = nullptr;
    }
    if (mpCraftExp == nullptr) {
        return;
    }
    mpCraftExp->release();
    mpCraftExp = nullptr;
}

cCraftRecipe* sCraftManager::getCraftRecipe(u32 type) {
    return (type == 1) ? (&mCraftRecipeUpGrade) : (&mCraftRecipe);
}

u32 sCraftManager::getItemNum(u32 target, u32 itemNo) {
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(target));
    if (pBag != nullptr) {
        return pBag->getItemTotalNum(itemNo);
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sCraftManager::getSupportNum(u32 pawnId) {
    DDON_STUB("sCraftManager::getSupportNum")
    return {};
}

u32 sCraftManager::getSupportNumMax() {
    return 3;
}

u32 sCraftManager::getSupportNumFromPassNum(u32 passNum) {
    if (passNum <= 2u) {
        return mMasterSupportNumData[passNum];
    } else {
        return 3;
    }
}

sCraftManager::cCraftRecipeControl* sCraftManager::getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE type, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    u32 index = convCategoryToIndex(category);
    switch (type) {
        case RECIPE_TYPE_CREATE:
            return &mRecipeControl[index];
        case RECIPE_TYPE_UPGRADE:
            return &mGradeupRecipeControl[index];
        default:
            break;
    }
    return nullptr;
}

u32 sCraftManager::getPawnSkillLv(u32 pawnId, u32 skill) {
    // Approximate from the ELF
    cNetGameServer* v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    u32 v0_4 = v0_3->mMyPawnList.mLength;
    MtObject* v4_1;
    if (v0_4 != 0) {
        MtObject* * v0_2 = v0_3->mMyPawnList.mpArray;
        for (unsigned int i0_0 = 0;;) {
            MtObject* v1_1 = v0_2[static_cast<int>(i0_0)];
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == pawnId) {
                if (v1_1 != nullptr) {
                    v4_1 = v1_1;
                    if (v4_1 != nullptr) {
                        if (skill <= 9u) {
                            cPawnListParam* pParam = static_cast<cPawnListParam*>(v4_1);
                            if (skill < pParam->m_PawnListData.m_PawnCraftSkillList.mLength) {
                                if (pParam->m_PawnListData.m_PawnCraftSkillList.mpArray[skill] != nullptr) {
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam->m_PawnListData.m_PawnCraftSkillList.mpArray[skill]) + 12)) + 1u;
                                }
                            }
                        }
                    }
                    return 0;
                } else {
                    break;
                }
                break;
            } else {
                if ((i0_0 + 1u) < v0_4) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    u32 v3_3 = v0_3->mRentedPawnList.mLength;
    unsigned int i3_1;
    MtObject* * v3_2;
    if (v3_3 == 0) {
        return 0;
    } else {
        v3_2 = v0_3->mRentedPawnList.mpArray;
        i3_1 = 0;
    }
    for (;;) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[static_cast<int>(i3_1)]) + 8)) != pawnId) {
            if ((i3_1 + 1u) >= v3_3) {
                return 0;
            } else {
                i3_1 += 1u;
            }
        } else {
            v4_1 = v3_2[static_cast<int>(i3_1)];
            break;
        }
    }
    if (v4_1 != nullptr) {
        if (skill <= 9u) {
            cPawnListParam* pParam = static_cast<cPawnListParam*>(v4_1);
            if (skill < pParam->m_PawnListData.m_PawnCraftSkillList.mLength) {
                if (pParam->m_PawnListData.m_PawnCraftSkillList.mpArray[skill] != nullptr) {
                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam->m_PawnListData.m_PawnCraftSkillList.mpArray[skill]) + 12)) + 1u;
                }
            }
        }
    }
    return 0;
}

u32 sCraftManager::getMyPawnTotalSkillLv(u32 PawnId) {
    // Approximate from the ELF
    u32 v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    unsigned int v9_0;
    if (v0_3 == 0) {
        v9_0 = 0;
    } else {
        MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        unsigned int i0_0 = 0;
        unsigned int v4_0;
        unsigned int v5_2;
        unsigned int v6_0;
        unsigned int v6_2;
        unsigned int v7_0;
        unsigned int v7_2;
        unsigned int v8_0;
        unsigned int v8_1;
        for (;;) {
            MtObject* v3_1 = v0_2[static_cast<int>(i0_0)];
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 8)) == PawnId) {
                if (v3_1 == nullptr) {
                    v9_0 = 0;
                } else {
                    cPawnListParam* pparam = static_cast<cPawnListParam*>(v3_1);
                    if (pparam->m_PawnListData.m_PawnCraftSkillList.mLength == 0) {
                        v8_0 = 0;
                        v8_1 = 0;
                    } else {
                        if ((*pparam->m_PawnListData.m_PawnCraftSkillList.mpArray) == nullptr) {
                            v4_0 = 0;
                        } else {
                            v4_0 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pparam->m_PawnListData.m_PawnCraftSkillList.mpArray) + 12)) + 1u;
                        }
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 80)) <= 1u) {
                            v8_0 = v4_0;
                            v8_1 = 0;
                        } else {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 8)) == 0) {
                                v5_2 = 0;
                            } else {
                                v5_2 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 8)) + 12)) + 1u;
                            }
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 80)) <= 2u) {
                                v8_0 = v4_0 + v5_2;
                                v8_1 = 0;
                            } else {
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 16)) == 0) {
                                    v6_0 = v4_0 + v5_2;
                                    v6_2 = 0;
                                } else {
                                    v6_0 = v4_0 + v5_2;
                                    v6_2 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 16)) + 12)) + 1u;
                                }
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 80)) > 3u) {
                                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 24)) == 0) {
                                        v7_0 = 0;
                                    } else {
                                        v7_0 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 24)) + 12)) + 1u;
                                    }
                                    v7_2 = v6_0 + v6_2;
                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 80)) <= 4u) {
                                        v8_0 = v7_0 + v7_2;
                                        v8_1 = 0;
                                    } else {
                                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 32)) == 0) {
                                            v8_0 = v7_0 + v7_2;
                                            v8_1 = 0;
                                        } else {
                                            v8_0 = v7_0 + v7_2;
                                            v8_1 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 32)) + 12)) + 1u;
                                        }
                                    }
                                } else {
                                    v8_0 = v6_0 + v6_2;
                                    v8_1 = 0;
                                }
                            }
                        }
                    }
                    v9_0 = v8_0 + v8_1;
                }
                break;
            }
            if ((i0_0 + 1u) < v0_3) {
                i0_0 += 1u;
            } else {
                v9_0 = 0;
                break;
            }
        }
    }
    return v9_0;
}

MT_CTSTR sCraftManager::getPawnName(u32 pawnId) {
    cPawnListVec* myPawnList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    cPawnListParam* pParam = nullptr;
    for (u32 i = 0; i < myPawnList->length(); i++) {
        if ((*myPawnList)[i]->m_nPawnId == pawnId) {
            pParam = (*myPawnList)[i];
            break;
        }
    }
    if (pParam == nullptr) {
        cPawnListVec* rentPawnList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentalPawnListRef();
        for (u32 i = 0; i < rentPawnList->length(); i++) {
            if ((*rentPawnList)[i]->m_nPawnId == pawnId) {
                pParam = (*rentPawnList)[i];
                break;
            }
        }
    }
    if (pParam != nullptr) {
        return pParam->m_wstrName.ptr();
    }
    return nullptr;
}

u32 sCraftManager::getPawnRank(u32 pawnId) {
    cPawnListVec* myPawnList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    cPawnListParam* pParam = nullptr;
    for (u32 i = 0; i < myPawnList->length(); i++) {
        if ((*myPawnList)[i]->m_nPawnId == pawnId) {
            pParam = (*myPawnList)[i];
            break;
        }
    }
    if (pParam == nullptr) {
        cPawnListVec* rentPawnList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentalPawnListRef();
        for (u32 i = 0; i < rentPawnList->length(); i++) {
            if ((*rentPawnList)[i]->m_nPawnId == pawnId) {
                pParam = (*rentPawnList)[i];
                break;
            }
        }
    }
    if (pParam == nullptr) {
        return 1;
    }
    return pParam->m_PawnListData.m_unCraftRank;
}

u32 sCraftManager::getPawnRankLimit(u32 pawnId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t2 = t1->getGetCraftProgressListPacket();
    u32 b3_10;
    if (t2->m_CraftMyPawnList.mLength == 0) {
        b3_10 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t6 = t5->getGetCraftProgressListPacket();
            MtObject* * t8 = t6->m_CraftMyPawnList.mpArray;
            CDataCraftPawnList* pData = static_cast<CDataCraftPawnList*>(t8[i0_3]);
            if (pData != nullptr) {
                u32 t9 = pData->m_unPawnID;
                if (t9 == pawnId) {
                    b3_10 = (sGame::getInstance()->mLimitCraftLevel < pData->m_unCraftRankLimit) ? sGame::getInstance()->mLimitCraftLevel : pData->m_unCraftRankLimit;
                    return b3_10;
                }
            }
            sNetwork* t10 = sNetwork::getInstance();
            cNetGameServer* t11 = static_cast<sNetworkExt*>(t10)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t12 = t11->getGetCraftProgressListPacket();
            if ((i0_3 + 1u) < t12->m_CraftMyPawnList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        b3_10 = 0;
    }
    return b3_10;
}

u32 sCraftManager::getCraftRankLimit(u32 myLimit) {
    return (sGame::getInstance()->mLimitCraftLevel < myLimit) ? sGame::getInstance()->mLimitCraftLevel : myLimit;
}

u32 sCraftManager::getPawnCraftExp(u32 pawnId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t2 = t1->getGetCraftProgressListPacket();
    u32 v3_10;
    if (t2->m_CraftMyPawnList.mLength == 0) {
        v3_10 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t6 = t5->getGetCraftProgressListPacket();
            MtObject* * t8 = t6->m_CraftMyPawnList.mpArray;
            CDataCraftPawnList* pData = static_cast<CDataCraftPawnList*>(t8[i0_3]);
            if (pData != nullptr) {
                u32 t9 = pData->m_unPawnID;
                if (t9 == pawnId) {
                    v3_10 = pData->m_unCraftExp;
                    return v3_10;
                }
            }
            sNetwork* t10 = sNetwork::getInstance();
            cNetGameServer* t11 = static_cast<sNetworkExt*>(t10)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t12 = t11->getGetCraftProgressListPacket();
            if ((i0_3 + 1u) < t12->m_CraftMyPawnList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_10 = 0;
    }
    return v3_10;
}

u32 sCraftManager::getPawnCraftNextExp(rCraftElementExp* pCraftExp, u32 rank) {
    if (pCraftExp != nullptr) {
        if (rank < pCraftExp->getDataNum()) {
            cCraftElementExpData* pData = pCraftExp->getData(rank);
            if (pData != nullptr) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 8);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool sCraftManager::isCraftMoneyToMyPawnId(u32 recipeId, u32 pawnId, u32 type) {
    DDON_STUB("sCraftManager::isCraftMoneyToMyPawnId")
    return {};
}

bool sCraftManager::sortByCost(const sCraftManager::PawnCost* src, const sCraftManager::PawnCost* dst, u32 param) {
    u32 priSrc = const_cast<PawnCost*>(src)->getPawnCost();
    u32 priDst = const_cast<PawnCost*>(dst)->getPawnCost();
    
    if (param == 1) {
        if (priSrc > priDst) {
            return true;
        }
    } else {
        if (priSrc < priDst) {
            return true;
        }
    }
    
    return false;
}

__attribute__((weak)) u32 sCraftManager::getMyPawnCraftState(u32 pawnId) {
    DDON_STUB("sCraftManager::getMyPawnCraftState")
    return {};
}

s32 sCraftManager::getMyPawnNum() {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength);
}

u8 sCraftManager::getMyPawnState(u32 index) {
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
        return static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.getBuffer()[static_cast<int>(index)])->getState();
    } else {
        return 0;
    }
}

CDataCraftProgress* sCraftManager::getMyPawnCraftTaskInfo(u32 pawnId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t2 = t1->getGetCraftProgressListPacket();
    MtObject* v3_10;
    if (t2->m_CraftProgressList.mLength == 0) {
        v3_10 = nullptr;
    } else {
        for (unsigned int i0_3 = 0;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t6 = t5->getGetCraftProgressListPacket();
            MtObject* * t8 = t6->m_CraftProgressList.mpArray;
            MtObject* t9 = t8[i0_3];
            if (t9 != nullptr) {
                CDataCraftProgress* pData = static_cast<CDataCraftProgress*>(t9);
                u32 t10 = pData->m_CraftMainPawnInfo.m_unPawnID;
                if (t10 == pawnId) {
                    v3_10 = t9;
                    return static_cast<CDataCraftProgress*>(v3_10);
                }
            }
            sNetwork* t11 = sNetwork::getInstance();
            cNetGameServer* t12 = static_cast<sNetworkExt*>(t11)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t13 = t12->getGetCraftProgressListPacket();
            if ((i0_3 + 1u) < t13->m_CraftProgressList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_10 = nullptr;
    }
    return static_cast<CDataCraftProgress*>(v3_10);
}

u32 sCraftManager::getMyPawnRankAll() {
    u32 rank = 0;
    cPawnListVec& myPawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    for (u32 i = 0; i < myPawnList.length(); i++) {
        if (myPawnList[i]->m_PawnListData.m_unCraftRank > rank) {
            rank = myPawnList[i]->m_PawnListData.m_unCraftRank;
        }
    }
    return rank;
}

u32 sCraftManager::getMyPawnId(u32 index) {
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
        return static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.getBuffer()[static_cast<int>(index)])->m_nPawnId);
    } else {
        return 0;
    }
}

bool sCraftManager::isMyPawn(u32 pawnId) {
    u32 v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    int v2_0;
    if (v0_4 == 0) {
        v2_0 = 0;
    } else {
        MtObject* * v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        for (unsigned int i0_2 = 0;;) {
            MtTypedArray<cPawnListParam>* myPawnList = static_cast<MtTypedArray<cPawnListParam>*>(v0_3[static_cast<int>(i0_2)]);
            if (myPawnList->::MtArray::mLength == pawnId) {
                v2_0 = (static_cast<int>(i0_2) & -256) | 1;
                return static_cast<bool>(static_cast<unsigned char>(v2_0));
            } else {
                if ((i0_2 + 1u) < v0_4) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
        v2_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v2_0));
}

s32 sCraftManager::getRentalPawnNum() {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength);
}

u32 sCraftManager::getRentalPawnId(u32 index) {
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength) {
        return static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.getBuffer()[static_cast<int>(index)])->m_nPawnId);
    } else {
        return 0;
    }
}

bool sCraftManager::isSupportSelectPawnId(u32 pawnId) {
    for (u32 i = 0; i < 4; i++) {
        s32 selPawnId = mCraftCtrl.getCraftPawnId(i);
        if (selPawnId > 0) {
            if (selPawnId == pawnId) {
                return true;
            }
        }
    }
    return false;
}

void sCraftManager::initCraftRegulate() {
    mCraftColorRegulateState = COLOR_REGULATE_STATE_NONE;
}

void sCraftManager::reqCraftColorRegulateItemList() {
    if (mCraftColorRegulateState != COLOR_REGULATE_STATE_NONE) {
        if (mCraftColorRegulateState != COLOR_REGULATE_STATE_CANCEL) {
            if (mCraftColorRegulateState == COLOR_REGULATE_STATE_ERROR) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSetting()) {
                    mCraftColorRegulateState = COLOR_REGULATE_STATE_REQUEST;
                }
            }
        } else {
            mCraftColorRegulateState = COLOR_REGULATE_STATE_REQUEST;
        }
    } else {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSetting()) {
            mCraftColorRegulateState = COLOR_REGULATE_STATE_REQUEST;
        }
    }
}

void sCraftManager::setCraftColorRegulateItemList(void* packet) {
    if (packet != nullptr) {
        nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* pPacket = static_cast<nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES*>(packet);
        if (pPacket->m_nResult != 0) {
            mCraftColorRegulateState = COLOR_REGULATE_STATE_ERROR;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
        } else {
            if (mCraftColorRegulateState == COLOR_REGULATE_STATE_CANCEL) {
                mCraftColorRegulateState = COLOR_REGULATE_STATE_NONE;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
            } else {
                if (mCraftColorRegulateState == COLOR_REGULATE_STATE_REQUEST) {
                    mCraftColorRegulateState = COLOR_REGULATE_STATE_COMPLETE;
                }
            }
        }
    } else {
        mCraftColorRegulateState = COLOR_REGULATE_STATE_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
    }
}

void sCraftManager::releaseCraftColorRegulateItemList() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftSettingPacket();
    if (mCraftColorRegulateState != COLOR_REGULATE_STATE_ERROR) {
        if (mCraftColorRegulateState == COLOR_REGULATE_STATE_COMPLETE) {
            mCraftColorRegulateState = COLOR_REGULATE_STATE_NONE;
        } else {
            if (mCraftColorRegulateState == COLOR_REGULATE_STATE_REQUEST) {
                mCraftColorRegulateState = COLOR_REGULATE_STATE_CANCEL;
            }
        }
    } else {
        mCraftColorRegulateState = COLOR_REGULATE_STATE_NONE;
    }
}

bool sCraftManager::isEnableCraftColorChange(u32 itemId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t2 = t1->getCraftSettingPacket();
    nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* v3_0;
    bool b3_10;
    if (t2->m_ColorRegulateItemList.mLength == 0) {
        v3_0 = t2;
        b3_10 = true;
    } else {
        unsigned int i0_3 = 0;
        nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t13;
        for (;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t6 = t5->getCraftSettingPacket();
            MtObject* * t8 = t6->m_ColorRegulateItemList.mpArray;
            MtObject* t9 = t8[i0_3];
            if (t9 != nullptr) {
                const CDataCommonU32* pData = static_cast<const CDataCommonU32*>(t9);
                const u32 t10 = pData->m_unvalue;
                if (t10 == itemId) {
                    v3_0 = static_cast<nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES*>(t9);
                    b3_10 = false;
                    return b3_10;
                }
            }
            sNetwork* t11 = sNetwork::getInstance();
            cNetGameServer* t12 = static_cast<sNetworkExt*>(t11)->getGameServer();
            t13 = t12->getCraftSettingPacket();
            if ((i0_3 + 1u) < t13->m_ColorRegulateItemList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_0 = t13;
        b3_10 = true;
    }
    return b3_10;
}

void sCraftManager::initCraftIrReductionData() {
    mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_NONE;
}

void sCraftManager::reqCraftIrReductionDataList() {
    u32 i;
    if (mCraftIrReductionDataState != IR_REDUCTION_DATA_STATE_NONE) {
        if (mCraftIrReductionDataState != IR_REDUCTION_DATA_STATE_CANCEL) {
            if (mCraftIrReductionDataState != IR_REDUCTION_DATA_STATE_ERROR) {
                return;
            } else {
                i = 0;
            }
        } else {
            mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_REQUEST;
            return;
        }
    } else {
        i = 0;
    }
    u32 v1_0;
    unsigned int i1_3;
    u32 v2_0;
    u32 v4_0;
    unsigned int i4_7;
    u32 v5_0;
    for (;;) {
        if (mCraftMainPawnIrReductionDataList[i].mLength != 0) {
            v1_0 = mCraftMainPawnIrReductionDataList[i].mLength;
            i1_3 = 0;
            for (;;) {
                if (mCraftMainPawnIrReductionDataList[i].mpArray[i1_3] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mCraftMainPawnIrReductionDataList[i].mpArray[i1_3];
                    v2_0 = mCraftMainPawnIrReductionDataList[i].mLength;
                }
                if ((i1_3 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCraftMainPawnIrReductionDataList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCraftMainPawnIrReductionDataList[i].mpArray));
        }
        mCraftMainPawnIrReductionDataList[i].mpArray = nullptr;
        mCraftMainPawnIrReductionDataList[i].mBufsiz = 0;
        mCraftMainPawnIrReductionDataList[i].mLength = 0;
        if (mCraftSupportPawnIrReductionDataList[i].mLength != 0) {
            v4_0 = mCraftSupportPawnIrReductionDataList[i].mLength;
            i4_7 = 0;
            for (;;) {
                if (mCraftSupportPawnIrReductionDataList[i].mpArray[i4_7] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete mCraftSupportPawnIrReductionDataList[i].mpArray[i4_7];
                    v5_0 = mCraftSupportPawnIrReductionDataList[i].mLength;
                }
                if ((i4_7 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCraftSupportPawnIrReductionDataList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCraftSupportPawnIrReductionDataList[i].mpArray));
        }
        mCraftSupportPawnIrReductionDataList[i].mpArray = nullptr;
        mCraftSupportPawnIrReductionDataList[i].mBufsiz = 0;
        mCraftSupportPawnIrReductionDataList[i].mLength = 0;
        if ((i + 1u) != 11) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftIrReductionDataList()) {
        mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_REQUEST;
    }
}

__attribute__((weak)) void sCraftManager::setCraftIrReductionDataList(void* packet) {
    DDON_STUB("sCraftManager::setCraftIrReductionDataList")
    /* stub */
}

__attribute__((weak)) u8 sCraftManager::getCraftIrReductionData(u8 pawnType, u8 skillType) {
    DDON_STUB("sCraftManager::getCraftIrReductionData")
    return {};
}

void sCraftManager::releaseCraftIrReductionDataList() {
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_3;
    u32 v2_0;
    u32 v4_0;
    unsigned int i4_7;
    u32 v5_0;
    for (;;) {
        if (mCraftMainPawnIrReductionDataList[i].mLength != 0) {
            v1_0 = mCraftMainPawnIrReductionDataList[i].mLength;
            i1_3 = 0;
            for (;;) {
                if (mCraftMainPawnIrReductionDataList[i].mpArray[i1_3] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mCraftMainPawnIrReductionDataList[i].mpArray[i1_3];
                    v2_0 = mCraftMainPawnIrReductionDataList[i].mLength;
                }
                if ((i1_3 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCraftMainPawnIrReductionDataList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCraftMainPawnIrReductionDataList[i].mpArray));
        }
        mCraftMainPawnIrReductionDataList[i].mpArray = nullptr;
        mCraftMainPawnIrReductionDataList[i].mBufsiz = 0;
        mCraftMainPawnIrReductionDataList[i].mLength = 0;
        if (mCraftSupportPawnIrReductionDataList[i].mLength != 0) {
            v4_0 = mCraftSupportPawnIrReductionDataList[i].mLength;
            i4_7 = 0;
            for (;;) {
                if (mCraftSupportPawnIrReductionDataList[i].mpArray[i4_7] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete mCraftSupportPawnIrReductionDataList[i].mpArray[i4_7];
                    v5_0 = mCraftSupportPawnIrReductionDataList[i].mLength;
                }
                if ((i4_7 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCraftSupportPawnIrReductionDataList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCraftSupportPawnIrReductionDataList[i].mpArray));
        }
        mCraftSupportPawnIrReductionDataList[i].mpArray = nullptr;
        mCraftSupportPawnIrReductionDataList[i].mBufsiz = 0;
        mCraftSupportPawnIrReductionDataList[i].mLength = 0;
        if ((i + 1u) != 11) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mCraftIrReductionDataState != IR_REDUCTION_DATA_STATE_ERROR) {
        if (mCraftIrReductionDataState == IR_REDUCTION_DATA_STATE_COMPLETE) {
            mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_NONE;
        } else {
            if (mCraftIrReductionDataState == IR_REDUCTION_DATA_STATE_REQUEST) {
                mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_CANCEL;
            }
        }
    } else {
        mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_NONE;
    }
}

void sCraftManager::initCraftRecipeAll() {
    const RECIPE_TYPE recipe_type_tbl[] = { RECIPE_TYPE_CREATE, RECIPE_TYPE_UPGRADE };
    for (u32 j = 0; j < 2; j++) {
        for (u32 i = nCraft::CRAFT_RECIPE_CATEGORY_TYPE_TOP; i < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_MAX; i++) {
            initCraftRecipe(recipe_type_tbl[j], static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(i));
        }
    }
    mDesignateList.setAutoDelete(true);
    mDesignateList.deleteAll(true);
    mRequest.deleteAll(true);
}

__attribute__((weak)) sCraftManager::RECIPE_QUE_STATE sCraftManager::moveCraftRecipeQue() {
    DDON_STUB("sCraftManager::moveCraftRecipeQue")
    return {};
}

__attribute__((weak)) bool sCraftManager::reqCraftRecipeQue(sCraftManager::RECIPE_TYPE recipeType, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    DDON_STUB("sCraftManager::reqCraftRecipeQue")
    return {};
}

__attribute__((weak)) sCraftManager::RECIPE_REQ_STATE sCraftManager::reqCraftRecipe(sCraftManager::RECIPE_TYPE recipeType, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    DDON_STUB("sCraftManager::reqCraftRecipe")
    return {};
}

__attribute__((weak)) sCraftManager::RECIPE_REQ_STATE sCraftManager::reqCraftRecipeDesignate(sCraftManager::RECIPE_TYPE recipeType, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    DDON_STUB("sCraftManager::reqCraftRecipeDesignate")
    return {};
}

nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE sCraftManager::convRecipeCategory(u32 itemId) {
    static const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE wep_category[14] = {
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(0),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(1),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(2),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(10),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(5),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(6),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(7),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(3),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(11),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(9),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(0),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(4),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(8),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(12),
    };
    static const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE equip_category[12] = {
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(0),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(0),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(0),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(13),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(14),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(17),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(15),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(16),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(18),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(19),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(20),
        static_cast<const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(21),
    };
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(itemId);
    if (pItemParam != nullptr) {
        switch (static_cast<unsigned int>(pItemParam->mCategory - 1)) {
            case 0:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_USE;
            }
            case 1:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_MATERIAL;
            }
            case 2:
            {
                if (!pItemParam->isCostume()) {
                    if (pItemParam->getEquipCategory() <= 11u) {
                        if (pItemParam->getEquipCategory() <= 2u) {
                            if (pItemParam->getWepCategory() <= 13u) {
                                return wep_category[pItemParam->getWepCategory()];
                            } else {
                                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE;
                            }
                        } else {
                            return equip_category[pItemParam->getEquipCategory()];
                        }
                    } else {
                        return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE;
                    }
                } else {
                    return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_COSTUME;
                }
                break;
            }
            case 4:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_JOB;
            }
            case 5:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE;
            }
            case 6:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE;
            }
            default:
            {
                return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE;
            }
        }
    } else {
        return nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE;
    }
}

void sCraftManager::noticeRecipeUpData(void* packet) {
        struct stFind {
            static bool findRecipe(const rCraftRecipe::cCraftRecipe* pRecipe, u32 param) {
                return pRecipe->mItemId == param;
            }
        };
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isCraftStage()) {
            return;
        }
        nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE* pData = static_cast<nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE*>(packet);
        const ItemUpdateResultVec& baseList = pData->m_UpdateItemList;
        for (u32 i = 0; i < baseList.length(); i++) {
            bool isAdd = false;
            CDataItemUpdateResult* pData = baseList.at(i);
            if (pData == nullptr || pData->m_ItemInfo.m_unItemNum == 0) {
                continue;
            }
            rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pData->m_ItemInfo.m_unItemID);
            if (pItemParam == nullptr) {
                continue;
            }
            switch (pItemParam->getItemCategory()) {
                case rItemList::CATEGORY_CRAFT_RECIPE:
                    isAdd = true;
                    break;
                case rItemList::CATEGORY_ARMS: {
                    cCraftRecipeControl* pControl = getCraftRecipeCtrl(RECIPE_TYPE_UPGRADE, convRecipeCategory(pItemParam->getItemId()));
                    if (pControl != nullptr) {
                        s32 index = pControl->mMasterRecipeList.find(stFind::findRecipe, pItemParam->getItemId());
                        if (index < 0) {
                            isAdd = true;
                        }
                    }
                    break;
                }
                default:
                    break;
            }
            if (isAdd) {
                CDataCommonU32* pItemID = new (16u) CDataCommonU32;
                if (pItemID != nullptr) {
                    pItemID->m_unvalue = pData->m_ItemInfo.m_unItemID;
                    mDesignateList.add(pItemID);
                }
            }
        }
}

bool sCraftManager::isDesignateListToCategory(sCraftManager::RECIPE_TYPE recipeType, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, CommonU32Vec& list) {
    CommonU32Vec* pDesignameList = &mDesignateList;
    bool isHit = false;
    for (u32 i = 0; i < pDesignameList->length(); i++) {
        bool isAdd = false;
        CDataCommonU32* pOrgData = pDesignameList->at(i);
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pOrgData->m_unvalue);
        if (pItemParam != nullptr) {
            if (recipeType == RECIPE_TYPE_CREATE) {
                if (pItemParam->getItemCategory() == rItemList::CATEGORY_CRAFT_RECIPE) {
                    if (convRecipeCategory(pItemParam->getItemId()) == category) {
                        isHit = true;
                        isAdd = true;
                    }
                }
            } else {
                if (pItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                    if (convRecipeCategory(pItemParam->getItemId()) == category) {
                        isHit = true;
                        isAdd = true;
                    }
                }
            }
            if (isAdd) {
                CDataCommonU32* pData = new (16) CDataCommonU32();
                if (pData != nullptr) {
                    pData->m_unvalue = pOrgData->m_unvalue;
                    list.add(pData);
                }
            }
        }
    }
    return isHit;
}

__attribute__((weak)) void sCraftManager::eraseCreateDesignateList(CommonU32Vec& list) {
    DDON_STUB("sCraftManager::eraseCreateDesignateList")
    /* stub */
}

__attribute__((weak)) void sCraftManager::eraseGradeupDesignateList(MDataCraftGradeupRecipeVec& list) {
    DDON_STUB("sCraftManager::eraseGradeupDesignateList")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::isCraftRecipeLoadEnd() {
    DDON_STUB("sCraftManager::isCraftRecipeLoadEnd")
    return {};
}

bool sCraftManager::reqCreateRecipeToBaggage(CommonU32Vec& list) {
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
        bool isReq = false;
        for (u32 i = 0; i < list.length(); i++) {
            CDataCommonU32* pData = static_cast<CDataCommonU32*>(list.mpArray[i]);
            if (pData != nullptr) {
                rCraftRecipe::cCraftRecipe* pRecipe = mCraftRecipe.getRecipeList(pData->m_unvalue);
                if (pRecipe != nullptr && !pRecipe->mIsBaggage) {
                    pRecipe->mIsBaggage = true;
                    isReq = true;
                }
            }
        }
        mBaggageReqTimer = 0.0f;
        return isReq;
    }
    return false;
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitCreateRecipeToBaggage() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearCreateRecipeToBaggage() {
    bool isUseBaggage = false;
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
        isUseBaggage = true;
    }
    if (isUseBaggage) {
        return;
    }
    for (u32 category = 0; category < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NUM; category++) {
        cCraftRecipeControl* pControl = &mRecipeControl[category];
        MtTypedArray<rCraftRecipe::cCraftRecipe>* pList = &pControl->mMasterRecipeList;
        for (u32 i = 0; i < pList->length(); i++) {
            rCraftRecipe::cCraftRecipe* pRecipe = pList->at(i);
            if (pRecipe != nullptr) {
                pRecipe->mIsBaggage = false;
            }
        }
    }
}

bool sCraftManager::reqUpGradeRecipeToBaggage(CommonU32Vec& list) {
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
        bool isReq = false;
        for (u32 i = 0; i < list.length(); i++) {
            CDataCommonU32* pData = static_cast<CDataCommonU32*>(list.mpArray[i]);
            if (pData != nullptr) {
                rCraftRecipe::cCraftRecipe* pRecipe = mCraftRecipeUpGrade.getRecipeList(pData->m_unvalue);
                if (pRecipe != nullptr && !pRecipe->mIsBaggage) {
                    pRecipe->mIsBaggage = true;
                    isReq = true;
                }
            }
        }
        mBaggageReqTimer = 0.0f;
        return isReq;
    }
    return false;
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitUpGradeRecipeToBaggage() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearGradeRecipeToBaggage() {
    for (u32 category = 0; category < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NUM; category++) {
        cCraftRecipeControl* pControl = &mGradeupRecipeControl[category];
        MtTypedArray<rCraftRecipe::cCraftRecipe>* pList = &pControl->mMasterRecipeList;
        for (u32 i = 0; i < pList->length(); i++) {
            rCraftRecipe::cCraftRecipe* pRecipe = pList->at(i);
            if (pRecipe != nullptr) {
                pRecipe->mIsBaggage = false;
            }
        }
    }
}

__attribute__((weak)) void sCraftManager::createPlusItemListSub(rItemList::MATERIAL_CATEGORY materialType, u32 rank) {
    DDON_STUB("sCraftManager::createPlusItemListSub")
    /* stub */
}

void sCraftManager::reqBaggageMaterialInfo(rItemList::MATERIAL_CATEGORY category) {
    bool isUseBaggage = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND);
    if (!isUseBaggage) {
        mBaggageReqTimer = 1.0f;
        return;
    }
    bool isCache = false;
    u8 cacheBit = 0;
    switch (category) {
    case rItemList::MATERIAL_CATEGORY_ELEMENT_WEP:
        cacheBit = 4;
        break;
    case rItemList::MATERIAL_CATEGORY_ELEMENT_ARMOR:
        cacheBit = 8;
        break;
    case rItemList::MATERIAL_CATEGORY_SPECIAL_WEP:
        cacheBit = 1;
        break;
    case rItemList::MATERIAL_CATEGORY_SPECIAL_ARMOR:
        cacheBit = 2;
        break;
    case rItemList::MATERIAL_CATEGORY_COLOR:
        cacheBit = 16;
        break;
    default:
        isCache = true;
        break;
    }
    if ((mMaterialCache & cacheBit) != 0 || isCache) {
        mBaggageReqTimer = 1.0f;
    } else {
        mBaggageReqTimer = 0.0f;
    }
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitBaggageMaterialInfo() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearPlusItemList() {
    if (mAddItemList.mLength != 0) {
        u32 v0_0 = mAddItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAddItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAddItemList.mpArray[i0_3];
                v1_0 = mAddItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAddItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddItemList.mpArray));
    }
    mAddItemList.mpArray = nullptr;
    mAddItemList.mBufsiz = 0;
    mAddItemList.mLength = 0;
}

void sCraftManager::createPlusItemList(u32 type, u32 rank) {
    mMaterialCache = static_cast<unsigned char>(mMaterialCache | ((type == 0) ? 1 : 2));
    createPlusItemListSub(static_cast<rItemList::MATERIAL_CATEGORY>(static_cast<unsigned long>(type != 0) | 26), rank);
}

void sCraftManager::createElementItemList(u32 type) {
    if (type != 0) {
        mMaterialCache = mMaterialCache | 8;
    } else {
        mMaterialCache = mMaterialCache | 4;
    }
    createPlusItemListSub(static_cast<rItemList::MATERIAL_CATEGORY>(static_cast<unsigned long>(type != 0) | 24), 255u);
}

void sCraftManager::createColorItemList() {
    mMaterialCache = mMaterialCache | 16;
    createPlusItemListSub(rItemList::MATERIAL_CATEGORY_COLOR, 255u);
}

sCraftManager::cCraftUpGradeItemList* sCraftManager::getPlusItemList(u32 index) {
    if (index < mAddItemList.mLength) {
        return static_cast<cCraftUpGradeItemList*>(mAddItemList.mpArray[index]);
    } else {
        return nullptr;
    }
}

rItemList::rItemParam* sCraftManager::getPlusItemListToItemParam(u32 index) {
    if (index < mAddItemList.mLength) {
        cCraftUpGradeItemList* pList = static_cast<cCraftUpGradeItemList*>(mAddItemList.mpArray[index]);
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(pList->getBagType()));
        if (pItemBag != nullptr) {
            u32 listNo = 0;
            if (pItemBag->searchItemUID(pList->mWstrUID.ptr(), &listNo)) {
                cItemParam* pItemParam = pItemBag->getItemParam(listNo);
                if (pItemParam != nullptr) {
                    return sItemManager::getInstance()->getItemParam(pItemParam->getItemNo());
                }
            }
        }
    }
    return nullptr;
}

void sCraftManager::clearProcessItemListAll() {
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mProcessItemList[i].mLength != 0) {
            v1_0 = mProcessItemList[i].mLength;
            i1_7 = 0;
            for (;;) {
                if (mProcessItemList[i].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mProcessItemList[i].mpArray[i1_7];
                    v2_0 = mProcessItemList[i].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mProcessItemList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mProcessItemList[i].mpArray));
        }
        mProcessItemList[i].mpArray = nullptr;
        mProcessItemList[i].mBufsiz = 0;
        mProcessItemList[i].mLength = 0;
        if ((i + 1u) != 10) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) void sCraftManager::createProcessItemList(u32 listType) {
    DDON_STUB("sCraftManager::createProcessItemList")
    /* stub */
}

u32 sCraftManager::convEquipCategoryToIndex(nCharacterData::EQUIP_CATEGORY category) {
    for (u32 index = 0; index < 10; index++) {
        if (mEquipCategoryTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

u32 sCraftManager::getProcessItemCategoryNum(nCharacterData::EQUIP_CATEGORY category) {
    u32 index = convEquipCategoryToIndex(category);
    if (index < CREATE_PROCESS_ITEM_CATEGORY_NUM) {
        return mProcessItemList[index].length();
    }
    return 0;
}

sCraftManager::cCraftUpGradeItemList* sCraftManager::getProcessItemList(u32 itemCate, u32 index) {
    if (index < mProcessItemList[itemCate].mLength) {
        return static_cast<cCraftUpGradeItemList*>(mProcessItemList[itemCate].mpArray[index]);
    } else {
        return nullptr;
    }
}

rItemList::rItemParam* sCraftManager::getProcessItemListToItemParam(nCharacterData::EQUIP_CATEGORY category, u32 index) {
    u32 itemCate = convEquipCategoryToIndex(category);
    if (index < mProcessItemList[itemCate].length()) {
        cCraftUpGradeItemList* pList = mProcessItemList[itemCate].at(index);
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(pList->getBagType()));
        if (pItemBag != nullptr) {
            u32 listNo = 0;
            if (pItemBag->searchItemUID(pList->getUID(), &listNo)) {
                cItemParam* pItemParam = pItemBag->getItemParam(listNo);
                if (pItemParam != nullptr) {
                    return sItemManager::getInstance()->getItemParam(pItemParam->getItemNo());
                }
            }
        }
    }
    return nullptr;
}

cItemParam* sCraftManager::getProcessItemListToSlotParam(nCharacterData::EQUIP_CATEGORY category, u32 index) {
    u32 itemCate = convEquipCategoryToIndex(category);
    if (index < mProcessItemList[itemCate].length()) {
        cCraftUpGradeItemList* pList = mProcessItemList[itemCate].at(index);
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(pList->getBagType()));
        if (pItemBag != nullptr) {
            u32 listNo = 0;
            if (pItemBag->searchItemUID(pList->getUID(), &listNo)) {
                return pItemBag->getItemParam(listNo);
            }
        }
    }
    return nullptr;
}

cItemParam* sCraftManager::getProcessItemToSlotParam(MT_CTSTR UID) {
    CommonU32Vec storageList;
    storageList.setAutoDelete(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_CRAFT, storageList);
    for (u32 j = 0; j < storageList.length(); j++) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(j)->m_unvalue);
        if (!sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_OUT)) {
            continue;
        }
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(storageType);
        if (pItemBag == nullptr) {
            continue;
        }
        u32 index = 0;
        if (pItemBag->searchItemUID(UID, &index)) {
            return pItemBag->getItemParam(index);
        }
    }
    return nullptr;
}

u32 sCraftManager::getCapPassNum(u32 cap, rCraftCapPass* pRes) {
    u32 b0_10;
    if (pRes == nullptr) {
        b0_10 = 0;
    } else {
        if (pRes->getDataNum() == 0) {
            b0_10 = 0;
        } else {
            unsigned int i0_3 = 0;
            b0_10 = 0;
            for (;;) {
                cCraftCapPassData* pData = pRes->getData(i0_3);
                if (pData != nullptr) {
                    sGame* t2 = sGame::getInstance();
                    u16 t3 = t2->mLimitCraftLevel;
                    if (t3 == cap) {
                        u16 t4 = pData->mStartLv;
                        b0_10 = b0_10 + (cap >= t4);
                    } else {
                        u16 t5 = pData->mLvCap;
                        b0_10 = b0_10 + (cap >= t5);
                    }
                }
                if ((i0_3 + 1u) < pRes->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return b0_10;
}

cCraftCapPassData* sCraftManager::getCraftCapDataFromStartLv(rCraftCapPass* pCapRes, u32 startLv) {
    cCraftCapPassData* v2_0;
    if (pCapRes == nullptr) {
        v2_0 = nullptr;
    } else {
        if (pCapRes->getDataNum() == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cCraftCapPassData* t0 = pCapRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mStartLv == startLv) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < pCapRes->getDataNum()) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

cCraftCapPassData* sCraftManager::getCraftCapDataFromCapLv(rCraftCapPass* pCapRes, u32 capLv) {
    cCraftCapPassData* v2_0;
    if (pCapRes == nullptr) {
        v2_0 = nullptr;
    } else {
        if (pCapRes->getDataNum() == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cCraftCapPassData* t0 = pCapRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mLvCap == capLv) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < pCapRes->getDataNum()) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

__attribute__((weak)) bool sCraftManager::isCappingToPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::isCappingToPawnId")
    return {};
}

u32 sCraftManager::getCapRecipeToPawnId(u32 pawnId) {
    u32 recipeId = 0;
    u32 limit = getPawnRankLimit(pawnId);
    u32 rank = getPawnRank(pawnId);
    if (limit == rank) {
        cCraftCapPassData* pData = getCraftCapDataFromStartLv(getCraftCapRes(), limit);
        if (pData != nullptr) {
            recipeId = pData->mRecipeId;
        }
    }
    return recipeId;
}

void sCraftManager::addCraftNotice(u32 pawnId) {
    if (mNoticeList.length() >= 10u) {
        return;
    }
    
    cCraftFinishNotice* pNotice = new (16u) cCraftFinishNotice;
    if (pNotice != nullptr) {
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pNotice) + sizeof(MtObject)) = pawnId;
        mNoticeList.add(pNotice);
    }
}

u64 sCraftManager::getCraftUpGradeExpMax(u32 rank) {
    if (mpCraftupGradeExp != nullptr) {
        if (rank < mpCraftupGradeExp->getDataNum()) {
            cCraftUpGradeExpData* pExp = mpCraftupGradeExp->getData(rank);
            if (pExp != nullptr) {
                return pExp->getExpMax();
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 sCraftManager::getCraftElementGold(u16 rank) {
    if (rank != 0) {
        if (mpCraftElementExp != nullptr) {
            if (static_cast<unsigned short>(rank + 0xFFFF) < mpCraftElementExp->getDataNum()) {
                cCraftElementExpData* pData = mpCraftElementExp->getData(static_cast<unsigned short>(rank + 0xFFFF));
                if (pData != nullptr) {
                    return pData->getPrice();
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

cCraftElementExpData* sCraftManager::getCraftElementExpData(u16 rank) {
    if (rank != 0) {
        if (mpCraftElementExp != nullptr) {
            if (static_cast<unsigned short>(rank + 0xFFFF) < mpCraftElementExp->getDataNum()) {
                return mpCraftElementExp->getData(static_cast<unsigned short>(rank + 0xFFFF));
            }
        }
    }
    return nullptr;
}

u32 sCraftManager::getCraftColorGold(u16 rank) {
    if (rank != 0) {
        if (mpCraftColorExp != nullptr) {
            if (static_cast<unsigned short>(rank + 0xFFFF) < mpCraftColorExp->getDataNum()) {
                cCraftElementExpData* pData = mpCraftColorExp->getData(static_cast<unsigned short>(rank + 0xFFFF));
                if (pData != nullptr) {
                    return pData->getPrice();
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

cCraftElementExpData* sCraftManager::getCraftColorExpData(u16 rank) {
    if (rank != 0) {
        if (mpCraftColorExp != nullptr) {
            if (static_cast<unsigned short>(rank + 0xFFFF) < mpCraftColorExp->getDataNum()) {
                return mpCraftColorExp->getData(static_cast<unsigned short>(rank + 0xFFFF));
            }
        }
    }
    return nullptr;
}

MtTypedArray<CDataEquipElementParam>* sCraftManager::isCraftElementRelease(cItemParam* pItemParam) {
    if (pItemParam == nullptr) {
        return nullptr;
    }
    if (pItemParam->getElementSlot() == 0) {
        return nullptr;
    }
    nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES* pRes = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftLockedElementListPacket();
    if (pRes == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < pRes->m_LockedElementList.length(); i++) {
        CDataItemEquipElement* pElement = pRes->m_LockedElementList.at(i);
        if (*static_cast<MT_CTSTR>(pElement->m_wstrItemUID) != 0 && *pItemParam->getUID() != 0 && strcmp(pElement->m_wstrItemUID, pItemParam->getUID()) == 0) {
            return &pElement->m_EquipElementList;
        }
    }
    return nullptr;
}

__attribute__((weak)) void sCraftManager::initKickParty() {
    DDON_STUB("sCraftManager::initKickParty")
    /* stub */
}

__attribute__((weak)) void sCraftManager::moveKickParty() {
    DDON_STUB("sCraftManager::moveKickParty")
    /* stub */
}

bool sCraftManager::getCategoryCraftPlusMaterial(nCharacterData::EQUIP_CATEGORY category) {
    if (category <= 12) {
        return mMasterPlusCategory[category] != 0;
    } else {
        return false;
    }
}

void sCraftManager::setCategoryCraftPlusMaterial(MtTypedArray<CDataCommonU32>& list) {
    mMasterPlusCategory[12] = 0;
    mMasterPlusCategory[8] = 0;
    mMasterPlusCategory[9] = 0;
    mMasterPlusCategory[10] = 0;
    mMasterPlusCategory[11] = 0;
    mMasterPlusCategory[0] = 0;
    mMasterPlusCategory[1] = 0;
    mMasterPlusCategory[2] = 0;
    mMasterPlusCategory[3] = 0;
    mMasterPlusCategory[4] = 0;
    mMasterPlusCategory[5] = 0;
    mMasterPlusCategory[6] = 0;
    mMasterPlusCategory[7] = 0;
    u32 i = 0;
    if (list.size() != 0) {
        do {
            if (list.mpArray[i] != nullptr) {
                if (static_cast<CDataCommonU32*>(list.mpArray[i])->m_unvalue <= 12u) {
                    mMasterPlusCategory[static_cast<CDataCommonU32*>(list.mpArray[i])->m_unvalue] = 1;
                }
            }
            i += 1u;
        } while (i < list.size());
    }
}

void sCraftManager::setSupportNumList(MtTypedArray<CDataCommonU32>& list) {
    u32 i = 0;
    if (list.size() != 0) {
        do {
            if (list.mpArray[i] != nullptr) {
                mMasterSupportNumData[i] = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(list.mpArray[i]) + 8);
            }
            i += 1u;
        } while (i < list.size());
    }
}

sCraftManager* sCraftManager::mpInstance;

alignas(4) unsigned char sCraftManager_mEquipCategoryTbl_bytes[40] __asm__("_ZN13sCraftManager17mEquipCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00};

MtObject* sCraftManager::MyDTI::newInstance() const {
    return new (16u) sCraftManager;
}

const MtDTI& sCraftManager::cCraftFinishNotice::getDTI() const {
    return sCraftManager::cCraftFinishNotice::DTI;
}

MtObject* sCraftManager::cCraftFinishNotice::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftFinishNotice;
}

const MtDTI& sCraftManager::cAddExp::getDTI() const {
    return sCraftManager::cAddExp::DTI;
}

MtObject* sCraftManager::cAddExp::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cAddExp;
}

const MtDTI& sCraftManager::RecordRecipe::getDTI() const {
    return sCraftManager::RecordRecipe::DTI;
}

MtObject* sCraftManager::RecordRecipe::MyDTI::newInstance() const {
    return new (16u) sCraftManager::RecordRecipe;
}

const MtDTI& sCraftManager::CreateItem::getDTI() const {
    return sCraftManager::CreateItem::DTI;
}

MtObject* sCraftManager::CreateItem::MyDTI::newInstance() const {
    return new (16u) sCraftManager::CreateItem;
}

const MtDTI& sCraftManager::cCraftPawnCtrl::getDTI() const {
    return sCraftManager::cCraftPawnCtrl::DTI;
}

sCraftManager::cCraftPawnCtrl::cCraftPawnCtrl() {
    initCraftProgressList();
    resetCraftPawn();
    mMaterialList.setAutoDelete(true);
    mSupportPawnList.setAutoDelete(true);
    mElementList.setAutoDelete(true);
    mColorList.setAutoDelete(true);
    mResultElementList.setAutoDelete(true);
    mRecipeId = 0;
    mKeepSupportPawnId2 = 0;
    mKeepSupportPawnId3 = 0;
    mKeepMainPawnId = 0;
    mKeepSupportPawnId1 = 0;
    mSupportPawnSlotNo2 = 0;
    mSupportPawnSlotNo3 = 0;
    mMainPawnSlotNo = 0;
    mSupportPawnSlotNo1 = 0;
    mElelemtSlotSelectNo = 0;
    mColorNo = 0;
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    mIsNoticeReq = false;
    mMyPawnDataReqNo = 0;
    mIsMakeGreatSuccess = false;
    mResultColorNo = 0;
    mCreateCount = 1;
}

sCraftManager::cCraftPawnCtrl::~cCraftPawnCtrl() {
    mMaterialList.deleteAll(true);
    mSupportPawnList.deleteAll(true);
    mElementList.deleteAll(true);
    mColorList.deleteAll(true);
    mResultElementList.deleteAll(true);
}

void sCraftManager::cCraftPawnCtrl::init() {
    initCraftProgressList();
    resetCraftPawn();
    resetSelectedCraftPawn();
    mMaterialList.deleteAll(true);
    mSupportPawnList.deleteAll(true);
    mElementList.deleteAll(true);
    mColorList.deleteAll(true);
    mResultElementList.deleteAll(true);
}

void sCraftManager::cCraftPawnCtrl::resetCraftPawn() {
    mSelectSlotNo = -1;
    mSupportPawnId2 = 0;
    mSupportPawnId3 = 0;
    mMainPawnId = 0;
    mSupportPawnId1 = 0;
    if (mToppingUID.value != nullptr) {
        if ("" != mToppingUID.ptr()) {
            if (sceAtomicAdd32Relaxed(&mToppingUID.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mToppingUID.value));
            }
            mToppingUID.value = nullptr;
        }
    }
    if (mUpGradeUID.value != nullptr) {
        if ("" != mUpGradeUID.ptr()) {
            if (sceAtomicAdd32Relaxed(&mUpGradeUID.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUpGradeUID.value));
            }
            mUpGradeUID.value = nullptr;
        }
    }
    mCreateCount = 1;
    mAnalizeItemId = 0;
}

void sCraftManager::cCraftPawnCtrl::resetSelectedCraftPawn() {
    mSelectSlotNo = -1;
    mSupportPawnId2 = 0;
    mSupportPawnId3 = 0;
    mMainPawnId = 0;
    mSupportPawnId1 = 0;
    mKeepSupportPawnId2 = 0;
    mKeepSupportPawnId3 = 0;
    mKeepMainPawnId = 0;
    mKeepSupportPawnId1 = 0;
}

void sCraftManager::cCraftPawnCtrl::keepCraftPawn(u32 slotNo) {
    mSelectSlotNo = static_cast<s32>(slotNo);
    mKeepMainPawnId = mMainPawnId;
    mKeepSupportPawnId1 = mSupportPawnId1;
    mKeepSupportPawnId2 = mSupportPawnId2;
    mKeepSupportPawnId3 = mSupportPawnId3;
    switch (slotNo) {
        case 0:
        {
            mMainPawnId = 0;
            break;
        }
        case 1:
        {
            mSupportPawnId1 = 0;
            break;
        }
        case 2:
        {
            mSupportPawnId2 = 0;
            break;
        }
        case 3:
        {
            mSupportPawnId3 = 0;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sCraftManager::cCraftPawnCtrl::returnKeepCraftPawn() {
    mMainPawnId = mKeepMainPawnId;
    mSupportPawnId1 = mKeepSupportPawnId1;
    mSupportPawnId2 = mKeepSupportPawnId2;
    mSupportPawnId3 = mKeepSupportPawnId3;
}

void sCraftManager::cCraftPawnCtrl::returnKeepCraftMainPawn() {
    mMainPawnId = mKeepMainPawnId;
}

void sCraftManager::cCraftPawnCtrl::returnKeepCraftSupportPawn() {
    mSupportPawnId1 = mKeepSupportPawnId1;
    mSupportPawnId2 = mKeepSupportPawnId2;
    mSupportPawnId3 = mKeepSupportPawnId3;
}

void sCraftManager::cCraftPawnCtrl::setCraftPawnId(u32 pawnId, u32 type) {
    switch (type) {
        case 0:
        {
            mMainPawnId = pawnId;
            break;
        }
        case 1:
        {
            mSupportPawnId1 = pawnId;
            break;
        }
        case 2:
        {
            mSupportPawnId2 = pawnId;
            break;
        }
        case 3:
        {
            mSupportPawnId3 = pawnId;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sCraftManager::cCraftPawnCtrl::setCraftPawnSlotNo(u32 slotNo, u32 type) {
    if (type != 2) {
        if (type == 1) {
            mSupportPawnSlotNo1 = slotNo;
        } else {
            if (type == 0) {
                mMainPawnSlotNo = slotNo;
            }
        }
    } else {
        mSupportPawnSlotNo2 = slotNo;
    }
}

void sCraftManager::cCraftPawnCtrl::setCraftSupportPawnId(u32 pawnId) {
    if (mSelectSlotNo != 3) {
        if (mSelectSlotNo == 2) {
            mSupportPawnId2 = pawnId;
        } else {
            if (mSelectSlotNo == 1) {
                mSupportPawnId1 = pawnId;
            }
        }
    } else {
        mSupportPawnId3 = pawnId;
    }
}

void sCraftManager::cCraftPawnCtrl::releaseCraftSupportPawnId() {
    if (mSelectSlotNo != 3) {
        if (mSelectSlotNo == 2) {
            mSupportPawnId2 = 0;
        } else {
            if (mSelectSlotNo == 1) {
                mSupportPawnId1 = 0;
            }
        }
    } else {
        mSupportPawnId3 = 0;
    }
}

s32 sCraftManager::cCraftPawnCtrl::getCraftPawnId(u32 type) {
    switch (type) {
        case 0:
        {
            return static_cast<s32>(mMainPawnId);
        }
        case 1:
        {
            return static_cast<s32>(mSupportPawnId1);
        }
        case 2:
        {
            return static_cast<s32>(mSupportPawnId2);
        }
        case 3:
        {
            return static_cast<s32>(mSupportPawnId3);
        }
        default:
        {
            return 0;
        }
    }
}

s32 sCraftManager::cCraftPawnCtrl::getCraftPawnSlotNo(u32 type) {
    switch (type) {
        case 0:
        {
            return static_cast<s32>(mMainPawnSlotNo);
        }
        case 1:
        {
            return static_cast<s32>(mSupportPawnSlotNo1);
        }
        case 2:
        {
            return static_cast<s32>(mSupportPawnSlotNo2);
        }
        case 3:
        {
            return static_cast<s32>(mSupportPawnSlotNo3);
        }
        default:
        {
            return 0;
        }
    }
}

bool sCraftManager::cCraftPawnCtrl::isCraftPawn(u32 pawnId) {
    u32 craftProgressNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.length();
    for (u32 i = 0; i < craftProgressNum; i++) {
        CDataCraftProgress* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.at(i);
        if (pData != nullptr) {
            if (pData->m_CraftMainPawnInfo.m_unPawnID == pawnId) {
                return true;
            }
            for (u32 j = 0; j < pData->m_CraftSupportPawnInfoList.length(); j++) {
                CDataCraftPawnInfo* pSupport = pData->m_CraftSupportPawnInfoList.at(j);
                if (pSupport != nullptr && pSupport->m_unPawnID == pawnId) {
                    return true;
                }
            }
        }
    }
    bool result = false;
    if (mMainPawnId == pawnId) {
        result = true;
    } else if (mSupportPawnId1 == pawnId) {
        result = true;
    } else if (mSupportPawnId2 == pawnId) {
        result = true;
    } else if (mSupportPawnId3 == pawnId) {
        result = true;
    } else if (mKeepMainPawnId == pawnId) {
        result = true;
    } else if (mKeepSupportPawnId1 == pawnId) {
        result = true;
    } else if (mKeepSupportPawnId2 == pawnId) {
        result = true;
    } else if (mKeepSupportPawnId3 == pawnId) {
        result = true;
    }
    return result;
}

u32 sCraftManager::cCraftPawnCtrl::getProgressStatus(u32 pawnId) {
    u32 craftProgressNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.mLength;
    u32 b3_11;
    if (craftProgressNum == 0) {
        b3_11 = 0;
    } else {
        for (u32 i = 0;;) {
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
            if (t0->m_CraftProgressList.mpArray[i] != nullptr) {
                if (static_cast<CDataCraftProgress*>(t0->m_CraftProgressList.mpArray[i])->m_CraftMainPawnInfo.m_unPawnID == pawnId) {
                    if (static_cast<CDataCraftProgress*>(t0->m_CraftProgressList.mpArray[i])->m_unRemainTime == 0) {
                        b3_11 = 2;
                    } else {
                        b3_11 = 1;
                    }
                    return b3_11;
                }
            }
            if ((i + 1u) < craftProgressNum) {
                i = i + 1u;
            } else {
                break;
            }
        }
        b3_11 = 0;
    }
    return b3_11;
}

void sCraftManager::cCraftPawnCtrl::setContinuePawn(s32 dec_count) {
    u32 i = 0;
    u32* v1_1;
    unsigned int i2_3;
    unsigned int i5_6;
    u32 v9_2;
    unsigned int i10_1;
    unsigned int i13_4;
    for (;;) {
        unsigned int v1_0 = elf_support_pawn_1bf33a8[i];
        if (v1_0 != 3) {
            if (v1_0 == 2) {
                v1_1 = &mSupportPawnId2;
            } else {
                if (v1_0 != 1) {
                    v1_1 = nullptr;
                } else {
                    v1_1 = &mSupportPawnId1;
                }
            }
        } else {
            v1_1 = &mSupportPawnId3;
        }
        u32 v2_2 = *v1_1;
        if (v2_2 != 0) {
            cNetGameServer* v2_7 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            u32 v2_4 = v2_7->mMyPawnList.mLength;
            if (v2_4 != 0) {
                MtObject* * v2_1 = v2_7->mMyPawnList.mpArray;
                i2_3 = 0;
                for (;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1[static_cast<int>(i2_3)]) + 8)) == v2_2) {
                        goto region_757060;
                    }
                    if ((i2_3 + 1u) < v2_4) {
                        i2_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            u32 v5_1;
            v5_1 = v2_7->mRentedPawnList.mLength;
            if (v5_1 != 0) {
                MtObject* * v5_3 = v2_7->mRentedPawnList.mpArray;
                i5_6 = 0;
                for (;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v5_3[static_cast<int>(i5_6)]) + 8)) == v2_2) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v5_3[static_cast<int>(i5_6)]) + 27)) != 0) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v5_3[static_cast<int>(i5_6)]) + 27) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v5_3[static_cast<int>(i5_6)]) + 27)) + 255);
                            break;
                        }
                    }
                    if ((i5_6 + 1u) < v5_1) {
                        i5_6 += 1u;
                    } else {
                        break;
                    }
                }
            }
            region_757060:;
            switch (v1_0) {
                case 0:
                {
                    v9_2 = mMainPawnId;
                    break;
                }
                case 1:
                {
                    v9_2 = mSupportPawnId1;
                    break;
                }
                case 2:
                {
                    v9_2 = mSupportPawnId2;
                    break;
                }
                case 3:
                {
                    v9_2 = mSupportPawnId3;
                    break;
                }
                default:
                {
                    v9_2 = 0;
                    break;
                }
            }
            if (v2_4 != 0) {
                MtObject* * v10_0 = v2_7->mMyPawnList.mpArray;
                i10_1 = 0;
                for (;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v10_0[static_cast<int>(i10_1)]) + 8)) == v9_2) {
                        goto region_7570f8;
                    }
                    if ((i10_1 + 1u) < v2_4) {
                        i10_1 += 1u;
                    } else {
                        break;
                    }
                }
            }
            u32 v13_0 = v2_7->mRentedPawnList.mLength;
            if (v13_0 != 0) {
                MtObject* * v13_1 = v2_7->mRentedPawnList.mpArray;
                i13_4 = 0;
                for (;;) {
                    MtObject* v15_5 = v13_1[static_cast<int>(i13_4)];
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v15_5) + 8)) == v9_2) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v15_5) + 27)) == 0) {
                            *v1_1 = 0;
                        }
                        break;
                    } else {
                        if ((i13_4 + 1u) < v13_0) {
                            i13_4 += 1u;
                        } else {
                            *v1_1 = 0;
                            break;
                        }
                    }
                }
            } else {
                *v1_1 = 0;
            }
        }
        region_7570f8:;
        if ((i + 1u) != 3) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

MT_CTSTR sCraftManager::cCraftPawnCtrl::getPawnNameToPawnId(u32 pawnId) {
    cPawnListVec& myPawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    u32 index;
    for (index = 0; index < myPawnList.length(); index++) {
        if (myPawnList[index]->m_nPawnId == pawnId) {
            break;
        }
    }
    if (index < myPawnList.length()) {
        return myPawnList[index]->m_wstrName.ptr();
    }
    cPawnListVec& rentPawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentalPawnListRef();
    for (index = 0; index < rentPawnList.length(); index++) {
        if (rentPawnList[index]->m_nPawnId == pawnId) {
            break;
        }
    }
    if (index < rentPawnList.length()) {
        return rentPawnList[index]->m_wstrName.ptr();
    }
    return nullptr;
}

bool sCraftManager::cCraftPawnCtrl::isCreatePawn(u32 pawnId) {
    return true;
}

u32 sCraftManager::cCraftPawnCtrl::getPawnSkillLvSub(s32 pawnId, u32 skill, bool isZero) {
    cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    for (u32 index = 0; index < list.length(); index++) {
        if (list[index]->m_nPawnId == pawnId) {
            return sCraftManager::getInstance()->getMyPawnSkillLv(index, skill);
        }
    }
    cPawnListVec& rentPawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentalPawnListRef();
    for (u32 index = 0; index < rentPawnList.length(); index++) {
        if (rentPawnList[index]->m_nPawnId == pawnId) {
            return sCraftManager::getInstance()->getRentalPawnSkillLv(index, skill);
        }
    }
    return isZero ? 0 : 1;
}

u32 sCraftManager::cCraftPawnCtrl::getPawnSkillLv(u32 slotNo, u32 skill, bool isZero) {
    switch (slotNo) {
        case 0:
        {
            return getPawnSkillLvSub(static_cast<s32>(mMainPawnId), skill, isZero);
        }
        case 1:
        {
            return getPawnSkillLvSub(static_cast<s32>(mSupportPawnId1), skill, isZero);
        }
        case 2:
        {
            return getPawnSkillLvSub(static_cast<s32>(mSupportPawnId2), skill, isZero);
        }
        case 3:
        {
            return getPawnSkillLvSub(static_cast<s32>(mSupportPawnId3), skill, isZero);
        }
        default:
        {
            return getPawnSkillLvSub(0, skill, isZero);
        }
    }
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getPawnTotalSpdTime(u32 baseTime, u16 itemRank, bool isZero, u32 createCount) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnTotalSpdTime")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getPawnTotalNum() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnTotalNum")
    return {};
}

u32 sCraftManager::cCraftPawnCtrl::getCraftMoreTimeSub(u32 pawnId) {
    cNetGameServer* v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    u32 v0_2 = v0_4->mMyPawnList.mLength;
    u32 b4_0;
    if (v0_2 != 0) {
        MtObject* * v0_3 = v0_4->mMyPawnList.mpArray;
        for (unsigned int i0_1 = 0;;) {
            MtTypedArray<cPawnListParam>& list = static_cast<MtTypedArray<cPawnListParam>&>(*v0_3[static_cast<int>(i0_1)]);
            if (list.::MtArray::mLength == pawnId) {
                b4_0 = 0xFFFFFFFF;
                return b4_0;
            } else {
                if ((i0_1 + 1u) < v0_2) {
                    i0_1 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    u32 v2_1 = v0_4->mRentedPawnList.mLength;
    if (v2_1 == 0) {
        b4_0 = 0;
    } else {
        MtObject* * v2_0 = v0_4->mRentedPawnList.mpArray;
        for (unsigned int i2_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_0[static_cast<int>(i2_2)]) + 8)) != pawnId) {
                if ((i2_2 + 1u) < v2_1) {
                    i2_2 += 1u;
                } else {
                    break;
                }
            } else {
                b4_0 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v2_0[static_cast<int>(i2_2)]) + 27);
                return b4_0;
            }
        }
        b4_0 = 0;
    }
    return b4_0;
}

void sCraftManager::cCraftPawnCtrl::setCreateCount(u8 count) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSettingPacket() != nullptr) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSettingPacket()->CreateCountMax() >= count) {
            mCreateCount = count;
        } else {
            mCreateCount = 1;
        }
    } else {
        if (count <= 1) {
            mCreateCount = count;
        } else {
            mCreateCount = 1;
        }
    }
}

u8 sCraftManager::cCraftPawnCtrl::getCreateCountMax() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSettingPacket() != nullptr) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftSettingPacket()->CreateCountMax();
    } else {
        return 1;
    }
}

void sCraftManager::cCraftPawnCtrl::reqCraftProgressList() {
    mCraftTaskRno = 1;
    mIsCraftProgressComplete = false;
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::moveCraftProgressList() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::moveCraftProgressList")
    /* stub */
}

u32 sCraftManager::cCraftPawnCtrl::getCraftTaskNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.mLength;
}

s32 sCraftManager::cCraftPawnCtrl::getCraftTaskInfo(u32 pawnId) {
    s32 index = -1;
    for (u32 j = 0; j < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.length(); j++) {
        CDataCraftProgress* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.at(j);
        if (pData == nullptr) {
            continue;
        }
        if (pData->m_CraftMainPawnInfo.m_unPawnID == pawnId) {
            index = j;
            break;
        }
        for (u32 i = 0; i < pData->m_CraftSupportPawnInfoList.length(); i++) {
            CDataCraftPawnInfo* pSupport = pData->m_CraftSupportPawnInfoList.at(i);
            if (pSupport == nullptr) {
                continue;
            }
            if (pSupport->m_unPawnID == pawnId) {
                index = j;
                break;
            }
        }
    }
    return index;
}

u32 sCraftManager::cCraftPawnCtrl::getPawnProgressRecipeIdToPawnId(u32 pawnId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t2 = t1->getGetCraftProgressListPacket();
    u32 v3_10;
    if (t2->m_CraftProgressList.mLength == 0) {
        v3_10 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t6 = t5->getGetCraftProgressListPacket();
            MtObject* * t8 = t6->m_CraftProgressList.mpArray;
            MtObject* t9 = t8[i0_3];
            if (t9 != nullptr) {
                CDataCraftProgress* pData = static_cast<CDataCraftProgress*>(t9);
                u32 t10 = pData->m_CraftMainPawnInfo.m_unPawnID;
                if (t10 == pawnId) {
                    v3_10 = pData->m_unRecipeID;
                    return v3_10;
                }
            }
            sNetwork* t11 = sNetwork::getInstance();
            cNetGameServer* t12 = static_cast<sNetworkExt*>(t11)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t13 = t12->getGetCraftProgressListPacket();
            if ((i0_3 + 1u) < t13->m_CraftProgressList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_10 = 0;
    }
    return v3_10;
}

u32 sCraftManager::cCraftPawnCtrl::getPawnProgressRemainTimeToPawnId(u32 pawnId) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t2 = t1->getGetCraftProgressListPacket();
    u32 v3_10;
    if (t2->m_CraftProgressList.mLength == 0) {
        v3_10 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            sNetwork* t4 = sNetwork::getInstance();
            cNetGameServer* t5 = static_cast<sNetworkExt*>(t4)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t6 = t5->getGetCraftProgressListPacket();
            MtObject* * t8 = t6->m_CraftProgressList.mpArray;
            CDataCraftProgress* pData = static_cast<CDataCraftProgress*>(t8[i0_3]);
            if (pData != nullptr) {
                u32 t9 = pData->m_CraftMainPawnInfo.m_unPawnID;
                if (t9 == pawnId) {
                    v3_10 = pData->m_unRemainTime;
                    return v3_10;
                }
            }
            sNetwork* t10 = sNetwork::getInstance();
            cNetGameServer* t11 = static_cast<sNetworkExt*>(t10)->getGameServer();
            nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* t12 = t11->getGetCraftProgressListPacket();
            if ((i0_3 + 1u) < t12->m_CraftProgressList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_10 = 0;
    }
    return v3_10;
}

cPawnListParam* sCraftManager::cCraftPawnCtrl::getCraftTaskToIndex(u32 index) {
    cNetGameServer* a = static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer;
    if (a->getGetCraftProgressListPacket()->m_CraftProgressList.length() <= index) {
        return nullptr;
    }
    CDataCraftProgress* d = static_cast<CDataCraftProgress*>(static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getGetCraftProgressListPacket()->m_CraftProgressList.mpArray[index]);
    if (d == nullptr) {
        return nullptr;
    }
    sNetworkExt* n = static_cast<sNetworkExt*>(sNetwork::mpInstance);
    s32 t0 = n->mMyPawnMaxNum;
    cNetGameServer* g = n->mpGameServer;
    s32 max = g->mMyPawnList.length();
    max = t0 <= max ? t0 : max;
    if (max > 0) {
        MtObject** t1 = g->mMyPawnList.mpArray;
        u32 t2 = d->m_CraftMainPawnInfo.m_unPawnID;
        s32 v0 = 0;
        do {
            cPawnListParam* p = static_cast<cPawnListParam*>(t1[v0]);
            if (static_cast<u32>(p->m_nPawnId) == t2) {
                return p;
            }
            v0++;
        } while (v0 < max);
    }
    return nullptr;
}

bool sCraftManager::cCraftPawnCtrl::isParty() {
    unsigned int i0_3 = 0;
    u32* v1_0;
    unsigned int i2_3;
    for (;;) {
        switch (i0_3) {
            case 0:
            {
                v1_0 = &mMainPawnId;
                break;
            }
            case 1:
            {
                v1_0 = &mSupportPawnId1;
                break;
            }
            case 2:
            {
                v1_0 = &mSupportPawnId2;
                break;
            }
            case 3:
            {
                v1_0 = &mSupportPawnId3;
                break;
            }
            default:
            {
                goto region_758d55;
            }
        }
        u32 pawnId;
        pawnId = *v1_0;
        if (pawnId != 0) {
            u32 v2_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
            if (v2_0 != 0) {
                MtObject* * v2_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
                i2_3 = 0;
                for (;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1[static_cast<int>(i2_3)]) + 8)) == pawnId) {
                        if (sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(1), pawnId, false)) {
                            return true;
                        } else {
                            goto region_758d55;
                        }
                    }
                    if ((i2_3 + 1u) < v2_0) {
                        i2_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(2), pawnId, false)) {
                return true;
            }
        }
        region_758d55:;
        if ((i0_3 + 1u) <= 3u) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
    return false;
}

bool sCraftManager::cCraftPawnCtrl::isCreateMaterial(u32 type) {
    if (type != 0) {
        return isCreateMaterialSub(sCraftManager::getInstance()->mCraftRecipeUpGrade.getRecipeList(mRecipeId), mCreateCount, false);
    } else {
        return isCreateMaterialSub(sCraftManager::getInstance()->mCraftRecipe.getRecipeList(mRecipeId), mCreateCount, false);
    }
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isCreateMaterialSub(rCraftRecipe::cCraftRecipe* pRecipe, u8 createCount, bool isListUp) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isCreateMaterialSub")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::createCraftMaterialList(u32 type) {
    rCraftRecipe::cCraftRecipe* pRecipe = ((type == 1) ? (&sCraftManager::getInstance()->mCraftRecipeUpGrade) : (&sCraftManager::getInstance()->mCraftRecipe))->cCraftRecipe::getRecipeList(mRecipeId);
    if (pRecipe != nullptr) {
        return isCreateMaterialSub(pRecipe, mCreateCount, true);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::createSupportPawnList() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::createSupportPawnList")
    return {};
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::createCraftElementList() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::createCraftElementList")
    return {};
}

void sCraftManager::cCraftPawnCtrl::createCraftDetachElementList(u32 slotNo) {
    mElementList.deleteAll(true);
    CDataCraftElement* pListItem = new (16u) CDataCraftElement("", slotNo + 1);
    mElementList.add(pListItem);
}

void sCraftManager::cCraftPawnCtrl::setCraftResultElementList(EquipElementParamVec& list) {
    mResultElementList.deleteAll(true);
    for (u32 i = 0; i < list.length(); i++) {
        CDataEquipElementParam* pData = static_cast<CDataEquipElementParam*>(list.MtArray::operator[](i));
        CDataEquipElementParam* pNew = new (16) CDataEquipElementParam(pData->m_ucSlotNo, pData->m_unItemID);
        if (pNew != nullptr) {
            mResultElementList.add(pNew);
        }
    }
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::createCraftColorList(bool isEffect) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::createCraftColorList")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::isCreateGold(u32 type) {
    u32 t0 = getCreateGold(type);
    return sItemManager::getInstance()->mPoint[1] >= (mCreateCount * t0);
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getCreateGoldSub(u32 type, u32 recipeId, CommonU32Vec& pawnList) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCreateGoldSub")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getCreateGold(u32 type) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCreateGold")
    return {};
}

void sCraftManager::cCraftPawnCtrl::startCraftCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    this->mCraftReqResult = static_cast<RESULT>(pParam->getErrCode() >= 0 ? 1 : 2);
}

bool sCraftManager::cCraftPawnCtrl::startCraftReq() {
    mCraftStartData.setRecipeId(mRecipeId);
    mCraftStartData.setMainPawnId(mMainPawnId);
    mCraftStartData.setToppingUID(mToppingUID);
    mCraftStartData.setCreateCount(mCreateCount);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag == nullptr || pBag->startCraftReq<cCraftPawnCtrl>(mCraftStartData, mMaterialList, mSupportPawnList, &cCraftPawnCtrl::startCraftCallBack, this) == nullptr) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return false;
    }
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    return true;
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftStartLog() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftStartLog")
    /* stub */
}

bool sCraftManager::cCraftPawnCtrl::timeSavingReq(s32 select) {
    u32 costId = 0;
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getCraftSettingPacket()->m_nResult != 0) {
        return false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getCraftSettingPacket()->m_TimeSaveCostList.length() != 0) {
        u32 v0 = 0;
        do {
            CDataCraftTimeSaveCost* c = static_cast<CDataCraftTimeSaveCost*>(static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getCraftSettingPacket()->m_TimeSaveCostList.mpArray[v0]);
            if (c != nullptr && c->m_ucType == 5) {
                costId = c->m_ucID;
                break;
            }
            v0++;
        } while (v0 < static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getCraftSettingPacket()->m_TimeSaveCostList.length());
    }
    u32 id;
    bool isInit;
    if (select != -1) {
        if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getGetCraftProgressListPacket()->m_CraftProgressList.length() <= static_cast<u32>(select)) {
            return false;
        }
        CDataCraftProgress* d = static_cast<CDataCraftProgress*>(static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getGetCraftProgressListPacket()->m_CraftProgressList.mpArray[static_cast<u32>(select)]);
        if (d == nullptr) {
            return false;
        }
        sNetworkExt* n = static_cast<sNetworkExt*>(sNetwork::mpInstance);
        s32 t0 = n->mMyPawnMaxNum;
        cNetGameServer* g = n->mpGameServer;
        s32 max = g->mMyPawnList.length();
        max = t0 <= max ? t0 : max;
        if (max <= 0) {
            return false;
        }
        MtObject** t1 = g->mMyPawnList.mpArray;
        u32 t2 = d->m_CraftMainPawnInfo.m_unPawnID;
        s32 v1 = 0;
        cPawnListParam* p;
        do {
            p = static_cast<cPawnListParam*>(t1[v1]);
            if (static_cast<u32>(p->m_nPawnId) == t2) {
                goto found;
            }
            v1++;
        } while (v1 < max);
        return false;
    found:
        if (p == nullptr) {
            return false;
        }
        id = t2;
        isInit = false;
    } else {
        id = mMainPawnId;
        isInit = true;
    }
    if (id != 0 && costId != 0) {
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->craftTimeSaving(id, costId, 1, isInit);
        return true;
    }
    return false;
}

u32 sCraftManager::cCraftPawnCtrl::getTimeSavingCost(nCharacter::E_WALLET_POINT_TYPE walletType) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t2 = t1->getCraftSettingPacket();
    s32 t4 = t2->m_nResult;
    u32 v3_10;
    if (t4 != 0) {
        v3_10 = 0;
    } else {
        sNetwork* t5 = sNetwork::getInstance();
        cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
        nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t7 = t6->getCraftSettingPacket();
        if (t7->m_TimeSaveCostList.mLength == 0) {
            v3_10 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                sNetwork* t9 = sNetwork::getInstance();
                cNetGameServer* t10 = static_cast<sNetworkExt*>(t9)->getGameServer();
                nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t11 = t10->getCraftSettingPacket();
                MtObject* * t13 = t11->m_TimeSaveCostList.mpArray;
                MtObject* t14 = t13[i0_3];
                if (t14 != nullptr) {
                    CDataCraftTimeSaveCost* pCost = static_cast<CDataCraftTimeSaveCost*>(t14);
                    u8 t15 = pCost->m_ucType;
                    if (static_cast<unsigned int>(t15) == static_cast<unsigned int>(walletType)) {
                        v3_10 = pCost->m_unPrice;
                        return v3_10;
                    }
                }
                sNetwork* t16 = sNetwork::getInstance();
                cNetGameServer* t17 = static_cast<sNetworkExt*>(t16)->getGameServer();
                nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* t18 = t17->getCraftSettingPacket();
                if ((i0_3 + 1u) < t18->m_TimeSaveCostList.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_10 = 0;
        }
    }
    return v3_10;
}

void sCraftManager::cCraftPawnCtrl::getCraftItemCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    if (pParam->mErrCode > -1) {
        mCraftReqResult = CRAFT_REQ_RESULT_SUCCESS;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(3);
    } else {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
    }
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::getCraftItemReq(s32 index, u32 storageType) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCraftItemReq")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::getCraftProductInfoReq(s32 index) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getGetCraftProgressListPacket()->m_CraftProgressList.length() <= static_cast<u32>(index)) {
        return false;
    }
    CDataCraftProgress* d = static_cast<CDataCraftProgress*>(static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getGetCraftProgressListPacket()->m_CraftProgressList.mpArray[static_cast<u32>(index)]);
    if (d == nullptr) {
        return false;
    }
    sNetworkExt* n = static_cast<sNetworkExt*>(sNetwork::mpInstance);
    s32 t0 = n->mMyPawnMaxNum;
    cNetGameServer* g = n->mpGameServer;
    s32 max = g->mMyPawnList.length();
    max = t0 <= max ? t0 : max;
    if (max > 0) {
        MtObject** t1 = g->mMyPawnList.mpArray;
        u32 t2 = d->m_CraftMainPawnInfo.m_unPawnID;
        s32 v0 = 0;
        do {
            cPawnListParam* p = static_cast<cPawnListParam*>(t1[v0]);
            if (static_cast<u32>(p->m_nPawnId) == t2) {
                if (p != nullptr && g->getCraftProductInfo(t2, 0)) { return true; } return false;
            }
            v0++;
        } while (v0 < max);
    }
    return false;
}

sCraftManager::cCraftPawnCtrl::RESULT sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[252] != sNetworkExt::NET_STAT_REQ) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[252] == sNetworkExt::NET_STAT_ERROR) {
            return CRAFT_REQ_RESULT_ERROR;
        } else {
            return CRAFT_REQ_RESULT_SUCCESS;
        }
    } else {
        return CRAFT_REQ_RESULT_WAIT;
    }
}

void sCraftManager::cCraftPawnCtrl::setCraftProductInfoPacket(const CDataCraftProductInfo& Info) {
    mCraftProductInfo = Info;
}

const CDataCraftProductInfo* sCraftManager::cCraftPawnCtrl::getCraftProudctInfo() {
    return &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductInfoPacket()->m_CraftProductInfo;
}

bool sCraftManager::cCraftPawnCtrl::cancelCraftReq(s32 index) {
    if (static_cast<u32>(index) >= static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.length()) {
        return false;
    }
    
    CDataCraftProgress* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket()->m_CraftProgressList.at(static_cast<u32>(index));
    if (pData == nullptr) {
        return false;
    }
    
    s32 max = static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum());
    cNetGameServer* gameServer = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    cPawnListVec* pList = &gameServer->getMyPawnListRef();
    s32 length = static_cast<s32>(pList->length());
    max = max < length ? max : length;
    
    cPawnListParam* pParam = nullptr;
    for (s32 i = 0; i < max; i++) {
        if (static_cast<u32>((*pList)[i]->m_nPawnId) == pData->m_CraftMainPawnInfo.m_unPawnID) {
            pParam = (*pList)[i];
            break;
        }
    }
    
    if (pParam != nullptr) {
        u32 pawnId = static_cast<u32>(pParam->m_nPawnId);
        if (gameServer->cancelCraft(pawnId)) {
            mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
            return true;
        }
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
    }
    return false;
}

sCraftManager::cCraftPawnCtrl::RESULT sCraftManager::cCraftPawnCtrl::cancelCraftReqResult() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[254] == sNetworkExt::NET_STAT_ERROR) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return CRAFT_REQ_RESULT_ERROR;
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[254] == sNetworkExt::NET_STAT_REQ) {
            mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
            return CRAFT_REQ_RESULT_WAIT;
        } else {
            mCraftReqResult = CRAFT_REQ_RESULT_SUCCESS;
            return CRAFT_REQ_RESULT_SUCCESS;
        }
    }
}

MT_CTSTR sCraftManager::cCraftPawnCtrl::getCraftProgressListItemName(u32 index) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES* t2 = t1->getGetCraftProductPacket();
    s32 t4 = t2->m_nResult;
    if (t4 == 0) {
        sNetwork* t5 = sNetwork::getInstance();
        cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
        nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES* t7 = t6->getGetCraftProductPacket();
        u32 itemId = t7->m_CraftProduct.m_unItemID;
        sItemManager* t9 = sItemManager::getInstance();
        rItemList::rItemParam* pItemParam = t9->getItemParam(itemId);
        if (pItemParam != nullptr) {
            return pItemParam->getItemName();
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

u32 sCraftManager::cCraftPawnCtrl::getCraftProgressListItemId(u32 index) {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES* t2 = t1->getGetCraftProductPacket();
    s32 t4 = t2->m_nResult;
    if (t4 == 0) {
        sNetwork* t5 = sNetwork::getInstance();
        cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
        nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES* t7 = t6->getGetCraftProductPacket();
        return t7->m_CraftProduct.m_unItemID;
    } else {
        return 0;
    }
}

u32 sCraftManager::cCraftPawnCtrl::getCraftProgressListItemNum(u32 index) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_CraftProduct.m_unItemNum;
}

void sCraftManager::cCraftPawnCtrl::startUpGradeCallBack(void* param) {
    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(param) + 136)) > -1) {
        mCraftReqResult = CRAFT_REQ_RESULT_SUCCESS;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(4);
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(sCraftManager::getInstance()->mCraftUpGrade.getUpGradeItem());
        if (pParam != nullptr) {
            if (pParam->mGrade > 3) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(7);
            }
        }
    } else {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
    }
}

bool sCraftManager::cCraftPawnCtrl::startUpGradeReq() {
    mCraftUpGradeData.setMainPawnId(mMainPawnId);
    mCraftUpGradeData.setUID(mUpGradeUID);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag == nullptr || pBag->startCraftUpGradeReq<cCraftPawnCtrl>(mCraftUpGradeData, mMaterialList, mSupportPawnList, &cCraftPawnCtrl::startUpGradeCallBack, this) == nullptr) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return false;
    }
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    return true;
}

bool sCraftManager::cCraftPawnCtrl::isTopping() {
    return (*mToppingUID.ptr()) != 0;
}

MT_CTSTR sCraftManager::cCraftPawnCtrl::getToppingItemName() {
    MT_CTSTR UID = mToppingUID.ptr();
    CommonU32Vec storageList;
    storageList.setAutoDelete(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_CRAFT, storageList);
    for (u32 i = 0; i < storageList.length(); i++) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(i)->m_unvalue);
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
        if (pBag != nullptr) {
            u32 index = 0;
            if (pBag->searchItemUID(UID, &index)) {
                cItemParam* pItemSlotParam = pBag->getItemParam(index);
                if (pItemSlotParam != nullptr) {
                    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pItemSlotParam->getItemNo());
                    if (pItemParam != nullptr) {
                        return pItemParam->getItemName();
                    }
                }
            }
        }
    }
    return nullptr;
}

void sCraftManager::cCraftPawnCtrl::setToppingUID(MT_CTSTR UID, u32 analizeItemID) {
    mToppingUID = UID;
    mAnalizeItemId = analizeItemID;
}

void sCraftManager::cCraftPawnCtrl::setUpGradeUID(MT_CTSTR UID, u32 analizeItemID) {
    mUpGradeUID = UID;
    mAnalizeItemId = analizeItemID;
}

void sCraftManager::cCraftPawnCtrl::resetElement() {
    mElelemtSlotSelectNo = -1;
    mElementSlotNo1 = "";
    mElementSlotNo2 = "";
    mElementSlotNo3 = "";
    mElementSlotNo4 = "";
    mColorSlotNo1 = "";
    mColorNo = 3;
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isElementSlot(u32 type, bool isArmItem) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isElementSlot")
    return {};
}

u32 sCraftManager::cCraftPawnCtrl::getElementItemId(u32 type) {
    if (type >= 4) {
        return 0;
    }
    cItemParam* pItemSlot = sCraftManager::getInstance()->getProcessItemToSlotParam(sCraftManager::getInstance()->mCraftCtrl.getUpGradeUID());
    if (pItemSlot == nullptr) {
        return 0;
    }
    MT_CTSTR UID;
    switch (type) {
    case 0:
        UID = mElementSlotNo1.ptr();
        break;
    case 1:
        UID = mElementSlotNo2.ptr();
        break;
    case 2:
        UID = mElementSlotNo3.ptr();
        break;
    case 3:
        UID = mElementSlotNo4.ptr();
        break;
    default:
        return 0;
    }
    if (*UID != 0) {
        CommonU32Vec storageList;
        storageList.setAutoDelete(true);
        sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_CRAFT, storageList);
        for (u32 i = 0; i < storageList.length(); i++) {
            nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(i)->m_unvalue);
            if (!sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_OUT)) {
                continue;
            }
            sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
            if (pBag == nullptr) {
                continue;
            }
            u32 index = 0;
            if (pBag->searchItemUID(UID, &index)) {
                cItemParam* pItemSlotParam = pBag->getItemParam(index);
                if (pItemSlotParam != nullptr) {
                    return pItemSlotParam->getItemNo();
                }
            }
        }
    }
    switch (type) {
    case 0:
        return pItemSlot->getCraftParam()->getElementItemNo(0);
    case 1:
        return pItemSlot->getCraftParam()->getElementItemNo(1);
    case 2:
        return pItemSlot->getCraftParam()->getElementItemNo(2);
    case 3:
        return pItemSlot->getCraftParam()->getElementItemNo(3);
    default:
        return 0;
    }
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftElementUID(u32 slotNo, MT_CTSTR UID) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftElementUID")
    /* stub */
}

MT_CTSTR sCraftManager::cCraftPawnCtrl::getCraftElementUID(u32 slotNo) {
    switch (slotNo) {
        case 0:
        {
            return mElementSlotNo1.ptr();
        }
        case 1:
        {
            return mElementSlotNo2.ptr();
        }
        case 2:
        {
            return mElementSlotNo3.ptr();
        }
        case 3:
        {
            return mElementSlotNo4.ptr();
        }
        default:
        {
            return nullptr;
        }
    }
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isElementGoldSub(sCraftManager::MENU_TYPE type) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isElementGoldSub")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::isElementGold() {
    return isElementGoldSub(sCraftManager::MENU_TYPE_ELEMENT);
}

void sCraftManager::cCraftPawnCtrl::startElementAttachCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    this->mCraftReqResult = static_cast<RESULT>(pParam->getErrCode() >= 0 ? 1 : 2);
}

bool sCraftManager::cCraftPawnCtrl::startElementAttachReq() {
    mCraftUpGradeData.setMainPawnId(mMainPawnId);
    mCraftUpGradeData.setUID(mUpGradeUID);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag == nullptr || pBag->startCraftAttachElementReq<cCraftPawnCtrl>(mCraftUpGradeData, mElementList, mSupportPawnList, &cCraftPawnCtrl::startElementAttachCallBack, this) == nullptr) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return false;
    }
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    return true;
}

void sCraftManager::cCraftPawnCtrl::startElementDetachCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    this->mCraftReqResult = static_cast<RESULT>(pParam->getErrCode() >= 0 ? 1 : 2);
}

bool sCraftManager::cCraftPawnCtrl::startElementDetachReq() {
    mCraftUpGradeData.setMainPawnId(mMainPawnId);
    mCraftUpGradeData.setUID(mUpGradeUID);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag == nullptr || pBag->startCraftDetachElementReq<cCraftPawnCtrl>(mCraftUpGradeData, mElementList, mSupportPawnList, &cCraftPawnCtrl::startElementDetachCallBack, this) == nullptr) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return false;
    }
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    return true;
}

bool sCraftManager::cCraftPawnCtrl::isColor() {
    return (*mColorSlotNo1.ptr()) != 0;
}

MT_CTSTR sCraftManager::cCraftPawnCtrl::getColorEfcName() {
    CommonU32Vec storageList;
    storageList.setAutoDelete(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_CRAFT, storageList);
    MT_CTSTR UID = mColorSlotNo1.ptr();
    for (u32 i = 0; i < storageList.length(); i++) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(i)->m_unvalue);
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
        if (pBag != nullptr) {
            u32 index = 0;
            if (pBag->searchItemUID(UID, &index)) {
                cItemParam* pItemSlotParam = pBag->getItemParam(index);
                if (pItemSlotParam != nullptr) {
                    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pItemSlotParam->getItemNo());
                    if (pItemParam != nullptr) {
                        return pItemParam->getItemName();
                    }
                }
            }
        }
    }
    return nullptr;
}

void sCraftManager::cCraftPawnCtrl::setCraftColorUID(MT_CTSTR UID) {
    mColorSlotNo1 = UID;
}

bool sCraftManager::cCraftPawnCtrl::isColorGold() {
    return isElementGoldSub(sCraftManager::MENU_TYPE_COLOR);
}

void sCraftManager::cCraftPawnCtrl::startColorChangeCallBack(void* param) {
    sItemManager::stRequest* pReq = static_cast<sItemManager::stRequest*>(param);
    this->mCraftReqResult = static_cast<sCraftManager::cCraftPawnCtrl::RESULT>((static_cast<u32>(pReq->getErrCode()) >> 31) + 1u);
}

bool sCraftManager::cCraftPawnCtrl::startColorChangeReq() {
    mCraftColorChangeData.setMainPawnId(mMainPawnId);
    mCraftColorChangeData.setUID(mUpGradeUID);
    mCraftColorChangeData.setColor(mColorNo);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag == nullptr || pBag->startCraftColorChangeReq<cCraftPawnCtrl>(mCraftColorChangeData, mColorList, mSupportPawnList, &cCraftPawnCtrl::startColorChangeCallBack, this) == nullptr) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return false;
    }
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    return true;
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setExpLog() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setExpLog")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startCraftSkillAnalyzeReq(nCraft::E_CRAFT_TYPE craftType) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startCraftSkillAnalyzeReq")
    return {};
}

MtObject* sCraftManager::cCraftPawnCtrl::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftPawnCtrl;
}

const MtDTI& sCraftManager::cCraftRankUp::getDTI() const {
    return sCraftManager::cCraftRankUp::DTI;
}

void sCraftManager::cCraftRankUp::init() {
    mIsRankUp = false;
    mBonusExp = 0;
    mTotalExp = 0;
    mPawnId = 0;
    mAddExp = 0;
    mTotalCraftPoint = 0;
    mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
    mCraftRank = 0;
    mAddCraftPoint = 0;
}

bool sCraftManager::cCraftRankUp::craftPointReq(u32 pawnId, u32 Type, u32 level) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->craftSkillUp(pawnId, Type + 1u, level)) {
        mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
        return true;
    } else {
        return false;
    }
}

sCraftManager::cCraftRankUp::RESULT sCraftManager::cCraftRankUp::craftPointReqWait() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[259] == sNetworkExt::NET_STAT_ERROR) {
        mCraftReqResult = CRAFT_REQ_RESULT_ERROR;
        return CRAFT_REQ_RESULT_ERROR;
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[259] == sNetworkExt::NET_STAT_REQ) {
            mCraftReqResult = CRAFT_REQ_RESULT_WAIT;
            return CRAFT_REQ_RESULT_WAIT;
        } else {
            mCraftReqResult = CRAFT_REQ_RESULT_SUCCESS;
            return CRAFT_REQ_RESULT_SUCCESS;
        }
    }
}

MtObject* sCraftManager::cCraftRankUp::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftRankUp;
}

const MtDTI& sCraftManager::cCraftUpGrade::getDTI() const {
    return sCraftManager::cCraftUpGrade::DTI;
}

void sCraftManager::cCraftUpGrade::init() {
    mItemNo = 0;
    mBeforeItemNo = 0;
    mAddPoint = 0;
    mTotalPoint = 0;
    mUID = nullptr;
    mUpGradeHistory.setAutoDelete(true);
    mUpGradeHistory.deleteAll(true);
    mCharacterId = 0;
    mPawnId = 0;
    mEquipType = static_cast<nCharacterData::EQUIP_TYPE>(2);
    mEquipSlot = static_cast<nCharacterData::EQUIP_SLOT_TYPE>(0);
}

MtObject* sCraftManager::cCraftUpGrade::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftUpGrade;
}

const MtDTI& sCraftManager::cCraftUpGradeItemList::getDTI() const {
    return sCraftManager::cCraftUpGradeItemList::DTI;
}

MtObject* sCraftManager::cCraftUpGradeItemList::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftUpGradeItemList;
}

const MtDTI& sCraftManager::cCraftIrReductionData::getDTI() const {
    return sCraftManager::cCraftIrReductionData::DTI;
}

MtObject* sCraftManager::cCraftIrReductionData::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftIrReductionData;
}

const MtDTI& sCraftManager::cCraftRecipeControl::getDTI() const {
    return sCraftManager::cCraftRecipeControl::DTI;
}

sCraftManager::cCraftRecipeControl::~cCraftRecipeControl() {
    if (mMasterRecipeList.mLength != 0) {
        u32 v0_0 = mMasterRecipeList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMasterRecipeList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMasterRecipeList.mpArray[i0_3];
                v1_0 = mMasterRecipeList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMasterRecipeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMasterRecipeList.mpArray));
    }
    mMasterRecipeList.mpArray = nullptr;
    mMasterRecipeList.mBufsiz = 0;
    mMasterRecipeList.mLength = 0;
    if (mRecipeList.mLength != 0) {
        u32 v3_0 = mRecipeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mRecipeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mRecipeList.mpArray[i3_3];
                v4_0 = mRecipeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRecipeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecipeList.mpArray));
    }
    mRecipeList.mpArray = nullptr;
    mRecipeList.mBufsiz = 0;
    mRecipeList.mLength = 0;
}

void sCraftManager::cCraftRecipeControl::init() {
    mRecipeOffsetNum = 0;
    mState = RECIPE_STATE_NONE;
    mMasterRecipeList.mAutoDelete = true;
    if (mMasterRecipeList.mLength != 0) {
        u32 v0_0 = mMasterRecipeList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMasterRecipeList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMasterRecipeList.mpArray[i0_3];
                v1_0 = mMasterRecipeList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMasterRecipeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMasterRecipeList.mpArray));
    }
    mMasterRecipeList.mpArray = nullptr;
    mMasterRecipeList.mBufsiz = 0;
    mMasterRecipeList.mLength = 0;
    mRecipeList.mAutoDelete = true;
    if (mRecipeList.mLength != 0) {
        u32 v3_0 = mRecipeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mRecipeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mRecipeList.mpArray[i3_3];
                v4_0 = mRecipeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRecipeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecipeList.mpArray));
    }
    mRecipeList.mpArray = nullptr;
    mRecipeList.mBufsiz = 0;
    mRecipeList.mLength = 0;
}

__attribute__((weak)) void sCraftManager::cCraftRecipeControl::setRecipe(sCraftManager::RECIPE_TYPE type, void* packet) {
    DDON_STUB("sCraftManager::cCraftRecipeControl::setRecipe")
    /* stub */
}

void sCraftManager::cCraftRecipeControl::setRecipeDesignate(sCraftManager::RECIPE_TYPE type, void* packet) {
    if (type == sCraftManager::RECIPE_TYPE_UPGRADE) {
        setGradeupRecipeDesignate(packet);
    } else {
        if (type == sCraftManager::RECIPE_TYPE_CREATE) {
            setCreateRecipeDesignate(packet);
        }
    }
}

rCraftRecipe::cCraftRecipe* sCraftManager::cCraftRecipeControl::getRecipeDataToRecipeId(u32 recipeId) {
    if (mMasterRecipeList.mLength != 0) {
        u32 i = 0;
        do {
            rCraftRecipe::cCraftRecipe* pParam = static_cast<rCraftRecipe::cCraftRecipe*>(mMasterRecipeList.mpArray[i]);
            if (pParam != nullptr) {
                if (pParam->mRecipeId == recipeId) {
                    return pParam;
                }
            }
            i += 1u;
        } while (i < mMasterRecipeList.mLength);
    }
    return nullptr;
}

__attribute__((weak)) u32 sCraftManager::cCraftRecipeControl::setCreateRecipeSub(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, MDataCraftRecipeVec& list) {
    DDON_STUB("sCraftManager::cCraftRecipeControl::setCreateRecipeSub")
    return {};
}

__attribute__((weak)) void sCraftManager::cCraftRecipeControl::setCreateRecipeDesignate(void* packet) {
    DDON_STUB("sCraftManager::cCraftRecipeControl::setCreateRecipeDesignate")
    /* stub */
}

__attribute__((weak)) void sCraftManager::cCraftRecipeControl::setGradeupRecipe(void* packet) {
    DDON_STUB("sCraftManager::cCraftRecipeControl::setGradeupRecipe")
    /* stub */
}

__attribute__((weak)) void sCraftManager::cCraftRecipeControl::setGradeupRecipeDesignate(void* packet) {
    DDON_STUB("sCraftManager::cCraftRecipeControl::setGradeupRecipeDesignate")
    /* stub */
}

MtObject* sCraftManager::cCraftRecipeControl::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftRecipeControl;
}

const MtDTI& sCraftManager::stRecipeRequest::getDTI() const {
    return sCraftManager::stRecipeRequest::DTI;
}

MtObject* sCraftManager::stRecipeRequest::MyDTI::newInstance() const {
    return new (16u) sCraftManager::stRecipeRequest;
}

const MtDTI& sCraftManager::PawnCost::getDTI() const {
    return sCraftManager::PawnCost::DTI;
}

MtObject* sCraftManager::PawnCost::MyDTI::newInstance() const {
    return new (16u) sCraftManager::PawnCost;
}

inline sCraftManager::PawnCost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::PawnCost::MyDTI sCraftManager::PawnCost::DTI("sCraftManager::PawnCost", &::MtObject::DTI, 32ul, 0u, 0u);

inline sCraftManager::RecordRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::RecordRecipe::MyDTI sCraftManager::RecordRecipe::DTI("sCraftManager::RecordRecipe", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCraftManager::CreateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::CreateItem::MyDTI sCraftManager::CreateItem::DTI("sCraftManager::CreateItem", &::MtObject::DTI, 24ul, 0u, 0u);

inline sCraftManager::cAddExp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cAddExp::MyDTI sCraftManager::cAddExp::DTI("sCraftManager::cAddExp", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCraftManager::cCraftPawnCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftPawnCtrl::MyDTI sCraftManager::cCraftPawnCtrl::DTI("sCraftManager::cCraftPawnCtrl", &::MtObject::DTI, 480ul, 0u, 0u);

inline sCraftManager::cCraftRankUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftRankUp::MyDTI sCraftManager::cCraftRankUp::DTI("sCraftManager::cCraftRankUp", &::MtObject::DTI, 48ul, 0u, 0u);

inline sCraftManager::cCraftUpGrade::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftUpGrade::MyDTI sCraftManager::cCraftUpGrade::DTI("sCraftManager::cCraftUpGrade", &::MtObject::DTI, 80ul, 0u, 0u);

inline sCraftManager::cCraftUpGradeItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftUpGradeItemList::MyDTI sCraftManager::cCraftUpGradeItemList::DTI("sCraftManager::cCraftUpGradeItemList", &::MtObject::DTI, 48ul, 0u, 0u);

inline sCraftManager::cCraftFinishNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftFinishNotice::MyDTI sCraftManager::cCraftFinishNotice::DTI("sCraftManager::cCraftFinishNotice", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCraftManager::cCraftIrReductionData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftIrReductionData::MyDTI sCraftManager::cCraftIrReductionData::DTI("sCraftManager::cCraftIrReductionData", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCraftManager::cCraftRecipeControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftRecipeControl::MyDTI sCraftManager::cCraftRecipeControl::DTI("sCraftManager::cCraftRecipeControl", &::MtObject::DTI, 80ul, 0u, 0u);

inline sCraftManager::stRecipeRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::stRecipeRequest::MyDTI sCraftManager::stRecipeRequest::DTI("sCraftManager::stRecipeRequest", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCraftManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::MyDTI sCraftManager::DTI("sCraftManager", &::cSystem::DTI, 6992ul, 0u, 0u);

template MtTypedArray<rCraftRecipe::cCraftRecipe>::~MtTypedArray();

template MtTypedArray<sCraftManager::CreateItem>::~MtTypedArray();

template MtTypedArray<sCraftManager::PawnCost>::~MtTypedArray();

template MtTypedArray<sCraftManager::RecordRecipe>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftFinishNotice>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftIrReductionData>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftUpGradeItemList>::~MtTypedArray();

template MtTypedArray<sCraftManager::stRecipeRequest>::~MtTypedArray();

