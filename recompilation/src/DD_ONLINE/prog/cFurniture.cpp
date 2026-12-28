// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cFurniture.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cNetGameServer.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rFurnitureData.h"
#include "rFurnitureItem.h"
#include "rOmParam.h"
#include "../../XFramework/sArea.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFurniture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFurniture::MyDTI cFurniture::DTI("cFurniture", &::MtObject::DTI, 104ul, 0u, 0u);

inline cFurniture::Info::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFurniture::Info::MyDTI cFurniture::Info::DTI("cFurniture::Info", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cFurniture::MyDTI::newInstance() const {
    return new (16u) cFurniture;
}

void* cFurniture::operator new(size_t sz, u32 align) {
    return cFurniture::getAllocator()->memAlloc(sz, align, cFurniture::DTI.getID());
}

cFurniture::cFurniture() {
    this->mRno = 0;
    mIsSetup = false;
    mResult = 0;
    mpFurnitureLayout = nullptr;
    mpFurnitureItem = nullptr;
    mpFurnitureData = nullptr;
}

cFurniture::~cFurniture() {
    release();
    if (mpFurnitureData != nullptr) {
        mpFurnitureData->release();
        mpFurnitureData = nullptr;
    }
    if (mpFurnitureItem != nullptr) {
        mpFurnitureItem->release();
        mpFurnitureItem = nullptr;
    }
    if (mpFurnitureLayout == nullptr) {
        return;
    }
    mpFurnitureLayout->release();
    mpFurnitureLayout = nullptr;
}

void cFurniture::release() {
    if (mInfoDisp.mLength != 0) {
        u32 v0_0 = mInfoDisp.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mInfoDisp.getBuffer()[static_cast<int>(i0_3)];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                Info* p_info = static_cast<Info*>(t0);
                if (p_info->mpOmCtrl == nullptr) {
                    v1_0 = v0_0;
                } else {
                    sOmManager::getInstance()->releaseOmCtrl(p_info->mpOmCtrl);
                    p_info->mpOmCtrl = nullptr;
                    v1_0 = mInfoDisp.mLength;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mInfoMaster.mLength != 0) {
        u32 v3_0 = mInfoMaster.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mInfoMaster.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mInfoMaster.mpArray[i3_3];
                v4_0 = mInfoMaster.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mInfoMaster.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mInfoMaster.mpArray));
    }
    mInfoMaster.mpArray = nullptr;
    mInfoMaster.mBufsiz = 0;
    mInfoMaster.mLength = 0;
    if (mInfoDisp.mLength != 0) {
        u32 v6_0 = mInfoDisp.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mInfoDisp.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mInfoDisp.mpArray[i6_3];
                v7_0 = mInfoDisp.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mInfoDisp.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mInfoDisp.mpArray));
    }
    mInfoDisp.mpArray = nullptr;
    mInfoDisp.mBufsiz = 0;
    mInfoDisp.mLength = 0;
}

void cFurniture::init() {
    mIsSetup = false;
    mResult = 0;
    this->mRno0 = 0;
    uStageMyRoom* pRoom = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom();
    if (pRoom != nullptr) {
        if (mpFurnitureData != nullptr) {
            mpFurnitureData->release();
            mpFurnitureData = nullptr;
        }
        if (mpFurnitureItem != nullptr) {
            mpFurnitureItem->release();
            mpFurnitureItem = nullptr;
        }
        if (mpFurnitureLayout != nullptr) {
            mpFurnitureLayout->release();
            mpFurnitureLayout = nullptr;
        }
        rFurnitureData* t0 = pRoom->getFurnitureData();
        mpFurnitureData = t0;
        if (mpFurnitureData != nullptr) {
            t0->addRef();
        }
        rFurnitureItem* t1 = pRoom->getFurnitureItem();
        mpFurnitureItem = t1;
        if (mpFurnitureItem != nullptr) {
            t1->addRef();
        }
        rFurnitureLayout* t2 = pRoom->getFurnitureLayout();
        mpFurnitureLayout = t2;
        if (mpFurnitureLayout != nullptr) {
            t2->addRef();
        }
        if (mpFurnitureData != nullptr) {
            if (mpFurnitureItem != nullptr) {
                if (mpFurnitureLayout != nullptr) {
                    mIsSetup = true;
                }
            }
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[513] != sNetworkExt::NET_STAT_REQ) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFurnitureList();
            }
        }
        mResult = 1;
    }
}

bool cFurniture::setFurnitureLayout(const MtTypedArray<CDataFurnitureLayout>& list) {
    if (!mIsSetup) {
        return false;
    }
    for (u32 i = 0; i < list.length(); i++) {
        CDataFurnitureLayout* layout = list[i];
        if (!layout || !layout->m_unItemID) {
            continue;
        }
        Info* pinfo = new (16u) Info;
        if (!pinfo) {
            continue;
        }
        pinfo->mItemId = layout->m_unItemID;
        bool is_exist = false;
        for (u32 j = 0; j < mpFurnitureItem->getDataNum(); j++) {
            cFurnitureItem* item = mpFurnitureItem->getData(j);
            if (item && item->mItemId == pinfo->mItemId) {
                pinfo->mLayoutId = item->mLayoutId;
                pinfo->mOmId = item->mOmId;
                if (pinfo->mOmId == 999999) {
                    is_exist = true;
                } else {
                    cFurnitureData* data = mpFurnitureData->searchOmId(pinfo->mOmId);
                    if (data) {
                        pinfo->mPos = data->mPos;
                        pinfo->mAngle = data->mAngle;
                        is_exist = true;
                    }
                }
            }
        }
        if (!is_exist) {
            delete pinfo;
            continue;
        }
        if (!pinfo->mOmId) {
            delete pinfo;
            continue;
        }
        if (layout->m_ucLayoutID) {
            pinfo->mOnOff = true;
        }
        mInfoMaster.add(pinfo);
    }
    mResult = 2;
    mRno0 = 1;
    return true;
}

bool cFurniture::changeFurniture(u32 item_id, bool onoff) {
    bool b3_10;
    if (mIsSetup) {
        if (this->mRno0 == 2) {
            change(item_id, onoff);
            if (mInfoDisp.mLength == 0) {
                b3_10 = true;
            } else {
                for (unsigned int i0_3 = 0;;) {
                    MtObject* t0 = mInfoDisp.getBuffer()[static_cast<int>(i0_3)];
                    if (t0 != nullptr) {
                        if (static_cast<Info*>(t0)->mOnOff) {
                            if (static_cast<Info*>(t0)->mpOmCtrl == nullptr) {
                                static_cast<cFurniture::Info*>(t0)->createUnit();
                            }
                        } else {
                            if (static_cast<Info*>(t0)->mpOmCtrl != nullptr) {
                                (sOmManager::mpInstance)->sOmManager::releaseOmCtrl(static_cast<Info*>(t0)->mpOmCtrl);
                                static_cast<Info*>(t0)->mpOmCtrl = nullptr;
                            }
                        }
                    }
                    if ((i0_3 + 1u) < mInfoDisp.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
                b3_10 = true;
            }
        } else {
            b3_10 = false;
        }
    } else {
        b3_10 = false;
    }
    return b3_10;
}

void cFurniture::change(u32 item_id, bool onoff) {
    s32 index = -1;
    u8 layout_id = 0;
    for (u32 i = 0; i < mInfoDisp.length(); i++) {
        Info* p_info = mInfoDisp[i];
        if (p_info != nullptr && p_info->mItemId == item_id) {
            index = i;
            layout_id = p_info->mLayoutId;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    for (u32 i = 0; i < mInfoDisp.length(); i++) {
        Info* p_info = mInfoDisp[i];
        if (p_info != nullptr && p_info->mLayoutId == layout_id) {
            p_info->mOnOff = false;
        }
    }
    if (onoff) {
        Info* p_info = mInfoDisp[index];
        if (p_info != nullptr) {
            p_info->mOnOff = true;
        }
    } else {
        bool isRemove = false;
        for (u32 i = 0; i < mpFurnitureLayout->getDataNum(); i++) {
            cFurnitureLayout* p_lot = mpFurnitureLayout->getData(i);
            if (p_lot != nullptr && p_lot->mID == layout_id) {
                isRemove = p_lot->mIsRemovable;
                break;
            }
        }
        if (!isRemove) {
            for (u32 i = 0; i < mInfoDisp.length(); i++) {
                if (i == index) {
                    continue;
                }
                Info* p_info = mInfoDisp[i];
                if (p_info != nullptr && p_info->mLayoutId == layout_id) {
                    p_info->mOnOff = true;
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) bool cFurniture::sendFurniture() {
    DDON_STUB("cFurniture::sendFurniture")
    return {};
}

void cFurniture::updateFurniture() {
    copyInfo(mInfoDisp, mInfoMaster);
    if (mInfoDisp.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mInfoDisp.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                if (static_cast<Info*>(t0)->mOnOff) {
                    if (static_cast<Info*>(t0)->mpOmCtrl == nullptr) {
                        static_cast<cFurniture::Info*>(t0)->createUnit();
                    }
                } else {
                    if (static_cast<Info*>(t0)->mpOmCtrl != nullptr) {
                        (sOmManager::mpInstance)->sOmManager::releaseOmCtrl(static_cast<Info*>(t0)->mpOmCtrl);
                        static_cast<Info*>(t0)->mpOmCtrl = nullptr;
                    }
                }
            }
            if ((i0_3 + 1u) < mInfoDisp.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mResult = 5;
    this->mRno0 = 2;
}

void cFurniture::copyInfo(MtTypedArray<cFurniture::Info>& src, MtTypedArray<cFurniture::Info>& dst) {
    if (src.length() == dst.length()) {
        for (u32 i = 0; i < src.length() && i < dst.length(); i++) {
            Info* p_src = src[i];
            Info* p_dst = dst[i];
            if (p_src && p_dst) {
                p_dst->copy(p_src);
            }
        }
    } else {
        dst.deleteAll(true);
        for (u32 i = 0; i < src.length(); i++) {
            if (src[i]) {
                Info* pinfo = new (16u) Info;
                if (pinfo) {
                    pinfo->copy(src[i]);
                    dst.add(pinfo);
                }
            }
        }
    }
}

bool cFurniture::resetFurniture() {
    bool b3_10;
    if (mIsSetup) {
        if (this->mRno0 == 2) {
            copyInfo(mInfoMaster, mInfoDisp);
            if (mInfoDisp.mLength == 0) {
                b3_10 = true;
            } else {
                for (unsigned int i0_3 = 0;;) {
                    MtObject* t0 = mInfoDisp.getBuffer()[static_cast<int>(i0_3)];
                    if (t0 != nullptr) {
                        if (static_cast<Info*>(t0)->mOnOff) {
                            if (static_cast<Info*>(t0)->mpOmCtrl == nullptr) {
                                static_cast<cFurniture::Info*>(t0)->createUnit();
                            }
                        } else {
                            if (static_cast<Info*>(t0)->mpOmCtrl != nullptr) {
                                (sOmManager::mpInstance)->sOmManager::releaseOmCtrl(static_cast<Info*>(t0)->mpOmCtrl);
                                static_cast<Info*>(t0)->mpOmCtrl = nullptr;
                            }
                        }
                    }
                    if ((i0_3 + 1u) < mInfoDisp.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
                b3_10 = true;
            }
        } else {
            b3_10 = false;
        }
    } else {
        b3_10 = false;
    }
    return b3_10;
}

void cFurniture::Info::createUnit() {
    MtQuaternion quat;
    MtMatrix mat;
    if (mpOmCtrl == nullptr) {
        mat.setRotateZXY(mAngle);
        quat.setRotationMatrix(mat);
        if (quat.w < 0.0f) {
            quat *= -1.0f;
        }
        cOmParam* pParam = sOmManager::getInstance()->findOmParam(mOmId);
        if (pParam != nullptr) {
            cOmControl* pOm = sOmManager::getInstance()->createOmCtrl(0, false, 0, -1);
            if (pOm != nullptr) {
                pOm->mLot.mOmID = mOmId;
                pOm->mLot.mPos = mPos;
                pOm->mLot.mQuat = quat;
                pOm->initLot();
                mpOmCtrl = pOm;
            }
        }
    }
}

void cFurniture::move() {
    if (this->mRno0 == 3) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[514] == sNetworkExt::NET_STAT_ERROR) {
            mResult = 6;
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[514] == sNetworkExt::NET_STAT_SUCCESS) {
                mResult = 5;
            }
        }
    } else {
        if (this->mRno0 == 1) {
            copyInfo(mInfoMaster, mInfoDisp);
            if (mInfoDisp.mLength != 0) {
                for (unsigned int i0_3 = 0;;) {
                    MtObject* t0 = mInfoDisp.getBuffer()[static_cast<int>(i0_3)];
                    if (t0 != nullptr) {
                        if (static_cast<Info*>(t0)->mOnOff) {
                            if (static_cast<Info*>(t0)->mpOmCtrl == nullptr) {
                                static_cast<cFurniture::Info*>(t0)->createUnit();
                            }
                        } else {
                            if (static_cast<Info*>(t0)->mpOmCtrl != nullptr) {
                                (sOmManager::mpInstance)->sOmManager::releaseOmCtrl(static_cast<Info*>(t0)->mpOmCtrl);
                                static_cast<Info*>(t0)->mpOmCtrl = nullptr;
                            }
                        }
                    }
                    if ((i0_3 + 1u) < mInfoDisp.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            this->mRno0 = 2;
        }
    }
}

bool cFurniture::isSetOm(u32 om_id) {
    if (mInfoDisp.mLength != 0) {
        u32 i = 0;
        do {
            if (mInfoDisp.getBuffer()[static_cast<int>(i)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mInfoDisp.getBuffer()[static_cast<int>(i)]) + 16)) == om_id) {
                    return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mInfoDisp.getBuffer()[static_cast<int>(i)]) + 9)) != 0;
                }
            }
            i += 1u;
        } while (i < mInfoDisp.mLength);
    }
    return false;
}

void cFurniture::setRoomWear() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    sMyRoom::getInstance()->clearWearInfo();
    if (mInfoMaster.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        if (mInfoMaster.getBuffer()[static_cast<int>(i)] != nullptr) {
            if (static_cast<Info*>(mInfoMaster.getBuffer()[static_cast<int>(i)])->mItemId != 0) {
                if (static_cast<Info*>(mInfoMaster.getBuffer()[static_cast<int>(i)])->mOnOff) {
                    sMyRoom::getInstance()->checkRoomWear(static_cast<Info*>(mInfoMaster.getBuffer()[static_cast<int>(i)])->mItemId);
                }
            }
        }
        i += 1u;
    } while (i < mInfoMaster.mLength);
}

void cFurniture::setRoomWearTrial() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    sMyRoom::getInstance()->clearWearInfo();
    if (mInfoDisp.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        if (mInfoDisp.getBuffer()[static_cast<int>(i)] != nullptr) {
            if (static_cast<Info*>(mInfoDisp.getBuffer()[static_cast<int>(i)])->mItemId != 0) {
                if (static_cast<Info*>(mInfoDisp.getBuffer()[static_cast<int>(i)])->mOnOff) {
                    sMyRoom::getInstance()->checkRoomWear(static_cast<Info*>(mInfoDisp.getBuffer()[static_cast<int>(i)])->mItemId);
                }
            }
        }
        i += 1u;
    } while (i < mInfoDisp.mLength);
}

MtObject* cFurniture::Info::MyDTI::newInstance() const {
    return new (16u) cFurniture::Info;
}

cFurniture::Info::~Info() {
    if (mpOmCtrl == nullptr) {
        return;
    }
    sOmManager::getInstance()->releaseOmCtrl(mpOmCtrl);
    mpOmCtrl = nullptr;
}

const MtDTI& cFurniture::getDTI() const {
    return cFurniture::DTI;
}

const MtDTI& cFurniture::Info::getDTI() const {
    return cFurniture::Info::DTI;
}

template MtTypedArray<cFurniture::Info>::~MtTypedArray();

template MtTypedArray<CDataFurnitureLayoutData>::~MtTypedArray();

