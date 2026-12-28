// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSynchroEffect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cUnit.h"
#include "nDrawMaterial.h"
#include "rModel.h"
#include "sEffect.h"
#include "uAdhesion.h"
#include "uBaseModel.h"
#include "uGrassWind.h"
#include "uModelEx.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uSynchroModel::MyDTI::newInstance() const {
    return new (16u) uSynchroModel;
}

void* uSynchroModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroModel::DTI)->memAlloc(sz, align, uSynchroModel::DTI.mID);
}

uSynchroModel::uSynchroModel(cUnit* pParent) {
    mSynchronization.init(pParent);
    mTransparencyParam.setTransparency(1.0f);
    mSymmetryFlag = false;
}

void uSynchroModel::move() {
}

void uSynchroModel::moveAfter() {
    if (mSynchronization.isRelation()) {
        mSynchronization.updateDraw(static_cast<cUnit*>(this));
        this->uBaseModel::move();
        this->uBaseModel::moveAfter();
    } else {
        kill();
    }
}

void uSynchroModel::draw(cDraw* pDraw) {
    if (pDraw->mContext.view <= 7u) {
        mTransparency = mTransparencyParam.mTransparency[pDraw->mContext.view];
    } else {
        mTransparency = mTransparencyParam.mTransparency[0];
    }
    this->uBaseModel::draw(pDraw);
}

void uSynchroModel::update(u32 DrawMode, u32 DrawView, const cEffectTransparency& Param) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4536) = (DrawView * 0x10000u) | static_cast<unsigned short>(DrawMode);
    mTransparencyParam.mTransparency[0] = Param.mTransparency[0];
    mTransparencyParam.mTransparency[1] = Param.mTransparency[1];
    mTransparencyParam.mTransparency[2] = Param.mTransparency[2];
    mTransparencyParam.mTransparency[3] = Param.mTransparency[3];
    mTransparencyParam.mTransparency[4] = Param.mTransparency[4];
    mTransparencyParam.mTransparency[5] = Param.mTransparency[5];
    mTransparencyParam.mTransparency[6] = Param.mTransparency[6];
    mTransparencyParam.mTransparency[7] = Param.mTransparency[7];
}

void uSynchroModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    if (mSymmetryFlag) {
        uModelSymmetry::drawModel(pdraw, pmod, pmaterials, cpos, basecullmask, shadow_cullmask);
    } else {
        uBaseModel::drawModel(pdraw, pmod, pmaterials, cpos, basecullmask, shadow_cullmask);
    }
}

MtObject* uSynchroGrassWindPoint::MyDTI::newInstance() const {
    return new (16u) uSynchroGrassWindPoint;
}

void* uSynchroGrassWindPoint::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroGrassWindPoint::DTI)->memAlloc(sz, align, uSynchroGrassWindPoint::DTI.mID);
}

void uSynchroGrassWindPoint::move() {
}

void uSynchroGrassWindPoint::moveAfter() {
    if (mSynchronization.isRelation()) {
        this->uGrassWindPoint::move();
        this->uGrassWindPoint::moveAfter();
    } else {
        kill();
    }
}

MtObject* uSynchroGrassWindDirection::MyDTI::newInstance() const {
    return new (16u) uSynchroGrassWindDirection;
}

void* uSynchroGrassWindDirection::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroGrassWindDirection::DTI)->memAlloc(sz, align, uSynchroGrassWindDirection::DTI.mID);
}

void uSynchroGrassWindDirection::move() {
}

void uSynchroGrassWindDirection::moveAfter() {
    if (mSynchronization.isRelation()) {
        this->uGrassWindDirection::move();
    } else {
        kill();
    }
}

MtObject* uSynchroGrassWindLine::MyDTI::newInstance() const {
    return new (16u) uSynchroGrassWindLine;
}

void* uSynchroGrassWindLine::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroGrassWindLine::DTI)->memAlloc(sz, align, uSynchroGrassWindLine::DTI.mID);
}

void uSynchroGrassWindLine::move() {
}

void uSynchroGrassWindLine::moveAfter() {
    if (mSynchronization.isRelation()) {
        this->uGrassWindLine::move();
        this->uGrassWindLine::moveAfter();
    } else {
        kill();
    }
}

MtObject* uSynchroAdhesion::MyDTI::newInstance() const {
    return new (16u) uSynchroAdhesion;
}

void* uSynchroAdhesion::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroAdhesion::DTI)->memAlloc(sz, align, uSynchroAdhesion::DTI.mID);
}

uSynchroAdhesion::uSynchroAdhesion(cUnit* pParent, bool LimitFlag) {
    mSynchronization.init(pParent);
    mTransparencyParam.setTransparency(1.0f);
    mLimitFlag = LimitFlag;
    if (mLimitFlag) {
        sEffect::getInstance()->addAdhesionLimitCount();
    }
}

uSynchroAdhesion::~uSynchroAdhesion() {
    if (!mLimitFlag) {
        return;
    }
    (sEffect::mpInstance)->sEffect::subtractAdhesionLimitCount();
}

void uSynchroAdhesion::draw(cDraw* pdraw) {
    if (mpAdhesionTriangleList == nullptr) {
        return;
    }
    if (pdraw->mContext.view <= 7u) {
        drawTriangleProjection(pdraw, static_cast<int>(mTransparencyParam.mTransparency[pdraw->mContext.view] * 256.0f));
    } else {
        drawTriangleProjection(pdraw, static_cast<int>(mTransparencyParam.mTransparency[0] * 256.0f));
    }
}

void uSynchroAdhesion::moveAfter() {
    if (mSynchronization.isRelation()) {
        mSynchronization.updateDraw(static_cast<cUnit*>(this));
    } else {
        kill();
    }
}

void uSynchroAdhesion::update(cUnit* pParent) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 184) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParent) + 16)) & 0x3FF0000u) | (pParent->mDrawMode & 65519u);
}

void uSynchroAdhesion::setTransparency(const cEffectTransparency& Param) {
    mTransparencyParam.mTransparency[0] = Param.mTransparency[0];
    mTransparencyParam.mTransparency[1] = Param.mTransparency[1];
    mTransparencyParam.mTransparency[2] = Param.mTransparency[2];
    mTransparencyParam.mTransparency[3] = Param.mTransparency[3];
    mTransparencyParam.mTransparency[4] = Param.mTransparency[4];
    mTransparencyParam.mTransparency[5] = Param.mTransparency[5];
    mTransparencyParam.mTransparency[6] = Param.mTransparency[6];
    mTransparencyParam.mTransparency[7] = Param.mTransparency[7];
}

const MtDTI& uSynchroGrassWindPoint::getDTI() const {
    return uSynchroGrassWindPoint::DTI;
}

const MtDTI& uSynchroGrassWindDirection::getDTI() const {
    return uSynchroGrassWindDirection::DTI;
}

const MtDTI& uSynchroGrassWindLine::getDTI() const {
    return uSynchroGrassWindLine::DTI;
}

const MtDTI& uSynchroModel::getDTI() const {
    return uSynchroModel::DTI;
}

const MtDTI& uSynchroAdhesion::getDTI() const {
    return uSynchroAdhesion::DTI;
}

inline uSynchroModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroModel::MyDTI uSynchroModel::DTI("uSynchroModel", &::uModelSymmetry::DTI, 4688ul, 0u, 2u);

inline uSynchroGrassWindPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroGrassWindPoint::MyDTI uSynchroGrassWindPoint::DTI("uSynchroGrassWindPoint", &::uGrassWindPoint::DTI, 4400ul, 0u, 2u);

inline uSynchroGrassWindDirection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroGrassWindDirection::MyDTI uSynchroGrassWindDirection::DTI("uSynchroGrassWindDirection", &::uGrassWindDirection::DTI, 4288ul, 0u, 2u);

inline uSynchroGrassWindLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroGrassWindLine::MyDTI uSynchroGrassWindLine::DTI("uSynchroGrassWindLine", &::uGrassWindLine::DTI, 4256ul, 0u, 2u);

inline uSynchroAdhesion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroAdhesion::MyDTI uSynchroAdhesion::DTI("uSynchroAdhesion", &::uAdhesion::DTI, 336ul, 0u, 2u);

inline uSynchroAdhesion::uSynchroAdhesion() {
    mLimitFlag = true;
    sEffect::getInstance()->addAdhesionLimitCount();
}

inline uSynchroModel::uSynchroModel() {
    mSymmetryFlag = false;
}

