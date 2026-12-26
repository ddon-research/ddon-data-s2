#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
namespace nQuest { class QUEST_ID; }

// Declarations
class rJobTutorialQuestList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class rJobTutorialQuestList : public cResource
{
public:
    class MyDTI;
    class cQuestId;
public:
    using QuestIdArray = MtTypedArray<rJobTutorialQuestList::cQuestId>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cQuestId : public MtObject
    {
        friend class rJobTutorialQuestList;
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
        u32 getQuestId() const;
        cQuestId();
        cQuestId(u32 questId);
        virtual ~cQuestId();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void save(MtDataWriter& w);
        void load(MtDataReader& r);
    protected:
        u32 mQuestId;  // offset: 0x8
    public:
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
    u32 getJobTutorialQuestNum() const;
    nQuest::QUEST_ID getJobTutorialQuestId(u32 idx) const;
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getMagicHeader() const;
    u16 getDataVersion() const;
    rJobTutorialQuestList();
    virtual ~rJobTutorialQuestList();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
protected:
    QuestIdArray mJobTutorialList;  // offset: 0x70
public:
    static MyDTI DTI;
};

inline void* rJobTutorialQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rJobTutorialQuestList::cQuestId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rJobTutorialQuestList::cQuestId::getQuestId() const {
    return this->mQuestId;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "nQuest.h"

inline rJobTutorialQuestList::cQuestId::cQuestId() {
    mQuestId = nQuest::INVALID_QUEST_ID;
}

inline void* rJobTutorialQuestList::cQuestId::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(rJobTutorialQuestList::cQuestId::DTI)->memAlloc(sz, align, rJobTutorialQuestList::cQuestId::DTI.getID());
}

inline void* rJobTutorialQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rJobTutorialQuestList::DTI)->memAlloc(sz, align, ::rJobTutorialQuestList::DTI.::MtDTI::getID());
}

inline void rJobTutorialQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rJobTutorialQuestList::DTI)->memFree(p_addr);
}

inline rJobTutorialQuestList::rJobTutorialQuestList() {
    this->::cResource::setAttribute(22u);
}

inline void rJobTutorialQuestList::cQuestId::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rJobTutorialQuestList::cQuestId::DTI)->memFree(p_addr);
}

inline void rJobTutorialQuestList::cQuestId::load(MtDataReader& r) {
    this->mQuestId = r.readU32();
}
