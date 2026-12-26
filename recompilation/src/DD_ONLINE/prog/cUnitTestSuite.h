#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cUnitTest.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cUnitTestSuite;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cUnitTestSuite : public cUnitTest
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
    cUnitTestSuite();
    cUnitTestSuite(MT_CTSTR testSuiteName);
    virtual ~cUnitTestSuite();
    virtual void run();  // vtable slot 6
    void addTest(cUnitTest* test);
    bool isTestSuiteFinished();
    virtual bool isTestFinished();  // vtable slot 7
private:
    MT_CTSTR mTestSuiteName;  // offset: 0x8
    bool mIsTestSuiteFinished;  // offset: 0x10
    MtTypedArray<cUnitTest> mTests;  // offset: 0x18
public:
    static MyDTI DTI;
};

inline void* cUnitTestSuite::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cUnitTestSuite::cUnitTestSuite() {
    this->mTestSuiteName = "Default Test Suite Name";
    this->mIsTestSuiteFinished = false;
}

inline cUnitTestSuite::~cUnitTestSuite() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cUnitTestSuite::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cUnitTestSuite::DTI)->memAlloc(sz, align, ::cUnitTestSuite::DTI.::MtDTI::getID());
}

inline void cUnitTestSuite::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUnitTestSuite::DTI)->memFree(p_addr);
}
