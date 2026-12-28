// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "nPhysicsSystem.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "nPhysicsBarrier.h"
#include "nPhysicsCallback.h"
#include "nPhysicsCommand.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsIDArray.h"
#include "nPhysicsIsland.h"
#include "nPhysicsList.h"
#include "nPhysicsLockFreePipe.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsPhantom.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSPU.h"
#include "nPhysicsStackMemory.h"
#include "nPhysicsStruct.h"
#include "sCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::System::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    nPhysics::Command::APPLY_WORLD_OFFSET command;
    command.Offset = offset;
    command.AbsoluteOffset = absolute_offset;
    send_command(&command, sizeof(command));
}

void nPhysics::System::send_command(const void* command, const u32 size) {
    const u32 thread_id = sMain::getInstance()->getJobThreadIndex();
    if (thread_id == 0xFFFFFFFF) {
        return;
    }
    if (!mCommand[thread_id].write(command, size)) {
        lock();
        receive_command(thread_id);
        mCommand[thread_id].write(command, size);
        unlock();
    }
}

__attribute__((weak)) void nPhysics::System::receive_command(const u32 thread_id) {
    DDON_STUB("nPhysics::System::receive_command")
    /* stub */
}

