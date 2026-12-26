#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cFSMCore.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
namespace nFsm { class cCameraCtrl; }
class uCameraGame;

// Declarations
class cFSMCamEv;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cFSMCamEv : public cFSMCore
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
protected:
    uCameraGame* getTargetCamera() const;
    bool isCameraAnimationEnded() const;
    bool isCameraEnded() const;
    bool isCancelCamEv() const;
    bool isNpcUnit(u32 npcId) const;
    u32 getNpcNum() const;
public:
    u32 stateUpdateCamera(MtObject* pParam, MtObject* pCaller);
    u32 stateCamera(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStartQuake(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStopQuake(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetLocationName(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdatePlayBGM(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStopBGM(MtObject* pParam, MtObject* pCaller);
    void requestCnacelCamEv();
    cFSMCamEv();
    virtual ~cFSMCamEv();
    virtual void move();  // vtable slot 6
protected:
    virtual void createPropertyFSM(MtPropertyList& s);  // vtable slot 9
protected:
    nFsm::cCameraCtrl* mpCamCtrl;  // offset: 0x90
    u32 mCamRno;  // offset: 0x98
    bool mIsCancel;  // offset: 0x9c
public:
    static MyDTI DTI;
};

inline void* cFSMCamEv::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cFSMCamEv::requestCnacelCamEv() {
    this->mIsCancel = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cFSMCamEv::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cFSMCamEv::DTI);
}

inline void cFSMCamEv::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMCamEv::DTI)->memFree(p_addr);
}
