// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rStageList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rStageList::Info::MyDTI::newInstance() const {
    return new (16u) rStageList::Info;
}

void rStageList::Info::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRecommendLevel", &mRecommendLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMessageId", &mMessageId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 0u, 0u);
}

MtUI* rStageList::Info::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* rStageList::MyDTI::newInstance() const {
    return new (16u) rStageList;
}

rStageList::~rStageList() {
    destruct();
}

bool rStageList::load(MtStream& in) {
    MtDataReader r(in, 4096);
    if (r.readU32() != 0x746c73u) {
        return false;
    }
    u32 ver = r.readU32();
    if (ver != DATA_VERSION) {
        return false;
    }
    const u32 nArrayInfo = r.readU32();
    void* pArrayInfo = nullptr;
    if (nArrayInfo != 0) {
        pArrayInfo = getAllocator()->memAlloc(sizeof(Info) * nArrayInfo, 16u);
        for (u32 i = 0; i < nArrayInfo; i++) {
            Info* pInfo = new (static_cast<Info*>(pArrayInfo) + i) Info();
            pInfo->load(r);
        }
    }
    mpArrayInfo = static_cast<Info*>(pArrayInfo);
    mArrayInfoNum = nArrayInfo;
    return true;
}

bool rStageList::save(MtStream& out) {
    MtDataWriter w(out, 4096, 4096);
    w.writeU32(0x746c73u);
    w.writeU32(DATA_VERSION);
    w.writeU32(mArrayInfoNum);
    for (u32 i = 0; i < mArrayInfoNum; i++) {
        Info* pInfo = &mpArrayInfo[i];
        pInfo->save(w);
    }
    return true;
}

bool rStageList::isLobby(s32 stgNo) const {
    u32 t0 = getNum();
    unsigned int i3 = 0;
    if (t0 != 0) {
        do {
            const Info* pInfo = getInfo(i3);
            if (pInfo != nullptr) {
                if (pInfo->mStageNo == static_cast<unsigned int>(stgNo)) {
                    return pInfo->mType == 1;
                }
            }
            i3 += 1u;
        } while (i3 < t0);
    }
    return false;
}

rStageList::Info* rStageList::searchInfo(s32 stgNo) const {
    const u32 numOfStages = getNum();
    Info* v2_0;
    if (numOfStages == 0) {
        v2_0 = nullptr;
    } else {
        for (unsigned int i0_2 = 0;;) {
            Info* t0 = getInfo(i0_2);
            if (t0 != nullptr) {
                if (t0->mStageNo == static_cast<unsigned int>(stgNo)) {
                    v2_0 = t0;
                    break;
                }
            }
            if ((i0_2 + 1u) < numOfStages) {
                i0_2 += 1u;
            } else {
                v2_0 = nullptr;
                break;
            }
        }
    }
    return v2_0;
}

bool rStageList::isField(s32 stgNo) const {
    u32 t0 = getNum();
    unsigned int i3 = 0;
    if (t0 != 0) {
        do {
            const Info* pInfo = getInfo(i3);
            if (pInfo != nullptr) {
                if (pInfo->mStageNo == static_cast<unsigned int>(stgNo)) {
                    return pInfo->mType == 2;
                }
            }
            i3 += 1u;
        } while (i3 < t0);
    }
    return false;
}

u32 rStageList::getStageType(s32 stgNo) const {
    u32 v0_10 = getNum();
    u32 v3_11;
    if (v0_10 == 0) {
        v3_11 = 4;
    } else {
        for (unsigned int i0_3 = 0;;) {
            Info* t0 = getInfo(i0_3);
            if (t0 != nullptr) {
                if (t0->mStageNo == static_cast<unsigned int>(stgNo)) {
                    v3_11 = t0->mType;
                    return v3_11;
                }
            }
            if ((i0_3 + 1u) < v0_10) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_11 = 4;
    }
    return v3_11;
}

u32 rStageList::getStageMsgId(s32 stgNo) const {
    u32 v0_9 = getNum();
    u32 v3_0;
    if (v0_9 == 0) {
        v3_0 = 0;
    } else {
        for (unsigned int i0_2 = 0;;) {
            Info* t0 = getInfo(i0_2);
            if (t0 != nullptr) {
                if (t0->mStageNo == static_cast<unsigned int>(stgNo)) {
                    v3_0 = t0->mMessageId;
                    return v3_0;
                }
            }
            if ((i0_2 + 1u) < v0_9) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
        v3_0 = 0;
    }
    return v3_0;
}

u32 rStageList::getVersion(s32 stgNo) const {
    u32 v0_10 = getNum();
    u32 v3_11;
    if (v0_10 == 0) {
        v3_11 = 39168;
    } else {
        for (unsigned int i0_3 = 0;;) {
            Info* t0 = getInfo(i0_3);
            if (t0 != nullptr) {
                if (t0->mStageNo == static_cast<unsigned int>(stgNo)) {
                    v3_11 = t0->mVersion;
                    return v3_11;
                }
            }
            if ((i0_3 + 1u) < v0_10) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_11 = 39168;
    }
    return v3_11;
}

const MtDTI& rStageList::getDTI() const {
    return rStageList::DTI;
}

MT_CTSTR rStageList::getExt() const {
    return "slt";
}

rStageList::Info* rStageList::getInfo(u32 index) const {
    if (index < getNum()) {
        return &mpArrayInfo[index];
    } else {
        return nullptr;
    }
}

u32 rStageList::getNum() const {
    return mArrayInfoNum;
}

const MtDTI& rStageList::Info::getDTI() const {
    return rStageList::Info::DTI;
}

inline rStageList::Info::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageList::Info::MyDTI rStageList::Info::DTI("rStageList::Info", &::MtObject::DTI, 32ul, 0u, 0u);

inline rStageList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageList::MyDTI rStageList::DTI("rStageList", &::cResource::DTI, 128ul, 0u, 0u);

