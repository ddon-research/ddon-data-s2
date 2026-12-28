#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"
#include "rGrass.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColorF;
class MtDTI;
class MtDataReader;
class MtDataWriter;
struct MtFloat2;
struct MtFloat3;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class MtVector3;
namespace nDraw { class VertexBuffer; }

// Declarations
class rGrass2;
class rGrass2Setting;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using f64 = double;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rGrass2 : public cResource
{
public:
    class MyDTI;
    struct Header;
    struct Cluster;
    struct XOrShift;
    struct Triangle;
    struct Cell;
    struct Grass;
    struct VertexFormat;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Header
    {
    public:
        u32 MAGIC;  // offset: 0x0
        u16 DATA_VERSION;  // offset: 0x4
        u8 MAX_PARTITION;  // offset: 0x6
        u8 MAX_CHANNEL;  // offset: 0x7
    };
public:
    struct XOrShift
    {
    public:
        XOrShift(u32 seed);
        void init(u32 seed);
        u32 nrand();
        f32 frand();
    public:
        u32 mRandom[4];  // offset: 0x0
    };
public:
    struct Triangle
    {
    public:
        MtVector3 getNormal(f32 u, f32 v);
        MtVector3 getPosition(f32 u, f32 v);
        MtFloat3 getChannel(f32 u, f32 v);
        f32 getDensity(f32 u, f32 v);
        f32 getIrradiance(f32 u, f32 v);
        f32 getAmbient(f32 u, f32 v);
        MtFloat2 getTexcoord(f32 u, f32 v);
        f64 size();
        bool save(MtDataWriter* pw);
        bool load(MtDataReader* pr);
        static void* operator new(size_t);
        static void* operator new[](size_t s);
        static void operator delete(void*);
        static void operator delete[](void* pObj);
        template <typename _F, typename _R> _R fromUV(const f32& u, const f32& v, const _F* param);
    public:
        MtFloat3 vertex[3];  // offset: 0x0
        f64 rate;  // offset: 0x28
        u8 channel[3][3];  // offset: 0x30
        u8 density[3];  // offset: 0x39
        u8 irradiance[3];  // offset: 0x3c
        u8 ambient[3];  // offset: 0x3f
        f32 texcoord_u[3];  // offset: 0x44
        f32 texcoord_v[3];  // offset: 0x50
        u32 tex_lm_id;  // offset: 0x5c
        u32 tex_om_id;  // offset: 0x60
    };
public:
    struct Cell
    {
    public:
        struct Set;
    public:
        struct Set
        {
        public:
            void init();
        public:
            u32 offset;  // offset: 0x0
            u32 count;  // offset: 0x4
        };
    public:
        void init();
        bool save(MtDataWriter* pw);
        bool load(MtDataReader* pr);
        static void* operator new(size_t);
        static void* operator new[](size_t);
        static void operator delete(void*);
        static void operator delete[](void*);
    public:
        MtAABB aabb;  // offset: 0x0
        Set set[3];  // offset: 0x20
    };
public:
    struct Grass
    {
    public:
        Grass();
        virtual ~Grass();
        void refresh();
        bool save(MtDataWriter* pw, const cResource::CONVERT_TYPE& convert_type);
        bool load(MtDataReader* pr);
        MtVector3 getGrassOrigin(u32 index);
        static void* operator new(size_t s);
        static void* operator new[](size_t);
        static void operator delete(void* pObj);
        static void operator delete[](void*);
    public:
        u32 checked_vertex_count;  // offset: 0x8
        u32 vertex_count;  // offset: 0xc
        u32 vertex_group_count[3];  // offset: 0x10
        bool finished;  // offset: 0x1c
        u32 wait;  // offset: 0x20
        rGrass2::Cell cell[5][5];  // offset: 0x30
        rGrass2::VertexFormat* p_vertex;  // offset: 0x670
        nDraw::VertexBuffer* p_vb;  // offset: 0x678
    };
public:
    struct VertexFormat
    {
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 px : 8;  // offset: 0x0
                u32 py : 8;  // offset: 0x0
                u32 pz : 8;  // offset: 0x0
                u32 cb : 4;  // offset: 0x0
                u32 vert : 4;  // offset: 0x0
            };  // offset: 0x0
            u32 px_py_pz_vert_cb;  // offset: 0x0
        };  // offset: 0x0
        union
        {
        public:
            struct
            {
            public:
                u32 angle : 8;  // offset: 0x0
                u32 lm : 8;  // offset: 0x0
                u32 scaling : 8;  // offset: 0x0
                u32 ambocc : 8;  // offset: 0x0
            };  // offset: 0x0
            u32 angle_lm_scaling_ambocc_fade;  // offset: 0x0
        };  // offset: 0x4
    };
public:
    struct Cluster
    {
    public:
        Cluster();
        ~Cluster();
        bool save(MtDataWriter* pw, const cResource::CONVERT_TYPE& convert_type, bool native_mode);
        bool load(MtDataReader* pr, bool native_mode);
        void debug();
        static void* operator new(size_t);
        static void* operator new[](size_t s);
        static void operator delete(void*);
        static void operator delete[](void* pObj);
    public:
        rGrass2::XOrShift rg;  // offset: 0x0
        MtAABB aabb;  // offset: 0x10
        rGrass2::Triangle* p_triangle;  // offset: 0x30
        u32 triangle_count;  // offset: 0x38
        u32 valid_count[3];  // offset: 0x3c
        f64 sum_rate;  // offset: 0x48
        rGrass2::Cell cell[5][5];  // offset: 0x50
        rGrass2::Grass* p_grass;  // offset: 0x690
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
    rGrass2();
    virtual ~rGrass2();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool saveEx(MtStream& out, cResource::CONVERT_TYPE convert_type);  // vtable slot 16
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getClusterNum() const;
    Cluster* getCluster();
    u32 getSettingNum() const;
    rGrass2Setting* getSetting(u32 index);
    bool IsOnline() const;
    bool IsVertexOnNative() const;
    bool IsCompressed() const;
    bool IsFragment() const;
    const MtAABB& getBoundingBox();
    virtual void generate();  // vtable slot 17
    bool generator(Cluster* p_cluster, Grass& grass, u32 trial, bool test_mode);
protected:
    virtual MtColorF getTexel(u32 tex_id, f32 u, f32 v);  // vtable slot 18
protected:
    Header mHeader;  // offset: 0x70
    bool mFragmentMode;  // offset: 0x78
    bool mOnlineMode;  // offset: 0x79
    bool mVertexOnNative;  // offset: 0x7a
    u32 mChannelMask;  // offset: 0x7c
    f32 mAxisBlend;  // offset: 0x80
    f32 mAxisOffset;  // offset: 0x84
    f32 mMinThreshold;  // offset: 0x88
    f32 mMaxThreshold;  // offset: 0x8c
    f32 mMinScale;  // offset: 0x90
    f32 mMaxScale;  // offset: 0x94
    u32 mClusterNum;  // offset: 0x98
    Cluster* mpCluster;  // offset: 0xa0
    f32 mClusterSize;  // offset: 0xa8
    f32 mDensity;  // offset: 0xac
    MtAABB mAABB;  // offset: 0xb0
    rGrass2Setting* mpSetting[3];  // offset: 0xd0
public:
    static MyDTI DTI;
    static const u32 MAX_PARTITION = 5;
    static const u32 MAX_CHANNEL = 3;
    static const u32 EMPTY_ID = 4294967295;
protected:
    static const u16 DATA_VERSION = 9;
};

class rGrass2Setting : public cResource
{
public:
    class MyDTI;
    struct Header;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Header
    {
    public:
        u32 MAGIC;  // offset: 0x0
        u16 DATA_VERSION;  // offset: 0x4
        u8 MAX_PARTITION;  // offset: 0x6
        u8 MAX_CHANNEL;  // offset: 0x7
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
    rGrass2Setting();
    virtual ~rGrass2Setting();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    void update();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getSettingNum() const;
    rGrass::cSetting* getSetting();
protected:
    Header mHeader;  // offset: 0x70
    rGrass::cSetting mSettingList[8];  // offset: 0x80
public:
    static MyDTI DTI;
protected:
    static const u32 VERSION = 10;
};

inline void* rGrass2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rGrass2Setting::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGrass2Setting::rGrass2Setting() {
    this->::cResource::mAttr = 22;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rGrass2::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rGrass2::DTI);
}

inline u32 rGrass2::getClusterNum() const {
    return mClusterNum;
}

inline rGrass2Setting* rGrass2::getSetting(u32 index) {
    return mpSetting[index];
}

inline void rGrass2::Cluster::operator delete[](void* pObj) {
    // unproven
    MtMemoryAllocator::getAllocator(rGrass2::DTI)->memFree(pObj);
}

inline void* rGrass2::Cluster::operator new[](size_t s) {
    return MtMemoryAllocator::getAllocator(rGrass2::DTI)->memAlloc(s, 16);
}

inline void* rGrass2::Grass::operator new(size_t s) {
    // unproven
    return MtMemoryAllocator::getAllocator(rGrass2::DTI)->memAlloc(s, 16);
}

inline void rGrass2::Triangle::operator delete[](void* pObj) {
    // unproven
    MtMemoryAllocator::getAllocator(rGrass2::DTI)->memFree(pObj);
}

inline void* rGrass2::Triangle::operator new[](size_t s) {
    // unproven
    return MtMemoryAllocator::getAllocator(rGrass2::DTI)->memAlloc(s, 16);
}

inline rGrass2::XOrShift::XOrShift(u32 seed) {
    // unproven
    mRandom[0] = 123456789;
    mRandom[1] = 362436069;
    mRandom[2] = 521288629;
    mRandom[3] = seed;
}

inline void rGrass2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGrass2::DTI)->memFree(p_addr);
}

inline void rGrass2::Grass::operator delete(void* pObj) {
    ::MtMemoryAllocator::getAllocator(::rGrass2::DTI)->memFree(pObj);
}

inline void* rGrass2Setting::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rGrass2Setting::DTI)->memAlloc(sz, align, ::rGrass2Setting::DTI.::MtDTI::mID);
}

inline void rGrass2Setting::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGrass2Setting::DTI)->memFree(p_addr);
}
