#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollection.h"
#include "MtDTI.h"
#include "MtDtiSelecter.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class sCollision;

// Declarations
namespace MtCollisionUtil { class MtArrayBasicBase; }
namespace MtCollisionUtil { class MtArrayEx; }
namespace MtCollisionUtil { struct MtDataPtr32; }
namespace MtCollisionUtil { class MtDtiObject; }
namespace MtCollisionUtil { class MtDtiSelecter; }
namespace MtCollisionUtil { class MtDtiSelecterIntermediate; }
namespace MtCollisionUtil { class MtFuncBase; }
namespace MtCollisionUtil { template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul> class MtArrayTemplate; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace MtCollisionUtil {
    class MtArrayBasicBase
    {
        friend class ::sCollision;
    public:
        MtArrayBasicBase();
        virtual ~MtArrayBasicBase() {}
        virtual void clear();  // vtable slot 2
        u32 length() const;
        u32 capacity() const;
        static void* operator new(size_t);
        static void* operator new[](size_t);
        static void* operator new(size_t, void*);
        static void* operator new[](size_t, void*);
        static void operator delete(void* padr);
        static void operator delete[](void*);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
        static MtAllocator* getAllocator();
    protected:
        u32 mLength;  // offset: 0x8
        u32 mBufsiz;  // offset: 0xc
        void* mpParam;  // offset: 0x10
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    struct MtDataPtr32
    {
    public:
        void* ptr;  // offset: 0x0
        u32 param;  // offset: 0x8
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    class MtDtiObject : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MtDtiObject(const MtDTI* pDTI);
        virtual ~MtDtiObject();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void createPropertyEx(MtPropertyList& s, u32 AddAttribute);
        const MtDTI* getRegistDTI() const;
        void registDTI(const MtDTI* pRegistDTI);
        MT_CTSTR getRegistDTIName() const;
        void registDTIName(MtString& NewDTIName);
        u32 getRegistDTI_ID() const;
        void registDTI_ID(u32 NewDTI_ID);
        void copy(MtCollisionUtil::MtDtiObject& src);
    protected:
        const MtDTI* mpRegistDTI;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    class MtDtiSelecterIntermediate : public ::MtDtiSelecter
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MtDtiSelecterIntermediate();
        virtual ~MtDtiSelecterIntermediate() {}
    public:
        static MyDTI DTI;
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    class MtFuncBase : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MtFuncBase();
        MtFuncBase(const MtCollisionUtil::MtFuncBase& f);
        virtual ~MtFuncBase();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MT_CTSTR getName();
        MtObject* getOwner();
        void setName(MT_CTSTR str);
        void setOwner(MtObject* pOwner);
        const MtCollisionUtil::MtFuncBase& operator=(const MtCollisionUtil::MtFuncBase& _src);
        void* memAlloc(size_t s);
        void memFree(void* padr);
        size_t memSize(void*);
    protected:
        void setNameForIO(MtString& str);
    protected:
        MT_CHAR* mpName;  // offset: 0x8
        MtObject* mpOwner;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
    class MtArrayTemplate : public MtCollisionUtil::MtArrayBasicBase
    {
    public:
        MtArrayTemplate();
        virtual ~MtArrayTemplate();
        inline type& add(type& obj);
        void deleteAll();
        void setLength(u32 set);
        void extendBuffer(u32 siz);
        type& at(u32 index);
        static void* operator new[](size_t sz);
        static void operator delete(void* padr);
        static void operator delete[](void* padr);
        void* memAlloc(size_t s);
        void memFree(void* padr);
        virtual void clear();  // vtable slot 2
        type& add(const type& obj);
        void reserve(u32 siz);
        type& operator[](u32 index);
        const type& at_const(u32 index) const;
        void erase(u32 index);
        type& getElem(u32 index);
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    class MtArrayEx : public ::MtArray
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MtArrayEx();
        virtual ~MtArrayEx();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void clear();
        void resize(u32 siz);
        void setAutoCreate(const MtDTI* pDti, bool f);
        virtual void setClass(MtObject* pObj, u32 index);  // vtable slot 6
        virtual MtObject* getClass(u32 index);  // vtable slot 7
    protected:
        void setClassForUI(MtObject* pObj, u32 index);
        MtObject* getClassforUI(u32 index);
        MT_CTSTR getElementDtiName();
        void setDummyString(MtString);
    protected:
        MtCollisionUtil::MtDtiObject mAutoCreateDTI;  // offset: 0x20
        bool mAutoCreate;  // offset: 0x30
    public:
        static MyDTI DTI;
    };
}  // namespace MtCollisionUtil

namespace MtCollisionUtil {
    class MtDtiSelecter : public MtCollisionUtil::MtDtiSelecterIntermediate
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MtDtiSelecter();
        virtual ~MtDtiSelecter() {}
    public:
        static MyDTI DTI;
    };
}  // namespace MtCollisionUtil

inline u32 MtCollisionUtil::MtArrayBasicBase::length() const {
    return this->mLength;
}

inline void* MtCollisionUtil::MtArrayEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtCollisionUtil::MtDtiObject::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtCollisionUtil::MtDtiSelecter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtCollisionUtil::MtDtiSelecter::MtDtiSelecter() {
}

inline void* MtCollisionUtil::MtDtiSelecterIntermediate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtCollisionUtil::MtDtiSelecterIntermediate::MtDtiSelecterIntermediate() {
}

inline void* MtCollisionUtil::MtFuncBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtCollisionUtil::MtFuncBase::MtFuncBase() {
    this->mpName = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::clear() {
    const bool FlgClassMode = _flag_class_mode;
    type* pArray = static_cast<type*>(mpParam);
    if (pArray != nullptr) {
        if (FlgClassMode) {
            delete[] pArray;
        } else {
            memFree(pArray);
        }
        mpParam = nullptr;
    }
    mLength = 0;
    mBufsiz = 0;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::~MtArrayTemplate() {
    clear();
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::extendBuffer(u32 siz) {
    const bool FlgClassMode = _flag_class_mode;
    type* ptmp = FlgClassMode ? new type[siz] : static_cast<type*>(memAlloc(sizeof(type) * siz));
    type* pArray = static_cast<type*>(this->mpParam);
    const u32 LoopNum = (this->mLength > siz) ? siz : this->mLength;
    for (u32 i = 0; i < LoopNum; i++) {
        ptmp[i] = pArray[i];
    }
    if (pArray != nullptr) {
        if (FlgClassMode) {
            delete[] pArray;
        } else {
            memFree(pArray);
        }
        this->mpParam = nullptr;
    }
    this->mpParam = ptmp;
    this->mBufsiz = siz;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::MtArrayTemplate() {
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline const type& MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::at_const(u32 index) const {
    return static_cast<const type*>(this->mpParam)[index];
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline type& MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::add(type& obj) {
    // unproven
    if (this->mLength >= this->mBufsiz) {
        extendBuffer((this->mBufsiz + 1) * _extend_buffer_over_mul);
    }
    type* pArray = static_cast<type*>(this->mpParam);
    type& buf = pArray[this->mLength++];
    buf = obj;
    return buf;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::operator delete(void* padr) {
    MtMemory::getAllocator(4)->memFree(padr);
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void* MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::operator new[](size_t sz) {
    return MtMemory::getAllocator(MtMemoryAllocator::COLLISION)->memAlloc(sz, 16);
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline type& MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::add(const type& obj) {
    if (this->mLength >= this->mBufsiz) {
        extendBuffer((this->mBufsiz + 1) * _extend_buffer_over_mul);
    }
    type* pArray = static_cast<type*>(this->mpParam);
    type& buf = pArray[this->mLength++];
    buf = obj;
    return buf;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline type& MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::at(u32 index) {
    type* pArray = static_cast<type*>(this->mpParam);
    return pArray[index];
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline type& MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::operator[](u32 index) {
    type* pArray = static_cast<type*>(mpParam);
    return pArray[index];
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::deleteAll() {
    type* pArray = static_cast<type*>(mpParam);
    mpParam = nullptr;
    mLength = 0;
    mBufsiz = 0;
    if (pArray != nullptr) {
        memFree(pArray);
    }
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::erase(u32 index) {
    char** pArray = static_cast<char**>(mpParam);
    for (u32 i = index + 1; i < mLength; i++) {
        pArray[i - 1] = pArray[i];
    }
    mLength--;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::memFree(void* padr) {
    MtMemory::getAllocator(4)->memFree(padr);
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::reserve(u32 siz) {
    if (this->mBufsiz < siz) {
        extendBuffer(siz);
    }
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::setLength(u32 set) {
    this->mLength = set;
}

template <typename type, bool _flag_class_mode, unsigned int _extend_buffer_over_mul>
inline void* MtCollisionUtil::MtArrayTemplate<type, _flag_class_mode, _extend_buffer_over_mul>::memAlloc(size_t s) {
    // unproven
    return MtMemory::getAllocator(4)->memAlloc(s, 16);
}

inline MtCollisionUtil::MtArrayBasicBase::MtArrayBasicBase() : mLength(0), mBufsiz(0), mpParam(nullptr) {
}

inline MtCollisionUtil::MtArrayEx::MtArrayEx() : MtArray(), mAutoCreateDTI(nullptr), mAutoCreate(false) {
}

inline void MtCollisionUtil::MtArrayEx::clear() {
    if (isAutoDelete()) {
        MtObject** buffer = getBuffer();
        const u32 num = length();
        for (u32 i = 0; i < num; i++) {
            if (buffer[i] != nullptr) {
                delete buffer[i];
                buffer[i] = nullptr;
            }
        }
    }
    MtArray::clear(true);
}

inline void MtCollisionUtil::MtArrayEx::setAutoCreate(const MtDTI* pDti, bool f) {
    // unproven
    mAutoCreateDTI.registDTI(pDti);
    mAutoCreate = f;
}

inline void MtCollisionUtil::MtFuncBase::memFree(void* padr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncBase::DTI)->memFree(padr);
}

__attribute__((used)) inline MtCollisionUtil::MtFuncBase::~MtFuncBase() {
    // unproven
    if (mpName != nullptr) {
        memFree(mpName);
    }
}

inline void MtCollisionUtil::MtArrayEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtArrayEx::DTI)->memFree(p_addr);
}

inline void MtCollisionUtil::MtDtiObject::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtDtiObject::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtDtiSelecter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtDtiSelecter::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtDtiSelecter::DTI.::MtDTI::mID);
}

inline void* MtCollisionUtil::MtDtiSelecterIntermediate::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtDtiSelecterIntermediate::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtDtiSelecterIntermediate::DTI.::MtDTI::mID);
}

inline void MtCollisionUtil::MtDtiSelecterIntermediate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtDtiSelecterIntermediate::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtFuncBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncBase::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFuncBase::DTI.::MtDTI::mID);
}
