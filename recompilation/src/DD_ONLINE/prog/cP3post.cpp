// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cP3post.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cP3post::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cP3post::MyDTI cP3post::DTI("cP3post", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* cP3post::MyDTI::newInstance() const {
    return new (16u) cP3post;
}

cP3post::cP3post() {
    mState = 0u;
    mpHttp = new (16u) cHttpClient();
    mpFile = new (16u) MtFile(nullptr, MtFile::MODE_UNDEFINED);
    mpContentData = nullptr;
    mServerfilename = "";
    mUrn = "";
    mUrlPath = "";
    mUploadMaxFilesize = 0x40000000u;
    mIsAllowSplitUpload = false;
}

cP3post::~cP3post() {
    if (mpContentData != nullptr) {
        getAllocator()->memFree(mpContentData);
        mpContentData = nullptr;
    }
    if (mpHttp != nullptr) {
        delete mpHttp;
        mpHttp = nullptr;
    }
    if (mpFile != nullptr) {
        mpFile->close();
        delete mpFile;
        mpFile = nullptr;
    }
}

void cP3post::onReceiveHeader(const cHttpClient::ResponseHeader* pHeader) {
    if (mpContentData != nullptr) {
        MtMemoryAllocator::getAllocator(cP3post::DTI)->memFree(static_cast<void*>(mpContentData));
        mpContentData = nullptr;
    }
    if (pHeader->mStatusCode == 200) {
        if (mDataLength != 0) {
            if (getState() == 4) {
                mState = 3;
            } else {
                if (getState() == 2) {
                    mState = 1;
                }
            }
        } else {
            if (mpData == nullptr) {
                mpFile->close();
            }
            mState = 0;
            mResult = 1;
        }
    } else {
        if (mpData == nullptr) {
            mpFile->close();
        }
        mState = 0;
        mResult = -1;
    }
}

void cP3post::onReceiveData(void* pData, s32 cData) {
}

void cP3post::onErrorEncounterd(s32 error) {
    mResult = error;
    mState = 0;
}

const MtDTI& cP3post::getDTI() const {
    return cP3post::DTI;
}

