// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cAISvOpenField.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cAI.h"
#include "cAIService.h"
#include "cAISvPathFinding.h"
#include "cGridCollision.h"
#include "cResource.h"
#include "rAIPathConsecutive.h"
#include "rAIWayPoint.h"
#include "rArchive.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAISvOpenField::getDTI() const {
    return cAISvOpenField::DTI;
}

__attribute__((noinline)) cAISvOpenField::~cAISvOpenField() {
    DDON_STUB("cAISvOpenField::~cAISvOpenField")
    /* stub */
}

void cAISvOpenField::reset() {
}

__attribute__((weak)) void cAISvOpenField::move() {
    DDON_STUB("cAISvOpenField::move")
    /* stub */
}

void cAISvOpenField::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Division", reinterpret_cast<MT_MFUNC>(&::cAISvOpenField::getDivision), reinterpret_cast<MT_MFUNC>(&::cAISvOpenField::setDivision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* cAISvOpenField::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

void cAISvOpenField::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute) {
    mWorldOffset.x = offset.x + mWorldOffset.x;
    mWorldOffset.y = offset.y + mWorldOffset.y;
    mWorldOffset.z = offset.z + mWorldOffset.z;
}

void cAISvOpenField::setDivision(u32 n) {
    // Approximate from the ELF
    mDivision = n;
    if (mNumberOfTotalDiv != 0) {
        for (unsigned int i0_0 = 0;;) {
            PLACEMENT* t0 = mpPlace;
            t0[i0_0].mPlace = 0;
            t0[i0_0].mNumberOfLink = 0;
            t0[i0_0].mpPath = nullptr;
            t0[i0_0].mpLink = nullptr;
            if ((i0_0 + 1u) < mNumberOfTotalDiv) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
    }
    createLinkBuffer();
}

static auto ddon_emit_0x01b6baf0 __attribute__((used)) = &cAISvOpenField::getDivision;

__attribute__((weak)) cAIGraph::Node* cAISvOpenField::getNode(const MtVector3& pos, bool f, bool intersect) {
    DDON_STUB("cAISvOpenField::getNode")
    return nullptr;
}

__attribute__((weak)) MtAABB cAISvOpenField::getAABBAll() {
    DDON_STUB("cAISvOpenField::getAABBAll")
    __builtin_unreachable();
}

bool cAISvOpenField::isConsistency(u32 place) {
    if (mNumberOfTotalDiv != 0) {
        u32 i = 0;
        PLACEMENT* p3 = mpPlace;
        do {
            if (p3->mPlace == place) {
                return true;
            }
            i += 1u;
            p3 += static_cast<int>(1);
        } while (i < mNumberOfTotalDiv);
    }
    return false;
}

void cAISvOpenField::evContinue() {
    // Approximate from the ELF
    u32 v3_0;
    if (mConnect) {
        u32 v2_0;
        if (mNumberOfTotalDiv != 0) {
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                u32 frame52 = 0;
                ConnectCore(i0_3, frame52, false);
                v1_0 = mNumberOfTotalDiv;
                if ((i0_3 + 1u) < v1_0) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v2_0 = v1_0;
        } else {
            v2_0 = 0;
        }
        mConnect = false;
        v3_0 = v2_0;
    } else {
        v3_0 = mNumberOfTotalDiv;
    }
    if (v3_0 != 0) {
        PLACEMENT* p4_1 = mpPlace;
        for (unsigned int i4_2 = 0;;) {
            p4_1->mPlace = 0;
            p4_1->mpPath = nullptr;
            if ((i4_2 + 1u) < v3_0) {
                p4_1 += 1;
                i4_2 += 1u;
            } else {
                break;
            }
        }
        mPrevGrid = -1;
        if (v3_0 != 0) {
            for (unsigned int i6_3 = 0;;) {
                mpWay[i6_3].removeWayPoint();
                if ((i6_3 + 1u) < mNumberOfTotalDiv) {
                    i6_3 += 1u;
                } else {
                    break;
                }
            }
        }
    } else {
        mPrevGrid = -1;
    }
    mPause = false;
    mReloadCount = mReloadCount + 1u;
}

__attribute__((weak)) rAIWayPoint* cAISvOpenField::getWayPoint(u32 index, bool f) {
    DDON_STUB("cAISvOpenField::getWayPoint")
    return nullptr;
}

__attribute__((weak)) rArchive* cAISvOpenField::getWayPointArc(u32 index, bool f) {
    DDON_STUB("cAISvOpenField::getWayPointArc")
    return nullptr;
}

__attribute__((weak)) void cAISvOpenField::createLinkBuffer() {
    DDON_STUB("cAISvOpenField::createLinkBuffer")
    /* stub */
}

void cAISvOpenField::ConnectCore(u32 index, u32& NumberOfLink, bool enable) {
    // Approximate from the ELF
    cAISvWayPathFinding* pWay0 = mpPlace[index].mpPath;
    if (pWay0 != nullptr) {
        if (pWay0->mPointEnable) {
            if (mpPlace[index].mPlace >= mpField->mNumberOfResource) {
            } else {
                if (mpField->mpNumberOfConnect[mpPlace[index].mPlace] != 0) {
                    u32 i = 0;
                    unsigned int i1_9;
                    unsigned int v1_10;
                    unsigned int v2_10;
                    unsigned int i4_8;
                    unsigned int v4_9;
                    unsigned int v5_8;
                    for (;;) {
                        MtObject* v1_8 = pWay0->mpGraph->mpNode[i].mpCurrent;
                        cAISvPathFinding::Node* pCurrent = static_cast<cAISvPathFinding::Node*>(v1_8);
                        if (pCurrent->mNumberOfExpData != 0) {
                            if (!enable) {
                                i4_8 = 0;
                                v4_9 = pCurrent->mNumberOfExpData;
                                for (;;) {
                                    s32 t4 = ConnectWayPoint(index, *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_8) + 56)) + (static_cast<unsigned long>(i4_8) * 4)) + 2));
                                    if (t4 > -1) {
                                        if (t4 >= static_cast<int>(mNumberOfTotalDiv)) {
                                            v5_8 = v4_9;
                                        } else {
                                            cAIGraph::Link* t5 = mpPlace[index].mpLink;
                                            u32 t6 = NumberOfLink;
                                            t5[t6].mpCurrent = nullptr;
                                            t5[t6].mCost = 0.0f;
                                            NumberOfLink = t6 + 1u;
                                            pWay0->mpGraph->remove(&pWay0->mpGraph->mpNode[i], &t5[t6]);
                                            v5_8 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_8) + 48);
                                        }
                                    } else {
                                        v5_8 = v4_9;
                                    }
                                    if ((i4_8 + 1u) < v5_8) {
                                        i4_8 += 1u;
                                        v4_9 = v5_8;
                                    } else {
                                        break;
                                    }
                                }
                            } else {
                                i1_9 = 0;
                                v1_10 = pCurrent->mNumberOfExpData;
                                for (;;) {
                                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_8) + 56)) + (static_cast<unsigned long>(i1_9) * 4)) + 0);
                                    s32 t1 = ConnectWayPoint(index, (t0 >> 16) & 255u);
                                    if (t1 > -1) {
                                        if (t1 >= static_cast<int>(mNumberOfTotalDiv)) {
                                            v2_10 = v1_10;
                                        } else {
                                            if (mpPlace[t1].mpPath->mpGraph != nullptr) {
                                                if (static_cast<unsigned short>(t0) < mpPlace[t1].mpPath->mpGraph->mNumberOfNode) {
                                                    cAIGraph::Link* t2 = mpPlace[index].mpLink;
                                                    u32 t3 = NumberOfLink;
                                                    t2[t3].mpCurrent = &mpPlace[t1].mpPath->mpGraph->mpNode[static_cast<unsigned short>(t0)];
                                                    t2[t3].mCost = 1.0f;
                                                    NumberOfLink = t3 + 1u;
                                                    pWay0->mpGraph->insert(&pWay0->mpGraph->mpNode[i], &t2[t3]);
                                                    v2_10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_8) + 48);
                                                } else {
                                                    cAIGraph::Link* t2 = mpPlace[index].mpLink;
                                                    u32 t3 = NumberOfLink;
                                                    t2[t3].mpCurrent = nullptr;
                                                    t2[t3].mCost = 1.0f;
                                                    NumberOfLink = t3 + 1u;
                                                    pWay0->mpGraph->insert(&pWay0->mpGraph->mpNode[i], &t2[t3]);
                                                    v2_10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_8) + 48);
                                                }
                                            } else {
                                                cAIGraph::Link* t2 = mpPlace[index].mpLink;
                                                u32 t3 = NumberOfLink;
                                                t2[t3].mpCurrent = nullptr;
                                                t2[t3].mCost = 1.0f;
                                                NumberOfLink = t3 + 1u;
                                                pWay0->mpGraph->insert(&pWay0->mpGraph->mpNode[i], &t2[t3]);
                                                v2_10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_8) + 48);
                                            }
                                        }
                                    } else {
                                        v2_10 = v1_10;
                                    }
                                    if ((i1_9 + 1u) < v2_10) {
                                        i1_9 += 1u;
                                        v1_10 = v2_10;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (mpField->mpNumberOfConnect[mpPlace[index].mPlace] != (i + 1u)) {
                            i = i + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

s32 cAISvOpenField::ConnectWayPoint(u32 index, u32 shift) {
    switch (shift) {
        case 0:
        {
            if (index >= mNumberOfDiv) {
                if ((index % mNumberOfDiv) != 0) {
                    return static_cast<s32>((index - mNumberOfDiv) - 1u);
                } else {
                    return -1;
                }
            } else {
                return -1;
            }
            break;
        }
        case 1:
        {
            return static_cast<s32>((index < mNumberOfDiv) ? 0xFFFFFFFFu : (index - mNumberOfDiv));
        }
        case 2:
        {
            if (index >= mNumberOfDiv) {
                return static_cast<s32>(((index % mNumberOfDiv) == (mNumberOfDiv - 1u)) ? 0xFFFFFFFFu : ((index - mNumberOfDiv) + 1u));
            } else {
                return -1;
            }
            break;
        }
        case 3:
        {
            return static_cast<s32>((index - 1u) | (((index % mNumberOfDiv) <= 0u) ? 0xFFFFFFFFu : 0u));
        }
        case 5:
        {
            return static_cast<s32>(((index % mNumberOfDiv) == (mNumberOfDiv - 1u)) ? 0xFFFFFFFFu : (index + 1u));
        }
        case 6:
        {
            if (index < (mNumberOfTotalDiv - mNumberOfDiv)) {
                if ((index % mNumberOfDiv) != 0) {
                    return static_cast<s32>((index + mNumberOfDiv) - 1u);
                } else {
                    return -1;
                }
            } else {
                return -1;
            }
            break;
        }
        case 7:
        {
            return static_cast<s32>((index < (mNumberOfTotalDiv - mNumberOfDiv)) ? (index + mNumberOfDiv) : 0xFFFFFFFFu);
        }
        case 8:
        {
            if (index < (mNumberOfTotalDiv - mNumberOfDiv)) {
                if ((index % mNumberOfDiv) != (mNumberOfDiv - 1u)) {
                    return static_cast<s32>((index + mNumberOfDiv) + 1u);
                } else {
                    return -1;
                }
            } else {
                return -1;
            }
            break;
        }
        default:
        {
            return 0;
        }
    }
}

void cAISvOpenField::ShiftCore(u32 shift, u32 index) {
    u32 v0_0;
    PLACEMENT* p0_1;
    unsigned int i0_2;
    switch (shift) {
        case 0:
        {
            ShiftLeftBottom(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 1:
        {
            ShiftLeft(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 2:
        {
            ShiftLeftTop(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 3:
        {
            ShiftBottom(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 5:
        {
            ShiftTop(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 6:
        {
            ShiftRightBottom(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 7:
        {
            ShiftRight(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        case 8:
        {
            ShiftRightTop(shift);
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
        default:
        {
            v0_0 = mNumberOfTotalDiv;
            if (v0_0 == 0) {
                return;
            } else {
                p0_1 = mpPlace;
                i0_2 = 0;
            }
            break;
        }
    }
    for (;;) {
        if (p0_1->mpPath->mpGraph != nullptr) {
            p0_1->mpPath->mpGraph->mData = i0_2 | (p0_1->mPlace * 256);
        }
        if ((i0_2 + 1u) < v0_0) {
            p0_1 += 1;
            i0_2 += 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) void cAISvOpenField::ShiftRight(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftRight")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftLeft(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftLeft")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftTop(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftTop")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftBottom(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftBottom")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftRightTop(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftRightTop")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftRightBottom(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftRightBottom")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftLeftTop(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftLeftTop")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::ShiftLeftBottom(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftLeftBottom")
    /* stub */
}

__attribute__((weak)) void cAISvOpenField::LoadCore(u32 shift, u32 index) {
    DDON_STUB("cAISvOpenField::LoadCore")
    /* stub */
}

__attribute__((weak)) u32 cAISvOpenField::BaseRevision(u32 index) {
    DDON_STUB("cAISvOpenField::BaseRevision")
    return {};
}

inline cAISvOpenField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvOpenField::MyDTI cAISvOpenField::DTI("cAISvOpenField", &::cAIService::DTI, 544ul, 0u, 0u);

MtObject* cAISvOpenField::MyDTI::newInstance() const {
    return new (16u) cAISvOpenField;
}

