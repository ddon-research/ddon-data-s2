// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "MtJsonReader.h"
#include "MtMemory.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtJsonReader::MtJsonReader(MtStream& in) : mStream(in) {
}

MtJsonReader::~MtJsonReader() {
}

__attribute__((weak)) bool MtJsonReader::parse(MtJsonReader::Handler& handler) {
    DDON_STUB("MtJsonReader::parse")
    return {};
}

MtJsonReader::Handler::Handler() {
    mError = false;
}

MtJsonReader::Handler::~Handler() {
}

void MtJsonReader::Handler::beginArray() {
}

void MtJsonReader::Handler::endArray() {
}

void MtJsonReader::Handler::beginObject() {
}

void MtJsonReader::Handler::endObject() {
}

void MtJsonReader::Handler::fieldName(MT_CTSTR chars, const u32) {
}

void MtJsonReader::Handler::string(MT_CTSTR chars, const u32) {
}

void MtJsonReader::Handler::number(u64 num) {
}

void MtJsonReader::Handler::number(s64 num) {
}

void MtJsonReader::Handler::number(f64 num) {
}

void MtJsonReader::Handler::booleanTrue() {
}

void MtJsonReader::Handler::booleanFalse() {
}

void MtJsonReader::Handler::nullValue() {
}

void MtJsonReader::Handler::error(MT_CTSTR error) {
    mError = true;
}

