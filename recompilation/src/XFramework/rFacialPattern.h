#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class uFacial;

// Declarations
struct FACIAL_PARAM;
class rFacialPattern;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

struct FACIAL_PARAM
{
public:
    enum TYPE
    {
        T_UNKNOWN = 0,
        T_VECTOR3 = 1,
        T_VECTOR3_CONST = 2,
        T_QUATERNION = 3,
        T_QUATERNION_CONST = 4,
    };
public:
    u8 type;  // offset: 0x0
    u8 usage;  // offset: 0x1
    u8 jnt_type;  // offset: 0x2
    u8 jnt_no;  // offset: 0x3
    f32 weight;  // offset: 0x4
    u32 param_size;  // offset: 0x8
    void* pparam;  // offset: 0x10
};

class rFacialPattern : public cResource
{
    friend class uFacial;
public:
    class MyDTI;
    struct FACIAL_HDR;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR, MtDTI*, size_t, u32, u32);
    };
public:
    struct FACIAL_HDR
    {
    public:
        u32 magic;  // offset: 0x0
        u16 version;  // offset: 0x4
        u16 param_num;  // offset: 0x6
        u32 frame_num;  // offset: 0x8
        f32 base_trans_x;  // offset: 0xc
        f32 base_trans_y;  // offset: 0x10
        f32 base_trans_z;  // offset: 0x14
        FACIAL_PARAM param[1];  // offset: 0x18
    };
public:
    static MtDTI* getMyDTIPtr();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getFrameNum() const;
    u32 getParamNum() const;
    const FACIAL_PARAM* getParam() const;
private:
    void* memAlloc(u32);
    void memFree(void*);
protected:
    FACIAL_HDR* mpHdr;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static const u16 DATA_VERSION = 1;
};
