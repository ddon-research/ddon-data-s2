#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cEffect.h"
#include "uFilter.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector4;
class cDraw;
class cEffectTransparency;
class rTexture;

// Declarations
namespace nEffect { class FilterOrder; }
namespace nEffect { class FilterParam; }
namespace nEffect { class MultiBloomFilterParam; }
namespace nEffect { class MultiBlurFilterParam; }
namespace nEffect { class MultiColorCorrectFilterParam; }
namespace nEffect { class MultiGodRaysFilterParam; }
class uMultiBloomFilter;
class uMultiBlurFilter;
class uMultiColorCorrectFilter;
class uMultiFilter;
class uMultiGodRaysFilter;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nEffect {
    class FilterOrder
    {
    public:
        class Element;
    public:
        class Element
        {
        public:
            Element();
            bool compare(nEffect::FilterParam* pParam, f32 Transparency, s32 Order);
            void update(u32 EntryNo, nEffect::FilterParam* pParam, f32 Transparency, s32 Order);
            s32 getEntryNo() const;
            u32 getPriority() const;
        private:
            s32 mEntryNo;  // offset: 0x0
            u32 mPriority;  // offset: 0x4
            u32 mRemainderFrame;  // offset: 0x8
            s32 mOrder;  // offset: 0xc
            u32 mSubPriority[3];  // offset: 0x10
            f32 mTransparency;  // offset: 0x1c
        };
    public:
        FilterOrder();
        void sort(u32 EntryNo, nEffect::FilterParam* pParam, f32 Transparency, s32 Order);
        bool isDraw() const;
        s32 getEntryNo(u32 No) const;
        u32 getPriority(u32) const;
    private:
        Element mElement[4];  // offset: 0x0
    };
}  // namespace nEffect

namespace nEffect {
    class FilterParam
    {
    public:
        void initSubPriority();
        void updateCommon(nEffect::FilterParam* pParam);
        bool isUpdate(nEffect::FilterParam* pParam) const;
    public:
        u32 mDrawView;  // offset: 0x0
        u32 mPriority;  // offset: 0x4
        u32 mRemainderFrame;  // offset: 0x8
        u32 mSubPriority[3];  // offset: 0xc
        u32 mForceUpdate;  // offset: 0x18
        u32 mFilterParam321c;  // offset: 0x1c
        cEffectTransparency mTransparencyParam;  // offset: 0x20
    };
}  // namespace nEffect

namespace nEffect {
    class MultiBloomFilterParam : public nEffect::FilterParam
    {
    public:
        void update(nEffect::MultiBloomFilterParam* pParam);
    public:
        uBloomFilter::BloomParam mParam;  // offset: 0x40
    };
}  // namespace nEffect

namespace nEffect {
    class MultiBlurFilterParam : public nEffect::FilterParam
    {
    public:
        void update(nEffect::MultiBlurFilterParam* pParam);
    public:
        uRadialBlurFilter::RadialBlurParam mParam;  // offset: 0x40
    };
}  // namespace nEffect

namespace nEffect {
    class MultiColorCorrectFilterParam : public nEffect::FilterParam
    {
    public:
        void update(nEffect::MultiColorCorrectFilterParam* pParam);
    public:
        uColorCorrectFilter::ColorCorrectParam mParam;  // offset: 0x40
    };
}  // namespace nEffect

namespace nEffect {
    class MultiGodRaysFilterParam : public nEffect::FilterParam
    {
    public:
        void update(nEffect::MultiGodRaysFilterParam* pParam);
    public:
        uGodRaysFilter::GodRaysParam mParam;  // offset: 0x40
    };
}  // namespace nEffect

class uMultiFilter : public uFilter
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
    uMultiFilter();
    virtual ~uMultiFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getDrawNum() const;
    void setDrawNum(u32 DrawNum);
    u32 getDrawMax() const;
    void setDrawMax(u32 DrawMax);
    u32 getEntry() const;
    void clearEntry();
protected:
    virtual u32 allocFilterParam(u32 DrawNum);  // vtable slot 24
    virtual void freeFilterParam();  // vtable slot 25
    virtual nEffect::FilterParam* getFilterParam(u32) = 0;  // vtable slot 26
    virtual f32 calcTransparency(cDraw*, nEffect::FilterParam*) = 0;  // vtable slot 27
    virtual s32 getFilterOrder(const MtVector4&, u32) = 0;  // vtable slot 28
    virtual void drawFilter(cDraw*, u32, f32) = 0;  // vtable slot 29
protected:
    u32 mDrawNum;  // offset: 0x54
    u32 mDrawMax;  // offset: 0x58
    u32 mEntry;  // offset: 0x5c
    nEffect::FilterParam* mpFilterParam;  // offset: 0x60
    bool mClearFlag;  // offset: 0x68
public:
    static MyDTI DTI;
};

class uMultiGodRaysFilter : public uMultiFilter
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
    uMultiGodRaysFilter();
    virtual ~uMultiGodRaysFilter();
    bool setFilterParam(nEffect::FilterParam* pSrcParam);
protected:
    virtual u32 allocFilterParam(u32 DrawNum);  // vtable slot 24
    virtual void freeFilterParam();  // vtable slot 25
    virtual nEffect::FilterParam* getFilterParam(u32 No);  // vtable slot 26
    virtual f32 calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam);  // vtable slot 27
    virtual s32 getFilterOrder(const MtVector4& ViewVec, u32 No);  // vtable slot 28
    virtual void drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency);  // vtable slot 29
public:
    static const u32 MAX_LEVEL = 5;
    static MyDTI DTI;
};

class uMultiBloomFilter : public uMultiFilter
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
    uMultiBloomFilter();
    virtual ~uMultiBloomFilter();
    bool setFilterParam(nEffect::FilterParam* pSrcParam);
protected:
    virtual u32 allocFilterParam(u32 DrawNum);  // vtable slot 24
    virtual void freeFilterParam();  // vtable slot 25
    virtual nEffect::FilterParam* getFilterParam(u32 No);  // vtable slot 26
    virtual f32 calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam);  // vtable slot 27
    virtual s32 getFilterOrder(const MtVector4& ViewVec, u32 No);  // vtable slot 28
    virtual void drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency);  // vtable slot 29
public:
    static MyDTI DTI;
};

class uMultiBlurFilter : public uMultiFilter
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
    uMultiBlurFilter();
    virtual ~uMultiBlurFilter();
    bool setFilterParam(nEffect::FilterParam* pSrcParam, rTexture* pAlphaMap);
protected:
    virtual u32 allocFilterParam(u32 DrawNum);  // vtable slot 24
    virtual void freeFilterParam();  // vtable slot 25
    virtual nEffect::FilterParam* getFilterParam(u32 No);  // vtable slot 26
    virtual f32 calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam);  // vtable slot 27
    virtual s32 getFilterOrder(const MtVector4& ViewVec, u32 No);  // vtable slot 28
    virtual void drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency);  // vtable slot 29
public:
    static MyDTI DTI;
};

class uMultiColorCorrectFilter : public uMultiFilter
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
    uMultiColorCorrectFilter();
    virtual ~uMultiColorCorrectFilter();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    bool setFilterParam(nEffect::FilterParam* pSrcParam);
protected:
    virtual u32 allocFilterParam(u32 DrawNum);  // vtable slot 24
    virtual void freeFilterParam();  // vtable slot 25
    virtual nEffect::FilterParam* getFilterParam(u32 No);  // vtable slot 26
    virtual f32 calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam);  // vtable slot 27
    virtual s32 getFilterOrder(const MtVector4& ViewVec, u32 No);  // vtable slot 28
    virtual void drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency);  // vtable slot 29
public:
    static MyDTI DTI;
};

inline void* uMultiBloomFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uMultiBlurFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uMultiColorCorrectFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uMultiFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uMultiFilter::uMultiFilter() {
}

inline void* uMultiGodRaysFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nEffect::FilterOrder::FilterOrder() {
    // unproven
}

inline s32 nEffect::FilterOrder::getEntryNo(u32 No) const {
    return mElement[No].getEntryNo();
}

inline nEffect::FilterOrder::Element::Element() {
    // unproven
    mEntryNo = -1;
    mPriority = 0;
    mRemainderFrame = 0;
    mOrder = 0xFFFF;
    mSubPriority[0] = mSubPriority[1] = mSubPriority[2] = 0;
    mTransparency = 1.0f;
}

inline bool nEffect::FilterOrder::Element::compare(nEffect::FilterParam* pParam, f32 Transparency, s32 Order) {
    if (mEntryNo == -1) {
        return true;
    }
    if (pParam->mPriority > mPriority) {
        return true;
    }
    if (pParam->mPriority != mPriority) {
        return false;
    }
    if (pParam->mRemainderFrame > mRemainderFrame) {
        return true;
    }
    if (pParam->mRemainderFrame != mRemainderFrame) {
        return false;
    }
    if (mOrder > Order) {
        return true;
    }
    if (mOrder != Order) {
        return false;
    }
    if (Transparency > mTransparency) {
        return true;
    }
    if (Transparency != mTransparency) {
        return false;
    }
    for (u32 ictr = 0; ictr < 3; ictr++) {
        if (pParam->mSubPriority[ictr] > mSubPriority[ictr]) {
            return true;
        }
        if (pParam->mSubPriority[ictr] < mSubPriority[ictr]) {
            return false;
        }
    }
    return false;
}

inline s32 nEffect::FilterOrder::Element::getEntryNo() const {
    return mEntryNo;
}

inline void nEffect::FilterOrder::Element::update(u32 EntryNo, nEffect::FilterParam* pParam, f32 Transparency, s32 Order) {
    mEntryNo = EntryNo;
    mPriority = pParam->mPriority;
    mRemainderFrame = pParam->mRemainderFrame;
    mOrder = Order;
    for (u32 ictr = 0; ictr < 3; ictr++) {
        mSubPriority[ictr] = pParam->mSubPriority[ictr];
    }
    mTransparency = Transparency;
}

inline bool nEffect::FilterParam::isUpdate(nEffect::FilterParam* pParam) const {
    return mSubPriority[0] != pParam->mSubPriority[0] || mSubPriority[1] != pParam->mSubPriority[1];
}

inline void nEffect::FilterParam::updateCommon(nEffect::FilterParam* pParam) {
    // unproven
    *this = *pParam;
}

inline void nEffect::MultiBloomFilterParam::update(nEffect::MultiBloomFilterParam* pParam) {
    updateCommon(pParam);
    mParam.update(pParam->mParam);
}

inline void nEffect::MultiBlurFilterParam::update(nEffect::MultiBlurFilterParam* pParam) {
    updateCommon(pParam);
    mParam.update(pParam->mParam);
}

inline void nEffect::MultiColorCorrectFilterParam::update(nEffect::MultiColorCorrectFilterParam* pParam) {
    updateCommon(pParam);
    mParam.update(pParam->mParam);
}

inline void nEffect::MultiGodRaysFilterParam::update(nEffect::MultiGodRaysFilterParam* pParam) {
    updateCommon(pParam);
    mParam.update(pParam->mParam);
}

inline u32 uMultiFilter::getDrawNum() const {
    return mDrawNum;
}

inline void uMultiBloomFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMultiBloomFilter::DTI)->memFree(p_addr);
}

inline void uMultiBlurFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMultiBlurFilter::DTI)->memFree(p_addr);
}

inline void uMultiColorCorrectFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMultiColorCorrectFilter::DTI)->memFree(p_addr);
}

inline void uMultiGodRaysFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMultiGodRaysFilter::DTI)->memFree(p_addr);
}
