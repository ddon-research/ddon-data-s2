#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtStream.h"

// Forward declarations
struct MtFloat2;
struct MtFloat3;
struct MtFloat4;
class MtStream;
class cPrioThkCmdAddBreakTarget;
class cPrioThkCmdAddCoreNearTarget;
class cPrioThkCmdAddEnemy;
class cPrioThkCmdAddErosionRequest;
class cPrioThkCmdAddEvaluation;
class cPrioThkCmdAddHiPrioEnemy;
class cPrioThkCmdAddParty;
class cPrioThkCmdAddPartyAction;
class cPrioThkCmdAddPartyHp;
class cPrioThkCmdAddPartyHpForShift;
class cPrioThkCmdAddPartyOcd;
class cPrioThkCmdAddPartyStamina;
class cPrioThkCmdAddPartyStatus;
class cPrioThkCmdIsAction;
class cPrioThkCmdIsAutoSituation;
class cPrioThkCmdIsDanger;
class cPrioThkCmdIsEvaluation;
class cPrioThkCmdIsGuardBit;
class cPrioThkCmdIsHp;
class cPrioThkCmdIsNotice;
class cPrioThkCmdIsOrder;
class cPrioThkCmdIsOtherFlag;
class cPrioThkCmdIsPartyJob;
class cPrioThkCmdIsReload;
class cPrioThkCmdIsShl;
class cPrioThkCmdIsStageNo;
class cPrioThkCmdIsStageType;
class cPrioThkCmdIsStamina;
class cPrioThkCmdIsStatusCounter;
class cPrioThkCmdIsStatusEx;
class cSetInfoEnemy;
class cSetInfoNpc;
class cSetInfoOm;
class cSetInfoOmBowlOfLife;
class cSetInfoOmCtrl;
class cSetInfoOmGather;
class cSetInfoOmTreasureBox;
namespace nCollision { class cGeometryExpansion; }
namespace nCollision { class cObjectBase; }
namespace nZone { class ShapeInfoAABB; }
namespace nZone { class ShapeInfoArea; }
namespace nZone { class ShapeInfoBase; }
namespace nZone { class ShapeInfoCapsule; }
namespace nZone { class ShapeInfoCone; }
namespace nZone { class ShapeInfoCylinder; }
namespace nZone { class ShapeInfoLine; }
namespace nZone { class ShapeInfoOBB; }
namespace nZone { class ShapeInfoPanel; }
namespace nZone { class ShapeInfoPoint; }
namespace nZone { class ShapeInfoSphere; }
namespace rAcquirement { class rNormalSkillData; }
class rAreaMasterSpotData;
class rAttackParam;
class rEmCategory;
class rEmResTable;
class rHumanEnemyParam;
class rJointOrder;
class rJumpParamTbl;
class rMetaSet;
class rNpcLedgerList;
class rOcdPriorityParam;
class rPrologueHmStatus;
class rReaction;
class rShopGoods;
class rSoundParamOfs;

// Declarations
class MtDataReader;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_STR = MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f32 = float;
using f64 = double;
using s16 = short;
using s32 = int;
using s64 = __int64_t;
using s8 = signed char;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class MtDataReader
{
    friend class cPrioThkCmdAddBreakTarget;
    friend class cPrioThkCmdAddCoreNearTarget;
    friend class cPrioThkCmdAddEnemy;
    friend class cPrioThkCmdAddErosionRequest;
    friend class cPrioThkCmdAddEvaluation;
    friend class cPrioThkCmdAddHiPrioEnemy;
    friend class cPrioThkCmdAddParty;
    friend class cPrioThkCmdAddPartyAction;
    friend class cPrioThkCmdAddPartyHp;
    friend class cPrioThkCmdAddPartyHpForShift;
    friend class cPrioThkCmdAddPartyOcd;
    friend class cPrioThkCmdAddPartyStamina;
    friend class cPrioThkCmdAddPartyStatus;
    friend class cPrioThkCmdIsAction;
    friend class cPrioThkCmdIsAutoSituation;
    friend class cPrioThkCmdIsDanger;
    friend class cPrioThkCmdIsEvaluation;
    friend class cPrioThkCmdIsGuardBit;
    friend class cPrioThkCmdIsHp;
    friend class cPrioThkCmdIsNotice;
    friend class cPrioThkCmdIsOrder;
    friend class cPrioThkCmdIsOtherFlag;
    friend class cPrioThkCmdIsPartyJob;
    friend class cPrioThkCmdIsReload;
    friend class cPrioThkCmdIsShl;
    friend class cPrioThkCmdIsStageNo;
    friend class cPrioThkCmdIsStageType;
    friend class cPrioThkCmdIsStamina;
    friend class cPrioThkCmdIsStatusCounter;
    friend class cPrioThkCmdIsStatusEx;
    friend class cSetInfoEnemy;
    friend class cSetInfoNpc;
    friend class cSetInfoOm;
    friend class cSetInfoOmBowlOfLife;
    friend class cSetInfoOmCtrl;
    friend class cSetInfoOmGather;
    friend class cSetInfoOmTreasureBox;
    friend class nCollision::cGeometryExpansion;
    friend class nCollision::cObjectBase;
    friend class nZone::ShapeInfoAABB;
    friend class nZone::ShapeInfoArea;
    friend class nZone::ShapeInfoBase;
    friend class nZone::ShapeInfoCapsule;
    friend class nZone::ShapeInfoCone;
    friend class nZone::ShapeInfoCylinder;
    friend class nZone::ShapeInfoLine;
    friend class nZone::ShapeInfoOBB;
    friend class nZone::ShapeInfoPanel;
    friend class nZone::ShapeInfoPoint;
    friend class nZone::ShapeInfoSphere;
    friend class rAcquirement::rNormalSkillData;
    friend class rAreaMasterSpotData;
    friend class rAttackParam;
    friend class rEmCategory;
    friend class rEmResTable;
    friend class rHumanEnemyParam;
    friend class rJointOrder;
    friend class rJumpParamTbl;
    friend class rMetaSet;
    friend class rNpcLedgerList;
    friend class rOcdPriorityParam;
    friend class rPrologueHmStatus;
    friend class rReaction;
    friend class rShopGoods;
    friend class rSoundParamOfs;
public:
    MtDataReader(MtStream& in, u32 bufsiz);
    virtual ~MtDataReader();
    u8 readU8();
    s8 readS8();
    u32 readString(MT_STR buf, u32 bufmax);
    virtual u16 readU16();  // vtable slot 2
    virtual u32 readU32();  // vtable slot 3
    virtual u64 readU64();  // vtable slot 4
    virtual size_t readUPtr();  // vtable slot 5
    virtual s16 readS16();  // vtable slot 6
    virtual s32 readS32();  // vtable slot 7
    virtual s64 readS64();  // vtable slot 8
    virtual size_t readSPtr();  // vtable slot 9
    virtual f32 readF32();  // vtable slot 10
    virtual f64 readF64();  // vtable slot 11
    virtual MtFloat2 readV2();  // vtable slot 12
    virtual MtFloat3 readV3();  // vtable slot 13
    virtual MtFloat4 readV4();  // vtable slot 14
    virtual u32 read(void* ptr, u32 bytes);  // vtable slot 15
    void align(u32 n);
    void skip(u32 bytes);
    void flush();
    u32 getPosition();
    u32 getLength();
    u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);
    bool isReadable() const;
protected:
    bool refill();
    const MtDataReader& operator=(const MtDataReader&);
protected:
    MtStream& mStream;  // offset: 0x8
    u8* mBuffer;  // offset: 0x10
    u32 mSeekPt;  // offset: 0x18
    u32 mBufsiz;  // offset: 0x1c
    u32 mBufsizMax;  // offset: 0x20
    u8 mLocalBuffer[4096];  // offset: 0x24
public:
    static const s32 DEFAULT_BUFFERSIZE = 4096;
};

inline u32 MtDataReader::getLength() {
    return mStream.getLength();
}

inline bool MtDataReader::isReadable() const {
    return mStream.isReadable();
}

inline s8 MtDataReader::readS8() {
    if ((this->mSeekPt >= this->mBufsiz) && !this->::MtDataReader::refill()) {
        return 0;
    }
    s8 n = static_cast<s8>(this->mBuffer[this->mSeekPt]);
    this->mSeekPt = this->mSeekPt + 1u;
    return n;
}

inline u8 MtDataReader::readU8() {
    if ((this->mSeekPt >= this->mBufsiz) && !this->::MtDataReader::refill()) {
        return 0;
    }
    u8 n = *(this->mBuffer + this->mSeekPt);
    this->mSeekPt = this->mSeekPt + 1u;
    return n;
}
