// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sContextManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContext.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cNetGameServer.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cSystem.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nGroup.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sControlManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sContextManager::getDTI() const {
    return sContextManager::DTI;
}

void* sContextManager::operator new(size_t sz, u32 align) {
    return sContextManager::getAllocator()->memAlloc(sz, align, sContextManager::DTI.getID());
}

__attribute__((noinline)) sContextManager::~sContextManager() {
    DDON_STUB("sContextManager::~sContextManager")
    /* stub */
}

void sContextManager::createMenu(MtPropertyList& s) {
}

void sContextManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sContextManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sContextManager::move() {
    mDeleteTimer = mDeleteTimer - (sMain::mpInstance)->mDeltaTime;
    updateContextInstanceCore(mList[12]);
    updateContextInstanceCore(mList[9]);
    updateContextInstanceCore(mList[11]);
    updateContextInstanceCore(mList[7]);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isResetInstanceArea()) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mIsResetInstanceArea = false;
    }
    if (0.0f > mDeleteTimer) {
        mDeleteTimer = mDeleteInterval;
    }
}

void sContextManager::reset() {
}

void sContextManager::removeAllContext() {
    // Approximate from the ELF
    u32 i = 0;
    cContext* v1_5;
    for (;;) {
        if (i != 2) {
            if (mList[i].mpTop != nullptr) {
                v1_5 = mList[i].mpTop;
                for (;;) {
                    cContext* v2_3 = v1_5->mpNext;
                    if (v1_5 != nullptr) {
                        delete v1_5;
                    }
                    if (v2_3 != nullptr) {
                        v1_5 = v2_3;
                    } else {
                        break;
                    }
                }
            }
        }
        if ((i + 1u) != 13) {
            i = i + 1u;
        } else {
            break;
        }
    }
    removeAllContextPartyPlayer(false);
    removeAllContextPlayer();
}

cContextInstance* sContextManager::requestCreateContextInst(u32 id, u32 uniqueId, s32 encountArea) {
    // Approximate from the ELF
    unsigned int i0_8 = 5;
    cContext* v1_3;
    const MtDTI* v2_0;
    for (;;) {
        v1_3 = mList[i0_8].getTop();
        for (;;) {
            if (v1_3 == nullptr) {
                break;
            } else {
                if (uniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v1_3), static_cast<const cContextCharacter*>(nullptr))) {
                    const MtDTI& t1 = v1_3->getDTI();
                    MT_CTSTR v2_1 = cContextInstance::DTI.mName;
                    v2_0 = &t1;
                    for (;;) {
                        if (v2_1 == v2_0->mName) {
                            if (v1_3 != nullptr) {
                                cContextInstance* pInst = static_cast<cContextInstance*>(v1_3);
                                if ((pInst->mIsValid & 3) != 3) {
                                    if (mThreadSafe || (cSystem::mJobSafe)) {
                                        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                            abort();
                                        }
                                    }
                                    sSetManager::getInstance()->addRequestCreateContextInfo(id, uniqueId, encountArea);
                                    sSetManager::getInstance()->sendRequestCreateContext();
                                    if (mThreadSafe || (cSystem::mJobSafe)) {
                                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                            abort();
                                        }
                                    }
                                    return nullptr;
                                } else {
                                    return static_cast<cContextInstance*>(v1_3);
                                }
                            } else {
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                        abort();
                                    }
                                }
                                sSetManager::getInstance()->addRequestCreateContextInfo(id, uniqueId, encountArea);
                                sSetManager::getInstance()->sendRequestCreateContext();
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                        abort();
                                    }
                                }
                                return nullptr;
                            }
                        } else {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            v1_3 = v1_3->mpNext;
        }
        if ((i0_8 + 1u) <= 12u) {
            i0_8 = i0_8 + 1u;
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            sSetManager::getInstance()->addRequestCreateContextInfo(id, uniqueId, encountArea);
            sSetManager::getInstance()->sendRequestCreateContext();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return nullptr;
        }
    }
}

cContextInstance* sContextManager::getContextInstFromUniqueId(u32 UniqueId) {
    unsigned int i0_8 = 5;
    cContext* v1_3;
    const MtDTI* v2_0;
    cContext* v6_3;
    for (;;) {
        v1_3 = mList[i0_8].getTop();
        for (;;) {
            if (v1_3 == nullptr) {
                break;
            } else {
                if (UniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v1_3), static_cast<const cContextCharacter*>(nullptr))) {
                    const MtDTI& t1 = v1_3->getDTI();
                    MT_CTSTR v2_1 = cContextInstance::DTI.mName;
                    v2_0 = &t1;
                    for (;;) {
                        if (v2_1 == v2_0->mName) {
                            v6_3 = v1_3;
                            return static_cast<cContextInstance*>(v6_3);
                        } else {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            v1_3 = v1_3->mpNext;
        }
        if ((i0_8 + 1u) <= 12u) {
            i0_8 = i0_8 + 1u;
        } else {
            v6_3 = nullptr;
            break;
        }
    }
    return static_cast<cContextInstance*>(v6_3);
}

cContextInstance* sContextManager::createContextInstance(u32 id, u32 uniqueId, s32 stageNo, s32 encountArea) {
    // Approximate from the ELF
    unsigned int i0_3 = 5;
    cContext* v1_7;
    const MtDTI* v2_0;
    for (;;) {
        v1_7 = mList[i0_3].getTop();
        for (;;) {
            if (v1_7 == nullptr) {
                break;
            } else {
                if (uniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v1_7), static_cast<const cContextCharacter*>(nullptr))) {
                    const MtDTI& t1 = v1_7->getDTI();
                    MT_CTSTR v2_1 = cContextInstance::DTI.mName;
                    v2_0 = &t1;
                    for (;;) {
                        if (v2_1 == v2_0->mName) {
                            if (v1_7 != nullptr) {
                                return static_cast<cContextInstance*>(v1_7);
                            } else {
                                goto region_74e103;
                            }
                        } else {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            v1_7 = v1_7->mpNext;
        }
        if ((i0_3 + 1u) <= 12u) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
    region_74e103:;
    const MtDTI* t2 = MtDTI::from(((id * 0x10000u) & 0xFF0000u) | 0x50000000u);
    MtObject* v10_1;
    cContextInstance* pInst;
    if (t2 == nullptr) {
        v10_1 = nullptr;
    } else {
        MtObject* v8_10 = t2->newInstance();
        if (v8_10 == nullptr) {
            v10_1 = nullptr;
        } else {
            const MtDTI& t4 = v8_10->getDTI();
            MT_CTSTR v8_1 = cContext::DTI.mName;
            for (const MtDTI* v8_0 = &t4;;) {
                if (v8_1 == v8_0->mName) {
                    break;
                } else {
                    v8_0 = v8_0->mpParent;
                }
            }
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v8_10) + 8) = static_cast<unsigned char>(id);
            if (!registContext(static_cast<cContext*>(v8_10))) {
                pInst = nullptr;
                goto region_74e176;
            } else {
                v10_1 = v8_10;
            }
        }
    }
    pInst = static_cast<cContextInstance*>(v10_1);
    region_74e176:;
    cContextInterface::setUniqueId(pInst, static_cast<cContextCharacter*>(nullptr), uniqueId);
    cContextInterface::setStageNo(pInst, static_cast<cContextCharacter*>(nullptr), stageNo);
    cContextInterface::setMainEncountArea(pInst, encountArea);
    pInst->mIsValid = pInst->mIsValid | 1;
    return pInst;
}

void sContextManager::onSyncContextInstance(u32 uniqueId) {
    // Approximate from the ELF
    unsigned int i0_8 = 5;
    cContext* v1_3;
    const MtDTI* v2_0;
    for (;;) {
        v1_3 = mList[i0_8].getTop();
        for (;;) {
            if (v1_3 == nullptr) {
                break;
            } else {
                if (uniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v1_3), static_cast<const cContextCharacter*>(nullptr))) {
                    const MtDTI& t1 = v1_3->getDTI();
                    MT_CTSTR v2_1 = cContextInstance::DTI.mName;
                    v2_0 = &t1;
                    for (;;) {
                        if (v2_1 == v2_0->mName) {
                            if (v1_3 != nullptr) {
                                cContextInstance* pInst = static_cast<cContextInstance*>(v1_3);
                                pInst->mIsValid = pInst->mIsValid | 2;
                            }
                            return;
                        } else {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            v1_3 = v1_3->mpNext;
        }
        if ((i0_8 + 1u) <= 12u) {
            i0_8 = i0_8 + 1u;
        } else {
            break;
        }
    }
}

cContext* sContextManager::createContext(u32 id) {
    // Approximate from the ELF
    const MtDTI* t0 = MtDTI::from(((id * 0x10000u) & 0xFF0000u) + 0x50000000u);
    MtObject* v2_2;
    if (t0 == nullptr) {
        v2_2 = nullptr;
    } else {
        MtObject* v0_3 = t0->newInstance();
        if (v0_3 == nullptr) {
            v2_2 = nullptr;
        } else {
            const MtDTI& t2 = v0_3->getDTI();
            MT_CTSTR v0_1 = cContext::DTI.mName;
            for (const MtDTI* v0_0 = &t2;;) {
                if (v0_1 == v0_0->mName) {
                    break;
                } else {
                    v0_0 = v0_0->mpParent;
                }
            }
            cContext* pCx = static_cast<cContext*>(v0_3);
            pCx->mId = static_cast<unsigned char>(id);
            if (!registContext(pCx)) {
                return nullptr;
            } else {
                v2_2 = v0_3;
            }
        }
    }
    return static_cast<cContext*>(v2_2);
}

bool sContextManager::registContext(cContext* pContext) {
    if (pContext == nullptr) {
        return false;
    }
    u8 v1_0 = pContext->mId;
    if (v1_0 > 12) {
        return false;
    }
    u8 v3_0;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        v3_0 = v1_0;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            v3_0 = pContext->getId();
        } else {
            abort();
        }
    }
    if (mList[v3_0].mpTop != nullptr) {
        cContext* t0 = mList[v3_0].mpEnd;
        pContext->mpNext = t0->mpNext;
        t0->mpNext = pContext;
        pContext->mpPrev = t0;
        mList[v3_0].mpEnd = pContext;
    } else {
        mList[v3_0].mpEnd = pContext;
        mList[v3_0].mpTop = pContext;
    }
    long v4_0 = static_cast<long>(v3_0) * 32;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + v4_0) + 120) = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + v4_0) + 120)) + 1u;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return true;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return true;
    }
    abort();
}

bool sContextManager::removeContext(cContext* pContext) {
    if (pContext == nullptr) {
        return false;
    }
    if (pContext->mId > 12) {
        return false;
    }
    lock();
    mList[pContext->getId()].remove(pContext);
    unlock();
    return true;
}

cContextInstHm* sContextManager::searchContext(u32 unitUniqId) {
    cContext* v2_8;
    if (mList[2].getTop() == nullptr) {
        v2_8 = nullptr;
    } else {
        for (cContext* v0_3 = mList[2].getTop();;) {
            if (v0_3->mId != 2) {
                v2_8 = nullptr;
                return static_cast<cContextInstHm*>(v2_8);
            } else {
                if (unitUniqId != cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v0_3), static_cast<const cContextCharacter*>(nullptr))) {
                    if (v0_3->mpNext != nullptr) {
                        v0_3 = v0_3->mpNext;
                    } else {
                        break;
                    }
                } else {
                    v2_8 = v0_3;
                    return static_cast<cContextInstHm*>(v2_8);
                }
            }
        }
        v2_8 = nullptr;
    }
    return static_cast<cContextInstHm*>(v2_8);
}

cContextInstHm* sContextManager::searchContextFromCharId(u32 charId, u32 pawnId, MtArray* pArray) {
    cContextInstHm* pResult = nullptr;
    for (u32 i = 0; i < 100; i++) {
        if (mpContextPlayer[i].isValid()) {
            if (cContextInterface::checkId(&mpContextPlayer[i], charId, pawnId)) {
                pResult = &mpContextPlayer[i];
                if (pArray != nullptr) {
                    pArray->add(pResult);
                }
                break;
            }
        }
    }
    return pResult;
}

cContextInstHm* sContextManager::getContextMyPlayer() {
    return mpContextPlayer;
}

cContextInstHm* sContextManager::getMyPawnPartyContextSequential(u32& cur, u32 pawnType) {
    for (; cur < 8; cur++) {
        cContextInstHm* p_context = getContextPartyPlayerIndex(cur, true);
        if (p_context == nullptr) {
            continue;
        }
        if (!cContextInterface::isPawn(p_context)) {
            continue;
        }
        if (!cContextInterface::isPawnOwner(p_context)) {
            continue;
        }
        if (pawnType != 0 && cContextInterface::getPawnType(p_context) != pawnType) {
            continue;
        }
        cur++;
        return p_context;
    }
    return nullptr;
}

cContextInstHm* sContextManager::getMyPawnContext(u32 pawnId, u32 pawnType) {
    for (u32 cur = 0; cur < 8; cur++) {
        cContextInstHm* p_context = getContextPartyPlayerIndex(cur, true);
        if (!cContextInterface::isPawn(p_context)) {
            continue;
        }
        if (!cContextInterface::isPawnOwner(p_context)) {
            continue;
        }
        if (pawnType != 0) {
            if (cContextInterface::getPawnType(p_context) != pawnType) {
                continue;
            }
        }
        if (cContextInterface::getPawnId(p_context) != pawnId) {
            continue;
        }
        return p_context;
    }
    return nullptr;
}

__attribute__((weak)) void sContextManager::updateContextInstanceCore(sContextManager::List& ContextList) {
    DDON_STUB("sContextManager::updateContextInstanceCore")
    /* stub */
}

bool sContextManager::isMemberContext(const cContextInstHm* pContext) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    cContextInstHm* p0_0 = mpContextPlayer;
    for (unsigned int i0_1 = 0; i0_1 <= 99u; p0_0 += 1, i0_1 += 1u) {
        if ((p0_0->mIsValid & 1) != 0) {
            if (pContext == p0_0) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return true;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return false;
}

__attribute__((weak)) void sContextManager::entryContextPlayer(u32 characterId, u32 pawnId) {
    DDON_STUB("sContextManager::entryContextPlayer")
    /* stub */
}

void sContextManager::removeContextPlayer(u32 characterId, u32 pawnId) {
    if (characterId == 0) {
        return;
    }
    lock();
    cContextInstHm* pInst = getContextPlayer(characterId, pawnId);
    if (pInst != nullptr && pInst != mpContextPlayer) {
        uControl* pControl = sControlManager::getInstance()->getUnitFromUniqueId(cContextInterface::getUniqueId(pInst, nullptr));
        if (pControl != nullptr) {
            sControlManager::getInstance()->releaseUnit(pControl);
            pControl->releaseContextInst();
        }
        cContextInterface::getPlayerLoadMgr(pInst).returnTicket();
        pInst->reset();
    }
    unlock();
}

void sContextManager::removeAllContextPlayer() {
    lock();
    for (u32 i = 0; i < 100; i++) {
        if (mpContextPlayer[i].isValid() && i != 0) {
            removeContextPlayer(cContextInterface::getRawCharacterId(&mpContextPlayer[i]), cContextInterface::getPawnId(&mpContextPlayer[i]));
        }
    }
    unlock();
}

cContextInstHm* sContextManager::getContextPlayer(u32 characterId, u32 pawnId) {
    for (u32 i = 0; i < 100; i++) {
        if (mpContextPlayer[i].isValid()) {
            if (cContextInterface::checkId(&mpContextPlayer[i], characterId, pawnId)) {
                return &mpContextPlayer[i];
            }
        }
    }
    return nullptr;
}

cContextInstHm* sContextManager::getContextPlayerIndex(u32 index, bool validCheck) {
    if (index <= 99u) {
        if (validCheck) {
            if (!mpContextPlayer[index].isValid()) {
                return nullptr;
            }
        }
        return &mpContextPlayer[index];
    } else {
        return nullptr;
    }
}

bool sContextManager::isPlayerRPCID(u32 rpcId) {
    return (rpcId - 2000u) <= 999u;
}

cContextInstHm* sContextManager::getContextPlayerRPCID(u32 rpcId) {
    if (isPlayerRPCID(rpcId)) {
        for (u32 i = 0; i < 100; i++) {
            if (mpContextPlayer[i].isValid()) {
                if (cContextInterface::getRPCID(&mpContextPlayer[i]) == rpcId) {
                    return &mpContextPlayer[i];
                }
            }
        }
    }
    return nullptr;
}

cContextInstHm* sContextManager::getContextPlayerSender(u32 rpcId, u32 characterId, u32 searchId) {
    if (isPlayerRPCID(rpcId)) {
        return getContextPlayer(characterId, searchId);
    }
    return nullptr;
}

cContextInstHm* sContextManager::entryContextPartyPlayer(s32 memberIndex, u32 characterId, u32 pawnId) {
    if (characterId == 0) {
        return nullptr;
    }
    if (memberIndex < 0 || memberIndex >= 8) {
        return nullptr;
    }
    lock();
    cContextInstHm* pInst = getContextPlayer(characterId, pawnId);
    if (pInst == nullptr) {
        unlock();
        return nullptr;
    }
    if (mpContextPartyPlayerList[memberIndex] != nullptr && mpContextPartyPlayerList[memberIndex] == pInst) {
        unlock();
        return nullptr;
    }
    mpContextPartyPlayerList[memberIndex] = pInst;
    mpContextPartyPlayerList[memberIndex]->entryParty();
    if (sGame::getInstance()->isMySelfCharacterId(cContextInterface::getPlCharacterId(mpContextPartyPlayerList[memberIndex]))) {
        mpContextPartyPlayerList[memberIndex]->onPartySync();
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->addGauge(memberIndex);
    }
    cContextInterface::setMemberIndex(mpContextPartyPlayerList[memberIndex], memberIndex);
    unlock();
    return mpContextPartyPlayerList[memberIndex];
}

void sContextManager::removeContextPartyPlayer(s32 memberIndex, bool bRemoveUI) {
    if (memberIndex > -1) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (mpContextPartyPlayerList[memberIndex] != nullptr) {
            sGame* t0 = sGame::getInstance();
            if (!t0->isMySelfCharacterId(cContextInterface::getPlCharacterId(mpContextPartyPlayerList[memberIndex]))) {
                if (!!bRemoveUI) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->removeGauge(memberIndex);
                }
            }
            mpContextPartyPlayerList[memberIndex]->cContextInstHm::removeParty();
            mpContextPartyPlayerList[memberIndex] = nullptr;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

void sContextManager::removeAllContextPartyPlayer(bool bRemoveUI) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    removeContextPartyPlayer(0, bRemoveUI);
    removeContextPartyPlayer(1, bRemoveUI);
    removeContextPartyPlayer(2, bRemoveUI);
    removeContextPartyPlayer(3, bRemoveUI);
    removeContextPartyPlayer(4, bRemoveUI);
    removeContextPartyPlayer(5, bRemoveUI);
    removeContextPartyPlayer(6, bRemoveUI);
    removeContextPartyPlayer(7, bRemoveUI);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

cContextInstHm* sContextManager::getContextPartyPlayer(u32 characterId, u32 pawnId) {
    u32 i = 0;
    cContextInstHm* * p8 = &mpContextPartyPlayerList[0];
    do {
        if ((*p8) != nullptr) {
            if ((*p8)->cContextInstance::isValid()) {
                if (cContextInterface::checkId(*p8, characterId, pawnId)) {
                    return *p8;
                }
            }
        }
        i += 1u;
        p8 += static_cast<int>(1);
    } while (i <= 7u);
    return nullptr;
}

cContextInstHm* sContextManager::getContextPartyPlayerIndex(u32 index, bool validCheck) {
    if (index <= 7u) {
        if (mpContextPartyPlayerList[index] != nullptr) {
            if (validCheck) {
                if (mpContextPartyPlayerList[index]->cContextInstance::isValid()) {
                    return mpContextPartyPlayerList[index];
                } else {
                    return nullptr;
                }
            } else {
                return mpContextPartyPlayerList[index];
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cContextInstHm* sContextManager::getContextPartyPlayerFromMemberIndex(s32 memberIndex) {
    if (memberIndex != -1) {
        u32 i = 0;
        for (cContextInstHm* * p0_8 = &mpContextPartyPlayerList[0]; i <= 7u; i += 1u, p0_8 += 1) {
            cContextInstHm* t0 = *p0_8;
            if (t0 != nullptr) {
                if (t0->isValid()) {
                    if (memberIndex == cContextInterface::getMemberIndex(t0)) {
                        return *p0_8;
                    }
                }
            }
        }
    }
    sGame* t3 = sGame::getInstance();
    s32 t4 = t3->getSelfMemberIndex();
    if (!t3->mIsParty[t4]) {
        return mpContextPlayer;
    } else {
        return nullptr;
    }
}

const cContextInstHm* sContextManager::getContextPartyLeader() {
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* pInst = this->getContextPartyPlayerIndex(i, true);
        if (cContextInterface::isPartyLeader(pInst)) {
            return pInst;
        }
    }
    return nullptr;
}

bool sContextManager::isPartyMember(u32 characterId, u32 pawnId) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    for (u32 i = 0; i <= 7u; i = i + 1u) {
        bool v1_0 = cContextInterface::checkId(mpContextPartyPlayerList[i], characterId, pawnId);
        if (v1_0) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return false;
}

bool sContextManager::isPartyMember(const cContextInstHm* pContext) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    cContextInstHm* * p0_0 = &mpContextPartyPlayerList[0];
    unsigned int i0_1 = 0;
    cContextInstHm* * v1_0;
    for (;;) {
        if (pContext == (*p0_0)) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        } else {
            if ((i0_1 + 1u) <= 7u) {
                p0_0 += 1;
                i0_1 += 1u;
            } else {
                v1_0 = &p0_0[1];
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return false;
}

s32 sContextManager::getPartyPawnEntryNum(u8 pawnType, bool isOwner) {
    s32 count = 0;
    for (s32 i = 0; i < 8; i++) {
        const cContextInstHm* pContext = getContextPartyPlayerIndex(i, true);
        if (pContext == nullptr) {
            continue;
        }
        if (cContextInterface::isPawn(pContext) && (cContextInterface::getPawnType(pContext) == pawnType || pawnType == 0) && (!isOwner || cContextInterface::isPawnOwner(pContext))) {
            count++;
        }
    }
    return count;
}

__attribute__((weak)) cContextInstHm* sContextManager::getContextPartyPawn(u8 pawnType, u32 pawnId, bool isOwner) {
    DDON_STUB("sContextManager::getContextPartyPawn")
    return nullptr;
}

__attribute__((weak)) bool sContextManager::isExistPartyPawn(u8 pawnType, u32 pawnId, bool isOwner) {
    DDON_STUB("sContextManager::isExistPartyPawn")
    return {};
}

void sContextManager::setContextPawnReaction(u32 pawnId, u32 reactNo, u32 motNo) {
    sContextManager* t0 = sContextManager::getInstance();
    for (u32 i = 0; i < 8; i++) {
        cContextInstHm* p_hm = t0->mpContextPartyPlayerList[i];
        if (p_hm != nullptr) {
            p_hm = (p_hm->mIsValid & 1u) != 0 ? p_hm : nullptr;
        }
        if (cContextInterface::getHumanType(p_hm) == 1) {
            cContextInterface::getPawnType(p_hm);
            if (pawnId == 0 || cContextInterface::getPawnId(p_hm) == pawnId) {
                if (p_hm != nullptr) {
                    cContextInterface::setPawnAutoMotion(p_hm, reactNo, static_cast<u16>(motNo));
                }
                return;
            }
        }
    }
}

void sContextManager::initChargeInfoAllContext() {
    for (u32 i = 0; i < 100; i++) {
        cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(&mpContextPlayer[i]);
        if (pInfo != nullptr) {
            pInfo->initRefChargeEffect();
        }
    }
}

cContextInstance* sContextManager::searchContextInstance(nGroup::ID_CONTEXT Type, u32 UniqueId) {
    cContext* v1_0;
    if (static_cast<int>(Type) > 12) {
        v1_0 = nullptr;
    } else {
        for (cContext* v0_2 = mList[Type].getTop();;) {
            if (v0_2 == nullptr) {
                v1_0 = nullptr;
                break;
            } else {
                if (static_cast<unsigned int>(v0_2->mId) != static_cast<unsigned int>(Type)) {
                    v1_0 = nullptr;
                    break;
                } else {
                    if (UniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v0_2), static_cast<const cContextCharacter*>(nullptr))) {
                        v1_0 = v0_2;
                        break;
                    } else {
                        v0_2 = v0_2->mpNext;
                    }
                }
            }
        }
    }
    return static_cast<cContextInstance*>(v1_0);
}

cContextInstNpc* sContextManager::searchContextNpc(u32 UniqueId) {
    cContext* v0_2 = mList[10].getTop();
    cContext* v1_0;
    for (;;) {
        if (v0_2 == nullptr) {
            v1_0 = nullptr;
            break;
        } else {
            if (v0_2->mId != 10) {
                v1_0 = nullptr;
                break;
            } else {
                if (UniqueId == cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v0_2), static_cast<const cContextCharacter*>(nullptr))) {
                    v1_0 = v0_2;
                    break;
                } else {
                    v0_2 = v0_2->mpNext;
                }
            }
        }
    }
    return static_cast<cContextInstNpc*>(v1_0);
}

cContextInstOm* sContextManager::searchContextOm(u32 UniqueId) {
    // workaround
    return reinterpret_cast<cContextInstOm*>(searchContextInstance(nGroup::ID_CONTEXT_INSTANCE_OM, UniqueId));
}

__attribute__((weak)) void sContextManager::setContextCharacter(cCharacterData& src, cContextInstHm& dst, u32 characterId, bool resetFlag) {
    DDON_STUB("sContextManager::setContextCharacter")
    /* stub */
}

__attribute__((weak)) void sContextManager::setReturnPrepareStatus(cContextInstHm* pContext) {
    DDON_STUB("sContextManager::setReturnPrepareStatus")
    /* stub */
}

bool sContextManager::isDeadEnemy(u32 uniqueId) {
    cContext* pCtx;
    cContextInstance* pCtxInst;
    u32 uid;
    u32 exist_num = 0;
    u32 dead_num = 0;
    for (pCtx = mList[9].getTop(); pCtx != nullptr; pCtx = pCtx->mpNext) {
        if (pCtx->mId == 9) {
            pCtxInst = static_cast<cContextInstance*>(pCtx);
            uid = nLayout::delInnerIDToUniqueID(cContextInterface::getUniqueId(pCtxInst, nullptr));
            if (uid == uniqueId) {
                if (cContextInterface::isDead(pCtxInst, nullptr, 0)) {
                    dead_num++;
                }
                exist_num++;
            }
        }
    }
    if (exist_num == 0) {
        for (pCtx = mList[12].getTop(); pCtx != nullptr; pCtx = pCtx->mpNext) {
            if (pCtx->mId == 12) {
                pCtxInst = static_cast<cContextInstance*>(pCtx);
                uid = nLayout::delInnerIDToUniqueID(cContextInterface::getUniqueId(pCtxInst, nullptr));
                if (uid == uniqueId) {
                    if (cContextInterface::isDead(pCtxInst, nullptr, 0)) {
                        dead_num++;
                    }
                    exist_num++;
                }
            }
        }
    }
    return exist_num != 0 && exist_num == dead_num;
}

void sContextManager::getContextEnemytList(u32 stageNo, u32 groupNo, MtArray& list) {
    s32 stageId = static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(static_cast<s32>(stageNo));
    cContext* v0_3;
    if (stageId > 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        if (list.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(list.mpArray));
        }
        list.mpArray = nullptr;
        list.mLength = 0;
        list.mBufsiz = 0;
        v0_3 = mList[9].getTop();
    } else {
        return;
    }
    for (;;) {
        if (v0_3 == nullptr) {
            break;
        } else {
            if (v0_3->mId == 9) {
                u32 t0 = cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v0_3), static_cast<const cContextCharacter*>(nullptr));
                if (stageId == static_cast<int>(nLayout::getUniqueIDStageId(t0))) {
                    if (groupNo == nLayout::getUniqueIDLayoutGroup(t0)) {
                        u32 t1 = list.mLength;
                        u32 t2 = list.mBufsiz;
                        if (t1 < t2) {
                            list.mLength = t1 + 1u;
                            list.mpArray[t1] = static_cast<MtObject*>(v0_3);
                        } else {
                            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                            memcpy(t3, static_cast<const void*>(list.mpArray), static_cast<size_t>(list.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(list.mpArray));
                            list.mpArray = static_cast<MtObject* *>(t3);
                            list.mBufsiz = t2 + 32u;
                            u32 t4 = list.mLength;
                            list.mLength = t4 + 1u;
                            list.mpArray[t4] = static_cast<MtObject*>(v0_3);
                        }
                    }
                }
            }
        }
        v0_3 = v0_3->mpNext;
    }
    for (cContext* v3_3 = mList[12].getTop();;) {
        if (v3_3 == nullptr) {
            break;
        } else {
            if (v3_3->mId == 12) {
                u32 t5 = cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v3_3), static_cast<const cContextCharacter*>(nullptr));
                if (stageId == static_cast<int>(nLayout::getUniqueIDStageId(t5))) {
                    if (groupNo == nLayout::getUniqueIDLayoutGroup(t5)) {
                        u32 t6 = list.mLength;
                        u32 t7 = list.mBufsiz;
                        if (t6 < t7) {
                            list.mLength = t6 + 1u;
                            list.mpArray[t6] = static_cast<MtObject*>(v3_3);
                        } else {
                            void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                            memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                            memcpy(t8, static_cast<const void*>(list.mpArray), static_cast<size_t>(list.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(list.mpArray));
                            list.mpArray = static_cast<MtObject* *>(t8);
                            list.mBufsiz = t7 + 32u;
                            u32 t9 = list.mLength;
                            list.mLength = t9 + 1u;
                            list.mpArray[t9] = static_cast<MtObject*>(v3_3);
                        }
                    }
                }
            }
        }
        v3_3 = v3_3->mpNext;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) bool sContextManager::removeContextEnemytList(u32 stageNo, u32 groupNo, MtArray& list) {
    DDON_STUB("sContextManager::removeContextEnemytList")
    return {};
}

cContextInstance* sContextManager::getContextEnemyAlive(nLayout::stLayoutID layoutID, u32 setNo) {
    s32 stageId = static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(static_cast<s32>(layoutID.mLayoutID & 1023u));
    cContext* v0_3;
    if (stageId > 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        v0_3 = mList[9].getTop();
    } else {
        return nullptr;
    }
    cContext* v2_11;
    for (;;) {
        if (v0_3 == nullptr) {
            v2_11 = nullptr;
            break;
        } else {
            if (v0_3->mId == 9) {
                u32 t0 = cContextInterface::getUniqueId(static_cast<const cContextInstance*>(v0_3), static_cast<const cContextCharacter*>(nullptr));
                if (stageId == static_cast<int>(nLayout::getUniqueIDStageId(t0))) {
                    u32 t1 = nLayout::getUniqueIDLayoutGroup(t0);
                    if ((layoutID.mLayoutID >> 10) == t1) {
                        if (setNo == nLayout::getUniqueIDLayoutID(t0)) {
                            if (cContextInterface::getHp(static_cast<const cContextInstance*>(v0_3), static_cast<const cContextCharacter*>(nullptr), 0u) != 0) {
                                v2_11 = v0_3;
                                break;
                            }
                        }
                    }
                }
            }
        }
        v0_3 = v0_3->mpNext;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<cContextInstance*>(v2_11);
}

sContextManager* sContextManager::mpInstance;

MtObject* sContextManager::MyDTI::newInstance() const {
    return new (16u) sContextManager;
}

const MtDTI& sContextManager::List::getDTI() const {
    return sContextManager::List::DTI;
}

sContextManager::List::~List() {
}

void sContextManager::List::createProperty(MtPropertyList& s) {
}

MtUI* sContextManager::List::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sContextManager::List::MyDTI::newInstance() const {
    return new (16u) sContextManager::List;
}

inline sContextManager::List::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sContextManager::List::MyDTI sContextManager::List::DTI("sContextManager::List", &::MtObject::DTI, 32ul, 0u, 0u);

inline sContextManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sContextManager::MyDTI sContextManager::DTI("sContextManager", &::cSystem::DTI, 528ul, 0u, 0u);

