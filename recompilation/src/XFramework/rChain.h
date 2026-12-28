#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
namespace nChain { struct ChainInfo; }
namespace nChain { struct ColInfo; }
class uChain;
class uCnsChain;
class uCnsTinyChain;

// Declarations
class rChain;
class rChainCol;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rChain : public cResource
{
    friend class uChain;
    friend class uCnsChain;
public:
    class MyDTI;
    struct Header;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR, MtDTI*, size_t, u32, u32);
    };
public:
    struct Header
    {
    public:
        Header();
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 data_size;  // offset: 0x8
        u8 chain_info_num;  // offset: 0xc
        u8 reserve[3];  // offset: 0xd
    };
public:
    u32 getTimeStamp();
    static MtDTI* getMyDTIPtr();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    nChain::ChainInfo* getChainInfo(u32 index) const;
    u32 getChainInfoNum();
protected:
    Header mHeader;  // offset: 0x70
    nChain::ChainInfo* mpChainInfo;  // offset: 0x80
    u32 mTimeStamp;  // offset: 0x88
public:
    static const u32 DATA_VERSION;
    static MyDTI DTI;
};

class rChainCol : public cResource
{
    friend class uChain;
    friend class uCnsChain;
    friend class uCnsTinyChain;
public:
    class MyDTI;
    struct Header;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR, MtDTI*, size_t, u32, u32);
    };
public:
    struct Header
    {
    public:
        Header();
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 colinfo_num;  // offset: 0x8
        u32 data_size;  // offset: 0xc
    };
public:
    static MtDTI* getMyDTIPtr();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getColInfoNum();
    u32 getTimeStamp();
    const nChain::ColInfo* getColInfo(u32 i);
protected:
    Header mHeader;  // offset: 0x70
    nChain::ColInfo* mpColInfo;  // offset: 0x80
    u32 mTimeStamp;  // offset: 0x88
public:
    static const u32 DATA_VERSION;
    static MyDTI DTI;
};

inline rChain::Header::Header() {
}

inline rChainCol::Header::Header() {
}

// Included after the classes: the generic bodies below need these complete.
#include "nJointAnimator.h"

inline nChain::ChainInfo* rChain::getChainInfo(u32 index) const {
    // unproven
    return &mpChainInfo[index];
}

inline u32 rChain::getChainInfoNum() {
    // unproven
    return mHeader.chain_info_num;
}

inline u32 rChain::getTimeStamp() {
    return mTimeStamp;
}

inline const nChain::ColInfo* rChainCol::getColInfo(u32 i) {
    // unproven
    return i < mHeader.colinfo_num ? &mpColInfo[i] : nullptr;
}

inline u32 rChainCol::getColInfoNum() {
    // unproven
    return mHeader.colinfo_num;
}

inline u32 rChainCol::getTimeStamp() {
    return mTimeStamp;
}
