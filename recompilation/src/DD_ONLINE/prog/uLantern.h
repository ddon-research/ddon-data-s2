#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cEfcHandle;
class uDDOModel;
class uLanternLight;
class uPointShadowExt;

// Declarations
class cLanternParam;
class uLantern;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cLanternParam : public MtObject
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
    cLanternParam();
    cLanternParam(const MtVector3& color, f32 start, f32 end, const MtVector3& light_offset, const MtVector3& shadow_light_offset);
    virtual ~cLanternParam();
    void setLightColor(const MtVector3&);
    MtVector3 getLightColor() const;
    void setLightAttenuationStart(const f32);
    f32 getLightAttenuationStart() const;
    void setLightAttenuationEnd(const f32);
    f32 getLightAttenuationEnd() const;
    void setLightOffset(const MtVector3&);
    MtVector3 getLightOffset() const;
    void setShadowLightOffset(const MtVector3&);
    MtVector3 getShadowLightOffset() const;
protected:
    MtVector3 mLightColor;  // offset: 0x10
    f32 mLightAttenuationStart;  // offset: 0x20
    f32 mLightAttenuationEnd;  // offset: 0x24
    MtVector3 mLightOffset;  // offset: 0x30
    MtVector3 mShadowLightOffset;  // offset: 0x40
public:
    static MyDTI DTI;
};

class uLantern : public uModel
{
public:
    enum
    {
        PARAM_INDEX_NORMAL = 0,
        PARAM_INDEX_CLIMB = 1,
        PARAM_INDEX_CRIFF = 2,
        PARAM_INDEX_NUM = 3,
    };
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
    uLantern(uDDOModel* owner);
    virtual ~uLantern();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setOwner(uDDOModel*);
    uDDOModel* getOwner() const;
    void setEnablePointShadow(bool f);
protected:
    void setPointLight();
    void setEffect();
    void updateEffect();
    void updateParameter();
    u32 getParameterIndex();
    const cLanternParam* getParameter();
private:
    uDDOModel* mpOwner;  // offset: 0x1f60
    uLanternLight* mpLight;  // offset: 0x1f68
    uPointShadowExt* mpShadow;  // offset: 0x1f70
    cEfcHandle* mpEfcHandle;  // offset: 0x1f78
    uDDOModel* mpEfcParent;  // offset: 0x1f80
public:
    static MyDTI DTI;
protected:
    static const cLanternParam mLanternParam[3];
    static const cLanternParam mLanternParamDungeon[3];
};

inline void* cLanternParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uLantern::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "aStage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "uDDOModel.h"

inline f32 cLanternParam::getLightAttenuationEnd() const {
    return mLightAttenuationEnd;
}

inline f32 cLanternParam::getLightAttenuationStart() const {
    return mLightAttenuationStart;
}

inline MtVector3 cLanternParam::getLightColor() const {
    return mLightColor;
}

inline MtVector3 cLanternParam::getLightOffset() const {
    return mLightOffset;
}

inline MtVector3 cLanternParam::getShadowLightOffset() const {
    return mShadowLightOffset;
}

inline const cLanternParam* uLantern::getParameter() {
    u32 idx = getParameterIndex();
    u32 type = 4;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        type = static_cast<sAreaExt*>(sArea::getInstance())->getStageType(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo());
    }
    if (type == 1 || type == 3 || type == 4) {
        return &mLanternParamDungeon[idx];
    }
    return &mLanternParam[idx];
}

inline u32 uLantern::getParameterIndex() {
    u32 idx = 0;
    u64 ost = mpOwner->getObjStatus();
    if ((ost & 0x8020) != 0) {
        idx = 1;
    } else if ((ost & 0x10) != 0) {
        idx = 2;
    }
    return idx;
}

inline void* cLanternParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLanternParam::DTI)->memAlloc(sz, align, ::cLanternParam::DTI.::MtDTI::getID());
}

inline void cLanternParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLanternParam::DTI)->memFree(p_addr);
}

inline cLanternParam::cLanternParam() {
    this->mLightColor = static_cast<MtVector3>(1.0f);
    this->mLightAttenuationStart = 300.0f;
    this->mLightAttenuationEnd = 1500.0f;
    this->mShadowLightOffset.z = 0.0f;
    this->mShadowLightOffset.pad_ = 0.0f;
    this->mShadowLightOffset.x = 0.0f;
    this->mShadowLightOffset.y = 0.0f;
    this->mLightOffset.z = 0.0f;
    this->mLightOffset.pad_ = 0.0f;
    this->mLightOffset.x = 0.0f;
    this->mLightOffset.y = 0.0f;
}

inline MtAllocator* uLantern::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uLantern::DTI);
}

inline void uLantern::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLantern::DTI)->memFree(p_addr);
}
