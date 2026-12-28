#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class cpEmLvUpCtrl;
class cpEmParamCtrl;

// Declarations
class cEmLvUpParam;
class rEmLvUpParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmLvUpParam : public MtObject
{
    friend class cpEmLvUpCtrl;
    friend class cpEmParamCtrl;
    friend class rEmLvUpParam;
public:
    enum RES_STATUS
    {
        DATA_VERSION = 7,
    };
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
    cEmLvUpParam();
    virtual ~cEmLvUpParam() {}
    void copy(const cEmLvUpParam* pParam);
private:
    u32 mLv;  // offset: 0x8
    f32 mHp_Cor[10];  // offset: 0xc
    f32 mShP_Cor[10];  // offset: 0x34
    f32 mBlP_Cor[10];  // offset: 0x5c
    f32 mOcd_Cor;  // offset: 0x84
    f32 mAttackWepPhys_Cor;  // offset: 0x88
    f32 mAttackWepMagic_Cor;  // offset: 0x8c
    f32 mDefenceWepPhys_Cor;  // offset: 0x90
    f32 mDefenceWepMagic_Cor;  // offset: 0x94
    f32 mAttackBasePhys_Cor;  // offset: 0x98
    f32 mAttackBaseMagic_Cor;  // offset: 0x9c
    f32 mDefenceBasePhys_Cor;  // offset: 0xa0
    f32 mDefenceBaseMagic_Cor;  // offset: 0xa4
    f32 mPower_Cor;  // offset: 0xa8
    f32 mGuardDefBase_Cor;  // offset: 0xac
    f32 mGuardDefWep_Cor;  // offset: 0xb0
    f32 mDownP_Cor;  // offset: 0xb4
    f32 mShakeP_Cor;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class rEmLvUpParam : public rTbl2<cEmLvUpParam>
{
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
    virtual bool loadData(MtDataReader& in, cEmLvUpParam* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cEmLvUpParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rEmLvUpParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cEmLvUpParam::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmLvUpParam::DTI)->memFree(p_addr);
}

inline void* cEmLvUpParam::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmLvUpParam::DTI)->memAlloc(sz, align, ::cEmLvUpParam::DTI.::MtDTI::getID());
}

inline MtAllocator* cEmLvUpParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cEmLvUpParam::DTI);
}

inline void cEmLvUpParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmLvUpParam::DTI)->memFree(p_addr);
}

inline void* rEmLvUpParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEmLvUpParam::DTI)->memAlloc(sz, align, ::rEmLvUpParam::DTI.::MtDTI::getID());
}

inline void rEmLvUpParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEmLvUpParam::DTI)->memFree(p_addr);
}
