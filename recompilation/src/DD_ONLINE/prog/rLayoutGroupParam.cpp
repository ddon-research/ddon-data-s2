// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rLayoutGroupParam.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSerializer.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Stage.h"
#include "cAreaHit.h"
#include "cLayoutSetEnemy.h"
#include "cNetGameServer.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpOmGather.h"
#include "cpRootComponent.h"
#include "../../XFramework/nCollision.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "rLayout.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sAreaHit.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rLayoutGroupParamList::rLayoutGroupParamList() {
    setAttribute(16u);
    memset(static_cast<void*>(&mGroupList[0]), 0, 2052ul);
    memset(static_cast<void*>(&mpGroupParamBuff), 0, 152ul);
}

MtObject* cGroupParam::MyDTI::newInstance() const {
    return new (16u) cGroupParam;
}

void* cGroupParam::operator new(size_t sz, u32 align) {
    return cGroupParam::getAllocator()->memAlloc(sz, align, cGroupParam::DTI.getID());
}

MtObject* cGroupParam::cID::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cGroupParam::cID::DTI)->memAlloc(sizeof(cGroupParam::cID), 16u, cGroupParam::cID::DTI.getID())) cGroupParam::cID;
}

void* cGroupParam::cID::operator new(size_t sz, u32 align) {
    return cGroupParam::cID::getAllocator()->memAlloc(sz, align, cGroupParam::cID::DTI.getID());
}

MtObject* cGroupParam::cUnitData::MyDTI::newInstance() const {
    return new (16u) cGroupParam::cUnitData;
}

MtObject* cGroupParam::EmSetInfo::MyDTI::newInstance() const {
    return new (16u) cGroupParam::EmSetInfo;
}

MtObject* cGroupParam::OmSetInfo::MyDTI::newInstance() const {
    return new (16u) cGroupParam::OmSetInfo;
}

MtObject* cGroupParam::DropItemInfo::MyDTI::newInstance() const {
    return new (16u) cGroupParam::DropItemInfo;
}

cGroupParam::cGroupParam() : mGroup(0), mPriority(0), mIsDisableSplit(0), mIsParts(0), mHasMarkerPos(0), mDataLotFlag(mDataLotFlag & 0xffff0000u), mLoadStageNo(0), mLoadVersionNo(0), mMarkerPos(MtVector3::Zero), mPartsOffset(MtVector3::Zero), mLayer(0), mIsKillAreaInside(false), mKillAreaType(KILL_AREA_ALL), mInvalidFlag(INVALID_KILL_AREA), mAlivePriority(0), mAlivePriorityCnt(0), mAreaHitUseCount(0), mIsDieStageBoss(false), mRandomSeed(0), mIsRequestList(false), mIsSetupList(false), mIsResetList(false), mDriftType(0), mSubGroupRequestBit(0), mSubGroupSetupBit(0), mIsRequestDrop(false), mIsSetupDrop(false) {
    mResetTimer = 0.0f;
    mIsDestroy = false;
    mGuardData.mQuestNo = 0;
    mGuardData.mLayoutFlagNo = 0;
    mLotType = rLayout::TYPE_PLAN;
    mDataCommon = 0;
    mIsLoadLotRes = false;
    mLoadArea.r = 0.0f;
    mLoadArea.pos.x = MtVector3::Zero.x;
    mLoadArea.pos.y = MtVector3::Zero.y;
    mLoadArea.pos.z = MtVector3::Zero.z;
    mLayoutIDArray.setAutoDelete(true);
    mAreaHitShapeList.setAutoDelete(true);
    mSetInfoList.setAutoDelete(true);
    mDropItemList.setAutoDelete(true);
    mLifeAreaArray.setAutoDelete(true);
    mKillAreaList.setAutoDelete(true);
    mResetContextList.setAutoDelete(false);
    mGroupQuestId = nQuest::INVALID_QUEST_ID.toU32();
}

cGroupParam::~cGroupParam() {
    final();
}

void cGroupParam::final() {
    mLayoutDataList.MtArray::erase();
    mAreaHitShapeList.MtArray::erase();
    for (u32 i = 0; i < mAreaHitList.mLength; i++) {
        cAreaHit* pAreaHit = static_cast<cAreaHit*>(mAreaHitList.mpArray[static_cast<s32>(i)]);
        pAreaHit->final();
    }
    mAreaHitList.clear(true);
    mLifeAreaArray.MtArray::erase();
    mKillAreaList.MtArray::erase();
    for (u32 t1 = 0; t1 < mSetInfoList.mLength; t1++) {
        if (mSetInfoList.mpArray[t1] != nullptr) {
            delete mSetInfoList.mpArray[t1];
        }
    }
    mSetInfoList.clear(true);
    clearDropItem();
    mResetContextList.clear(true);
}

void cGroupParam::clearDropItem() {
    for (u32 i = 0; i < mDropItemList.length(); i++) {
        DropItemInfo* info = static_cast<DropItemInfo*>(mDropItemList[i]);
        if (info != nullptr) {
            cOmControl* pCtrl = info->mpOmControl;
            if (pCtrl != nullptr) {
                sOmManager::getInstance()->releaseOmCtrl(pCtrl);
                info->mpOmControl = nullptr;
            }
        }
    }
    mDropItemList.deleteAll(true);
}

void cGroupParam::clearWork() {
    if (mAreaHitList.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cAreaHit*>(mAreaHitList.getBuffer()[static_cast<int>(i0_3)])->final();
            if ((i0_3 + 1u) < mAreaHitList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaHitList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaHitList.mpArray));
    }
    mAreaHitList.mpArray = nullptr;
    mAreaHitList.mBufsiz = 0;
    mAreaHitList.mLength = 0;
    this->mDataPriority = (this->mDataPriority & 0xFF000000u) | 2u;
    mAlivePriorityCnt = 0;
    mAreaHitUseCount = 0;
    mIsDieStageBoss = false;
    if (mSetInfoList.mLength != 0) {
        u32 v2_0 = mSetInfoList.mLength;
        unsigned int i2_3 = 0;
        u32 v3_0;
        for (;;) {
            if (mSetInfoList.mpArray[i2_3] == nullptr) {
                v3_0 = v2_0;
            } else {
                delete mSetInfoList.mpArray[i2_3];
                v3_0 = mSetInfoList.mLength;
            }
            if ((i2_3 + 1u) < v3_0) {
                v2_0 = v3_0;
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetInfoList.mpArray));
    }
    mSetInfoList.mpArray = nullptr;
    mSetInfoList.mBufsiz = 0;
    mSetInfoList.mLength = 0;
    clearDropItem();
    if (mResetContextList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResetContextList.mpArray));
    }
    mResetContextList.mpArray = nullptr;
    mResetContextList.mBufsiz = 0;
    mResetContextList.mLength = 0;
    mIsLoadLotRes = false;
    mIsKillAreaInside = false;
    mIsRequestList = false;
    mIsSetupList = false;
    mIsResetList = false;
    mDriftType = 0;
    mSubGroupRequestBit = 0;
    mSubGroupSetupBit = 0;
    mIsRequestDrop = false;
    mIsSetupDrop = false;
    mIsDestroy = false;
    mResetTimer = 0.0f;
}

void cGroupParam::setAreaOffset(MtVector3& ofs) {
    MtVector3 center;
    for (u32 i = 0; i < mAreaHitShapeList.length(); i++) {
        AreaHitShape* pShape = mAreaHitShapeList[i];
        if (pShape) {
            center = pShape->getCenter() + ofs;
            pShape->setCenter(center);
        }
    }
    for (u32 i = 0; i < mLifeAreaArray.length(); i++) {
        cLifeArea* pLife = mLifeAreaArray[i];
        if (pLife) {
            for (u32 j = 0; j < pLife->getNodeNum(); j++) {
                AreaHitShape* pShape = pLife->getShape(j);
                if (pShape) {
                    center = pShape->getCenter() + ofs;
                    pShape->setCenter(center);
                }
            }
        }
    }
    for (u32 i = 0; i < mKillAreaList.length(); i++) {
        AreaHitShape* pShape = mKillAreaList[i];
        if (pShape) {
            center = pShape->getCenter() + ofs;
            pShape->setCenter(center);
        }
    }
}

void cGroupParam::createProperty(MtPropertyList& s) {
    createPropertyCmn(s);
    createPropertySet(s);
    createPropertyLife(s);
    createPropertyKill(s);
}

void cGroupParam::createPropertyCmn(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGroup", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getGroup), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setGroup), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPriority", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getPriority), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "分割を無効にする", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isDisableSplit), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setIsDisableSplit), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Num", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getDataNum), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setDummy), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "マーカー座標を設定する", reinterpret_cast<MT_MFUNC>(&::cGroupParam::hasMarkerPos), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setHasMarkerPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "マーカー座標", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getMarkerPos), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setMarkerPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mLayoutIDArray", static_cast<MtObject*>(&mLayoutIDArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLayoutDataList", static_cast<MtObject*>(&mLayoutDataList), 2u, 0u);
}

static auto ddon_emit_0x01a99b20 __attribute__((used)) = &cGroupParam::getGroup;

static auto ddon_emit_0x01a99b30 __attribute__((used)) = &cGroupParam::setGroup;

static auto ddon_emit_0x01a99b50 __attribute__((used)) = &cGroupParam::getPriority;

void cGroupParam::setPriority(u32 prio) {
    this->mDataCommon = (this->mDataCommon & 0xF80001FFu) | ((prio * 512u) & 0x7FFFE00u);
}

bool cGroupParam::isDisableSplit() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 47)) & 8) >> 3);
}

static auto ddon_emit_0x01a99b90 __attribute__((used)) = &cGroupParam::setIsDisableSplit;

static auto ddon_emit_0x01a99bb0 __attribute__((used)) = &cGroupParam::getDataNum;

void cGroupParam::setDummy(u32 d) {
}

bool cGroupParam::hasMarkerPos() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 47)) & 32) >> 5);
}

static auto ddon_emit_0x01a99be0 __attribute__((used)) = &cGroupParam::setHasMarkerPos;

static auto ddon_emit_0x01a99c00 __attribute__((used)) = &cGroupParam::getMarkerPos;

void cGroupParam::setMarkerPos(MtVector3& pos) {
    mMarkerPos = pos;
}

void cGroupParam::createPropertySet(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LOTフラグ", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadLotFlag), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadLotFlag), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "フラグNo.", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getLotFlagNo), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLotFlagNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "クエストレイアウトフラグ", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadLayoutFlag), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadLayoutFlag), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "クエストNo.", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getQuestNo), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setQuestNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "レイアウトフラグNo.", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getLayoutFlagNo), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLayoutFlagNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ステージ指定", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadStage), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadStage), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ステージNo.", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getLoadStageNo), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadStageNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "バージョン指定", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadVersion), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadVersion), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "バージョンNo.", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getLoadVersionNo), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadVersionNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "オミット", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadOmit), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadOmit), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "シンプルイベント中最強", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isSetSimpleEv), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setSetSimpleEv), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ランダムダンジョンのみ", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isLoadRandomOnly), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setLoadRandomOnly), 2177u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "最大数", reinterpret_cast<MT_MFUNC>(&::cGroupParam::getSetMax), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setSetMax), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "エリアヒット", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isSetAreaHit), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setSetAreaHit), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAreaHitShapeList", static_cast<MtObject*>(&mAreaHitShapeList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LOTフラグが消えた", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isDeleteLotFlag), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setDeleteLotFlag), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "レイアウトフラグが消えた", reinterpret_cast<MT_MFUNC>(&::cGroupParam::isDeleteLayoutFlag), reinterpret_cast<MT_MFUNC>(&::cGroupParam::setDeleteLayoutFlag), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGroupParam::isLoadLotFlag() const {
    return static_cast<bool>(mLoadCondition.mLoadCondition & 1u);
}

void cGroupParam::setLoadLotFlag(bool b) {
    mLoadCondition.mLoadCondition = static_cast<u32>(static_cast<unsigned long>(mLoadCondition.mLoadCondition & 0xFFFFFFFEu) | static_cast<unsigned long>(b));
}

static auto ddon_emit_0x01a99c80 __attribute__((used)) = &cGroupParam::getLotFlagNo;

void cGroupParam::setLotFlagNo(u32 no) {
    this->mLotFlagNo = no;
}

bool cGroupParam::isLoadLayoutFlag() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 48)) & 2) >> 1);
}

void cGroupParam::setLoadLayoutFlag(bool b) {
    mLoadCondition.mLoadCondition = (b * 2) | (mLoadCondition.mLoadCondition & 0xFFFFFFFDu);
}

static auto ddon_emit_0x01a99cd0 __attribute__((used)) = &cGroupParam::getQuestNo;

void cGroupParam::setQuestNo(u32 no) {
    mGuardData.mQuestNo = no;
}

static auto ddon_emit_0x01a99cf0 __attribute__((used)) = &cGroupParam::getLayoutFlagNo;

void cGroupParam::setLayoutFlagNo(u32 no) {
    mGuardData.mLayoutFlagNo = no;
}

bool cGroupParam::isLoadStage() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 48)) & 8) >> 3);
}

void cGroupParam::setLoadStage(bool b) {
    mLoadCondition.mLoadCondition = (b * 8) | (mLoadCondition.mLoadCondition & 0xFFFFFFF7u);
}

static auto ddon_emit_0x01a99d40 __attribute__((used)) = &cGroupParam::getLoadStageNo;

void cGroupParam::setLoadStageNo(u32 no) {
    mLoadStageNo = no;
}

bool cGroupParam::isLoadVersion() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 48)) & 16) >> 4);
}

void cGroupParam::setLoadVersion(bool b) {
    mLoadCondition.mLoadCondition = (b * 16) | (mLoadCondition.mLoadCondition & 0xFFFFFFEFu);
}

static auto ddon_emit_0x01a99d90 __attribute__((used)) = &cGroupParam::getLoadVersionNo;

void cGroupParam::setLoadVersionNo(u32 no) {
    mLoadVersionNo = no;
}

bool cGroupParam::isLoadOmit() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 48)) & 32) >> 5);
}

void cGroupParam::setLoadOmit(bool b) {
    mLoadCondition.mLoadCondition = (b * 32) | (mLoadCondition.mLoadCondition & 0xFFFFFFDFu);
}

void cGroupParam::setSetSimpleEv(bool b) {
    mSetCondition.mSetCondition = (b * 2) | (mSetCondition.mSetCondition & 0xFFFFFFFDu);
}

void cGroupParam::setLoadRandomOnly(bool b) {
    mLoadCondition.mLoadCondition = (b * 4) | (mLoadCondition.mLoadCondition & 0xFFFFFFFBu);
}

static auto ddon_emit_0x01a99e40 __attribute__((used)) = &cGroupParam::getSetMax;

static auto ddon_emit_0x01a99e50 __attribute__((used)) = &cGroupParam::setSetMax;

void cGroupParam::setSetAreaHit(bool b) {
    mSetCondition.mSetCondition = static_cast<u32>(static_cast<unsigned long>(mSetCondition.mSetCondition & 0xFFFFFFFEu) | static_cast<unsigned long>(b));
}

bool cGroupParam::isDeleteLotFlag() const {
    return static_cast<bool>(mDeleteCondition.mDeleteCondition & 1u);
}

void cGroupParam::setDeleteLotFlag(bool b) {
    mDeleteCondition.mDeleteCondition = static_cast<u32>(static_cast<unsigned long>(mDeleteCondition.mDeleteCondition & 0xFFFFFFFEu) | static_cast<unsigned long>(b));
}

bool cGroupParam::isDeleteLayoutFlag() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 180)) & 2) >> 1);
}

void cGroupParam::setDeleteLayoutFlag(bool b) {
    mDeleteCondition.mDeleteCondition = (b * 2) | (mDeleteCondition.mDeleteCondition & 0xFFFFFFFDu);
}

void cGroupParam::createPropertyLife(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLifeAreaArray", static_cast<MtObject*>(&mLifeAreaArray), 0u, 0u);
}

void cGroupParam::createPropertyKill(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "KILLエリアタイプ", reinterpret_cast<s32*>(&mKillAreaType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKillAreaList", static_cast<MtObject*>(&mKillAreaList), 0u, 0u);
}

bool cGroupParam::load(MtDataReader& r, nLayoutGroupParam::NativeAllocInfo& buffer) {
    mDataCommon = r.readU32();
    mLayoutIDArray.MtArray::erase();
    u32 IdNum = r.readU32();
    if (IdNum != 0) {
        if (buffer.IdUseNum + IdNum > buffer.IdMaxNum) {
            return false;
        }
        mLayoutIDArray.reserve(IdNum);
        cID* pIdTable = &buffer.pIdArray[buffer.IdUseNum];
        for (u32 i = 0; i < IdNum; i++) {
            pIdTable[i].load(r);
            mLayoutIDArray.MtArray::add(&pIdTable[i]);
        }
        buffer.IdUseNum += IdNum;
        mLayoutIDArray.setAutoDelete(false);
    }
    mLoadCondition.mLoadCondition = static_cast<u32>(r.readU32() != 0) | (mLoadCondition.mLoadCondition & 0xfffffffeu);
    mDataLotFlag = r.readU32();
    mLoadCondition.mLoadCondition = (static_cast<u32>(r.readU32() != 0) << 1) | (mLoadCondition.mLoadCondition & 0xfffffffdu);
    mGuardData.mQuestNo = r.readU32();
    mGuardData.mLayoutFlagNo = r.readU32();
    mLoadCondition.mLoadCondition = (static_cast<u32>(r.readU32() != 0) << 2) | (mLoadCondition.mLoadCondition & 0xfffffffbu);
    mLoadCondition.mLoadCondition = (static_cast<u32>(r.readU32() != 0) << 3) | (mLoadCondition.mLoadCondition & 0xfffffff7u);
    mLoadStageNo = r.readU32();
    mSetCondition.mSetCondition = static_cast<u32>(r.readU32() != 0) | (mSetCondition.mSetCondition & 0xfffffffeu);
    mAreaHitShapeList.MtArray::erase();
    u32 AreaHitShapeNum = r.readU32();
    if (AreaHitShapeNum != 0) {
        if (buffer.AreaHitShapeUseNum + AreaHitShapeNum > buffer.AreaHitShapeMaxNum) {
            return false;
        }
        mAreaHitShapeList.reserve(AreaHitShapeNum);
        AreaHitShape* pAreaHitTable = &buffer.pAreaHitShapeArray[buffer.AreaHitShapeUseNum];
        for (u32 i = 0; i < AreaHitShapeNum; i++) {
            pAreaHitTable[i].load(r, &buffer.ShapeAllocInfo);
            mAreaHitShapeList.MtArray::add(&pAreaHitTable[i]);
        }
        buffer.AreaHitShapeUseNum += AreaHitShapeNum;
        mAreaHitShapeList.setAutoDelete(false);
    }
    mSetCondition.mSetCondition = (static_cast<u32>(r.readU32() != 0) << 1) | (mSetCondition.mSetCondition & 0xfffffffdu);
    mSetCondition.mSetCondition = ((static_cast<u32>(r.readS32()) << 2) & 0x3fcu) | (mSetCondition.mSetCondition & 0xfffffc03u);
    mDeleteCondition.mDeleteCondition = static_cast<u32>(r.readU32() != 0) | (mDeleteCondition.mDeleteCondition & 0xfffffffeu);
    mDeleteCondition.mDeleteCondition = (static_cast<u32>(r.readU32() != 0) << 1) | (mDeleteCondition.mDeleteCondition & 0xfffffffdu);
    mLifeAreaArray.MtArray::erase();
    u32 LifeAreaNum = r.readU32();
    if (LifeAreaNum != 0) {
        mLifeAreaArray.reserve(LifeAreaNum);
        if (buffer.LifeAreaUseNum + LifeAreaNum > buffer.LifeAreaMaxNum) {
            return false;
        }
        mLifeAreaArray.reserve(LifeAreaNum);
        cLifeArea* pLifeTable = &buffer.pLifeAreaArray[buffer.LifeAreaUseNum];
        for (u32 i = 0; i < LifeAreaNum; i++) {
            pLifeTable[i].load(r, buffer);
            mLifeAreaArray.MtArray::add(&pLifeTable[i]);
        }
        buffer.LifeAreaUseNum += LifeAreaNum;
        mLifeAreaArray.setAutoDelete(false);
    }
    mKillAreaType = static_cast<KILL_AREA_TYPE>(r.readS32());
    u32 KillAreaNum = r.readU32();
    if (KillAreaNum == 0) {
        return true;
    }
    if (buffer.AreaHitShapeUseNum + KillAreaNum > buffer.AreaHitShapeMaxNum) {
        return false;
    }
    mKillAreaList.reserve(KillAreaNum);
    AreaHitShape* pKillTable = &buffer.pAreaHitShapeArray[buffer.AreaHitShapeUseNum];
    for (u32 i = 0; i < KillAreaNum; i++) {
        pKillTable[i].load(r, &buffer.ShapeAllocInfo);
        mKillAreaList.MtArray::add(&pKillTable[i]);
    }
    buffer.AreaHitShapeUseNum += KillAreaNum;
    mKillAreaList.setAutoDelete(false);
    return true;
}

__attribute__((weak)) u32 cGroupParam::update(bool isCheckKillArea) {
    DDON_STUB("cGroupParam::update")
    return {};
}

bool cGroupParam::isQuestLayoutFlag() const {
    return sQuestManagerExt::getInstance()->isQuestLayoutFlag(mGuardData.mLayoutFlagNo, nQuest::QUEST_ID(getQuestNoPrivate()));
}

bool cGroupParam::isKillAreaInside(const MtVector3& pos) const {
    if (mKillAreaType == KILL_AREA_ALL) {
        return true;
    }
    if (mKillAreaList.mLength == 0) {
        return false;
    }
    u32 i = 0;
    do {
        if (static_cast<AreaHitShape*>(mKillAreaList.mpArray[i])->hitCheck(pos)) {
            return true;
        }
        i += 1u;
    } while (i < mKillAreaList.mLength);
    return false;
}

bool cGroupParam::isValidGroup() const {
    if ((mDeleteCondition.mDeleteCondition & 1u) != 0 && (mInvalidFlag & 1u) != 0) {
        return false;
    }
    if ((mDeleteCondition.mDeleteCondition & 2u) != 0 && (mInvalidFlag & 16u) != 0) {
        return false;
    }
    return (mInvalidFlag & 226u) == 0 && (mInvalidFlag & 256u) == 0;
}

bool cGroupParam::isWaitRepop(u32 posId) const {
    u32 v0_0;
    MtObject* * v0_1;
    if (static_cast<int>(mSetInfoList.mLength - 1u) <= -1) {
        return false;
    } else {
        v0_1 = mSetInfoList.mpArray;
        v0_0 = mSetInfoList.mLength - 1u;
    }
    for (;;) {
        EmSetInfo* info = static_cast<EmSetInfo*>(v0_1[v0_0]);
        if (info != nullptr) {
            if (info->mID == posId) {
                return info->mRepopTimer > 0.0f;
            }
        }
        if (static_cast<int>(v0_0 - 1u) > -1) {
            v0_0 += 0xFFFFFFFFu;
        } else {
            break;
        }
    }
    return false;
}

const nLayout::stLayoutID* cGroupParam::searchLayoutID(u32 splitX, u32 splitZ) const {
    if (mLayoutIDArray.mLength != 0) {
        u32 i = 0;
        do {
            cID* pID = static_cast<cID*>(mLayoutIDArray.mpArray[i]);
            if (static_cast<unsigned short>(pID->mSplitID.mSplitID) == splitX) {
                if ((pID->mSplitID.mSplitID >> 16) == splitZ) {
                    return &pID->mLayoutID;
                }
            }
            i += 1u;
        } while (i < mLayoutIDArray.mLength);
    }
    return nullptr;
}

static auto ddon_emit_0x01a99ef0 __attribute__((used)) = &cGroupParam::cID::getSplitX;

static auto ddon_emit_0x01a99f00 __attribute__((used)) = &cGroupParam::cID::getSplitZ;

void cGroupParam::initAreaHit() {
    if (mAreaHitUseCount == 0) {
        mAreaHitList.reserve(mAreaHitShapeList.capacity());
        for (u32 i = 0; i < mAreaHitShapeList.length(); i++) {
            cAreaHit* pAreaHit = sAreaHit::getInstance()->create(this);
            if (pAreaHit) {
                AreaHitShape* pShape = mAreaHitShapeList[i];
                pAreaHit->copyShape(pShape);
                pAreaHit->mAttr = 0;
                pAreaHit->setAttribute(1);
                if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
                    pAreaHit->applyWorldOffset(sWorldOffset::getInstance()->getWorldAbsoluteOffset(), MtVector3::Zero);
                }
            }
            mAreaHitList.add(pAreaHit);
        }
    }
    mAreaHitUseCount++;
}

u32 cGroupParam::getDetectedAreaHit() {
    u32 ret = 0;
    for (u32 i = 0; i < mAreaHitList.length(); i++) {
        cAreaHit* pAreaHit = mAreaHitList[i];
        if (!pAreaHit) {
            return 0;
        }
        if (pAreaHit->isDetected(1)) {
            ret |= 1u << i;
        }
    }
    return ret;
}

bool cGroupParam::isLifeAreaInside(const MtVector3& pos) const {
    if (mLifeAreaArray.length() == 0) {
        return true;
    }
    for (u32 i = 0; i < mLifeAreaArray.length(); ++i) {
        cLifeArea* p = mLifeAreaArray[i];
        if (p) {
            for (u32 j = 0; j < p->mShapeList.length(); ++j) {
                const AreaHitShape* pAHS = p->getNode(j);
                if (pAHS->hitCheck(pos)) {
                    return true;
                }
            }
        }
    }
    return false;
}

f32 cGroupParam::distNearLifeAreaCenter(const MtVector3& pos) const {
    if (mLifeAreaArray.length() == 0) {
        return 0.0f;
    }
    f32 nearDist = FLT_MAX;
    for (u32 i = 0; i < mLifeAreaArray.length(); i++) {
        cLifeArea* p = mLifeAreaArray[i];
        if (p == nullptr) {
            continue;
        }
        for (u32 j = 0; j < p->mShapeList.length(); j++) {
            const AreaHitShape* pAHS = p->getNode(j);
            if (pAHS != nullptr && pAHS->hitCheck(pos)) {
                MtVector3 center = pAHS->getCenter();
                center -= pos;
                center.y = 0.0f;
                f32 dist = center.lengthSq();
                if (dist < nearDist) {
                    nearDist = dist;
                }
            }
        }
    }
    return nearDist;
}

bool cGroupParam::isLoadAreaInside(const MtVector3& pos) {
    if (mKillAreaType == KILL_AREA_ALL) {
        return true;
    }
    if (mLoadArea.r <= 0.0f) {
        MtVector3 center = getKillAreaCenter();
        mLoadArea.pos = center;
        mLoadArea.r = 0.0f;
        u32 num = mKillAreaList.length();
        for (u32 i = 0; i < num; i++) {
            const AreaHitShape* pAHS = mKillAreaList[i];
            ZShape* pShape = pAHS->getZone();
            if (pShape && pShape->isGetBoundingSphere()) {
                MtSphere sphere = pShape->getBoundingSphere();
                f32 len = sphere.r * sphere.r + (center - MtVector3(sphere.pos)).lengthSq();
                if (len > mLoadArea.r) {
                    mLoadArea.r = len;
                }
            }
        }
    }
    if (mLoadArea.r > 0.0f) {
        f32 lenSq = (pos - MtVector3(mLoadArea.pos)).lengthSq();
        if (lenSq < mLoadArea.r) {
            return true;
        }
    }
    return false;
}

MtObject* cGroupParam::cLifeArea::MyDTI::newInstance() const {
    return new (16u) cGroupParam::cLifeArea;
}

void* cGroupParam::cLifeArea::operator new(size_t sz, u32 align) {
    return cGroupParam::cLifeArea::getAllocator()->memAlloc(sz, align, cGroupParam::cLifeArea::DTI.getID());
}

void cGroupParam::cLifeArea::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mShapeList", static_cast<MtObject*>(&mShapeList), 0u, 0u);
}

bool cGroupParam::cLifeArea::load(MtDataReader& r, nLayoutGroupParam::NativeAllocInfo& buffer) {
    mShapeList.MtArray::erase();
    u32 ShapeNum = r.readU32();
    if (ShapeNum == 0) {
        return true;
    }
    if (buffer.AreaHitShapeUseNum + ShapeNum > buffer.AreaHitShapeMaxNum) {
        return false;
    }
    mShapeList.reserve(ShapeNum);
    AreaHitShape* pShapeTable = &buffer.pAreaHitShapeArray[buffer.AreaHitShapeUseNum];
    for (u32 i = 0; i < ShapeNum; i++) {
        pShapeTable[i].load(r, &buffer.ShapeAllocInfo);
        mShapeList.MtArray::add(&pShapeTable[i]);
    }
    buffer.AreaHitShapeUseNum += ShapeNum;
    mShapeList.setAutoDelete(false);
    return true;
}

bool cGroupParam::cLifeArea::save(MtDataWriter& w) {
    w.writeU32(mShapeList.mLength);
    unsigned int i3 = 0;
    if (mShapeList.mLength != 0) {
        do {
            static_cast<AreaHitShape*>(mShapeList.getBuffer()[static_cast<int>(i3)])->save(w);
            i3 += 1u;
        } while (i3 < mShapeList.mLength);
    }
    return true;
}

bool cGroupParam::cUnitData::load(MtDataReader& r) {
    nDDOIO::readData(r, name);
    nDDOIO::readData(r, isBelong);
    return true;
}

bool cGroupParam::cUnitData::save(MtDataWriter& w) {
    w.writeString(name.ptr());
    bool t0 = isBelong;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    return true;
}

bool cGroupParam::cID::load(MtDataReader& r) {
    mLayoutID.mArea = r.readU32();
    mLayoutID.mGroup = r.readU32();
    mSplitID.mSplitX = r.readU32();
    mSplitID.mSplitZ = r.readU32();
    return true;
}

void cGroupParam::cID::setArea(u32 area) {
    mLayoutID.mLayoutID = (area & 1023u) | (mLayoutID.mLayoutID & 0xFFFFFC00u);
}

void cGroupParam::cID::setGroup(u32 group) {
    mLayoutID.mLayoutID = (group * 1024u) | (mLayoutID.mLayoutID & 1023u);
}

static auto ddon_emit_0x01a99f60 __attribute__((used)) = &cGroupParam::cID::setSplitX;

static auto ddon_emit_0x01a99f70 __attribute__((used)) = &cGroupParam::cID::setSplitZ;

bool cGroupParam::cID::save(MtDataWriter& w) {
    w.writeU32(mLayoutID.mLayoutID & 1023u);
    w.writeU32(mLayoutID.mLayoutID >> 10);
    w.writeS32(static_cast<s32>(mSplitID.mSplitX));
    w.writeS32(static_cast<s32>(mSplitID.mSplitZ));
    return true;
}

u32 cGroupParam::cID::getArea() const {
    return mLayoutID.mLayoutID & 1023u;
}

u32 cGroupParam::cID::getGroup() const {
    return mLayoutID.mLayoutID >> 10;
}

cGroupParam::EmSetInfo* cGroupParam::getEmSetInfo(u32 posId) {
    MtObject* v3_0;
    if (static_cast<int>(mSetInfoList.mLength - 1u) <= -1) {
        v3_0 = nullptr;
    } else {
        MtObject* * v0_1 = mSetInfoList.mpArray;
        for (u32 v0_0 = mSetInfoList.mLength - 1u;;) {
            EmSetInfo* info = static_cast<EmSetInfo*>(v0_1[v0_0]);
            if (info != nullptr) {
                if (info->mID == posId) {
                    v3_0 = info;
                    return static_cast<EmSetInfo*>(v3_0);
                }
            }
            if (static_cast<int>(v0_0 - 1u) > -1) {
                v0_0 += 0xFFFFFFFFu;
            } else {
                break;
            }
        }
        v3_0 = nullptr;
    }
    return static_cast<EmSetInfo*>(v3_0);
}

cGroupParam::EmSetInfo* cGroupParam::addEmSetInfo(u32 posID, CDataStageLayoutEnemyPresetEnemyInfoClient data) {
    u32 unitID = data.m_unEnemyID;
    for (u32 i = 0; i < mSetInfoList.length(); i++) {
        EmSetInfo* info = static_cast<EmSetInfo*>(mSetInfoList[i]);
        if (info && info->mID == posID && info->mPresetInfo.m_ucRepopCount == data.m_ucRepopCount) {
            return info;
        }
    }
    deleteEmSetInfo(posID);
    EmSetInfo* info = new (16u) EmSetInfo;
    if (!info) {
        return nullptr;
    }
    info->mID = posID;
    info->mPresetInfo = data;
    info->mTblIndex = cLayoutSetEnemy::getEnemySetTblIndex(unitID);
    if (data.m_ucSetType == 2) {
        info->mIsWaitGather = true;
    }
    mSetInfoList.add(info);
    return info;
}

void cGroupParam::setEnemySetList(const u32 subGroupId, const u32 layerNo, u32 seed, u32 questId, const LayoutEnemyDataVec& list) {
    if (!mIsSetupList) {
        clearSetInfo();
    }
    mRandomSeed = seed;
    MtRandom random(seed);
    u32 mon_rand = random.randomU32();
    u32 hm_seed = random.randomU32();
    mGroupQuestId = questId;
    for (u32 i = 0; i < list.length(); i++) {
        EmSetInfo* pinfo = addEmSetInfo(list[i]->m_ucPositionIndex, list[i]->m_EnemyInfo);
        if (!pinfo) {
            return;
        }
        random.init(hm_seed + list[i]->m_ucPositionIndex * 1000 + (list[i]->m_EnemyInfo.m_ucRepopCount & 0x1f));
        pinfo->mHmRandom = random.randomU32();
        pinfo->mMontageRandom = mon_rand;
        pinfo->mSubGroupId = subGroupId;
        pinfo->mLayerNo = layerNo;
    }
    mIsSetupList = true;
    if (subGroupId - 1 < 31) {
        setSetupSubList(subGroupId, true);
    }
}

void cGroupParam::repopEnemySet(const CLayoutEnemyData data, u32 wait_sec) {
    MtRandom random(mRandomSeed);
    u32 mon_rand = random.randomU32();
    u32 hm_seed = random.randomU32();
    EmSetInfo* pinfo = addEmSetInfo(data.m_ucPositionIndex, data.m_EnemyInfo);
    if (pinfo != nullptr) {
        random.init(data.m_ucPositionIndex * 1000 + hm_seed + (data.m_EnemyInfo.m_ucRepopCount & 31));
        pinfo->mHmRandom = random.randomU32();
        pinfo->mMontageRandom = mon_rand;
        if (data.m_EnemyInfo.m_ucRepopNum != 0) {
            f32 timer = wait_sec * sMain::getInstance()->mFps;
            if (timer <= 0.0f) {
                timer = 1.0f;
            }
            pinfo->mRepopTimer = timer;
        }
    }
    mIsSetupList = true;
}

void cGroupParam::resetEnemySetList(f32 frame) {
    if (mIsResetList) {
        return;
    } else {
        if (mIsSetupList) {
            mResetTimer = frame;
        }
        mIsResetList = true;
        if (mSetInfoList.mLength != 0) {
            u32 v0_0 = mSetInfoList.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mSetInfoList.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mSetInfoList.mpArray[i0_3];
                    v1_0 = mSetInfoList.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mSetInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetInfoList.mpArray));
    }
    mSetInfoList.mpArray = nullptr;
    mSetInfoList.mBufsiz = 0;
    mSetInfoList.mLength = 0;
    mIsRequestList = false;
    mIsSetupList = false;
    mIsDestroy = false;
    sContextManager::getInstance()->getContextEnemytList(static_cast<u32>(sGame::getInstance()->getStageNo()), this->mDataCommon & 511u, mResetContextList);
    clearDropItem();
}

void cGroupParam::destroyEnemySetList() {
    mIsDestroy = true;
}

void cGroupParam::setGatherEnemyList(const u32 posId, CDataStageLayoutID GatheringLayoutId, const u32 GatheringPosId) {
    if (static_cast<int>(mSetInfoList.mLength - 1u) > -1) {
        MtObject* * v0_2 = mSetInfoList.mpArray;
        for (u32 v0_0 = mSetInfoList.mLength - 1u;;) {
            EmSetInfo* info = static_cast<EmSetInfo*>(v0_2[v0_0]);
            if (info != nullptr) {
                if (info->mID == posId) {
                    if (info->mIsWaitGather) {
                        u32 t0 = nLayout::createUniqueID(nLayout::U_OM, GatheringLayoutId.m_unGroupID, GatheringPosId, sGame::getInstance()->getStageNo());
                        u32 t1 = nLayout::createUniqueID(nLayout::U_ENEMY, this->mDataCommon & 511u, posId, sGame::getInstance()->getStageNo());
                        cOmControl* t2 = sOmManager::getInstance()->getOmCtrl(t0);
                        if (t2 != nullptr) {
                            uBaseModel* t3 = t2->getUnit();
                            if (t3 != nullptr) {
                                if (t3->isKindOf(uOmModel::DTI)) {
                                    uOmModel* pOm = static_cast<uOmModel*>(t3);
                                    if (pOm->mOmComp.isOnFlag(4u)) {
                                        if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                            cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmTreasureBox::DTI, true, true);
                                            if (t4 != nullptr) {
                                                static_cast<cpOmGather*>(t4)->setGatherStatus(3u);
                                                cpOmTreasureBox* pCp = static_cast<cpOmTreasureBox*>(t4);
                                                pCp->mGatherItem.mAppearEnemy = true;
                                            }
                                        }
                                    }
                                    t2->mLot.mGatherEnemyUID = t1;
                                }
                            }
                            info->mIsWaitGather = false;
                            info->mOmUID = t0;
                        }
                    }
                    return;
                }
            }
            if (static_cast<int>(v0_0 - 1u) > -1) {
                v0_0 += 0xFFFFFFFFu;
            } else {
                break;
            }
        }
    }
}

cGroupParam::OmSetInfo* cGroupParam::getOmSetInfo(u32 id) {
    if (mSetInfoList.mLength != 0) {
        u32 i = 0;
        do {
            OmSetInfo* info = static_cast<OmSetInfo*>(mSetInfoList.mpArray[i]);
            if (info != nullptr) {
                if (info->mID == id) {
                    return info;
                }
            }
            i += 1u;
        } while (i < mSetInfoList.mLength);
    }
    return nullptr;
}

cGroupParam::OmSetInfo* cGroupParam::addOmSetInfo(u32 id, u32 stat) {
    for (u32 i = 0; i < mSetInfoList.length(); i++) {
        OmSetInfo* info = static_cast<OmSetInfo*>(mSetInfoList[i]);
        if (info != nullptr && info->mID == id) {
            return info;
        }
    }
    OmSetInfo* info = new (16) OmSetInfo;
    if (info != nullptr) {
        info->mID = id;
        info->mStatus = stat;
        mSetInfoList.add(info);
    }
    return info;
}

void cGroupParam::setOmSetList(const LayoutItemDataVec& list) {
    if (mSetInfoList.mLength != 0) {
        u32 v0_0 = mSetInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSetInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSetInfoList.mpArray[i0_3];
                v1_0 = mSetInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetInfoList.mpArray));
    }
    mSetInfoList.mpArray = nullptr;
    mSetInfoList.mBufsiz = 0;
    mSetInfoList.mLength = 0;
    if (list.mLength != 0) {
        for (unsigned int i3_3 = 0;;) {
            if (!static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_bIsEmpty) {
                if (!static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_bIsAppearEnemy) {
                    if (static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_bIsGathered) {
                        if (addOmSetInfo(static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_ucPosID, 2u) == nullptr) {
                            return;
                        }
                    } else {
                        if (addOmSetInfo(static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_ucPosID, 1u) == nullptr) {
                            return;
                        }
                    }
                } else {
                    if (addOmSetInfo(static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_ucPosID, 3u) == nullptr) {
                        return;
                    }
                }
            } else {
                if (addOmSetInfo(static_cast<CDataLayoutItemData*>(list.mpArray[i3_3])->m_ucPosID, 255u) == nullptr) {
                    return;
                }
            }
            if ((i3_3 + 1u) < list.mLength) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    mIsSetupList = true;
}

cGroupParam::DropItemInfo* cGroupParam::getDropItemSetInfo(u32 id) {
    if (mDropItemList.mLength != 0) {
        u32 i = 0;
        do {
            DropItemInfo* info = static_cast<DropItemInfo*>(mDropItemList.mpArray[i]);
            if (info != nullptr) {
                if (info->mID == id) {
                    return info;
                }
            }
            i += 1u;
        } while (i < mDropItemList.mLength);
    }
    return nullptr;
}

cGroupParam::DropItemInfo* cGroupParam::addDropItemSetInfo(u32 id, u8 mdlType, MtVector3& pos, u32 setType) {
    DropItemInfo* ck_info = getDropItemSetInfo(id);
    if (ck_info != nullptr) {
        return ck_info;
    }
    u32 uniqueId = nLayout::createUniqueID(nLayout::U_ENEMY, mGroup, id, sGame::getInstance()->getStageNo());
    DropItemInfo* info = new (16u) DropItemInfo;
    if (info != nullptr) {
        info->mSetType = setType;
        info->mID = id;
        info->mStatus = 1;
        info->mDropId = uniqueId;
        info->mMdlType = mdlType;
        info->mDropPos = pos;
        mDropItemList.add(info);
    }
    return info;
}

void cGroupParam::setDropItemSetList(const DropItemSetInfoVec& list) {
    clearDropItem();
    for (u32 i = 0; i < list.size(); i++) {
        const CDataDropItemSetInfo* t0 = list[i];
        if (t0 != nullptr) {
            MtVector3 pos(static_cast<f32>(t0->m_dX), t0->m_fY, static_cast<f32>(t0->m_dZ));
            addDropItemSetInfo(t0->m_ucID, t0->m_ucMdlType, pos, 1);
        }
    }
    mIsSetupDrop = true;
}

cGroupParam::DropItemInfo::~DropItemInfo() {
    sOmManager::getInstance()->releaseOmCtrl(mpOmControl);
}

MtObject* rLayoutGroupParam::MyDTI::newInstance() const {
    return new (16u) rLayoutGroupParam;
}

rLayoutGroupParam::~rLayoutGroupParam() {
}

void rLayoutGroupParam::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupParam", static_cast<MtObject*>(&mGroupParam), 0u, 0u);
}

void rLayoutGroupParam::clear() {
}

bool rLayoutGroupParam::load(MtStream& in) {
    MtSerializer sz(65536);
    bool b2_10;
    if (sz.deserializeBinary(in, static_cast<u16>(64), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) == nullptr) {
        b2_10 = false;
    } else {
        mGroupParam.mLayoutIDArray.mAutoDelete = true;
        mGroupParam.mAreaHitList.mAutoDelete = true;
        mGroupParam.mAreaHitShapeList.mAutoDelete = true;
        mGroupParam.mSetInfoList.mAutoDelete = true;
        mGroupParam.mLifeAreaArray.mAutoDelete = true;
        mGroupParam.mKillAreaList.mAutoDelete = true;
        if (mGroupParam.mLifeAreaArray.mLength == 0) {
            b2_10 = true;
        } else {
            u32 v0_0 = mGroupParam.mLifeAreaArray.mLength;
            for (MtObject* * p0_1 = mGroupParam.mLifeAreaArray.mpArray;;) {
                if ((*p0_1) != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p0_1) + 24) = 1;
                }
                if ((v0_0 - 1u) != 0) {
                    v0_0 += 0xFFFFFFFFu;
                    p0_1 += 1;
                } else {
                    b2_10 = true;
                    break;
                }
            }
        }
    }
    return b2_10;
}

bool rLayoutGroupParam::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(64), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rLayoutGroupParam::DTI));
}

MtObject* rLayoutGroupParamList::MyDTI::newInstance() const {
    return new (16u) rLayoutGroupParamList;
}

rLayoutGroupParamList::~rLayoutGroupParamList() {
    destruct();
}

void rLayoutGroupParamList::destruct() {
    if (mGroupNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            mpGroupParamBuff[i0_3].~cGroupParam();
            if ((i0_3 + 1u) < mGroupNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.IdMaxNum != 0) {
        for (unsigned int i2_3 = 0;;) {
            mAllocInfo.pIdArray[i2_3].~cID();
            if ((i2_3 + 1u) < mAllocInfo.IdMaxNum) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.LifeAreaMaxNum != 0) {
        for (unsigned int i4_3 = 0;;) {
            mAllocInfo.pLifeAreaArray[i4_3].~cLifeArea();
            if ((i4_3 + 1u) < mAllocInfo.LifeAreaMaxNum) {
                i4_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.AreaHitShapeMaxNum != 0) {
        for (unsigned int i6_3 = 0;;) {
            mAllocInfo.pAreaHitShapeArray[i6_3].~AreaHitShape();
            if ((i6_3 + 1u) < mAllocInfo.AreaHitShapeMaxNum) {
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeBoxMaxNum != 0) {
        for (unsigned int i8_3 = 0;;) {
            mAllocInfo.ShapeAllocInfo.pShapeBoxArray[i8_3].~ShapeInfoArea();
            if ((i8_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeBoxMaxNum) {
                i8_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeSphereMaxNum != 0) {
        for (unsigned int i10_3 = 0;;) {
            mAllocInfo.ShapeAllocInfo.pShapeSphereArray[i10_3].~ShapeInfoSphere();
            if ((i10_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeSphereMaxNum) {
                i10_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeCylinderMaxNum != 0) {
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            mAllocInfo.ShapeAllocInfo.pShapeCylinderArray[i12_3].~ShapeInfoCylinder();
            v13_0 = mAllocInfo.ShapeAllocInfo.ShapeCylinderMaxNum;
            if ((i12_3 + 1u) < v13_0) {
                i12_3 += 1u;
            } else {
                break;
            }
        }
        if (v13_0 != 0) {
            for (unsigned int i14_3 = 0;;) {
                mAllocInfo.ShapeAllocInfo.pShapeCylinderArray[i14_3].~ShapeInfoCylinder();
                if ((i14_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeCylinderMaxNum) {
                    i14_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeConeMaxNum != 0) {
        for (unsigned int i16_3 = 0;;) {
            mAllocInfo.ShapeAllocInfo.pShapeConeArray[i16_3].~ShapeInfoCone();
            if ((i16_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeConeMaxNum) {
                i16_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeAABBMaxNum != 0) {
        for (unsigned int i18_3 = 0;;) {
            mAllocInfo.ShapeAllocInfo.pShapeAABBArray[i18_3].~ShapeInfoAABB();
            if ((i18_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeAABBMaxNum) {
                i18_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAllocInfo.ShapeAllocInfo.ShapeOBBMaxNum != 0) {
        for (unsigned int i20_3 = 0;;) {
            mAllocInfo.ShapeAllocInfo.pShapeOBBArray[i20_3].~ShapeInfoOBB();
            if ((i20_3 + 1u) < mAllocInfo.ShapeAllocInfo.ShapeOBBMaxNum) {
                i20_3 += 1u;
            } else {
                break;
            }
        }
    }
    MtMemoryAllocator::getAllocator(rLayoutGroupParamList::DTI)->memFree(static_cast<void*>(mpGroupParamBuff));
    clear();
}

void rLayoutGroupParamList::clear() {
    mGroupNum = 0;
    memset(static_cast<void*>(&mpGroupParamBuff), 0, 152ul);
}

void rLayoutGroupParamList::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupList", &mGroupList[0], 32u, 512u);
}

bool rLayoutGroupParamList::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    if (r.readU32() != 0x6c7067u) {
        return false;
    }
    u32 ver = r.readU32();
    if (ver != 64u) {
        return false;
    }
    clear();
    MtDataReader& t1 = r;
    u32* t0 = mGroupList;
    u32 num = t1.readU32();
    t1.read(t0, num * 4u);
    const u32 groupNum = r.readU32();
    if (groupNum == 0) {
        mGroupNum = 0;
        mpGroupParamBuff = nullptr;
        return true;
    }
    nLayoutGroupParam::NeedAllocCountInfo info;
    r.read(&info, sizeof(info));
    u32 TotalAllocSize = groupNum * sizeof(cGroupParam) + info.AreaHitShapeTotalNum * sizeof(AreaHitShape) + info.ShapeInfoSphereTotalNum * sizeof(nZone::ShapeInfoSphere) + info.IdTotalNum * sizeof(cGroupParam::cID) + info.ShapeInfoConeTotalNum * sizeof(nZone::ShapeInfoCone) + info.ShapeInfoOBBTotalNum * sizeof(nZone::ShapeInfoOBB) + info.LifeAreaTotalNum * sizeof(cGroupParam::cLifeArea) + info.ShapeInfoCylinderTotalNum * sizeof(nZone::ShapeInfoCylinder) + info.ShapeInfoAABBTotalNum * sizeof(nZone::ShapeInfoAABB) + info.ShapeInfoAreaTotalNum * sizeof(nZone::ShapeInfoArea);
    nCollisionUtil::LoadBuffer MemBuffer;
    MemBuffer.pBuffer = static_cast<u8*>(MtMemoryAllocator::getAllocator(rLayoutGroupParamList::DTI)->memAlloc(TotalAllocSize, 16u, rLayoutGroupParamList::DTI.getID()));
    if (MemBuffer.pBuffer == nullptr) {
        return false;
    }
    MemBuffer.Position = 0;
    memset(&mAllocInfo, 0, sizeof(mAllocInfo));
    u8* t2 = MemBuffer.pBuffer;
    for (u32 t3 = 0; t3 < groupNum; t3++) {
        new (t2 + MemBuffer.Position) cGroupParam();
        MemBuffer.Position += sizeof(cGroupParam);
    }
    mpGroupParamBuff = reinterpret_cast<cGroupParam*>(t2);
    
    AreaHitShape* t4 = nullptr;
    u32 t21 = info.AreaHitShapeTotalNum;
    if (t21 != 0) {
        t4 = reinterpret_cast<AreaHitShape*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t21; t3++) {
            new (t2 + MemBuffer.Position) AreaHitShape();
            MemBuffer.Position += sizeof(AreaHitShape);
        }
    }
    mAllocInfo.pAreaHitShapeArray = t4;
    mAllocInfo.AreaHitShapeUseNum = 0;
    mAllocInfo.AreaHitShapeMaxNum = info.AreaHitShapeTotalNum;
    
    nZone::ShapeInfoArea* t5 = nullptr;
    u32 t22 = info.ShapeInfoAreaTotalNum;
    if (t22 != 0) {
        t5 = reinterpret_cast<nZone::ShapeInfoArea*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t22; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoArea();
            MemBuffer.Position += sizeof(nZone::ShapeInfoArea);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeBoxArray = t5;
    mAllocInfo.ShapeAllocInfo.ShapeBoxUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeBoxMaxNum = info.ShapeInfoAreaTotalNum;
    
    nZone::ShapeInfoSphere* t6 = nullptr;
    u32 t23 = info.ShapeInfoSphereTotalNum;
    if (t23 != 0) {
        t6 = reinterpret_cast<nZone::ShapeInfoSphere*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t23; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoSphere();
            MemBuffer.Position += sizeof(nZone::ShapeInfoSphere);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeSphereArray = t6;
    mAllocInfo.ShapeAllocInfo.ShapeSphereUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeSphereMaxNum = info.ShapeInfoSphereTotalNum;
    
    nZone::ShapeInfoCylinder* t7 = nullptr;
    u32 t24 = info.ShapeInfoCylinderTotalNum;
    if (t24 != 0) {
        t7 = reinterpret_cast<nZone::ShapeInfoCylinder*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t24; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoCylinder();
            MemBuffer.Position += sizeof(nZone::ShapeInfoCylinder);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeCylinderArray = t7;
    mAllocInfo.ShapeAllocInfo.ShapeCylinderUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeCylinderMaxNum = info.ShapeInfoCylinderTotalNum;
    
    nZone::ShapeInfoCone* t8 = nullptr;
    u32 t25 = info.ShapeInfoConeTotalNum;
    if (t25 != 0) {
        t8 = reinterpret_cast<nZone::ShapeInfoCone*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t25; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoCone();
            MemBuffer.Position += sizeof(nZone::ShapeInfoCone);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeConeArray = t8;
    mAllocInfo.ShapeAllocInfo.ShapeConeUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeConeMaxNum = info.ShapeInfoConeTotalNum;
    
    nZone::ShapeInfoAABB* t9 = nullptr;
    u32 t26 = info.ShapeInfoAABBTotalNum;
    if (t26 != 0) {
        t9 = reinterpret_cast<nZone::ShapeInfoAABB*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t26; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoAABB();
            MemBuffer.Position += sizeof(nZone::ShapeInfoAABB);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeAABBArray = t9;
    mAllocInfo.ShapeAllocInfo.ShapeAABBUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeAABBMaxNum = info.ShapeInfoAABBTotalNum;
    
    nZone::ShapeInfoOBB* t10 = nullptr;
    u32 t27 = info.ShapeInfoOBBTotalNum;
    if (t27 != 0) {
        t10 = reinterpret_cast<nZone::ShapeInfoOBB*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t27; t3++) {
            new (t2 + MemBuffer.Position) nZone::ShapeInfoOBB();
            MemBuffer.Position += sizeof(nZone::ShapeInfoOBB);
        }
    }
    mAllocInfo.ShapeAllocInfo.pShapeOBBArray = t10;
    mAllocInfo.ShapeAllocInfo.ShapeOBBUseNum = 0;
    mAllocInfo.ShapeAllocInfo.ShapeOBBMaxNum = info.ShapeInfoOBBTotalNum;
    
    cGroupParam::cLifeArea* t11 = nullptr;
    u32 t28 = info.LifeAreaTotalNum;
    if (t28 != 0) {
        t11 = reinterpret_cast<cGroupParam::cLifeArea*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t28; t3++) {
            new (t2 + MemBuffer.Position) cGroupParam::cLifeArea();
            MemBuffer.Position += sizeof(cGroupParam::cLifeArea);
        }
    }
    mAllocInfo.pLifeAreaArray = t11;
    mAllocInfo.LifeAreaUseNum = 0;
    mAllocInfo.LifeAreaMaxNum = info.LifeAreaTotalNum;
    
    cGroupParam::cID* t12 = nullptr;
    u32 t29 = info.IdTotalNum;
    if (t29 != 0) {
        t12 = reinterpret_cast<cGroupParam::cID*>(t2 + MemBuffer.Position);
        for (u32 t3 = 0; t3 < t29; t3++) {
            new (t2 + MemBuffer.Position) cGroupParam::cID();
            MemBuffer.Position += sizeof(cGroupParam::cID);
        }
    }
    mAllocInfo.pIdArray = t12;
    mAllocInfo.IdUseNum = 0;
    mAllocInfo.IdMaxNum = info.IdTotalNum;
    
    u32 t13 = 0;
    for (u32 i = 0; i < GROUP_NUM; i++) {
        if (static_cast<s32>(mGroupList[i]) < 0) {
            if (t13 == groupNum) {
                return false;
            }
            mpGroupParamBuff[t13].load(r, mAllocInfo);
            t13++;
        }
    }
    mGroupNum = groupNum;
    return true;
}

bool rLayoutGroupParamList::save(MtStream& out) {
    return false;
}

cGroupParam::cLifeArea::~cLifeArea() {
    if (mShapeList.mAutoDelete) {
        u32 v3_0;
        if (mShapeList.mLength != 0) {
            u32 v0_0 = mShapeList.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mShapeList.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mShapeList.mpArray[i0_3];
                    v1_0 = mShapeList.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mShapeList.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mShapeList.mLength = 0;
}

const MtDTI& cGroupParam::cLifeArea::getDTI() const {
    return cGroupParam::cLifeArea::DTI;
}

void cGroupParam::cUnitData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "name", &name, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isBelong", &isBelong, 1u, 0u);
}

const MtDTI& cGroupParam::cUnitData::getDTI() const {
    return cGroupParam::cUnitData::DTI;
}

void cGroupParam::cID::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Area", reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::getArea), reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::setArea), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Group", reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::getGroup), reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::setGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SplitX", reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::getSplitX), reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::setSplitX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SplitZ", reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::getSplitZ), reinterpret_cast<MT_MFUNC>(&::cGroupParam::cID::setSplitZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

const MtDTI& cGroupParam::cID::getDTI() const {
    return cGroupParam::cID::DTI;
}

const MtDTI& cGroupParam::DropItemInfo::getDTI() const {
    return cGroupParam::DropItemInfo::DTI;
}

const MtDTI& cGroupParam::getDTI() const {
    return cGroupParam::DTI;
}

const MtDTI& rLayoutGroupParam::getDTI() const {
    return rLayoutGroupParam::DTI;
}

MT_CTSTR rLayoutGroupParam::getExt() const {
    return "lgp";
}

const MtDTI& rLayoutGroupParamList::getDTI() const {
    return rLayoutGroupParamList::DTI;
}

MT_CTSTR rLayoutGroupParamList::getExt() const {
    return "gpl";
}

const MtDTI& cGroupParam::OmSetInfo::getDTI() const {
    return cGroupParam::OmSetInfo::DTI;
}

const MtDTI& cGroupParam::EmSetInfo::getDTI() const {
    return cGroupParam::EmSetInfo::DTI;
}

__attribute__((weak)) void cGroupParam::copy(const cGroupParam& r) {
    DDON_STUB("cGroupParam::copy")
    /* stub */
}

void cGroupParam::cLifeArea::copy(const cGroupParam::cLifeArea* pParam) {
    mShapeList.erase();
    for (u32 i = 0; i < pParam->mShapeList.length(); i++) {
        AreaHitShape* pShape = pParam->mShapeList[i];
        AreaHitShape* pNew = new (16u) AreaHitShape;
        *pNew = *pShape;
        mShapeList.add(pNew);
    }
    mShapeList.setAutoDelete(true);
}

inline cGroupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::MyDTI cGroupParam::DTI("cGroupParam", &::MtObject::DTI, 800ul, 0u, 0u);

inline cGroupParam::cID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::cID::MyDTI cGroupParam::cID::DTI("cGroupParam::cID", &::MtObject::DTI, 16ul, 0u, 0u);

inline cGroupParam::cUnitData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::cUnitData::MyDTI cGroupParam::cUnitData::DTI("cGroupParam::cUnitData", &::MtObject::DTI, 32ul, 0u, 0u);

inline cGroupParam::EmSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::EmSetInfo::MyDTI cGroupParam::EmSetInfo::DTI("cGroupParam::EmSetInfo", &::MtObject::DTI, 88ul, 0u, 0u);

inline cGroupParam::OmSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::OmSetInfo::MyDTI cGroupParam::OmSetInfo::DTI("cGroupParam::OmSetInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline cGroupParam::DropItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::DropItemInfo::MyDTI cGroupParam::DropItemInfo::DTI("cGroupParam::DropItemInfo", &::MtObject::DTI, 64ul, 0u, 0u);

inline cGroupParam::cLifeArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroupParam::cLifeArea::MyDTI cGroupParam::cLifeArea::DTI("cGroupParam::cLifeArea", &::MtObject::DTI, 40ul, 0u, 0u);

inline rLayoutGroupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLayoutGroupParam::MyDTI rLayoutGroupParam::DTI("rLayoutGroupParam", &::cResource::DTI, 912ul, 0u, 0u);

inline rLayoutGroupParamList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLayoutGroupParamList::MyDTI rLayoutGroupParamList::DTI("rLayoutGroupParamList", &::cResource::DTI, 2320ul, 0u, 0u);

template MtTypedArray<cGroupParam::cID>::~MtTypedArray();

template MtTypedArray<cAreaHit>::~MtTypedArray();

template MtTypedArray<cGroupParam::cLifeArea>::~MtTypedArray();

