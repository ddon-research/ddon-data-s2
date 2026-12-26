#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/sUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class cUnit;

// Declarations
class rLineBuilder;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rLineBuilder : public cResource
{
public:
    class MyDTI;
    class MergedMoveLine;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class MergedMoveLine : public MtObject
    {
    public:
        class MyDTI;
        class ChainLine;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class ChainLine : public MtObject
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
            ChainLine();
            ChainLine(MOVE_LINE n, const MtDTI& dti);
            const rLineBuilder::MergedMoveLine::ChainLine& operator=(const rLineBuilder::MergedMoveLine::ChainLine&);
            MOVE_LINE getLine() const;
            const MtDTI& getBaseDTI() const;
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
            void init();
            void setBaseDTIId(u32 id);
            u32 getBaseDTIId() const;
        private:
            u32 mLine;  // offset: 0x8
            const MtDTI* mpDTI;  // offset: 0x10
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
        MergedMoveLine(MOVE_LINE basis);
        const rLineBuilder::MergedMoveLine& operator=(const rLineBuilder::MergedMoveLine&);
        void add(MOVE_LINE n, const MtDTI& dti);
        void clear();
        MOVE_LINE getMoveLine() const;
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        bool isAcceptable(cUnit* pUnit);
        bool isAcceptable(MOVE_LINE dest);
        u32 getNumEntries() const;
        const ChainLine* getEntry(u32) const;
    private:
        MergedMoveLine();
        void setU32Dummy(u32);
    private:
        u32 mBasis;  // offset: 0x8
        MtTypedArray<ChainLine> mChain;  // offset: 0x10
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
    rLineBuilder();
    virtual ~rLineBuilder();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    bool isMovable(MOVE_LINE basis, cUnit* pUnit);
    bool isAssumed(MOVE_LINE basis, cUnit* pUnit);
    bool isAssumed(MOVE_LINE basis, MOVE_LINE dest);
    u32 getLineNum(MOVE_LINE) const;
    const MergedMoveLine::ChainLine* getLine(MOVE_LINE, u32) const;
    void optimize();
protected:
    MtTypedArray<MergedMoveLine> mMergedMoveLine;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 1;
};

inline void* rLineBuilder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rLineBuilder::rLineBuilder() {
    this->::cResource::mAttr = 18;
    this->mMergedMoveLine.::MtArray::mpArray = nullptr;
    this->mMergedMoveLine.::MtArray::mBufsiz = 0;
    this->mMergedMoveLine.::MtArray::mLength = 0;
    this->mMergedMoveLine.::MtArray::mAutoDelete = true;
}

inline void* rLineBuilder::MergedMoveLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rLineBuilder::MergedMoveLine::getNumEntries() const {
    return this->mChain.::MtArray::mLength;
}

inline rLineBuilder::MergedMoveLine::MergedMoveLine() {
}

inline void* rLineBuilder::MergedMoveLine::ChainLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cUnit.h"

inline void* rLineBuilder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rLineBuilder::DTI)->memAlloc(sz, align, ::rLineBuilder::DTI.::MtDTI::getID());
}

inline void rLineBuilder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLineBuilder::DTI)->memFree(p_addr);
}

inline void* rLineBuilder::MergedMoveLine::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rLineBuilder::MergedMoveLine::DTI)->memAlloc(sz, align, ::rLineBuilder::MergedMoveLine::DTI.::MtDTI::getID());
}

inline void rLineBuilder::MergedMoveLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLineBuilder::MergedMoveLine::DTI)->memFree(p_addr);
}

inline void* rLineBuilder::MergedMoveLine::ChainLine::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rLineBuilder::MergedMoveLine::ChainLine::DTI)->memAlloc(sz, align, ::rLineBuilder::MergedMoveLine::ChainLine::DTI.::MtDTI::getID());
}

inline void rLineBuilder::MergedMoveLine::ChainLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLineBuilder::MergedMoveLine::ChainLine::DTI)->memFree(p_addr);
}

inline rLineBuilder::MergedMoveLine::ChainLine::ChainLine() {
    this->mLine = 127;
    this->mpDTI = static_cast<const MtDTI*>(&::cUnit::DTI);
}
