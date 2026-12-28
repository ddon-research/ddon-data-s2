// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cPrimTexHandleManager.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cPrimObj.h"
#include "nPrim.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cPrimTexHandleManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrimTexHandleManager::MyDTI cPrimTexHandleManager::DTI("cPrimTexHandleManager", &::cPrimObj::DTI, 24ul, 0u, 0u);

MtObject* cPrimTexHandleManager::MyDTI::newInstance() const {
    return new (16u) cPrimTexHandleManager(1025u);
}

void* cPrimTexHandleManager::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cPrimTexHandleManager::DTI)->memAlloc(sz, align, cPrimTexHandleManager::DTI.mID);
}

cPrimTexHandleManager::cPrimTexHandleManager(u32 max_tex) {
    mpTexture = nullptr;
    mTextureMax = max_tex;
    mUsedTex = 0;
    mpTexture = static_cast<nPrim::Texture*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(sizeof(nPrim::Texture) * mTextureMax, 16u, DTI.getID()));
    if (mpTexture == nullptr) {
        mTextureMax = 0;
    } else {
        mpTexture[0] = nPrim::Texture();
        mUsedTex = 1;
    }
}

cPrimTexHandleManager::~cPrimTexHandleManager() {
    if (mpTexture == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cPrimTexHandleManager::DTI)->memFree(static_cast<void*>(mpTexture));
    mpTexture = nullptr;
}

MtUI* cPrimTexHandleManager::createUI(MtProperty& prop) {
    return nullptr;
}

void cPrimTexHandleManager::createProperty(MtPropertyList& prop_list) {
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTextureMax", &mTextureMax, 3u, 0u);
}

const MtDTI& cPrimTexHandleManager::getDTI() const {
    return cPrimTexHandleManager::DTI;
}

