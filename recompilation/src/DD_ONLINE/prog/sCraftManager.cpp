// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "sCraftManager.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Craft.h"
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

const MtDTI& sCraftManager::getDTI() const {
    return sCraftManager::DTI;
}

void* sCraftManager::operator new(size_t sz, u32 align) {
    return sCraftManager::getAllocator()->memAlloc(sz, align, sCraftManager::DTI.getID());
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
    // Approximate from the ELF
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

__attribute__((weak)) void sCraftManager::loadCraftResource() {
    DDON_STUB("sCraftManager::loadCraftResource")
    /* stub */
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
    // Approximate from the ELF
    if (type == RECIPE_TYPE_UPGRADE) {
        return &mGradeupRecipeControl[(static_cast<unsigned int>(category - 1) <= 26) ? static_cast<unsigned int>(category - 1) : 0u];
    } else {
        if (type == RECIPE_TYPE_CREATE) {
            return &mRecipeControl[(static_cast<unsigned int>(category - 1) <= 26) ? static_cast<unsigned int>(category - 1) : 0u];
        } else {
            return nullptr;
        }
    }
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
                            if (skill < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 80))) {
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 96)) + (static_cast<unsigned long>(skill) * 8)) + 0)) != 0) {
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 96)) + (static_cast<unsigned long>(skill) * 8)) + 0)) + 12)) + 1u;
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
            if (skill < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 80))) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 96)) + (static_cast<unsigned long>(skill) * 8)) + 0)) != 0) {
                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 96)) + (static_cast<unsigned long>(skill) * 8)) + 0)) + 12)) + 1u;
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
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1) + 80)) == 0) {
                        v8_0 = 0;
                        v8_1 = 0;
                    } else {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 0)) == 0) {
                            v4_0 = 0;
                        } else {
                            v4_0 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v3_1) + 96)) + 0)) + 12)) + 1u;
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

__attribute__((weak)) MT_CTSTR sCraftManager::getPawnName(u32 pawnId) {
    DDON_STUB("sCraftManager::getPawnName")
    return {};
}

__attribute__((weak)) u32 sCraftManager::getPawnRank(u32 pawnId) {
    DDON_STUB("sCraftManager::getPawnRank")
    return {};
}

__attribute__((weak)) u32 sCraftManager::getPawnRankLimit(u32 pawnId) {
    DDON_STUB("sCraftManager::getPawnRankLimit")
    return {};
}

u32 sCraftManager::getCraftRankLimit(u32 myLimit) {
    return (sGame::getInstance()->mLimitCraftLevel < myLimit) ? sGame::getInstance()->mLimitCraftLevel : myLimit;
}

__attribute__((weak)) u32 sCraftManager::getPawnCraftExp(u32 pawnId) {
    DDON_STUB("sCraftManager::getPawnCraftExp")
    return {};
}

u32 sCraftManager::getPawnCraftNextExp(rCraftElementExp* pCraftExp, u32 rank) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sCraftManager::sortByCost(const sCraftManager::PawnCost* src, const sCraftManager::PawnCost* dst, u32 param) {
    DDON_STUB("sCraftManager::sortByCost")
    return {};
}

__attribute__((weak)) u32 sCraftManager::getMyPawnCraftState(u32 pawnId) {
    DDON_STUB("sCraftManager::getMyPawnCraftState")
    return {};
}

s32 sCraftManager::getMyPawnNum() {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength);
}

u8 sCraftManager::getMyPawnState(u32 index) {
    // Approximate from the ELF
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
        return static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.getBuffer()[static_cast<int>(index)])->getState();
    } else {
        return 0;
    }
}

__attribute__((weak)) CDataCraftProgress* sCraftManager::getMyPawnCraftTaskInfo(u32 pawnId) {
    DDON_STUB("sCraftManager::getMyPawnCraftTaskInfo")
    return nullptr;
}

__attribute__((weak)) u32 sCraftManager::getMyPawnRankAll() {
    DDON_STUB("sCraftManager::getMyPawnRankAll")
    return {};
}

u32 sCraftManager::getMyPawnId(u32 index) {
    // Approximate from the ELF
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
        return static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.getBuffer()[static_cast<int>(index)])->m_nPawnId);
    } else {
        return 0;
    }
}

bool sCraftManager::isMyPawn(u32 pawnId) {
    // Approximate from the ELF
    u32 v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    int v2_0;
    if (v0_4 == 0) {
        v2_0 = 0;
    } else {
        MtObject* * v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_2)]) + 8)) == pawnId) {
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
    // Approximate from the ELF
    if (index < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength) {
        return static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.getBuffer()[static_cast<int>(index)])->m_nPawnId);
    } else {
        return 0;
    }
}

__attribute__((weak)) bool sCraftManager::isSupportSelectPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::isSupportSelectPawnId")
    return {};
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
    // Approximate from the ELF
    if (packet != nullptr) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(packet) + 12)) != 0) {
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

__attribute__((weak)) bool sCraftManager::isEnableCraftColorChange(u32 itemId) {
    DDON_STUB("sCraftManager::isEnableCraftColorChange")
    return {};
}

void sCraftManager::initCraftIrReductionData() {
    mCraftIrReductionDataState = IR_REDUCTION_DATA_STATE_NONE;
}

void sCraftManager::reqCraftIrReductionDataList() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sCraftManager::initCraftRecipeAll() {
    DDON_STUB("sCraftManager::initCraftRecipeAll")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void sCraftManager::noticeRecipeUpData(void* packet) {
    DDON_STUB("sCraftManager::noticeRecipeUpData")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::isDesignateListToCategory(sCraftManager::RECIPE_TYPE recipeType, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, CommonU32Vec& list) {
    DDON_STUB("sCraftManager::isDesignateListToCategory")
    return {};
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

__attribute__((weak)) bool sCraftManager::reqCreateRecipeToBaggage(CommonU32Vec& list) {
    DDON_STUB("sCraftManager::reqCreateRecipeToBaggage")
    return {};
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitCreateRecipeToBaggage() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearCreateRecipeToBaggage() {
    // Approximate from the ELF
    if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
        u32 category = 0;
        u32 i;
        for (;;) {
            u32 v1_0 = mRecipeControl[category].mMasterRecipeList.mLength;
            if (v1_0 != 0) {
                MtObject* * v1_1 = mRecipeControl[category].mMasterRecipeList.mpArray;
                i = 0;
                for (;;) {
                    if (v1_1[i] != nullptr) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v1_1[i]) + 40) = 0;
                    }
                    if ((i + 1u) < v1_0) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((category + 1u) != 27) {
                category = category + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) bool sCraftManager::reqUpGradeRecipeToBaggage(CommonU32Vec& list) {
    DDON_STUB("sCraftManager::reqUpGradeRecipeToBaggage")
    return {};
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitUpGradeRecipeToBaggage() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearGradeRecipeToBaggage() {
    // Approximate from the ELF
    u32 category = 0;
    u32 i;
    for (;;) {
        u32 v1_1 = mGradeupRecipeControl[category].mMasterRecipeList.mLength;
        if (v1_1 != 0) {
            MtObject* * v1_2 = mGradeupRecipeControl[category].mMasterRecipeList.mpArray;
            i = 0;
            for (;;) {
                if (v1_2[i] != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v1_2[i]) + 40) = 0;
                }
                if ((i + 1u) < v1_1) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
        if ((category + 1u) != 27) {
            category = category + 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) void sCraftManager::createPlusItemListSub(rItemList::MATERIAL_CATEGORY materialType, u32 rank) {
    DDON_STUB("sCraftManager::createPlusItemListSub")
    /* stub */
}

__attribute__((weak)) void sCraftManager::reqBaggageMaterialInfo(rItemList::MATERIAL_CATEGORY category) {
    DDON_STUB("sCraftManager::reqBaggageMaterialInfo")
    /* stub */
}

sCraftManager::BAGGAGE_MATERIAL_STATE sCraftManager::waitBaggageMaterialInfo() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    f32 t2 = mBaggageReqTimer;
    mBaggageReqTimer = t2 + (t0 / t1);
    return static_cast<BAGGAGE_MATERIAL_STATE>(!(1.0f > (t2 + (t0 / t1))) ? 2 : 1);
}

void sCraftManager::clearPlusItemList() {
    // Approximate from the ELF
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
    // Approximate from the ELF
    mMaterialCache = static_cast<unsigned char>(static_cast<unsigned long>(mMaterialCache) | static_cast<unsigned long>((type == 0) ? 1 : 2));
    createPlusItemListSub(static_cast<rItemList::MATERIAL_CATEGORY>(static_cast<unsigned long>(type != 0) | 26), rank);
}

void sCraftManager::createElementItemList(u32 type) {
    // Approximate from the ELF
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

__attribute__((weak)) rItemList::rItemParam* sCraftManager::getPlusItemListToItemParam(u32 index) {
    DDON_STUB("sCraftManager::getPlusItemListToItemParam")
    return nullptr;
}

void sCraftManager::clearProcessItemListAll() {
    // Approximate from the ELF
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
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_CATEGORY* p2 = sCraftManager::mEquipCategoryTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 9u);
    return 0;
}

u32 sCraftManager::getProcessItemCategoryNum(nCharacterData::EQUIP_CATEGORY category) {
    // Approximate from the ELF
    const nCharacterData::EQUIP_CATEGORY* p0_0 = sCraftManager::mEquipCategoryTbl;
    unsigned int i0_1 = 0;
    u32 index;
    for (;;) {
        if ((*p0_0) == category) {
            if (i0_1 > 9u) {
                return 0;
            } else {
                index = i0_1;
                break;
            }
        } else {
            if ((i0_1 + 1u) <= 9u) {
                p0_0 += 1;
                i0_1 += 1u;
            } else {
                index = 0;
                break;
            }
        }
    }
    return mProcessItemList[index].mLength;
}

sCraftManager::cCraftUpGradeItemList* sCraftManager::getProcessItemList(u32 itemCate, u32 index) {
    if (index < mProcessItemList[itemCate].mLength) {
        return static_cast<cCraftUpGradeItemList*>(mProcessItemList[itemCate].mpArray[index]);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) rItemList::rItemParam* sCraftManager::getProcessItemListToItemParam(nCharacterData::EQUIP_CATEGORY category, u32 index) {
    DDON_STUB("sCraftManager::getProcessItemListToItemParam")
    return nullptr;
}

__attribute__((weak)) cItemParam* sCraftManager::getProcessItemListToSlotParam(nCharacterData::EQUIP_CATEGORY category, u32 index) {
    DDON_STUB("sCraftManager::getProcessItemListToSlotParam")
    return nullptr;
}

__attribute__((weak)) cItemParam* sCraftManager::getProcessItemToSlotParam(MT_CTSTR UID) {
    DDON_STUB("sCraftManager::getProcessItemToSlotParam")
    return nullptr;
}

__attribute__((weak)) u32 sCraftManager::getCapPassNum(u32 cap, rCraftCapPass* pRes) {
    DDON_STUB("sCraftManager::getCapPassNum")
    return {};
}

cCraftCapPassData* sCraftManager::getCraftCapDataFromStartLv(rCraftCapPass* pCapRes, u32 startLv) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) u32 sCraftManager::getCapRecipeToPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::getCapRecipeToPawnId")
    return {};
}

__attribute__((weak)) void sCraftManager::addCraftNotice(u32 pawnId) {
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

__attribute__((weak)) u32 sCraftManager::getCraftElementGold(u16 rank) {
    DDON_STUB("sCraftManager::getCraftElementGold")
    return {};
}

__attribute__((weak)) cCraftElementExpData* sCraftManager::getCraftElementExpData(u16 rank) {
    DDON_STUB("sCraftManager::getCraftElementExpData")
    return nullptr;
}

__attribute__((weak)) u32 sCraftManager::getCraftColorGold(u16 rank) {
    DDON_STUB("sCraftManager::getCraftColorGold")
    return {};
}

__attribute__((weak)) cCraftElementExpData* sCraftManager::getCraftColorExpData(u16 rank) {
    DDON_STUB("sCraftManager::getCraftColorExpData")
    return nullptr;
}

__attribute__((weak)) MtTypedArray<CDataEquipElementParam>* sCraftManager::isCraftElementRelease(cItemParam* pItemParam) {
    DDON_STUB("sCraftManager::isCraftElementRelease")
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

inline sCraftManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::MyDTI sCraftManager::DTI("sCraftManager", &::cSystem::DTI, 6992ul, 0u, 0u);

sCraftManager* sCraftManager::mpInstance;

alignas(4) unsigned char sCraftManager_mEquipCategoryTbl_bytes[40] __asm__("_ZN13sCraftManager17mEquipCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00};

MtObject* sCraftManager::MyDTI::newInstance() const {
    return new (16u) sCraftManager;
}

const MtDTI& sCraftManager::cCraftFinishNotice::getDTI() const {
    return sCraftManager::cCraftFinishNotice::DTI;
}

inline sCraftManager::cCraftFinishNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftFinishNotice::MyDTI sCraftManager::cCraftFinishNotice::DTI("sCraftManager::cCraftFinishNotice", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCraftManager::cCraftFinishNotice::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftFinishNotice;
}

const MtDTI& sCraftManager::cAddExp::getDTI() const {
    return sCraftManager::cAddExp::DTI;
}

inline sCraftManager::cAddExp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cAddExp::MyDTI sCraftManager::cAddExp::DTI("sCraftManager::cAddExp", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCraftManager::cAddExp::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cAddExp;
}

const MtDTI& sCraftManager::RecordRecipe::getDTI() const {
    return sCraftManager::RecordRecipe::DTI;
}

inline sCraftManager::RecordRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::RecordRecipe::MyDTI sCraftManager::RecordRecipe::DTI("sCraftManager::RecordRecipe", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCraftManager::RecordRecipe::MyDTI::newInstance() const {
    return new (16u) sCraftManager::RecordRecipe;
}

const MtDTI& sCraftManager::CreateItem::getDTI() const {
    return sCraftManager::CreateItem::DTI;
}

inline sCraftManager::CreateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::CreateItem::MyDTI sCraftManager::CreateItem::DTI("sCraftManager::CreateItem", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sCraftManager::CreateItem::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sCraftManager::CreateItem;
}

const MtDTI& sCraftManager::cCraftPawnCtrl::getDTI() const {
    return sCraftManager::cCraftPawnCtrl::DTI;
}

__attribute__((noinline)) sCraftManager::cCraftPawnCtrl::~cCraftPawnCtrl() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::~cCraftPawnCtrl")
    /* stub */
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::init() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::init")
    /* stub */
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

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isCraftPawn(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isCraftPawn")
    return {};
}

u32 sCraftManager::cCraftPawnCtrl::getProgressStatus(u32 pawnId) {
    // Approximate from the ELF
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

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setContinuePawn(s32 dec_count) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setContinuePawn")
    /* stub */
}

__attribute__((weak)) MT_CTSTR sCraftManager::cCraftPawnCtrl::getPawnNameToPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnNameToPawnId")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::isCreatePawn(u32 pawnId) {
    return true;
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getPawnSkillLvSub(s32 pawnId, u32 skill, bool isZero) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnSkillLvSub")
    return {};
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

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getCraftMoreTimeSub(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCraftMoreTimeSub")
    return {};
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

__attribute__((weak)) s32 sCraftManager::cCraftPawnCtrl::getCraftTaskInfo(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCraftTaskInfo")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getPawnProgressRecipeIdToPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnProgressRecipeIdToPawnId")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getPawnProgressRemainTimeToPawnId(u32 pawnId) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getPawnProgressRemainTimeToPawnId")
    return {};
}

__attribute__((weak)) cPawnListParam* sCraftManager::cCraftPawnCtrl::getCraftTaskToIndex(u32 index) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCraftTaskToIndex")
    return nullptr;
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isParty() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isParty")
    return {};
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

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::createCraftDetachElementList(u32 slotNo) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::createCraftDetachElementList")
    /* stub */
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftResultElementList(EquipElementParamVec& list) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftResultElementList")
    /* stub */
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

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::startCraftCallBack(void* param) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startCraftCallBack")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startCraftReq() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startCraftReq")
    return {};
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftStartLog() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftStartLog")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::timeSavingReq(s32 select) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::timeSavingReq")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getTimeSavingCost(nCharacter::E_WALLET_POINT_TYPE walletType) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getTimeSavingCost")
    return {};
}

void sCraftManager::cCraftPawnCtrl::getCraftItemCallBack(void* param) {
    // Approximate from the ELF
    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(param) + 136)) > -1) {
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

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::getCraftProductInfoReq(s32 index) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getCraftProductInfoReq")
    return {};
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

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftProductInfoPacket(const CDataCraftProductInfo& Info) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftProductInfoPacket")
    /* stub */
}

const CDataCraftProductInfo* sCraftManager::cCraftPawnCtrl::getCraftProudctInfo() {
    return &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductInfoPacket()->m_CraftProductInfo;
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::cancelCraftReq(s32 index) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::cancelCraftReq")
    return {};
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
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_nResult == 0) {
        u32 itemId = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_CraftProduct.m_unItemID;
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(itemId);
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
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_nResult == 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_CraftProduct.m_unItemID;
    } else {
        return 0;
    }
}

u32 sCraftManager::cCraftPawnCtrl::getCraftProgressListItemNum(u32 index) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProductPacket()->m_CraftProduct.m_unItemNum;
}

void sCraftManager::cCraftPawnCtrl::startUpGradeCallBack(void* param) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startUpGradeReq() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startUpGradeReq")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::isTopping() {
    return (*mToppingUID.ptr()) != 0;
}

__attribute__((weak)) MT_CTSTR sCraftManager::cCraftPawnCtrl::getToppingItemName() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getToppingItemName")
    return {};
}

void sCraftManager::cCraftPawnCtrl::setToppingUID(MT_CTSTR UID, u32 analizeItemID) {
    // Approximate from the ELF
    mToppingUID = UID;
    mAnalizeItemId = analizeItemID;
}

void sCraftManager::cCraftPawnCtrl::setUpGradeUID(MT_CTSTR UID, u32 analizeItemID) {
    // Approximate from the ELF
    mUpGradeUID = UID;
    mAnalizeItemId = analizeItemID;
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::resetElement() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::resetElement")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::isElementSlot(u32 type, bool isArmItem) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::isElementSlot")
    return {};
}

__attribute__((weak)) u32 sCraftManager::cCraftPawnCtrl::getElementItemId(u32 type) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getElementItemId")
    return {};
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

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::startElementAttachCallBack(void* param) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startElementAttachCallBack")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startElementAttachReq() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startElementAttachReq")
    return {};
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::startElementDetachCallBack(void* param) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startElementDetachCallBack")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startElementDetachReq() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startElementDetachReq")
    return {};
}

bool sCraftManager::cCraftPawnCtrl::isColor() {
    return (*mColorSlotNo1.ptr()) != 0;
}

__attribute__((weak)) MT_CTSTR sCraftManager::cCraftPawnCtrl::getColorEfcName() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::getColorEfcName")
    return {};
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setCraftColorUID(MT_CTSTR UID) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setCraftColorUID")
    /* stub */
}

bool sCraftManager::cCraftPawnCtrl::isColorGold() {
    return isElementGoldSub(sCraftManager::MENU_TYPE_COLOR);
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::startColorChangeCallBack(void* param) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startColorChangeCallBack")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startColorChangeReq() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startColorChangeReq")
    return {};
}

__attribute__((weak)) void sCraftManager::cCraftPawnCtrl::setExpLog() {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::setExpLog")
    /* stub */
}

__attribute__((weak)) bool sCraftManager::cCraftPawnCtrl::startCraftSkillAnalyzeReq(nCraft::E_CRAFT_TYPE craftType) {
    DDON_STUB("sCraftManager::cCraftPawnCtrl::startCraftSkillAnalyzeReq")
    return {};
}

inline sCraftManager::cCraftPawnCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftPawnCtrl::MyDTI sCraftManager::cCraftPawnCtrl::DTI("sCraftManager::cCraftPawnCtrl", &::MtObject::DTI, 480ul, 0u, 0u);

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

inline sCraftManager::cCraftRankUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftRankUp::MyDTI sCraftManager::cCraftRankUp::DTI("sCraftManager::cCraftRankUp", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sCraftManager::cCraftRankUp::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftRankUp;
}

const MtDTI& sCraftManager::cCraftUpGrade::getDTI() const {
    return sCraftManager::cCraftUpGrade::DTI;
}

__attribute__((weak)) void sCraftManager::cCraftUpGrade::init() {
    DDON_STUB("sCraftManager::cCraftUpGrade::init")
    /* stub */
}

inline sCraftManager::cCraftUpGrade::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftUpGrade::MyDTI sCraftManager::cCraftUpGrade::DTI("sCraftManager::cCraftUpGrade", &::MtObject::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* sCraftManager::cCraftUpGrade::MyDTI::newInstance() const {
    DDON_STUB("sCraftManager::cCraftUpGrade::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCraftManager::cCraftUpGradeItemList::getDTI() const {
    return sCraftManager::cCraftUpGradeItemList::DTI;
}

inline sCraftManager::cCraftUpGradeItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftUpGradeItemList::MyDTI sCraftManager::cCraftUpGradeItemList::DTI("sCraftManager::cCraftUpGradeItemList", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sCraftManager::cCraftUpGradeItemList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sCraftManager::cCraftUpGradeItemList;
}

const MtDTI& sCraftManager::cCraftIrReductionData::getDTI() const {
    return sCraftManager::cCraftIrReductionData::DTI;
}

inline sCraftManager::cCraftIrReductionData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftIrReductionData::MyDTI sCraftManager::cCraftIrReductionData::DTI("sCraftManager::cCraftIrReductionData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCraftManager::cCraftIrReductionData::MyDTI::newInstance() const {
    return new (16u) sCraftManager::cCraftIrReductionData;
}

const MtDTI& sCraftManager::cCraftRecipeControl::getDTI() const {
    return sCraftManager::cCraftRecipeControl::DTI;
}

__attribute__((noinline)) sCraftManager::cCraftRecipeControl::~cCraftRecipeControl() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (mMasterRecipeList.mLength != 0) {
        u32 i = 0;
        do {
            if (mMasterRecipeList.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMasterRecipeList.mpArray[i]) + 8)) == recipeId) {
                    return static_cast<rCraftRecipe::cCraftRecipe*>(mMasterRecipeList.mpArray[i]);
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

inline sCraftManager::cCraftRecipeControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::cCraftRecipeControl::MyDTI sCraftManager::cCraftRecipeControl::DTI("sCraftManager::cCraftRecipeControl", &::MtObject::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* sCraftManager::cCraftRecipeControl::MyDTI::newInstance() const {
    DDON_STUB("sCraftManager::cCraftRecipeControl::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCraftManager::stRecipeRequest::getDTI() const {
    return sCraftManager::stRecipeRequest::DTI;
}

inline sCraftManager::stRecipeRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::stRecipeRequest::MyDTI sCraftManager::stRecipeRequest::DTI("sCraftManager::stRecipeRequest", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCraftManager::stRecipeRequest::MyDTI::newInstance() const {
    return new (16u) sCraftManager::stRecipeRequest;
}

const MtDTI& sCraftManager::PawnCost::getDTI() const {
    return sCraftManager::PawnCost::DTI;
}

inline sCraftManager::PawnCost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCraftManager::PawnCost::MyDTI sCraftManager::PawnCost::DTI("sCraftManager::PawnCost", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* sCraftManager::PawnCost::MyDTI::newInstance() const {
    return new (16u) sCraftManager::PawnCost;
}

template MtTypedArray<rCraftRecipe::cCraftRecipe>::~MtTypedArray();

template MtTypedArray<sCraftManager::CreateItem>::~MtTypedArray();

template MtTypedArray<sCraftManager::RecordRecipe>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftFinishNotice>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftIrReductionData>::~MtTypedArray();

template MtTypedArray<sCraftManager::cCraftUpGradeItemList>::~MtTypedArray();

template MtTypedArray<sCraftManager::stRecipeRequest>::~MtTypedArray();

