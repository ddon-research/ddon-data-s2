// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sArea.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cArea.h"
#include "cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sArea* sArea::mpInstance;

MtObject* sArea::AreaInfo::MyDTI::newInstance() const {
    return new (16u) sArea::AreaInfo;
}

MtObject* sArea::MyDTI::newInstance() const {
    return new (16u) sArea;
}

sArea::sArea() {
    mpInstance = this;
    mAreaNum = 0;
    mAreaPt = 0;
    mpJumpArea = nullptr;
    memset(mpArea, 0, sizeof(mpArea));
    AreaInfo* pinfo = getAreaInfo(cArea::DTI);
    pinfo->mName = "AreaRoot";
    createAreaInfo(cArea::DTI);
}

sArea::AreaInfo* sArea::getAreaInfo(const MtDTI& dti) {
    for (u32 i = 0; i < mAreaNum; i++) {
        if (mAreaInfo[i].mpDTI == &dti) {
            return &mAreaInfo[i];
        }
    }
    AreaInfo* parea = &mAreaInfo[mAreaNum++];
    parea->mpDTI = &dti;
    return parea;
}

void sArea::createAreaInfo(const MtDTI& dti) {
    const MtDTI* pdti = dti.mpChild;
    while (pdti != nullptr) {
        if ((pdti->mAttr & MtDTI::ATTR_ABSTRACT) == 0) {
            AreaInfo* pinfo = getAreaInfo(*pdti);
            cArea* parea = static_cast<cArea*>(pdti->newInstance());
            pinfo->mpDTI = pdti;
            pinfo->mName = parea->getName();
            AreaInfo* pparent = getAreaInfo(parea->getParentType());
            AreaInfo* pbase = pparent->mpChild;
            if (pbase != nullptr) {
                while (pbase->mpNext != nullptr) {
                    pbase = pbase->mpNext;
                }
                pbase->mpNext = pinfo;
                pinfo->mpPrev = pbase;
                pinfo->mpParent = pbase->mpParent;
            } else {
                pparent->mpChild = pinfo;
                pinfo->mpParent = pparent;
            }
            delete parea;
        }
        createAreaInfo(*pdti);
        pdti = pdti->mpNext;
    }
}

sArea::~sArea() {
    for (s32 i = 7; i >= 0; i--) {
        if (mpArea[i] != nullptr) {
            mpArea[i]->final();
            delete mpArea[i];
            mpArea[i] = nullptr;
        }
    }
    mpInstance = nullptr;
}

void sArea::reload() {
    const MtDTI* plist[8];
    for (u32 i = 0; i < mAreaPt; i++) {
        plist[i] = &mpArea[i]->getDTI();
    }
    for (s32 i = static_cast<s32>(mAreaPt) - 1; i >= 0; i--) {
        mpArea[i]->final();
        if (mpArea[i] != nullptr) {
            delete mpArea[i];
        }
        mpArea[i] = nullptr;
    }
    for (u32 i = 0; i < mAreaPt; i++) {
        mpArea[i] = static_cast<cArea*>(plist[i]->newInstance());
        mpArea[i]->mAreaPt = i;
    }
}

void sArea::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpArea", reinterpret_cast<MT_MFUNC>(&::sArea::getArea), reinterpret_cast<MT_MFUNC>(&::sArea::setArea), 160u, reinterpret_cast<MT_MFUNC>(&::sArea::getAreaNum), reinterpret_cast<MT_MFUNC>(&::sArea::setAreaNum));
    s << MtProperty(static_cast<MtObject*>(this), "mAreaPt", &mAreaPt, 1u, 0u);
}

static auto ddon_emit_0x01b9e7a0 __attribute__((used)) = &sArea::getArea;

static auto ddon_emit_0x01b9e7b0 __attribute__((used)) = &sArea::setArea;

static auto ddon_emit_0x01b9e7c0 __attribute__((used)) = &sArea::getAreaNum;

void sArea::setAreaNum(u32) {
}

void sArea::reset() {
    for (s32 i = 7; i >= 0; i--) {
        if (mpArea[i] != nullptr) {
            mpArea[i]->final();
            delete mpArea[i];
            mpArea[i] = nullptr;
        }
    }
    mpJumpArea = nullptr;
    mAreaPt = 0;
}

void sArea::move() {
    s32 i = 0;
    cArea* v3_4;
    for (;;) {
        cArea* v1_0 = mpArea[i];
        if (v1_0 == nullptr) {
            break;
        }
        if (v1_0->mInit) {
            v3_4 = v1_0;
        } else {
            if (!v1_0->load()) {
                break;
            } else {
                mpArea[i]->init();
                mpArea[i]->mInit = true;
                v3_4 = mpArea[i];
            }
        }
        v3_4->move();
        if ((i + 1) <= 7) {
            i = i + 1;
        } else {
            break;
        }
    }
    const MtDTI* v5_4 = mpJumpArea;
    if (v5_4 != nullptr) {
        if (mAreaPt != 0) {
            if (!mpArea[mAreaPt - 1u]->mInit) {
                return;
            }
        }
    } else {
        return;
    }
    setupArea(v5_4);
    mpJumpArea = nullptr;
}

void sArea::setupArea(const MtDTI* pdti) {
    AreaInfo* pinfo = getAreaInfo(*pdti);
    AreaInfo* plist[8];
    s32 num = -1;
    AreaInfo* pi = pinfo;
    while (pi != nullptr) {
        num++;
        pi = pi->mpParent;
    }
    s32 n = num;
    pi = pinfo;
    for (; pi != nullptr; n--) {
        plist[n - 1] = pi;
        if (n == 1) {
            break;
        }
        pi = pi->mpParent;
    }
    s32 pt = 0;
    for (s32 i = 0; i < static_cast<s32>(mAreaPt) && i < num; i++) {
        if (mpArea[i]->getDTI() != *plist[i]->mpDTI) {
            break;
        }
        pt++;
    }
    if (pt != 0 && num == static_cast<s32>(mAreaPt) && pt == static_cast<s32>(mAreaPt)) {
        pt--;
    }
    for (s32 i = mAreaPt; i > pt; i--) {
        mpArea[i - 1]->final();
        delete mpArea[i - 1];
        mpArea[i - 1] = nullptr;
    }
    for (s32 i = pt; i < num; i++) {
        mpArea[i] = static_cast<cArea*>(plist[i]->mpDTI->newInstance());
        mpArea[i]->mAreaPt = i;
    }
    mAreaPt = num;
}

void sArea::jump(const MtDTI& dti) {
    mpJumpArea = &dti;
}

void sArea::addMenu(MtPropertyList& s, sArea::AreaInfo* pinfo) {
    if (pinfo != nullptr) {
        for (AreaInfo* p = pinfo->mpChild; p != nullptr; p = p->mpNext) {
            if (!p->mpDTI->isHide()) {
                if (p->mpChild != nullptr) {
                    addMenu(s, p);
                } else {
                    MtProperty prop;
                    prop.mName = p->mName;
                    prop.mType = MtProperty::TYPE_EVENT64;
                    prop.mAttr = MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE;
                    prop.mpOwner = this;
                    prop.mpGetter64 = reinterpret_cast<MT_MFUNC64>(&sArea::jump);
                    prop.mCount64 = reinterpret_cast<u64>(p->mpDTI);
                    s.add(prop);
                }
            }
        }
    }
}

void sArea::createMenu(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Reload", static_cast<MT_MFUNC>(&::sArea::reload), 0u);
    addMenu(s, &mAreaInfo[0]);
}

const MtDTI& sArea::getDTI() const {
    return sArea::DTI;
}

const MtDTI& sArea::AreaInfo::getDTI() const {
    return sArea::AreaInfo::DTI;
}

inline sArea::AreaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArea::AreaInfo::MyDTI sArea::AreaInfo::DTI("sArea::AreaInfo", &::MtObject::DTI, 56ul, 0u, 0u);

inline sArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArea::MyDTI sArea::DTI("sArea", &::cSystem::DTI, 28776ul, 0u, 0u);

inline void* sArea::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sArea::DTI)->memAlloc(sz, align, ::sArea::DTI.::MtDTI::mID);
}

