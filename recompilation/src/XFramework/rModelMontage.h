#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class uModel;

// Declarations
class rModelMontage;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class rModelMontage : public cResource
{
public:
    class MyDTI;
    struct HEADER;
    struct PARTS;
    struct MONTAGE;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR, MtDTI*, size_t, u32, u32);
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 parts_num;  // offset: 0x8
        u32 montage_num;  // offset: 0xc
        rModelMontage::PARTS* parts;  // offset: 0x10
        rModelMontage::MONTAGE* montage;  // offset: 0x18
    };
public:
    struct PARTS
    {
    public:
        u32 no : 16;  // offset: 0x0
        u32 type : 16;  // offset: 0x0
        u32 group;  // offset: 0x4
    };
public:
    struct MONTAGE
    {
    public:
        u32 kind[4];  // offset: 0x0
        f32 scale;  // offset: 0x10
    };
public:
    static MtDTI* getMyDTIPtr();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    virtual void apply(uModel*, u32);  // vtable slot 16
    f32 getMontageScale(u32);
    virtual u32 getMontageNum();  // vtable slot 17
    virtual MT_CTSTR getExt() const;  // vtable slot 7
protected:
    HEADER* mpHeader;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 2;
};
