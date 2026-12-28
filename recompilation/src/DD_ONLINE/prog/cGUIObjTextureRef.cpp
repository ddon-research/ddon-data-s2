// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIObjTextureRef.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIObjTextureRef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjTextureRef::MyDTI cGUIObjTextureRef::DTI("cGUIObjTextureRef", &::cGUIObjTexture::DTI, 400ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIObjTextureRef::MyDTI::newInstance() const {
    DDON_STUB("cGUIObjTextureRef::MyDTI::newInstance")
    return nullptr;
}

cGUIObjTextureRef::~cGUIObjTextureRef() {
    if (mTexReplace.pTexture != nullptr) {
        mTexReplace.pTexture->release();
        mTexReplace.pTexture = nullptr;
    }
    if (mpTextureOrigin == nullptr) {
        return;
    }
    mpTexture = mpTextureOrigin;
}

void cGUIObjTextureRef::setReferenceTexture(rTexture* pTexture) {
    if (mpTexture != nullptr) {
        if (mpTextureOrigin == nullptr) {
            mpTextureOrigin = mpTexture;
            mTexReplace = *mpTexture;
            mTexReplace.pTexture = nullptr;
        }
        if (pTexture == nullptr) {
            if (mTexReplace.pTexture != nullptr) {
                mTexReplace.pTexture->release();
                mTexReplace.pTexture = nullptr;
            }
        } else {
            pTexture->addRef();
            if (mTexReplace.pTexture != nullptr) {
                mTexReplace.pTexture->release();
                mTexReplace.pTexture = nullptr;
            }
            mTexReplace.pTexture = pTexture;
            mTexReplace.invSize[0] = pTexture->getInvWidth();
            mTexReplace.invSize[1] = pTexture->getInvHeight();
            mTexReplace.l = 0;
            mTexReplace.t = 0;
            mTexReplace.r = pTexture->getWidth();
            mTexReplace.b = pTexture->getHeight();
            mTexReplace.clamp[0] = mTexReplace.invSize[0] * mTexReplace.l;
            mTexReplace.clamp[1] = mTexReplace.invSize[1] * mTexReplace.t;
            mTexReplace.clamp[2] = mTexReplace.invSize[0] * mTexReplace.r;
            mTexReplace.clamp[3] = mTexReplace.invSize[1] * mTexReplace.b;
        }
    }
}

void cGUIObjTextureRef::createProperty(MtPropertyList& s) {
    this->cGUIObjTexture::createProperty(s);
}

void cGUIObjTextureRef::draw(nGUI::Draw& drawObj) {
    if (mTexReplace.pTexture != nullptr) {
        if (mTexReplace.pTexture->isUsage()) {
            mpTexture = &mTexReplace;
        } else {
            if (mpTextureOrigin != nullptr) {
                mpTexture = mpTextureOrigin;
            }
        }
    } else {
        if (mpTextureOrigin != nullptr) {
            mpTexture = mpTextureOrigin;
        }
    }
    this->cGUIObjTexture::draw(drawObj);
}

const MtDTI& cGUIObjTextureRef::getDTI() const {
    return cGUIObjTextureRef::DTI;
}

