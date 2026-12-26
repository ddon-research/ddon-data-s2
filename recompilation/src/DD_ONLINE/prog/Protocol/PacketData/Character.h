#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Common.h"
#include "Community.h"
#include "GP.h"
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCharacterEquipData;
class CDataCharacterListElement;
class CDataCommonU32;
class CDataEditInfo;
class CDataEquipItemInfo;
class CDataGPCourseValid;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

namespace nCharacter {
    enum E_EDIT_BODY_TYPE
    {
        EDIT_BODY_TYPE_NONE = 0,
        EDIT_BODY_TYPE_MALE = 1,
        EDIT_BODY_TYPE_FEMALE = 2,
    };
}  // namespace nCharacter

namespace nCharacter {
    enum E_EDIT_PALETTE_PARAM_TYPE
    {
        EDIT_PALETTE_PARAM_TYPE_NONE = 0,
        EDIT_PALETTE_PARAM_TYPE_HAIR_COLOR = 1,
        EDIT_PALETTE_PARAM_TYPE_HAIR_PARTS = 2,
        EDIT_PALETTE_PARAM_TYPE_MAKEUP_PARTS = 3,
        EDIT_PALETTE_PARAM_TYPE_SCAR_PARTS = 4,
        EDIT_PALETTE_PARAM_TYPE_PERSONALITY = 5,
        EDIT_PALETTE_PARAM_TYPE_EYE_PRESET = 6,
        EDIT_PALETTE_PARAM_TYPE_EYEBROW_PARTS = 7,
        EDIT_PALETTE_PARAM_TYPE_NOSE_PRESET = 8,
        EDIT_PALETTE_PARAM_TYPE_MOUTH_PRESET = 9,
        EDIT_PALETTE_PARAM_TYPE_BEARD_PARTS = 10,
        EDIT_PALETTE_PARAM_TYPE_SKIN_COLOR = 11,
        EDIT_PALETTE_PARAM_TYPE_MAKEUP_COLOR = 12,
        EDIT_PALETTE_PARAM_TYPE_VOICE_PL_MALE = 13,
        EDIT_PALETTE_PARAM_TYPE_VOICE_PL_FEMALE = 14,
        EDIT_PALETTE_PARAM_TYPE_VOICE_PAWN_MALE = 15,
        EDIT_PALETTE_PARAM_TYPE_VOICE_PAWN_FEMALE = 16,
        EDIT_PALETTE_PARAM_TYPE_SPEECH_FREQ = 17,
        EDIT_PALETTE_PARAM_TYPE_NUM = 18,
    };
}  // namespace nCharacter

namespace nCharacter {
    enum E_EDIT_UPDATE_TYPE
    {
        EDIT_UPDATE_TYPE_NONE = 0,
        EDIT_UPDATE_TYPE_PAY = 1,
        EDIT_UPDATE_TYPE_FREE = 2,
        EDIT_UPDATE_TYPE_ALL = 3,
        EDIT_UPDATE_TYPE_PAWN_REWARD = 4,
    };
}  // namespace nCharacter

namespace nCharacter {
    enum E_ONLINE_STATUS
    {
        ONLINE_STATUS_NONE = 0,
        ONLINE_STATUS_ONLINE = 1,
        ONLINE_STATUS_OFFLINE = 2,
        ONLINE_STATUS_LEAVING = 3,
        ONLINE_STATUS_BUSY = 4,
        ONLINE_STATUS_ENTRY_BOARD = 5,
        ONLINE_STATUS_QUICK_MATCH = 6,
        ONLINE_STATUS_EVENT = 7,
        ONLINE_STATUS_CONTENTS = 8,
        ONLINE_STATUS_PT_LEADER = 9,
        ONLINE_STATUS_PT_MEMBER = 10,
        ONLINE_STATUS_LOST = 11,
        ONLINE_STATUS_SERVER_MOVE = 12,
        ONLINE_STATUS_NUM = 13,
    };
}  // namespace nCharacter

namespace nCharacter {
    enum E_WALLET_POINT_TYPE
    {
        WALLET_POINT_TYPE_INVALID = 0,
        WALLET_POINT_TYPE_TOP = 1,
        WALLET_POINT_TYPE_GOLD = 1,
        WALLET_POINT_TYPE_RIM = 2,
        WALLET_POINT_TYPE_ORB = 3,
        WALLET_POINT_TYPE_TICKET = 4,
        WALLET_POINT_TYPE_GP = 5,
        WALLET_POINT_TYPE_SUPPORT = 6,
        WALLET_POINT_TYPE_JP_RESET = 7,
        WALLET_POINT_TYPE_CP_RESET = 8,
        WALLET_POINT_TYPE_MAX = 9,
        WALLET_POINT_TYPE_NUM = 8,
    };
}  // namespace nCharacter

// Declarations
class CDataCharacterEquipPresetData;
class CDataCharacterLevelParam;
class CDataCharacterListInfo;
class CDataCharacterMessage;
class CDataCharacterMsgLink;
class CDataCharacterMsgSet;
class CDataCharacterReleaseElement;
class CDataCharacterSearchParam;
class CDataCommunicationShortCut;
class CDataEditParts;
class CDataEmotionData;
class CDataHistoryElement;
class CDataItemStorageIndicateNum;
class CDataMasterInfo;
class CDataMatchingProfile;
class CDataMyRoomOption;
class CDataShortCut;
class CDataUnlockEmotion;
class CDataUpdateWalletPoint;
class CDataWallet;
class CDataWalletPoint;

// Type aliases from DWARF
using CCharacterListElement = CDataCharacterListElement;
using CEditInfo = CDataEditInfo;
using CMatchingProfile = CDataMatchingProfile;
using CWalletPoint = CDataWalletPoint;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using b8 = bool;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataCharacterEquipPresetData : public CPacketDataBase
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
    explicit CDataCharacterEquipPresetData();
    explicit CDataCharacterEquipPresetData(u32, const char*, u8, const MtTypedArray<CDataCharacterEquipData>&);
public:
    u32 m_unPresetNo;  // offset: 0x8
    MtString m_wstrPresetName;  // offset: 0x10
    u8 m_ucJob;  // offset: 0x18
    MtTypedArray<CDataCharacterEquipData> m_PresetEquipList;  // offset: 0x20
    static MyDTI DTI;
};

class CDataCharacterLevelParam : public CPacketDataBase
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
    explicit CDataCharacterLevelParam();
    explicit CDataCharacterLevelParam(u16, u16, u16, u16, u16, u16, u16, u16, u16, u16);
public:
    u16 m_usAttack;  // offset: 0x8
    u16 m_usMagAttack;  // offset: 0xa
    u16 m_usDefence;  // offset: 0xc
    u16 m_usMagDefence;  // offset: 0xe
    u16 m_usStrength;  // offset: 0x10
    u16 m_usDownPower;  // offset: 0x12
    u16 m_usShakePower;  // offset: 0x14
    u16 m_usStunPower;  // offset: 0x16
    u16 m_usConstitution;  // offset: 0x18
    u16 m_usGuts;  // offset: 0x1a
    static MyDTI DTI;
};

class CDataCharacterMessage : public CPacketDataBase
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
    explicit CDataCharacterMessage();
    explicit CDataCharacterMessage(u32, const char*, u32, b8);
public:
    u32 m_unMessageNo;  // offset: 0x8
    MtString m_wstrMessage;  // offset: 0x10
    u32 m_unEmotion;  // offset: 0x18
    b8 m_bEmotoChat;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataCharacterMsgLink : public CPacketDataBase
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
    explicit CDataCharacterMsgLink();
    explicit CDataCharacterMsgLink(u32, u32, u32);
public:
    u32 m_unMessageSetNo;  // offset: 0x8
    u32 m_unMessageNo;  // offset: 0xc
    u32 m_unPercent;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCharacterMsgSet : public CPacketDataBase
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
    explicit CDataCharacterMsgSet();
    explicit CDataCharacterMsgSet(u32, const char*, const MtTypedArray<CDataCharacterMessage>&);
public:
    u32 m_unSetNo;  // offset: 0x8
    MtString m_wstrMsgSetName;  // offset: 0x10
    MtTypedArray<CDataCharacterMessage> m_CharacterMessageList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataCharacterReleaseElement : public CPacketDataBase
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
    explicit CDataCharacterReleaseElement();
    explicit CDataCharacterReleaseElement(u32);
public:
    u32 m_unReleaseElementNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCharacterSearchParam : public CPacketDataBase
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
    explicit CDataCharacterSearchParam();
    explicit CDataCharacterSearchParam(const char*, const char*);
public:
    MtString m_wstrFirstName;  // offset: 0x8
    MtString m_wstrLastName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCommunicationShortCut : public CPacketDataBase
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
    explicit CDataCommunicationShortCut();
    explicit CDataCommunicationShortCut(u32, u32, u8, u8, u32);
public:
    u32 m_unPageNo;  // offset: 0x8
    u32 m_unButtonNo;  // offset: 0xc
    u8 m_ucType;  // offset: 0x10
    u8 m_ucCategory;  // offset: 0x11
    u32 m_unId;  // offset: 0x14
    static MyDTI DTI;
};

class CDataEditParts : public CPacketDataBase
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
    explicit CDataEditParts();
    explicit CDataEditParts(u32, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unParamType;  // offset: 0x8
    MtTypedArray<CDataCommonU32> m_PartsIdList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataEmotionData : public CPacketDataBase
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
    explicit CDataEmotionData();
    explicit CDataEmotionData(u32);
public:
    u32 m_unEmotionId;  // offset: 0x8
    static MyDTI DTI;
};

class CDataHistoryElement : public CPacketDataBase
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
    explicit CDataHistoryElement();
    explicit CDataHistoryElement(u8, u32, u32, u64);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unTargetID;  // offset: 0xc
    u32 m_unParam;  // offset: 0x10
    u64 m_ullDateTime;  // offset: 0x18
    static MyDTI DTI;
};

class CDataItemStorageIndicateNum : public CPacketDataBase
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
    explicit CDataItemStorageIndicateNum();
    explicit CDataItemStorageIndicateNum(u32 in_ItemNum, u8 in_StorageType);
public:
    u32 m_unItemNum;  // offset: 0x8
    u8 m_ucStorageType;  // offset: 0xc
    static MyDTI DTI;
};

class CDataMasterInfo : public CPacketDataBase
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
    explicit CDataMasterInfo();
    explicit CDataMasterInfo(u32, s8);
public:
    u32 m_unUniqueID;  // offset: 0x8
    s8 m_cMasterIndex;  // offset: 0xc
    static MyDTI DTI;
};

class CDataMatchingProfile : public CPacketDataBase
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
    explicit CDataMatchingProfile();
    explicit CDataMatchingProfile(u8, u32, u8, u32, u32, u32, u32, const char*, b8);
public:
    u8 m_ucEntryJob;  // offset: 0x8
    u32 m_unEntryJobLevel;  // offset: 0xc
    u8 m_ucCurrentJob;  // offset: 0x10
    u32 m_unCurrentJobLevel;  // offset: 0x14
    u32 m_unObjectiveType1;  // offset: 0x18
    u32 m_unObjectiveType2;  // offset: 0x1c
    u32 m_unPlayStyle;  // offset: 0x20
    MtString m_wstrComment;  // offset: 0x28
    b8 m_bIsJoinParty;  // offset: 0x30
    static MyDTI DTI;
};

class CDataMyRoomOption : public CPacketDataBase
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
    explicit CDataMyRoomOption();
    explicit CDataMyRoomOption(const MtTypedArray<CDataCommonU32>&, u32);
public:
    MtTypedArray<CDataCommonU32> m_BgmAcquirementNoList;  // offset: 0x8
    u32 m_unBgmAcquirementNo;  // offset: 0x28
    static MyDTI DTI;
};

class CDataShortCut : public CPacketDataBase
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
    explicit CDataShortCut();
    explicit CDataShortCut(u32, u32, u32, u32, u32, u8);
public:
    u32 m_unPageNo;  // offset: 0x8
    u32 m_unButtonNo;  // offset: 0xc
    u32 m_unShortcutID;  // offset: 0x10
    u32 m_unU32Data;  // offset: 0x14
    u32 m_unF32Data;  // offset: 0x18
    u8 m_ucExexType;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataUnlockEmotion : public CPacketDataBase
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
    explicit CDataUnlockEmotion();
    explicit CDataUnlockEmotion(u32, u8);
public:
    u32 m_unEmotionId;  // offset: 0x8
    u8 m_ucUnlockType;  // offset: 0xc
    static MyDTI DTI;
};

class CDataWalletPoint : public CPacketDataBase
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
    explicit CDataWalletPoint();
    explicit CDataWalletPoint(u8, u32);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unValue;  // offset: 0xc
    static MyDTI DTI;
};

class CDataCharacterListInfo : public CPacketDataBase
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
    explicit CDataCharacterListInfo();
    explicit CDataCharacterListInfo(const CCharacterListElement&, const CEditInfo&, const CMatchingProfile&, const MtTypedArray<CDataEquipItemInfo>&, const MtTypedArray<CDataGPCourseValid>&, u8, const char*, const char*, b8);
public:
    CCharacterListElement m_CharacterListElement;  // offset: 0x8
    CEditInfo m_EditInfo;  // offset: 0x70
    CMatchingProfile m_MatchingProfile;  // offset: 0xf8
    MtTypedArray<CDataEquipItemInfo> m_EquipList;  // offset: 0x130
    MtTypedArray<CDataGPCourseValid> m_GpCourseValidList;  // offset: 0x150
    u8 m_ucNextFlowType;  // offset: 0x170
    MtString m_wstrClanName;  // offset: 0x178
    MtString m_wstrClanShortName;  // offset: 0x180
    b8 m_bIsClanMemberNotice;  // offset: 0x188
    static MyDTI DTI;
};

class CDataUpdateWalletPoint : public CPacketDataBase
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
    explicit CDataUpdateWalletPoint();
    explicit CDataUpdateWalletPoint(const CWalletPoint&, s32, u32);
public:
    CWalletPoint m_PointParam;  // offset: 0x8
    s32 m_nAddPoint;  // offset: 0x18
    u32 m_unExtraBonusPoint;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataWallet : public CPacketDataBase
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
    explicit CDataWallet();
    explicit CDataWallet(const MtTypedArray<CDataUpdateWalletPoint>&);
public:
    MtTypedArray<CDataUpdateWalletPoint> m_UpdateWalletPointList;  // offset: 0x8
    static MyDTI DTI;
};

inline void* CDataCharacterEquipPresetData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterEquipPresetData::CDataCharacterEquipPresetData() : m_unPresetNo(0u), m_ucJob(static_cast<u8>(0)) {
}

inline void* CDataCharacterLevelParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterLevelParam::CDataCharacterLevelParam() {
    this->m_usConstitution = 0;
    this->m_usGuts = 0;
    this->m_usStrength = 0;
    this->m_usDownPower = 0;
    this->m_usShakePower = 0;
    this->m_usStunPower = 0;
    this->m_usAttack = 0;
    this->m_usMagAttack = 0;
    this->m_usDefence = 0;
    this->m_usMagDefence = 0;
}

inline void* CDataCharacterListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataCharacterMessage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterMessage::CDataCharacterMessage() : m_unMessageNo(0u) {
    this->m_unEmotion = 0;
    this->m_bEmotoChat = false;
}

inline void* CDataCharacterMsgLink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterMsgLink::CDataCharacterMsgLink() {
    this->m_unMessageSetNo = 0;
    this->m_unMessageNo = 0;
    this->m_unPercent = 0;
}

inline void* CDataCharacterMsgSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterMsgSet::CDataCharacterMsgSet() : m_unSetNo(0u) {
}

inline void* CDataCharacterReleaseElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterReleaseElement::CDataCharacterReleaseElement() {
    this->m_unReleaseElementNo = 0;
}

inline void* CDataCharacterSearchParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterSearchParam::CDataCharacterSearchParam() {
}

inline void* CDataCommunicationShortCut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommunicationShortCut::CDataCommunicationShortCut() {
    this->m_unId = 0;
    this->m_ucType = 0;
    this->m_ucCategory = 0;
    this->m_unPageNo = 0;
    this->m_unButtonNo = 0;
}

inline void* CDataEditParts::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEditParts::CDataEditParts() : m_unParamType(0u) {
}

inline void* CDataEmotionData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEmotionData::CDataEmotionData() {
    this->m_unEmotionId = 0;
}

inline void* CDataHistoryElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataHistoryElement::CDataHistoryElement() {
    this->m_ucType = 0;
    this->m_unTargetID = 0;
    this->m_unParam = 0;
    this->m_ullDateTime = 0;
}

inline void* CDataItemStorageIndicateNum::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataItemStorageIndicateNum::CDataItemStorageIndicateNum() {
    this->m_unItemNum = 0;
    this->m_ucStorageType = 0;
}

inline void* CDataMasterInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMasterInfo::CDataMasterInfo() {
    this->m_unUniqueID = 0;
    this->m_cMasterIndex = 0;
}

inline void* CDataMatchingProfile::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMatchingProfile::CDataMatchingProfile() : m_ucEntryJob(static_cast<u8>(0)), m_unEntryJobLevel(0u), m_ucCurrentJob(static_cast<u8>(0)) {
    this->m_unObjectiveType2 = 0;
    this->m_unPlayStyle = 0;
    this->m_unCurrentJobLevel = 0;
    this->m_unObjectiveType1 = 0;
    this->m_bIsJoinParty = true;
}

inline void* CDataMyRoomOption::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMyRoomOption::CDataMyRoomOption() {
    this->m_unBgmAcquirementNo = 0;
}

inline void* CDataShortCut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataShortCut::CDataShortCut() {
    this->m_ucExexType = 0;
    this->m_unF32Data = 0;
    this->m_unShortcutID = 0;
    this->m_unU32Data = 0;
    this->m_unPageNo = 0;
    this->m_unButtonNo = 0;
}

inline void* CDataUnlockEmotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUnlockEmotion::CDataUnlockEmotion() {
    this->m_unEmotionId = 0;
    this->m_ucUnlockType = 0;
}

inline void* CDataUpdateWalletPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataWallet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWallet::CDataWallet() {
}

inline void* CDataWalletPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWalletPoint::CDataWalletPoint() {
    this->m_ucType = 0;
    this->m_unValue = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataCharacterListInfo::CDataCharacterListInfo() : m_ucNextFlowType(0), m_bIsClanMemberNotice(0) {
}

inline CDataItemStorageIndicateNum::CDataItemStorageIndicateNum(u32 in_ItemNum, u8 in_StorageType) {
    m_unItemNum = in_ItemNum;
    m_ucStorageType = in_StorageType;
}

inline CDataUpdateWalletPoint::CDataUpdateWalletPoint() {
    m_nAddPoint = 0;
    m_unExtraBonusPoint = 0;
}

inline void* CDataCharacterEquipPresetData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterEquipPresetData::DTI)->memAlloc(sz, align, ::CDataCharacterEquipPresetData::DTI.::MtDTI::getID());
}

inline void CDataCharacterEquipPresetData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCharacterEquipPresetData::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCharacterLevelParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterLevelParam::DTI);
}

inline void* CDataCharacterLevelParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterLevelParam::DTI)->memAlloc(sz, align, ::CDataCharacterLevelParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCharacterListInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterListInfo::DTI);
}

inline MtAllocator* CDataCharacterMessage::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterMessage::DTI);
}

inline void* CDataCharacterMsgLink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterMsgLink::DTI)->memAlloc(sz, align, ::CDataCharacterMsgLink::DTI.::MtDTI::getID());
}

inline void CDataCharacterMsgLink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCharacterMsgLink::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCharacterMsgSet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterMsgSet::DTI);
}

inline MtAllocator* CDataCharacterReleaseElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterReleaseElement::DTI);
}

inline MtAllocator* CDataCharacterSearchParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterSearchParam::DTI);
}

inline void* CDataCharacterSearchParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterSearchParam::DTI)->memAlloc(sz, align, ::CDataCharacterSearchParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCommunicationShortCut::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCommunicationShortCut::DTI);
}

inline MtAllocator* CDataEditParts::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEditParts::DTI);
}

inline void* CDataEmotionData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEmotionData::DTI)->memAlloc(sz, align, ::CDataEmotionData::DTI.::MtDTI::getID());
}

inline void CDataEmotionData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataEmotionData::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataHistoryElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataHistoryElement::DTI);
}

inline MtAllocator* CDataItemStorageIndicateNum::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataItemStorageIndicateNum::DTI);
}

inline void CDataItemStorageIndicateNum::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataItemStorageIndicateNum::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataMasterInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMasterInfo::DTI);
}

inline MtAllocator* CDataMatchingProfile::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMatchingProfile::DTI);
}

inline void* CDataMatchingProfile::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMatchingProfile::DTI)->memAlloc(sz, align, ::CDataMatchingProfile::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataMyRoomOption::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMyRoomOption::DTI);
}

inline void* CDataMyRoomOption::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMyRoomOption::DTI)->memAlloc(sz, align, ::CDataMyRoomOption::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataShortCut::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataShortCut::DTI);
}

inline MtAllocator* CDataUnlockEmotion::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUnlockEmotion::DTI);
}

inline MtAllocator* CDataUpdateWalletPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUpdateWalletPoint::DTI);
}

inline MtAllocator* CDataWallet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWallet::DTI);
}

inline void* CDataWallet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataWallet::DTI)->memAlloc(sz, align, ::CDataWallet::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataWalletPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWalletPoint::DTI);
}

template <> inline int nPacket::Write<CDataCharacterMessage>(CPacket& packet, const MtTypedArray<CDataCharacterMessage>& mtar);

template <> inline int nPacket::Read<CDataUnlockEmotion>(CPacket& packet, CDataUnlockEmotion& d) {
    if (::nPacket::Read(packet, d.m_unEmotionId) != 0) {
        return ::nPacket::Read(packet, d.m_ucUnlockType) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataMatchingProfile>(CPacket& packet, const CDataMatchingProfile& d) {
    if (::nPacket::Write(packet, d.m_ucEntryJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEntryJobLevel) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCurrentJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCurrentJobLevel) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unObjectiveType1) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unObjectiveType2) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unPlayStyle) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrComment) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsJoinParty) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataMatchingProfile>(CPacket& packet, CDataMatchingProfile& d) {
    if (::nPacket::Read(packet, d.m_ucEntryJob) != 0) {
        if (::nPacket::Read(packet, d.m_unEntryJobLevel) != 0) {
            if (::nPacket::Read(packet, d.m_ucCurrentJob) != 0) {
                if (::nPacket::Read(packet, d.m_unCurrentJobLevel) != 0) {
                    if (::nPacket::Read(packet, d.m_unObjectiveType1) != 0) {
                        if (::nPacket::Read(packet, d.m_unObjectiveType2) != 0) {
                            if (::nPacket::Read(packet, d.m_unPlayStyle) != 0) {
                                if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                    return ::nPacket::Read(packet, d.m_bIsJoinParty) != 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataWalletPoint>(CPacket& packet, const CDataWalletPoint& d) {
    if (::nPacket::Write(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unValue) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataWalletPoint>(CPacket& packet, CDataWalletPoint& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        return ::nPacket::Read(packet, d.m_unValue) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataUpdateWalletPoint>(CPacket& packet, CDataUpdateWalletPoint& d) {
    if (::nPacket::Read(packet, d.m_PointParam) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nAddPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExtraBonusPoint) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataWallet>(CPacket& packet, CDataWallet& d) {
    return ::nPacket::Read(packet, d.m_UpdateWalletPointList) != 0;
}

template <> inline int nPacket::Read<CDataCharacterReleaseElement>(CPacket& packet, CDataCharacterReleaseElement& d) {
    return ::nPacket::Read(packet, d.m_unReleaseElementNo) != 0;
}

template <> inline int nPacket::Write<CDataCharacterMessage>(CPacket& packet, const CDataCharacterMessage& d) {
    if (::nPacket::Write(packet, d.m_unMessageNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrMessage) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEmotion) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bEmotoChat) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCharacterMessage>(CPacket& packet, CDataCharacterMessage& d) {
    if (::nPacket::Read(packet, d.m_unMessageNo) != 0) {
        if (::nPacket::Read(packet, d.m_wstrMessage) != 0) {
            if (::nPacket::Read(packet, d.m_unEmotion) != 0) {
                return ::nPacket::Read(packet, d.m_bEmotoChat) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataCharacterMsgSet>(CPacket& packet, const CDataCharacterMsgSet& d) {
    if (::nPacket::Write(packet, d.m_unSetNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrMsgSetName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterMessageList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCharacterMsgSet>(CPacket& packet, CDataCharacterMsgSet& d) {
    if (::nPacket::Read(packet, d.m_unSetNo) != 0) {
        if (::nPacket::Read(packet, d.m_wstrMsgSetName) != 0) {
            return ::nPacket::Read(packet, d.m_CharacterMessageList) != 0;
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCharacterListInfo>(CPacket& packet, CDataCharacterListInfo& d) {
    if (::nPacket::Read(packet, d.m_CharacterListElement) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_EditInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_MatchingProfile) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_EquipList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_GpCourseValidList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucNextFlowType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrClanName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrClanShortName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsClanMemberNotice) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataHistoryElement>(CPacket& packet, CDataHistoryElement& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_unTargetID) != 0) {
            if (::nPacket::Read(packet, d.m_unParam) != 0) {
                return ::nPacket::Read(packet, d.m_ullDateTime) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataMasterInfo>(CPacket& packet, const CDataMasterInfo& d) {
    if (::nPacket::Write(packet, d.m_unUniqueID) != 0) {
        if (::nPacket::Write(packet, d.m_cMasterIndex) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMasterInfo>(CPacket& packet, CDataMasterInfo& d) {
    if (::nPacket::Read(packet, d.m_unUniqueID) != 0) {
        return ::nPacket::Read(packet, d.m_cMasterIndex) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataShortCut>(CPacket& packet, const CDataShortCut& d) {
    if (::nPacket::Write(packet, d.m_unPageNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unButtonNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unShortcutID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unU32Data) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unF32Data) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucExexType) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataShortCut>(CPacket& packet, CDataShortCut& d) {
    if (::nPacket::Read(packet, d.m_unPageNo) != 0) {
        if (::nPacket::Read(packet, d.m_unButtonNo) != 0) {
            if (::nPacket::Read(packet, d.m_unShortcutID) != 0) {
                if (::nPacket::Read(packet, d.m_unU32Data) != 0) {
                    if (::nPacket::Read(packet, d.m_unF32Data) != 0) {
                        return ::nPacket::Read(packet, d.m_ucExexType) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataCommunicationShortCut>(CPacket& packet, const CDataCommunicationShortCut& d) {
    if (::nPacket::Write(packet, d.m_unPageNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unButtonNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCategory) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unId) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCommunicationShortCut>(CPacket& packet, CDataCommunicationShortCut& d) {
    if (::nPacket::Read(packet, d.m_unPageNo) != 0) {
        if (::nPacket::Read(packet, d.m_unButtonNo) != 0) {
            if (::nPacket::Read(packet, d.m_ucType) != 0) {
                if (::nPacket::Read(packet, d.m_ucCategory) != 0) {
                    return ::nPacket::Read(packet, d.m_unId) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCharacterLevelParam>(CPacket& packet, CDataCharacterLevelParam& d) {
    if (::nPacket::Read(packet, d.m_usAttack) != 0) {
        if (::nPacket::Read(packet, d.m_usMagAttack) != 0) {
            if (::nPacket::Read(packet, d.m_usDefence) != 0) {
                if (::nPacket::Read(packet, d.m_usMagDefence) != 0) {
                    if (::nPacket::Read(packet, d.m_usStrength) != 0) {
                        if (::nPacket::Read(packet, d.m_usDownPower) != 0) {
                            if (::nPacket::Read(packet, d.m_usShakePower) != 0) {
                                if (::nPacket::Read(packet, d.m_usStunPower) != 0) {
                                    if (::nPacket::Read(packet, d.m_usConstitution) != 0) {
                                        return ::nPacket::Read(packet, d.m_usGuts) != 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataEditParts>(CPacket& packet, CDataEditParts& d) {
    if (::nPacket::Read(packet, d.m_unParamType) != 0) {
        return ::nPacket::Read(packet, d.m_PartsIdList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataMasterInfo>(CPacket& packet, const MtTypedArray<CDataMasterInfo>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}

template <> inline int nPacket::Write<CDataCharacterMessage>(CPacket& packet, const MtTypedArray<CDataCharacterMessage>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCharacterMessage& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataWalletPoint>(CPacket& packet, const MtTypedArray<CDataWalletPoint>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataWalletPoint& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataCharacterMsgSet>(CPacket& packet, const MtTypedArray<CDataCharacterMsgSet>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCharacterMsgSet& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataShortCut>(CPacket& packet, const MtTypedArray<CDataShortCut>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataShortCut& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataCommunicationShortCut>(CPacket& packet, const MtTypedArray<CDataCommunicationShortCut>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCommunicationShortCut& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}
