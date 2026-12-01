#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Character.h"
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataEquipElementParam;
class CDataItemUIDList;
class CDataWalletPoint;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataDispelBaseItem;
class CDataDispelBaseItemData;
class CDataDispelCategoryInfo;
class CDataDispelLotColor;
class CDataDispelLotCrest;
class CDataDispelLotData;
class CDataDispelLotItem;
class CDataDispelLotPlus;
class CDataDispelResultInfo;
class CDataGetDispelItem;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using b8 = bool;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataDispelBaseItemData : public CPacketDataBase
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
    explicit CDataDispelBaseItemData();
    explicit CDataDispelBaseItemData(u32, u8);
public:
    u32 m_unItemID;  // offset: 0x8
    u8 m_ucNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataDispelCategoryInfo : public CPacketDataBase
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
    explicit CDataDispelCategoryInfo();
    explicit CDataDispelCategoryInfo(u8, const char*);
public:
    u8 m_ucCategory;  // offset: 0x8
    MtString m_wstrCategoryName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataDispelLotColor : public CPacketDataBase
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
    explicit CDataDispelLotColor();
    explicit CDataDispelLotColor(u8, u8);
public:
    u8 m_ucColor;  // offset: 0x8
    u8 m_ucColorRate;  // offset: 0x9
    static MyDTI DTI;
};

class CDataDispelLotCrest : public CPacketDataBase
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
    explicit CDataDispelLotCrest();
    explicit CDataDispelLotCrest(u32, u8);
public:
    u32 m_unCrestItemId;  // offset: 0x8
    u8 m_ucCrestItemRate;  // offset: 0xc
    static MyDTI DTI;
};

class CDataDispelLotItem : public CPacketDataBase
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
    explicit CDataDispelLotItem();
    explicit CDataDispelLotItem(u32, u8, u8, u32);
public:
    u32 m_unItemId;  // offset: 0x8
    u8 m_ucItemRate;  // offset: 0xc
    u8 m_ucCrestNum;  // offset: 0xd
    u32 m_unItemNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataDispelLotPlus : public CPacketDataBase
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
    explicit CDataDispelLotPlus();
    explicit CDataDispelLotPlus(u8, u8);
public:
    u8 m_ucPlus;  // offset: 0x8
    u8 m_ucPlusRate;  // offset: 0x9
    static MyDTI DTI;
};

class CDataDispelResultInfo : public CPacketDataBase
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
    explicit CDataDispelResultInfo();
    explicit CDataDispelResultInfo(u32, u32, u8, u8, const MtTypedArray<CDataEquipElementParam>&);
public:
    u32 m_unItemID;  // offset: 0x8
    u32 m_unItemNum;  // offset: 0xc
    u8 m_ucColor;  // offset: 0x10
    u8 m_ucPlus;  // offset: 0x11
    MtTypedArray<CDataEquipElementParam> m_EquipElementParamList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataGetDispelItem : public CPacketDataBase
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
    explicit CDataGetDispelItem();
    explicit CDataGetDispelItem(u8, u32, const MtTypedArray<CDataItemUIDList>&);
public:
    u8 m_ucGameStorageType;  // offset: 0x8
    u32 m_unId;  // offset: 0xc
    MtTypedArray<CDataItemUIDList> m_UIDList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataDispelLotData : public CPacketDataBase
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
    explicit CDataDispelLotData();
    explicit CDataDispelLotData(u32, const CDataDispelLotItem&, const MtTypedArray<CDataDispelLotCrest>&, const MtTypedArray<CDataDispelLotColor>&, const MtTypedArray<CDataDispelLotPlus>&);
public:
    u32 m_unId;  // offset: 0x8
    CDataDispelLotItem m_ItemLot;  // offset: 0x10
    MtTypedArray<CDataDispelLotCrest> m_CrestLot;  // offset: 0x28
    MtTypedArray<CDataDispelLotColor> m_ColorLot;  // offset: 0x48
    MtTypedArray<CDataDispelLotPlus> m_PlusLot;  // offset: 0x68
    static MyDTI DTI;
};

class CDataDispelBaseItem : public CPacketDataBase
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
    explicit CDataDispelBaseItem();
    explicit CDataDispelBaseItem(u32, s64, s64, const MtTypedArray<CDataDispelBaseItemData>&, const MtTypedArray<CDataWalletPoint>&, b8, const MtTypedArray<CDataDispelLotData>&, u32, const char*, u8);
public:
    u32 m_unId;  // offset: 0x8
    s64 m_llBegin;  // offset: 0x10
    s64 m_llEnd;  // offset: 0x18
    MtTypedArray<CDataDispelBaseItemData> m_BaseItemId;  // offset: 0x20
    MtTypedArray<CDataWalletPoint> m_Cost;  // offset: 0x40
    b8 m_bIsHide;  // offset: 0x60
    MtTypedArray<CDataDispelLotData> m_LotItemList;  // offset: 0x68
    u32 m_unSortId;  // offset: 0x88
    MtString m_wstrLabel;  // offset: 0x90
    u8 m_ucCategory;  // offset: 0x98
    static MyDTI DTI;
};

inline void* CDataDispelBaseItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataDispelBaseItemData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelBaseItemData::CDataDispelBaseItemData() {
    this->m_unItemID = 0;
    this->m_ucNum = 0;
}

inline void* CDataDispelCategoryInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelCategoryInfo::CDataDispelCategoryInfo() {
    this->m_ucCategory = 0;
}

inline void* CDataDispelLotColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelLotColor::CDataDispelLotColor() {
    this->m_ucColor = 0;
    this->m_ucColorRate = 0;
}

inline void* CDataDispelLotCrest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelLotCrest::CDataDispelLotCrest() {
    this->m_unCrestItemId = 0;
    this->m_ucCrestItemRate = 0;
}

inline void* CDataDispelLotData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelLotData::CDataDispelLotData() {
    this->m_unId = 0;
}

inline void* CDataDispelLotItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelLotItem::CDataDispelLotItem() {
    this->m_unItemId = 0;
    this->m_ucItemRate = 0;
    this->m_ucCrestNum = 0;
    this->m_unItemNum = 0;
}

inline void* CDataDispelLotPlus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelLotPlus::CDataDispelLotPlus() {
    this->m_ucPlus = 0;
    this->m_ucPlusRate = 0;
}

inline void* CDataDispelResultInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDispelResultInfo::CDataDispelResultInfo() {
    this->m_ucColor = 0;
    this->m_ucPlus = 0;
    this->m_unItemID = 0;
    this->m_unItemNum = 0;
}

inline void* CDataGetDispelItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGetDispelItem::CDataGetDispelItem() {
    this->m_ucGameStorageType = 0;
    this->m_unId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataDispelBaseItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelBaseItem::DTI);
}

inline MtAllocator* CDataDispelBaseItemData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelBaseItemData::DTI);
}

inline MtAllocator* CDataDispelCategoryInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelCategoryInfo::DTI);
}

inline MtAllocator* CDataDispelLotColor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotColor::DTI);
}

inline MtAllocator* CDataDispelLotCrest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotCrest::DTI);
}

inline MtAllocator* CDataDispelLotData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotData::DTI);
}

inline MtAllocator* CDataDispelLotItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotItem::DTI);
}

inline void* CDataDispelLotItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotItem::DTI)->memAlloc(sz, align, ::CDataDispelLotItem::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataDispelLotPlus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelLotPlus::DTI);
}

inline MtAllocator* CDataDispelResultInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDispelResultInfo::DTI);
}

inline MtAllocator* CDataGetDispelItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGetDispelItem::DTI);
}

inline void CDataGetDispelItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGetDispelItem::DTI)->memFree(p_addr);
}
