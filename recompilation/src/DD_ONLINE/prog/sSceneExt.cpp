// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sSceneExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtType.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTexDetailEdit.h"
#include "sArchiveManager.h"
#include "sEnemyManager.h"
#include "sFlag.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sSceneExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSceneExt::MyDTI sSceneExt::DTI("sSceneExt", &::sScene::DTI, 5232ul, 0u, 0u);

MtObject* sSceneExt::MyDTI::newInstance() const {
    return new (16u) sSceneExt(2048u);
}

void* sSceneExt::operator new(size_t sz, u32 align) {
    return sSceneExt::getAllocator()->memAlloc(sz, align, sSceneExt::DTI.getID());
}

sSceneExt::sSceneExt(u32 max_pool) : sScene(max_pool) {
    memset(mDetail, 0, sizeof(mDetail));
    setThreadSafe(true);
    setApproximateLightingEnable(true);
    setUberWindThreshold(-1);
    mDummyColor = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    setLightRestrictPS4(true);
}

sSceneExt::~sSceneExt() {
}

void sSceneExt::createProperty(MtPropertyList& s) {
    this->sScene::createProperty(s);
}

void sSceneExt::move() {
    sScene::move();
    f32 t0 = sEnemyManager::getInstance()->mEnemyDistanceInfo.getNearestDistance();
    f32 t1 = sMain::getInstance()->getDeltaTime();
    if (t0 >= mCorrectBloomNearestDistance || sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6)) {
        t1 = -t1;
    }
    addCorrectBloomPassageFrame(t1);
}

const MT_ENUM* sSceneExt::getLightGroupType() {
    static const MT_ENUM type[21] = {
        {"GROUP_SCR", 1},
        {"GROUP_WATER", 2},
        {"GROUP_EVENT", 4},
        {"GROUP_EFFECT", 8},
        {"GROUP_PL", 16},
        {"GROUP_EM", 32},
        {"GROUP_SCR_DEVIDE", 64},
        {"無効", 128},
        {"GROUP_ID", 256},
        {"無効", 0},
        {"GROUP_EVENT_SH1", 1024},
        {"GROUP_EVENT_SH2", 2048},
        {"無効", 0},
        {"GROUP_EFF_SH", 8192},
        {"GROUP_EFF_PL", 16384},
        {"無効", 0},
        {"無効", 0},
        {"無効", 0},
        {"無効", 0},
        {"無効", 0},
        {nullptr, 0},
    };
    return type;
}

const MT_CTSTR* sSceneExt::getLightGroupTips() {
    static const MT_CTSTR tips[32] = {
        "背景",
        "水",
        "イベント",
        "エフェクト(動的)",
        "プレイヤー",
        "敵",
        "背景分割用",
        "未使用",
        "ＩＤ",
        "未使用",
        "イベント(静的1)",
        "イベント(静的2)",
        "未使用",
        "効果(静的)",
        "効果(PL静的)",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
        "未使用",
    };
    return tips;
}

u32 sSceneExt::getTextureDetail(MT_CTSTR path) {
    return getTextureDetailMain(path);
}

u32 sSceneExt::getTextureDetailMain(MT_CTSTR path) {
    return mTextureDetail;
}

bool sSceneExt::isTextureMipEnable(MT_CTSTR path) {
    return true;
}

void sSceneExt::releaseTxd(sSceneExt::TEX_DETAIL_TYPE mode) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mDetail[static_cast<unsigned int>(mode)].mTable != nullptr) {
        MtMemoryAllocator::getAllocator(sSceneExt::DTI)->memFree(static_cast<void*>(mDetail[static_cast<unsigned int>(mode)].mTable));
        mDetail[static_cast<unsigned int>(mode)].mTable = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sSceneExt::loadTxd() {
    rTexDetailEdit* pRes = static_cast<rTexDetailEdit*>(sArchiveManager::getInstance()->createRes("base", "RES_ID_DDO_TEXTURE_DETAIL_TDE", 1u, false));
    if (pRes == nullptr) {
        return;
    }
    loadTxd(pRes, TEXDETAIL_FILE);
    pRes->release();
}

void sSceneExt::loadTxd(rTexDetailEdit* pRes, sSceneExt::TEX_DETAIL_TYPE mode) {
    lock();
    u32 idx = static_cast<u32>(mode);
    if (mDetail[idx].mTable != nullptr) {
        getAllocator()->memFree(mDetail[idx].mTable);
        mDetail[idx].mTable = nullptr;
    }
    if (pRes != nullptr) {
        mDetail[idx].num = pRes->getEditListNum();
        mDetail[idx].mTable = static_cast<TexDetail*>(getAllocator()->memAlloc(sizeof(TexDetail) * mDetail[idx].num, 16u));
        memset(mDetail[idx].mTable, 0, sizeof(TexDetail) * mDetail[idx].num);
        for (u32 i = 0; i < mDetail[idx].num; i++) {
            rTexDetailEdit::DetailParam* pParam = pRes->getEditWork(i);
            if (pParam != nullptr) {
                mDetail[idx].mTable[i].setDetail(pParam->getPath(), pParam->getForm(), static_cast<s8>(pParam->getType()), pParam->getIgnoreLimit() != 0);
            }
        }
    }
    unlock();
}

const MtDTI& sSceneExt::getDTI() const {
    return sSceneExt::DTI;
}

