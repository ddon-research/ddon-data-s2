// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSetInfoOm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cOmControl.h"
#include "cResPath.h"
#include "cSetInfo.h"
#include "cSetInfoCoord.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOIO.h"
#include "nLayout.h"
#include "../../XFramework/rAIFSM.h"
#include "rLayoutGroupParam.h"
#include "sGame.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSetInfoOmCtrl::~cSetInfoOmCtrl() {
}

const MtDTI& cSetInfoOm::getDTI() const {
    return cSetInfoOm::DTI;
}

void* cSetInfoOm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOm::cSetInfoOm() {
    mDisableEffect = false;
    mDisableOnlyEffect = false;
    mOpenFlag = false;
    mEnableSyncLight = false;
    mEnableZone = true;
    mIsBreakLink = false;
    mIsBreakQuest = false;
    mKeyNo = 0;
    mAreaReleaseNo = 0;
    mAreaReleaseON = false;
    mAreaReleaseOFF = false;
    mWarpPointId = 0;
    mInitMtnNo = 0;
    mAreaMasterNo = 0;
    mBreakKind = 3;
    mIsNoSbc = false;
    mIsMyQuest = false;
    mBreakGroup = 0;
    mBreakID = 0;
    mQuestFlag = 0;
}

cSetInfoOm::~cSetInfoOm() {
}

__attribute__((weak)) void cSetInfoOm::createProperty(MtPropertyList& s) {
    this->cSetInfoCoord::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableEffect", &mDisableEffect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableOnlyEffect", &mDisableOnlyEffect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOpenFlag", &mOpenFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableSyncLight", &mEnableSyncLight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableZone", &mEnableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInitMtnNo", &mInitMtnNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaMasterNo", &mAreaMasterNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaReleaseNo", &mAreaReleaseNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaReleaseON", &mAreaReleaseON, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaReleaseOFF", &mAreaReleaseOFF, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWarpPointId", &mWarpPointId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKeyNo", &mKeyNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBreakLink", &mIsBreakLink, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBreakQuest", &mIsBreakQuest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakKind", &mBreakKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakGroup", &mBreakGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakID", &mBreakID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestFlag", &mQuestFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNoSbc", &mIsNoSbc, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMyQuest", &mIsMyQuest, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOm::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOm::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

__attribute__((weak)) bool cSetInfoOm::load(MtDataReader& r) {
    // Approximate from the ELF
    u32 v0_1;
    bool v1_0;
    u32 v1_1;
    if (r.mSeekPt < r.mBufsiz) {
        v0_1 = r.mSeekPt;
    } else {
        if (r.refill()) {
            v0_1 = r.mSeekPt;
        } else {
            v1_0 = false;
            v1_1 = r.mSeekPt;
            goto region_56118a;
        }
    }
    u8* t0;
    t0 = r.mBuffer;
    u8 t1;
    t1 = t0[v0_1];
    r.mSeekPt = v0_1 + 1u;
    v1_0 = t1 != 0;
    v1_1 = v0_1 + 1u;
    region_56118a:;
    mDisableEffect = v1_0;
    u32 v2_1;
    bool v3_0;
    u32 v3_1;
    if (v1_1 < r.mBufsiz) {
        v2_1 = v1_1;
    } else {
        if (r.refill()) {
            v2_1 = r.mSeekPt;
        } else {
            v3_0 = false;
            v3_1 = r.mSeekPt;
            goto region_5611b8;
        }
    }
    u8* t2;
    t2 = r.mBuffer;
    u8 t3;
    t3 = t2[v2_1];
    r.mSeekPt = v2_1 + 1u;
    v3_0 = t3 != 0;
    v3_1 = v2_1 + 1u;
    region_5611b8:;
    mDisableOnlyEffect = v3_0;
    u32 v4_1;
    bool v5_0;
    u32 v5_1;
    if (v3_1 < r.mBufsiz) {
        v4_1 = v3_1;
    } else {
        if (r.refill()) {
            v4_1 = r.mSeekPt;
        } else {
            v5_0 = false;
            v5_1 = r.mSeekPt;
            goto region_5611e6;
        }
    }
    u8* t4;
    t4 = r.mBuffer;
    u8 t5;
    t5 = t4[v4_1];
    r.mSeekPt = v4_1 + 1u;
    v5_0 = t5 != 0;
    v5_1 = v4_1 + 1u;
    region_5611e6:;
    mOpenFlag = v5_0;
    u32 v6_1;
    bool v7_0;
    u32 v7_1;
    if (v5_1 < r.mBufsiz) {
        v6_1 = v5_1;
    } else {
        if (r.refill()) {
            v6_1 = r.mSeekPt;
        } else {
            v7_0 = false;
            v7_1 = r.mSeekPt;
            goto region_561214;
        }
    }
    u8* t6;
    t6 = r.mBuffer;
    u8 t7;
    t7 = t6[v6_1];
    r.mSeekPt = v6_1 + 1u;
    v7_0 = t7 != 0;
    v7_1 = v6_1 + 1u;
    region_561214:;
    mEnableSyncLight = v7_0;
    u32 v9_1;
    bool v10_0;
    if (v7_1 < r.mBufsiz) {
        v9_1 = v7_1;
    } else {
        if (r.refill()) {
            v9_1 = r.mSeekPt;
        } else {
            v10_0 = false;
            goto region_561242;
        }
    }
    u8* t8;
    t8 = r.mBuffer;
    u8 t9;
    t9 = t8[v9_1];
    r.mSeekPt = v9_1 + 1u;
    v10_0 = t9 != 0;
    region_561242:;
    mEnableZone = v10_0;
    mInitMtnNo = r.readU32();
    mAreaMasterNo = r.readU32();
    mAreaReleaseNo = r.readU16();
    u32 v11_1;
    bool v12_0;
    u32 v12_1;
    if (r.mSeekPt < r.mBufsiz) {
        v11_1 = r.mSeekPt;
    } else {
        if (r.refill()) {
            v11_1 = r.mSeekPt;
        } else {
            v12_0 = false;
            v12_1 = r.mSeekPt;
            goto region_56129b;
        }
    }
    u8* t10;
    t10 = r.mBuffer;
    u8 t11;
    t11 = t10[v11_1];
    r.mSeekPt = v11_1 + 1u;
    v12_0 = t11 != 0;
    v12_1 = v11_1 + 1u;
    region_56129b:;
    mAreaReleaseON = v12_0;
    u32 v14_1;
    bool v15_0;
    if (v12_1 < r.mBufsiz) {
        v14_1 = v12_1;
    } else {
        if (r.refill()) {
            v14_1 = r.mSeekPt;
        } else {
            v15_0 = false;
            goto region_5612c9;
        }
    }
    u8* t12;
    t12 = r.mBuffer;
    u8 t13;
    t13 = t12[v14_1];
    r.mSeekPt = v14_1 + 1u;
    v15_0 = t13 != 0;
    region_5612c9:;
    mAreaReleaseOFF = v15_0;
    mWarpPointId = r.readU32();
    mKeyNo = r.readU32();
    u32 v16_1;
    bool v17_0;
    u32 v17_1;
    if (r.mSeekPt < r.mBufsiz) {
        v16_1 = r.mSeekPt;
    } else {
        if (r.refill()) {
            v16_1 = r.mSeekPt;
        } else {
            v17_0 = false;
            v17_1 = r.mSeekPt;
            goto region_561314;
        }
    }
    u8* t14;
    t14 = r.mBuffer;
    u8 t15;
    t15 = t14[v16_1];
    r.mSeekPt = v16_1 + 1u;
    v17_0 = t15 != 0;
    v17_1 = v16_1 + 1u;
    region_561314:;
    mIsBreakLink = v17_0;
    u32 v19_1;
    bool v20_0;
    if (v17_1 < r.mBufsiz) {
        v19_1 = v17_1;
    } else {
        if (r.refill()) {
            v19_1 = r.mSeekPt;
        } else {
            v20_0 = false;
            goto region_561342;
        }
    }
    u8* t16;
    t16 = r.mBuffer;
    u8 t17;
    t17 = t16[v19_1];
    r.mSeekPt = v19_1 + 1u;
    v20_0 = t17 != 0;
    region_561342:;
    mIsBreakQuest = v20_0;
    mBreakKind = r.readU16();
    mBreakGroup = r.readU16();
    mBreakID = r.readU16();
    mQuestFlag = r.readU32();
    u32 v21_1;
    bool v22_0;
    u32 v22_1;
    if (r.mSeekPt < r.mBufsiz) {
        v21_1 = r.mSeekPt;
    } else {
        if (r.refill()) {
            v21_1 = r.mSeekPt;
        } else {
            v22_0 = false;
            v22_1 = r.mSeekPt;
            goto region_5613aa;
        }
    }
    u8* t18;
    t18 = r.mBuffer;
    u8 t19;
    t19 = t18[v21_1];
    r.mSeekPt = v21_1 + 1u;
    v22_0 = t19 != 0;
    v22_1 = v21_1 + 1u;
    region_5613aa:;
    mIsNoSbc = v22_0;
    u32 v24_1;
    if (v22_1 >= r.mBufsiz) {
        if (!r.refill()) {
            mIsMyQuest = false;
            return this->cSetInfoCoord::load(r);
        } else {
            v24_1 = r.mSeekPt;
        }
    } else {
        v24_1 = v22_1;
    }
    u8 t20 = r.mBuffer[v24_1];
    r.mSeekPt = v24_1 + 1u;
    mIsMyQuest = t20 != 0;
    return this->cSetInfoCoord::load(r);
}

__attribute__((weak)) bool cSetInfoOm::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mDisableEffect);
    nDDOIO::writeData(w, mDisableOnlyEffect);
    nDDOIO::writeData(w, mOpenFlag);
    nDDOIO::writeData(w, mEnableSyncLight);
    nDDOIO::writeData(w, mEnableZone);
    nDDOIO::writeData(w, mInitMtnNo);
    nDDOIO::writeData(w, mAreaMasterNo);
    nDDOIO::writeData(w, mAreaReleaseNo);
    nDDOIO::writeData(w, mAreaReleaseON);
    nDDOIO::writeData(w, mAreaReleaseOFF);
    nDDOIO::writeData(w, mWarpPointId);
    nDDOIO::writeData(w, mKeyNo);
    nDDOIO::writeData(w, mIsBreakLink);
    nDDOIO::writeData(w, mIsBreakQuest);
    nDDOIO::writeData(w, mBreakKind);
    nDDOIO::writeData(w, mBreakGroup);
    nDDOIO::writeData(w, mBreakID);
    nDDOIO::writeData(w, mQuestFlag);
    nDDOIO::writeData(w, mIsNoSbc);
    nDDOIO::writeData(w, mIsMyQuest);
    return this->cSetInfoCoord::save(w);
}

bool cSetInfoOm::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return true;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cSetInfoOm::applyParam(cOmControl::InputLot& param) const {
    param.mbOffAutoEFF = mDisableEffect;
    param.mbOffOnlyAutoEFF = mDisableOnlyEffect;
    param.mbOpenFlag = mOpenFlag;
    param.mbEnableSyncLight = mEnableSyncLight;
    param.mbEnableZone = mEnableZone;
    param.mInitMtnNo = mInitMtnNo;
    param.mAreaMasterNo = mAreaMasterNo;
    param.mAreaReleaseNo = mAreaReleaseNo;
    param.mAreaReleaseON = mAreaReleaseON;
    param.mAreaReleaseOFF = mAreaReleaseOFF;
    param.mWarpPointId = mWarpPointId;
    param.mKeyNo = mKeyNo;
    param.mQuestFlag = mQuestFlag;
    param.mbNoSbc = mIsNoSbc;
    param.mbMyQuest = mIsMyQuest;
    
    u32 group_id = mBreakGroup;
    if (param.mpGroupParam && param.mpGroupParam->mIsParts) {
        group_id = (param.mLayoutId.mGroup / 10u) * 10u + static_cast<u16>(mBreakGroup % 10u);
    }
    
    u32 uniqueId;
    if (mIsBreakQuest) {
        uniqueId = 0;
    } else {
        u32 inner_id = (mBreakID >> 5) & 31u;
        uniqueId = nLayout::createUniqueID(static_cast<nLayout::U_KIND>(mBreakKind), static_cast<u16>(group_id),
                                           mBreakID, inner_id, sGame::getInstance()->getStageNo());
    }
    if (!mIsBreakLink) {
        param.mBreakUID = 0;
    } else {
        param.mBreakUID = uniqueId;
    }
    return true;
}

__attribute__((weak)) void cSetInfoOm::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoCoord::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOm::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOm* pSic = static_cast<cSetInfoOm*>(p);
            mDisableEffect = pSic->mDisableEffect;
            mDisableOnlyEffect = pSic->mDisableOnlyEffect;
            mOpenFlag = pSic->mOpenFlag;
            mEnableSyncLight = pSic->mEnableSyncLight;
            mEnableZone = pSic->mEnableZone;
            mInitMtnNo = pSic->mInitMtnNo;
            mAreaMasterNo = pSic->mAreaMasterNo;
            mAreaReleaseNo = pSic->mAreaReleaseNo;
            mAreaReleaseON = pSic->mAreaReleaseON;
            mAreaReleaseOFF = pSic->mAreaReleaseOFF;
            mWarpPointId = pSic->mWarpPointId;
            mKeyNo = pSic->mKeyNo;
            mIsBreakLink = pSic->mIsBreakLink;
            mIsBreakQuest = pSic->mIsBreakQuest;
            mBreakKind = pSic->mBreakKind;
            mBreakGroup = pSic->mBreakGroup;
            mBreakID = pSic->mBreakID;
            mQuestFlag = pSic->mQuestFlag;
            mIsNoSbc = pSic->mIsNoSbc;
            mIsMyQuest = pSic->mIsMyQuest;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOm::MyDTI cSetInfoOm::DTI("cSetInfoOm", &::cSetInfoCoord::DTI, 112ul, 0u, 0u);

MtObject* cSetInfoOm::MyDTI::newInstance() const {
    return new (16u) cSetInfoOm;
}

const MtDTI& cSetInfoOmBadStatus::getDTI() const {
    return cSetInfoOmBadStatus::DTI;
}

__attribute__((noinline)) cSetInfoOmBadStatus::~cSetInfoOmBadStatus() {
}

void cSetInfoOmBadStatus::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBadRadius", &mBadRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBadHeight", &mBadHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBadPos", &mBadPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakHitNum", &mBreakHitNum, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmBadStatus::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmBadStatus::load(MtDataReader& r) {
    mBadRadius = r.readF32();
    mBadHeight = r.readF32();
    mBadPos = r.readV3();
    nDDOIO::readData(r, mBreakHitNum);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmBadStatus::save(MtDataWriter& w) {
    // Approximate from the ELF
    w.writeF32(mBadRadius);
    w.writeF32(mBadHeight);
    MtFloat3 frame56;
    frame56.x = mBadPos.x;
    frame56.y = mBadPos.y;
    frame56.z = mBadPos.z;
    w.writeV3(frame56);
    w.writeU32(mBreakHitNum);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmBadStatus::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmBadStatus::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mBadRadius = mBadRadius;
    param.mBadHeight = mBadHeight;
    param.mBadPos = mBadPos;
    param.mBreakHitNum = mBreakHitNum;
    return true;
}

void cSetInfoOmBadStatus::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmBadStatus::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmBadStatus* pSic = static_cast<cSetInfoOmBadStatus*>(p);
            mBadRadius = pSic->mBadRadius;
            mBadHeight = pSic->mBadHeight;
            mBadPos.x = pSic->mBadPos.x;
            mBadPos.y = pSic->mBadPos.y;
            mBadPos.z = pSic->mBadPos.z;
            mBadPos.pad_ = 0.0f;
            mBreakHitNum = pSic->mBreakHitNum;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmBadStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmBadStatus::MyDTI cSetInfoOmBadStatus::DTI("cSetInfoOmBadStatus", &::cSetInfoOm::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmBadStatus::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmBadStatus;
}

const MtDTI& cSetInfoOmBlock::getDTI() const {
    return cSetInfoOmBlock::DTI;
}

__attribute__((noinline)) cSetInfoOmBlock::~cSetInfoOmBlock() {
}

void cSetInfoOmBlock::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestID", &mQuestID, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmBlock::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmBlock::load(MtDataReader& r) {
    nDDOIO::readData(r, mQuestID);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmBlock::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mQuestID);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmBlock::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmBlock::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mQuestID = mQuestID;
    return true;
}

void cSetInfoOmBlock::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmBlock::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmBlock* pSic = static_cast<cSetInfoOmBlock*>(p);
            mQuestID = pSic->mQuestID;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmBlock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmBlock::MyDTI cSetInfoOmBlock::DTI("cSetInfoOmBlock", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmBlock::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmBlock;
}

const MtDTI& cSetInfoOmBoard::getDTI() const {
    return cSetInfoOmBoard::DTI;
}

void* cSetInfoOmBoard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmBoard::cSetInfoOmBoard() {
    mBoardID = 0;
}

__attribute__((noinline)) cSetInfoOmBoard::~cSetInfoOmBoard() {
}

void cSetInfoOmBoard::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBoardID", &mBoardID, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmBoard::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmBoard::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmBoard::load(MtDataReader& r) {
    nDDOIO::readData(r, mBoardID);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmBoard::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mBoardID);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmBoard::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmBoard::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mBoardID = mBoardID;
    return true;
}

void cSetInfoOmBoard::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmBoard::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmBoard* pSic = static_cast<cSetInfoOmBoard*>(p);
            mBoardID = pSic->mBoardID;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmBoard::MyDTI cSetInfoOmBoard::DTI("cSetInfoOmBoard", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmBoard::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmBoard;
}

const MtDTI& cSetInfoOmBowlOfLife::getDTI() const {
    return cSetInfoOmBowlOfLife::DTI;
}

void* cSetInfoOmBowlOfLife::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmBowlOfLife::cSetInfoOmBowlOfLife() {
    mbWaitBowlOfLife = true;
    mbFullBowlOfLife = false;
    mbSetEM = false;
    mbInvisible = false;
    mIsQuest = false;
    mID = 0;
    mQuestId = 0;
    mKind = 0;
    mGroup = 0;
}

__attribute__((noinline)) cSetInfoOmBowlOfLife::~cSetInfoOmBowlOfLife() {
}

void cSetInfoOmBowlOfLife::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mbWaitBowlOfLife", &mbWaitBowlOfLife, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbFullBowlOfLife", &mbFullBowlOfLife, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbSetEM", &mbSetEM, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbInvisible", &mbInvisible, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsQuest", &mIsQuest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKind", &mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmBowlOfLife::createToolProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cSetInfoOmBowlOfLife::load(MtDataReader& r) {
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mbWaitBowlOfLife = t0;
        }
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mbFullBowlOfLife = t0;
        }
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mbSetEM = t0;
        }
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mbInvisible = t0;
        }
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mIsQuest = t0;
        }
        mQuestId = r.readU32();
        mKind = r.readU16();
        mGroup = r.readU16();
        mID = r.readU16();
        return this->cSetInfoOm::load(r);
}

bool cSetInfoOmBowlOfLife::save(MtDataWriter& w) {
    // Approximate from the ELF
    bool t0 = mbWaitBowlOfLife;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        u32 t1 = w.mSeekPt;
        w.mSeekPt = t1 + 1u;
        bool t2 = mbFullBowlOfLife;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            u32 t3 = w.mSeekPt;
            w.mSeekPt = t3 + 1u;
            bool t4 = mbSetEM;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
                w.mBuffer[w.mSeekPt] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            } else {
                w.mBuffer[t3 + 1u] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            }
        } else {
            w.mBuffer[t1 + 1u] = static_cast<u8>(t2);
            u32 t3 = w.mSeekPt;
            w.mSeekPt = t3 + 1u;
            bool t4 = mbSetEM;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
                w.mBuffer[w.mSeekPt] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            } else {
                w.mBuffer[t3 + 1u] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            }
        }
    } else {
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        u32 t1 = w.mSeekPt;
        w.mSeekPt = t1 + 1u;
        bool t2 = mbFullBowlOfLife;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            u32 t3 = w.mSeekPt;
            w.mSeekPt = t3 + 1u;
            bool t4 = mbSetEM;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
                w.mBuffer[w.mSeekPt] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            } else {
                w.mBuffer[t3 + 1u] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            }
        } else {
            w.mBuffer[t1 + 1u] = static_cast<u8>(t2);
            u32 t3 = w.mSeekPt;
            w.mSeekPt = t3 + 1u;
            bool t4 = mbSetEM;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
                w.mBuffer[w.mSeekPt] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            } else {
                w.mBuffer[t3 + 1u] = static_cast<u8>(t4);
                u32 t5 = w.mSeekPt;
                w.mSeekPt = t5 + 1u;
                bool t6 = mbInvisible;
                if (w.mSeekPt >= w.mBufsiz) {
                    w.flush();
                    w.mBuffer[w.mSeekPt] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                } else {
                    w.mBuffer[t5 + 1u] = static_cast<u8>(t6);
                    u32 t7 = w.mSeekPt;
                    w.mSeekPt = t7 + 1u;
                    bool t8 = mIsQuest;
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                        w.mBuffer[w.mSeekPt] = static_cast<u8>(t8);
                    } else {
                        w.mBuffer[t7 + 1u] = static_cast<u8>(t8);
                    }
                    w.mSeekPt = w.mSeekPt + 1u;
                    w.writeU32(mQuestId);
                    w.writeU16(mKind);
                    w.writeU16(mGroup);
                    w.writeU16(mID);
                    return this->cSetInfoOm::save(w);
                }
            }
        }
    }
}

bool cSetInfoOmBowlOfLife::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cSetInfoOmBowlOfLife::applyParam(cOmControl::InputLot& param) const {
    DDON_STUB("cSetInfoOmBowlOfLife::applyParam")
    return {};
}

void cSetInfoOmBowlOfLife::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmBowlOfLife::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmBowlOfLife* pSic = static_cast<cSetInfoOmBowlOfLife*>(p);
            mbWaitBowlOfLife = pSic->mbWaitBowlOfLife;
            mbFullBowlOfLife = pSic->mbFullBowlOfLife;
            mbSetEM = pSic->mbSetEM;
            mbInvisible = pSic->mbInvisible;
            mIsQuest = pSic->mIsQuest;
            mQuestId = pSic->mQuestId;
            mKind = pSic->mKind;
            mGroup = pSic->mGroup;
            mID = pSic->mID;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmBowlOfLife::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmBowlOfLife::MyDTI cSetInfoOmBowlOfLife::DTI("cSetInfoOmBowlOfLife", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmBowlOfLife::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmBowlOfLife;
}

const MtDTI& cSetInfoOmBreakTarget::getDTI() const {
    return cSetInfoOmBreakTarget::DTI;
}

__attribute__((noinline)) cSetInfoOmBreakTarget::~cSetInfoOmBreakTarget() {
}

void cSetInfoOmBreakTarget::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakHitNum", &mBreakHitNum, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmBreakTarget::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmBreakTarget::load(MtDataReader& r) {
    nDDOIO::readData(r, mBreakHitNum);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmBreakTarget::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mBreakHitNum);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmBreakTarget::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmBreakTarget::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mBreakHitNum = mBreakHitNum;
    return true;
}

void cSetInfoOmBreakTarget::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmBreakTarget::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmBreakTarget* pSic = static_cast<cSetInfoOmBreakTarget*>(p);
            mBreakHitNum = pSic->mBreakHitNum;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmBreakTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmBreakTarget::MyDTI cSetInfoOmBreakTarget::DTI("cSetInfoOmBreakTarget", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmBreakTarget::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmBreakTarget;
}

const MtDTI& cSetInfoOmCtrl::getDTI() const {
    return cSetInfoOmCtrl::DTI;
}

void* cSetInfoOmCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmCtrl::cSetInfoOmCtrl() {
    mKeyItemNo = 0;
    mIsQuest = false;
    mQuestId = 0;
    mAddGroupNo = -1;
    mAddSubGroupNo = -1;
}

void cSetInfoOmCtrl::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mKeyItemNo", &mKeyItemNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsQuest", &mIsQuest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLinkParam", static_cast<MtObject*>(&mLinkParam[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mAddGroupNo", &mAddGroupNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAddSubGroupNo", &mAddSubGroupNo, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmCtrl::createToolProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cSetInfoOmCtrl::load(MtDataReader& r) {
        mKeyItemNo = r.readU32();
        {
            bool t0 = false;
            if (r.mSeekPt < r.mBufsiz || r.refill()) {
                u8 t2 = r.mBuffer[r.mSeekPt];
                r.mSeekPt = r.mSeekPt + 1;
                t0 = t2 != 0;
            }
            mIsQuest = t0;
        }
        mQuestId = r.readU32();
        for (u32 i = 0; i < 4; i++) {
            mLinkParam[i].mKind = r.readU16();
            mLinkParam[i].mGroup = r.readU16();
            mLinkParam[i].mID = r.readU16();
            mLinkParam[i].mTransition = r.readU32();
            mLinkParam[i].mState = r.readU32();
            mLinkParam[i].mCamEvNo = r.readS32();
            nDDOIO::readData(r, mLinkParam[i].mrFSMCam);
        }
        mAddGroupNo = r.readS32();
        mAddSubGroupNo = r.readS32();
        return this->cSetInfoOm::load(r);
}

__attribute__((weak)) bool cSetInfoOmCtrl::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mKeyItemNo);
    nDDOIO::writeData(w, mIsQuest);
    nDDOIO::writeData(w, mQuestId);
    for (u32 i = 0; i < 4; i++) {
        nDDOIO::writeData(w, mLinkParam[i].mKind);
        nDDOIO::writeData(w, mLinkParam[i].mGroup);
        nDDOIO::writeData(w, mLinkParam[i].mID);
        nDDOIO::writeData(w, mLinkParam[i].mTransition);
        nDDOIO::writeData(w, mLinkParam[i].mState);
        nDDOIO::writeData(w, mLinkParam[i].mCamEvNo);
        nDDOIO::writeData(w, mLinkParam[i].mrFSMCam);
    }
    nDDOIO::writeData(w, mAddGroupNo);
    nDDOIO::writeData(w, mAddSubGroupNo);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmCtrl::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cSetInfoOmCtrl::applyParam(cOmControl::InputLot& param) const {
    DDON_STUB("cSetInfoOmCtrl::applyParam")
    return {};
}

void cSetInfoOmCtrl::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmCtrl::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmCtrl* pSic = static_cast<cSetInfoOmCtrl*>(p);
            mKeyItemNo = pSic->mKeyItemNo;
            mIsQuest = pSic->mIsQuest;
            mQuestId = pSic->mQuestId;
            mLinkParam[0].mKind = pSic->mLinkParam[0].mKind;
            mLinkParam[0].mGroup = pSic->mLinkParam[0].mGroup;
            mLinkParam[0].mID = pSic->mLinkParam[0].mID;
            mLinkParam[0].mTransition = pSic->mLinkParam[0].mTransition;
            mLinkParam[0].mState = pSic->mLinkParam[0].mState;
            mLinkParam[0].mCamEvNo = pSic->mLinkParam[0].mCamEvNo;
            mLinkParam[0].mrFSMCam.mId = pSic->mLinkParam[0].mrFSMCam.mId;
            mLinkParam[1].mKind = pSic->mLinkParam[1].mKind;
            mLinkParam[1].mGroup = pSic->mLinkParam[1].mGroup;
            mLinkParam[1].mID = pSic->mLinkParam[1].mID;
            mLinkParam[1].mTransition = pSic->mLinkParam[1].mTransition;
            mLinkParam[1].mState = pSic->mLinkParam[1].mState;
            mLinkParam[1].mCamEvNo = pSic->mLinkParam[1].mCamEvNo;
            mLinkParam[1].mrFSMCam.mId = pSic->mLinkParam[1].mrFSMCam.mId;
            mLinkParam[2].mKind = pSic->mLinkParam[2].mKind;
            mLinkParam[2].mGroup = pSic->mLinkParam[2].mGroup;
            mLinkParam[2].mID = pSic->mLinkParam[2].mID;
            mLinkParam[2].mTransition = pSic->mLinkParam[2].mTransition;
            mLinkParam[2].mState = pSic->mLinkParam[2].mState;
            mLinkParam[2].mCamEvNo = pSic->mLinkParam[2].mCamEvNo;
            mLinkParam[2].mrFSMCam.mId = pSic->mLinkParam[2].mrFSMCam.mId;
            mLinkParam[3].mKind = pSic->mLinkParam[3].mKind;
            mLinkParam[3].mGroup = pSic->mLinkParam[3].mGroup;
            mLinkParam[3].mID = pSic->mLinkParam[3].mID;
            mLinkParam[3].mTransition = pSic->mLinkParam[3].mTransition;
            mLinkParam[3].mState = pSic->mLinkParam[3].mState;
            mLinkParam[3].mCamEvNo = pSic->mLinkParam[3].mCamEvNo;
            mLinkParam[3].mrFSMCam.mId = pSic->mLinkParam[3].mrFSMCam.mId;
            mAddGroupNo = pSic->mAddGroupNo;
            mAddSubGroupNo = pSic->mAddSubGroupNo;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmCtrl::MyDTI cSetInfoOmCtrl::DTI("cSetInfoOmCtrl", &::cSetInfoOm::DTI, 296ul, 0u, 0u);

MtObject* cSetInfoOmCtrl::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmCtrl;
}

const MtDTI& cSetInfoOmCtrl::cLinkParam::getDTI() const {
    return cSetInfoOmCtrl::cLinkParam::DTI;
}

void cSetInfoOmCtrl::cLinkParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mKind", &mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTransition", &mTransition, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamEvNo", &mCamEvNo, 0u, 0u);
}

inline cSetInfoOmCtrl::cLinkParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmCtrl::cLinkParam::MyDTI cSetInfoOmCtrl::cLinkParam::DTI("cSetInfoOmCtrl::cLinkParam", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cSetInfoOmCtrl::cLinkParam::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmCtrl::cLinkParam;
}

const MtDTI& cSetInfoOmDoor::getDTI() const {
    return cSetInfoOmDoor::DTI;
}

void* cSetInfoOmDoor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

__attribute__((noinline)) cSetInfoOmDoor::cSetInfoOmDoor() {
        mbPRT = false;
        mPRTPos = MtVector3::Zero;
        mPRTScale = 1.0f;
        mTextType = 0;
        mTextQuestNo = 0;
        mTextNo = 0;
        mQuestID = 0;
}

__attribute__((noinline)) cSetInfoOmDoor::~cSetInfoOmDoor() {
}

void cSetInfoOmDoor::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mbPRT", &mbPRT, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPRTPos", &mPRTPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPRTScale", &mPRTScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextType", &mTextType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextQuestNo", &mTextQuestNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextNo", &mTextNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestID", &mQuestID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestFlag", &mQuestFlag, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmDoor::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmDoor::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmDoor::load(MtDataReader& r) {
    nDDOIO::readData(r, mbPRT);
    mPRTPos = r.readV3();
    nDDOIO::readData(r, mPRTScale);
    nDDOIO::readData(r, mTextType);
    nDDOIO::readData(r, mTextQuestNo);
    nDDOIO::readData(r, mTextNo);
    nDDOIO::readData(r, mQuestID);
    nDDOIO::readData(r, mQuestFlag);
    return this->cSetInfoOm::load(r);
}

__attribute__((weak)) bool cSetInfoOmDoor::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mbPRT);
    nDDOIO::writeData(w, mPRTPos);
    nDDOIO::writeData(w, mPRTScale);
    nDDOIO::writeData(w, mTextType);
    nDDOIO::writeData(w, mTextQuestNo);
    nDDOIO::writeData(w, mTextNo);
    nDDOIO::writeData(w, mQuestID);
    nDDOIO::writeData(w, mQuestFlag);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmDoor::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmDoor::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mbPRT = mbPRT;
    param.mPRTPos = mPRTPos;
    param.mPRTScale = mPRTScale;
    param.mTextType = mTextType;
    param.mTextQuestNo = mTextQuestNo;
    param.mTextNo = mTextNo;
    param.mQuestID = mQuestID;
    param.mQuestFlag = mQuestFlag;
    return true;
}

void cSetInfoOmDoor::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmDoor::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmDoor* pSic = static_cast<cSetInfoOmDoor*>(p);
            mbPRT = pSic->mbPRT;
            mPRTPos.x = pSic->mPRTPos.x;
            mPRTPos.y = pSic->mPRTPos.y;
            mPRTPos.z = pSic->mPRTPos.z;
            mPRTPos.pad_ = 0.0f;
            mPRTScale = pSic->mPRTScale;
            mTextType = pSic->mTextType;
            mTextQuestNo = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 136);
            mTextNo = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 140);
            mQuestID = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 144);
            mQuestFlag = pSic->mQuestFlag;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmDoor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmDoor::MyDTI cSetInfoOmDoor::DTI("cSetInfoOmDoor", &::cSetInfoOm::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmDoor::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmDoor;
}

const MtDTI& cSetInfoOmElfSW::getDTI() const {
    return cSetInfoOmElfSW::DTI;
}

void* cSetInfoOmElfSW::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmElfSW::cSetInfoOmElfSW() {
    mPLCount = 1;
}

__attribute__((noinline)) cSetInfoOmElfSW::~cSetInfoOmElfSW() {
}

void cSetInfoOmElfSW::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPLCount", &mPLCount, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmElfSW::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmElfSW::load(MtDataReader& r) {
    nDDOIO::readData(r, mPLCount);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmElfSW::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mPLCount);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmElfSW::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmElfSW::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mPLCount = mPLCount;
    return true;
}

void cSetInfoOmElfSW::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmElfSW::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmElfSW* pSic = static_cast<cSetInfoOmElfSW*>(p);
            mPLCount = pSic->mPLCount;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmElfSW::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmElfSW::MyDTI cSetInfoOmElfSW::DTI("cSetInfoOmElfSW", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmElfSW::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmElfSW;
}

const MtDTI& cSetInfoOmEx::getDTI() const {
    return cSetInfoOmEx::DTI;
}

__attribute__((noinline)) cSetInfoOmEx::~cSetInfoOmEx() {
}

void cSetInfoOmEx::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestID", &mQuestID, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmEx::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmEx::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmEx::load(MtDataReader& r) {
    nDDOIO::readData(r, mQuestID);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmEx::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mQuestID);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmEx::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmEx::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mQuestID = mQuestID;
    return true;
}

void cSetInfoOmEx::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmEx::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmEx* pSic = static_cast<cSetInfoOmEx*>(p);
            mQuestID = pSic->mQuestID;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmEx::MyDTI cSetInfoOmEx::DTI("cSetInfoOmEx", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmEx::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmEx;
}

const MtDTI& cSetInfoOmFall::getDTI() const {
    return cSetInfoOmFall::DTI;
}

void* cSetInfoOmFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmFall::cSetInfoOmFall() {
    mFallHeight = 800.0f;
}

__attribute__((noinline)) cSetInfoOmFall::~cSetInfoOmFall() {
}

void cSetInfoOmFall::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFallHeight", &mFallHeight, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmFall::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmFall::load(MtDataReader& r) {
    nDDOIO::readData(r, mFallHeight);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmFall::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mFallHeight);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmFall::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmFall::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mFallHeight = mFallHeight;
    return true;
}

void cSetInfoOmFall::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmFall::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmFall* pSic = static_cast<cSetInfoOmFall*>(p);
            mFallHeight = pSic->mFallHeight;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmFall::MyDTI cSetInfoOmFall::DTI("cSetInfoOmFall", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmFall::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmFall;
}

const MtDTI& cSetInfoOmGather::getDTI() const {
    return cSetInfoOmGather::DTI;
}

void* cSetInfoOmGather::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmGather::cSetInfoOmGather() {
    mItemListID = 0;
    mGatheringType = 0;
    mIsGatherEnemy = false;
    mEnemyGroupNo = -1;
}

__attribute__((noinline)) cSetInfoOmGather::~cSetInfoOmGather() {
}

__attribute__((weak)) void cSetInfoOmGather::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mItemListID", &mItemListID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGatheringType", &mGatheringType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsGatherEnemy", &mIsGatherEnemy, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyGroupNo", &mEnemyGroupNo, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmGather::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmGather::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmGather::load(MtDataReader& r) {
    // Approximate from the ELF
    u32 t0 = r.readU32();
    mItemListID = t0;
    u32 t2 = r.readU32();
    mGatheringType = t2;
    u32 t4 = r.mSeekPt;
    u32 t5 = r.mBufsiz;
    if (t4 >= t5) {
        if (r.refill()) {
            u32 t7 = r.mSeekPt;
            u8* t8 = r.mBuffer;
            u8 t9 = t8[r.mSeekPt];
            r.mSeekPt = t7 + 1u;
            mIsGatherEnemy = t9 != 0;
            return this->cSetInfoOm::load(r);
        } else {
            mIsGatherEnemy = false;
            return this->cSetInfoOm::load(r);
        }
    } else {
        u8* t8 = r.mBuffer;
        u8 t9 = t8[r.mSeekPt];
        r.mSeekPt = t4 + 1u;
        mIsGatherEnemy = t9 != 0;
        return this->cSetInfoOm::load(r);
    }
}

bool cSetInfoOmGather::save(MtDataWriter& w) {
    // Approximate from the ELF
    w.writeU32(mItemListID);
    w.writeU32(mGatheringType);
    bool t0 = mIsGatherEnemy;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmGather::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmGather::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mGatheringType = mGatheringType;
    param.mIsGatherEnemy = mIsGatherEnemy;
    return true;
}

void cSetInfoOmGather::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmGather::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmGather* pSic = static_cast<cSetInfoOmGather*>(p);
            mItemListID = pSic->mItemListID;
            mGatheringType = pSic->mGatheringType;
            mIsGatherEnemy = pSic->mIsGatherEnemy;
            mEnemyGroupNo = pSic->mEnemyGroupNo;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmGather::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmGather::MyDTI cSetInfoOmGather::DTI("cSetInfoOmGather", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmGather::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmGather;
}

const MtDTI& cSetInfoOmHakuryuu::getDTI() const {
    return cSetInfoOmHakuryuu::DTI;
}

void* cSetInfoOmHakuryuu::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmHakuryuu::cSetInfoOmHakuryuu() {
    mStoneLevel = 0;
}

__attribute__((noinline)) cSetInfoOmHakuryuu::~cSetInfoOmHakuryuu() {
}

void cSetInfoOmHakuryuu::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStoneLevel", &mStoneLevel, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmHakuryuu::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmHakuryuu::load(MtDataReader& r) {
    nDDOIO::readData(r, mStoneLevel);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmHakuryuu::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mStoneLevel);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmHakuryuu::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmHakuryuu::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mStoneLevel = mStoneLevel;
    return true;
}

void cSetInfoOmHakuryuu::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmHakuryuu::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmHakuryuu* pSic = static_cast<cSetInfoOmHakuryuu*>(p);
            mStoneLevel = pSic->mStoneLevel;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmHakuryuu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmHakuryuu::MyDTI cSetInfoOmHakuryuu::DTI("cSetInfoOmHakuryuu", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmHakuryuu::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmHakuryuu;
}

const MtDTI& cSetInfoOmHeal::getDTI() const {
    return cSetInfoOmHeal::DTI;
}

void* cSetInfoOmHeal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmHeal::cSetInfoOmHeal() {
    mHealType = 0;
}

__attribute__((noinline)) cSetInfoOmHeal::~cSetInfoOmHeal() {
}

void cSetInfoOmHeal::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHealType", &mHealType, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmHeal::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmHeal::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmHeal::load(MtDataReader& r) {
    nDDOIO::readData(r, mHealType);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmHeal::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mHealType);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmHeal::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmHeal::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mHealType = mHealType;
    return true;
}

void cSetInfoOmHeal::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmHeal::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmHeal* pSic = static_cast<cSetInfoOmHeal*>(p);
            mHealType = pSic->mHealType;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmHeal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmHeal::MyDTI cSetInfoOmHeal::DTI("cSetInfoOmHeal", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmHeal::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmHeal;
}

const MtDTI& cSetInfoOmLadder::getDTI() const {
    return cSetInfoOmLadder::DTI;
}

void* cSetInfoOmLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmLadder::cSetInfoOmLadder() {
    mHeight = 5;
}

__attribute__((noinline)) cSetInfoOmLadder::~cSetInfoOmLadder() {
}

void cSetInfoOmLadder::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmLadder::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmLadder::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmLadder::load(MtDataReader& r) {
    nDDOIO::readData(r, mHeight);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmLadder::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mHeight);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmLadder::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmLadder::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mHeight = mHeight;
    return true;
}

void cSetInfoOmLadder::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmLadder::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmLadder* pSic = static_cast<cSetInfoOmLadder*>(p);
            mHeight = pSic->mHeight;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmLadder::MyDTI cSetInfoOmLadder::DTI("cSetInfoOmLadder", &::cSetInfoOm::DTI, 120ul, 0u, 0u);

MtObject* cSetInfoOmLadder::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmLadder;
}

const MtDTI& cSetInfoOmLever::getDTI() const {
    return cSetInfoOmLever::DTI;
}

void* cSetInfoOmLever::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmLever::cSetInfoOmLever() {
    mbReqLever = false;
    mCamEvNo = -1;
}

__attribute__((noinline)) cSetInfoOmLever::~cSetInfoOmLever() {
}

void cSetInfoOmLever::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mbReqLever", &mbReqLever, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamEvNo", &mCamEvNo, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmLever::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmLever::load(MtDataReader& r) {
    nDDOIO::readData(r, mbReqLever);
    nDDOIO::readData(r, mCamEvNo);
    nDDOIO::readData(r, mFSMCamEv);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmLever::save(MtDataWriter& w) {
    // Approximate from the ELF
    bool t0 = mbReqLever;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.writeS32(mCamEvNo);
    w.writeU64(mFSMCamEv.mId);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmLever::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmLever::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mbReqLever = mbReqLever;
    param.mLeverCamEvNo = mCamEvNo;
    param.mFSMCamEv.mId = mFSMCamEv.mId;
    return true;
}

void cSetInfoOmLever::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmLever::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmLever* pSic = static_cast<cSetInfoOmLever*>(p);
            mbReqLever = pSic->mbReqLever;
            mCamEvNo = pSic->mCamEvNo;
            mFSMCamEv.mId = pSic->mFSMCamEv.mId;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmLever::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmLever::MyDTI cSetInfoOmLever::DTI("cSetInfoOmLever", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmLever::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmLever;
}

const MtDTI& cSetInfoOmNav::getDTI() const {
    return cSetInfoOmNav::DTI;
}

void* cSetInfoOmNav::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

__attribute__((noinline)) cSetInfoOmNav::cSetInfoOmNav() {
        mNavOBBExtent.x = 50.0f;
        mNavOBBExtent.y = 50.0f;
        mNavOBBExtent.z = 50.0f;
}

__attribute__((noinline)) cSetInfoOmNav::~cSetInfoOmNav() {
}

void cSetInfoOmNav::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNavOBBExtent", &mNavOBBExtent, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmNav::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmNav::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmNav::load(MtDataReader& r) {
    mNavOBBExtent = r.readV3();
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmNav::save(MtDataWriter& w) {
    // Approximate from the ELF
    MtFloat3 frame56;
    frame56.x = mNavOBBExtent.x;
    frame56.y = mNavOBBExtent.y;
    frame56.z = mNavOBBExtent.z;
    w.writeV3(frame56);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmNav::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmNav::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mNavOBBExtent = mNavOBBExtent;
    return true;
}

void cSetInfoOmNav::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmNav::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmNav* pSic = static_cast<cSetInfoOmNav*>(p);
            mNavOBBExtent.x = pSic->mNavOBBExtent.x;
            mNavOBBExtent.y = pSic->mNavOBBExtent.y;
            mNavOBBExtent.z = pSic->mNavOBBExtent.z;
            mNavOBBExtent.pad_ = 0.0f;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmNav::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmNav::MyDTI cSetInfoOmNav::DTI("cSetInfoOmNav", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmNav::MyDTI::newInstance() const {
    DDON_STUB("cSetInfoOmNav::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cSetInfoOmOldDoor::getDTI() const {
    return cSetInfoOmOldDoor::DTI;
}

__attribute__((noinline)) cSetInfoOmOldDoor::~cSetInfoOmOldDoor() {
}

void cSetInfoOmOldDoor::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsQuest", &mIsQuest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKind[0]", &mKind[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup[0]", &mGroup[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID[0]", &mID[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKind[1]", &mKind[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup[1]", &mGroup[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID[1]", &mID[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKind[2]", &mKind[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup[2]", &mGroup[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID[2]", &mID[2], 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmOldDoor::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmOldDoor::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmOldDoor::load(MtDataReader& r) {
    nDDOIO::readData(r, mIsQuest);
    nDDOIO::readData(r, mQuestId);
    nDDOIO::readData(r, mKind[0]);
    nDDOIO::readData(r, mGroup[0]);
    nDDOIO::readData(r, mID[0]);
    nDDOIO::readData(r, mKind[1]);
    nDDOIO::readData(r, mGroup[1]);
    nDDOIO::readData(r, mID[1]);
    nDDOIO::readData(r, mKind[2]);
    nDDOIO::readData(r, mGroup[2]);
    nDDOIO::readData(r, mID[2]);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmOldDoor::save(MtDataWriter& w) {
    // Approximate from the ELF
    bool t0 = mIsQuest;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.writeU32(mQuestId);
    w.writeU16(mKind[0]);
    w.writeU16(mGroup[0]);
    w.writeU16(mID[0]);
    w.writeU16(mKind[1]);
    w.writeU16(mGroup[1]);
    w.writeU16(mID[1]);
    w.writeU16(mKind[2]);
    w.writeU16(mGroup[2]);
    w.writeU16(mID[2]);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmOldDoor::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cSetInfoOmOldDoor::applyParam(cOmControl::InputLot& param) const {
    DDON_STUB("cSetInfoOmOldDoor::applyParam")
    return {};
}

void cSetInfoOmOldDoor::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmOldDoor::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmOldDoor* pSic = static_cast<cSetInfoOmOldDoor*>(p);
            mIsQuest = pSic->mIsQuest;
            mQuestId = pSic->mQuestId;
            mKind[0] = pSic->mKind[0];
            mGroup[0] = pSic->mGroup[0];
            mID[0] = pSic->mID[0];
            mKind[1] = pSic->mKind[1];
            mGroup[1] = pSic->mGroup[1];
            mID[1] = pSic->mID[1];
            mKind[2] = pSic->mKind[2];
            mGroup[2] = pSic->mGroup[2];
            mID[2] = pSic->mID[2];
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmOldDoor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmOldDoor::MyDTI cSetInfoOmOldDoor::DTI("cSetInfoOmOldDoor", &::cSetInfoOm::DTI, 136ul, 0u, 0u);

MtObject* cSetInfoOmOldDoor::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cSetInfoOmOldDoor;
}

const MtDTI& cSetInfoOmOneWay::getDTI() const {
    return cSetInfoOmOneWay::DTI;
}

__attribute__((noinline)) cSetInfoOmOneWay::~cSetInfoOmOneWay() {
}

__attribute__((weak)) void cSetInfoOmOneWay::createProperty(MtPropertyList& s) {
    DDON_STUB("cSetInfoOmOneWay::createProperty")
    /* stub */
}

__attribute__((weak)) void cSetInfoOmOneWay::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmOneWay::load(MtDataReader& r) {
    mWarpPos[0] = r.readV3();
    mWarpPos[1] = r.readV3();
    mWarpPos[2] = r.readV3();
    mWarpPos[3] = r.readV3();
    mQuestID = r.readU32();
    return this->cSetInfoOm::load(r);
}

__attribute__((weak)) bool cSetInfoOmOneWay::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mWarpPos[0]);
    nDDOIO::writeData(w, mWarpPos[1]);
    nDDOIO::writeData(w, mWarpPos[2]);
    nDDOIO::writeData(w, mWarpPos[3]);
    nDDOIO::writeData(w, mQuestID);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmOneWay::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        const MtDTI* v1_0;
        MT_CTSTR v1_1;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_1 = uOmModel::DTI.mName;
                v1_0 = &t1;
                break;
            }
        }
        bool b2_0;
        const MtDTI* v2_1;
        MT_CTSTR v2_2;
        for (;;) {
            if (v1_1 != v1_0->mName) {
                if (v1_0->mpParent != nullptr) {
                    v1_0 = v1_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t2 = pu->getDTI();
                v2_2 = uOmModel::DTI.mName;
                b2_0 = true;
                v2_1 = &t2;
                break;
            }
        }
        for (;;) {
            if (v2_2 == v2_1->mName) {
                return b2_0;
            } else {
                if (v2_1->mpParent != nullptr) {
                    v2_1 = v2_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmOneWay::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mQuestID = mQuestID;
    param.mWarpPos[0] = mWarpPos[0];
    param.mWarpPos[1] = mWarpPos[1];
    param.mWarpPos[2] = mWarpPos[2];
    param.mWarpPos[3] = mWarpPos[3];
    return true;
}

void cSetInfoOmOneWay::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmEx::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        } else {
            mQuestID = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 112);
            break;
        }
    }
    const MtDTI& t1 = p->getDTI();
    MT_CTSTR v2_1 = cSetInfoOmOneWay::DTI.mName;
    for (const MtDTI* v2_0 = &t1;;) {
        if (v2_1 == v2_0->mName) {
            cSetInfoOmOneWay* pSic = static_cast<cSetInfoOmOneWay*>(p);
            mWarpPos[0].x = pSic->mWarpPos[0].x;
            mWarpPos[0].y = pSic->mWarpPos[0].y;
            mWarpPos[0].z = pSic->mWarpPos[0].z;
            mWarpPos[0].pad_ = 0.0f;
            mWarpPos[1].x = pSic->mWarpPos[1].x;
            mWarpPos[1].y = pSic->mWarpPos[1].y;
            mWarpPos[1].z = pSic->mWarpPos[1].z;
            mWarpPos[1].pad_ = 0.0f;
            mWarpPos[2].x = pSic->mWarpPos[2].x;
            mWarpPos[2].y = pSic->mWarpPos[2].y;
            mWarpPos[2].z = pSic->mWarpPos[2].z;
            mWarpPos[2].pad_ = 0.0f;
            mWarpPos[3].x = pSic->mWarpPos[3].x;
            mWarpPos[3].y = pSic->mWarpPos[3].y;
            mWarpPos[3].z = pSic->mWarpPos[3].z;
            mWarpPos[3].pad_ = 0.0f;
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

inline cSetInfoOmOneWay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmOneWay::MyDTI cSetInfoOmOneWay::DTI("cSetInfoOmOneWay", &::cSetInfoOmEx::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmOneWay::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmOneWay;
}

const MtDTI& cSetInfoOmRange::getDTI() const {
    return cSetInfoOmRange::DTI;
}

void* cSetInfoOmRange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmRange::cSetInfoOmRange() {
    mRange = 400.0f;
    mGrp = 0;
    mIsAll = true;
    mIsOneTime = true;
}

__attribute__((noinline)) cSetInfoOmRange::~cSetInfoOmRange() {
}

void cSetInfoOmRange::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRange", &mRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGrp", &mGrp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAll", &mIsAll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsOneTime", &mIsOneTime, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmRange::createToolProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cSetInfoOmRange::load(MtDataReader& r) {
    DDON_STUB("cSetInfoOmRange::load")
    return {};
}

bool cSetInfoOmRange::save(MtDataWriter& w) {
    // Approximate from the ELF
    w.writeF32(mRange);
    w.writeU32(mGrp);
    bool t0 = mIsAll;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        u32 t1 = w.mSeekPt;
        w.mSeekPt = t1 + 1u;
        bool t2 = mIsOneTime;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
        } else {
            w.mBuffer[t1 + 1u] = static_cast<u8>(t2);
        }
        w.mSeekPt = w.mSeekPt + 1u;
        return this->cSetInfoOm::save(w);
    } else {
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        u32 t1 = w.mSeekPt;
        w.mSeekPt = t1 + 1u;
        bool t2 = mIsOneTime;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
        } else {
            w.mBuffer[t1 + 1u] = static_cast<u8>(t2);
        }
        w.mSeekPt = w.mSeekPt + 1u;
        return this->cSetInfoOm::save(w);
    }
}

bool cSetInfoOmRange::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmRange::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mRange = mRange;
    param.mGrp = mGrp;
    param.mIsAll = mIsAll;
    param.mIsOneTime = mIsOneTime;
    return true;
}

void cSetInfoOmRange::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmRange::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmRange* pSic = static_cast<cSetInfoOmRange*>(p);
            mRange = pSic->mRange;
            mGrp = pSic->mGrp;
            mIsAll = pSic->mIsAll;
            mIsOneTime = pSic->mIsOneTime;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmRange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmRange::MyDTI cSetInfoOmRange::DTI("cSetInfoOmRange", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmRange::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmRange;
}

const MtDTI& cSetInfoOmText::getDTI() const {
    return cSetInfoOmText::DTI;
}

void* cSetInfoOmText::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmText::cSetInfoOmText() {
    mTextNo = 0;
    mTextQuestNo = 0;
    mTextType = 0;
}

__attribute__((noinline)) cSetInfoOmText::~cSetInfoOmText() {
}

void cSetInfoOmText::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTextNo", &mTextNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextQuestNo", &mTextQuestNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextType", &mTextType, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmText::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmText::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmText::load(MtDataReader& r) {
    nDDOIO::readData(r, mTextNo);
    nDDOIO::readData(r, mTextQuestNo);
    nDDOIO::readData(r, mTextType);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmText::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mTextNo);
    nDDOIO::writeData(w, mTextQuestNo);
    nDDOIO::writeData(w, mTextType);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmText::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmText::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mTextNo = mTextNo;
    param.mTextQuestNo = mTextQuestNo;
    param.mTextType = mTextType;
    return true;
}

void cSetInfoOmText::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmText::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmText* pSic = static_cast<cSetInfoOmText*>(p);
            mTextNo = pSic->mTextNo;
            mTextQuestNo = pSic->mTextQuestNo;
            mTextType = pSic->mTextType;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmText::MyDTI cSetInfoOmText::DTI("cSetInfoOmText", &::cSetInfoOm::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmText::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmText;
}

const MtDTI& cSetInfoOmTreasureBox::getDTI() const {
    return cSetInfoOmTreasureBox::DTI;
}

void* cSetInfoOmTreasureBox::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cSetInfoOmTreasureBox::cSetInfoOmTreasureBox() {
}

__attribute__((noinline)) cSetInfoOmTreasureBox::~cSetInfoOmTreasureBox() {
}

void cSetInfoOmTreasureBox::createProperty(MtPropertyList& s) {
    this->cSetInfoOmGather::createProperty(s);
}

__attribute__((weak)) void cSetInfoOmTreasureBox::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoOmTreasureBox::load(MtDataReader& r) {
    // Approximate from the ELF
    u32 t0 = r.readU32();
    mItemListID = t0;
    u32 t2 = r.readU32();
    mGatheringType = t2;
    u32 t4 = r.mSeekPt;
    u32 t5 = r.mBufsiz;
    if (t4 >= t5) {
        if (r.refill()) {
            u32 t7 = r.mSeekPt;
            u8* t8 = r.mBuffer;
            u8 t9 = t8[r.mSeekPt];
            r.mSeekPt = t7 + 1u;
            mIsGatherEnemy = t9 != 0;
            return this->cSetInfoOm::load(r);
        } else {
            mIsGatherEnemy = false;
            return this->cSetInfoOm::load(r);
        }
    } else {
        u8* t8 = r.mBuffer;
        u8 t9 = t8[r.mSeekPt];
        r.mSeekPt = t4 + 1u;
        mIsGatherEnemy = t9 != 0;
        return this->cSetInfoOm::load(r);
    }
}

bool cSetInfoOmTreasureBox::save(MtDataWriter& w) {
    // Approximate from the ELF
    w.writeU32(mItemListID);
    w.writeU32(mGatheringType);
    bool t0 = mIsGatherEnemy;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmTreasureBox::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        const MtDTI* v1_0;
        MT_CTSTR v1_1;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_1 = uOmModel::DTI.mName;
                v1_0 = &t1;
                break;
            }
        }
        bool b2_0;
        const MtDTI* v2_1;
        MT_CTSTR v2_2;
        for (;;) {
            if (v1_1 != v1_0->mName) {
                if (v1_0->mpParent != nullptr) {
                    v1_0 = v1_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t2 = pu->getDTI();
                v2_2 = uOmModel::DTI.mName;
                b2_0 = true;
                v2_1 = &t2;
                break;
            }
        }
        for (;;) {
            if (v2_2 == v2_1->mName) {
                return b2_0;
            } else {
                if (v2_1->mpParent != nullptr) {
                    v2_1 = v2_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmTreasureBox::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mGatheringType = mGatheringType;
    param.mIsGatherEnemy = mIsGatherEnemy;
    return true;
}

void cSetInfoOmTreasureBox::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmGather::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            mItemListID = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 112);
            mGatheringType = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 116);
            mIsGatherEnemy = *reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(p) + 120));
            mEnemyGroupNo = static_cast<s16>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p) + 122));
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

inline cSetInfoOmTreasureBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmTreasureBox::MyDTI cSetInfoOmTreasureBox::DTI("cSetInfoOmTreasureBox", &::cSetInfoOmGather::DTI, 128ul, 0u, 0u);

MtObject* cSetInfoOmTreasureBox::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmTreasureBox;
}

const MtDTI& cSetInfoOmWall::getDTI() const {
    return cSetInfoOmWall::DTI;
}

void* cSetInfoOmWall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

__attribute__((noinline)) cSetInfoOmWall::cSetInfoOmWall() {
    mWallType = 0;
    MtVector3 extent;
    extent.x = 50.0f;
    extent.y = 50.0f;
    extent.z = 50.0f;
    mNavOBB.extent = extent;
    typedef float t0 __attribute__((vector_size(16), aligned(1)));
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[0]) = *reinterpret_cast<const t0*>(&MtMatrix::Identity.m[0]);
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[1]) = *reinterpret_cast<const t0*>(&MtMatrix::Identity.m[1]);
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[2]) = *reinterpret_cast<const t0*>(&MtMatrix::Identity.m[2]);
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[3]) = *reinterpret_cast<const t0*>(&MtMatrix::Identity.m[3]);
}

__attribute__((noinline)) cSetInfoOmWall::~cSetInfoOmWall() {
}

void cSetInfoOmWall::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mWallType", &mWallType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNavOBB", &mNavOBB, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmWall::createToolProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cSetInfoOmWall::load(MtDataReader& r) {
    nDDOIO::readData(r, mWallType);
    typedef float t0 __attribute__((vector_size(16), aligned(1)));
    MtFloat4 t1 = r.readV4();
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[0]) = *reinterpret_cast<t0*>(&t1);
    MtFloat4 t2 = r.readV4();
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[1]) = *reinterpret_cast<t0*>(&t2);
    MtFloat4 t3 = r.readV4();
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[2]) = *reinterpret_cast<t0*>(&t3);
    MtFloat4 t4 = r.readV4();
    *reinterpret_cast<t0*>(&mNavOBB.coord.m[3]) = *reinterpret_cast<t0*>(&t4);
    mNavOBB.extent = r.readV3();
    return this->cSetInfoOm::load(r);
}

__attribute__((weak)) bool cSetInfoOmWall::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mWallType);
    nDDOIO::writeData(w, mNavOBB.coord);
    nDDOIO::writeData(w, mNavOBB.extent);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmWall::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmWall::applyParam(cOmControl::InputLot& param) const {
    // Approximate from the ELF
    this->cSetInfoOm::applyParam(param);
    param.mWallType = mWallType;
    param.mNavOBB.extent.x = mNavOBB.extent.x;
    param.mNavOBB.extent.y = mNavOBB.extent.y;
    param.mNavOBB.extent.z = mNavOBB.extent.z;
    param.mNavOBB.extent.pad_ = 0.0f;
    param.mNavOBB.coord.m[0].x = mNavOBB.coord.m[0].x;
    param.mNavOBB.coord.m[0].y = mNavOBB.coord.m[0].y;
    param.mNavOBB.coord.m[0].z = mNavOBB.coord.m[0].z;
    param.mNavOBB.coord.m[0].w = mNavOBB.coord.m[0].w;
    param.mNavOBB.coord.m[1].x = mNavOBB.coord.m[1].x;
    param.mNavOBB.coord.m[1].y = mNavOBB.coord.m[1].y;
    param.mNavOBB.coord.m[1].z = mNavOBB.coord.m[1].z;
    param.mNavOBB.coord.m[1].w = mNavOBB.coord.m[1].w;
    param.mNavOBB.coord.m[2].x = mNavOBB.coord.m[2].x;
    param.mNavOBB.coord.m[2].y = mNavOBB.coord.m[2].y;
    param.mNavOBB.coord.m[2].z = mNavOBB.coord.m[2].z;
    param.mNavOBB.coord.m[2].w = mNavOBB.coord.m[2].w;
    param.mNavOBB.coord.m[3].x = mNavOBB.coord.m[3].x;
    param.mNavOBB.coord.m[3].y = mNavOBB.coord.m[3].y;
    param.mNavOBB.coord.m[3].z = mNavOBB.coord.m[3].z;
    param.mNavOBB.coord.m[3].w = mNavOBB.coord.m[3].w;
    return true;
}

__attribute__((weak)) void cSetInfoOmWall::copy(cSetInfo* p) {
    DDON_STUB("cSetInfoOmWall::copy")
    /* stub */
}

inline cSetInfoOmWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmWall::MyDTI cSetInfoOmWall::DTI("cSetInfoOmWall", &::cSetInfoOm::DTI, 208ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmWall::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmWall;
}

const MtDTI& cSetInfoOmWarp::getDTI() const {
    return cSetInfoOmWarp::DTI;
}

void* cSetInfoOmWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

__attribute__((noinline)) cSetInfoOmWarp::cSetInfoOmWarp() {
        for (u32 i = 0; i < 3; i++) {
            mStageNo[i] = 0;
            mStartPosNo[i] = 0;
            mQuestNo[i] = 0;
            mFlagNo[i] = 0;
            mSpotId[i] = 0;
        }
        mTextType = 0;
        mTextQuestNo = 0;
        mTextNo = 0;
}

__attribute__((noinline)) cSetInfoOmWarp::~cSetInfoOmWarp() {
}

void cSetInfoOmWarp::createProperty(MtPropertyList& s) {
    this->cSetInfoOm::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mStageNo", reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getStageNo), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setStageNo), 160u, reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getDataNum), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setDataNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mStartPosNo", reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getStartPosNo), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setStartPosNo), 160u, reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getDataNum), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setDataNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mQuestNo", reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getQuestNo), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setQuestNo), 160u, reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getDataNum), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setDataNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFlagNo", reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getFlagNo), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setFlagNo), 160u, reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getDataNum), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setDataNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSpotId", reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getSpotId), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setSpotId), 160u, reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::getDataNum), reinterpret_cast<MT_MFUNC>(&::cSetInfoOmWarp::setDataNum));
    s << MtProperty(static_cast<MtObject*>(this), "mTextType", &mTextType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextQuestNo", &mTextQuestNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextNo", &mTextNo, 0u, 0u);
}

__attribute__((weak)) void cSetInfoOmWarp::createToolProperty(MtPropertyList& s) {
}

MtUI* cSetInfoOmWarp::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoOmWarp::load(MtDataReader& r) {
    unsigned int* held0 = &mStageNo[0];
    u32 t0 = r.readU32();
    unsigned int* held1 = &mStartPosNo[0];
    r.read(static_cast<void*>(held0), t0 * 4u);
    u32 t1 = r.readU32();
    unsigned int* held2 = &mQuestNo[0];
    r.read(static_cast<void*>(held1), t1 * 4u);
    u32 t2 = r.readU32();
    unsigned int* held3 = &mFlagNo[0];
    r.read(static_cast<void*>(held2), t2 * 4u);
    u32 t3 = r.readU32();
    unsigned int* held4 = &mSpotId[0];
    r.read(static_cast<void*>(held3), t3 * 4u);
    u32 t4 = r.readU32();
    r.read(static_cast<void*>(held4), t4 * 4u);
    nDDOIO::readData(r, mTextType);
    nDDOIO::readData(r, mTextQuestNo);
    nDDOIO::readData(r, mTextNo);
    return this->cSetInfoOm::load(r);
}

bool cSetInfoOmWarp::save(MtDataWriter& w) {
    unsigned int* held0 = &mStageNo[0];
    w.writeU32(3u);
    unsigned int* held1 = &mStartPosNo[0];
    w.write(static_cast<const void*>(held0), 12u);
    w.writeU32(3u);
    unsigned int* held2 = &mQuestNo[0];
    w.write(static_cast<const void*>(held1), 12u);
    w.writeU32(3u);
    unsigned int* held3 = &mFlagNo[0];
    w.write(static_cast<const void*>(held2), 12u);
    w.writeU32(3u);
    unsigned int* held4 = &mSpotId[0];
    w.write(static_cast<const void*>(held3), 12u);
    w.writeU32(3u);
    w.write(static_cast<const void*>(held4), 12u);
    nDDOIO::writeData(w, mTextType);
    nDDOIO::writeData(w, mTextQuestNo);
    nDDOIO::writeData(w, mTextNo);
    return this->cSetInfoOm::save(w);
}

bool cSetInfoOmWarp::applyInfo(cUnit* pu) const {
    // Approximate from the ELF
    if (this->cSetInfoCoord::applyInfo(pu)) {
        const MtDTI& t0 = pu->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        const MtDTI* v0_0 = &t0;
        bool b1_0;
        const MtDTI* v1_1;
        MT_CTSTR v1_2;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            } else {
                const MtDTI& t1 = pu->getDTI();
                v1_2 = uOmModel::DTI.mName;
                b1_0 = true;
                v1_1 = &t1;
                break;
            }
        }
        for (;;) {
            if (v1_2 == v1_1->mName) {
                return b1_0;
            } else {
                if (v1_1->mpParent != nullptr) {
                    v1_1 = v1_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool cSetInfoOmWarp::applyParam(cOmControl::InputLot& param) const {
    this->cSetInfoOm::applyParam(param);
    param.mStageNo[0] = mStageNo[0];
    param.mStartPosNo[0] = mStartPosNo[0];
    param.mQuestNo[0] = mQuestNo[0];
    param.mQuestFlagNo[0] = mFlagNo[0];
    param.mSpotId[0] = mSpotId[0];
    param.mStageNo[1] = mStageNo[1];
    param.mStartPosNo[1] = mStartPosNo[1];
    param.mQuestNo[1] = mQuestNo[1];
    param.mQuestFlagNo[1] = mFlagNo[1];
    param.mSpotId[1] = mSpotId[1];
    param.mStageNo[2] = mStageNo[2];
    param.mStartPosNo[2] = mStartPosNo[2];
    param.mQuestNo[2] = mQuestNo[2];
    param.mQuestFlagNo[2] = mFlagNo[2];
    param.mSpotId[2] = mSpotId[2];
    param.mTextType = mTextType;
    param.mTextQuestNo = mTextQuestNo;
    param.mTextNo = mTextNo;
    return true;
}

void cSetInfoOmWarp::copy(cSetInfo* p) {
    // Approximate from the ELF
    this->cSetInfoOm::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoOmWarp::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            cSetInfoOmWarp* pSic = static_cast<cSetInfoOmWarp*>(p);
            mStageNo[0] = pSic->mStageNo[0];
            mStartPosNo[0] = pSic->mStartPosNo[0];
            mQuestNo[0] = pSic->mQuestNo[0];
            mFlagNo[0] = pSic->mFlagNo[0];
            mSpotId[0] = pSic->mSpotId[0];
            mStageNo[1] = pSic->mStageNo[1];
            mStartPosNo[1] = pSic->mStartPosNo[1];
            mQuestNo[1] = pSic->mQuestNo[1];
            mFlagNo[1] = pSic->mFlagNo[1];
            mSpotId[1] = pSic->mSpotId[1];
            mStageNo[2] = pSic->mStageNo[2];
            mStartPosNo[2] = pSic->mStartPosNo[2];
            mQuestNo[2] = pSic->mQuestNo[2];
            mFlagNo[2] = pSic->mFlagNo[2];
            mSpotId[2] = pSic->mSpotId[2];
            mTextType = pSic->mTextType;
            mTextQuestNo = pSic->mTextQuestNo;
            mTextNo = pSic->mTextNo;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

static auto ddon_emit_0x01a60e30 __attribute__((used)) = &cSetInfoOmWarp::getStageNo;

static auto ddon_emit_0x01a60e40 __attribute__((used)) = &cSetInfoOmWarp::setStageNo;

static auto ddon_emit_0x01a60e70 __attribute__((used)) = &cSetInfoOmWarp::getStartPosNo;

static auto ddon_emit_0x01a60e80 __attribute__((used)) = &cSetInfoOmWarp::setStartPosNo;

static auto ddon_emit_0x01a60e90 __attribute__((used)) = &cSetInfoOmWarp::getQuestNo;

static auto ddon_emit_0x01a60ea0 __attribute__((used)) = &cSetInfoOmWarp::setQuestNo;

static auto ddon_emit_0x01a60eb0 __attribute__((used)) = &cSetInfoOmWarp::getFlagNo;

static auto ddon_emit_0x01a60ec0 __attribute__((used)) = &cSetInfoOmWarp::setFlagNo;

static auto ddon_emit_0x01a60ed0 __attribute__((used)) = &cSetInfoOmWarp::getSpotId;

static auto ddon_emit_0x01a60ee0 __attribute__((used)) = &cSetInfoOmWarp::setSpotId;

static auto ddon_emit_0x01a60e50 __attribute__((used)) = &cSetInfoOmWarp::getDataNum;

__attribute__((weak)) void cSetInfoOmWarp::setDataNum(u32) {
}

inline cSetInfoOmWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoOmWarp::MyDTI cSetInfoOmWarp::DTI("cSetInfoOmWarp", &::cSetInfoOm::DTI, 184ul, 0u, 0u);

__attribute__((weak)) MtObject* cSetInfoOmWarp::MyDTI::newInstance() const {
    return new (16u) cSetInfoOmWarp;
}

