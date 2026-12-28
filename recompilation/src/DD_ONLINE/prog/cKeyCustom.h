#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMouse.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtPropertyList;
class MtString;
class cKeyCustomParam;
namespace nMenuKeyConfig { class CategoryListItems; }
namespace nMenuKeyConfig { class KeyCustomManagers; }
namespace nMenuKeyConfig { class KeyListItems; }
class rKeyCustomParam;
class sInputManager;

// Declarations
class cKeyCustom;
class cKeyCustomManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cKeyCustom : public MtObject
{
    friend class cKeyCustomManager;
    friend class nMenuKeyConfig::KeyListItems;
    friend class sInputManager;
public:
    class MyDTI;
    struct stKeyCustom;
    struct stKeyResource;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stKeyCustom
    {
    public:
        u8 mJobId;  // offset: 0x0
        u8 mKbcIndex;  // offset: 0x1
        union
        {
        public:
            struct
            {
            public:
                u16 mValidKey : 1;  // offset: 0x0
                u16 mValidBtn : 1;  // offset: 0x0
                u16 mCtrl : 1;  // offset: 0x0
                u16 mShift : 1;  // offset: 0x0
                u16 mAlt : 1;  // offset: 0x0
                u16 mTab : 1;  // offset: 0x0
                u16 mToggle : 1;  // offset: 0x0
                u16 mPadding00 : 9;  // offset: 0x0
            };  // offset: 0x0
            u16 mKbmFlag;  // offset: 0x0
        };  // offset: 0x2
        u16 mKey;  // offset: 0x4
        u16 mBtn;  // offset: 0x6
        union
        {
        public:
            struct
            {
            public:
                u16 mValidPad : 1;  // offset: 0x0
                u16 mLB : 1;  // offset: 0x0
                u16 mRB : 1;  // offset: 0x0
                u16 mLT : 1;  // offset: 0x0
                u16 mRT : 1;  // offset: 0x0
                u16 mLS : 1;  // offset: 0x0
                u16 mRS : 1;  // offset: 0x0
                u16 mPadding01 : 1;  // offset: 0x0
                u16 mValidPad2 : 1;  // offset: 0x0
                u16 mLB2 : 1;  // offset: 0x0
                u16 mRB2 : 1;  // offset: 0x0
                u16 mLT2 : 1;  // offset: 0x0
                u16 mRT2 : 1;  // offset: 0x0
                u16 mLS2 : 1;  // offset: 0x0
                u16 mRS2 : 1;  // offset: 0x0
                u16 mPadding02 : 1;  // offset: 0x0
            };  // offset: 0x0
            u16 mPadFlag;  // offset: 0x0
        };  // offset: 0x8
        u32 mPad;  // offset: 0xc
        u32 mPad2;  // offset: 0x10
    };
public:
    struct stKeyResource
    {
    public:
        union
        {
        public:
            struct
            {
            public:
                u16 mKbmNo2Stroke : 1;  // offset: 0x0
                u16 mKbmLongPress : 1;  // offset: 0x0
                u16 mKbmNoChange : 1;  // offset: 0x0
                u16 mKbmNoBlank : 1;  // offset: 0x0
                u16 mKbmBothMode : 1;  // offset: 0x0
                u16 mPadding00 : 11;  // offset: 0x0
            };  // offset: 0x0
            u16 mKbmResFlag;  // offset: 0x0
        };  // offset: 0x0
        union
        {
        public:
            struct
            {
            public:
                u32 mPadLongPress : 1;  // offset: 0x0
                u32 mPadNoChange : 1;  // offset: 0x0
                u32 mPadNoBlank : 1;  // offset: 0x0
                u32 mPadBothMode : 1;  // offset: 0x0
                u32 mPadding03 : 12;  // offset: 0x0
            };  // offset: 0x0
            u16 mPadResFlag;  // offset: 0x0
        };  // offset: 0x4
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cKeyCustom();
    cKeyCustom(const cKeyCustom&);
    cKeyCustom(const cKeyCustomParam* pRes);
    void clearAll();
    virtual ~cKeyCustom();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cKeyCustom& operator=(const cKeyCustom& custom);
    cKeyCustom& operator=(const stKeyCustom& st);
    stKeyCustom& getStruct();
    bool operator==(const cKeyCustom& custom) const;
    bool operator!=(const cKeyCustom& custom) const;
    cKeyCustom& operator=(const cKeyCustomParam* pRes);
    void onSoloExcludeModifierKey(nKeyCustom::EXCLUDE_MODIFIER_KEY bit);
    bool checkSoloExcludeModifierKey(nKeyCustom::EXCLUDE_MODIFIER_KEY bit);
    void clrSoloExcludeModifierKey();
    void dataWrite(MtDataWriter& dw);
    void dataRead(MtDataReader& rd);
    nKeyCustom::KB_CUSTOM getKbcIndex();
    void setKbcIndex(nKeyCustom::KB_CUSTOM);
    bool isCtrl();
    void setCtrl(bool flag);
    bool isShift();
    void setShift(bool flag);
    bool isAlt();
    void setAlt(bool flag);
    bool isToggleSetting();
    void setToggleSetting(bool flag);
    bool isLB();
    void setLB(bool flag);
    bool isRB();
    void setRB(bool flag);
    bool isLT();
    void setLT(bool flag);
    bool isRT();
    void setRT(bool flag);
    bool isLS();
    void setLS(bool flag);
    bool isRS();
    void setRS(bool flag);
    bool isLB2();
    void setLB2(bool flag);
    bool isRB2();
    void setRB2(bool flag);
    bool isLT2();
    void setLT2(bool flag);
    bool isRT2();
    void setRT2(bool flag);
    bool isLS2();
    void setLS2(bool flag);
    bool isRS2();
    void setRS2(bool flag);
    bool isTab();
    void setTab(bool flag);
    bool isKbmNo2Stroke();
    bool isKbmBothMode();
    bool isPadBothMode();
    bool isKbmNoChange();
    bool isPadNoChange();
    bool isKbmNoBlank();
    bool isPadNoBlank();
    bool isKbmLongPress();
    bool isPadLongPress();
    nKeyCustom::OVERLAP_GROUP getOverlapGroup();
    bool isOverlap() const;
    nKeyCustom::KB_CUSTOM getOverlapKeyCustom() const;
    void setOverlap(nKeyCustom::KB_CUSTOM keyCustom);
    void clearOverlap();
    void clearKey();
    void clearBtn();
    void clearPad();
    void setKbmBlank();
    void setKbmRestore(cKeyCustom* pKc);
    void setKbmDefault(cKeyCustom* pKc);
    void setPadBlank();
    void setPadRestore(cKeyCustom* pKc);
    void setPadDefault(cKeyCustom* pKc);
    bool isKbmOverlap(cKeyCustom* pKc);
    bool isPadOverlap(cKeyCustom* pKc);
    bool isValidPad();
    void setValidPad(bool flag);
    u32 getPad() const;
    void setPad(const u32 kb);
    bool isValidPad2();
    void setValidPad2(bool flag);
    u32 getPad2() const;
    void setPad2(const u32 kb);
    bool isValidKey();
    void setValidKey(bool flag);
    sKeyboard::KB_TYPE getKey() const;
    void setKey(const sKeyboardExt::KB_EX_TYPE kb);
    void changeKey(const sKeyboard::KB_TYPE kb);
    bool isValidBtn();
    void setValidBtn(bool flag);
    sMouse::BUTTON getBtn() const;
    void setBtn(const sMouse::BUTTON btn);
    void changeBtn(const sMouse::BUTTON btn);
private:
    stKeyCustom mSt;  // offset: 0x8
    stKeyResource mStR;  // offset: 0x1c
    nKeyCustom::OVERLAP_GROUP mOverlapGroup;  // offset: 0x24
    nKeyCustom::KB_CUSTOM mOverlapKeyCustom;  // offset: 0x28
    u8 mSoloExcludeModifierKey;  // offset: 0x2c
public:
    static MyDTI DTI;
};

class cKeyCustomManager : public MtObject
{
    friend class nMenuKeyConfig::CategoryListItems;
    friend class nMenuKeyConfig::KeyCustomManagers;
    friend class nMenuKeyConfig::KeyListItems;
    friend class sInputManager;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cKeyCustomManager();
    cKeyCustomManager(rKeyCustomParam* pRes);
    cKeyCustomManager(nHuman::JOB_ENUM jobId, rKeyCustomParam* pRes);
    virtual ~cKeyCustomManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cKeyCustomManager& operator=(const cKeyCustomManager& custom);
    bool isEqual(const cKeyCustomManager& custom, bool isCheckName) const;
    bool operator==(const cKeyCustomManager& custom) const;
    bool operator!=(const cKeyCustomManager&) const;
    void reset();
    void dataWrite(u8 jobId, MtDataWriter& dw);
    void dataRead(MtDataReader& rd, s32 subVersion);
    void setResourceKeyCustomParam(rKeyCustomParam* pRes, nHuman::JOB_ENUM jobId, nKeyCustom::KB_CUSTOM top, nKeyCustom::KB_CUSTOM end);
    cKeyCustom* getData(u32 kb);
    void checkOverlap();
    bool isExistOverlap();
private:
    bool checkOverlapGroup(nKeyCustom::OVERLAP_GROUP src, nKeyCustom::OVERLAP_GROUP dst);
    bool isSoloExcludeModifierKey(u32 kb, nKeyCustom::EXCLUDE_MODIFIER_KEY key);
    void setSoloExcludeModifierKey();
    bool isCtrl(u32 kb);
    bool isShift(u32 kb);
    bool isAlt(u32 kb);
    bool isToggleSetting(u32 kb);
    bool isLB(u32 kb);
    bool isRB(u32 kb);
    bool isLT(u32 kb);
    bool isRT(u32 kb);
    bool isLS(u32 kb);
    bool isRS(u32 kb);
    bool isLB2(u32 kb);
    bool isRB2(u32 kb);
    bool isLT2(u32 kb);
    bool isRT2(u32 kb);
    bool isLS2(u32 kb);
    bool isRS2(u32 kb);
    bool isTab(u32);
    bool isKbmNo2Stroke(u32);
    bool isKbmBothMode(u32 kb);
    bool isPadBothMode(u32 kb);
    bool isKbmNoChange(u32 kb);
    bool isPadNoChange(u32);
    bool isKbmNoBlank(u32);
    bool isPadNoBlank(u32);
    bool isValidPad(u32 kb);
    u32 getPad(u32 kb);
    bool isValidPad2(u32 kb);
    u32 getPad2(u32 kb);
    bool isValidKey(u32 kb);
    sKeyboard::KB_TYPE getKey(u32 kb);
    bool isValidBtn(u32 kb);
    sMouse::BUTTON getBtn(u32 kb);
    nKeyCustom::OVERLAP_GROUP getOverlapGroup(u32 kb);
    bool isOverlap(u32);
public:
    const MtString& getUserName() const;
    void setUserName(MT_CTSTR str);
private:
    MtString mUserName;  // offset: 0x8
    MtTypedArray<cKeyCustom> mCustomArray;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cKeyCustom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cKeyCustom::clrSoloExcludeModifierKey() {
    this->mSoloExcludeModifierKey = 0;
}

inline bool cKeyCustom::isKbmNoChange() {
    return (this->mStR.mKbmNoChange & 1) != 0;
}

inline nKeyCustom::OVERLAP_GROUP cKeyCustom::getOverlapGroup() {
    return this->mOverlapGroup;
}

inline bool cKeyCustom::isOverlap() const {
    return this->mOverlapKeyCustom != static_cast<nKeyCustom::KB_CUSTOM>(0);
}

inline void cKeyCustom::clearKey() {
    this->mSt.mKey = 0;
    this->mSt.mBtn = 0;
}

inline u32 cKeyCustom::getPad() const {
    return this->mSt.mPad;
}

inline void* cKeyCustomManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"

inline cKeyCustom::cKeyCustom() {
    mSt.mKbcIndex = 0;
    mStR.mKbmNo2Stroke = 0;
    mStR.mPadBothMode = 0;
    mStR.mPadding03 = 0;
    mStR.mKbmBothMode = 0;
    mStR.mPadding00 = 0;
    mOverlapGroup = nKeyCustom::OVERLAP_GRP_NOTHING;
    mOverlapKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mSt.mPad2 = 0x3f;
    clrSoloExcludeModifierKey();
    mSt.mKbmFlag = 0;
    mSt.mPadFlag = 0;
    mSt.mPad = 0x3f;
    clearKey();
    mSt.mJobId = 0xff;
}

inline void cKeyCustom::changeBtn(const sMouse::BUTTON btn) {
    mSt.mBtn = btn;
    if (mSt.mBtn != 0) {
        setValidBtn(true);
        mSt.mKey = 0;
        setValidKey(false);
    }
}

inline void cKeyCustom::changeKey(const sKeyboard::KB_TYPE kb) {
    mSt.mKey = kb;
    if (mSt.mKey != 0) {
        setValidKey(true);
        mSt.mBtn = 0;
        setValidBtn(false);
    }
}

inline bool cKeyCustom::checkSoloExcludeModifierKey(nKeyCustom::EXCLUDE_MODIFIER_KEY bit) {
    return (mSoloExcludeModifierKey & bit) != 0;
}

inline void cKeyCustom::dataRead(MtDataReader& rd) {
    u32 size = rd.readU8();
    rd.read(&mSt, size);
}

inline void cKeyCustom::dataWrite(MtDataWriter& dw) {
    dw.writeU8(sizeof(mSt));
    dw.write(&mSt, sizeof(mSt));
}

inline MtAllocator* cKeyCustom::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline sMouse::BUTTON cKeyCustom::getBtn() const {
    return static_cast<sMouse::BUTTON>(mSt.mBtn);
}

inline nKeyCustom::KB_CUSTOM cKeyCustom::getKbcIndex() {
    // unproven
    return static_cast<nKeyCustom::KB_CUSTOM>(mSt.mKbcIndex);
}

inline sKeyboard::KB_TYPE cKeyCustom::getKey() const {
    return static_cast<sKeyboard::KB_TYPE>(mSt.mKey);
}

inline bool cKeyCustom::isAlt() {
    return mSt.mAlt;
}

inline bool cKeyCustom::isCtrl() {
    return mSt.mCtrl;
}

inline bool cKeyCustom::isKbmBothMode() {
    return mStR.mKbmBothMode;
}

inline bool cKeyCustom::isKbmNoBlank() {
    return mStR.mKbmNoBlank;
}

inline bool cKeyCustom::isShift() {
    return mSt.mShift;
}

inline bool cKeyCustom::isTab() {
    return mSt.mTab;
}

inline bool cKeyCustom::isToggleSetting() {
    return mSt.mToggle;
}

inline bool cKeyCustom::isValidBtn() {
    return mSt.mValidBtn;
}

inline bool cKeyCustom::isValidKey() {
    return mSt.mValidKey;
}

inline void cKeyCustom::onSoloExcludeModifierKey(nKeyCustom::EXCLUDE_MODIFIER_KEY bit) {
    mSoloExcludeModifierKey |= bit;
}

inline void* cKeyCustom::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, DTI.getID());
}

inline bool cKeyCustom::operator!=(const cKeyCustom& custom) const {
    // unproven
    return !(*this == custom);
}

inline cKeyCustom& cKeyCustom::operator=(const cKeyCustom& custom) {
    mSt = custom.mSt;
    mStR = custom.mStR;
    mOverlapGroup = custom.mOverlapGroup;
    return *this;
}

inline cKeyCustom& cKeyCustom::operator=(const cKeyCustom::stKeyCustom& st) {
    mSt = st;
    return *this;
}

inline bool cKeyCustom::operator==(const cKeyCustom& custom) const {
    // unproven
    return mSt.mJobId == custom.mSt.mJobId &&
        mSt.mKbcIndex == custom.mSt.mKbcIndex &&
        mSt.mKbmFlag == custom.mSt.mKbmFlag &&
        mSt.mKey == custom.mSt.mKey &&
        mSt.mBtn == custom.mSt.mBtn &&
        mSt.mPadFlag == custom.mSt.mPadFlag &&
        mSt.mPad == custom.mSt.mPad &&
        mSt.mPad2 == custom.mSt.mPad2;
}

inline void cKeyCustom::setAlt(bool flag) {
    mSt.mAlt = flag;
}

inline void cKeyCustom::setCtrl(bool flag) {
    mSt.mCtrl = flag;
}

inline void cKeyCustom::setShift(bool flag) {
    mSt.mShift = flag;
}

inline void cKeyCustom::setValidBtn(bool flag) {
    mSt.mValidBtn = flag;
}

inline void cKeyCustom::setValidKey(bool flag) {
    mSt.mValidKey = flag;
}

inline sMouse::BUTTON cKeyCustomManager::getBtn(u32 kb) {
    return mCustomArray.at(kb)->getBtn();
}

inline cKeyCustom* cKeyCustomManager::getData(u32 kb) {
    return mCustomArray.at(kb);
}

inline sKeyboard::KB_TYPE cKeyCustomManager::getKey(u32 kb) {
    return mCustomArray.at(kb)->getKey();
}

inline nKeyCustom::OVERLAP_GROUP cKeyCustomManager::getOverlapGroup(u32 kb) {
    return mCustomArray.at(kb)->getOverlapGroup();
}

inline const MtString& cKeyCustomManager::getUserName() const {
    return mUserName;
}

inline bool cKeyCustomManager::isAlt(u32 kb) {
    return mCustomArray.at(kb)->isAlt();
}

inline bool cKeyCustomManager::isCtrl(u32 kb) {
    return mCustomArray.at(kb)->isCtrl();
}

inline bool cKeyCustomManager::isKbmBothMode(u32 kb) {
    return mCustomArray.at(kb)->isKbmBothMode();
}

inline bool cKeyCustomManager::isKbmNoChange(u32 kb) {
    return mCustomArray.at(kb)->isKbmNoChange();
}

inline bool cKeyCustomManager::isShift(u32 kb) {
    return mCustomArray.at(kb)->isShift();
}

inline bool cKeyCustomManager::isSoloExcludeModifierKey(u32 kb, nKeyCustom::EXCLUDE_MODIFIER_KEY key) {
    return mCustomArray.at(kb)->checkSoloExcludeModifierKey(key);
}

inline bool cKeyCustomManager::isToggleSetting(u32 kb) {
    return mCustomArray.at(kb)->isToggleSetting();
}

inline bool cKeyCustomManager::isValidBtn(u32 kb) {
    return mCustomArray.at(kb)->isValidBtn();
}

inline bool cKeyCustomManager::isValidKey(u32 kb) {
    return mCustomArray.at(kb)->isValidKey();
}

inline void cKeyCustomManager::setUserName(MT_CTSTR str) {
    mUserName = str;
}

inline void cKeyCustom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cKeyCustom::DTI)->memFree(p_addr);
}

inline MtAllocator* cKeyCustomManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cKeyCustomManager::DTI);
}

inline void cKeyCustomManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cKeyCustomManager::DTI)->memFree(p_addr);
}
