#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cUnitDieInfo;
class cWallHitInfo;
class cpActionManager;
class cpInput;
class cpSequenceCtrl;
namespace nKeyCommand { struct stGenericParam; }
class uCnsEdit;
class uDDOModel;
class uModel;

// Declarations
class cDelegateBase;
template <typename R, typename T> class cDelegateCore;
template <typename R> class cDelegate_0;
template <typename R, typename _P0> class cDelegate_1;
template <typename R, typename _P0, typename _P1> class cDelegate_2;
template <typename R, typename _P0, typename _P1, typename _P2> class cDelegate_3;
template <typename R, typename _P0, typename _P1, typename _P2, typename _P3> class cDelegate_4;
template <typename R, typename _P0, typename _P1, typename _P2, typename _P3, typename _P4, typename _P5> class cDelegate_6;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cDelegateBase : public MtObject
{
public:
    template <typename F> class cNodeT;
    class MyDTI;
    class cNode;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cNode : public MtObject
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
        cNode();
    public:
        MtObject* mpThis;  // offset: 0x8
        MT_CTSTR mFuncName;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    template <typename F>
    class cNodeT : public cDelegateBase::cNode
    {
    public:
        cNodeT();
    public:
        F mpFunc;  // offset: 0x18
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
    cDelegateBase();
    virtual void createProperty(MtPropertyList& s) {}  // vtable slot 4
public:
    static MyDTI DTI;
};

template <>
class cDelegateCore<MtVector3, MtVector3(MtObject::*)()> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<MtVector3(MtObject::*)()>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<MtVector3(MtObject::*)()>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<bool, bool(MtObject::*)()> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    u32 length();
    cDelegateBase::cNodeT<bool(MtObject::*)()>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<bool(MtObject::*)()>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<bool, bool(MtObject::*)(int)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    u32 length();
    cDelegateBase::cNodeT<bool(MtObject::*)(int)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<bool(MtObject::*)(int)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<bool, bool(MtObject::*)(nKeyCommand::stGenericParam&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    u32 length();
    cDelegateBase::cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<bool(MtObject::*)(nKeyCommand::stGenericParam&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<bool, bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<bool(MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<unsigned int, unsigned int(MtObject::*)()> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    u32 length();
    cDelegateBase::cNodeT<unsigned int(MtObject::*)()>* getNodeAt(u32 idx);
    MtObject* getObjectAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<unsigned int(MtObject::*)()>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<unsigned int, unsigned int(MtObject::*)(MtVector3&, MtVector3&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<unsigned int(MtObject::*)(MtVector3&, MtVector3&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)()> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    void shrink();
    u32 length();
    cDelegateBase::cNodeT<void(MtObject::*)()>* getNodeAt(u32 idx);
    MtObject* getObjectAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
    template <typename F> cDelegateBase::cNodeT<F>* find(MtObject* pObj, F pFunc);
    template <typename F> inline void remove(MtObject* pObj, F pFunc);
public:
    cDelegateBase::cNodeT<void(MtObject::*)()>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(cUnitDieInfo&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(cUnitDieInfo&)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(cUnitDieInfo&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(cWallHitInfo&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(cWallHitInfo&)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(cWallHitInfo&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(const MtVector3&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(const MtVector3&)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(const MtVector3&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(cpActionManager*)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(cpActionManager*)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(cpActionManager*)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(cpInput*)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(cpInput*)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(cpInput*)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(int)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(int)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(int)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(sCollision::TriangleInfo&)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(uDDOModel*)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    void shrink();
    u32 length();
    cDelegateBase::cNodeT<void(MtObject::*)(uDDOModel*)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
    template <typename F> cDelegateBase::cNodeT<F>* find(MtObject* pObj, F pFunc);
    template <typename F> inline void remove(MtObject* pObj, F pFunc);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(uDDOModel*)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>* getNodeAt(u32 idx);
    template <typename F> void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(uModel::Joint*, uModel*, uCnsEdit*)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <>
class cDelegateCore<void, void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)> : public cDelegateBase
{
public:
    cDelegateCore();
    virtual ~cDelegateCore();
    void resize(u32 size);
    cDelegateBase::cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>* getNodeAt(u32 idx);
    template <typename F> inline void add(MtObject* pObj, F pFunc, MT_CTSTR name);
public:
    cDelegateBase::cNodeT<void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>* mpArray;  // offset: 0x8
    u32 mArrayLength;  // offset: 0x10
};

template <typename R>
class cDelegate_0 : public cDelegateCore<R, R(MtObject::*)()>
{
public:
    R operator()();
    R executeAt(u32 index);
};

template <typename R, typename _P0>
class cDelegate_1 : public cDelegateCore<R, R(MtObject::*)(_P0)>
{
public:
    R executeAt(u32 index, _P0 p0);
    R operator()(_P0 p0);
};

template <>
class cDelegate_2<unsigned int, MtVector3&, MtVector3&> : public cDelegateCore<unsigned int, unsigned int(MtObject::*)(MtVector3&, MtVector3&)>
{
public:
    unsigned int operator()(MtVector3& p0, MtVector3& p1);
};

template <typename R, typename _P0, typename _P1, typename _P2>
class cDelegate_3 : public cDelegateCore<R, R(MtObject::*)(_P0, _P1, _P2)>
{
public:
    R operator()(_P0 p0, _P1 p1, _P2 p2);
};

template <>
class cDelegate_4<void, cpSequenceCtrl*, unsigned int, unsigned int, unsigned short> : public cDelegateCore<void, void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>
{
public:
    void operator()(cpSequenceCtrl* p0, unsigned int p1, unsigned int p2, unsigned short p3);
};

template <>
class cDelegate_6<void, unsigned int, unsigned int, float, float, float, unsigned int> : public cDelegateCore<void, void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>
{
public:
    void operator()(unsigned int p0, unsigned int p1, float p2, float p3, float p4, unsigned int p5);
};

inline void* cDelegateBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDelegateBase::cDelegateBase() {
}

inline void* cDelegateBase::cNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDelegateBase::cNode::cNode() {
    this->mpThis = nullptr;
    this->mFuncName = "";
}

inline cDelegateCore<MtVector3, MtVector3 (MtObject::*)()>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<bool, bool (MtObject::*)()>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<bool, bool (MtObject::*)(int)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<bool, bool (MtObject::*)(nKeyCommand::stGenericParam &)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<bool, bool (MtObject::*)(unsigned int, unsigned int, MOT_TYPE)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateBase::cNodeT<unsigned int(MtObject::*)()>* cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::getNodeAt(u32 idx) {
    return (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) ? &mpArray[idx] : nullptr;
}

inline MtObject* cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::getObjectAt(u32 idx) {
    return (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) ? mpArray[idx].mpThis : nullptr;
}

inline cDelegateCore<unsigned int, unsigned int (MtObject::*)(MtVector3 &, MtVector3 &)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<void, void (MtObject::*)()>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline u32 cDelegateCore<void, void (MtObject::*)()>::length() {
    // unproven
    return mArrayLength;
}

inline cDelegateBase::cNodeT<void(MtObject::*)()>* cDelegateCore<void, void (MtObject::*)()>::getNodeAt(u32 idx) {
    return (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) ? &mpArray[idx] : nullptr;
}

inline MtObject* cDelegateCore<void, void (MtObject::*)()>::getObjectAt(u32 idx) {
    return (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) ? mpArray[idx].mpThis : nullptr;
}

inline cDelegateCore<void, void (MtObject::*)(cUnitDieInfo &)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateBase::cNodeT<void(MtObject::*)(cUnitDieInfo&)>* cDelegateCore<void, void (MtObject::*)(cUnitDieInfo &)>::getNodeAt(u32 idx) {
    return (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) ? &mpArray[idx] : nullptr;
}

inline cDelegateCore<void, void (MtObject::*)(cWallHitInfo &)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateCore<void, void (MtObject::*)(const MtVector3 &)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateCore<void, void (MtObject::*)(cpActionManager *)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateBase::cNodeT<void(MtObject::*)(cpActionManager*)>* cDelegateCore<void, void (MtObject::*)(cpActionManager *)>::getNodeAt(u32 idx) {
    if (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) {
        return &mpArray[idx];
    }
    return nullptr;
}

inline cDelegateCore<void, void (MtObject::*)(cpInput *)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<void, void (MtObject::*)(cpSequenceCtrl *, unsigned int, unsigned int, unsigned short)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<void, void (MtObject::*)(int)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateCore<void, void (MtObject::*)(sCollision::TriangleInfo &)>::cDelegateCore() : mpArray(nullptr), mArrayLength(0) {
}

inline cDelegateBase::cNodeT<void(MtObject::*)(sCollision::TriangleInfo&)>* cDelegateCore<void, void (MtObject::*)(sCollision::TriangleInfo &)>::getNodeAt(u32 idx) {
    if (mpArray[idx].mpThis != nullptr && mpArray[idx].mpFunc != nullptr) {
        return &mpArray[idx];
    }
    return nullptr;
}

inline cDelegateCore<void, void (MtObject::*)(uModel::Joint *, uModel *, uCnsEdit *)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

inline cDelegateCore<void, void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::cDelegateCore() {
    mpArray = nullptr;
    mArrayLength = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

template <typename F>
inline cDelegateBase::cNodeT<F>::cNodeT() {
    mpThis = nullptr;
    mpFunc = nullptr;
    mFuncName = "";
}

template <typename R>
inline R cDelegate_0<R>::executeAt(u32 index) {
    unsigned int ret = 0;
    cDelegateBase::cNodeT<unsigned int (MtObject::*)()>* pNode = this->getNodeAt(index);
    if (pNode != nullptr) {
        ret = (pNode->mpThis->*pNode->mpFunc)();
    }
    return ret;
}

template <typename R>
inline R cDelegate_0<R>::operator()() {
    u32 Num = this->mArrayLength;
    for (u32 i = 0; i < Num; i++) {
        if (this->getNodeAt(i) != nullptr) {
            (this->getNodeAt(i)->mpThis->*this->getNodeAt(i)->mpFunc)();
        }
    }
}

template <typename R, typename _P0>
inline R cDelegate_1<R, _P0>::operator()(_P0 p0) {
    u32 Num = this->mArrayLength;
    for (u32 i = 0; i < Num; i++) {
        if (this->getNodeAt(i) != nullptr) {
            (this->getNodeAt(i)->mpThis->*this->getNodeAt(i)->mpFunc)(p0);
        }
    }
}

template <typename F>
inline void cDelegateCore<unsigned int, unsigned int(MtObject::*)()>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<unsigned int (MtObject::*)()>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<unsigned int (MtObject::*)()>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<unsigned int (MtObject::*)()>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)()>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)()>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)()>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)()>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)()>::remove(MtObject* pObj, F pFunc) {
    cDelegateBase::cNodeT<void(MtObject::*)()>* pRemoveNode = nullptr;
    for (u32 i = 0; i < mArrayLength; i++) {
        cDelegateBase::cNodeT<void(MtObject::*)()>* pNode = &mpArray[i];
        if (pNode->mpThis == pObj && pNode->mpFunc == pFunc) {
            pRemoveNode = pNode;
            break;
        }
    }
    if (pRemoveNode != nullptr) {
        pRemoveNode->mpThis = nullptr;
        pRemoveNode->mFuncName = nullptr;
        pRemoveNode->mpFunc = nullptr;
        shrink();
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(cUnitDieInfo&)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(cUnitDieInfo&)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(cUnitDieInfo&)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(cUnitDieInfo&)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(cWallHitInfo&)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(cWallHitInfo&)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(cWallHitInfo&)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(cWallHitInfo&)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(cpActionManager*)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    if (mpArray == nullptr) {
        resize(mArrayLength + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(cpActionManager*)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    } else {
        for (u32 i = 0; i < mArrayLength; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(cpActionManager*)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
        }
        u32 OldArrayLength = mArrayLength;
        resize(OldArrayLength + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[OldArrayLength].mpThis = pObj;
            mpArray[OldArrayLength].mpFunc = static_cast<void (MtObject::*)(cpActionManager*)>(pFunc);
            mpArray[OldArrayLength].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(cpInput*)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(cpInput*)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(cpInput*)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(cpInput*)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(cpSequenceCtrl*, unsigned int, unsigned int, unsigned short)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(int)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    if (mpArray == nullptr) {
        resize(mArrayLength + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(int)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    } else {
        for (u32 i = 0; i < mArrayLength; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(int)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
        }
        u32 OldArrayLength = mArrayLength;
        resize(OldArrayLength + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[OldArrayLength].mpThis = pObj;
            mpArray[OldArrayLength].mpFunc = static_cast<void (MtObject::*)(int)>(pFunc);
            mpArray[OldArrayLength].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(uDDOModel*)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(uDDOModel*)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(uDDOModel*)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(uDDOModel*)>::remove(MtObject* pObj, F pFunc) {
    cDelegateBase::cNodeT<void(MtObject::*)(uDDOModel*)>* pRemoveNode = nullptr;
    for (u32 i = 0; i < mArrayLength; i++) {
        cDelegateBase::cNodeT<void(MtObject::*)(uDDOModel*)>* pNode = &mpArray[i];
        if (pNode->mpThis == pObj && pNode->mpFunc == pFunc) {
            pRemoveNode = pNode;
            break;
        }
    }
    if (pRemoveNode != nullptr) {
        pRemoveNode->mpThis = nullptr;
        pRemoveNode->mFuncName = nullptr;
        pRemoveNode->mpFunc = nullptr;
        shrink();
    }
}

template <typename F>
inline void cDelegateCore<void, void(MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::add(MtObject* pObj, F pFunc, MT_CTSTR name) {
    const u32 BuffAdd = 1;
    u32 num = mArrayLength;
    if (mpArray != nullptr) {
        u32 index = 0;
        for (u32 i = 0; i < num; i++) {
            if (mpArray[i].mpFunc == nullptr) {
                mpArray[i].mpThis = pObj;
                mpArray[i].mpFunc = static_cast<void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>(pFunc);
                mpArray[i].mFuncName = name;
                return;
            }
            index = num;
        }
        resize(index + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[index].mpThis = pObj;
            mpArray[index].mpFunc = static_cast<void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>(pFunc);
            mpArray[index].mFuncName = name;
        }
    } else {
        resize(num + BuffAdd);
        if (mpArray != nullptr) {
            mpArray[0].mpThis = pObj;
            mpArray[0].mpFunc = static_cast<void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>(pFunc);
            mpArray[0].mFuncName = name;
        }
    }
}

inline MtAllocator* cDelegateBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDelegateBase::DTI);
}

inline void* cDelegateBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDelegateBase::DTI)->memAlloc(sz, align, ::cDelegateBase::DTI.::MtDTI::getID());
}

inline MtAllocator* cDelegateBase::cNode::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDelegateBase::cNode::DTI);
}

inline void* cDelegateBase::cNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDelegateBase::cNode::DTI)->memAlloc(sz, align, ::cDelegateBase::cNode::DTI.::MtDTI::getID());
}
