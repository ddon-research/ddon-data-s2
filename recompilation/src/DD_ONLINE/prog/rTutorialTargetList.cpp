// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rTutorialTargetList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cTutorialTarget>::deleteData();
#endif

const MtDTI& cTutorialTarget::getDTI() const {
    return cTutorialTarget::DTI;
}

void cTutorialTarget::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDefine", &mDefine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mComment", &mComment, 0u, 0u);
}

__attribute__((weak)) MtObject* cTutorialTarget::MyDTI::newInstance() const {
    DDON_STUB("cTutorialTarget::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rTutorialTargetList::getDTI() const {
    return rTutorialTargetList::DTI;
}

rTutorialTargetList::~rTutorialTargetList() {
}

__attribute__((weak)) bool rTutorialTargetList::loadData(MtDataReader& r, cTutorialTarget* pData) {
    DDON_STUB("rTutorialTargetList::loadData")
    return {};
}

bool rTutorialTargetList::saveData(MtDataWriter& w, cTutorialTarget* pData) {
    w.writeString(pData->mDefine.ptr());
    w.writeString(pData->mComment.ptr());
    return true;
}

MT_CTSTR rTutorialTargetList::getExt() const {
    return "ttl";
}

u32 rTutorialTargetList::getDataVersion() const {
    return 256;
}

MtObject* rTutorialTargetList::MyDTI::newInstance() const {
    return new (16u) rTutorialTargetList;
}

inline rTutorialTargetList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTutorialTargetList::MyDTI rTutorialTargetList::DTI("rTutorialTargetList", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cTutorialTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTutorialTarget::MyDTI cTutorialTarget::DTI("cTutorialTarget", &::MtObject::DTI, 24ul, 0u, 0u);

template cTutorialTarget* rTbl2<cTutorialTarget>::getData(unsigned int);

template bool rTbl2<cTutorialTarget>::load(MtStream&);

template bool rTbl2<cTutorialTarget>::loadCore(MtDataReader&);

template const cTutorialTarget* rTbl2<cTutorialTarget>::getData(unsigned int) const;

template unsigned int rTbl2<cTutorialTarget>::getDataNum() const;

template rTbl2<cTutorialTarget>::~rTbl2();

template void rTbl2<cTutorialTarget>::deleteData();

