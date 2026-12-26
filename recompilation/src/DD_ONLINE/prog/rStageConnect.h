#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;
class MtStream;
class MtVector3;
namespace nMarker { class cMarkerInfo; }

// Declarations
class rStageConnect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s16 = short;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rStageConnect : public cResource
{
public:
    class MyDTI;
    class Data;
    class Connect;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Data : public MtObject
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
        Data();
        virtual ~Data() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool load(MtDataReader& r);
        void copy(rStageConnect::Data* src);
    public:
        u32 mType;  // offset: 0x8
        MtVector3 mPos;  // offset: 0x10
        u32 mPartsNo;  // offset: 0x20
        u32 mMapGroup;  // offset: 0x24
        static MyDTI DTI;
    };
public:
    class Connect : public MtObject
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
        Connect();
        virtual ~Connect() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool load(MtDataReader& r);
        void copy(rStageConnect::Connect* src);
    public:
        s16 mStart;  // offset: 0x8
        s16 mGoal;  // offset: 0xa
        s16 mIndex[6];  // offset: 0xc
        u32 mIndexNum;  // offset: 0x18
        static MyDTI DTI;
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
    rStageConnect();
    virtual ~rStageConnect();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MT_CTSTR getName() const;  // vtable slot 16
    u32 getMagicHeader() const;
    u32 getDataVersion() const;
    void destruct();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual Data* getConnector(u32 index);  // vtable slot 17
    virtual u32 getConnectorNum() const;  // vtable slot 18
    virtual Connect* getConnection(u32 index);  // vtable slot 19
    virtual u32 getConnectionNum() const;  // vtable slot 20
    u32 getMarKerPos(MtVector3& currentPos, MtVector3& targetPos, nMarker::cMarkerInfo& outputMarkersInfo);
    u32 getMarKerPos(MtVector3& currentPos, u32 targetPartNo, nMarker::cMarkerInfo& outputMarkersInfo);
private:
    u32 getMarKerPosSub(u32 currentPartNo, u32 targetPartNo, nMarker::cMarkerInfo& outputMarkersInfo);
protected:
    Data* mpConnectorArray;  // offset: 0x70
    u32 mConnectorNum;  // offset: 0x78
    Connect* mpConnectionArray;  // offset: 0x80
    u32 mConnectionNum;  // offset: 0x88
public:
    static const u8 DATA_VERSION = 1;
    static const u32 CONNECT_NUM = 6;
    static MyDTI DTI;
};

inline void* rStageConnect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rStageConnect::Data::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rStageConnect::Connect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageConnect::Connect::Connect() {
    this->mStart = -1;
    this->mGoal = -1;
    this->mIndexNum = 0;
    this->mIndex[4] = -1;
    this->mIndex[5] = -1;
    this->mIndex[0] = -1;
    this->mIndex[1] = -1;
    this->mIndex[2] = -1;
    this->mIndex[3] = -1;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "aStage.h"
#include "sAreaExt.h"
#include "uStageParts.h"

inline u32 rStageConnect::getMarKerPos(MtVector3& currentPos, u32 targetPartNo, nMarker::cMarkerInfo& outputMarkersInfo) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    const s32 currentPartNo = pCtrl->getPartsIndexNo(currentPos);
    if (currentPartNo < 0) {
        return 0;
    }
    const u32 parts_max = pCtrl->getPartsNum();
    if (targetPartNo >= parts_max) {
        return 0;
    }
    return getMarKerPosSub(currentPartNo, targetPartNo, outputMarkersInfo);
}

inline void* rStageConnect::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageConnect::DTI)->memAlloc(sz, align, ::rStageConnect::DTI.::MtDTI::getID());
}

inline void rStageConnect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageConnect::DTI)->memFree(p_addr);
}

inline rStageConnect::rStageConnect() {
    this->::cResource::setAttribute(22u);
    this->mpConnectorArray = nullptr;
    this->mConnectorNum = 0;
    this->mpConnectionArray = nullptr;
    this->mConnectionNum = 0;
}

inline void* rStageConnect::Data::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageConnect::Data::DTI)->memAlloc(sz, align, ::rStageConnect::Data::DTI.::MtDTI::getID());
}

inline void rStageConnect::Data::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageConnect::Data::DTI)->memFree(p_addr);
}

inline rStageConnect::Data::Data() {
    this->mType = 0;
    this->mPos.x = ::MtVector3::Zero.x;
    this->mPos.y = ::MtVector3::Zero.y;
    this->mPos.z = ::MtVector3::Zero.z;
    this->mPos.pad_ = 0.0f;
    this->mPartsNo = 0;
    this->mMapGroup = 0;
}

inline void* rStageConnect::Connect::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageConnect::Connect::DTI)->memAlloc(sz, align, ::rStageConnect::Connect::DTI.::MtDTI::getID());
}

inline void rStageConnect::Connect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageConnect::Connect::DTI)->memFree(p_addr);
}
