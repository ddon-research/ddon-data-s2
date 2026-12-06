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
    // Approximate from the ELF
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
        mScope[mScopePt - 1].count = static_cast<s16>(static_cast<unsigned short>(static_cast<unsigned long>(mScope[mScopePt - 1].count) + 1));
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (mScopePt == 0) {
        return;
    } else {
        if (mScope[mScopePt - 1].count != 0) {
            if (mScope[mScopePt - 1].chr == 0) {
                if ((mScopePt - 1) > 0) {
                    for (unsigned int v0_0 = mScopePt - 1;;) {
                        s32 t0 = mCachePt;
                        mCachePt = t0 + 1;
                        mCache[t0] = 9;
                        if ((v0_0 - 1u) != 0) {
                            v0_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                }
            }
            s32 t1 = mCachePt;
            mCachePt = t1 + 1;
            mCache[t1] = 60;
            s32 t2 = mCachePt;
            mCachePt = t2 + 1;
            mCache[t2] = 47;
            writeString(mScope[mScopePt - 1].name);
        } else {
            if (mScope[mScopePt - 1].open != 0) {
                mScope[mScopePt - 1].open = 0;
                s32 t3 = mCachePt;
                mCachePt = t3 + 1;
                mCache[t3] = 47;
            } else {
                mScopePt = mScopePt - 1;
                return;
            }
        }
    }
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
    mScopePt = mScopePt - 1;
}

void MtXmlWriter::flush() {
    mStream.flush();
}

__attribute__((weak)) void MtXmlWriter::writeProcessingInstruction(MT_CTSTR name, MT_CTSTR text) {
    // Approximate from the ELF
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

__attribute__((weak)) void MtXmlWriter::writeString(MT_CTSTR str) {
    DDON_STUB("MtXmlWriter::writeString")
    /* stub */
}

__attribute__((weak)) void MtXmlWriter::writeBack() {
    DDON_STUB("MtXmlWriter::writeBack")
    /* stub */
}

__attribute__((weak)) void MtXmlWriter::writeDirect(MT_CTSTR str) {
    DDON_STUB("MtXmlWriter::writeDirect")
    /* stub */
}

u32 MtXmlWriter::writeBytes(const void*, u32) {
    return 0;
}

