// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sIME.h"
#include "../../MT/MtDTI.h"
#include "../../XFramework/cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sIME::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sIME::MyDTI sIME::DTI("sIME", &::cSystem::DTI, 40ul, 0u, 1u);

sIME* sIME::mpInstance;

void nIME::InputEvent::clear() {
    mId = ::nIME::INPUT_EVENT_ID_NONE;
    mFlags = 0;
}

nIME::InputInfo::InputInfo() {
}

nIME::InputInfo::~InputInfo() {
}

nIME::CandidateDispInfo::CandidateDispInfo() {
    mListNum = 0;
    mListSelectIndex = 0;
}

nIME::CandidateDispInfo::~CandidateDispInfo() {
}

void nIME::CandidateDispInfo::clear() {
    mListNum = 0;
    mListSelectIndex = 0;
}

u32 nIME::CandidateDispInfo::getDispStartIndex() const {
    u32 disp_start_index = 0;
    const u32 disp_num_max = getDispNumMax();
    if (disp_num_max != 0) {
        disp_start_index = mListSelectIndex - mListSelectIndex % disp_num_max;
    }
    return disp_start_index;
}

u32 nIME::CandidateDispInfo::getDispNum() const {
    u32 disp_num;
    const u32 list_num = mListNum;
    const u32 disp_num_max = getDispNumMax();
    const u32 disp_start_index = getDispStartIndex();
    if (list_num != 0 && disp_num_max != 0 && disp_start_index < list_num) {
        disp_num = list_num - getDispStartIndex();
        if (disp_num > disp_num_max) {
            disp_num = disp_num_max;
        }
    } else {
        disp_num = 0;
    }
    return disp_num;
}

MtObject* sIME::MyDTI::newInstance() const {
    return nullptr;
}

sIME::sIME() {
    mActive = false;
    mKeyboardHook = nullptr;
    sIME::mpInstance = this;
}

sIME::~sIME() {
    sIME::mpInstance = nullptr;
}

void sIME::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sIME::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

bool sIME::start(MT_CWSTR initialString, cInputTextKeyboardHook* keyboardHook) {
    mInputEvent.mId = nIME::INPUT_EVENT_ID_NONE;
    mInputEvent.mFlags = 0;
    mActive = true;
    mKeyboardHook = keyboardHook;
    return true;
}

void sIME::end() {
    mKeyboardHook = nullptr;
    mActive = false;
}

void sIME::move() {
}

bool sIME::confirm() {
    return true;
}

bool sIME::cancel() {
    return true;
}

MT_CWSTR sIME::getInputString() const {
    return nullptr;
}

MT_CWSTR sIME::getConfirmString() const {
    return nullptr;
}

void sIME::clearConfirmString() {
}

const MtDTI& sIME::getDTI() const {
    return sIME::DTI;
}

