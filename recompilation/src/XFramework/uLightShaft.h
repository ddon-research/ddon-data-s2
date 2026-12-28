#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
class rTexture;
class uCoord;

// Declarations
class uLightShaft;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class uLightShaft : public cUnit
{
public:
    class MyDTI;
    struct CLIP_DATA;
    struct VERTEX;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct CLIP_DATA
    {
    public:
        u32 clip_vertex[8];  // offset: 0x0
        u32 clip_num;  // offset: 0x20
        MtVector3 cut_point[6];  // offset: 0x30
        u32 cut_connection[6];  // offset: 0x90
        u32 cut_num;  // offset: 0xa8
    };
public:
    struct VERTEX
    {
    public:
        MtFloat3 pos;  // offset: 0x0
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
    uLightShaft();
    virtual ~uLightShaft();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setPositionParent(uCoord* pparent, s32 no);
    void setLookAtParent(uCoord* pparent, s32 no);
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    void drawFrustum(cDraw* pdraw, const MtVector3* pfrustum, const MtMatrix& ls_mat, const MtVector3& ls_dir);
    void cutNearClipSide(const MtVector3* pfrustum, CLIP_DATA* clip_data, const MtVector3& n, f32 d);
    u32 calcFaceIndexNum(const CLIP_DATA* clip_data) const;
    u16* makeFaceIndex(u16* pi, u32 face, const MtVector3* point, const CLIP_DATA* clip_data);
    u16* makeIndex(u16* pi, const MtVector3* point, const u32* index, u32 num, const MtVector3& nrm);
    bool isClippedVertex(u32 vertex_index, const CLIP_DATA* clip_data) const;
public:
    void setPosition(MtVector4& p);
    void setLookAt(MtVector4& l);
    void setNear(f32 n);
    void setFar(f32 f);
    void setFov(f32 f);
    void setAspect(f32);
    void setPlaneNumber(f32);
    void setTexture(rTexture* t);
    void setDecayStart(f32);
    void setColor(const MtVector4& col);
    void setRegion(const MtVector4& region);
private:
    u32 mNumPlane;  // offset: 0x48
    MtVector3 mPosition;  // offset: 0x50
    MtVector3 mLookAt;  // offset: 0x60
    MtVector4* mpVertexBuffer;  // offset: 0x70
    f32 mLSNear;  // offset: 0x78
    f32 mLSFar;  // offset: 0x7c
    f32 mLSFov;  // offset: 0x80
    f32 mLSAspect;  // offset: 0x84
    rTexture* mpCookieTexture;  // offset: 0x88
    uCoord* mpShadowTargetModel;  // offset: 0x90
    uCoord* mpPositionParent;  // offset: 0x98
    s32 mPositionParentNo;  // offset: 0xa0
    uCoord* mpLookAtParent;  // offset: 0xa8
    s32 mLookAtParentNo;  // offset: 0xb0
    f32 mDecayStart;  // offset: 0xb4
    MtVector4 mColor;  // offset: 0xc0
    MtVector4 mRegion;  // offset: 0xd0
public:
    static MyDTI DTI;
private:
    static const u32 max_cut_num = 6;
};

inline void* uLightShaft::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "rTexture.h"

inline MtAllocator* uLightShaft::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uLightShaft::DTI);
}

inline void uLightShaft::setTexture(rTexture* t) {
    if (mpCookieTexture != nullptr) {
        mpCookieTexture->release();
        mpCookieTexture = nullptr;
    }
    mpCookieTexture = t;
    if (mpCookieTexture != nullptr) {
        mpCookieTexture->addRef();
    }
}

inline void uLightShaft::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLightShaft::DTI)->memFree(p_addr);
}
