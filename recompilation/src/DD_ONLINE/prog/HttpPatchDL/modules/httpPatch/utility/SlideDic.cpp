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

Patch_SlideDic::cPSlideDicDecode::cPSlideDicDecode() {
    mSwSingleMode = false;
    mFMMType = FMM_TYPE_4;
}

Patch_SlideDic::cPSlideDicDecode::~cPSlideDicDecode() {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::~cPSlideDicDecode")
    /* stub */
}

__attribute__((weak)) Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::getCurrentPatchFileHeaderData() {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::getCurrentPatchFileHeaderData")
    return {};
}

__attribute__((weak)) void Patch_SlideDic::cPSlideDicDecode::setItems(MtFileStream* rfs, MtString rfsPath, u8* path, Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_TYPE type, u32 size, u32 ofs, MtString destPath) {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::setItems")
    /* stub */
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::initDecode(u32 outputBufferSize) {
    mOutputBufferSize = outputBufferSize;
    cPatCmd.mWhoAmI = PDFID_PAT_CMD;
    cPatDic.mWhoAmI = PDFID_PAT_DIC;
    cNewFile.mWhoAmI = PDFID_NEW_FILE;
    cOldFile.mWhoAmI = PDFID_OLD_FILE;
    return getCurrentPatchFileHeaderData();
}

u32 Patch_SlideDic::cPSlideDicDecode::getRequiredMemSize() {
    return mFMMSize[mFMMType];
}

bool Patch_SlideDic::cPSlideDicDecode::reduceRequiredMemSize() {
    // Approximate from the ELF
    Patch_SlideDic::cPSlideDicDecode::FLEX_MEM_MODEL v0_0;
    if (mFMMType == FMM_TYPE_0) {
        return false;
    } else {
        v0_0 = mFMMType;
    }
    unsigned int v1_0;
    s32 num;
    for (;;) {
        if (((static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u) == 0) {
            v1_0 = (static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u;
            num = 0;
            break;
        } else {
            if (mFMMSize[static_cast<int>((static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u)] == 0) {
                v0_0 = static_cast<Patch_SlideDic::cPSlideDicDecode::FLEX_MEM_MODEL>((static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u);
            } else {
                v1_0 = (static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u;
                num = (static_cast<int>(((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) <= 4) ? (((v0_0 - 1) <= -1) ? 0u : static_cast<unsigned int>(v0_0 - 1)) : 4u;
                break;
            }
        }
    }
    mFMMType = static_cast<Patch_SlideDic::cPSlideDicDecode::FLEX_MEM_MODEL>(num);
    return true;
}

__attribute__((weak)) Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::assignDecodeMemory(u8* buffer) {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::assignDecodeMemory")
    return {};
}

__attribute__((weak)) Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::decode() {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::decode")
    return {};
}

Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE Patch_SlideDic::cPSlideDicDecode::appPatchData_CpDir1B(Patch_SlideDic::TYPE_CMD_CP_DIR_1B* pcmd) {
    // Approximate from the ELF
    u32 param = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pcmd) + 0);
    unsigned int v0_0;
    unsigned int v0_1;
    u32 v0_2;
    unsigned int i0_3;
    unsigned int v0_8;
    unsigned int v0_9;
    Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE b2_10;
    if (((param >> 24) & 15u) == 0) {
        b2_10 = SLDIC_ERR_NONE;
        return b2_10;
    } else {
        if (((param >> 24) & 15u) > 3u) {
            b2_10 = SLDIC_ERR_UNKNOWN;
            return b2_10;
        } else {
            if (((cNewFile.mFileSize < (cNewFile.mMemPos + cNewFile.mWriteSize)) ? 0u : ((cNewFile.mFileSize - cNewFile.mMemPos) - cNewFile.mWriteSize)) < ((param >> 24) & 15u)) {
                b2_10 = SLDIC_ERR_UNKNOWN;
                return b2_10;
            } else {
                if (cNewFile.mMemAdrs == nullptr) {
                    b2_10 = SLDIC_ERR_WRITE;
                    return b2_10;
                } else {
                    if (cNewFile.mMemSize == 0) {
                        b2_10 = SLDIC_ERR_WRITE;
                        return b2_10;
                    } else {
                        if (((cNewFile.mMemSize < (cNewFile.mMemSize - cNewFile.mMemPos)) ? 0u : (cNewFile.mMemSize - cNewFile.mMemPos)) < ((param >> 24) & 15u)) {
                            if (cNewFile.mMemPos != 0) {
                                cNewFile.mCntWrite = cNewFile.mCntWrite + 1u;
                                u32 t0 = cNewFile.mFS.::MtFileStream::write(static_cast<const void*>(cNewFile.mMemAdrs), cNewFile.mMemPos);
                                if (cNewFile.mMemPos != t0) {
                                    b2_10 = SLDIC_ERR_WRITE;
                                    return b2_10;
                                } else {
                                    cNewFile.mWriteSize = cNewFile.mWriteSize + t0;
                                    cNewFile.mMemPos = 0;
                                    v0_0 = (param >> 24) & 15u;
                                    v0_1 = (((param >> 24) & 15u) * 8u) - 8u;
                                    v0_2 = 0;
                                    i0_3 = 0;
                                    v0_8 = param & 0xFFFFFFu;
                                    v0_9 = (param >> 24) & 15u;
                                }
                            } else {
                                v0_0 = (param >> 24) & 15u;
                                v0_1 = (((param >> 24) & 15u) * 8u) - 8u;
                                v0_2 = cNewFile.mMemPos;
                                i0_3 = 0;
                                v0_8 = param & 0xFFFFFFu;
                                v0_9 = (param >> 24) & 15u;
                            }
                        } else {
                            v0_0 = (param >> 24) & 15u;
                            v0_1 = (((param >> 24) & 15u) * 8u) - 8u;
                            v0_2 = cNewFile.mMemPos;
                            i0_3 = 0;
                            v0_8 = param & 0xFFFFFFu;
                            v0_9 = (param >> 24) & 15u;
                        }
                    }
                }
            }
        }
    }
    u32 v1_2;
    for (;;) {
        cNewFile.mMemAdrs[v0_2 + i0_3] = static_cast<unsigned char>(v0_8 >> (v0_1 & 31u));
        v1_2 = cNewFile.mMemPos;
        if (v0_0 != (i0_3 + 1u)) {
            v0_1 += 0xFFFFFFF8u;
            v0_2 = v1_2;
            i0_3 += 1u;
        } else {
            break;
        }
    }
    cNewFile.mMemPos = v1_2 + v0_9;
    b2_10 = SLDIC_ERR_NONE;
    return b2_10;
}

__attribute__((weak)) bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opOpen(u8* path, MtFile::MODE mode) {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::cPDFile::opOpen")
    return {};
}

__attribute__((weak)) bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore(Patch_SlideDic::cPSlideDicDecode::cPDFile* file, u32 pos, u32 size) {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore")
    return {};
}

__attribute__((weak)) bool Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore4Bp(u32 num, u32 step, u32 times) {
    DDON_STUB("Patch_SlideDic::cPSlideDicDecode::cPDFile::opStore4Bp")
    return {};
}

