#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../../MT/MtFile.h"
#include "../../../../../../MT/MtStream.h"
#include "../../../../../../MT/MtString.h"

// Forward declarations
class MtFile;
class MtFileStream;
class MtString;

// Declarations
namespace Patch_SlideDic { class cPSlideDicDecode; }

// Type aliases from DWARF
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        union
        {
        public:
            u32 sion;  // offset: 0x0
            struct
            {
            public:
                u16 build;  // offset: 0x0
                u8 minor;  // offset: 0x2
                u8 major;  // offset: 0x3
            } sub;  // offset: 0x0
        };  // offset: 0x0
    } PDSx_VER;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 pos;  // offset: 0x4
    } TYPE_CMD_CP_BASE;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
    } TYPE_CMD_CP_DIR_1B;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
    } TYPE_CMD_CP_DIR_4B;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 pos;  // offset: 0x4
    } TYPE_CMD_CP_PATCH;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 data;  // offset: 0x4
    } TYPE_CMD_SAME_DATA;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 iData;  // offset: 0x4
        u32 aData;  // offset: 0x8
    } TYPE_CMD_SERIAL_4B;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 num;  // offset: 0x4
        u32 pos;  // offset: 0x8
    } TYPE_CMD_SL_BASE;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        u32 cmd;  // offset: 0x0
        u32 num;  // offset: 0x4
        u32 pos;  // offset: 0x8
    } TYPE_CMD_SL_PATCH;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    typedef struct
    {
    public:
        union
        {
        public:
            u32 magic;  // offset: 0x0
            u8 mg[4];  // offset: 0x0
        };  // offset: 0x0
        u32 offset;  // offset: 0x4
        u32 decSize;  // offset: 0x8
        Patch_SlideDic::PDSx_VER ver;  // offset: 0xc
    } PDSx_HEAD;
}  // namespace Patch_SlideDic

namespace Patch_SlideDic {
    class cPSlideDicDecode
    {
    public:
        enum SLDIC_PATCH_TYPE
        {
            SLDIC_PATCH_ALONE = 0,
            SLDIC_PATCH_SLDIC = 1,
            SLDIC_PATCH_SLTXT = 2,
            SLDIC_PATCH_KNOWN = 3,
            SLDIC_PATCH_SL_MAX = 4,
        };
        enum PDFileID
        {
            PDFID_PAT_CMD = 0,
            PDFID_PAT_DIC = 1,
            PDFID_NEW_FILE = 2,
            PDFID_OLD_FILE = 3,
        };
        enum FLEX_MEM_MODEL
        {
            FMM_TYPE_0 = 0,
            FMM_TYPE_1 = 1,
            FMM_TYPE_2 = 2,
            FMM_TYPE_3 = 3,
            FMM_TYPE_4 = 4,
            FMM_TYPE_MAX = 5,
            FMM_TYPE_Error = 6,
            FMM_TYPE_MINIMUM = 0,
            FMM_TYPE_MAXIMUM = 4,
        };
        enum SLDIC_ERR_TYPE
        {
            SLDIC_ERR_NONE = 0,
            SLDIC_ERR_OPEN = 1,
            SLDIC_ERR_READ = 2,
            SLDIC_ERR_WRITE = 3,
            SLDIC_ERR_MAGIC = 4,
            SLDIC_ERR_VERSION = 5,
            SLDIC_ERR_UNKNOWN = 6,
            SLDIC_ERR_ABORT = 7,
            SLDIC_ERR_FMM = 8,
            SLDIC_ERR_MAX = 9,
        };
    public:
        class cPDFile;
    public:
        class cPDFile
        {
        public:
            cPDFile();
            ~cPDFile();
            void setID(Patch_SlideDic::cPSlideDicDecode::PDFileID id);
            u32 getSeekCounter();
            u32 getReadCounter();
            u32 getWriteCounter();
            bool opOpen(u8* path, MtFile::MODE mode);
            void opClose();
            void setWorkingMemory(u8* adrs, u32 size, bool swOnMem);
            bool initialLoad(u32 r_ofs, u32 f_ofs);
            bool opRead(u8* buff, u32 pos, u32 size);
            bool opStore(Patch_SlideDic::cPSlideDicDecode::cPDFile* file, u32 pos, u32 size);
            bool opStore(u32 num, u32 size);
            bool opStore4Bp(u32 num, u32 step, u32 times);
            bool opWrite();
            u32 getMemBufferRemain();
            u32 getMemBufferSize();
            u8* getMemBufferAddress();
            u8* getStoreAdrs();
            u32 getStoredSize(bool swSabun);
        public:
            bool mBe;  // offset: 0x0
            bool mOnMemory;  // offset: 0x1
            Patch_SlideDic::cPSlideDicDecode::PDFileID mWhoAmI;  // offset: 0x4
            MtFile mF;  // offset: 0x8
            MtFileStream mFS;  // offset: 0x450
            u32 mFileSize;  // offset: 0x460
            u32 mWriteSize;  // offset: 0x464
            u32 mPos;  // offset: 0x468
            u32 mReadOffset;  // offset: 0x46c
            u32 mFileOffset;  // offset: 0x470
            u8* mMemAdrs;  // offset: 0x478
            u32 mMemSize;  // offset: 0x480
            u32 mMemPos;  // offset: 0x484
            u32 mCntSeek;  // offset: 0x488
            u32 mCntRead;  // offset: 0x48c
            u32 mCntWrite;  // offset: 0x490
        };
    public:
        cPSlideDicDecode();
        ~cPSlideDicDecode();
        void setSingleMode(bool sw);
        SLDIC_ERR_TYPE getCurrentPatchFileHeaderData();
        void setItems(MtFileStream* rfs, MtString rfsPath, u8* path, SLDIC_PATCH_TYPE type, u32 size, u32 ofs, MtString destPath);
        SLDIC_ERR_TYPE initDecode(u32 outputBufferSize);
        u32 getRequiredMemSize();
        void setMemoryModel(FLEX_MEM_MODEL fmm);
        bool reduceRequiredMemSize();
        SLDIC_ERR_TYPE assignDecodeMemory(u8* buffer);
        SLDIC_ERR_TYPE decode();
        SLDIC_ERR_TYPE appPatchData_CpBase(Patch_SlideDic::TYPE_CMD_CP_BASE* pcmd);
        SLDIC_ERR_TYPE appPatchData_SLBase(Patch_SlideDic::TYPE_CMD_SL_BASE* pcmd);
        SLDIC_ERR_TYPE appPatchData_CpPatch(Patch_SlideDic::TYPE_CMD_CP_PATCH* pcmd);
        SLDIC_ERR_TYPE appPatchData_SLPatch(Patch_SlideDic::TYPE_CMD_SL_PATCH* pcmd);
        SLDIC_ERR_TYPE appPatchData_CpDir1B(Patch_SlideDic::TYPE_CMD_CP_DIR_1B* pcmd);
        SLDIC_ERR_TYPE appPatchData_CpDir4B(Patch_SlideDic::TYPE_CMD_CP_DIR_4B* pcmd, u32 pos);
        SLDIC_ERR_TYPE appPatchData_SameData(Patch_SlideDic::TYPE_CMD_SAME_DATA* pcmd);
        SLDIC_ERR_TYPE appPatchData_Serial4B(Patch_SlideDic::TYPE_CMD_SERIAL_4B* pcmd);
    public:
        Patch_SlideDic::PDSx_HEAD mHeader;  // offset: 0x0
        u8* mBuffer;  // offset: 0x10
        MtFileStream* mFFS;  // offset: 0x18
        MtString mFFSPath;  // offset: 0x20
        u8* mTarPath;  // offset: 0x28
        SLDIC_PATCH_TYPE mPatchType;  // offset: 0x30
        u32 mPatchSize;  // offset: 0x34
        u32 mPatchOffset;  // offset: 0x38
        MtString mStoreFolder;  // offset: 0x40
        MtString mFnOld;  // offset: 0x48
        MtString mFnNew;  // offset: 0x50
        cPDFile cPatCmd;  // offset: 0x58
        cPDFile cPatDic;  // offset: 0x4f0
        cPDFile cNewFile;  // offset: 0x988
        cPDFile cOldFile;  // offset: 0xe20
        bool mSwSingleMode;  // offset: 0x12b8
        FLEX_MEM_MODEL mFMMType;  // offset: 0x12bc
        u32 mFMMSize[5];  // offset: 0x12c0
        Patch_SlideDic::TYPE_CMD_CP_BASE mCpBase;  // offset: 0x12d4
        Patch_SlideDic::TYPE_CMD_CP_PATCH mCpPatch;  // offset: 0x12dc
        Patch_SlideDic::TYPE_CMD_CP_DIR_1B mCpDir1B;  // offset: 0x12e4
        Patch_SlideDic::TYPE_CMD_CP_DIR_4B mCpDir4B;  // offset: 0x12e8
        Patch_SlideDic::TYPE_CMD_SL_BASE mSLBase;  // offset: 0x12ec
        Patch_SlideDic::TYPE_CMD_SL_PATCH mSLPatch;  // offset: 0x12f8
        Patch_SlideDic::TYPE_CMD_SAME_DATA mSameData;  // offset: 0x1304
        Patch_SlideDic::TYPE_CMD_SERIAL_4B mSerial4B;  // offset: 0x130c
        u32 mOutputBufferSize;  // offset: 0x1318
        u32 mSize_B_WRT;  // offset: 0x131c
        u32 mSize_B_PCC;  // offset: 0x1320
        u32 mSize_F_PDS;  // offset: 0x1324
        u32 mSize_F_OLD;  // offset: 0x1328
        u32 mSize_F_NEW;  // offset: 0x132c
        u32 mCmdBuffer[4];  // offset: 0x1330
    };
}  // namespace Patch_SlideDic

inline void Patch_SlideDic::cPSlideDicDecode::setSingleMode(bool sw) {
    mSwSingleMode = sw;
}

inline Patch_SlideDic::cPSlideDicDecode::cPDFile::cPDFile() : mF(nullptr, MtFile::MODE_UNDEFINED) {
    // unproven
    mBe = false;
    mOnMemory = false;
    mWhoAmI = PDFID_PAT_CMD;
    mFileOffset = 0u;
    mPos = 0u;
    mReadOffset = 0u;
    mFileSize = 0u;
    mWriteSize = 0u;
    mCntWrite = 0u;
    mCntSeek = 0u;
    mCntRead = 0u;
    mMemSize = 0u;
    mMemPos = 0u;
    mMemAdrs = nullptr;
}

inline u32 Patch_SlideDic::cPSlideDicDecode::cPDFile::getMemBufferRemain() {
    u32 size = mMemSize - mMemPos;
    if (size > mMemSize) {
        size = 0;
    }
    return size;
}

inline u8* Patch_SlideDic::cPSlideDicDecode::cPDFile::getStoreAdrs() {
    return mMemAdrs + mMemPos;
}

inline u32 Patch_SlideDic::cPSlideDicDecode::cPDFile::getStoredSize(bool swSabun) {
    u32 size = mWriteSize + mMemPos;
    if (swSabun) {
        if (mFileSize < size) {
            return 0;
        }
        return mFileSize - size;
    }
    return size;
}

inline bool Patch_SlideDic::cPSlideDicDecode::cPDFile::initialLoad(u32 r_ofs, u32 f_ofs) {
    mReadOffset = r_ofs;
    mFileOffset = f_ofs;
    if (mOnMemory && mMemSize != 0) {
        if (!mBe) {
            return false;
        }
        if (mMemAdrs == nullptr) {
            return false;
        }
        mCntSeek++;
        mFS.seek(r_ofs + f_ofs, MtStream::ORG_BEGIN);
        mCntRead++;
        return mFS.read(mMemAdrs, mMemSize) == mMemSize;
    }
    return true;
}

inline void Patch_SlideDic::cPSlideDicDecode::cPDFile::opClose() {
    if (mBe) {
        mFS.close();
    }
    mBe = false;
}

inline bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opRead(u8* buff, u32 pos, u32 size) {
    mPos = pos;
    if (mOnMemory) {
        for (u32 i = 0; i < size; i++) {
            buff[i] = mMemAdrs[mPos + i];
        }
    } else {
        mCntSeek++;
        mFS.seek(mReadOffset + mPos + mFileOffset, MtStream::ORG_BEGIN);
        mCntRead++;
        if (mFS.read(buff, size) != size) { return false; }
    }
    return true;
}

inline bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore(u32 num, u32 size) {
    if (mMemAdrs == nullptr || mMemSize == 0) {
        return false;
    }
    s32 i, j;
    if (getMemBufferRemain() < size && mMemPos != 0) {
        if (!opWrite()) {
            return false;
        }
    }
    for (i = 0, j = size - 1; i < static_cast<s32>(size); i++, j--) {
        mMemAdrs[mMemPos + i] = num >> (j * 8);
    }
    mMemPos += size;
    return true;
}

inline bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opWrite() {
    mCntWrite++;
    u32 ws = mFS.write(mMemAdrs, mMemPos);
    if (ws != mMemPos) {
        return false;
    }
    mWriteSize += ws;
    mMemPos = 0;
    return true;
}

inline void Patch_SlideDic::cPSlideDicDecode::cPDFile::setWorkingMemory(u8* adrs, u32 size, bool swOnMem) {
    mMemAdrs = adrs;
    mMemSize = size;
    mMemPos = 0;
    mOnMemory = swOnMem;
}

inline Patch_SlideDic::cPSlideDicDecode::cPDFile::~cPDFile() {
    opClose();
}
