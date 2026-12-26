// The host extensions: classes a PC file names by its DTI ID that the PS4
// build lacks (no name of its ELF hashes to the ID), so `MtDTI::from` finds
// none and the PS4 load cannot go on. The host supplies each one, never the
// PS4 reconstruction: a class of its own over the reconstruction's parent, registered under
// the file's ID once every static initializer ran (`ddon_engine_init`).
// What it reads is the reconstruction's code: an extension adds the class and its own
// members only, from the PC client's season-3 database (`PC_DDON_03040008`,
// read-only; the addresses below are that executable's), so what its load
// takes is no PS4 fact. Each file whose run builds one records it
// (`host_extensions`), and the report counts its `ok` files apart by class
// (`ok_with_host_extension`).
//
// A row registers only when its ID is its name's MtDTI ID (the CRC-32 of the
// name with all bits set, the high bit masked: `MtDTI::MtDTI` 0xd61660), its
// size is the host class's, and the registry has no class of that ID: a row
// that fails any of them registers nothing, and the file meets the wall it
// meets without the class.
//
// The catalogue, each with its source and its exit:
// - cPrioThkCmdIsPhotoAct (0x6901500b): rPriorityThink's command. PC: DTI
//   static constructor 0x1a66f70 (DTI 0x21ad5a4), parent cPrioThkCmdIsBase,
//   8 bytes on the PC, none of its own; newInstance 0xae9360 sets `mIs = 1`
//   (as the PS4 base's constructor does); load is the base's (vtable slot 6,
//   0xae7780). Exit: PS4 data that has the class, or a PS4 build that does.
// - cShlParamGravity (0x604354b7): rShlParamList's parameter. PC: 0x1aa3b30
//   (DTI 0x21cdc3c), parent cShlParamBase, 0x180 bytes; constructor 0x1084c30;
//   createProperty 0x1085090 is the base's, then its 7 in the file's order.
//   Exit: as above.
// - cShlParamSpread (0x7d98c5aa): rShlParamList's parameter. PC: 0x1aa7390
//   (DTI 0x21ceab4), parent cShlParamDamageSyncCtrl, 0x1b0 bytes;
//   createProperty 0x10b0620 is the parent's (0x106f150, whose last two,
//   mExtendTimerSlave and mHpAdjWithPawn, the PS4 parent lacks), then its 6.
//   The host's appends the two, then its 6: the PC order, so the game's save
//   writes the file's definition back. Exit: as above.
#pragma once

#include "host.h"

#if __has_include("rPriorityThink.h")
#include "rPriorityThink.h"
#define DDON_HOST_PRIORITY_THINK 1
#endif
// The parameters' header sits in rShlParamList/ while that root alone uses it
// and in shared/ once another root does, so both spellings are tried; their
// `createProperty` writes through MtPropertyList, included for itself.
#if __has_include("uShlDamageSync.h")
#define DDON_SHL_DAMAGE_SYNC_H "uShlDamageSync.h"
#elif __has_include("../rShlParamList/uShlDamageSync.h")
#define DDON_SHL_DAMAGE_SYNC_H "../rShlParamList/uShlDamageSync.h"
#endif
#ifdef DDON_SHL_DAMAGE_SYNC_H
#include DDON_SHL_DAMAGE_SYNC_H
#include "MtPropertyList.h"
#define DDON_HOST_SHL_PARAM 1
#endif
#if defined(DDON_HOST_PRIORITY_THINK) || defined(DDON_HOST_SHL_PARAM)
#define DDON_HOST_EXTENSIONS 1
#endif

#ifdef DDON_HOST_EXTENSIONS
namespace ddon_host_extension {

// The registry's ID of `name`, as `MtDTI::MtDTI` gives it.
inline u32 id_of(MT_CTSTR name) { return MtCRC::getCRC(name, 0xFFFFFFFFu) & 0x7FFFFFFFu; }

// One extension's descriptor: built only by `registered`, never destroyed.
template <class T>
class Dti final : public MtDTI {
public:
    Dti(MT_CTSTR name, MtDTI* parent, u32 id) : MtDTI(name, parent, sizeof(T), id, 0u, 0u) {}
    MtObject* newInstance() const override {
        ddon_host_extension_built(getName());
        return new (16u) T;
    }
};

// The catalogue's facts of one class: the file's ID, its name, the host
// class's size, and its parent in the reconstruction.
struct Row {
    u32 id;
    MT_CTSTR name;
    unsigned long size;
    MtDTI* parent;
};

// `T`'s descriptor, once `registered` built it.
template <class T>
const MtDTI& dti() {
    return *reinterpret_cast<const MtDTI*>(T::storage);
}

// Builds `T`'s descriptor when `row` holds: its ID the name's, its size
// `T`'s, and no class of the ID yet. Whether it did.
template <class T>
bool registered(const Row& row) {
    if (row.id != id_of(row.name) || row.size != sizeof(T) || MtDTI::from(row.id) != nullptr) {
        return false;
    }
    ::new (static_cast<void*>(T::storage)) Dti<T>(row.name, row.parent, row.id);
    return true;
}

}  // namespace ddon_host_extension

// The members every extension class has: its descriptor and the MT
// allocator's operators through it, as the engine's classes have theirs.
#define DDON_HOST_EXTENSION(Class)                                                           \
public:                                                                                      \
    alignas(ddon_host_extension::Dti<Class>) static unsigned char                            \
        storage[sizeof(ddon_host_extension::Dti<Class>)];                                    \
    const MtDTI& getDTI() const override { return ddon_host_extension::dti<Class>(); }       \
    static void* operator new(size_t size, u32 align) {                                      \
        const MtDTI& dti = ddon_host_extension::dti<Class>();                                \
        return MtMemoryAllocator::getAllocator(dti)->memAlloc(size, align, dti.getID());     \
    }                                                                                        \
    static void operator delete(void* memory) {                                              \
        MtMemoryAllocator::getAllocator(ddon_host_extension::dti<Class>())->memFree(memory); \
    }
#endif

namespace {

#ifdef DDON_HOST_PRIORITY_THINK
// No member of its own; the base's constructor sets `mIs` true, as the PC's
// newInstance does, and its load reads it.
class cPrioThkCmdIsPhotoAct : public cPrioThkCmdIsBase {
    DDON_HOST_EXTENSION(cPrioThkCmdIsPhotoAct)
    // PC 0xadfa50 reads its owner's flag (+0x108 & 0x40); no load calls it.
    u32 check(cPrioThkIO&, uDDOModel&, cPrioThkCode&) override {
        ddon_trap("cPrioThkCmdIsPhotoAct::check (host extension)");
    }
};
alignas(ddon_host_extension::Dti<cPrioThkCmdIsPhotoAct>) unsigned char cPrioThkCmdIsPhotoAct::
    storage[sizeof(ddon_host_extension::Dti<cPrioThkCmdIsPhotoAct>)];
#endif

#ifdef DDON_HOST_SHL_PARAM
class cShlParamGravity : public cShlParamBase {
    DDON_HOST_EXTENSION(cShlParamGravity)
    // inferred: PC 0x1084c30's values; the file's load sets every one.
    cShlParamGravity() = default;
    void createProperty(MtPropertyList& s) override {
        cShlParamBase::createProperty(s);
        MtObject* self = static_cast<MtObject*>(this);
        s << MtProperty(self, "dieSetShell", &dieSetShell, 0u, 0u);
        s << MtProperty(self, "timerSetShell", &timerSetShell, 0u, 0u);
        s << MtProperty(self, "timerSetTime", &timerSetTime, 0u, 0u);
        s << MtProperty(self, "timerSetDead", &timerSetDead, 0u, 0u);
        s << MtProperty(self, "distSetShell", &distSetShell, 0u, 0u);
        s << MtProperty(self, "distSetDist", &distSetDist, 0u, 0u);
        s << MtProperty(self, "distSetDead", &distSetDead, 0u, 0u);
    }
    // Its shell's class, which the PS4 build lacks too; no load calls it.
    MtDTI& getShlDTI() const override { ddon_trap("cShlParamGravity::getShlDTI (host extension)"); }

    s32 dieSetShell = -1;
    s32 timerSetShell = -1;
    f32 timerSetTime = 0.0f;
    bool timerSetDead = false;
    s32 distSetShell = -1;
    f32 distSetDist = 0.0f;
    bool distSetDead = false;
};
alignas(ddon_host_extension::Dti<cShlParamGravity>) unsigned char cShlParamGravity::storage[sizeof(
    ddon_host_extension::Dti<cShlParamGravity>)];

// The PC name of its last property, "各種フラグ" ("various flags") in Shift-JIS,
// byte for byte as the files spell it.
constexpr char kSpreadFlags[] =
    "\x8a"
    "e"
    "\x8e\xed\x83"
    "t"
    "\x83\x89\x83"
    "O";

class cShlParamSpread : public cShlParamDamageSyncCtrl {
    DDON_HOST_EXTENSION(cShlParamSpread)
    void createProperty(MtPropertyList& s) override {
        cShlParamDamageSyncCtrl::createProperty(s);
        MtObject* self = static_cast<MtObject*>(this);
        s << MtProperty(self, "mExtendTimerSlave", &mExtendTimerSlave, 0u, 0u);
        s << MtProperty(self, "mHpAdjWithPawn", &mHpAdjWithPawn, 0u, 0u);
        s << MtProperty(self, "radius", &radius, 0u, 0u);
        s << MtProperty(self, "startWait", &startWait, 0u, 0u);
        s << MtProperty(self, "rate", &rate, 0u, 0u);
        s << MtProperty(self, "rateMax", &rateMax, 0u, 0u);
        s << MtProperty(self, "rateAdd", &rateAdd, 0u, 0u);
        s << MtProperty(self, kSpreadFlags, &flags, 0u, 0u);
    }
    MtDTI& getShlDTI() const override { ddon_trap("cShlParamSpread::getShlDTI (host extension)"); }

    // inferred: zero, the PC constructor not read; the file's load sets every one.
    f32 mExtendTimerSlave = 0.0f;
    s32 mHpAdjWithPawn = 0;
    f32 radius = 0.0f;
    f32 startWait = 0.0f;
    f32 rate = 0.0f;
    f32 rateMax = 0.0f;
    f32 rateAdd = 0.0f;
    u32 flags = 0;
};
alignas(ddon_host_extension::Dti<cShlParamSpread>) unsigned char cShlParamSpread::storage[sizeof(
    ddon_host_extension::Dti<cShlParamSpread>)];
#endif

// Registers every extension whose parent the reconstruction has.
void host_extensions_register() {
#ifdef DDON_HOST_PRIORITY_THINK
    ddon_host_extension::registered<cPrioThkCmdIsPhotoAct>(
        {0x6901500bu, "cPrioThkCmdIsPhotoAct", 16ul, &cPrioThkCmdIsBase::DTI});
#endif
#ifdef DDON_HOST_SHL_PARAM
    ddon_host_extension::registered<cShlParamGravity>(
        {0x604354b7u, "cShlParamGravity", 0x180ul, &cShlParamBase::DTI});
    ddon_host_extension::registered<cShlParamSpread>(
        {0x7d98c5aau, "cShlParamSpread", 0x1a0ul, &cShlParamDamageSyncCtrl::DTI});
#endif
}

}  // namespace
