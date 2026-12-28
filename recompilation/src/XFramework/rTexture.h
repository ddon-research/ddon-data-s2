#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class cSwingModel;
namespace nDraw { class Texture; }
class rEffectList;
class rGUI;
class rGUIFont;
class rMaterial;
class sScene;
class uDPEnvMap;
class uEnvMap;
class uFog;
class uProjectionEffect;
class uReflectionMap;
class uScreenSpace;
class uSky;
class uVtxDisplacementCtrl;

// Declarations
class rTexture;
class rTextureMemory;
class rTexturePNG;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rTexture : public cResource
{
    friend class cSwingModel;
    friend class rEffectList;
    friend class rGUI;
    friend class rGUIFont;

    friend class rRenderTargetTexture;

    friend class rMaterial;
    friend class rMaterial;
    friend class rTextureMemory;
    friend class rTexturePNG;
    friend class sScene;
    friend class uDPEnvMap;
    friend class uEnvMap;
    friend class uFog;
    friend class uProjectionEffect;
    friend class uReflectionMap;
    friend class uScreenSpace;
    friend class uSky;
    friend class uVtxDisplacementCtrl;
public:
    class MyDTI;
    struct SHFACTOR;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct SHFACTOR
    {
    public:
        f32 r[9];  // offset: 0x0
        f32 g[9];  // offset: 0x24
        f32 b[9];  // offset: 0x48
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version : 16;  // offset: 0x4
        u32 attr : 8;  // offset: 0x4
        u32 prebias : 4;  // offset: 0x4
        u32 type : 4;  // offset: 0x4
        u32 level_count : 6;  // offset: 0x8
        u32 width : 13;  // offset: 0x8
        u32 height : 13;  // offset: 0x8
        u32 array_count : 8;  // offset: 0xc
        u32 format : 8;  // offset: 0xc
        u32 depth : 13;  // offset: 0xc
        u32 auto_resize : 1;  // offset: 0xc
        u32 render_target : 1;  // offset: 0xc
        u32 use_vtf : 1;  // offset: 0xc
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
    rTexture();
    virtual bool load(MtStream& r);  // vtable slot 11
    virtual bool compact(MtStream& out);  // vtable slot 8
    virtual void clear();  // vtable slot 15
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getType() const;
    u32 getWidth() const;
    u32 getHeight() const;
    u32 getDepth() const;
    f32 getInvWidth() const;
    f32 getInvHeight() const;
    u32 getFormat() const;
    u32 getLevelCount() const;
    const SHFACTOR& getSHFactor() const;
    nDraw::Texture* getHandle() const;
    bool isStream() const;
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    u32 getDataVersion();
    virtual ~rTexture();
    void setHandle(nDraw::Texture* ptex);
    bool is2N(u32 v);
protected:
    SHFACTOR mSHFactor;  // offset: 0x70
private:
    nDraw::Texture* mpTexture;  // offset: 0xe0
protected:
    f32 mOrgInvWidth;  // offset: 0xe8
    f32 mOrgInvHeight;  // offset: 0xec
    u32 mOrgWidth;  // offset: 0xf0
    u32 mOrgHeight;  // offset: 0xf4
    u32 mOrgDepth;  // offset: 0xf8
    u32 mDetailBias;  // offset: 0xfc
    bool mbStream;  // offset: 0x100
    u32 mStreamLv;  // offset: 0x104
public:
    static MyDTI DTI;
protected:
    static const s32 MIN_LOADBIAS = 8;
    static const u32 DATA_VERSION = 157;
};

class rTextureMemory : public rTexture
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
    rTextureMemory();
    rTextureMemory(nDraw::Texture* ptex);
    virtual ~rTextureMemory();
public:
    static MyDTI DTI;
};

class rTexturePNG : public rTexture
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
    rTexturePNG();
    bool loadPngOnMemory(void* ppng, size_t size);
    virtual ~rTexturePNG();
public:
    static MyDTI DTI;
};

inline void* rTexture::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 rTexture::getInvWidth() const {
    return this->mOrgInvWidth;
}

inline f32 rTexture::getInvHeight() const {
    return this->mOrgInvHeight;
}

inline nDraw::Texture* rTexture::getHandle() const {
    return this->mpTexture;
}

#include "sShader2.h"

inline u32 rTexture::getDataVersion() {
    return (sShader2::getInstance()->isSRGBEnable() ? 0x2000u : 0xa000u) | DATA_VERSION;
}

inline void* rTextureMemory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rTexturePNG::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 rTexture::getHeight() const {
    // unproven
    return this->mOrgHeight;
}

inline const rTexture::SHFACTOR& rTexture::getSHFactor() const {
    return mSHFactor;
}

inline u32 rTexture::getWidth() const {
    // unproven
    return this->mOrgWidth;
}

inline void* rTexture::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rTexture::DTI)->memAlloc(sz, align, ::rTexture::DTI.::MtDTI::mID);
}

inline void rTexture::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rTexture::DTI)->memFree(p_addr);
}

inline void rTextureMemory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rTextureMemory::DTI)->memFree(p_addr);
}

inline void rTexturePNG::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rTexturePNG::DTI)->memFree(p_addr);
}
