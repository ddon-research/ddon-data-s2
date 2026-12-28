// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sEnvMapManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sScene.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uResidingCallDraw.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sEnvMapManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEnvMapManager::MyDTI sEnvMapManager::DTI("sEnvMapManager", &::cSystem::DTI, 40ul, 0u, 0u);

sEnvMapManager* sEnvMapManager::mpInstance;

alignas(4) unsigned char sEnvMapManager_cManageEnvMapBase_maBlurVertex_bytes[480] __asm__("_ZN14sEnvMapManager17cManageEnvMapBase12maBlurVertexE") = {0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf};

inline sEnvMapManager::cManageEnvMapBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEnvMapManager::cManageEnvMapBase::MyDTI sEnvMapManager::cManageEnvMapBase::DTI("sEnvMapManager::cManageEnvMapBase", &::MtObject::DTI, 48ul, 0u, 1u);

inline sEnvMapManager::cManageEnvMapField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEnvMapManager::cManageEnvMapField::MyDTI sEnvMapManager::cManageEnvMapField::DTI("sEnvMapManager::cManageEnvMapField", &::sEnvMapManager::cManageEnvMapBase::DTI, 96ul, 0u, 0u);

MtObject* sEnvMapManager::MyDTI::newInstance() const {
    return new (16u) sEnvMapManager;
}

void* sEnvMapManager::operator new(size_t sz, u32 align) {
    return sEnvMapManager::getAllocator()->memAlloc(sz, align, sEnvMapManager::DTI.getID());
}

MtObject* sEnvMapManager::cManageEnvMapBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* sEnvMapManager::cManageEnvMapField::MyDTI::newInstance() const {
    return new (16u) cManageEnvMapField;
}

sEnvMapManager::cManageEnvMapBase::~cManageEnvMapBase() {
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    if (mpRtt == nullptr) {
        return;
    }
    mpRtt->release();
    mpRtt = nullptr;
}

void sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture(rRenderTargetTexture* prtt) {
    if (prtt == mpRtt) {
        return;
    }
    if (mpRtt != nullptr) {
        mpRtt->release();
        mpRtt = nullptr;
    }
    if (prtt != nullptr) {
        prtt->addRef();
    }
    mpRtt = prtt;
}

void sEnvMapManager::cManageEnvMapBase::setTexture(rTexture* ptex) {
    if (ptex == mpTexture) {
        return;
    }
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    if (ptex != nullptr) {
        ptex->addRef();
    }
    mpTexture = ptex;
}

void sEnvMapManager::cManageEnvMapBase::raiseDraw(MtObject* object, cDraw* pdraw) {
    sEnvMapManager::cManageEnvMapBase* penv = static_cast<sEnvMapManager::cManageEnvMapBase*>(object);
    penv->draw(pdraw);
}

void sEnvMapManager::cManageEnvMapField::draw(cDraw* pdraw) {
    if (isDraw) {
        return;
    }
    if (mpRtt == nullptr || mpTexture == nullptr) {
        return;
    }
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1);
    pdraw->beginBranch(nDraw::MODE_ENV, "SystemEnvCube");
    sScene::getInstance()->setToneMapState(pdraw);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(100);
    for (u32 face = 0; face < 6; face++) {
        if (mbInitialRendering && mUpdateState != 6 && face != mUpdateState) {
            continue;
        }
        nDraw::RenderTargetView* rtview = mpRtt->getHandle()->getRenderTargetView(face);
        pdraw->setRenderTarget(rtview, nullptr, 0, 0);
        pdraw->setViewport(MtRect(rtview->getWidth(), rtview->getHeight()));
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0xb5ada2ba, false);
        if (pct != nullptr) {
            pct->setScalarF(0xae805001, 0.0f);
            pct->setScalarF(0xae806001, mMapBlendFactor);
        }
        pdraw->endConstantBuffer(0xb5ada2ba);
        pct = pdraw->beginConstantBuffer(0x6e29b330, false);
        if (pct != nullptr) {
            pct->setVectorF(0xcc000c01, &mBlendColor.x);
            pct->setVectorF(0xcc004801, &mBaseBlendColor.x);
        }
        pdraw->endConstantBuffer(0x6e29b330);
        pdraw->setInputLayout(0x50217050, 0);
        pdraw->setTechnique(0xc5f1cb50, 1, 0);
        pdraw->setDepthStencilState(0xeab421b8, 0);
        pdraw->setRasterizerState(0x490b91c1);
        pdraw->setBlendState(0x4d2c8185, MtColor::White);
        pdraw->setTexture(0x05a3f339, mpTexture->getHandle());
        if (mpBlendTexture != nullptr) {
            pdraw->setTexture(0x8c5a13b0, mpBlendTexture->getHandle());
        } else {
            pdraw->setTexture(0x8c5a13b0, nullptr);
        }
        pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
        pdraw->beginDraw();
        void* pdbuf = pdraw->drawUP(4, sizeof(CUBIC_BLUR_VERTEX));
        if (pdbuf != nullptr) {
            memcpy(pdbuf, &maBlurVertex[face * 4], sizeof(CUBIC_BLUR_VERTEX) * 4);
        }
        pdraw->endDraw();
    }
    mbInitialRendering = false;
    pdraw->endBranch();
}

void sEnvMapManager::cManageEnvMapField::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMapBlendFactor", &mMapBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendColor", &mBlendColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseBlendColor", &mBaseBlendColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRtt", "resource", static_cast<void*>(&mpRtt), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexture", "resource", static_cast<void*>(&mpTexture), 0u, 0u);
}

MtUI* sEnvMapManager::cManageEnvMapField::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

sEnvMapManager::sEnvMapManager() {
    sEnvMapManager::mpInstance = this;
    for (u32 i = 0; i < ENVMAP_MAX_NUM; i++) {
        mapManagedEnvMap[i] = nullptr;
    }
    for (u32 i = 0; i < ENVMAP_MAX_NUM; i++) {
        sEnvMapManager::cManageEnvMapBase* penv = new (16u) sEnvMapManager::cManageEnvMapField();
        penv->raiseUnit();
        mapManagedEnvMap[i] = penv;
        penv->bCompulsory = true;
    }
}

sEnvMapManager::~sEnvMapManager() {
    if (mapManagedEnvMap[0] != nullptr) {
        delete mapManagedEnvMap[0];
    }
    if (mapManagedEnvMap[1] != nullptr) {
        delete mapManagedEnvMap[1];
    }
    sEnvMapManager::mpInstance = nullptr;
}

void sEnvMapManager::move() {
    const u32 UPDATE_INTERVAL = 3;
    static u32 lInterval = UPDATE_INTERVAL;
    static u32 lUpdateEnvMap = 0;
    --lInterval;
    for (u32 i = 0; i < 2; i++) {
        if (mapManagedEnvMap[i]->mLive != 0xceed) {
            mapManagedEnvMap[i]->raiseUnit();
        }
    }
    if (lInterval == 0) {
        lInterval = UPDATE_INTERVAL;
        mapManagedEnvMap[lUpdateEnvMap++]->bUpdate = true;
        if (lUpdateEnvMap >= 2) {
            lUpdateEnvMap = 0;
        }
    }
    for (u32 i = 0; i < 2; i++) {
        mapManagedEnvMap[i]->update();
    }
}

const MtDTI& sEnvMapManager::cManageEnvMapBase::getDTI() const {
    return sEnvMapManager::cManageEnvMapBase::DTI;
}

const MtDTI& sEnvMapManager::cManageEnvMapField::getDTI() const {
    return sEnvMapManager::cManageEnvMapField::DTI;
}

const MtDTI& sEnvMapManager::getDTI() const {
    return sEnvMapManager::DTI;
}

