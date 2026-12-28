// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "MtXmlReader.h"
#include "MtCharSet.h"
#include "MtMemory.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtXmlReader::Handler::Handler() {
    mError = false;
}

MtXmlReader::Handler::~Handler() {
}

void MtXmlReader::Handler::startDocument() {
}

void MtXmlReader::Handler::endDocument() {
}

void MtXmlReader::Handler::error(MT_CTSTR error) {
    mError = true;
}

void MtXmlReader::Handler::characters(MT_CTSTR chars, const u32) {
}

void MtXmlReader::Handler::ignorableWhitespace(MT_CTSTR, u32) {
}

void MtXmlReader::Handler::startElement(MT_CTSTR localname, MtXmlReader::ATTRIBUTE* attr, u32 attr_num) {
}

void MtXmlReader::Handler::endElement(MT_CTSTR localname) {
}

MT_CTSTR MtXmlReader::Handler::getAttrValue(MT_CTSTR attrName, MtXmlReader::ATTRIBUTE* attr, u32 attr_num) {
    for (u32 i = 0; i < attr_num; i++) {
        if (strcmp(attr[i].name, attrName) == 0) {
            return attr[i].value;
        }
    }
    return "";
}

bool MtXmlReader::Handler::hasAttribute(MT_CTSTR attrName, MtXmlReader::ATTRIBUTE* attr, u32 attr_num) {
    u32 i = 0;
    ATTRIBUTE* p8 = attr;
    if (attr_num != 0) {
        do {
            if (strcmp(p8->name, attrName) == 0) {
                return true;
            }
            i += 1u;
            p8 += static_cast<int>(1);
        } while (i < attr_num);
    }
    return false;
}

void MtXmlReader::Handler::processingInstruction(MT_CTSTR target, MT_CTSTR data) {
}

MtXmlReader::MtXmlReader(MtStream& in, MtXmlReader::ENCODE_TYPE encode) : mStream(in) {
    mEncode = encode;
}

MtXmlReader::~MtXmlReader() {
}

__attribute__((weak)) bool MtXmlReader::parse(MtXmlReader::Handler& handler) {
    DDON_STUB("MtXmlReader::parse")
    return {};
}

__attribute__((weak)) void MtXmlReader::decodeAttributes(MtXmlReader::WORK* pWork, u8* pbase) {
    DDON_STUB("MtXmlReader::decodeAttributes")
    /* stub */
}

