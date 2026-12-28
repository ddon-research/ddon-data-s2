// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkState.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkState::MyDTI cTalkState::DTI("cTalkState", &::MtObject::DTI, 16ul, 0u, 1u);

MtObject* cTalkState::MyDTI::newInstance() const {
    return nullptr;
}

u8 cTalkState::getRno0() const {
    return mRno0;
}

u8 cTalkState::getRno1() const {
    return mRno1;
}

u8 cTalkState::getNextRno0() const {
    return mNextRno0;
}

nTalk::TALK_STATE cTalkState::getNextState() const {
    return mNextState;
}

nTalk::TALK_STATE cTalkState::getState() const {
    return nTalk::TALK_STATE_NONE;
}

bool cTalkState::shouldTransition() const {
    nTalk::TALK_STATE t0 = getState();
    return mNextState != t0;
}

void cTalkState::setRno0(u8 r0, u8 r1) {
    mRno0 = r0;
    mRno1 = r1;
}

void cTalkState::setRno1(u8 r1) {
    mRno1 = r1;
}

void cTalkState::setNextRno0(u8 r0) {
    mNextRno0 = r0;
}

void cTalkState::setNextState(nTalk::TALK_STATE talkState) {
    mNextState = talkState;
}

void cTalkState::initialize() {
    mNextState = getState();
}

void cTalkState::finalize() {
}

void cTalkState::update() {
}

void cTalkState::updateUnitPtr() {
}

void cTalkState::talkEnd() {
    mNextState = nTalk::TALK_STATE_NONE;
}

cTalkState::cTalkState() {
    mNextRno0 = 0;
    mRno0 = 0;
    mRno1 = 0;
    mNextState = nTalk::TALK_STATE_NONE;
}

cTalkState::cTalkState(u8 r0) {
    mNextState = nTalk::TALK_STATE_NONE;
    mRno0 = r0;
    mRno1 = 0;
    mNextRno0 = 0;
}

cTalkState::~cTalkState() {
}

void cTalkState::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkState::getDTI() const {
    return cTalkState::DTI;
}

