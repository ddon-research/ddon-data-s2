// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rGUIPhotoFrame.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cGUIPhotoFrameRes>::deleteData();
#endif

inline cGUIPhotoFrameRes::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIPhotoFrameRes::MyDTI cGUIPhotoFrameRes::DTI("cGUIPhotoFrameRes", &::MtObject::DTI, 24ul, 0u, 0u);

inline rGUIPhotoFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGUIPhotoFrame::MyDTI rGUIPhotoFrame::DTI("rGUIPhotoFrame", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cGUIPhotoFrameRes::MyDTI::newInstance() const {
    return new (16u) cGUIPhotoFrameRes;
}

MtObject* rGUIPhotoFrame::MyDTI::newInstance() const {
    return new (16u) rGUIPhotoFrame;
}

cGUIPhotoFrameRes::~cGUIPhotoFrameRes() {
}

bool rGUIPhotoFrame::loadData(MtDataReader& Reader, cGUIPhotoFrameRes* pData) {
    nDDOIO::readData(Reader, pData->mFrameName);
    nDDOIO::readData(Reader, pData->mResourceName);
    return true;
}

const MtDTI& rGUIPhotoFrame::getDTI() const {
    return rGUIPhotoFrame::DTI;
}

MT_CTSTR rGUIPhotoFrame::getExt() const {
    return "pho";
}

u32 rGUIPhotoFrame::getDataVersion() const {
    return 1;
}

const MtDTI& cGUIPhotoFrameRes::getDTI() const {
    return cGUIPhotoFrameRes::DTI;
}

template cGUIPhotoFrameRes* rTbl2<cGUIPhotoFrameRes>::getData(unsigned int);

template bool rTbl2<cGUIPhotoFrameRes>::load(MtStream&);

template bool rTbl2<cGUIPhotoFrameRes>::loadCore(MtDataReader&);

template const cGUIPhotoFrameRes* rTbl2<cGUIPhotoFrameRes>::getData(unsigned int) const;

template unsigned int rTbl2<cGUIPhotoFrameRes>::getDataNum() const;

template rTbl2<cGUIPhotoFrameRes>::~rTbl2();

template void rTbl2<cGUIPhotoFrameRes>::deleteData();

