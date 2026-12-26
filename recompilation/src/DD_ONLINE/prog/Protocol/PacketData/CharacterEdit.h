#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataEditInfo;
class CDataEditParam;
class CDataEditParamPalette;
class CDataUnlockEditParam;

// Type aliases from DWARF
using CEditParamPalette = CDataEditParamPalette;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataEditInfo : public CPacketDataBase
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
    explicit CDataEditInfo();
    explicit CDataEditInfo(u8, u8, u16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16);
public:
    u8 m_ucSex;  // offset: 0x8
    u8 m_ucVoice;  // offset: 0x9
    u16 m_usVoicePitch;  // offset: 0xa
    u8 m_ucPersonality;  // offset: 0xc
    u8 m_ucSpeechFreq;  // offset: 0xd
    u8 m_ucBodyType;  // offset: 0xe
    u8 m_ucHair;  // offset: 0xf
    u8 m_ucBeard;  // offset: 0x10
    u8 m_ucMakeup;  // offset: 0x11
    u8 m_ucScar;  // offset: 0x12
    u8 m_ucEyePresetNo;  // offset: 0x13
    u8 m_ucNosePresetNo;  // offset: 0x14
    u8 m_ucMouthPresetNo;  // offset: 0x15
    u8 m_ucEyebrowTexNo;  // offset: 0x16
    u8 m_ucColorSkin;  // offset: 0x17
    u8 m_ucColorHair;  // offset: 0x18
    u8 m_ucColorBeard;  // offset: 0x19
    u8 m_ucColorEyebrow;  // offset: 0x1a
    u8 m_ucColorREye;  // offset: 0x1b
    u8 m_ucColorLEye;  // offset: 0x1c
    u8 m_ucColorMakeup;  // offset: 0x1d
    u16 m_usSokutobu;  // offset: 0x1e
    u16 m_usHitai;  // offset: 0x20
    u16 m_usMimiJyouge;  // offset: 0x22
    u16 m_usKannkaku;  // offset: 0x24
    u16 m_usMabisasiJyouge;  // offset: 0x26
    u16 m_usHanakuchiJyouge;  // offset: 0x28
    u16 m_usAgoSakiHaba;  // offset: 0x2a
    u16 m_usAgoZengo;  // offset: 0x2c
    u16 m_usAgoSakiJyouge;  // offset: 0x2e
    u16 m_usHitomiOokisa;  // offset: 0x30
    u16 m_usMeOokisa;  // offset: 0x32
    u16 m_usMeKaiten;  // offset: 0x34
    u16 m_usMayuKaiten;  // offset: 0x36
    u16 m_usMimiOokisa;  // offset: 0x38
    u16 m_usMimiMuki;  // offset: 0x3a
    u16 m_usElfMimi;  // offset: 0x3c
    u16 m_usMikenTakasa;  // offset: 0x3e
    u16 m_usMikenHaba;  // offset: 0x40
    u16 m_usHohoboneRyou;  // offset: 0x42
    u16 m_usHohoboneJyouge;  // offset: 0x44
    u16 m_usHohoniku;  // offset: 0x46
    u16 m_usErahoneJyouge;  // offset: 0x48
    u16 m_usErahoneHaba;  // offset: 0x4a
    u16 m_usHanaJyouge;  // offset: 0x4c
    u16 m_usHanaHaba;  // offset: 0x4e
    u16 m_usHanaTakasa;  // offset: 0x50
    u16 m_usHanaKakudo;  // offset: 0x52
    u16 m_usKuchiHaba;  // offset: 0x54
    u16 m_usKuchiAtsusa;  // offset: 0x56
    u16 m_usEyebrowUVOffsetX;  // offset: 0x58
    u16 m_usEyebrowUVOffsetY;  // offset: 0x5a
    u16 m_usWrinkle;  // offset: 0x5c
    u16 m_usWrinkleAlbedoBlendRate;  // offset: 0x5e
    u16 m_usWrinkleDetailNormalPower;  // offset: 0x60
    u16 m_usMuscleAlbedoBlendRate;  // offset: 0x62
    u16 m_usMuscleDetailNormalPower;  // offset: 0x64
    u16 m_usHeight;  // offset: 0x66
    u16 m_usHeadSize;  // offset: 0x68
    u16 m_usNeckOffset;  // offset: 0x6a
    u16 m_usNeckScale;  // offset: 0x6c
    u16 m_usUpperBodyScaleX;  // offset: 0x6e
    u16 m_usBellySize;  // offset: 0x70
    u16 m_usTeatScale;  // offset: 0x72
    u16 m_usTekubiSize;  // offset: 0x74
    u16 m_usKoshiOffset;  // offset: 0x76
    u16 m_usKoshiSize;  // offset: 0x78
    u16 m_usAnkleOffset;  // offset: 0x7a
    u16 m_usFat;  // offset: 0x7c
    u16 m_usMuscle;  // offset: 0x7e
    u16 m_usMotionFilter;  // offset: 0x80
    static MyDTI DTI;
};

class CDataEditParamPalette : public CPacketDataBase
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
    explicit CDataEditParamPalette();
    explicit CDataEditParamPalette(u32, u32);
public:
    u32 m_unParamTypeId;  // offset: 0x8
    u32 m_unUID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataUnlockEditParam : public CPacketDataBase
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
    explicit CDataUnlockEditParam();
    explicit CDataUnlockEditParam(const CEditParamPalette&, u8);
public:
    CEditParamPalette m_EditParamPalette;  // offset: 0x8
    u8 m_ucUnlockType;  // offset: 0x18
    static MyDTI DTI;
};

class CDataEditParam : public CPacketDataBase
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
    explicit CDataEditParam();
    explicit CDataEditParam(const CEditParamPalette&, b8, b8, b8);
public:
    CEditParamPalette m_EditParamPalette;  // offset: 0x8
    b8 m_bIsValid;  // offset: 0x18
    b8 m_bIsGp;  // offset: 0x19
    b8 m_bIsPitchEnable;  // offset: 0x1a
    static MyDTI DTI;
};

inline void* CDataEditInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEditInfo::CDataEditInfo() {
    this->m_usMotionFilter = 0;
    this->m_usKoshiSize = 0;
    this->m_usAnkleOffset = 0;
    this->m_usFat = 0;
    this->m_usMuscle = 0;
    this->m_usBellySize = 0;
    this->m_usTeatScale = 0;
    this->m_usTekubiSize = 0;
    this->m_usKoshiOffset = 0;
    this->m_usHeadSize = 0;
    this->m_usNeckOffset = 0;
    this->m_usNeckScale = 0;
    this->m_usUpperBodyScaleX = 0;
    this->m_usWrinkleDetailNormalPower = 0;
    this->m_usMuscleAlbedoBlendRate = 0;
    this->m_usMuscleDetailNormalPower = 0;
    this->m_usHeight = 0;
    this->m_usEyebrowUVOffsetX = 0;
    this->m_usEyebrowUVOffsetY = 0;
    this->m_usWrinkle = 0;
    this->m_usWrinkleAlbedoBlendRate = 0;
    this->m_usHanaTakasa = 0;
    this->m_usHanaKakudo = 0;
    this->m_usKuchiHaba = 0;
    this->m_usKuchiAtsusa = 0;
    this->m_usErahoneJyouge = 0;
    this->m_usErahoneHaba = 0;
    this->m_usHanaJyouge = 0;
    this->m_usHanaHaba = 0;
    this->m_usMikenHaba = 0;
    this->m_usHohoboneRyou = 0;
    this->m_usHohoboneJyouge = 0;
    this->m_usHohoniku = 0;
    this->m_usMimiOokisa = 0;
    this->m_usMimiMuki = 0;
    this->m_usElfMimi = 0;
    this->m_usMikenTakasa = 0;
    this->m_usHitomiOokisa = 0;
    this->m_usMeOokisa = 0;
    this->m_usMeKaiten = 0;
    this->m_usMayuKaiten = 0;
    this->m_usHanakuchiJyouge = 0;
    this->m_usAgoSakiHaba = 0;
    this->m_usAgoZengo = 0;
    this->m_usAgoSakiJyouge = 0;
    this->m_usHitai = 0;
    this->m_usMimiJyouge = 0;
    this->m_usKannkaku = 0;
    this->m_usMabisasiJyouge = 0;
    this->m_ucColorHair = 0;
    this->m_ucColorBeard = 0;
    this->m_ucColorEyebrow = 0;
    this->m_ucColorREye = 0;
    this->m_ucColorLEye = 0;
    this->m_ucColorMakeup = 0;
    this->m_usSokutobu = 0;
    this->m_ucBeard = 0;
    this->m_ucMakeup = 0;
    this->m_ucScar = 0;
    this->m_ucEyePresetNo = 0;
    this->m_ucNosePresetNo = 0;
    this->m_ucMouthPresetNo = 0;
    this->m_ucEyebrowTexNo = 0;
    this->m_ucColorSkin = 0;
    this->m_ucSex = 0;
    this->m_ucVoice = 0;
    this->m_usVoicePitch = 0;
    this->m_ucPersonality = 0;
    this->m_ucSpeechFreq = 0;
    this->m_ucBodyType = 0;
    this->m_ucHair = 0;
}

inline void* CDataEditParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEditParam::CDataEditParam() {
    this->m_bIsPitchEnable = false;
    this->m_bIsValid = false;
    this->m_bIsGp = false;
}

inline void* CDataEditParamPalette::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEditParamPalette::CDataEditParamPalette() {
    this->m_unParamTypeId = 0;
    this->m_unUID = 0;
}

inline void* CDataUnlockEditParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUnlockEditParam::CDataUnlockEditParam() {
    this->m_ucUnlockType = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataEditInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEditInfo::DTI);
}

inline void* CDataEditInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEditInfo::DTI)->memAlloc(sz, align, ::CDataEditInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataEditParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEditParam::DTI);
}

inline MtAllocator* CDataEditParamPalette::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEditParamPalette::DTI);
}

inline void* CDataEditParamPalette::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEditParamPalette::DTI)->memAlloc(sz, align, ::CDataEditParamPalette::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataUnlockEditParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUnlockEditParam::DTI);
}

template <>
inline int nPacket::Write<CDataEditInfo>(CPacket& packet, const CDataEditInfo& d) {
    if (::nPacket::Write(packet, d.m_ucSex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucVoice) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usVoicePitch) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucPersonality) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSpeechFreq) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucBodyType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucHair) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucBeard) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMakeup) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucScar) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEyePresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucNosePresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMouthPresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEyebrowTexNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorSkin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorHair) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorBeard) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorEyebrow) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorREye) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorLEye) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColorMakeup) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usSokutobu) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHitai) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMimiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usKannkaku) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMabisasiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHanakuchiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAgoSakiHaba) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAgoZengo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAgoSakiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHitomiOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMeOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMeKaiten) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMayuKaiten) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMimiOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMimiMuki) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usElfMimi) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMikenTakasa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMikenHaba) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHohoboneRyou) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHohoboneJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHohoniku) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usErahoneJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usErahoneHaba) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHanaJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHanaHaba) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHanaTakasa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHanaKakudo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usKuchiHaba) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usKuchiAtsusa) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usEyebrowUVOffsetX) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usEyebrowUVOffsetY) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usWrinkle) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usWrinkleAlbedoBlendRate) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usWrinkleDetailNormalPower) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMuscleAlbedoBlendRate) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMuscleDetailNormalPower) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHeight) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usHeadSize) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usNeckOffset) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usNeckScale) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usUpperBodyScaleX) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usBellySize) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usTeatScale) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usTekubiSize) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usKoshiOffset) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usKoshiSize) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAnkleOffset) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usFat) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMuscle) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMotionFilter) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataEditInfo>(CPacket& packet, CDataEditInfo& d) {
    if (::nPacket::Read(packet, d.m_ucSex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucVoice) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usVoicePitch) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPersonality) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSpeechFreq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucBodyType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucHair) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucBeard) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMakeup) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucScar) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEyePresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucNosePresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMouthPresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEyebrowTexNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorSkin) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorHair) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorBeard) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorEyebrow) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorREye) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorLEye) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColorMakeup) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usSokutobu) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHitai) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMimiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usKannkaku) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMabisasiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHanakuchiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usAgoSakiHaba) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usAgoZengo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usAgoSakiJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHitomiOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMeOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMeKaiten) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMayuKaiten) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMimiOokisa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMimiMuki) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usElfMimi) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMikenTakasa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMikenHaba) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHohoboneRyou) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHohoboneJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHohoniku) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usErahoneJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usErahoneHaba) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHanaJyouge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHanaHaba) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHanaTakasa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHanaKakudo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usKuchiHaba) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usKuchiAtsusa) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usEyebrowUVOffsetX) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usEyebrowUVOffsetY) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usWrinkle) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usWrinkleAlbedoBlendRate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usWrinkleDetailNormalPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMuscleAlbedoBlendRate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMuscleDetailNormalPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHeight) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHeadSize) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usNeckOffset) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usNeckScale) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usUpperBodyScaleX) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usBellySize) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usTeatScale) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usTekubiSize) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usKoshiOffset) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usKoshiSize) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usAnkleOffset) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usFat) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMuscle) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMotionFilter) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataEditParam>(CPacket& packet, CDataEditParam& d) {
    if (::nPacket::Read(packet, d.m_EditParamPalette.m_unParamTypeId) != 0) {
        if (::nPacket::Read(packet, d.m_EditParamPalette.m_unUID) != 0) {
            if (::nPacket::Read(packet, d.m_bIsValid) != 0) {
                if (::nPacket::Read(packet, d.m_bIsGp) != 0) {
                    return ::nPacket::Read(packet, d.m_bIsPitchEnable) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataUnlockEditParam>(CPacket& packet, CDataUnlockEditParam& d) {
    if (::nPacket::Read(packet, d.m_EditParamPalette.m_unParamTypeId) != 0) {
        if (::nPacket::Read(packet, d.m_EditParamPalette.m_unUID) != 0) {
            return ::nPacket::Read(packet, d.m_ucUnlockType) != 0;
        }
    }
    return 0;
}
