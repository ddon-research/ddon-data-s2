// Reconstructed from the game's DWARF debug information.
#include <new>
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
    DDON_STUB("sEnemyManager::sEnemyManager")
    /* stub */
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

__attribute__((weak)) void sEnemyManager::createResource() {
    DDON_STUB("sEnemyManager::createResource")
    /* stub */
}

__attribute__((weak)) void sEnemyManager::releaseResource() {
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

__attribute__((weak)) bool sEnemyManager::isCategoryActive(nEnemy::ENEMY_CATEGORY category, u32 enemyID) const {
    DDON_STUB("sEnemyManager::isCategoryActive")
    return {};
}

u32 sEnemyManager::getLodDistDataKindNum() {
    return 4;
}

u32 sEnemyManager::getLodDistDataKind(uBaseModel* bm) {
    // Approximate from the ELF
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

__attribute__((weak)) MtVector2 sEnemyManager::getLosDistDataParam(u32 num) {
    DDON_STUB("sEnemyManager::getLosDistDataParam")
    __builtin_unreachable();
}

__attribute__((weak)) void sEnemyManager::setLODDist(uBaseModel* bm) {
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) u32 sEnemyManager::getHumanEnemyEditType(u32 presetId) const {
    DDON_STUB("sEnemyManager::getHumanEnemyEditType")
    return {};
}

__attribute__((weak)) bool sEnemyManager::isHumanEnemyMontageRandom(u32 presetId) const {
    DDON_STUB("sEnemyManager::isHumanEnemyMontageRandom")
    return {};
}

__attribute__((weak)) bool sEnemyManager::isHumanEnemyBeginBattleVoice(u32 presetId) const {
    DDON_STUB("sEnemyManager::isHumanEnemyBeginBattleVoice")
    return {};
}

__attribute__((weak)) bool sEnemyManager::isHumanEnemyOriginalCsArc(u32 presetId) const {
    DDON_STUB("sEnemyManager::isHumanEnemyOriginalCsArc")
    return {};
}

__attribute__((weak)) bool sEnemyManager::isRageEnemy() {
    DDON_STUB("sEnemyManager::isRageEnemy")
    return {};
}

f32 sEnemyManager::getEmAdjustParam(nEnemy::EM_ADJUST_PARAM param) const {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) s32 sEnemyManager::getMsgIndexFromEnemyGroup(u32 em_group) {
    DDON_STUB("sEnemyManager::getMsgIndexFromEnemyGroup")
    return {};
}

sEnemyManager* sEnemyManager::mpInstance;

inline sEnemyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEnemyManager::MyDTI sEnemyManager::DTI("sEnemyManager", &::sUnitManager::DTI, 232ul, 0u, 0u);

__attribute__((weak)) MtObject* sEnemyManager::MyDTI::newInstance() const {
    DDON_STUB("sEnemyManager::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void sEnemyManager::cEnemyDistanceInfo::update() {
    DDON_STUB("sEnemyManager::cEnemyDistanceInfo::update")
    /* stub */
}

