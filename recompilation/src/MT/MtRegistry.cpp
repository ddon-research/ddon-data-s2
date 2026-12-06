// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtRegistry.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void MtRegistry::usage() {
}

const MtDTI& MtRegistry::getDTI() const {
    return MtRegistry::DTI;
}

void* MtRegistry::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memAlloc(sz, align, MtRegistry::DTI.mID);
}

void* MtRegistry::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memAlloc(sz, align, MtRegistry::DTI.mID);
}

void* MtRegistry::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

void* MtRegistry::operator new[](size_t sz, void* p_addr) {
    return p_addr;
}

__attribute__((weak)) void MtRegistry::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memFree(p_addr);
}

void MtRegistry::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memFree(p_addr);
}

__attribute__((weak)) void MtRegistry::operator delete(void* p_addr, u32 align) {
    MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memFree(p_addr);
}

void MtRegistry::operator delete[](void* p_addr, u32 align) {
    MtMemoryAllocator::getAllocator(MtRegistry::DTI)->memFree(p_addr);
}

MtRegistry::~MtRegistry() {
}

void MtRegistry::setStorage(MtRegistry::STORAGE_TYPE type, MT_CTSTR path, MtRegistry::ROOT_DIR root_dir) {
    // Approximate from the ELF
    mStorageType = STORAGE_XMLFILE;
    mStoragePath[0] = 92;
    mStoragePath[1] = 99;
    mStoragePath[2] = 111;
    mStoragePath[3] = 110;
    mStoragePath[4] = 102;
    mStoragePath[5] = 105;
    mStoragePath[6] = 103;
    mStoragePath[7] = 46;
    mStoragePath[8] = 120;
    mStoragePath[9] = 109;
    mStoragePath[10] = 108;
    mStoragePath[11] = 0;
}

__attribute__((weak)) MtString MtRegistry::getString(MT_CTSTR group_name, MT_CTSTR name, MT_CTSTR default_value) {
    DDON_STUB("MtRegistry::getString")
    __builtin_unreachable();
}

s32 MtRegistry::getInt(MT_CTSTR group_name, MT_CTSTR name, s32 default_value) {
    return default_value;
}

bool MtRegistry::getBool(MT_CTSTR group_name, MT_CTSTR name, bool default_value) {
    return default_value;
}

__attribute__((weak)) f32 MtRegistry::getFloat(MT_CTSTR group_name, MT_CTSTR name, f32 default_value) {
    DDON_STUB("MtRegistry::getFloat")
    return {};
}

__attribute__((weak)) void MtRegistry::writeString(MT_CTSTR group_name, MT_CTSTR name, MT_CTSTR value) {
}

__attribute__((weak)) void MtRegistry::writeInt(MT_CTSTR group_name, MT_CTSTR name, s32 value) {
}

__attribute__((weak)) void MtRegistry::writeBool(MT_CTSTR group_name, MT_CTSTR name, bool value) {
}

__attribute__((weak)) void MtRegistry::writeFloat(MT_CTSTR group_name, MT_CTSTR name, f32 value) {
}

__attribute__((weak)) void MtRegistry::deleteGroup(MT_CTSTR group_name) {
}

__attribute__((weak)) void MtRegistry::deleteProfile(MT_CTSTR group_name, MT_CTSTR name) {
}

__attribute__((weak)) void MtRegistry::deleteReadonlyProfileAll() {
}

MtRegistry::MtRegistry() {
    // Approximate from the ELF
    mStorageType = STORAGE_XMLFILE;
    mStoragePath[0] = 92;
    mStoragePath[1] = 99;
    mStoragePath[2] = 111;
    mStoragePath[3] = 110;
    mStoragePath[4] = 102;
    mStoragePath[5] = 105;
    mStoragePath[6] = 103;
    mStoragePath[7] = 46;
    mStoragePath[8] = 120;
    mStoragePath[9] = 109;
    mStoragePath[10] = 108;
    mStoragePath[11] = 0;
}

inline MtRegistry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtRegistry::MyDTI MtRegistry::DTI("MtRegistry", &::MtObject::DTI, 1040ul, 0u, 0u);

__attribute__((weak)) MtObject* MtRegistry::MyDTI::newInstance() const {
    DDON_STUB("MtRegistry::MyDTI::newInstance")
    return nullptr;
}

