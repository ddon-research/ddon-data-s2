#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../MT/MtDTI.h"
#include "../../../MT/MtObject.h"
#include "../../middleware/snj_browser_ps3/sdk/wave/target/win32/snj_browser.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
class cBrowserMemoryManager;
namespace nDraw { class Texture; }
namespace sce { namespace Gnm { class DataFormat; } }
namespace sce { namespace Gnm { class Texture; } }

// Declarations
class cBrowserRenderDevicePS4;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using SNJ_BROWSER_D3DFORMAT = sce::Gnm::DataFormat;
using SNJ_BROWSER_TEXTURE = sce::Gnm::Texture;
using _Sizet = long unsigned int;
using __uint32_t = unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using uint32_t = __uint32_t;

class cBrowserRenderDevicePS4 : public MtObject
{
public:
    enum
    {
        TEXTURE_MAX = 100,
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
    cBrowserRenderDevicePS4();
    virtual ~cBrowserRenderDevicePS4() {}
    int initialize(SNJ_BROWSER_PS4_RENDERDEVICE& dev);
    int finalize();
    static bool CreateTexture(int width, int height, SNJ_BROWSER_D3DFORMAT fmt, SNJ_BROWSER_TEXTURE* * pTex);
    static void ReleaseTexture(sce::Gnm::Texture* pTex);
    static bool CreateVertexShader(void* src);
    static bool CreateFragmentShader(void* src);
    static void ReleaseVertexShader();
    static void ReleaseFragmentShader();
    static void SetVertexShader();
    static void SetFragmentShader();
    bool createTexture(int width, int height, SNJ_BROWSER_D3DFORMAT fmt, SNJ_BROWSER_TEXTURE* * pTex);
    void releaseTexture(sce::Gnm::Texture* pTex);
    bool createVertexShader(void* src);
    bool createFragmentShader(void* src);
    void releaseVertexShader();
    void releaseFragmentShader();
    void setVertexShader();
    void setFragmentShader();
    virtual void createProperty(MtPropertyList& s) {}  // vtable slot 4
protected:
    cBrowserMemoryManager* mpRSXMemoryManager;  // offset: 0x8
    cBrowserMemoryManager* mpRSXHostMemoryManager;  // offset: 0x10
private:
    uint32_t mTextureNum;  // offset: 0x18
    sce::Gnm::Texture* mTexture[100];  // offset: 0x20
    nDraw::Texture* mTextureManage[100];  // offset: 0x340
public:
    static MyDTI DTI;
};

inline void* cBrowserRenderDevicePS4::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline int cBrowserRenderDevicePS4::finalize() {
    return 1;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../MT/MtAllocator.h"
#include "../../../MT/MtMemoryAllocator.h"

inline MtAllocator* cBrowserRenderDevicePS4::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cBrowserRenderDevicePS4::DTI);
}

inline void cBrowserRenderDevicePS4::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBrowserRenderDevicePS4::DTI)->memFree(p_addr);
}
