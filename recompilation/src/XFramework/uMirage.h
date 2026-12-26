#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"
#include "nDraw.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { class Texture; }
class rModel;
class rTexture;

// Declarations
class uMirage;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uMirage : public cUnit
{
public:
    enum eRefractionMapQuality
    {
        HI_QUALITY = 0,
        MID_QUALITY = 1,
        LO_QUALITY = 2,
        MAX_QUALITY = 3,
    };
    enum eRefractionMapType
    {
        NONE = 0,
        NORMAL = 1,
        BLURRED = 2,
        HEAT_DEPTH = 3,
        MAX_TYPE = 4,
    };
public:
    class MyDTI;
    struct MirageVertex;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct MirageVertex
    {
    public:
        MtFloat3 position;  // offset: 0x0
        MtFloat2 texcoord0;  // offset: 0xc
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
    uMirage();
    virtual ~uMirage();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* p_draw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
    f32 getNear() const;
    void setNear(f32);
    f32 getFar() const;
    void setFar(f32);
    f32 getMinAltitude() const;
    void setMinAltitude(f32);
    f32 getMinThresholdAltitude() const;
    void setMinThresholdAltitude(f32);
    f32 getMaxThresholdAltitude() const;
    void setMaxThresholdAltitude(f32);
    f32 getMaxAltitude() const;
    void setMaxAltitude(f32);
    rTexture* getNoiseTexture() const;
    void setNoiseTexture(rTexture*);
    MtVector3 getNoiseOffset() const;
    void setNoiseOffset(const MtVector3&);
    MtVector4 getNoiseDir() const;
    void setNoiseDir(const MtVector4&);
    f32 getNoiseSpeed() const;
    void setNoiseSpeed(f32);
    f32 getNoiseScale() const;
    void setNoiseScale(f32);
    f32 getBias() const;
    void setBias(f32);
    bool isDebug() const;
    void enableDebug(bool);
    f32 getRefractConst() const;
    void setRefractConst(f32);
    f32 getDepth() const;
    void setDepth(f32);
    bool isNoise() const;
    void enableNoise(bool);
    bool isDepthBlend() const;
    void enableDepthBlend(bool);
    f32 getBlurDispersion() const;
    void setBlurDispersion(f32);
    nDraw::Texture* getRefractionMap() const;
    nDraw::Texture* getRefractionDepthMap() const;
    bool isRefraction() const;
    void enableRefraction(bool);
    u32 getQuality() const;
    void setQuality(u32 qual);
    u32 getType() const;
    void setType(u32 type);
    nDraw::Texture* getHeatDepth() const;
    rModel* getHeatModel() const;
    void setHeatModel(rModel* p_model);
    float getHeatHeight() const;
    void setHeatHeight(float);
    MtVector3 getHeatModelScl() const;
    void setHeatModelScl(const MtVector3&);
    MtVector3 getHeatModelRot() const;
    void setHeatModelRot(const MtVector3&);
    MtVector3 getHeatModelPos() const;
    void setHeatModelPos(const MtVector3&);
protected:
    void drawSectioning(cDraw* p_draw, nDraw::PASS_TYPE type, u32 priority);
    void drawBlur(cDraw* p_draw, nDraw::Texture* p_tex);
    void drawHeat(cDraw* p_draw, nDraw::PASS_TYPE type, u32 priority);
    void releaseTextures();
protected:
    f32 mNear;  // offset: 0x48
    f32 mFar;  // offset: 0x4c
    f32 mMinAltitude;  // offset: 0x50
    f32 mMinThresholdAltitude;  // offset: 0x54
    f32 mMaxThresholdAltitude;  // offset: 0x58
    f32 mMaxAltitude;  // offset: 0x5c
    bool mNoise;  // offset: 0x60
    rTexture* mpNoiseTexture;  // offset: 0x68
    MtVector3 mNoiseOffset;  // offset: 0x70
    MtVector4 mNoiseDir;  // offset: 0x80
    MtVector3 mCurrentOffset;  // offset: 0x90
    f32 mNoiseSpeed;  // offset: 0xa0
    f32 mNoiseScale;  // offset: 0xa4
    f32 mBias;  // offset: 0xa8
    f32 mBlurDispersion;  // offset: 0xac
    bool mRefraction;  // offset: 0xb0
    f32 mRefractConst;  // offset: 0xb4
    nDraw::Texture* mpRefractionMap;  // offset: 0xb8
    nDraw::Texture* mpRefractionDepthMap;  // offset: 0xc0
    nDraw::Texture* mpSectioningDepthMap;  // offset: 0xc8
    nDraw::Texture* mpBlurTemp;  // offset: 0xd0
    eRefractionMapQuality mQuality;  // offset: 0xd8
    eRefractionMapType mType;  // offset: 0xdc
    bool mDepthBlend;  // offset: 0xe0
    f32 mDepth;  // offset: 0xe4
    nDraw::Texture* mpHeatDepth;  // offset: 0xe8
    rModel* mpHeatModel;  // offset: 0xf0
    float mHeatHeight;  // offset: 0xf8
    MtVector3 mHeatModelScl;  // offset: 0x100
    MtVector3 mHeatModelRot;  // offset: 0x110
    MtVector3 mHeatModelPos;  // offset: 0x120
    bool mDebug;  // offset: 0x130
public:
    static MyDTI DTI;
};

inline void* uMirage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uMirage::getQuality() const {
    return static_cast<u32>(this->mQuality);
}

inline u32 uMirage::getType() const {
    return static_cast<u32>(this->mType);
}

inline rModel* uMirage::getHeatModel() const {
    return this->mpHeatModel;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uMirage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uMirage::DTI)->memAlloc(sz, align, ::uMirage::DTI.::MtDTI::mID);
}

inline void uMirage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMirage::DTI)->memFree(p_addr);
}
