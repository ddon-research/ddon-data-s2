// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleNode.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleManager.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleNode::getDTI() const {
    return cParticleNode::DTI;
}

void* cParticleNode::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleNode::DTI)->memAlloc(sz, align, cParticleNode::DTI.mID);
}

cParticleNode::cParticleNode() {
    DDON_STUB("cParticleNode::cParticleNode")
    /* stub */
}

cParticleNode::~cParticleNode() {
}

__attribute__((weak)) bool cParticleNode::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cParticleNode::constructParam")
    return {};
}

__attribute__((weak)) void cParticleNode::initParam() {
    DDON_STUB("cParticleNode::initParam")
    /* stub */
}

__attribute__((weak)) void cParticleNode::resetParam() {
    DDON_STUB("cParticleNode::resetParam")
    /* stub */
}

__attribute__((weak)) void cParticleNode::restart() {
    DDON_STUB("cParticleNode::restart")
    /* stub */
}

__attribute__((weak)) void cParticleNode::finish(bool Mode) {
    DDON_STUB("cParticleNode::finish")
    /* stub */
}

void cParticleNode::setup() {
    this->cParticleManager::setup();
    mpOwner->setupNode(this);
    mStatus = mStatus | 0x10000u;
}

u32 cParticleNode::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleNode::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleNode::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextParticle(mParticleNum)) == nullptr) {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    } else {
        return true;
    }
}

__attribute__((weak)) void cParticleNode::updateWorldMatrix() {
    DDON_STUB("cParticleNode::updateWorldMatrix")
    /* stub */
}

__attribute__((weak)) void cParticleNode::applyWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cParticleNode::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) bool cParticleNode::move() {
    DDON_STUB("cParticleNode::move")
    return {};
}

void cParticleNode::updateConst() {
    updateWorldMatrix();
}

__attribute__((weak)) void cParticleNode::update() {
    DDON_STUB("cParticleNode::update")
    /* stub */
}

__attribute__((weak)) void cParticleNode::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleNode::draw")
    /* stub */
}

__attribute__((weak)) void cParticleNode::initParamCommon() {
    DDON_STUB("cParticleNode::initParamCommon")
    /* stub */
}

__attribute__((weak)) void cParticleNode::initCoreParticle() {
    DDON_STUB("cParticleNode::initCoreParticle")
    /* stub */
}

__attribute__((weak)) bool cParticleNode::moveCoreParticle() {
    DDON_STUB("cParticleNode::moveCoreParticle")
    return {};
}

__attribute__((weak)) void cParticleNode::drawGpuParticle(cDraw* pDraw, f32 Transparency, u32 ParticleNum) {
    DDON_STUB("cParticleNode::drawGpuParticle")
    /* stub */
}

inline cParticleNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleNode::MyDTI cParticleNode::DTI("cParticleNode", &::cParticleManager::DTI, 624ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleNode::MyDTI::newInstance() const {
    DDON_STUB("cParticleNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleNodeInfinite::getDTI() const {
    return cParticleNodeInfinite::DTI;
}

void* cParticleNodeInfinite::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleNodeInfinite::DTI)->memAlloc(sz, align, cParticleNodeInfinite::DTI.mID);
}

cParticleNodeInfinite::cParticleNodeInfinite() {
    DDON_STUB("cParticleNodeInfinite::cParticleNodeInfinite")
    /* stub */
}

cParticleNodeInfinite::~cParticleNodeInfinite() {
    // Approximate from the ELF
}

bool cParticleNodeInfinite::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    return this->cParticleNode::constructParam(pOwner, ListNo, ManagerNo);
}

__attribute__((weak)) void cParticleNodeInfinite::initParam() {
    DDON_STUB("cParticleNodeInfinite::initParam")
    /* stub */
}

__attribute__((weak)) void cParticleNodeInfinite::resetParam() {
    DDON_STUB("cParticleNodeInfinite::resetParam")
    /* stub */
}

__attribute__((weak)) void cParticleNodeInfinite::restart() {
    DDON_STUB("cParticleNodeInfinite::restart")
    /* stub */
}

u32 cParticleNodeInfinite::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleNodeInfinite::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleNodeInfinite::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextInfParticle(mParticleNum)) == nullptr) {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    } else {
        return true;
    }
}

__attribute__((weak)) bool cParticleNodeInfinite::move() {
    DDON_STUB("cParticleNodeInfinite::move")
    return {};
}

__attribute__((weak)) void cParticleNodeInfinite::update() {
    DDON_STUB("cParticleNodeInfinite::update")
    /* stub */
}

__attribute__((weak)) void cParticleNodeInfinite::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleNodeInfinite::draw")
    /* stub */
}

inline cParticleNodeInfinite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleNodeInfinite::MyDTI cParticleNodeInfinite::DTI("cParticleNodeInfinite", &::cParticleNode::DTI, 624ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleNodeInfinite::MyDTI::newInstance() const {
    DDON_STUB("cParticleNodeInfinite::MyDTI::newInstance")
    return nullptr;
}

