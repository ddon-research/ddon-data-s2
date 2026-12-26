#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cAreaHit.h"
#include "rStageCustomParts.h"
#include "uSkyFog.h"

// Forward declarations
class AreaHitShape;
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;
class MtVector3;
class cDayNightColorFogParam;

// Declarations
class rStageCustomPartsEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rStageCustomPartsEx : public rStageCustomParts
{
public:
    class MyDTI;
    class Pattern;
    class ColorFog;
    class HemiSphLight;
    class InfiLight;
    class AreaParam;
    class InfoEx;
    class FilterEx;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Pattern : public MtObject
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
        Pattern();
        virtual ~Pattern();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::Pattern* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        s32 mColorFogNo;  // offset: 0x8
        s32 mHemiSphLightNo;  // offset: 0xc
        s32 mInfiLightNo;  // offset: 0x10
        MtString mComment;  // offset: 0x18
        static MyDTI DTI;
    };
public:
    class ColorFog : public MtObject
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
        ColorFog();
        virtual ~ColorFog();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::ColorFog* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        cDayNightColorFogParam mBase;  // offset: 0x10
        cDayNightColorFogParam mNight;  // offset: 0x80
        MtString mComment;  // offset: 0xf0
        static MyDTI DTI;
    };
public:
    class HemiSphLight : public MtObject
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
        HemiSphLight();
        virtual ~HemiSphLight();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::HemiSphLight* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        MtVector3 mLightColor;  // offset: 0x10
        MtVector3 mRevColor;  // offset: 0x20
        MtVector3 mNightColor;  // offset: 0x30
        MtVector3 mNightRevColor;  // offset: 0x40
        MtString mComment;  // offset: 0x50
        static MyDTI DTI;
    };
public:
    class InfiLight : public MtObject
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
        InfiLight();
        virtual ~InfiLight();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::InfiLight* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        MtVector3 mLightColor;  // offset: 0x10
        MtVector3 mNightColor;  // offset: 0x20
        MtString mComment;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    class AreaParam : public MtObject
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
        AreaParam();
        virtual ~AreaParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::AreaParam* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
        bool hitCheck(const MtVector3& pos);
    public:
        bool mUseAllFilter;  // offset: 0x8
        s32 mFilterNo;  // offset: 0xc
        s32 mPatternNo;  // offset: 0x10
        MtTypedArray<AreaHitShape> mAreaHitShapeList;  // offset: 0x18
        MtString mComment;  // offset: 0x38
        static MyDTI DTI;
    };
public:
    class InfoEx : public rStageCustomParts::Info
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
        InfoEx();
        virtual ~InfoEx();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
        rStageCustomPartsEx::AreaParam* getAreaParam(const MtVector3& pos, s32 filterNo);
    public:
        u32 mAddVersion;  // offset: 0x340
        MtTypedArray<rStageCustomPartsEx::AreaParam> mAreaParamList;  // offset: 0x348
        static MyDTI DTI;
    };
public:
    class FilterEx : public rStageCustomParts::Filter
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
        FilterEx();
        virtual ~FilterEx();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustomPartsEx::FilterEx* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        u32 mAddVersion;  // offset: 0x48
        MtString mComment;  // offset: 0x50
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
    rStageCustomPartsEx();
    virtual ~rStageCustomPartsEx();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getMagicHeader() const;
    u32 getDataVersion() const;
    void destruct();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual rStageCustomParts::Info* getInfo(u32 index) const;  // vtable slot 16
    virtual u32 getInfoNum() const;  // vtable slot 17
    virtual rStageCustomParts::Filter* getFilter(u32 index) const;  // vtable slot 18
    virtual u32 getFilterNum() const;  // vtable slot 19
    virtual Pattern* getPattern(u32 index) const;  // vtable slot 21
    virtual u32 getPatternNum() const;  // vtable slot 22
    virtual ColorFog* getColorFog(u32 index) const;  // vtable slot 23
    virtual u32 getColorFogNum() const;  // vtable slot 24
    virtual HemiSphLight* getHemiSphLight(u32 index) const;  // vtable slot 25
    virtual u32 getHemiSphLightNum() const;  // vtable slot 26
    virtual InfiLight* getInfiLight(u32 index) const;  // vtable slot 27
    virtual u32 getInfiLightNum() const;  // vtable slot 28
    virtual rStageCustomParts::Info* searchInfo(u32 areaNo) const;  // vtable slot 20
    f32 getChangeFrame() const;
protected:
    f32 mChangeFrame;  // offset: 0x9c
    Pattern* mpArrayPattern;  // offset: 0xa0
    u32 mArrayPatternNum;  // offset: 0xa8
    ColorFog* mpArrayColorFog;  // offset: 0xb0
    u32 mArrayColorFogNum;  // offset: 0xb8
    HemiSphLight* mpArrayHemiSphLight;  // offset: 0xc0
    u32 mArrayHemiSphLightNum;  // offset: 0xc8
    InfiLight* mpArrayInfiLight;  // offset: 0xd0
    u32 mArrayInfiLightNum;  // offset: 0xd8
public:
    static MyDTI DTI;
protected:
    static const u8 DATA_VERSION = 5;
};

#include "../../MT/MtMemoryAllocator.h"
#include "../../generated/shared/nDDOIO.h"

namespace nDDOIO {
template <> inline void writeMtArray<AreaHitShape>(MtDataWriter& w, MtTypedArray<AreaHitShape>& ar) {
    w.writeU32(ar.length());
    for (u32 i = 0; i < ar.length(); i++) {
        ar[i]->save(w);
    }
}
template <> void writeMtArray<rStageCustomPartsEx::AreaParam>(MtDataWriter& w, MtTypedArray<rStageCustomPartsEx::AreaParam>& ar);
}

inline MtAllocator* rStageCustomPartsEx::getAllocator() {
    return MtMemoryAllocator::getAllocator(rStageCustomPartsEx::DTI);
}

inline rStageCustomPartsEx::ColorFog::ColorFog() {
    clear();
}

inline bool rStageCustomPartsEx::InfoEx::load(MtDataReader& r) {
    rStageCustomParts::Info::load(r);
    nDDOIO::readMtArray(r, this->mAreaParamList);
    return true;
}

inline bool rStageCustomPartsEx::FilterEx::load(MtDataReader& r) {
    rStageCustomParts::Filter::load(r);
    return true;
}

inline bool rStageCustomPartsEx::HemiSphLight::load(MtDataReader& r) {
    nDDOIO::readData(r, this->mLightColor);
    nDDOIO::readData(r, this->mRevColor);
    nDDOIO::readData(r, this->mNightColor);
    nDDOIO::readData(r, this->mNightRevColor);
    return true;
}

inline bool rStageCustomPartsEx::InfiLight::load(MtDataReader& r) {
    nDDOIO::readData(r, this->mLightColor);
    nDDOIO::readData(r, this->mNightColor);
    return true;
}

inline bool rStageCustomPartsEx::Pattern::load(MtDataReader& r) {
    nDDOIO::readData(r, this->mColorFogNo);
    nDDOIO::readData(r, this->mHemiSphLightNo);
    nDDOIO::readData(r, this->mInfiLightNo);
    return true;
}

inline bool rStageCustomPartsEx::AreaParam::load(MtDataReader& r) {
    nDDOIO::readData(r, this->mUseAllFilter);
    nDDOIO::readData(r, this->mFilterNo);
    nDDOIO::readData(r, this->mPatternNo);
    nDDOIO::readMtArray(r, this->mAreaHitShapeList);
    return true;
}

inline bool rStageCustomPartsEx::AreaParam::save(MtDataWriter& w) {
    nDDOIO::writeData(w, this->mUseAllFilter);
    nDDOIO::writeData(w, this->mFilterNo);
    nDDOIO::writeData(w, this->mPatternNo);
    nDDOIO::writeMtArray(w, this->mAreaHitShapeList);
    return true;
}

inline void rStageCustomPartsEx::AreaParam::clear() {
    this->mAreaHitShapeList.deleteAll(true);
}

inline bool rStageCustomPartsEx::AreaParam::hitCheck(const MtVector3& pos) {
    for (u32 i = 0; i < this->mAreaHitShapeList.length(); ++i) {
        AreaHitShape* pShape = this->mAreaHitShapeList[i];
        if (pShape != nullptr && pShape->hitCheck(pos)) {
            return true;
        }
    }
    return false;
}

inline bool rStageCustomPartsEx::InfoEx::save(MtDataWriter& w) {
    rStageCustomParts::Info::save(w);
    nDDOIO::writeMtArray(w, this->mAreaParamList);
    return true;
}

inline void rStageCustomPartsEx::InfoEx::clear() {
    rStageCustomParts::Info::clear();
    this->mAddVersion = 256;
    this->mAreaParamList.deleteAll(true);
}

inline bool rStageCustomPartsEx::FilterEx::save(MtDataWriter& w) {
    rStageCustomParts::Filter::save(w);
    return true;
}

inline void* rStageCustomPartsEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::rStageCustomPartsEx() {
    this->mChangeFrame = 60.0f;
    this->mpArrayColorFog = nullptr;
    this->mArrayColorFogNum = 0;
    this->mpArrayHemiSphLight = nullptr;
    this->mArrayHemiSphLightNum = 0;
    this->mpArrayInfiLight = nullptr;
    this->mArrayInfiLightNum = 0;
    this->mpArrayPattern = nullptr;
    this->mArrayPatternNum = 0;
}

inline f32 rStageCustomPartsEx::getChangeFrame() const {
    return this->mChangeFrame;
}

inline void* rStageCustomPartsEx::Pattern::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::Pattern::Pattern() : mColorFogNo(-1), mHemiSphLightNo(-1), mInfiLightNo(-1) {
}

inline rStageCustomPartsEx::Pattern::~Pattern() {
}

inline void* rStageCustomPartsEx::ColorFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::ColorFog::~ColorFog() {
}

inline void* rStageCustomPartsEx::HemiSphLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::HemiSphLight::~HemiSphLight() {
}

inline void* rStageCustomPartsEx::InfiLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::InfiLight::~InfiLight() {
}

inline void* rStageCustomPartsEx::AreaParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::AreaParam::AreaParam() : mUseAllFilter(true), mFilterNo(0), mPatternNo(-1) {
    this->mAreaHitShapeList.::MtArray::mAutoDelete = true;
}

inline void* rStageCustomPartsEx::InfoEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::InfoEx::InfoEx() : mAddVersion(256u) {
    this->mAreaParamList.::MtArray::mAutoDelete = true;
}

inline void* rStageCustomPartsEx::FilterEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustomPartsEx::FilterEx::FilterEx() : mAddVersion(512u) {
}

inline rStageCustomPartsEx::FilterEx::~FilterEx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* rStageCustomPartsEx::ColorFog::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::ColorFog::DTI);
}

inline void* rStageCustomPartsEx::ColorFog::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::rStageCustomPartsEx::ColorFog::DTI.getID());
}

inline void* rStageCustomPartsEx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::DTI)->memFree(p_addr);
}

inline void* rStageCustomPartsEx::Pattern::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::Pattern::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::Pattern::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::Pattern::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::Pattern::DTI)->memFree(p_addr);
}

inline void rStageCustomPartsEx::ColorFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::ColorFog::DTI)->memFree(p_addr);
}

inline void* rStageCustomPartsEx::HemiSphLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::HemiSphLight::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::HemiSphLight::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::HemiSphLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::HemiSphLight::DTI)->memFree(p_addr);
}

inline rStageCustomPartsEx::HemiSphLight::HemiSphLight() {
    this->mLightColor.x = ::MtVector3::One.x;
    this->mLightColor.y = ::MtVector3::One.y;
    this->mLightColor.z = ::MtVector3::One.z;
    this->mLightColor.pad_ = 0.0f;
    this->mRevColor.x = ::MtVector3::Zero.x;
    this->mRevColor.y = ::MtVector3::Zero.y;
    this->mRevColor.z = ::MtVector3::Zero.z;
    this->mRevColor.pad_ = 0.0f;
    this->mNightColor.x = ::MtVector3::One.x;
    this->mNightColor.y = ::MtVector3::One.y;
    this->mNightColor.z = ::MtVector3::One.z;
    this->mNightColor.pad_ = 0.0f;
    this->mNightRevColor.x = ::MtVector3::Zero.x;
    this->mNightRevColor.y = ::MtVector3::Zero.y;
    this->mNightRevColor.z = ::MtVector3::Zero.z;
    this->mNightRevColor.pad_ = 0.0f;
}

inline void* rStageCustomPartsEx::InfiLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::InfiLight::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::InfiLight::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::InfiLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::InfiLight::DTI)->memFree(p_addr);
}

inline rStageCustomPartsEx::InfiLight::InfiLight() {
    this->mLightColor.x = ::MtVector3::One.x;
    this->mLightColor.y = ::MtVector3::One.y;
    this->mLightColor.z = ::MtVector3::One.z;
    this->mLightColor.pad_ = 0.0f;
    this->mNightColor.x = ::MtVector3::One.x;
    this->mNightColor.y = ::MtVector3::One.y;
    this->mNightColor.z = ::MtVector3::One.z;
    this->mNightColor.pad_ = 0.0f;
}

inline void* rStageCustomPartsEx::AreaParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::AreaParam::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::AreaParam::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::AreaParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::AreaParam::DTI)->memFree(p_addr);
}

inline void* rStageCustomPartsEx::InfoEx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::InfoEx::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::InfoEx::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::InfoEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::InfoEx::DTI)->memFree(p_addr);
}

inline void* rStageCustomPartsEx::FilterEx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::FilterEx::DTI)->memAlloc(sz, align, ::rStageCustomPartsEx::FilterEx::DTI.::MtDTI::getID());
}

inline void rStageCustomPartsEx::FilterEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustomPartsEx::FilterEx::DTI)->memFree(p_addr);
}
