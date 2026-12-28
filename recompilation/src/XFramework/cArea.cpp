// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cArea.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "rArchive.h"
#include "sResource.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cArea::MyDTI cArea::DTI("cArea", &::MtObject::DTI, 48ul, 0u, 1u);

MtObject* cArea::MyDTI::newInstance() const {
    return nullptr;
}

cArea::cArea() {
    mInit = false;
    mRno = 0;
    mAreaPt = 0;
    mpShaderArchive = nullptr;
}

cArea::~cArea() {
    if (mpShaderArchive != nullptr) {
        mpShaderArchive->release();
        mpShaderArchive = nullptr;
    }
}

void cArea::final() {
    if (mpShaderArchive == nullptr) {
        return;
    }
    mpShaderArchive->release();
    mpShaderArchive = nullptr;
}

__attribute__((weak)) MT_CTSTR cArea::getShaderSegment() {
    DDON_STUB("cArea::getShaderSegment")
    return {};
}

bool cArea::load() {
    if (mpShaderArchive == nullptr) {
        MT_CHAR tpath[1024];
        sprintf(tpath, "sa\\%s\\%s", sShader2::getInstance()->getProfile(sShader2::getInstance()->getFeatureLevel()), getShaderSegment());
        MT_CHAR fullpath[1024];
        sResource::getInstance()->getFullPath(fullpath, rArchive::DTI, tpath);
        if (!MtFile::isExist(fullpath)) {
            return true;
        }
        mpShaderArchive = static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, tpath, 2));
    }
    if (mpShaderArchive != nullptr) {
        if (mpShaderArchive->isUsage() || mpShaderArchive->isFailed()) {
            return true;
        }
    }
    return false;
}

MtUI* cArea::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cArea::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mInit", &mInit, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno", &this->mRno, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaPt", &mAreaPt, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpShaderArchive", "resource", static_cast<void*>(&mpShaderArchive), 2u, 0u);
}

const MtDTI& cArea::getDTI() const {
    return cArea::DTI;
}

const MtDTI& cArea::getParentType() {
    return cArea::DTI;
}

MT_CTSTR cArea::getName() {
    return getDTI().getName();
}

