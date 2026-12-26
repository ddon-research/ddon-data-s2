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
    mSt.mJobId = 0xff;
    mSt.mKbcIndex = static_cast<u8>(pRes->mKbc);
    mSt.mKbmFlag = mSt.mPadFlag = mStR.mPadding00 = mStR.mPadding03 = 0;
    
    mSt.mCtrl = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_CTRL) != 0;
    mSt.mShift = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_SHIFT) != 0;
    mSt.mAlt = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_ALT) != 0;
    mSt.mToggle = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_TOGGLE) != 0;
    mStR.mKbmLongPress = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_LONG_PRESS) != 0;
    mSt.mTab = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_TAB) != 0;
    mStR.mKbmNo2Stroke = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_DISABLE_2STROKE) != 0;
    mStR.mKbmBothMode = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_BOTH_INPUT_MODE) != 0;
    mStR.mKbmNoChange = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_DISABLE_CHANGE) != 0;
    mStR.mKbmNoBlank = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_DISABLE_BLANK) != 0;
    mSt.mValidKey = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_VALID_KEY) != 0;
    mSt.mValidBtn = (pRes->mKbmFlags & cKeyCustomParam::KBM_FLAG_BIT_VALID_BTN) != 0;
    
    mSt.mLB = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_LB) != 0;
    mSt.mLT = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_LT) != 0;
    mSt.mLS = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_LS) != 0;
    mSt.mRB = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_RB) != 0;
    mSt.mRT = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_RT) != 0;
    mSt.mRS = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_RS) != 0;
    mStR.mPadLongPress = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_LONG_PRESS) != 0;
    mStR.mPadBothMode = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_BOTH_INPUT_MODE) != 0;
    mStR.mPadNoChange = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_DISABLE_CHANGE) != 0;
    mStR.mPadNoBlank = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_DISABLE_BLANK) != 0;
    mSt.mValidPad = (pRes->mPadFlags & cKeyCustomParam::PAD_FLAG_BIT_VALID_PAD) != 0;
    mSt.mPad = pRes->mPad;
    
    mSt.mLB2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_LB) != 0;
    mSt.mLT2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_LT) != 0;
    mSt.mLS2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_LS) != 0;
    mSt.mRB2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_RB) != 0;
    mSt.mRT2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_RT) != 0;
    mSt.mRS2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_RS) != 0;
    mSt.mValidPad2 = (pRes->mPadFlags2 & cKeyCustomParam::PAD_FLAG_BIT_VALID_PAD) != 0;
    mSt.mPad2 = pRes->mPad2;
    
    mOverlapGroup = pRes->getOverlapGroup();
    mOverlapKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mSoloExcludeModifierKey = 0;
    
    mSt.mKey = pRes->mKey;
    mSt.mBtn = pRes->mBtn;
}

cKeyCustom::~cKeyCustom() {
}

void cKeyCustom::createProperty(MtPropertyList& s) {
}

void cKeyCustom::setKbmBlank() {
    if ((mStR.mKbmResFlag & 12) != 0) {
        return;
    }
    mSt.mKey = 0;
    mSt.mBtn = 0;
    mSt.mValidKey = 0;
    mSt.mValidBtn = 0;
    mSt.mCtrl = 0;
    mSt.mShift = 0;
    mSt.mAlt = 0;
    mSt.mTab = 0;
}

MtObject* cKeyCustom::MyDTI::newInstance() const {
    return new (16u) cKeyCustom;
}

const MtDTI& cKeyCustomManager::getDTI() const {
    return cKeyCustomManager::DTI;
}

void* cKeyCustomManager::operator new(size_t sz, u32 align) {
    return cKeyCustomManager::getAllocator()->memAlloc(sz, align, cKeyCustomManager::DTI.getID());
}

cKeyCustomManager::cKeyCustomManager() {
    mCustomArray.mAutoDelete = true;
}

cKeyCustomManager::~cKeyCustomManager() {
}

void cKeyCustomManager::createProperty(MtPropertyList& s) {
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
    if (mCustomArray.mLength != 0) {
        u32 i = 0;
        do {
            cKeyCustom* pSrc = static_cast<cKeyCustom*>(mCustomArray.mpArray[i]);
            if (pSrc->isOverlap()) {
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

MtObject* cKeyCustomManager::MyDTI::newInstance() const {
    return new (16u) cKeyCustomManager;
}

inline cKeyCustomManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cKeyCustomManager::MyDTI cKeyCustomManager::DTI("cKeyCustomManager", &::MtObject::DTI, 48ul, 0u, 0u);

inline cKeyCustom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cKeyCustom::MyDTI cKeyCustom::DTI("cKeyCustom", &::MtObject::DTI, 48ul, 0u, 0u);

template MtTypedArray<cKeyCustom>::~MtTypedArray();

