// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cKeyCustom.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "rKeyCustomParam.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMouse.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const bool overlapGruopRuleTbl[22][22] = {
    {true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true},
    {true, false, false, false, false, true, true, true, false, false, false, false, false, false, false, false, false, false, false, false, false, false},
    {true, false, false, true, false, true, true, true, true, true, true, false, false, false, false, false, false, false, false, false, false, false},
    {true, false, true, false, false, false, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true},
    {true, false, false, false, false, true, true, true, false, false, false, false, false, false, false, false, false, false, false, false, false, false},
    {true, true, true, false, true, false, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true},
    {true, true, true, true, true, true, false, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true},
    {true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true},
    {true, false, true, true, false, true, true, true, false, true, true, false, false, false, true, true, true, true, false, true, true, true},
    {true, false, true, true, false, true, true, true, true, true, true, true, true, true, false, true, true, true, true, false, true, true},
    {true, false, true, true, false, true, true, true, true, true, false, false, true, true, true, false, true, false, true, true, true, true},
    {true, false, false, true, false, true, true, true, false, true, false, false, false, true, true, false, false, false, false, true, false, false},
    {true, false, false, true, false, true, true, true, false, true, true, false, false, true, true, true, true, true, true, true, true, true},
    {true, false, false, true, false, true, true, true, false, true, true, true, true, false, true, true, true, true, true, true, true, true},
    {true, false, false, true, false, true, true, true, true, false, true, true, true, true, false, true, true, true, true, true, true, true},
    {true, false, false, true, false, true, true, true, true, true, false, false, true, true, true, false, true, true, true, true, true, true},
    {true, false, false, true, false, true, true, true, true, true, true, false, true, true, true, true, false, true, true, true, true, true},
    {true, false, false, true, false, true, true, true, true, true, false, false, true, true, true, true, true, false, true, true, true, true},
    {true, false, false, true, false, true, true, true, false, true, true, false, true, true, true, true, true, true, false, true, true, true},
    {true, false, false, true, false, true, true, true, true, false, true, true, true, true, true, true, true, true, true, false, true, true},
    {true, false, false, true, false, true, true, true, true, true, true, false, true, true, true, true, true, true, true, true, false, true},
    {true, false, false, true, false, true, true, true, true, true, true, false, true, true, true, true, true, true, true, true, true, false},
};

const MtDTI& cKeyCustom::getDTI() const {
    return cKeyCustom::DTI;
}

cKeyCustom::cKeyCustom(const cKeyCustomParam* pRes) {
    DDON_STUB("cKeyCustom::cKeyCustom")
    /* stub */
}

cKeyCustom::~cKeyCustom() {
}

__attribute__((weak)) void cKeyCustom::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) void cKeyCustom::setKbmBlank() {
        if (this->mStR.mKbmNoChange || this->mStR.mKbmNoBlank) {
            return;
        }
        this->clearKey();
        this->mSt.mValidKey = 0;
        this->mSt.mValidBtn = 0;
        this->mSt.mCtrl = 0;
        this->mSt.mShift = 0;
        this->mSt.mAlt = 0;
        this->mSt.mTab = 0;
}

inline cKeyCustom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cKeyCustom::MyDTI cKeyCustom::DTI("cKeyCustom", &::MtObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* cKeyCustom::MyDTI::newInstance() const {
    // workaround
    cKeyCustom* t1 = new (MtMemoryAllocator::getAllocator(cKeyCustom::DTI)->memAlloc(sizeof(cKeyCustom), 16u, cKeyCustom::DTI.getID())) cKeyCustom(static_cast<const cKeyCustomParam*>(nullptr));
    t1->mSt.mKbcIndex = 0;
    t1->mStR.mKbmNo2Stroke = 0;
    t1->mStR.mPadBothMode = 0;
    t1->mStR.mPadding03 = 0;
    t1->mStR.mKbmBothMode = 0;
    t1->mStR.mPadding00 = 0;
    t1->mOverlapGroup = nKeyCustom::OVERLAP_GRP_NOTHING;
    t1->mOverlapKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    t1->mSt.mPad2 = 0x3fu;
    t1->clrSoloExcludeModifierKey();
    t1->mSt.mKbmFlag = 0;
    t1->mSt.mPadFlag = 0;
    t1->mSt.mPad = 0x3fu;
    t1->clearKey();
    t1->mSt.mJobId = 0xffu;
    return t1;
}

const MtDTI& cKeyCustomManager::getDTI() const {
    return cKeyCustomManager::DTI;
}

void* cKeyCustomManager::operator new(size_t sz, u32 align) {
    return cKeyCustomManager::getAllocator()->memAlloc(sz, align, cKeyCustomManager::DTI.getID());
}

cKeyCustomManager::cKeyCustomManager() {
    DDON_STUB("cKeyCustomManager::cKeyCustomManager")
    /* stub */
}

cKeyCustomManager::~cKeyCustomManager() {
    // Approximate from the ELF
}

__attribute__((weak)) void cKeyCustomManager::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) cKeyCustomManager& cKeyCustomManager::operator=(const cKeyCustomManager& custom) {
    DDON_STUB("cKeyCustomManager::operator=")
    __builtin_unreachable();
}

__attribute__((weak)) bool cKeyCustomManager::isEqual(const cKeyCustomManager& custom, bool isCheckName) const {
    DDON_STUB("cKeyCustomManager::isEqual")
    return {};
}

__attribute__((weak)) void cKeyCustomManager::dataWrite(u8 jobId, MtDataWriter& dw) {
    DDON_STUB("cKeyCustomManager::dataWrite")
    /* stub */
}

__attribute__((weak)) void cKeyCustomManager::dataRead(MtDataReader& rd, s32 subVersion) {
    DDON_STUB("cKeyCustomManager::dataRead")
    /* stub */
}

__attribute__((weak)) void cKeyCustomManager::setResourceKeyCustomParam(rKeyCustomParam* pRes, nHuman::JOB_ENUM jobId, nKeyCustom::KB_CUSTOM top, nKeyCustom::KB_CUSTOM end) {
    DDON_STUB("cKeyCustomManager::setResourceKeyCustomParam")
    /* stub */
}

__attribute__((weak)) void cKeyCustomManager::checkOverlap() {
    DDON_STUB("cKeyCustomManager::checkOverlap")
    /* stub */
}

bool cKeyCustomManager::isExistOverlap() {
    // Approximate from the ELF
    if (mCustomArray.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mCustomArray.mpArray[i]) + 40)) != 0) {
                return true;
            }
            i += 1u;
        } while (i < mCustomArray.mLength);
    }
    return false;
}

__attribute__((weak)) void cKeyCustomManager::setSoloExcludeModifierKey() {
    DDON_STUB("cKeyCustomManager::setSoloExcludeModifierKey")
    /* stub */
}

inline cKeyCustomManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cKeyCustomManager::MyDTI cKeyCustomManager::DTI("cKeyCustomManager", &::MtObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* cKeyCustomManager::MyDTI::newInstance() const {
    DDON_STUB("cKeyCustomManager::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cKeyCustom>::~MtTypedArray();

