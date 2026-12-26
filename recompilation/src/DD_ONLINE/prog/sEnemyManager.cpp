// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sEnemyManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "nCastUtility.h"
#include "../../generated/shared/nEnemy.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAdjustParam.h"
#include "rEmBaseInfoSv.h"
#include "rEnemyGroup.h"
#include "rHumanEnemyCustomSkill.h"
#include "rHumanEnemyEquip.h"
#include "rHumanEnemyPreset.h"
#include "sArchiveManager.h"
#include "sPlayerManager.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm010210.h"
#include "uEm010820.h"
#include "uEm011400.h"
#include "uEm011500.h"
#include "uEm015010.h"
#include "uEm015506.h"
#include "uEm015620.h"
#include "uEm015717.h"
#include "uEm015720.h"
#include "uEm015850.h"
#include "uEm020601.h"
#include "uEm2Leg.h"
#include "uEm2LegFlyL.h"
#include "uEm2LegFlyS.h"
#include "uEm2LegL.h"
#include "uEm4Leg.h"
#include "uEm4LegFlyL.h"
#include "uEm4LegL.h"
#include "uEmFloat.h"
#include "uEmOm.h"
#include "uEmPeace.h"
#include "uEmWeak.h"
#include "uEnemy.h"
#include "uHumanEnemy.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sEnemyManager::getDTI() const {
    return sEnemyManager::DTI;
}

void* sEnemyManager::operator new(size_t sz, u32 align) {
    return sEnemyManager::getAllocator()->memAlloc(sz, align, sEnemyManager::DTI.getID());
}

sEnemyManager::sEnemyManager() {
    sEnemyManager::mpInstance = this;
    mpEnemyGroup = nullptr;
    mSystemTimer = 0.0f;
    mprHumanEmCustomSkill = nullptr;
    mprHumanEmEquip = nullptr;
    mprHumanEmPriset = nullptr;
    mprShakeChanceAdj = nullptr;
    mSystemTimerMax = 3.4028235e38f;
    mpEmBaseInfoSv = nullptr;
    mpEnemyAdjustParam = nullptr;
    sUnitManager::init();
}

sEnemyManager::~sEnemyManager() {
    releaseResource();
    sEnemyManager::mpInstance = nullptr;
}

void sEnemyManager::createProperty(MtPropertyList& s) {
    this->sUnitManager::createProperty(s);
}

MtUI* sEnemyManager::createUI(MtProperty& prop) {
    return this->sUnitManager::createUI(prop);
}

bool sEnemyManager::update() {
    mEnemyDistanceInfo.update();
    return this->sUnitManager::update();
}

void sEnemyManager::createResource() {
    MT_CTSTR emTag = "em_common";
    rEmBaseInfoSv* pEmBaseInfo = static_cast<rEmBaseInfoSv*>(sArchiveManager::getInstance()->createRes(emTag, "RES_EM_BASEINFO", 1, false));
    if (pEmBaseInfo != nullptr) {
        setEmBaseInfoSv(pEmBaseInfo);
        pEmBaseInfo->release();
    }
    cResource* pAdj = sArchiveManager::getInstance()->createRes(emTag, "RES_ID_SHAKE_CHANCE_AJP", 1, false);
    if (pAdj != nullptr) {
        mprShakeChanceAdj = static_cast<rAdjustParam*>(pAdj);
        mprShakeChanceAdj->addRef();
        pAdj->release();
    }
    MT_CTSTR hmemTag = "game_common";
    cResource* pRes = sArchiveManager::getInstance()->createRes(hmemTag, "RES_ID_PRESET_HMPRE", 1, false);
    if (pRes != nullptr) {
        mprHumanEmPriset = static_cast<rHumanEnemyPreset*>(pRes);
        mprHumanEmPriset->addRef();
        pRes->release();
    }
    pRes = sArchiveManager::getInstance()->createRes(hmemTag, "RES_ID_EQUIPLIST_HMEQ", 1, false);
    if (pRes != nullptr) {
        mprHumanEmEquip = static_cast<rHumanEnemyEquip*>(pRes);
        mprHumanEmEquip->addRef();
        pRes->release();
    }
    pRes = sArchiveManager::getInstance()->createRes(hmemTag, "RES_ID_CUSTOMLIST_HMCS", 1, false);
    if (pRes != nullptr) {
        mprHumanEmCustomSkill = static_cast<rHumanEnemyCustomSkill*>(pRes);
        mprHumanEmCustomSkill->addRef();
        pRes->release();
    }
    mpEnemyGroup = static_cast<rEnemyGroup*>(sArchiveManager::getInstance()->createRes(hmemTag, "RES_ID_ENEMY_GROUP", 1, false));
    pRes = sArchiveManager::getInstance()->createRes(emTag, "RES_ID_EM_ADJUST", 1, false);
    if (pRes != nullptr) {
        mpEnemyAdjustParam = static_cast<rAdjustParam*>(pRes);
        mpEnemyAdjustParam->addRef();
        pRes->release();
    }
}

void sEnemyManager::releaseResource() {
    if (mpEmBaseInfoSv != nullptr) {
        mpEmBaseInfoSv->release();
        mpEmBaseInfoSv = nullptr;
    }
    if (mprHumanEmPriset != nullptr) {
        mprHumanEmPriset->release();
        mprHumanEmPriset = nullptr;
    }
    if (mprHumanEmEquip != nullptr) {
        mprHumanEmEquip->release();
        mprHumanEmEquip = nullptr;
    }
    if (mprHumanEmCustomSkill != nullptr) {
        mprHumanEmCustomSkill->release();
        mprHumanEmCustomSkill = nullptr;
    }
    if (mpEnemyGroup != nullptr) {
        mpEnemyGroup->release();
        mpEnemyGroup = nullptr;
    }
    if (mprShakeChanceAdj != nullptr) {
        mprShakeChanceAdj->release();
        mprShakeChanceAdj = nullptr;
    }
    if (mpEnemyAdjustParam != nullptr) {
        mpEnemyAdjustParam->release();
        mpEnemyAdjustParam = nullptr;
    }
}

__attribute__((weak)) estUnitType<uDDOModel, void> sEnemyManager::createUnit(u32 unique_id, u32 enemyID) {
    DDON_STUB("sEnemyManager::createUnit")
    __builtin_unreachable();
}

bool sEnemyManager::isCategoryActive(nEnemy::ENEMY_CATEGORY category, u32 enemyID) const {
    bool b3_0;
    if (mpEmBaseInfoSv == nullptr) {
        b3_0 = false;
    } else {
        u32 v0_10 = mpEmBaseInfoSv->getDataNum();
        if (v0_10 == 0) {
            b3_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cEmBaseInfoSv* t0 = mpEmBaseInfoSv->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mEnemyID == enemyID) {
                        b3_0 = ((t0->mEmCategory >> (category & 31)) & 1u) != 0;
                        return b3_0;
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            b3_0 = false;
        }
    }
    return b3_0;
}

u32 sEnemyManager::getLodDistDataKindNum() {
    return 4;
}

u32 sEnemyManager::getLodDistDataKind(uBaseModel* bm) {
    if (bm != nullptr) {
        const MtDTI& t0 = bm->getDTI();
        MT_CTSTR v0_1 = uEnemy::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<u32>(static_cast<uEnemy*>(bm)->getBodySize());
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return 1;
}

MtVector2 sEnemyManager::getLosDistDataParam(u32 num) {
    const MtVector2 LODDistParamArray[4] = {MtVector2(6000.0f, 3000.0f), MtVector2(7000.0f, 4000.0f), MtVector2(8000.0f, 5000.0f), MtVector2(10000.0f, 8000.0f)};
    return LODDistParamArray[num];
}

void sEnemyManager::setLODDist(uBaseModel* bm) {
    sUnitManager::cLODDistData* pLodData = getLodDistData(getLodDistDataKind(bm));
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(bm) + 0x190) = pLodData->getLow();
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(bm) + 0x194) = pLodData->getMed();
}

f32 sEnemyManager::getShakeChanceAdjust(u32 index) const {
    if (mprShakeChanceAdj != nullptr) {
        cAdjustParam* pParam = mprShakeChanceAdj->getData(index);
        if (pParam != nullptr) {
            return pParam->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

const cHumanEnemyEquip* sEnemyManager::getHumanEnemyEquipData(u32 presetId) const {
    if (mprHumanEmPriset != nullptr) {
        if (mprHumanEmPriset->getDataNum() != 0) {
            unsigned int i0_3 = 0;
            unsigned int i2_11;
            for (;;) {
                cHumanEnemyPreset* v1_10 = mprHumanEmPriset->getData(i0_3);
                if (v1_10 != nullptr) {
                    if (v1_10->mId == presetId) {
                        if (mprHumanEmEquip->getDataNum() != 0) {
                            i2_11 = 0;
                            for (;;) {
                                cHumanEnemyEquip* t0 = mprHumanEmEquip->getData(i2_11);
                                if (t0 != nullptr) {
                                    if (t0->mId == v1_10->mEquipListId) {
                                        return mprHumanEmEquip->getData(i2_11);
                                    }
                                }
                                if ((i2_11 + 1u) < mprHumanEmEquip->getDataNum()) {
                                    i2_11 += 1u;
                                } else {
                                    goto loop_779d70_end;
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            loop_779d70_end:;
        }
    }
    return nullptr;
}

const cHumanEnemyCustomSkill* sEnemyManager::getHumanEnemyCustomSkill(u32 presetId) const {
    if (mprHumanEmPriset != nullptr) {
        if (mprHumanEmPriset->getDataNum() != 0) {
            unsigned int i0_3 = 0;
            unsigned int i2_11;
            for (;;) {
                cHumanEnemyPreset* v2_10 = mprHumanEmPriset->getData(i0_3);
                if (v2_10->mId != presetId) {
                    if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v2_10 != nullptr) {
                        if (mprHumanEmCustomSkill->getDataNum() != 0) {
                            i2_11 = 0;
                            for (;;) {
                                if (mprHumanEmCustomSkill->getData(i2_11)->mId == v2_10->mCustomSkillListId) {
                                    return mprHumanEmCustomSkill->getData(i2_11);
                                } else {
                                    if ((i2_11 + 1u) < mprHumanEmCustomSkill->getDataNum()) {
                                        i2_11 += 1u;
                                    } else {
                                        goto loop_779e70_end;
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
            }
            loop_779e70_end:;
        }
    }
    return nullptr;
}

u32 sEnemyManager::getHumanEnemyEditType(u32 presetId) const {
    u32 v2_8;
    if (mprHumanEmPriset == nullptr) {
        v2_8 = 0;
    } else {
        if (mprHumanEmPriset->getDataNum() == 0) {
            v2_8 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cHumanEnemyPreset* t0 = mprHumanEmPriset->getData(i0_3);
                if (t0->mId != presetId) {
                    if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (t0 == nullptr) {
                        v2_8 = 0;
                    } else {
                        v2_8 = t0->mEditType;
                    }
                    return v2_8;
                }
            }
            v2_8 = 0;
        }
    }
    return v2_8;
}

bool sEnemyManager::isHumanEnemyMontageRandom(u32 presetId) const {
    bool b2_0;
    if (mprHumanEmPriset == nullptr) {
        b2_0 = false;
    } else {
        if (mprHumanEmPriset->getDataNum() == 0) {
            b2_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cHumanEnemyPreset* t0 = mprHumanEmPriset->getData(i0_3);
                if (t0->mId != presetId) {
                    if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (t0 != nullptr) {
                        b2_0 = !t0->mIsDisableMontageRandam;
                    } else {
                        b2_0 = false;
                    }
                    return b2_0;
                }
            }
            b2_0 = false;
        }
    }
    return b2_0;
}

bool sEnemyManager::isHumanEnemyBeginBattleVoice(u32 presetId) const {
    bool b2_0;
    if (mprHumanEmPriset == nullptr) {
        b2_0 = false;
    } else {
        if (mprHumanEmPriset->getDataNum() == 0) {
            b2_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cHumanEnemyPreset* t0 = mprHumanEmPriset->getData(i0_3);
                if (t0->mId != presetId) {
                    if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (t0 != nullptr) {
                        b2_0 = !t0->mIsDisableBeginBattleVoice;
                    } else {
                        b2_0 = false;
                    }
                    return b2_0;
                }
            }
            b2_0 = false;
        }
    }
    return b2_0;
}

bool sEnemyManager::isHumanEnemyOriginalCsArc(u32 presetId) const {
    bool b2_0;
    if (mprHumanEmPriset == nullptr) {
        b2_0 = false;
    } else {
        if (mprHumanEmPriset->getDataNum() == 0) {
            b2_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cHumanEnemyPreset* t0 = mprHumanEmPriset->getData(i0_3);
                if (t0->mId != presetId) {
                    if ((i0_3 + 1u) < mprHumanEmPriset->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (t0 != nullptr) {
                        b2_0 = t0->mIsOriginalCustomSkillArc;
                    } else {
                        b2_0 = false;
                    }
                    return b2_0;
                }
            }
            b2_0 = false;
        }
    }
    return b2_0;
}

__attribute__((weak)) bool sEnemyManager::isRageEnemy() {
    DDON_STUB("sEnemyManager::isRageEnemy")
    return {};
}

f32 sEnemyManager::getEmAdjustParam(nEnemy::EM_ADJUST_PARAM param) const {
    if (mpEnemyAdjustParam != nullptr) {
        if (static_cast<unsigned int>(param) < mpEnemyAdjustParam->getDataNum()) {
            cAdjustParam* pParam = mpEnemyAdjustParam->getData(static_cast<u32>(param));
            if (pParam != nullptr) {
                return pParam->mParam;
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

u32 sEnemyManager::getEnemyGroupId(u32 em_id) {
    u32 v6_1;
    if (mpEnemyGroup == nullptr) {
        v6_1 = 0;
    } else {
        if (mpEnemyGroup->getDataNum() == 0) {
            v6_1 = 0;
        } else {
            unsigned int i0_10 = 0;
            unsigned int i1_10;
            const MtDTI* v2_0;
            for (;;) {
                cEnemyGroup* v1_3 = mpEnemyGroup->getData(i0_10);
                if (v1_3 != nullptr) {
                    if (v1_3->mEmList.mLength != 0) {
                        i1_10 = 0;
                        for (;;) {
                            MtObject* v2_9 = v1_3->mEmList.mpArray[i1_10];
                            const MtDTI& t0 = v2_9->getDTI();
                            MT_CTSTR v2_1 = cEnemyGroup::cEmList::DTI.mName;
                            v2_0 = &t0;
                            for (;;) {
                                if (v2_1 != v2_0->mName) {
                                    if (v2_0->mpParent != nullptr) {
                                        v2_0 = v2_0->mpParent;
                                    } else {
                                        break;
                                    }
                                } else {
                                    if ((v2_9 != nullptr) && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_9) + 8)) == em_id)) {
                                        v6_1 = v1_3->mEnemyGroupId;
                                        return v6_1;
                                    }
                                    break;
                                }
                            }
                            if ((i1_10 + 1u) < v1_3->mEmList.mLength) {
                                i1_10 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
                if ((i0_10 + 1u) < mpEnemyGroup->getDataNum()) {
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
            v6_1 = 0;
        }
    }
    return v6_1;
}

s32 sEnemyManager::getMsgIndexFromEnemyId(u32 em_id) {
    u32 v6_1;
    if (mpEnemyGroup == nullptr) {
        v6_1 = 0;
    } else {
        if (mpEnemyGroup->getDataNum() == 0) {
            v6_1 = 0;
        } else {
            unsigned int i0_10 = 0;
            unsigned int i1_10;
            const MtDTI* v2_0;
            for (;;) {
                cEnemyGroup* v1_3 = mpEnemyGroup->getData(i0_10);
                if (v1_3 != nullptr) {
                    if (v1_3->mEmList.mLength != 0) {
                        i1_10 = 0;
                        for (;;) {
                            MtObject* v2_9 = v1_3->mEmList.mpArray[i1_10];
                            const MtDTI& t0 = v2_9->getDTI();
                            MT_CTSTR v2_1 = cEnemyGroup::cEmList::DTI.mName;
                            v2_0 = &t0;
                            for (;;) {
                                if (v2_1 != v2_0->mName) {
                                    if (v2_0->mpParent != nullptr) {
                                        v2_0 = v2_0->mpParent;
                                    } else {
                                        break;
                                    }
                                } else {
                                    if ((v2_9 != nullptr) && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_9) + 8)) == em_id)) {
                                        v6_1 = v1_3->mMsgIndex;
                                        return static_cast<s32>(v6_1);
                                    }
                                    break;
                                }
                            }
                            if ((i1_10 + 1u) < v1_3->mEmList.mLength) {
                                i1_10 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
                if ((i0_10 + 1u) < mpEnemyGroup->getDataNum()) {
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
            v6_1 = 0;
        }
    }
    return static_cast<s32>(v6_1);
}

s32 sEnemyManager::getMsgIndexFromEnemyGroup(u32 em_group) {
    u32 v3_8;
    if (mpEnemyGroup == nullptr) {
        v3_8 = 0;
    } else {
        if (mpEnemyGroup->getDataNum() == 0) {
            v3_8 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cEnemyGroup* t0 = mpEnemyGroup->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mEnemyGroupId == em_group) {
                        v3_8 = t0->mMsgIndex;
                        return static_cast<s32>(v3_8);
                    }
                }
                if ((i0_3 + 1u) < mpEnemyGroup->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_8 = 0;
        }
    }
    return static_cast<s32>(v3_8);
}

sEnemyManager* sEnemyManager::mpInstance;

inline sEnemyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEnemyManager::MyDTI sEnemyManager::DTI("sEnemyManager", &::sUnitManager::DTI, 232ul, 0u, 0u);

MtObject* sEnemyManager::MyDTI::newInstance() const {
    return new (16u) sEnemyManager;
}

__attribute__((weak)) void sEnemyManager::cEnemyDistanceInfo::update() {
    DDON_STUB("sEnemyManager::cEnemyDistanceInfo::update")
    /* stub */
}

