// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rAI.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtString.h"
#include "cAIObject.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rAI::getDTI() const {
    return rAI::DTI;
}

rAI::~rAI() {
    // Approximate from the ELF
    TaskPerformanceInfo* * v3_5;
    if (mpTaskPerformanceInfoList == nullptr) {
        mTaskPerformanceInfoNum = 0;
        mpTaskPerformanceInfoList = nullptr;
        return;
    } else {
        if (mTaskPerformanceInfoNum == 0) {
            v3_5 = mpTaskPerformanceInfoList;
        } else {
            u32 v0_0 = mTaskPerformanceInfoNum;
            unsigned int i0_3 = 0;
            TaskPerformanceInfo* * v0_5 = mpTaskPerformanceInfoList;
            u32 v1_0;
            TaskPerformanceInfo* * v2_5;
            for (;;) {
                if (v0_5[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete v0_5[i0_3];
                    v1_0 = mTaskPerformanceInfoNum;
                }
                v2_5 = mpTaskPerformanceInfoList;
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                    v0_5 = v2_5;
                } else {
                    break;
                }
            }
            if (v2_5 == nullptr) {
                mTaskPerformanceInfoNum = 0;
                mpTaskPerformanceInfoList = nullptr;
                return;
            } else {
                v3_5 = v2_5;
            }
        }
    }
    ::operator delete[](static_cast<void*>(v3_5));
    mTaskPerformanceInfoNum = 0;
    mpTaskPerformanceInfoList = nullptr;
}

MT_CTSTR rAI::getExt() const {
    return "ais";
}

bool rAI::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

void rAI::clear() {
    TaskPerformanceInfo* * v3_5;
    if (mpTaskPerformanceInfoList == nullptr) {
        mTaskPerformanceInfoNum = 0;
        mpTaskPerformanceInfoList = nullptr;
        return;
    } else {
        if (mTaskPerformanceInfoNum == 0) {
            v3_5 = mpTaskPerformanceInfoList;
        } else {
            u32 v0_1 = mTaskPerformanceInfoNum;
            unsigned int i0_3 = 0;
            TaskPerformanceInfo* * v0_5 = mpTaskPerformanceInfoList;
            u32 v1_1;
            TaskPerformanceInfo* * v1_4;
            for (;;) {
                if (v0_5[i0_3] == nullptr) {
                    v1_1 = v0_1;
                    v1_4 = v0_5;
                } else {
                    delete v0_5[i0_3];
                    v1_1 = mTaskPerformanceInfoNum;
                    v1_4 = mpTaskPerformanceInfoList;
                }
                if ((i0_3 + 1u) < v1_1) {
                    v0_1 = v1_1;
                    i0_3 += 1u;
                    v0_5 = v1_4;
                } else {
                    break;
                }
            }
            if (v1_4 == nullptr) {
                mTaskPerformanceInfoNum = 0;
                mpTaskPerformanceInfoList = nullptr;
                return;
            } else {
                v3_5 = v1_4;
            }
        }
    }
    ::operator delete[](static_cast<void*>(v3_5));
    mTaskPerformanceInfoNum = 0;
    mpTaskPerformanceInfoList = nullptr;
}

void rAI::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTaskPerformanceIndicator", &mTaskPerformanceIndicator, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTaskPerformanceInfoList", reinterpret_cast<MT_MFUNC>(&::rAI::getTaskPerformanceInfo), reinterpret_cast<MT_MFUNC>(&::rAI::setTaskPerformanceInfo), 1184u, reinterpret_cast<MT_MFUNC>(&::rAI::getTaskPerformanceInfoNum), reinterpret_cast<MT_MFUNC>(&::rAI::setTaskPerformanceInfoNum));
}

rAI::TaskPerformanceInfo* rAI::getTaskPerformanceInfo(u32 index) {
    if (mpTaskPerformanceInfoList != nullptr) {
        if (index < mTaskPerformanceInfoNum) {
            return mpTaskPerformanceInfoList[index];
        }
    }
    return nullptr;
}

static auto ddon_emit_0x01bd8f40 __attribute__((used)) = &rAI::getTaskPerformanceInfoNum;

void rAI::setTaskPerformanceInfo(rAI::TaskPerformanceInfo* pInfo, u32 index) {
    if (mpTaskPerformanceInfoList == nullptr) {
        return;
    }
    if (index < mTaskPerformanceInfoNum) {
        mpTaskPerformanceInfoList[index] = pInfo;
    }
}

void rAI::setTaskPerformanceInfoNum(u32 num) {
    TaskPerformanceInfo* * v3_5;
    if (mpTaskPerformanceInfoList == nullptr) {
        goto region_1bd8fae;
    } else {
        if (mTaskPerformanceInfoNum == 0) {
            v3_5 = mpTaskPerformanceInfoList;
        } else {
            u32 v0_1 = mTaskPerformanceInfoNum;
            unsigned int i0_3 = 0;
            TaskPerformanceInfo* * v0_5 = mpTaskPerformanceInfoList;
            u32 v1_1;
            TaskPerformanceInfo* * v1_4;
            for (;;) {
                if (v0_5[i0_3] == nullptr) {
                    v1_1 = v0_1;
                    v1_4 = v0_5;
                } else {
                    delete v0_5[i0_3];
                    v1_1 = mTaskPerformanceInfoNum;
                    v1_4 = mpTaskPerformanceInfoList;
                }
                if ((i0_3 + 1u) < v1_1) {
                    v0_1 = v1_1;
                    i0_3 += 1u;
                    v0_5 = v1_4;
                } else {
                    break;
                }
            }
            if (v1_4 == nullptr) {
                goto region_1bd8fae;
            } else {
                v3_5 = v1_4;
            }
        }
    }
    ::operator delete[](static_cast<void*>(v3_5));
    region_1bd8fae:;
    mTaskPerformanceInfoNum = 0;
    mpTaskPerformanceInfoList = nullptr;
    if (num != 0) {
        void* t0 = ::operator new[](static_cast<size_t>(num) * 8);
        mpTaskPerformanceInfoList = static_cast<TaskPerformanceInfo* *>(t0);
        mTaskPerformanceInfoNum = num;
        memset(t0, 0, static_cast<size_t>(num) * 8);
    }
}

inline rAI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAI::MyDTI rAI::DTI("rAI", &::cResource::DTI, 136ul, 0u, 0u);

MtObject* rAI::MyDTI::newInstance() const {
    return new (16u) rAI;
}

const MtDTI& rAI::TaskPerformanceInfo::getDTI() const {
    return rAI::TaskPerformanceInfo::DTI;
}

__attribute__((noinline)) rAI::TaskPerformanceInfo::~TaskPerformanceInfo() {
    DDON_STUB("rAI::TaskPerformanceInfo::~TaskPerformanceInfo")
    /* stub */
}

void rAI::TaskPerformanceInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDTIName", &mDTIName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPerformanceIndicator", &mPerformanceIndicator, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAllowTime", &mAllowTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOverloadManageType", &mOverloadManageType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpLODList", reinterpret_cast<MT_MFUNC>(&::rAI::TaskPerformanceInfo::getLOD), reinterpret_cast<MT_MFUNC>(&::rAI::TaskPerformanceInfo::setLOD), 160u, reinterpret_cast<MT_MFUNC>(&::rAI::TaskPerformanceInfo::getLODNum), reinterpret_cast<MT_MFUNC>(&::rAI::TaskPerformanceInfo::setLODNum));
}

rAI::TaskPerformanceInfo::LOD* rAI::TaskPerformanceInfo::getLOD(u32 level) {
    if (mpLODList != nullptr) {
        if (level < mLODNum) {
            return mpLODList[level];
        }
    }
    return nullptr;
}

void rAI::TaskPerformanceInfo::setLOD(rAI::TaskPerformanceInfo::LOD* pLod, u32 level) {
    if (mpLODList == nullptr) {
        return;
    }
    if (level < mLODNum) {
        mpLODList[level] = pLod;
    }
}

static auto ddon_emit_0x01bd9010 __attribute__((used)) = &rAI::TaskPerformanceInfo::getLODNum;

void rAI::TaskPerformanceInfo::setLODNum(u32 num) {
    LOD* * v3_5;
    if (mpLODList == nullptr) {
        goto region_1bd907e;
    } else {
        if (mLODNum == 0) {
            v3_5 = mpLODList;
        } else {
            u32 v0_1 = mLODNum;
            unsigned int i0_3 = 0;
            LOD* * v0_5 = mpLODList;
            u32 v1_1;
            LOD* * v1_4;
            for (;;) {
                if (v0_5[i0_3] == nullptr) {
                    v1_1 = v0_1;
                    v1_4 = v0_5;
                } else {
                    delete v0_5[i0_3];
                    v1_1 = mLODNum;
                    v1_4 = mpLODList;
                }
                if ((i0_3 + 1u) < v1_1) {
                    v0_1 = v1_1;
                    i0_3 += 1u;
                    v0_5 = v1_4;
                } else {
                    break;
                }
            }
            if (v1_4 == nullptr) {
                goto region_1bd907e;
            } else {
                v3_5 = v1_4;
            }
        }
    }
    ::operator delete[](static_cast<void*>(v3_5));
    region_1bd907e:;
    mLODNum = 0;
    mpLODList = nullptr;
    if (num != 0) {
        void* t0 = ::operator new[](static_cast<size_t>(num) * 8);
        mpLODList = static_cast<LOD* *>(t0);
        mLODNum = num;
        memset(t0, 0, static_cast<size_t>(num) * 8);
    }
}

inline rAI::TaskPerformanceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAI::TaskPerformanceInfo::MyDTI rAI::TaskPerformanceInfo::DTI("rAI::TaskPerformanceInfo", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* rAI::TaskPerformanceInfo::MyDTI::newInstance() const {
    return new (16u) rAI::TaskPerformanceInfo;
}

const MtDTI& rAI::TaskPerformanceInfo::LOD::getDTI() const {
    return rAI::TaskPerformanceInfo::LOD::DTI;
}

void rAI::TaskPerformanceInfo::LOD::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnablePerformanceManage", &mEnablePerformanceManage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPerformanceIndicator", &mPerformanceIndicator, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOverloadManageType", &mOverloadManageType, 0u, 0u);
}

inline rAI::TaskPerformanceInfo::LOD::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAI::TaskPerformanceInfo::LOD::MyDTI rAI::TaskPerformanceInfo::LOD::DTI("rAI::TaskPerformanceInfo::LOD", &::MtObject::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* rAI::TaskPerformanceInfo::LOD::MyDTI::newInstance() const {
    DDON_STUB("rAI::TaskPerformanceInfo::LOD::MyDTI::newInstance")
    return nullptr;
}

