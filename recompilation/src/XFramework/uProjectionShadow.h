#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "uProjectionTexture.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cDraw;
namespace nDraw { class BlendState; }
class uLight;

// Declarations
class uProjectionShadow;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uProjectionShadow : public uProjectionTexture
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
    uProjectionShadow();
    virtual ~uProjectionShadow();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    u32 getShadowGroup() const;
    void setShadowGroup(u32 g);
    u32 getChannel() const;
    void setChannel(u32 c);
    f32 getIntensity() const;
    void setIntensity(f32 i);
protected:
    virtual void setDrawPass(cDraw* pdraw);  // vtable slot 24
    virtual void setBlendState(cDraw* pdraw);  // vtable slot 25
    virtual void setProjectionColorSelector(cDraw* pdraw);  // vtable slot 26
private:
    u32 mShadowGroup;  // offset: 0xd8
    u32 mChannel;  // offset: 0xdc
    f32 mIntensity;  // offset: 0xe0
    nDraw::BlendState* mpBSMax[4];  // offset: 0xe8
    uLight* mpLight;  // offset: 0x108
public:
    static MyDTI DTI;
};

inline void* uProjectionShadow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uProjectionShadow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uProjectionShadow::DTI)->memAlloc(sz, align, ::uProjectionShadow::DTI.::MtDTI::mID);
}

inline void uProjectionShadow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uProjectionShadow::DTI)->memFree(p_addr);
}
