// Reconstructed from the game's DWARF debug information.
#include <new>
#include "SlideDic.h"
#include "../HttpPatchManager.h"
#include "../../../../../../MT/MtFile.h"
#include "../../../../../../MT/MtStream.h"
#include "../../../../../../MT/MtString.h"
#include "../../../../../../generated/shared/directory.h"
#include "../../../xvia/path.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opOpen(u8* path, MtFile::MODE mode) {
    if (mode >= MtFile::MODE_WRITE && mode <= MtFile::MODE_READ_WRITE_APPEND) {
        MtString extra_folder = via::path::getDirectoryName(reinterpret_cast<const char*>(path));
        if (!io::directory::exist(extra_folder)) {
            if (!io::directory::create(extra_folder)) {
                return false;
            }
        }
    }
    if (mF.MtFile::open(reinterpret_cast<const char*>(path), mode, false)) {
        mFS.MtFileStream::open(mF);
        mBe = true;
        return true;
    }
    return false;
}

bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore(Patch_SlideDic::cPSlideDicDecode::cPDFile* file, u32 pos, u32 size) {
    if (mMemAdrs == nullptr || mMemSize == 0) {
        return false;
    }
    bool result = false;
    do {
        u32 mbSizeRemain = getMemBufferRemain();
        u32 cpSizeRemain = size;
        u32 ofsBuff = mMemPos;
        u32 sw = (mbSizeRemain != 0) | ((size <= mbSizeRemain) << 1) | ((size <= mMemSize) << 2);
        u32 readSize;
        if (mbSizeRemain != 0) {
            readSize = size <= mbSizeRemain ? size : mbSizeRemain;
        } else {
            readSize = size <= mMemSize ? size : mMemSize;
        }
        switch (sw) {
        case 0:
        case 2:
        case 4:
        case 6:
            if (mMemPos != 0 && !opWrite()) { return false; }
            ofsBuff = 0;
            break;
        }
        if (!file->opRead(mMemAdrs + ofsBuff, pos, readSize)) { return false; }
        mMemPos += readSize;
        result = true;
        pos += readSize;
        size = cpSizeRemain - readSize;
    } while (size != 0);
    return result;
}

bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore4Bp(u32 num, u32 step, u32 times) {
    if (mMemAdrs == nullptr || mMemSize == 0) {
        return false;
    }
    if (mMemPos & 3) {
        return false;
    }
    u32 numSame = 0;
    if (step == 0) {
        numSame = num;
    }
    u32 memSize4B = mMemSize / 4;
    do {
        u32 mbSizeRemain4B = getMemBufferRemain() / 4;
        u32 sw = (mbSizeRemain4B != 0) | ((times <= mbSizeRemain4B) << 1) | ((times <= memSize4B) << 2);
        u32 loops;
        if (mbSizeRemain4B != 0) {
            loops = times <= mbSizeRemain4B ? times : mbSizeRemain4B;
        } else {
            loops = times <= memSize4B ? times : memSize4B;
        }
        u32* dstAdrs = (u32*)getStoreAdrs();
        switch (sw) {
        case 0:
        case 2:
        case 4:
        case 6:
            if (mMemPos != 0 && !opWrite()) {
                return false;
            }
            break;
        default:
            break;
        }
        if (step != 0) {
            for (u32 i = 0; i < loops; i++) {
                dstAdrs[i] = num;
                num += step;
            }
        } else {
            for (u32 i = 0; i < loops; i++) {
                dstAdrs[i] = numSame;
            }
        }
        mMemPos += loops * 4;
        times -= loops;
    } while (times != 0);
    return true;
}

Patch_SlideDic::cPSlideDicDecode::cPSlideDicDecode() {
    mSwSingleMode = false;
    mFMMType = FMM_TYPE_4;
}

Patch_SlideDic::cPSlideDicDecode::~cPSlideDicDecode() {
}

void Patch_SlideDic::cPSlideDicDecode::setItems(MtFileStream* rfs, MtString rfsPath, u8* path, Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_TYPE type, u32 size, u32 ofs, MtString destPath) {
    mFFS = rfs;
    mFFSPath = rfsPath;
    mTarPath = path;
    mPatchType = type;
    mPatchSize = size;
    mPatchOffset = ofs;
    mStoreFolder = destPath;
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::assignDecodeMemory(u8* buffer) {
    const u32 lenPDSxH = 16;
    mBuffer = buffer;
    switch (mFMMType) {
    case FMM_TYPE_0:
        cNewFile.setWorkingMemory(buffer, mSize_B_WRT, mSize_B_WRT == mSize_F_NEW);
        break;
    case FMM_TYPE_1:
        cNewFile.setWorkingMemory(buffer, mSize_B_WRT, mSize_B_WRT == mSize_F_NEW);
        cPatCmd.setWorkingMemory(buffer + mSize_B_WRT, mHeader.offset - lenPDSxH, true);
        break;
    case FMM_TYPE_2:
        cNewFile.setWorkingMemory(buffer, mSize_B_WRT, mSize_B_WRT == mSize_F_NEW);
        cPatCmd.setWorkingMemory(buffer + mSize_B_WRT, mHeader.offset - lenPDSxH, true);
        cPatDic.setWorkingMemory(buffer + mSize_B_WRT + mHeader.offset - lenPDSxH, mPatchSize - mHeader.offset, true);
        break;
    case FMM_TYPE_3:
        cNewFile.setWorkingMemory(buffer, mSize_B_WRT, mSize_B_WRT == mSize_F_NEW);
        cPatCmd.setWorkingMemory(buffer + mSize_B_WRT, mHeader.offset - lenPDSxH, true);
        cPatDic.setWorkingMemory(buffer + mSize_B_WRT + mHeader.offset - lenPDSxH, mPatchSize - mHeader.offset, true);
        cOldFile.setWorkingMemory(buffer + mSize_B_WRT + mSize_F_PDS, cOldFile.mFileSize, !mSwSingleMode);
        break;
    case FMM_TYPE_4:
        cNewFile.setWorkingMemory(buffer, mHeader.decSize, true);
        cPatCmd.setWorkingMemory(buffer + mSize_F_NEW, mHeader.offset - lenPDSxH, true);
        cPatDic.setWorkingMemory(buffer + mSize_F_NEW + mHeader.offset - lenPDSxH, mPatchSize - mHeader.offset, true);
        cOldFile.setWorkingMemory(buffer + mSize_F_NEW + mSize_F_PDS, cOldFile.mFileSize, !mSwSingleMode);
        break;
    default:
        return SLDIC_ERR_UNKNOWN;
    }
    if (!cPatCmd.initialLoad(lenPDSxH, mPatchOffset)) {
        return SLDIC_ERR_READ;
    }
    if (!cPatDic.initialLoad(mHeader.offset, mPatchOffset)) {
        return SLDIC_ERR_READ;
    }
    if (!cOldFile.initialLoad(0, 0)) {
        return SLDIC_ERR_READ;
    }
    return SLDIC_ERR_NONE;
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::initDecode(u32 outputBufferSize) {
    mOutputBufferSize = outputBufferSize;
    cPatCmd.mWhoAmI = PDFID_PAT_CMD;
    cPatDic.mWhoAmI = PDFID_PAT_DIC;
    cNewFile.mWhoAmI = PDFID_NEW_FILE;
    cOldFile.mWhoAmI = PDFID_OLD_FILE;
    return getCurrentPatchFileHeaderData();
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::getCurrentPatchFileHeaderData() {
    const u32 lenPDSxH = 16;
    mFFS->seek(mPatchOffset, MtStream::ORG_BEGIN);
    if (mFFS->read(&mHeader, lenPDSxH) != lenPDSxH) {
        return SLDIC_ERR_READ;
    }
    if (mHeader.magic != 0x41534450 && mHeader.magic != 0x44534450 && mHeader.magic != 0x54534450) {
        return SLDIC_ERR_MAGIC;
    }
    if ((mHeader.ver.sion & 0xffff0000) != 0x01000000) {
        return SLDIC_ERR_VERSION;
    }
    setSingleMode(mHeader.magic == 0x41534450);
    mFnOld = mStoreFolder + reinterpret_cast<const char*>(mTarPath);
    mFnNew = mStoreFolder + reinterpret_cast<const char*>(mTarPath) + ".rec";
    if (!cPatCmd.opOpen(reinterpret_cast<u8*>(const_cast<char*>(mFFSPath.ptr())), MtFile::MODE_READ)) {
        return SLDIC_ERR_OPEN;
    }
    if (!cPatDic.opOpen(reinterpret_cast<u8*>(const_cast<char*>(mFFSPath.ptr())), MtFile::MODE_READ)) {
        return SLDIC_ERR_OPEN;
    }
    if (!mSwSingleMode) {
        if (!cOldFile.opOpen(reinterpret_cast<u8*>(const_cast<char*>(mFnOld.ptr())), MtFile::MODE_READ)) {
            return SLDIC_ERR_OPEN;
        }
        cOldFile.mFileSize = cOldFile.mFS.getLength();
    }
    if (!cNewFile.opOpen(reinterpret_cast<u8*>(const_cast<char*>(mFnNew.ptr())), MtFile::MODE_WRITE)) {
        return SLDIC_ERR_OPEN;
    }
    cNewFile.mFileSize = mHeader.decSize;
    mSize_B_WRT = (mOutputBufferSize + 15) & ~15;
    mSize_B_PCC = (mHeader.offset - lenPDSxH + 15) & ~15;
    mSize_F_PDS = (mPatchSize - lenPDSxH + 15) & ~15;
    mSize_F_OLD = (cOldFile.mFileSize + 15) & ~15;
    mSize_F_NEW = (cNewFile.mFileSize + 15) & ~15;
    if (mSize_B_WRT >= mSize_F_NEW) {
        mSize_B_WRT = mSize_F_NEW;
    }
    mFMMSize[0] = mSize_B_WRT;
    mFMMSize[1] = mSize_B_WRT + mSize_B_PCC;
    mFMMSize[2] = mSize_B_WRT + mSize_F_PDS;
    mFMMSize[3] = mSize_B_WRT + mSize_F_PDS + mSize_F_OLD;
    mFMMSize[4] = mSize_F_NEW + mSize_F_PDS + mSize_F_OLD;
    if (mSize_B_PCC == mSize_F_PDS) {
        mFMMSize[1] = 0;
    }
    if (mSize_F_OLD == 0) {
        mFMMSize[3] = 0;
    }
    if (mSize_B_WRT == mSize_F_NEW) {
        mFMMSize[4] = 0;
    }
    return SLDIC_ERR_NONE;
}

u32 Patch_SlideDic::cPSlideDicDecode::getRequiredMemSize() {
    return mFMMSize[mFMMType];
}

bool Patch_SlideDic::cPSlideDicDecode::reduceRequiredMemSize() {
    if (mFMMType == FMM_TYPE_MINIMUM) {
        return false;
    }
    s32 num = mFMMType;
    do {
        num--;
        if (num < FMM_TYPE_MINIMUM) {
            num = FMM_TYPE_MINIMUM;
        }
        if (num > FMM_TYPE_MAXIMUM) {
            num = FMM_TYPE_MAXIMUM;
        }
    } while (num != FMM_TYPE_MINIMUM && mFMMSize[num] == 0);
    mFMMType = static_cast<FLEX_MEM_MODEL>(num);
    return true;
}

__attribute__((weak)) Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::decode() {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::decode")
    return {};
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::appPatchData_CpDir1B(Patch_SlideDic::TYPE_CMD_CP_DIR_1B* pcmd) {
    u32 loops = (pcmd->cmd >> 24) & 0xf;
    u32 param = pcmd->cmd & 0xffffff;
    if (loops == 0) {
        return SLDIC_ERR_NONE;
    }
    if (loops > 3) {
        return SLDIC_ERR_UNKNOWN;
    }
    if (cNewFile.getStoredSize(true) < loops) {
        return SLDIC_ERR_UNKNOWN;
    }
    if (!cNewFile.opStore(param, loops)) {
        return SLDIC_ERR_WRITE;
    }
    return SLDIC_ERR_NONE;
}

