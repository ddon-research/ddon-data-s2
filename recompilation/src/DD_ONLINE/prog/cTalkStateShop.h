#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;

// Declarations
class cTalkStateOrbCrest;
class cTalkStateOrbMaterial;
class cTalkStateShop;
class cTalkStateShopArmor;
class cTalkStateShopEquip;
class cTalkStateShopGeneral;
class cTalkStateShopItem;
class cTalkStateShopMaterial;
class cTalkStateShopWeapon;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateShop : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_DISP = 1,
        R0_END = 2,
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
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
protected:
    void routineCreate();
    void routineDisp();
    void routineEnd();
public:
    cTalkStateShop();
    virtual ~cTalkStateShop();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    u32 mShopType;  // offset: 0x10
    u32 mShopId;  // offset: 0x14
public:
    static MyDTI DTI;
};

class cTalkStateShopArmor : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateShopEquip : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateShopGeneral : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateShopItem : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateShopMaterial : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateShopWeapon : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateOrbCrest : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class cTalkStateOrbMaterial : public cTalkStateShop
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

inline void* cTalkStateOrbCrest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateOrbMaterial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopArmor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopEquip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopGeneral::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopMaterial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateShopWeapon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateOrbCrest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateOrbCrest::DTI);
}

inline void cTalkStateOrbCrest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateOrbCrest::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateOrbMaterial::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateOrbMaterial::DTI);
}

inline void cTalkStateOrbMaterial::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateOrbMaterial::DTI)->memFree(p_addr);
}

inline void cTalkStateShop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShop::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopArmor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopArmor::DTI);
}

inline void cTalkStateShopArmor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopArmor::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopEquip::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopEquip::DTI);
}

inline void cTalkStateShopEquip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopEquip::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopGeneral::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopGeneral::DTI);
}

inline void cTalkStateShopGeneral::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopGeneral::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopItem::DTI);
}

inline void cTalkStateShopItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopItem::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopMaterial::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopMaterial::DTI);
}

inline void cTalkStateShopMaterial::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopMaterial::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateShopWeapon::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateShopWeapon::DTI);
}

inline void cTalkStateShopWeapon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateShopWeapon::DTI)->memFree(p_addr);
}
