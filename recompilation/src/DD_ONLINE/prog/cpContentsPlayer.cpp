// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpContentsPlayer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sQuestManagerExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpContentsPlayer::getDTI() const {
    return cpContentsPlayer::DTI;
}

void* cpContentsPlayer::operator new(size_t sz, u32 align) {
    return cpContentsPlayer::getAllocator()->memAlloc(sz, align, cpContentsPlayer::DTI.getID());
}

__attribute__((weak)) void cpContentsPlayer::move() {
    DDON_STUB("cpContentsPlayer::move")
    /* stub */
}

cpContentsPlayer::cpContentsPlayer() {
}

cpContentsPlayer::~cpContentsPlayer() {
}

inline cpContentsPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpContentsPlayer::MyDTI cpContentsPlayer::DTI("cpContentsPlayer", &::cpComponent::DTI, 80ul, 0u, 0u);

MtObject* cpContentsPlayer::MyDTI::newInstance() const {
    return new (16u) cpContentsPlayer;
}

