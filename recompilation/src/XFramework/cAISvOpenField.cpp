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

inline cAISvOpenField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvOpenField::MyDTI cAISvOpenField::DTI("cAISvOpenField", &::cAIService::DTI, 544ul, 0u, 0u);

MtObject* cAISvOpenField::MyDTI::newInstance() const {
    return new (16u) cAISvOpenField;
}

cAISvOpenField::~cAISvOpenField() {
    if (mpWay != nullptr) {
        delete[] mpWay;
    }
    if (mpPlace != nullptr) {
        for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
            if (mpPlace[i].mpLink != nullptr) {
                delete[] mpPlace[i].mpLink;
            }
        }
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpPlace);
    }
    if (mpWayRes != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpWayRes);
    }
    if (mpWayArchive != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpWayArchive);
    }
    if (mpField != nullptr) {
        mpField->release();
        mpField = nullptr;
    }
}

void cAISvOpenField::reset() {
}

__attribute__((weak)) void cAISvOpenField::move() {
    DDON_STUB("cAISvOpenField::move")
    /* stub */
}

u32 cAISvOpenField::BaseRevision(u32 index) {
    u32 gridx = mpField->mNumberOfX;
    u32 gridz = mpField->mNumberOfZ;
    u32 xx = (gridz - mAdd) * gridx;
    u32 sub = index % gridx;
    if (sub >= mAdd && sub < gridx - mAdd && index >= mAdd * gridx && index < xx) {
        return index;
    }
    if (sub < mAdd && index / gridx < mAdd) {
        index = mAdd * gridx + mAdd;
    } else if (sub < mAdd && index / gridx > gridx - mAdd) {
        index = (gridx - 1 - mAdd) * gridx + mAdd;
    } else if (sub >= gridx - mAdd && index < mAdd * gridx) {
        index = (mAdd + 1) * gridx - (mAdd + 1);
    } else if (sub >= gridx - mAdd && index >= xx) {
        index = xx + ~mAdd;
    } else {
        if (sub < mAdd) {
            index = index - sub + mAdd;
        }
        if (sub >= gridx - mAdd) {
            index = index + (gridx - 1 - sub) - mAdd;
        }
        if (index < mAdd * gridx) {
            index += (mAdd - index / gridx) * gridx;
        }
        if (index >= xx) {
            index -= (mAdd + 1 - gridz + index / gridx) * gridx;
        }
    }
    return index;
}

rArchive* cAISvOpenField::getWayPointArc(u32 index, bool f) {
    if (!mpField) {
        return nullptr;
    }
    MT_CHAR path[128] = {};
    if (mpField->mArray == 0) {
        u32 figure = 0;
        index += mpField->mStartX;
        u32 n = index;
        if (n == 0) {
            figure = 1;
        } else {
            while (n != 0) {
                n /= 10;
                figure++;
            }
        }
        MT_CHAR fig[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figure; i++) {
            fig[i] = '0';
        }
        MT_CTSTR str0 = mpField->mFieldName0;
        MT_CTSTR str1 = mpField->mFieldName1;
        snprintf(path, 128, "%s%s%d%s", str0, fig, index, str1);
    } else {
        u32 z = index / mpField->mNumberOfX;
        u32 x = index % mpField->mNumberOfX;
        x += mpField->mStartX;
        z += mpField->mStartZ;
        u32 figurez = 0;
        u32 n = z;
        if (n == 0) {
            figurez = 1;
        } else {
            while (n != 0) {
                n /= 10;
                figurez++;
            }
        }
        u32 figurex = 0;
        n = x;
        if (n == 0) {
            figurex = 1;
        } else {
            while (n != 0) {
                n /= 10;
                figurex++;
            }
        }
        MT_CHAR figz[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figurez; i++) {
            figz[i] = '0';
        }
        MT_CHAR figx[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figurex; i++) {
            figx[i] = '0';
        }
        MT_CTSTR arcPath = mArchivePath;
        MT_CTSTR str0 = mpField->mFieldName0;
        str0 = strrchr(str0, '\\');
        MT_CTSTR str1 = mpField->mFieldName1;
        MT_CTSTR str2 = mpField->mFieldName2;
        snprintf(path, 128, "%s\\%s%s%d%s%s%d%s", arcPath, str0, figz, z, str1, figx, x, str2);
    }
    if (f) {
        return static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, path, sResource::MODE_BLOCKING));
    }
    return static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, path, sResource::MODE_ASYNC));
}

rAIWayPoint* cAISvOpenField::getWayPoint(u32 index, bool f) {
    if (!mpField) {
        return nullptr;
    }
    MT_CHAR path[128] = {};
    if (mpField->mArray == 0) {
        u32 figure = 0;
        u32 n = index + mpField->mStartX;
        if (n == 0) {
            figure = 1;
        } else {
            u32 i = n;
            while (i != 0) {
                i /= 10;
                figure++;
            }
        }
        MT_CHAR fig[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figure; i++) {
            fig[i] = '0';
        }
        MT_CTSTR str0 = mpField->mFieldName0;
        MT_CTSTR str1 = mpField->mFieldName1;
        snprintf(path, 128, "%s%s%d%s", str0, fig, n, str1);
    } else {
        u32 z = index / mpField->mNumberOfX + mpField->mStartZ;
        u32 x = index % mpField->mNumberOfX + mpField->mStartX;
        u32 figurez = 0;
        u32 n = z;
        if (n == 0) {
            figurez = 1;
        } else {
            while (n != 0) {
                n /= 10;
                figurez++;
            }
        }
        u32 figurex = 0;
        n = x;
        if (n == 0) {
            figurex = 1;
        } else {
            while (n != 0) {
                n /= 10;
                figurex++;
            }
        }
        MT_CHAR figz[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figurez; i++) {
            figz[i] = '0';
        }
        MT_CHAR figx[8] = {};
        for (u32 i = 0; i < mpField->mFigure - figurex; i++) {
            figx[i] = '0';
        }
        MT_CTSTR str0 = mpField->mFieldName0;
        MT_CTSTR str1 = mpField->mFieldName1;
        MT_CTSTR str2 = mpField->mFieldName2;
        snprintf(path, 128, "%s%s%d%s%s%d%s", str0, figz, z, str1, figx, x, str2);
    }
    if (f) {
        return static_cast<rAIWayPoint*>(sResource::getInstance()->create(rAIWayPoint::DTI, path, sResource::MODE_BLOCKING));
    }
    return static_cast<rAIWayPoint*>(sResource::getInstance()->create(rAIWayPoint::DTI, path, sResource::MODE_ASYNC));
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

void cAISvOpenField::evContinue() {
    if (mConnect) {
        disConnect();
    }
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        mpPlace[i].mPlace = 0;
        mpPlace[i].mpPath = nullptr;
    }
    mPrevGrid = -1;
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        mpWay[i].removeWayPoint();
    }
    mPause = false;
    mReloadCount++;
}

void cAISvOpenField::LoadCore(u32 shift, u32 index) {
    u32 x = mpField->mNumberOfX;
    
    switch (shift) {
    case CON_LEFT_BOTTOM: {
        mNumberOfResource = mNumberOfDiv + mAdd * 2;
        s32 linex = 0;
        for (u32 i = 0; i < mNumberOfResource; i++) {
            u32 id;
            if (i < mNumberOfDiv) {
                id = index - mAdd * x - mAdd + i;
            } else {
                linex++;
                s32 linez = mAdd - linex;
                if (linez != 0) {
                    id = index - linez * x - mAdd;
                } else {
                    id = index - linex;
                }
            }
            if (mEnableArchive) {
                mpWayArchive[i] = getWayPointArc(id, false);
            } else {
                mpWayRes[i] = getWayPoint(id, false);
            }
        }
        break;
    }
    case CON_CENTER_BOTTOM: {
        mNumberOfResource = mNumberOfDiv;
        u32 id = index - mAdd * x - mAdd;
        if (mEnableArchive) {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayArchive[i] = getWayPointArc(id + i * x, false);
            }
        } else {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayRes[i] = getWayPoint(id + i * x, false);
            }
        }
        break;
    }
    case CON_RIGHT_BOTTOM: {
        mNumberOfResource = mNumberOfDiv + mAdd * 2;
        s32 linex = 0;
        for (u32 i = 0; i < mNumberOfResource; i++) {
            u32 id = 0;
            if (i >= mNumberOfDiv - 1) {
                id = index + mAdd * (x - 1) + (i - (mNumberOfDiv - 1));
            } else {
                s32 linez = mAdd - linex;
                if (linez != 0) {
                    id = index - linez * x - mAdd;
                } else {
                    id = index - mAdd;
                }
                linex++;
            }
            if (mEnableArchive) {
                mpWayArchive[i] = getWayPointArc(id, false);
            } else {
                mpWayRes[i] = getWayPoint(id, false);
            }
        }
        break;
    }
    case CON_LEFT: {
        mNumberOfResource = mNumberOfDiv;
        u32 id = index - mAdd * x - mAdd;
        if (mEnableArchive) {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayArchive[i] = getWayPointArc(id + i, false);
            }
        } else {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayRes[i] = getWayPoint(id + i, false);
            }
        }
        break;
    }
    case CON_RIGHT: {
        mNumberOfResource = mNumberOfDiv;
        u32 id = index + mAdd * (x - 1);
        if (mEnableArchive) {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayArchive[i] = getWayPointArc(id + i, false);
            }
        } else {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayRes[i] = getWayPoint(id + i, false);
            }
        }
        break;
    }
    case CON_LEFT_TOP: {
        mNumberOfResource = mNumberOfDiv + mAdd * 2;
        s32 linex = 0;
        for (u32 i = 0; i < mNumberOfResource; i++) {
            u32 id;
            if (i < mNumberOfDiv) {
                id = index - mAdd * x - mAdd + i;
            } else {
                linex++;
                s32 linez = mAdd - linex;
                if (linez != 0) {
                    id = index - linez * x + mAdd;
                } else {
                    id = index + linex;
                }
            }
            if (mEnableArchive) {
                mpWayArchive[i] = getWayPointArc(id, false);
            } else {
                mpWayRes[i] = getWayPoint(id, false);
            }
        }
        break;
    }
    case CON_CENTER_TOP: {
        mNumberOfResource = mNumberOfDiv;
        u32 id = index - mAdd * x + mAdd;
        if (mEnableArchive) {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayArchive[i] = getWayPointArc(id + i * x, false);
            }
        } else {
            for (s32 i = 0; i < mNumberOfResource; i++) {
                mpWayRes[i] = getWayPoint(id + i * x, false);
            }
        }
        break;
    }
    case CON_RIGHT_TOP: {
        mNumberOfResource = mNumberOfDiv + mAdd * 2;
        s32 linex = 0;
        for (u32 i = 0; i < mNumberOfResource; i++) {
            u32 id;
            if (i >= mNumberOfDiv - 1) {
                id = index + mAdd * (x - 1) + (i - (mNumberOfDiv - 1));
            } else {
                s32 linez = mAdd - linex;
                if (linez != 0) {
                    id = index - linez * x + mAdd;
                } else {
                    id = index + mAdd;
                }
                linex++;
            }
            if (mEnableArchive) {
                mpWayArchive[i] = getWayPointArc(id, false);
            } else {
                mpWayRes[i] = getWayPoint(id, false);
            }
        }
        break;
    }
    default:
        break;
    }
}

void cAISvOpenField::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Division", reinterpret_cast<MT_MFUNC>(&::cAISvOpenField::getDivision), reinterpret_cast<MT_MFUNC>(&::cAISvOpenField::setDivision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b6baf0 __attribute__((used)) = &cAISvOpenField::getDivision;

void cAISvOpenField::setDivision(u32 n) {
    mDivision = n;
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        mpPlace[i].init();
    }
    createLinkBuffer();
}

MtUI* cAISvOpenField::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

void cAISvOpenField::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute) {
    mWorldOffset.x = offset.x + mWorldOffset.x;
    mWorldOffset.y = offset.y + mWorldOffset.y;
    mWorldOffset.z = offset.z + mWorldOffset.z;
}

cAIGraph::Node* cAISvOpenField::getNode(const MtVector3& pos, bool f, bool intersect) {
    cAIGraph::Node* pNode = nullptr;
    f32 length = 3.4028235e38f;
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        if (mpPlace[i].mpPath != nullptr) {
            if (mpPlace[i].mpPath->isWayPoint()) {
                if (intersect) {
                    MtAABB aabb = mpPlace[i].mpPath->getRegion();
                    if (!(aabb.minpos.x > pos.x || aabb.minpos.z > pos.z || pos.x > aabb.maxpos.x || pos.z > aabb.maxpos.z || aabb.minpos.y > pos.y || pos.y > aabb.maxpos.y)) {
                        cAIGraph::Node* pTemp = mpPlace[i].mpPath->getNode(false, pos, f);
                        if (pNode != nullptr) {
                            if (pTemp != nullptr) {
                                f32 l = (pos - static_cast<cAISvPathFinding::Node*>(pTemp->mpCurrent)->mPos).lengthSq();
                                if (length > l) {
                                    length = l;
                                    pNode = pTemp;
                                }
                            }
                        } else if (pTemp != nullptr) {
                            length = (pos - static_cast<cAISvPathFinding::Node*>(pTemp->mpCurrent)->mPos).lengthSq();
                            pNode = pTemp;
                        }
                    }
                } else {
                    cAIGraph::Node* pTemp = mpPlace[i].mpPath->getNode(false, pos, f);
                    if (pNode != nullptr) {
                        if (pTemp != nullptr) {
                            f32 l = (pos - static_cast<cAISvPathFinding::Node*>(pTemp->mpCurrent)->mPos).lengthSq();
                            if (length > l) {
                                length = l;
                                pNode = pTemp;
                            }
                        }
                    } else if (pTemp != nullptr) {
                        length = (pos - static_cast<cAISvPathFinding::Node*>(pTemp->mpCurrent)->mPos).lengthSq();
                        pNode = pTemp;
                    }
                }
            }
        }
    }
    return pNode;
}

MtAABB cAISvOpenField::getAABBAll() {
    MtAABB region = MtAABB::Empty;
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        if (mpPlace[i].mpPath != nullptr && mpPlace[i].mpPath->isWayPoint()) {
            MtAABB aabb = mpPlace[i].mpPath->getRegion();
            region.maxpos = region.maxpos.maximize(aabb.maxpos);
            region.minpos = region.minpos.minimize(aabb.minpos);
        }
    }
    return region;
}

void cAISvOpenField::createLinkBuffer() {
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        u32 s = i % mNumberOfDiv;
        if (i < mNumberOfDiv || i >= mNumberOfTotalDiv - mNumberOfDiv || s == 0 || s == mNumberOfDiv - 1) {
            if (i < mNumberOfDiv && (s == 0 || s == mNumberOfDiv - 1)) {
                mpPlace[i].mNumberOfLink = mDivision * 10 - 5;
            } else if (i >= mNumberOfTotalDiv - mNumberOfDiv && (s == 0 || s == mNumberOfDiv - 1)) {
                mpPlace[i].mNumberOfLink = mDivision * 10 - 5;
            } else {
                mpPlace[i].mNumberOfLink = mDivision * 15 - 8;
            }
        } else {
            mpPlace[i].mNumberOfLink = mDivision * 20 - 12;
        }
        if (mpPlace[i].mpLink != nullptr) {
            delete[] mpPlace[i].mpLink;
        }
        mpPlace[i].mpLink = new cAIGraph::Link[mpPlace[i].mNumberOfLink];
    }
}

void cAISvOpenField::ConnectCore(u32 index, u32& NumberOfLink, bool enable) {
    cAISvWayPathFinding* pWay0 = mpPlace[index].mpPath;
    if (pWay0 != nullptr && pWay0->mPointEnable) {
        u32 NumberOfConnectPoint = 0;
        if (mpField->mNumberOfResource > mpPlace[index].mPlace) {
            NumberOfConnectPoint = mpField->mpNumberOfConnect[mpPlace[index].mPlace];
        }
        for (u32 i = 0; i < NumberOfConnectPoint; i++) {
            cAIGraph::Node* pNode0 = &pWay0->mpGraph->mpNode[i];
            cAISvPathFinding::Node* pCurrent = static_cast<cAISvPathFinding::Node*>(pNode0->mpCurrent);
            for (u32 j = 0; j < pCurrent->mNumberOfExpData; j++) {
                u32 data = pCurrent->mpExpData[j];
                u32 connect = data & 0xffff;
                u32 shift = (data >> 16) & 0xff;
                s32 place = ConnectWayPoint(index, shift);
                if (place >= 0 && place < static_cast<s32>(mNumberOfTotalDiv)) {
                    cAISvWayPathFinding* pWay1 = mpPlace[place].mpPath;
                    if (enable) {
                        cAIGraph::Node* pNode1 = nullptr;
                        if (pWay1->mpGraph != nullptr && pWay1->mpGraph->mNumberOfNode > connect) {
                            pNode1 = &pWay1->mpGraph->mpNode[connect];
                        }
                        mpPlace[index].mpLink[NumberOfLink].mpCurrent = pNode1;
                        mpPlace[index].mpLink[NumberOfLink].mCost = 1.0f;
                        cAIGraph::Link* link = &mpPlace[index].mpLink[NumberOfLink++];
                        pWay0->mpGraph->insert(pNode0, link);
                    } else {
                        mpPlace[index].mpLink[NumberOfLink].mpCurrent = nullptr;
                        mpPlace[index].mpLink[NumberOfLink].mCost = 0.0f;
                        cAIGraph::Link* link = &mpPlace[index].mpLink[NumberOfLink++];
                        pWay0->mpGraph->remove(pNode0, link);
                    }
                }
            }
        }
    }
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

void cAISvOpenField::ShiftLeftBottom(u32 index) {
    u32 num = mNumberOfDiv + mAdd * 2;
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[num];
    for (u32 i = 0; i < num; i++) {
        if (i <= mNumberOfDiv - 2) {
            ptemp[i] = mpPlace[(i + 1) * mNumberOfDiv - 1].mpPath;
        } else {
            u32 id = mNumberOfTotalDiv - mNumberOfDiv * 2 + 1 + i;
            ptemp[i] = mpPlace[id].mpPath;
        }
    }
    for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
        if (i >= static_cast<s32>(mNumberOfTotalDiv - mNumberOfDiv) || static_cast<u32>(i) % mNumberOfDiv == mNumberOfDiv - 1) {
            continue;
        }
        u32 id = i + mNumberOfDiv + 1;
        mpPlace[id].mpPath = mpPlace[i].mpPath;
        mpPlace[id].mPlace = mpPlace[i].mPlace;
    }
    for (s32 i = num - 1; i >= 0; i--) {
        if (i <= static_cast<s32>(mNumberOfDiv - 2)) {
            u32 id = (i + 1) * mNumberOfDiv;
            mpPlace[id].mpPath = ptemp[i];
        } else {
            u32 id = num - 1 - i;
            mpPlace[id].mpPath = ptemp[i];
        }
    }
    if (mEnableArchive) {
        for (u32 i = 0; i < mNumberOfResource; i++) {
            if (i < mNumberOfDiv) {
                if (mpWayArchive[i]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i]->getResource(0));
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace -= mpField->mNumberOfX + 1;
            } else {
                u32 id = (i + 1 - mNumberOfDiv) * mNumberOfDiv;
                if (mpWayArchive[i]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i]->getResource(0));
                    mpPlace[id].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace -= mpField->mNumberOfX + 1;
            }
        }
    } else {
        for (u32 i = 0; i < mNumberOfResource; i++) {
            if (i < mNumberOfDiv) {
                if (mpWayRes[i]) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[i]);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace -= mpField->mNumberOfX + 1;
            } else {
                u32 id = (i + 1 - mNumberOfDiv) * mNumberOfDiv;
                if (mpWayRes[i]) {
                    mpPlace[id].mpPath->setWayPoint(mpWayRes[i]);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace -= mpField->mNumberOfX + 1;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftBottom(u32 index) {
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[mNumberOfDiv];
    s32 n = 0;
    for (u32 i = 0; i < mNumberOfDiv; i++) {
        ptemp[static_cast<s32>(mNumberOfDiv) - 1 - static_cast<s32>(i)] = mpPlace[(i + 1) * mNumberOfDiv - 1].mpPath;
    }
    s32 nr = mNumberOfResource - 1;
    if (mEnableArchive) {
        for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
            if (i % mNumberOfDiv) {
                mpPlace[i].mpPath = mpPlace[i - 1].mpPath;
                mpPlace[i].mPlace = mpPlace[i - 1].mPlace;
            } else {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayArchive[nr]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[nr]->getResource(0));
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr--;
                mpPlace[i].mPlace--;
            }
        }
    } else {
        for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
            if (i % mNumberOfDiv) {
                mpPlace[i].mpPath = mpPlace[i - 1].mpPath;
                mpPlace[i].mPlace = mpPlace[i - 1].mPlace;
            } else {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayRes[nr]) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[nr]);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr--;
                mpPlace[i].mPlace--;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftRightBottom(u32 index) {
    u32 num = mAdd * 2 + mNumberOfDiv;
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[num];
    for (u32 i = 0; i < num; i++) {
        if (i < mNumberOfDiv) {
            ptemp[i] = mpPlace[i].mpPath;
        } else {
            u32 id = (i + 1 - mNumberOfDiv) * mNumberOfDiv + mNumberOfDiv - 1;
            ptemp[i] = mpPlace[id].mpPath;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(mNumberOfTotalDiv); i++) {
        if (i >= static_cast<s32>(mNumberOfDiv) && i % mNumberOfDiv != mNumberOfDiv - 1) {
            u32 id = i - mNumberOfDiv + 1;
            mpPlace[id].mpPath = mpPlace[i].mpPath;
            mpPlace[id].mPlace = mpPlace[i].mPlace;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(num); i++) {
        if (i < static_cast<s32>(mNumberOfDiv - 1)) {
            u32 id = i * mNumberOfDiv;
            mpPlace[id].mpPath = ptemp[i];
        } else {
            u32 id = mNumberOfTotalDiv - (mNumberOfDiv - 1) * 2 + i - 1;
            mpPlace[id].mpPath = ptemp[i];
        }
    }
    if (mEnableArchive) {
        for (u32 i = 1; i - 1 < mNumberOfResource; i++) {
            if (i - 1 < mNumberOfDiv - 1) {
                u32 id = (i - 1) * mNumberOfDiv;
                if (mpWayArchive[i - 1]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i - 1]->getResource(0));
                    mpPlace[id].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace += mpField->mNumberOfX - 1;
            } else {
                u32 id = mNumberOfTotalDiv - mNumberOfDiv * 2 + i;
                if (mpWayArchive[i - 1]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i - 1]->getResource(0));
                    mpPlace[id].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace += mpField->mNumberOfX - 1;
            }
        }
    } else {
        for (u32 i = 1; i - 1 < mNumberOfResource; i++) {
            if (i - 1 < mNumberOfDiv - 1) {
                u32 id = (i - 1) * mNumberOfDiv;
                if (mpWayRes[i - 1]) {
                    mpPlace[id].mpPath->setWayPoint(mpWayRes[i - 1]);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace += mpField->mNumberOfX - 1;
            } else {
                u32 id = mNumberOfTotalDiv - mNumberOfDiv * 2 + i;
                if (mpWayRes[i - 1]) {
                    mpPlace[id].mpPath->setWayPoint(mpWayRes[i - 1]);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace += mpField->mNumberOfX - 1;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftLeft(u32 index) {
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[mNumberOfDiv];
    s32 n = mNumberOfDiv - 1;
    u32 add = (mNumberOfDiv - 1) * mNumberOfDiv;
    for (u32 i = 0; i < mNumberOfDiv; i++) {
        ptemp[n--] = mpPlace[add + i].mpPath;
    }
    n = 0;
    s32 nr = mNumberOfResource - 1;
    if (mEnableArchive) {
        for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
            if (i < static_cast<s32>(mNumberOfDiv)) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayArchive[nr]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[nr]->getResource(0));
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr--;
                mpPlace[i].mPlace -= mpField->mNumberOfX;
            } else {
                mpPlace[i].mpPath = mpPlace[i - mNumberOfDiv].mpPath;
                mpPlace[i].mPlace = mpPlace[i - mNumberOfDiv].mPlace;
            }
        }
    } else {
        for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
            if (i < static_cast<s32>(mNumberOfDiv)) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayRes[nr]) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[nr]);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr--;
                mpPlace[i].mPlace -= mpField->mNumberOfX;
            } else {
                mpPlace[i].mpPath = mpPlace[i - mNumberOfDiv].mpPath;
                mpPlace[i].mPlace = mpPlace[i - mNumberOfDiv].mPlace;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftRight(u32 index) {
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[mNumberOfDiv];
    for (u32 i = 0; i < mNumberOfDiv; i++) {
        ptemp[i] = mpPlace[i].mpPath;
    }
    u32 n = 0;
    s32 nr = 0;
    if (mEnableArchive) {
        for (s32 i = 0; i < static_cast<s32>(mNumberOfTotalDiv); i++) {
            if (i >= static_cast<s32>(mNumberOfTotalDiv - mNumberOfDiv)) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayArchive[nr] != nullptr) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[nr]->getResource(0));
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr++;
                mpPlace[i].mPlace += mpField->mNumberOfX;
            } else {
                mpPlace[i].mpPath = mpPlace[i + mNumberOfDiv].mpPath;
                mpPlace[i].mPlace = mpPlace[i + mNumberOfDiv].mPlace;
            }
        }
    } else {
        for (s32 i = 0; i < static_cast<s32>(mNumberOfTotalDiv); i++) {
            if (i >= static_cast<s32>(mNumberOfTotalDiv - mNumberOfDiv)) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayRes[nr] != nullptr) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[nr]);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                nr++;
                mpPlace[i].mPlace += mpField->mNumberOfX;
            } else {
                mpPlace[i].mpPath = mpPlace[i + mNumberOfDiv].mpPath;
                mpPlace[i].mPlace = mpPlace[i + mNumberOfDiv].mPlace;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftLeftTop(u32 index) {
    u32 num = mNumberOfDiv + mAdd * 2;
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[num];
    for (u32 i = 0; i < num; i++) {
        if (i <= mNumberOfDiv - 2) {
            ptemp[i] = mpPlace[i * mNumberOfDiv].mpPath;
        } else {
            u32 id = i + 1 + (mNumberOfTotalDiv - mNumberOfDiv - mNumberOfDiv);
            ptemp[i] = mpPlace[id].mpPath;
        }
    }
    for (s32 i = mNumberOfTotalDiv - 1; i >= 0; i--) {
        if (static_cast<s32>(mNumberOfTotalDiv - mNumberOfDiv) > i && i % mNumberOfDiv != 0) {
            u32 id = i + mNumberOfDiv - 1;
            mpPlace[id].mpPath = mpPlace[i].mpPath;
            mpPlace[id].mPlace = mpPlace[i].mPlace;
        }
    }
    for (s32 i = num - 1; i >= 0; i--) {
        if (i <= static_cast<s32>(mNumberOfDiv - 2)) {
            u32 id = (i + 2) * mNumberOfDiv - 1;
            mpPlace[id].mpPath = ptemp[i];
        } else {
            u32 id = num - 1 - i;
            mpPlace[id].mpPath = ptemp[i];
        }
    }
    if (mEnableArchive) {
        for (u32 i = 0; i < mNumberOfResource; i++) {
            if (i < mNumberOfDiv) {
                if (mpWayArchive[i]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i]->getResource(0));
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace -= mpField->mNumberOfX + 0xffff;
            } else {
                u32 id = (i - mNumberOfDiv + 2) * mNumberOfDiv - 1;
                if (mpWayArchive[i]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[i]->getResource(0));
                    mpPlace[id].mpPath->setWayPoint(pWay);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace -= mpField->mNumberOfX + 0xffff;
            }
        }
    } else {
        for (u32 i = 0; i < mNumberOfResource; i++) {
            if (i < mNumberOfDiv) {
                if (mpWayRes[i]) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[i]);
                } else {
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace += 1 - mpField->mNumberOfX;
            } else {
                u32 id = (i - mNumberOfDiv + 2) * mNumberOfDiv - 1;
                if (mpWayRes[i]) {
                    mpPlace[id].mpPath->setWayPoint(mpWayRes[i]);
                } else {
                    mpPlace[id].mpPath->removeWayPoint();
                }
                mpPlace[id].mPlace += 1 - mpField->mNumberOfX;
            }
        }
    }
    delete[] ptemp;
}

void cAISvOpenField::ShiftTop(u32 index) {
    cAISvWayPathFinding** ptemp = new cAISvWayPathFinding*[mNumberOfDiv];
    for (u32 i = 0; i < mNumberOfDiv; i++) {
        ptemp[i] = mpPlace[i * mNumberOfDiv].mpPath;
    }
    u32 n = 0;
    s32 nr = 0;
    if (mEnableArchive) {
        for (s32 i = 0; i < static_cast<s32>(mNumberOfTotalDiv); i++) {
            if (i % mNumberOfDiv == mNumberOfDiv - 1) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayArchive[nr]) {
                    rAIWayPoint* pWay = static_cast<rAIWayPoint*>(mpWayArchive[nr]->getResource(0));
                    nr++;
                    mpPlace[i].mpPath->setWayPoint(pWay);
                } else {
                    nr++;
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace++;
            } else {
                mpPlace[i].mpPath = mpPlace[i + 1].mpPath;
                mpPlace[i].mPlace = mpPlace[i + 1].mPlace;
            }
        }
    } else {
        for (s32 i = 0; i < static_cast<s32>(mNumberOfTotalDiv); i++) {
            if (i % mNumberOfDiv == mNumberOfDiv - 1) {
                mpPlace[i].mpPath = ptemp[n++];
                if (mpWayRes[nr]) {
                    mpPlace[i].mpPath->setWayPoint(mpWayRes[nr++]);
                } else {
                    nr++;
                    mpPlace[i].mpPath->removeWayPoint();
                }
                mpPlace[i].mPlace++;
            } else {
                mpPlace[i].mpPath = mpPlace[i + 1].mpPath;
                mpPlace[i].mPlace = mpPlace[i + 1].mPlace;
            }
        }
    }
    delete[] ptemp;
}

__attribute__((weak)) void cAISvOpenField::ShiftRightTop(u32 index) {
    DDON_STUB("cAISvOpenField::ShiftRightTop")
    /* stub */
}

const MtDTI& cAISvOpenField::getDTI() const {
    return cAISvOpenField::DTI;
}

inline void cAISvOpenField::disConnect() {
    for (u32 i = 0; i < mNumberOfTotalDiv; i++) {
        u32 NumberOfLink = 0;
        ConnectCore(i, NumberOfLink, false);
    }
    mConnect = false;
}

