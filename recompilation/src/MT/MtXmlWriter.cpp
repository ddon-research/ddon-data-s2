// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtXmlWriter.h"
#include "MtCharSet.h"
#include "MtMemory.h"
#include "MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtXmlWriter::MtXmlWriter(MtStream& out, MtXmlWriter::ENCODE_TYPE encode) : mStream(out) {
    mScopePt = 0;
    mCachePt = 0;
    mEncode = encode;
}

MtXmlWriter::~MtXmlWriter() {
    writeBack();
}

void MtXmlWriter::writeStartDocument() {
    mScopePt = 0;
    mCachePt = 0;
    writeProcessingInstruction("xml", "version=\"1.0\" encoding=\"utf-8\"");
}

void MtXmlWriter::writeEndDocument() {
    writeBack();
    mScopePt = 0;
}

void MtXmlWriter::writeStartElement(MT_CTSTR name) {
    if (mScopePt != 0) {
        if (mScope[mScopePt - 1].open != 0) {
            mScope[mScopePt - 1].open = 0;
            s32 t0 = mCachePt;
            mCachePt = t0 + 1;
            mCache[t0] = 62;
            s32 t1 = mCachePt;
            mCachePt = t1 + 1;
            mCache[t1] = 13;
            s32 t2 = mCachePt;
            mCachePt = t2 + 1;
            mCache[t2] = 10;
            if (mCachePt > 3499) {
                writeBack();
            }
        }
        mScope[mScopePt - 1].count = static_cast<s16>(static_cast<unsigned short>(mScope[mScopePt - 1].count + 1));
        if (mScopePt > 0) {
            for (s32 v0_0 = mScopePt;;) {
                s32 t3 = mCachePt;
                mCachePt = t3 + 1;
                mCache[t3] = 9;
                if ((v0_0 - 1) != 0) {
                    v0_0 += -1;
                } else {
                    break;
                }
            }
        }
    }
    s32 t4 = mCachePt;
    mCachePt = t4 + 1;
    mCache[t4] = 60;
    writeString(name);
    mScope[mScopePt].name = name;
    s32 t5 = mScopePt;
    mScope[t5].open = 1;
    mScope[t5].chr = 0;
    mScope[t5].count = 0;
    mScopePt = t5 + 1;
}

void MtXmlWriter::writeAttribute(MT_CTSTR attr, MT_CTSTR value) {
    s32 t0 = mCachePt;
    mCachePt = t0 + 1;
    mCache[t0] = 32;
    writeString(attr);
    s32 t1 = mCachePt;
    mCachePt = t1 + 1;
    mCache[t1] = 61;
    s32 t2 = mCachePt;
    mCachePt = t2 + 1;
    mCache[t2] = 34;
    writeString(value);
    s32 t3 = mCachePt;
    mCachePt = t3 + 1;
    mCache[t3] = 34;
}

void MtXmlWriter::writeEndElement() {
    if (mScopePt == 0) {
        return;
    }
    if (mScope[mScopePt - 1].count != 0) {
        if (!mScope[mScopePt - 1].chr) {
            writeTab(mScopePt - 1);
        }
        writeBeginTag();
        writeSlash();
        writeString(mScope[mScopePt - 1].name);
        writeEndTag();
        writeNewLine();
    } else if (mScope[mScopePt - 1].open) {
        mScope[mScopePt - 1].open = 0;
        writeSlash();
        writeEndTag();
        writeNewLine();
    }
    mScopePt--;
}

void MtXmlWriter::flush() {
    mStream.flush();
}

void MtXmlWriter::writeProcessingInstruction(MT_CTSTR name, MT_CTSTR text) {
    s32 t0 = mCachePt;
    mCachePt = t0 + 1;
    mCache[t0] = 60;
    s32 t1 = mCachePt;
    mCachePt = t1 + 1;
    mCache[t1] = 63;
    writeString(name);
    s32 t2 = mCachePt;
    mCachePt = t2 + 1;
    mCache[t2] = 32;
    writeDirect(text);
    s32 t3 = mCachePt;
    mCachePt = t3 + 1;
    mCache[t3] = 63;
    s32 t4 = mCachePt;
    mCachePt = t4 + 1;
    mCache[t4] = 62;
    s32 t5 = mCachePt;
    mCachePt = t5 + 1;
    mCache[t5] = 13;
    s32 t6 = mCachePt;
    mCachePt = t6 + 1;
    mCache[t6] = 10;
    if (mCachePt > 3499) {
        writeBack();
    }
}

void MtXmlWriter::writeString(MT_CTSTR str) {
    const u8* src = reinterpret_cast<const u8*>(str);
    u32 len = strlen(str);
    MtCharset::cMultiByteSolver solver;
    if (mEncode != ENCODE_UNKNOWN) {
        solver.init(str);
    }
    for (u32 i = 0; i < len; i++) {
        if (mEncode != ENCODE_UNKNOWN) {
            solver.solve(str, i, len);
            if (!solver.isDividable() && (mCachePt >= 0xdac || solver.getRemainBytes() >= static_cast<u32>(0xdac - mCachePt)) && solver.isLeadByte()) {
                writeBack();
            }
            if (!solver.isDividable()) {
                mCache[mCachePt++] = src[i];
                if (mCachePt >= 0xdac) {
                    writeBack();
                }
                continue;
            }
        }
        if (src[i] < 0x20) {
            mCache[mCachePt++] = '&';
            mCache[mCachePt++] = '#';
            mCache[mCachePt++] = 'x';
            if (src[i] >= 0x10) {
                mCache[mCachePt++] = '1';
                mCache[mCachePt++] = (src[i] < 10 ? '0' : 'a' - 10) + src[i];
            } else {
                mCache[mCachePt++] = (src[i] < 10 ? '0' : 'a' - 10) + src[i];
            }
            mCache[mCachePt++] = ';';
        } else {
            switch (src[i]) {
            default:
                mCache[mCachePt++] = src[i];
                break;
            case '<':
                mCache[mCachePt++] = '&';
                mCache[mCachePt++] = 'l';
                mCache[mCachePt++] = 't';
                mCache[mCachePt++] = ';';
                break;
            case '>':
                mCache[mCachePt++] = '&';
                mCache[mCachePt++] = 'g';
                mCache[mCachePt++] = 't';
                mCache[mCachePt++] = ';';
                break;
            case '&':
                mCache[mCachePt++] = '&';
                mCache[mCachePt++] = 'a';
                mCache[mCachePt++] = 'm';
                mCache[mCachePt++] = 'p';
                mCache[mCachePt++] = ';';
                break;
            case '"':
                mCache[mCachePt++] = '&';
                mCache[mCachePt++] = 'q';
                mCache[mCachePt++] = 'u';
                mCache[mCachePt++] = 'o';
                mCache[mCachePt++] = 't';
                mCache[mCachePt++] = ';';
                break;
            case '\'':
                mCache[mCachePt++] = '&';
                mCache[mCachePt++] = 'a';
                mCache[mCachePt++] = 'p';
                mCache[mCachePt++] = 'o';
                mCache[mCachePt++] = 's';
                mCache[mCachePt++] = ';';
                break;
            }
        }
        if (mCachePt >= 0xdac) {
            writeBack();
        }
    }
}

void MtXmlWriter::writeBack() {
    if (mCachePt != 0) {
        if (mEncode == ENCODE_UNKNOWN) {
            mStream.write(mCache, mCachePt);
            mCachePt = 0;
            return;
        }
        MT_CTSTR cacheString = mCache;
        const s32 cacheLength = mCachePt;
        const MtCharset::eEncodingType encoding = MtCharset::estimateCharEncoding(cacheString, cacheLength);
        const ENCODE_TYPE dst_encoding = mEncode;
        switch (encoding) {
        case MtCharset::ET_SJIS:
            if (dst_encoding == ENCODE_UTF8) {
                const s32 sizeCount = 24577;
                const s32 sizeAlloc = sizeCount;
                MT_STR pOutBuffer = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(sizeAlloc, 16u));
                if (pOutBuffer != nullptr && MtCharset::convertSJIStoUTF8(cacheString, cacheLength, pOutBuffer, sizeCount) != 0) {
                    mStream.write(pOutBuffer, strlen(pOutBuffer));
                } else {
                    mStream.write(cacheString, mCachePt);
                }
                MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pOutBuffer);
                mCachePt = 0;
                return;
            }
            break;
        case MtCharset::ET_UTF8:
        case MtCharset::ET_UTF8N:
            if (dst_encoding == ENCODE_SHIFT_JIS) {
                const s32 sizeCount = 4097;
                const s32 sizeAlloc = sizeCount;
                MT_STR pOutBuffer = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(sizeAlloc, 16u));
                if (pOutBuffer != nullptr && MtCharset::convertUTF8toSJIS(cacheString, cacheLength, pOutBuffer, sizeCount) != 0) {
                    mStream.write(pOutBuffer, strlen(pOutBuffer));
                } else {
                    mStream.write(cacheString, mCachePt);
                }
                MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pOutBuffer);
                mCachePt = 0;
                return;
            }
            break;
        default:
            break;
        }
        mStream.write(cacheString, mCachePt);
        mCachePt = 0;
    }
}

void MtXmlWriter::writeDirect(MT_CTSTR str) {
    u32 len = strlen(str);
    MtCharset::cMultiByteSolver solver;
    if (mEncode != ENCODE_UNKNOWN) {
        solver.init(str);
    }
    for (u32 i = 0; i < len; i++) {
        if (mEncode != ENCODE_UNKNOWN) {
            solver.solve(str, i, len);
            if (!solver.isDividable()) {
                if (mCachePt >= mCacheMax || solver.getRemainBytes() >= static_cast<u32>(mCacheMax - mCachePt)) {
                    if (solver.isLeadByte()) {
                        writeBack();
                    }
                }
            }
            solver.isDividable();
        }
        mCache[mCachePt++] = str[i];
        if (mCachePt >= mCacheMax) {
            writeBack();
        }
    }
}

u32 MtXmlWriter::writeBytes(const void*, u32) {
    return 0;
}

inline void MtXmlWriter::writeNewLine() {
    writeCode('\r');
    writeCode('\n');
    if (mCachePt >= mCacheMax) {
        writeBack();
    }
}

