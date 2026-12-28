#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtString.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtHermiteCurve;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class cDraw;
namespace nDraw { class Texture; }
class rRenderTargetTexture;

// Declarations
class uVtxDisplacementCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uVtxDisplacementCtrl : public cUnit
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
    uVtxDisplacementCtrl();
    virtual ~uVtxDisplacementCtrl();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setRTTexture(rRenderTargetTexture* pRTTexture);
    rRenderTargetTexture* getRTTexture();
protected:
    rRenderTargetTexture* mpRTTexture;  // offset: 0x48
    nDraw::Texture* mpCPUTexture[2];  // offset: 0x50
    MtHermiteCurve mCurve;  // offset: 0x60
    MtHermiteCurve mCurve2;  // offset: 0xa0
    MtString mPath;  // offset: 0xe0
public:
    static MyDTI DTI;
};

inline void* uVtxDisplacementCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rRenderTargetTexture* uVtxDisplacementCtrl::getRTTexture() {
    return this->mpRTTexture;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uVtxDisplacementCtrl::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uVtxDisplacementCtrl::DTI);
}

inline void uVtxDisplacementCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uVtxDisplacementCtrl::DTI)->memFree(p_addr);
}
