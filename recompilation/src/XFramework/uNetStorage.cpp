// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uNetStorage.h"
#include "../MT/MtDTI.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetStorage.h"
#include "../MT/MtObject.h"
#include "cUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uNetStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uNetStorage::MyDTI uNetStorage::DTI("uNetStorage", &::cUnit::DTI, 96ul, 0u, 0u);

MtObject* uNetStorage::MyDTI::newInstance() const {
    return new (16u) uNetStorage;
}

void uNetStorage::usage() {
}

uNetStorage::~uNetStorage() {
    if (mpStorage != nullptr) {
        delete mpStorage;
        mpStorage = nullptr;
    }
    mResult.mProgress = 0;
    mResult.mValue = 0;
    mState = 0;
}

void uNetStorage::move() {
    if (mpStorage != nullptr) {
        if (mpStorage->isFatal()) {
            MtNetError err;
            mpStorage->getFatal(&err);
            onFatal(&err);
            mState = 6;
        }
        if (mpStorage != nullptr) {
            if (mState != 0) {
                if (mState != 6) {
                    if (mpStorage->pollEach(&mResult) == 1) {
                        switch (static_cast<unsigned int>(mState - 2)) {
                            case 0:
                            {
                                onWriteComplete();
                                break;
                            }
                            case 1:
                            {
                                onReadComplete();
                                break;
                            }
                            case 2:
                            {
                                onEnumerateComplete();
                                break;
                            }
                            case 3:
                            {
                                onUnlinkComplete();
                                break;
                            }
                            default:
                            {
                                break;
                            }
                        }
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
        mState = 1;
    }
}

void uNetStorage::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
}

MtUI* uNetStorage::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

const MtDTI& uNetStorage::getDTI() const {
    return uNetStorage::DTI;
}

