#include "engine.h"

// `sArchiveManager::mpInstance`: the archive manager, an engine singleton the
// game builds at start-up. rCameraParamList's load
// names its curves through `createRes(const MtDTI&, path, mode, warningOff)`
// (0x720d20), which the reconstruction proves: `sResource::makeID` and
// `sResource::create(u64)`, the only member it touches `mLastError`. The
// host's instance is a zeroed block of `sizeof(sArchiveManager)` bytes, an
// empty list of archives, whose vptr is a table of traps: the host answers no
// virtual of the manager.
#if __has_include("sArchiveManager.h")
#include "sArchiveManager.h"

namespace {

[[noreturn]] void host_archive_manager_other(sArchiveManager*) {
    ddon_trap(
        "sArchiveManager (host): a virtual of the archive manager, which the host does not answer");
}

// More slots than `sArchiveManager`'s vtable has (its own and `cSystem`'s).
constexpr unsigned long kArchiveManagerSlots = 64;
// Offset to top and the type information, then the slots.
void* host_archive_manager_vtable[2 + kArchiveManagerSlots];
alignas(16) unsigned char host_archive_manager[sizeof(sArchiveManager)];

}  // namespace

extern sArchiveManager* ddon_archive_manager_instance __asm__("_ZN15sArchiveManager10mpInstanceE");

namespace {

void host_archive_manager_init() {
    for (unsigned long i = 0; i < kArchiveManagerSlots; ++i) {
        host_archive_manager_vtable[2 + i] = reinterpret_cast<void*>(&host_archive_manager_other);
    }
    void* vptr = static_cast<void*>(&host_archive_manager_vtable[2]);
    __builtin_memcpy(host_archive_manager, static_cast<const void*>(&vptr), sizeof vptr);
    ddon_archive_manager_instance = reinterpret_cast<sArchiveManager*>(host_archive_manager);
}

}  // namespace
#endif

// `sAI::mpInstance`: the AI manager, an engine singleton the game builds at
// start-up. rAIFSM's load asks it for the user process service
// (`getService(cAISvUserProcess::DTI, nullptr)`, called at 0x1060824 and
// 0x1060861 in `cAIUserProcessReference::getProcessContainer`) and searches that
// service's containers by name, with no null test of the service. The host's
// manager is a zeroed block of `sizeof(sAI)` bytes whose one service is a zeroed
// `cAISvUserProcess`: `getDTI` is the reconstruction's own body and every other virtual
// of both traps. No container is registered, so every search answers null; the
// game's own start-up registers them, and the six processes a node finds there
// are no property of it.
//
// The service's header sits in rAIFSM/ while that root alone uses it and in
// shared/ once another root does, so both spellings are tried.
#if __has_include("cAISvUserProcess.h")
#define DDON_AI_USER_PROCESS_H "cAISvUserProcess.h"
#elif __has_include("../rAIFSM/cAISvUserProcess.h")
#define DDON_AI_USER_PROCESS_H "../rAIFSM/cAISvUserProcess.h"
#endif
#if __has_include("sAI.h") && defined(DDON_AI_USER_PROCESS_H)
#define DDON_HOST_AI 1
#include "sAI.h"
#include DDON_AI_USER_PROCESS_H

namespace {

DDON_GRANT(AiServiceTopOf, &sAI::mpServiceTop);
DDON_GRANT(AiServiceBottomOf, &sAI::mpServiceBottom);

[[noreturn]] void host_ai_other(sAI*) {
    ddon_trap("sAI (host): a virtual of the AI manager, which the host does not answer");
}

[[noreturn]] void host_user_process_other(cAISvUserProcess*) {
    ddon_trap("cAISvUserProcess (host): a virtual of the service, which the host does not answer");
}

const MtDTI& host_user_process_dti(const cAISvUserProcess* service) {
    return service->cAISvUserProcess::getDTI();
}

void* host_ai_vtable[2 + kHostSlots];
void* host_user_process_vtable[2 + kHostSlots];
alignas(16) unsigned char host_ai[sizeof(sAI)];
alignas(16) unsigned char host_user_process[sizeof(cAISvUserProcess)];

}  // namespace

extern sAI* ddon_ai_instance __asm__("_ZN3sAI10mpInstanceE");

namespace {

void host_ai_init() {
    using Dti = const MtDTI& (cAISvUserProcess::*)() const;
    unsigned long dti = slot_of(Dti{&cAISvUserProcess::getDTI},
                                "cAISvUserProcess (host): getDTI is no virtual of it");
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_ai_vtable[2 + i] = reinterpret_cast<void*>(&host_ai_other);
        host_user_process_vtable[2 + i] = reinterpret_cast<void*>(&host_user_process_other);
    }
    host_user_process_vtable[2 + dti] = reinterpret_cast<void*>(&host_user_process_dti);
    void* vptr = static_cast<void*>(&host_ai_vtable[2]);
    __builtin_memcpy(host_ai, static_cast<const void*>(&vptr), sizeof vptr);
    vptr = static_cast<void*>(&host_user_process_vtable[2]);
    __builtin_memcpy(host_user_process, static_cast<const void*>(&vptr), sizeof vptr);
    sAI* ai = reinterpret_cast<sAI*>(host_ai);
    cAISvUserProcess* service = reinterpret_cast<cAISvUserProcess*>(host_user_process);
    ai->*member(AiServiceTopOf{}) = service;
    ai->*member(AiServiceBottomOf{}) = service;
    ddon_ai_instance = ai;
}

}  // namespace
#endif

// `sScenario::mpInstance`: the scenario, an engine singleton the game builds at
// start-up. `cScenarioArg_AreaJump`'s destructor asks it to delete its system
// message (`deleteSystemMsg`, 0x838540, proven: it returns where
// `mpGUISystemMsg` is null). The host's instance is a zeroed block of
// `sizeof(sScenario)` bytes, no message shown, whose vptr is a table of traps.
#if __has_include("sScenario.h")
#include "sScenario.h"

namespace {

[[noreturn]] void host_scenario_other(sScenario*) {
    ddon_trap("sScenario (host): a virtual of the scenario, which the host does not answer");
}

void* host_scenario_vtable[2 + kHostSlots];
alignas(16) unsigned char host_scenario[sizeof(sScenario)];

}  // namespace

extern sScenario* ddon_scenario_instance __asm__("_ZN9sScenario10mpInstanceE");

namespace {

void host_scenario_init() {
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_scenario_vtable[2 + i] = reinterpret_cast<void*>(&host_scenario_other);
    }
    void* vptr = static_cast<void*>(&host_scenario_vtable[2]);
    __builtin_memcpy(host_scenario, static_cast<const void*>(&vptr), sizeof vptr);
    ddon_scenario_instance = reinterpret_cast<sScenario*>(host_scenario);
}

}  // namespace
#endif

// `sSound::mpInstance`: the sound system, an engine singleton the game builds
// as an `sSoundExt` (`sSoundExt::sSoundExt` 0x84af90, called at 0x85e960),
// whose base constructor sets the pointer. The host's instance is a zeroed
// block of `sizeof(sSoundExt)` bytes whose vptr is a table of traps, as the
// renderer's. One member holds a value, the one rSoundStreamRequest::load
// reads (`getIsStreamSourcePackage` 0x129e0f0, called at 0x12039ac):
// `mIsStreamSourcePackage` (+0x476b0), true, the byte `sSound::sSound` stores
// (0x129173d, sSound.cpp:4167). `setIsStreamSourcePackage` (0x129e100), the
// only other store at that offset, has no direct call in the ELF. The voices
// and the driver stay zero: no load reads them.
#if __has_include("sSoundExt.h")
#include "sSoundExt.h"

namespace {

DDON_GRANT(StreamSourcePackageOf, &sSound::mIsStreamSourcePackage);

// The immediate of `movb $0x1, 0x476b0(%r15)` at 0x129173d.
constexpr bool kStreamSourcePackage = true;

[[noreturn]] void host_sound_other(sSoundExt*) {
    ddon_trap("sSound (host): a virtual of the sound system, which the host does not answer");
}

void* host_sound_vtable[2 + kHostSlots];
alignas(16) unsigned char host_sound[sizeof(sSoundExt)];

}  // namespace

extern sSound* ddon_sound_instance __asm__("_ZN6sSound10mpInstanceE");

namespace {

void host_sound_init() {
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_sound_vtable[2 + i] = reinterpret_cast<void*>(&host_sound_other);
    }
    void* vptr = static_cast<void*>(&host_sound_vtable[2]);
    __builtin_memcpy(host_sound, static_cast<const void*>(&vptr), sizeof vptr);
    sSoundExt* sound = reinterpret_cast<sSoundExt*>(host_sound);
    sound->*member(StreamSourcePackageOf{}) = kStreamSourcePackage;
    ddon_sound_instance = sound;
}

}  // namespace
#endif

void ddon_engine::start_managers() {
#if __has_include("sArchiveManager.h")
    host_archive_manager_init();
#endif
#ifdef DDON_HOST_AI
    host_ai_init();
#endif
#if __has_include("sScenario.h")
    host_scenario_init();
#endif
#if __has_include("sSoundExt.h")
    host_sound_init();
#endif
}
