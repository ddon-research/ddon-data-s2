#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestSvNotice.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cQuestSvNotice;
class cQuestSvNoticeCallback;
class cSeedGameSvConnection;

// Declarations
class cQuestSvNoticeManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cQuestSvNoticeManager : public cQuestFunctionManagerBase
{
    friend class cSeedGameSvConnection;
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
    static cQuestSvNoticeCallback* addCallbackFunc(const MtDTI& callbackClassDti, const MtDTI& noticeClassDti);
    bool isEmpty() const;
protected:
    cQuestSvNoticeManager& addCallbackFunc(cQuestSvNoticeCallback* pSvNotCallback);
    cQuestSvNoticeManager& pushNotice(cQuestSvNotice* pSvNot);
public:
    void updateNotice();
    virtual void release();  // vtable slot 6
    void popNotice(const MtDTI& popNoticeDti);
protected:
    void executeCallback(cQuestSvNotice* pNotice);
public:
    cQuestSvNoticeManager();
    virtual ~cQuestSvNoticeManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    template <typename _NoticeClass, typename _PacketClass> static cQuestSvNotice* pushNoticePacket(_PacketClass* pPacket);
protected:
    MtTypedArray<cQuestSvNoticeCallback> mCallbackList;  // offset: 0x8
    MtTypedArray<cQuestSvNotice> mNoticeList;  // offset: 0x28
public:
    static MyDTI DTI;
};

inline void* cQuestSvNoticeManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cQuestSvNoticeManager::executeCallback(cQuestSvNotice* pNotice) {
    const u32 callbackNum = mCallbackList.length();
    for (u32 i = 0; i < callbackNum; i++) {
        cQuestSvNoticeCallback* pCallback = mCallbackList[i];
        if (pCallback->getNoticeClassDTI() != pNotice->getDTI()) {
            continue;
        }
        pCallback->executeCallbackFunc(pNotice->getNoticePacket());
        break;
    }
}

inline MtAllocator* cQuestSvNoticeManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNoticeManager::DTI);
}

inline void cQuestSvNoticeManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNoticeManager::DTI)->memFree(p_addr);
}
