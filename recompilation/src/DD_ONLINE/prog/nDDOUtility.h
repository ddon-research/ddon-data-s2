#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class MtVector3;
class MtVector4;
class uGUIBase;

// Declarations
namespace nDDOUtility { template <typename T, unsigned int N> class cArray; }
namespace nDDOUtility { template <unsigned int BIT_NUM> class cBitSet; }
namespace nDDOUtility { template <typename T, typename UI> class cKeyFrameValue; }
namespace nDDOUtility { template <typename T> class cNoObjectArray; }
namespace nDDOUtility { template <typename T> class cObjectFunc; }
namespace nDDOUtility { template <unsigned int NODE> class cRNSpline; }
namespace nDDOUtility { template <typename T> class cScopedPtr; }
namespace nDDOUtility { class cRNSplineBase; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using size_type = u32;
using u8 = unsigned char;

namespace nDDOUtility {

    // Forward declarations
    class cRNSplineBase;

    class cRNSplineBase
    {
    public:
        struct stSplineData;
    public:
        struct stSplineData
        {
        public:
            MtVector3 position;  // offset: 0x0
            MtVector3 velocity;  // offset: 0x10
            f32 distance;  // offset: 0x20
        };
    public:
        cRNSplineBase();
        virtual ~cRNSplineBase();
        void init();
        virtual void addNode(const MtVector3& pos);  // vtable slot 2
        void buildSpline();
        MtVector3 getPosition(f32 time);
        f32 getMaxDistance() const;
        f32 getNodeCount() const;
    protected:
        MtVector3 getStartVelocity(s32 index);
        MtVector3 getEndVelocity(s32 index);
    public:
        virtual stSplineData* getNodePtr() = 0;  // vtable slot 3
    private:
        f32 mMaxDistance;  // offset: 0x8
        s32 mMaxNodeNum;  // offset: 0xc
        s32 mNodeCount;  // offset: 0x10
    };

    void setFileName(const MtString& src, MT_CHAR* dst);
    void setFileName(const MtString& src, MtString& dst);
    void requestOnTutorialFlg(s32 questTarget);
    void arraySuffle(MtArray& dst, s32 begin, s32 end);
    void getParentDirName(MT_CTSTR filePath, MT_CHAR* dirPath);
    template <typename T> void updateUnitPtr(T* * ppUnit);
    template <typename T> void arrayCopy(MtTypedArray<T>& dst, const MtTypedArray<T>& src);
    template <typename T> void updateUnitPtrArrayErase(MtTypedArray<T>* pArray);

}  // namespace nDDOUtility

namespace nDDOUtility {
    template <typename T, unsigned int N>
    class cArray
    {
    public:
        using reference = T&;
        using const_reference = const T&;
        using value_type = T;
    public:
        reference operator[](size_type i);
        const_reference operator[](size_type i) const;
        static size_type size();
        void fill(const T& value);
        void copy(const nDDOUtility::cArray<T, N>& other);
        value_type* data();
    public:
        T elems[N];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <unsigned int BIT_NUM>
    class cBitSet
    {
    public:
        enum
        {
            AR_NUM = (BIT_NUM + 31) / 32,
        };
    public:
        cBitSet();
        cBitSet(u32 val0);
        ~cBitSet() {
        }
        cBitSet& operator=(const cBitSet& r);
        bool check(u32 bit) const;
        bool checkOr(const cBitSet& src) const;
        bool checkOr(u32 no0, u32 no1) const;
        bool checkOr(u32 no0, u32 no1, u32 no2) const;
        bool checkAnd(const cBitSet& src) const;
        bool checkNone() const;
        void set(u32 bit);
        void set(const cBitSet& src);
        void set(u32, u32);
        void set(u32, u32, u32);
        void off(u32 bit);
        void andEq(const cBitSet& src);
        bool eq(const cBitSet&);
        void onoff(u32 bit, bool on);
        void clear();
        void clear(u8 val);
        u32 searchEmpty() const;
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr() {
            return mBit;
        }
    private:
        u32 mBit[AR_NUM];
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<11>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        nDDOUtility::cBitSet<11>& operator=(const nDDOUtility::cBitSet<11>& r);
        bool check(u32 bit) const;
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<12>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        static u32 getArrayNum();
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<14>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        nDDOUtility::cBitSet<14>& operator=(const nDDOUtility::cBitSet<14>& r);
        bool check(u32 bit) const;
        bool checkOr(u32 no0, u32 no1) const;
        void set(u32 bit);
        void clear();
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<1664>
    {
    public:
        enum
        {
            AR_NUM = 52,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
    private:
        u32 mBit[52];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<16>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<17>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void onoff(u32 bit, bool on);
        void clear();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<1>
    {
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void onoff(u32 bit, bool on);
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<22>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        nDDOUtility::cBitSet<22>& operator=(const nDDOUtility::cBitSet<22>& r);
        bool check(u32 bit) const;
        void clear(u8 val);
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<252>
    {
    public:
        cBitSet();
        ~cBitSet();
    private:
        u32 mBit[8];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<2>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        nDDOUtility::cBitSet<2>& operator=(const nDDOUtility::cBitSet<2>& r);
        bool check(u32 bit) const;
        void set(u32 bit);
        void clear();
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<33>
    {
    public:
        enum
        {
            AR_NUM = 2,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        static u32 getArrayNum();
        u32* toArrayPtr();
    private:
        u32 mBit[2];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<3>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        cBitSet(u32 val0);
        ~cBitSet();
        nDDOUtility::cBitSet<3>& operator=(const nDDOUtility::cBitSet<3>& r);
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void onoff(u32 bit, bool on);
        void clear();
        static u32 getArrayNum();
        u32 getArrayData(u32 index) const;
        u32* toArrayPtr();
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<4096>
    {
    public:
        enum
        {
            AR_NUM = 128,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
    private:
        u32 mBit[128];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<46>
    {
    public:
        enum
        {
            AR_NUM = 2,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
    private:
        u32 mBit[2];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<512>
    {
    public:
        enum
        {
            AR_NUM = 16,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
    private:
        u32 mBit[16];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<59>
    {
    public:
        enum
        {
            AR_NUM = 2,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void clear();
    private:
        u32 mBit[2];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<5>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        void clear();
        u32 calcBitNum32(u32 Flag) const;
        u32 calcBitNum() const;
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<7>
    {
    public:
        cBitSet();
        ~cBitSet();
        bool check(u32 bit) const;
        void set(u32 bit);
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cBitSet<8>
    {
    public:
        enum
        {
            AR_NUM = 1,
        };
    public:
        cBitSet();
        ~cBitSet();
        nDDOUtility::cBitSet<8>& operator=(const nDDOUtility::cBitSet<8>& r);
        bool check(u32 bit) const;
        void set(u32 bit);
        void off(u32 bit);
        bool eq(const nDDOUtility::cBitSet<8>& src);
        void onoff(u32 bit, bool on);
        void clear();
        u32 getArrayData(u32 index) const;
        u32 calcBitNum32(u32 Flag) const;
        u32 calcBitNum() const;
    private:
        u32 mBit[1];  // offset: 0x0
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cKeyFrameValue<MtVector4, MtObject> : public ::MtObject
    {
    public:
        class MyDTI;
        struct stKeyValue;
    public:
        using value_type = MtVector4;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct stKeyValue
        {
        public:
            stKeyValue();
        public:
            f32 key;  // offset: 0x0
            nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::value_type value;  // offset: 0x10
        };
    public:
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        cKeyFrameValue();
        virtual ~cKeyFrameValue();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const nDDOUtility::cKeyFrameValue<MtVector4, MtObject>& operator=(const nDDOUtility::cKeyFrameValue<MtVector4, MtObject>& r);
        value_type getValue(f32 key) const;
    public:
        u32 keyNum;  // offset: 0x8
        stKeyValue value[8];  // offset: 0x10
        static MyDTI DTI;
        static const u32 MAX_KEY_NUM = 8;
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <>
    class cKeyFrameValue<float, MtObject> : public ::MtObject
    {
    public:
        class MyDTI;
        struct stKeyValue;
    public:
        using value_type = float;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct stKeyValue
        {
        public:
            stKeyValue();
        public:
            f32 key;  // offset: 0x0
            nDDOUtility::cKeyFrameValue<f32, MtObject>::value_type value;  // offset: 0x4
        };
    public:
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        cKeyFrameValue();
        virtual ~cKeyFrameValue();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const nDDOUtility::cKeyFrameValue<float, MtObject>& operator=(const nDDOUtility::cKeyFrameValue<float, MtObject>& r);
        nDDOUtility::cKeyFrameValue<f32, MtObject>::value_type getValue(f32 key) const;
    public:
        u32 keyNum;  // offset: 0x8
        stKeyValue value[8];  // offset: 0xc
        static MyDTI DTI;
        static const u32 MAX_KEY_NUM = 8;
    };
}  // namespace nDDOUtility

inline nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::cKeyFrameValue() {
    keyNum = 1u;
}

inline nDDOUtility::cKeyFrameValue<float, MtObject>::stKeyValue::stKeyValue() : key(0.0f), value(0.0f) {
}

inline nDDOUtility::cKeyFrameValue<float, MtObject>::cKeyFrameValue() {
    keyNum = 1u;
}

namespace nDDOUtility {
    template <typename T>
    class cNoObjectArray
    {
        friend class ::uGUIBase;
    public:
        cNoObjectArray();
        virtual ~cNoObjectArray();
        void setAutoDelete(bool f);
        bool isAutoDelete() const;
        void add(T* pobj);
        T* & operator[](u32 index);
        u32 length() const;
        void clear(bool buffree);
        void deleteAll(bool buffree);
        void erase(u32 index);
        static MtAllocator* getAllocator();
        static void operator delete(void* padr);
    private:
        void extendBuffer(u32 siz);
    private:
        u32 mLength;  // offset: 0x8
        u32 mBufsiz;  // offset: 0xc
        bool mAutoDelete;  // offset: 0x10
        T* * mpArray;  // offset: 0x18
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <typename T>
    class cObjectFunc
    {
    public:
        cObjectFunc();
        void setFunc(MtObject*, T);
    private:
        MtObject* mpThis;  // offset: 0x0
        T mFunc;  // offset: 0x8
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <unsigned int NODE>
    class cRNSpline : public nDDOUtility::cRNSplineBase
    {
    public:
        cRNSpline();
        virtual ~cRNSpline();
        virtual void addNode(const MtVector3& pos);  // vtable slot 2
        virtual nDDOUtility::cRNSplineBase::stSplineData* getNodePtr();  // vtable slot 3
    private:
        nDDOUtility::cRNSplineBase::stSplineData mNode[8];  // offset: 0x20
    };
}  // namespace nDDOUtility

namespace nDDOUtility {
    template <typename T>
    class cScopedPtr
    {
    public:
        cScopedPtr();
        ~cScopedPtr();
        void set(T* p);
        void clear();
        T* operator=(T* p);
        T* get();
    public:
        T* mpInst;  // offset: 0x0
    };
}  // namespace nDDOUtility

#include <float.h>
#include <string.h>
inline nDDOUtility::cBitSet<11>::cBitSet() {
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<11>::~cBitSet() {
}

inline nDDOUtility::cBitSet<14>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<14>::~cBitSet() {
    ;
}

inline bool nDDOUtility::cBitSet<11>::check(u32 bit) const {
    if (bit < 11u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline u32 nDDOUtility::cBitSet<11>::getArrayData(u32 index) const {
    return mBit[index];
}

inline nDDOUtility::cBitSet<12>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<12>::~cBitSet() {
    // unproven
    ;
}

inline bool nDDOUtility::cBitSet<12>::check(u32 bit) const {
    if (bit < 12u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline nDDOUtility::cBitSet<14>& nDDOUtility::cBitSet<14>::operator=(const nDDOUtility::cBitSet<14>& r) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = r.getArrayData(i);
    }
    return *this;
}

inline bool nDDOUtility::cBitSet<14>::check(u32 bit) const {
    return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
}

inline bool nDDOUtility::cBitSet<14>::checkOr(u32 no0, u32 no1) const {
    return check(no0) || check(no1);
}

inline void nDDOUtility::cBitSet<14>::set(u32 bit) {
    u32 index = bit / 32u;
    u32 b = bit % 32u;
    mBit[index] |= 1u << b;
}

inline void nDDOUtility::cBitSet<14>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline u32 nDDOUtility::cBitSet<14>::getArrayData(u32 index) const {
    return mBit[index];
}

inline u32* nDDOUtility::cBitSet<14>::toArrayPtr() {
    return mBit;
}

inline nDDOUtility::cBitSet<1664>::cBitSet() {
    // unproven
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<1664>::~cBitSet() {
    // unproven
    ;
}

inline void nDDOUtility::cBitSet<1664>::set(u32 bit) {
    
    if (bit < 1664u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<1664>::off(u32 bit) {
    
    if (bit < 1664u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

inline bool nDDOUtility::cBitSet<16>::check(u32 bit) const {
    if (bit < 16u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<16>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline bool nDDOUtility::cBitSet<17>::check(u32 bit) const {
    u32 index = bit / 32;
    u32 b = bit % 32;
    return (mBit[index] & (1u << b)) != 0;
}

inline void nDDOUtility::cBitSet<17>::set(u32 bit) {
    // unproven
    u32 index = bit / 32;
    u32 b = bit % 32;
    mBit[index] |= 1u << b;
}

inline void nDDOUtility::cBitSet<17>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

inline nDDOUtility::cBitSet<1>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<1>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<1>::check(u32 bit) const {
    // unproven
    if (bit < 1u) {
        return (mBit[bit / 32u] & (1u << (bit % 32u))) != 0;
    }
    return false;
}

inline void nDDOUtility::cBitSet<1>::set(u32 bit) {
    u32 index = bit / 32u;
    u32 b = bit % 32u;
    mBit[index] |= 1u << b;
}

inline void nDDOUtility::cBitSet<1>::off(u32 bit) {
    if (bit < 1u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] &= ~(1u << b);
    }
}

inline void nDDOUtility::cBitSet<1>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

inline nDDOUtility::cBitSet<22>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<22>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<22>::check(u32 bit) const {
    if (bit < 22u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<22>::clear(u8 val) {
    mBit[0] = val ? 0xFFFFFFFFu : 0u;
}

inline u32 nDDOUtility::cBitSet<22>::getArrayData(u32 index) const {
    return mBit[index];
}

inline nDDOUtility::cBitSet<252>::cBitSet() {
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<252>::~cBitSet() {
}

inline nDDOUtility::cBitSet<2>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<2>::~cBitSet() {
}
inline bool nDDOUtility::cBitSet<2>::check(u32 bit) const {
    if (bit < 2u) {
        return (mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<2>::set(u32 bit) {
    if (bit < 2u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] |= 1u << b;
    }
}

inline void nDDOUtility::cBitSet<2>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline u32 nDDOUtility::cBitSet<2>::getArrayData(u32 index) const {
    return mBit[index];
}

inline nDDOUtility::cBitSet<33>::cBitSet() {
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<33>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<33>::check(u32 bit) const {
    // unproven
    if (bit < 33u) {
        u32 index = bit / 32u;
        u32 b = bit % 32u;
        return (mBit[index] & (1u << b)) != 0u;
    }
    return false;
}

inline nDDOUtility::cBitSet<3>::cBitSet() {
    // unproven
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<3>::cBitSet(u32 val0) {
    // unproven
    mBit[0] = val0;
}

inline nDDOUtility::cBitSet<3>::~cBitSet() {
}

inline nDDOUtility::cBitSet<3>& nDDOUtility::cBitSet<3>::operator=(const nDDOUtility::cBitSet<3>& r) {
    mBit[0] = r.mBit[0];
    return *this;
}

inline bool nDDOUtility::cBitSet<3>::check(u32 bit) const {
    if (bit < 3u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<3>::set(u32 bit) {
    if (bit < 3u) {
        const u32 index = bit / 32u;
        this->mBit[index] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<3>::off(u32 bit) {
    if (bit < 3u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

inline void nDDOUtility::cBitSet<3>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

inline void nDDOUtility::cBitSet<3>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline u32 nDDOUtility::cBitSet<3>::getArrayData(u32 index) const {
    return mBit[index];
}

inline nDDOUtility::cBitSet<4096>::cBitSet() {
    // unproven
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<4096>::~cBitSet() {
    // unproven
    ;
}

inline void nDDOUtility::cBitSet<4096>::set(u32 bit) {
    
    if (bit < 4096u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<4096>::off(u32 bit) {
    
    if (bit < 4096u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

inline nDDOUtility::cBitSet<46>::cBitSet() {
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<46>::~cBitSet() {
    // unproven
    ;
}

inline bool nDDOUtility::cBitSet<46>::check(u32 bit) const {
    if (bit < 46u) {
        return (mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<46>::set(u32 bit) {
    if (bit < 46u) {
        const u32 index = bit / 32u;
        this->mBit[index] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<46>::off(u32 bit) {
    if (bit < 46u) {
        const u32 index = bit / 32u;
        this->mBit[index] &= ~(1u << (bit % 32u));
    }
}

inline void nDDOUtility::cBitSet<46>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline nDDOUtility::cBitSet<512>::cBitSet() {
    // unproven
    memset(mBit, 0, sizeof(mBit));
}

inline nDDOUtility::cBitSet<512>::~cBitSet() {
    // unproven
    ;
}

inline bool nDDOUtility::cBitSet<512>::check(u32 bit) const {
    if (bit >= 512u) {
        return false;
    }
    u32 index = bit / 32;
    return (mBit[index] & (1u << (bit % 32))) != 0;
}

inline void nDDOUtility::cBitSet<512>::set(u32 bit) {
    
    if (bit < 512u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<512>::off(u32 bit) {
    
    if (bit < 512u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

inline bool nDDOUtility::cBitSet<59>::check(u32 bit) const {
    if (bit < 59u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<59>::set(u32 bit) {
    if (bit < 59u) {
        const u32 index = bit / 32u;
        mBit[index] |= 1u << (bit % 32u);
    }
}

inline void nDDOUtility::cBitSet<59>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline nDDOUtility::cBitSet<5>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<5>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<5>::check(u32 bit) const {
    // unproven
    if (bit < 5u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

inline void nDDOUtility::cBitSet<5>::set(u32 bit) {
    if (bit < 5u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] |= 1u << b;
    }
}

inline void nDDOUtility::cBitSet<5>::off(u32 bit) {
    if (bit < 5u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] &= ~(1u << b);
    }
}

inline void nDDOUtility::cBitSet<5>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

inline u32 nDDOUtility::cBitSet<5>::calcBitNum32(u32 Flag) const {
    Flag = (Flag & 0x55555555) + ((Flag >> 1) & 0x55555555);
    Flag = (Flag & 0x33333333) + ((Flag >> 2) & 0x33333333);
    Flag = (Flag & 0x0f0f0f0f) + ((Flag >> 4) & 0x0f0f0f0f);
    Flag = (Flag & 0x00ff00ff) + ((Flag >> 8) & 0x00ff00ff);
    return (Flag & 0x0000ffff) + ((Flag >> 16) & 0x0000ffff);
}

inline u32 nDDOUtility::cBitSet<5>::calcBitNum() const {
    u32 num = 0;
    for (u32 idx = 0; idx < AR_NUM; idx++) {
        num += calcBitNum32(mBit[idx]);
    }
    return num;
}

inline nDDOUtility::cBitSet<7>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<7>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<7>::check(u32 bit) const {
    u32 index = bit >> 5;
    u32 b = bit & 31;
    return (mBit[index] & (1u << b)) != 0;
}

inline void nDDOUtility::cBitSet<7>::set(u32 bit) {
    if (bit < 7u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

inline nDDOUtility::cBitSet<8>::cBitSet() {
    mBit[0] = 0u;
}

inline nDDOUtility::cBitSet<8>::~cBitSet() {
}

inline bool nDDOUtility::cBitSet<8>::check(u32 bit) const {
    // unproven
    if (bit < 8u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        return (mBit[index] & (1u << b)) != 0;
    }
    return false;
}

inline void nDDOUtility::cBitSet<8>::set(u32 bit) {
    // unproven
    if (bit < 8u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] |= 1u << b;
    }
}

inline void nDDOUtility::cBitSet<8>::off(u32 bit) {
    if (bit < 8u) {
        const u32 index = bit / 32u;
        const u32 b = bit % 32u;
        mBit[index] &= ~(1u << b);
    }
}

inline void nDDOUtility::cBitSet<8>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

inline u32 nDDOUtility::cBitSet<8>::getArrayData(u32 index) const {
    return mBit[index];
}

inline u32 nDDOUtility::cBitSet<8>::calcBitNum32(u32 Flag) const {
    Flag = (Flag & 0x55555555) + ((Flag >> 1) & 0x55555555);
    Flag = (Flag & 0x33333333) + ((Flag >> 2) & 0x33333333);
    Flag = (Flag & 0x0f0f0f0f) + ((Flag >> 4) & 0x0f0f0f0f);
    Flag = (Flag & 0x00ff00ff) + ((Flag >> 8) & 0x00ff00ff);
    return (Flag & 0x0000ffff) + ((Flag >> 16) & 0x0000ffff);
}

inline u32 nDDOUtility::cBitSet<8>::calcBitNum() const {
    u32 num = 0;
    for (u32 idx = 0; idx < AR_NUM; idx++) {
        num += calcBitNum32(mBit[idx]);
    }
    return num;
}

inline nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::~cKeyFrameValue() {
}

inline nDDOUtility::cKeyFrameValue<f32, MtObject>::value_type nDDOUtility::cKeyFrameValue<f32, MtObject>::getValue(f32 key) const {
    switch (keyNum) {
    case 0:
        return value[0].value;
    case 1:
        return value[0].value;
    }
    const u32 last = keyNum - 1;
    if (key >= value[last].key) {
        return value[last].value;
    }
    if (key <= value[0].key) {
        return value[0].value;
    }
    u32 i = 0;
    for (; i < last; i++) {
        if (key <= value[i + 1].key) {
            break;
        }
    }
    if (i >= last) {
        return value[i].value;
    }
    f32 rate = value[i + 1].key - value[i].key;
    if (rate <= FLT_EPSILON) {
        return value[i + 1].value;
    }
    rate = (key - value[i].key) / rate;
    return rate * (value[i + 1].value - value[i].value) + value[i].value;
}

inline nDDOUtility::cKeyFrameValue<float, MtObject>::~cKeyFrameValue() {
}

template <> inline nDDOUtility::cBitSet<10>::cBitSet() {
    mBit[0] = 0u;
}

template <> inline bool nDDOUtility::cBitSet<10>::check(u32 bit) const {
    if (bit >= 10u) {
        return false;
    }
    return (mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
}

template <> inline bool nDDOUtility::cBitSet<10>::checkNone() const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if (mBit[i] != 0) {
            return false;
        }
    }
    return true;
}

template <> inline void nDDOUtility::cBitSet<10>::set(u32 bit) {
    if (bit < 10u) {
        u32 index = bit / 32u;
        u32 b = bit % 32u;
        mBit[index] |= 1u << b;
    }
}

template <> inline void nDDOUtility::cBitSet<10>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

template <> inline nDDOUtility::cBitSet<128>::cBitSet() {
    mBit[0] = 0u;
    mBit[1] = 0u;
    mBit[2] = 0u;
    mBit[3] = 0u;
}

template <> inline nDDOUtility::cBitSet<128>::cBitSet(u32 val0) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
    if (val0 < 128u) {
        u32 index = val0 / 32u;
        u32 b = val0 % 32u;
        mBit[index] |= 1u << b;
    }
}

template <> inline nDDOUtility::cBitSet<128>& nDDOUtility::cBitSet<128>::operator=(const nDDOUtility::cBitSet<128>& r) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = r.mBit[i];
    }
    return *this;
}

template <> inline bool nDDOUtility::cBitSet<128>::check(u32 bit) const {
    if (bit < 128u) {
        const u32 index = bit / 32u;
        return (mBit[index] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

template <> inline bool nDDOUtility::cBitSet<128>::checkOr(const nDDOUtility::cBitSet<128>& src) const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if ((mBit[i] & src.mBit[i]) != 0) { return true; }
    }
    return false;
}

template <> inline bool nDDOUtility::cBitSet<128>::checkOr(u32 no0, u32 no1) const {
    return check(no0) || check(no1);
}

template <> inline bool nDDOUtility::cBitSet<128>::checkOr(u32 no0, u32 no1, u32 no2) const {
    return check(no0) || check(no1) || check(no2);
}

template <> inline bool nDDOUtility::cBitSet<128>::checkAnd(const nDDOUtility::cBitSet<128>& src) const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if (src.mBit[i] != (mBit[i] & src.mBit[i])) {
            return false;
        }
    }
    return true;
}

template <> inline bool nDDOUtility::cBitSet<128>::checkNone() const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if (mBit[i] != 0) {
            return false;
        }
    }
    return true;
}

template <> inline void nDDOUtility::cBitSet<128>::set(u32 bit) {
    if (bit < 128u) {
        u32 index = bit / 32u;
        u32 b = bit % 32u;
        mBit[index] |= 1u << b;
    }
}

template <> inline void nDDOUtility::cBitSet<128>::set(const nDDOUtility::cBitSet<128>& src) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] |= src.mBit[i];
    }
}

template <> inline void nDDOUtility::cBitSet<128>::off(u32 bit) {
    
    if (bit < 128u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline void nDDOUtility::cBitSet<128>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

template <> inline void nDDOUtility::cBitSet<128>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

template <> inline u32 nDDOUtility::cBitSet<128>::getArrayData(u32 index) const {
    return mBit[index];
}

template <> inline nDDOUtility::cBitSet<256>::cBitSet() {
    mBit[0] = 0u;
    mBit[1] = 0u;
    mBit[2] = 0u;
    mBit[3] = 0u;
    mBit[4] = 0u;
    mBit[5] = 0u;
    mBit[6] = 0u;
    mBit[7] = 0u;
}

template <> inline bool nDDOUtility::cBitSet<256>::check(u32 bit) const {
    if (bit < 256u) {
        u32 index = bit / 32;
        return (mBit[index] & (1u << (bit % 32))) != 0;
    }
    return false;
}

template <> inline bool nDDOUtility::cBitSet<256>::checkNone() const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if (mBit[i] != 0) {
            return false;
        }
    }
    return true;
}

template <> inline void nDDOUtility::cBitSet<256>::set(u32 bit) {
    
    if (bit < 256u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

template <> inline void nDDOUtility::cBitSet<256>::off(u32 bit) {
    
    if (bit < 256u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline nDDOUtility::cBitSet<32>::cBitSet() {
    mBit[0] = 0u;
}

template <> inline nDDOUtility::cBitSet<32>& nDDOUtility::cBitSet<32>::operator=(const nDDOUtility::cBitSet<32>& r) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = r.mBit[i];
    }
    return *this;
}

template <> inline bool nDDOUtility::cBitSet<32>::check(u32 bit) const {
    if (bit < 32u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

template <> inline void nDDOUtility::cBitSet<32>::set(u32 bit) {
    if (bit < 32u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

template <> inline void nDDOUtility::cBitSet<32>::off(u32 bit) {
    if (bit < 32u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline void nDDOUtility::cBitSet<32>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

template <> inline void nDDOUtility::cBitSet<32>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

template <> inline void nDDOUtility::cBitSet<32>::clear(u8 val) {
    mBit[0] = val ? 0xFFFFFFFFu : 0u;
}

template <> inline u32 nDDOUtility::cBitSet<32>::getArrayData(u32 index) const {
    return mBit[index];
}

template <> inline nDDOUtility::cBitSet<4>::cBitSet() {
    mBit[0] = 0u;
}

template <> inline nDDOUtility::cBitSet<4>& nDDOUtility::cBitSet<4>::operator=(const nDDOUtility::cBitSet<4>& r) {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = r.mBit[i];
    }
    return *this;
}

template <> inline bool nDDOUtility::cBitSet<4>::check(u32 bit) const {
    if (bit < 4u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

template <> inline void nDDOUtility::cBitSet<4>::set(u32 bit) {
    if (bit < 4u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

template <> inline void nDDOUtility::cBitSet<4>::off(u32 bit) {
    if (bit < 4u) {
        mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline void nDDOUtility::cBitSet<4>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

template <> inline void nDDOUtility::cBitSet<4>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

template <> inline u32 nDDOUtility::cBitSet<4>::getArrayData(u32 index) const {
    return mBit[index];
}

template <> inline nDDOUtility::cBitSet<64>::cBitSet() {
    mBit[0] = 0u;
    mBit[1] = 0u;
}

template <> inline bool nDDOUtility::cBitSet<64>::check(u32 bit) const {
    if (bit < 64u) {
        return (this->mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

template <> inline bool nDDOUtility::cBitSet<64>::checkNone() const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if (mBit[i] != 0) {
            return false;
        }
    }
    return true;
}

template <> inline void nDDOUtility::cBitSet<64>::set(u32 bit) {
    const u32 index = bit / 32u;
    const u32 b = bit % 32u;
    mBit[index] |= 1u << b;
}

template <> inline void nDDOUtility::cBitSet<64>::off(u32 bit) {
    
    if (bit < 64u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline void nDDOUtility::cBitSet<64>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

template <> inline void nDDOUtility::cBitSet<64>::clear() {
    for (u32 i = 0; i < AR_NUM; i++) {
        mBit[i] = 0;
    }
}

template <> inline u32 nDDOUtility::cBitSet<64>::getArrayData(u32 index) const {
    return mBit[index];
}

template <> inline nDDOUtility::cBitSet<6>::cBitSet() {
    mBit[0] = 0u;
}

template <> inline bool nDDOUtility::cBitSet<6>::check(u32 bit) const {
    if (bit < 6u) {
        return (mBit[bit / 32u] & (1u << (bit % 32u))) != 0u;
    }
    return false;
}

template <> inline bool nDDOUtility::cBitSet<6>::checkOr(const nDDOUtility::cBitSet<6>& src) const {
    for (u32 i = 0; i < AR_NUM; i++) {
        if ((mBit[i] & src.mBit[i]) != 0) { return true; }
    }
    return false;
}

template <> inline void nDDOUtility::cBitSet<6>::set(u32 bit) {
    if (bit < 6u) {
        this->mBit[bit / 32u] |= 1u << (bit % 32u);
    }
}

template <> inline void nDDOUtility::cBitSet<6>::off(u32 bit) {
    if (bit < 6u) {
        this->mBit[bit / 32u] &= ~(1u << (bit % 32u));
    }
}

template <> inline void nDDOUtility::cBitSet<6>::onoff(u32 bit, bool on) {
    if (on) {
        set(bit);
    } else {
        off(bit);
    }
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtMemoryAllocator.h"

template <typename T, unsigned int N>
inline auto nDDOUtility::cArray<T, N>::operator[](size_type i) const -> const_reference {
    if (i > N - 1) {
        i = 0;
    }
    return this->elems[i];
}

template <typename T, unsigned int N>
inline auto nDDOUtility::cArray<T, N>::operator[](size_type i) -> reference {
    if (i > N - 1) {
        i = 0;
    }
    return this->elems[i];
}

template <typename T, unsigned int N>
inline auto nDDOUtility::cArray<T, N>::data() -> value_type* {
    return elems;
}

template <typename T, unsigned int N>
inline size_type nDDOUtility::cArray<T, N>::size() {
    return N;
}

template <typename T, unsigned int N>
inline void nDDOUtility::cArray<T, N>::copy(const nDDOUtility::cArray<T, N>& other) {
    for (u32 i = 0; i < N; i++) {
        elems[i] = other.elems[i];
    }
}

template <typename T, unsigned int N>
inline void nDDOUtility::cArray<T, N>::fill(const T& value) {
    for (u32 i = 0; i < N; i++) {
        this->elems[i] = value;
    }
}

template <typename T>
nDDOUtility::cNoObjectArray<T>::~cNoObjectArray() {
    if (this->mAutoDelete) {
        deleteAll(true);
    }
    clear(true);
}

template <typename T>
inline T* & nDDOUtility::cNoObjectArray<T>::operator[](u32 index) {
    return mpArray[index];
}

template <typename T>
inline nDDOUtility::cNoObjectArray<T>::cNoObjectArray() {
    this->mpArray = nullptr;
    this->mLength = 0;
    this->mBufsiz = 0;
    this->mAutoDelete = false;
}

template <typename T>
inline MtAllocator* nDDOUtility::cNoObjectArray<T>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::MtArray::DTI);
}

template <typename T>
inline void nDDOUtility::cNoObjectArray<T>::operator delete(void* padr) {
    getAllocator()->memFree(padr);
}

template <typename T>
inline u32 nDDOUtility::cNoObjectArray<T>::length() const {
    return this->mLength;
}

template <typename T>
inline void nDDOUtility::cNoObjectArray<T>::add(T* pobj) {
    if (this->mLength < this->mBufsiz) {
        this->mpArray[this->mLength++] = pobj;
    } else {
        extendBuffer(this->mBufsiz + 32);
        this->mpArray[this->mLength++] = pobj;
    }
}

template <typename T>
inline void nDDOUtility::cNoObjectArray<T>::clear(bool buffree) {
    if (buffree) {
        if (this->mpArray != nullptr) {
            getAllocator()->memFree(this->mpArray);
        }
        this->mpArray = nullptr;
        this->mBufsiz = 0;
    }
    this->mLength = 0;
}

template <typename T>
inline void nDDOUtility::cNoObjectArray<T>::deleteAll(bool buffree) {
    for (u32 i = 0; i < this->mLength; i++) {
        delete this->mpArray[i];
    }
    clear(buffree);
}

template <typename T>
inline void nDDOUtility::cNoObjectArray<T>::extendBuffer(u32 siz) {
    const size_t size = 8;
    T** t0 = static_cast<T**>(getAllocator()->memAlloc(size * siz, 16));
    memset(t0, 0, size * siz);
    memcpy(t0, this->mpArray, size * this->mLength);
    getAllocator()->memFree(this->mpArray);
    this->mpArray = t0;
    this->mBufsiz = siz;
}

template <typename T>
inline nDDOUtility::cObjectFunc<T>::cObjectFunc() {
    mpThis = nullptr;
    mFunc = nullptr;
}

template <unsigned int NODE>
nDDOUtility::cRNSplineBase::stSplineData* nDDOUtility::cRNSpline<NODE>::getNodePtr() {
    return &this->mNode[0];
}

template <unsigned int NODE>
void nDDOUtility::cRNSpline<NODE>::addNode(const MtVector3& pos) {
    if (getNodeCount() >= NODE) {
        return;
    }
    cRNSplineBase::addNode(pos);
}

template <unsigned int NODE>
nDDOUtility::cRNSpline<NODE>::~cRNSpline() {
}

template <unsigned int NODE>
inline nDDOUtility::cRNSpline<NODE>::cRNSpline() {
}

template <typename T>
inline T* nDDOUtility::cScopedPtr<T>::get() {
    return mpInst;
}

template <typename T>
inline nDDOUtility::cScopedPtr<T>::cScopedPtr() {
    this->mpInst = nullptr;
}

template <typename T>
inline void nDDOUtility::cScopedPtr<T>::clear() {
    if (mpInst != nullptr) {
        delete mpInst;
        mpInst = nullptr;
    }
}

template <typename T>
inline nDDOUtility::cScopedPtr<T>::~cScopedPtr() {
    clear();
}

template <typename T>
void nDDOUtility::updateUnitPtr(T* * ppUnit) {
    if (*ppUnit != nullptr) {
        if (!(*ppUnit)->cUnit::isEnable()) {
            *ppUnit = nullptr;
        }
    }
}

template <typename T>
void nDDOUtility::arrayCopy(MtTypedArray<T>& dst, const MtTypedArray<T>& src) {
    dst.erase();
    for (u32 i = 0; i < src.length(); i++) {
        T* p_src_obj = src[i];
        T* p_dst_obj = nullptr;
        if (p_src_obj != nullptr) {
            p_dst_obj = new (16u) T();
            *p_dst_obj = *p_src_obj;
        }
        dst.add(p_dst_obj);
    }
}

template <typename T>
void nDDOUtility::updateUnitPtrArrayErase(MtTypedArray<T>* pArray) {
    for (s32 i = static_cast<s32>(pArray->length()) - 1; i >= 0; i--) {
        T* p_unit = pArray->at(i);
        if (p_unit == nullptr || !p_unit->isEnable()) {
            pArray->erase(i);
        }
    }
}

inline nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::stKeyValue::stKeyValue() {
    key = 0.0f;
    value = 0.0f;
}

inline MtVector3 nDDOUtility::cRNSplineBase::getEndVelocity(s32 index) {
    MtVector3 temp = (getNodePtr()[index].position - getNodePtr()[index - 1].position) * 3.0f;
    temp.x /= getNodePtr()[index - 1].distance;
    temp.y /= getNodePtr()[index - 1].distance;
    temp.z /= getNodePtr()[index - 1].distance;
    return (temp - getNodePtr()[index - 1].velocity) * 0.5f;
}

inline f32 nDDOUtility::cRNSplineBase::getMaxDistance() const {
    return mMaxDistance;
}

inline f32 nDDOUtility::cRNSplineBase::getNodeCount() const {
    return mNodeCount;
}

inline MtVector3 nDDOUtility::cRNSplineBase::getStartVelocity(s32 index) {
    MtVector3 temp = (getNodePtr()[index + 1].position - getNodePtr()[index].position) * 3.0f;
    temp.x /= getNodePtr()[index].distance;
    temp.y /= getNodePtr()[index].distance;
    temp.z /= getNodePtr()[index].distance;
    return (temp - getNodePtr()[index + 1].velocity) * 0.5f;
}

inline MtAllocator* nDDOUtility::cKeyFrameValue<float, MtObject>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nDDOUtility::cKeyFrameValue<float, MtObject>::DTI);
}
