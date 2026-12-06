// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cQuestSvNotice.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/UserSession/S2C.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestSvNotCycle01Phase::getDTI() const {
    return cQuestSvNotCycle01Phase::DTI;
}

void* cQuestSvNotCycle01Phase::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotCycle01Phase::~cQuestSvNotCycle01Phase() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotCycle01Phase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotCycle01Phase::MyDTI cQuestSvNotCycle01Phase::DTI("cQuestSvNotCycle01Phase", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotCycle01Phase::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotCycle01Phase;
}

const MtDTI& cQuestSvNotCycle01SituationLevel::getDTI() const {
    return cQuestSvNotCycle01SituationLevel::DTI;
}

void* cQuestSvNotCycle01SituationLevel::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotCycle01SituationLevel::~cQuestSvNotCycle01SituationLevel() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotCycle01SituationLevel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotCycle01SituationLevel::MyDTI cQuestSvNotCycle01SituationLevel::DTI("cQuestSvNotCycle01SituationLevel", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotCycle01SituationLevel::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotCycle01SituationLevel;
}

const MtDTI& cQuestSvNotCycle04Phase::getDTI() const {
    return cQuestSvNotCycle04Phase::DTI;
}

void* cQuestSvNotCycle04Phase::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotCycle04Phase::~cQuestSvNotCycle04Phase() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotCycle04Phase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotCycle04Phase::MyDTI cQuestSvNotCycle04Phase::DTI("cQuestSvNotCycle04Phase", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotCycle04Phase::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotCycle04Phase;
}

const MtDTI& cQuestSvNotCycleContentsEnable::getDTI() const {
    return cQuestSvNotCycleContentsEnable::DTI;
}

void* cQuestSvNotCycleContentsEnable::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotCycleContentsEnable::~cQuestSvNotCycleContentsEnable() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotCycleContentsEnable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotCycleContentsEnable::MyDTI cQuestSvNotCycleContentsEnable::DTI("cQuestSvNotCycleContentsEnable", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotCycleContentsEnable::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotCycleContentsEnable;
}

const MtDTI& cQuestSvNotCycleContentsPlayEnd::getDTI() const {
    return cQuestSvNotCycleContentsPlayEnd::DTI;
}

void* cQuestSvNotCycleContentsPlayEnd::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotCycleContentsPlayEnd::~cQuestSvNotCycleContentsPlayEnd() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotCycleContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotCycleContentsPlayEnd::MyDTI cQuestSvNotCycleContentsPlayEnd::DTI("cQuestSvNotCycleContentsPlayEnd", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotCycleContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotCycleContentsPlayEnd;
}

const MtDTI& cQuestSvNotDecideDeliveryItem::getDTI() const {
    return cQuestSvNotDecideDeliveryItem::DTI;
}

void* cQuestSvNotDecideDeliveryItem::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotDecideDeliveryItem::~cQuestSvNotDecideDeliveryItem() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotDecideDeliveryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotDecideDeliveryItem::MyDTI cQuestSvNotDecideDeliveryItem::DTI("cQuestSvNotDecideDeliveryItem", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotDecideDeliveryItem::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotDecideDeliveryItem;
}

const MtDTI& cQuestSvNotEndContentsPlayEnd::getDTI() const {
    return cQuestSvNotEndContentsPlayEnd::DTI;
}

void* cQuestSvNotEndContentsPlayEnd::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotEndContentsPlayEnd::~cQuestSvNotEndContentsPlayEnd() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotEndContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotEndContentsPlayEnd::MyDTI cQuestSvNotEndContentsPlayEnd::DTI("cQuestSvNotEndContentsPlayEnd", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotEndContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotEndContentsPlayEnd;
}

const MtDTI& cQuestSvNotGetMainQuestList::getDTI() const {
    return cQuestSvNotGetMainQuestList::DTI;
}

void* cQuestSvNotGetMainQuestList::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotGetMainQuestList::~cQuestSvNotGetMainQuestList() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotGetMainQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotGetMainQuestList::MyDTI cQuestSvNotGetMainQuestList::DTI("cQuestSvNotGetMainQuestList", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotGetMainQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotGetMainQuestList;
}

const MtDTI& cQuestSvNotGetSetQuestList::getDTI() const {
    return cQuestSvNotGetSetQuestList::DTI;
}

void* cQuestSvNotGetSetQuestList::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotGetSetQuestList::~cQuestSvNotGetSetQuestList() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotGetSetQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotGetSetQuestList::MyDTI cQuestSvNotGetSetQuestList::DTI("cQuestSvNotGetSetQuestList", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotGetSetQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotGetSetQuestList;
}

const MtDTI& cQuestSvNotGetWorldMangeQuestLit::getDTI() const {
    return cQuestSvNotGetWorldMangeQuestLit::DTI;
}

void* cQuestSvNotGetWorldMangeQuestLit::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotGetWorldMangeQuestLit::~cQuestSvNotGetWorldMangeQuestLit() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotGetWorldMangeQuestLit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotGetWorldMangeQuestLit::MyDTI cQuestSvNotGetWorldMangeQuestLit::DTI("cQuestSvNotGetWorldMangeQuestLit", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotGetWorldMangeQuestLit::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotGetWorldMangeQuestLit;
}

const MtDTI& cQuestSvNotJoinLobbyQuestInfo::getDTI() const {
    return cQuestSvNotJoinLobbyQuestInfo::DTI;
}

void* cQuestSvNotJoinLobbyQuestInfo::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotJoinLobbyQuestInfo::~cQuestSvNotJoinLobbyQuestInfo() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotJoinLobbyQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotJoinLobbyQuestInfo::MyDTI cQuestSvNotJoinLobbyQuestInfo::DTI("cQuestSvNotJoinLobbyQuestInfo", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotJoinLobbyQuestInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotJoinLobbyQuestInfo;
}

const MtDTI& cQuestSvNotLeaderQuestProgress::getDTI() const {
    return cQuestSvNotLeaderQuestProgress::DTI;
}

void* cQuestSvNotLeaderQuestProgress::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotLeaderQuestProgress::~cQuestSvNotLeaderQuestProgress() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotLeaderQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotLeaderQuestProgress::MyDTI cQuestSvNotLeaderQuestProgress::DTI("cQuestSvNotLeaderQuestProgress", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotLeaderQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotLeaderQuestProgress;
}

const MtDTI& cQuestSvNotPartyChangeLeader::getDTI() const {
    return cQuestSvNotPartyChangeLeader::DTI;
}

void* cQuestSvNotPartyChangeLeader::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPartyChangeLeader::~cQuestSvNotPartyChangeLeader() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPartyChangeLeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPartyChangeLeader::MyDTI cQuestSvNotPartyChangeLeader::DTI("cQuestSvNotPartyChangeLeader", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPartyChangeLeader::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPartyChangeLeader;
}

const MtDTI& cQuestSvNotPartyQuestComplete::getDTI() const {
    return cQuestSvNotPartyQuestComplete::DTI;
}

void* cQuestSvNotPartyQuestComplete::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPartyQuestComplete::~cQuestSvNotPartyQuestComplete() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPartyQuestComplete::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPartyQuestComplete::MyDTI cQuestSvNotPartyQuestComplete::DTI("cQuestSvNotPartyQuestComplete", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPartyQuestComplete::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPartyQuestComplete;
}

const MtDTI& cQuestSvNotPartyQuestProgress::getDTI() const {
    return cQuestSvNotPartyQuestProgress::DTI;
}

void* cQuestSvNotPartyQuestProgress::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPartyQuestProgress::~cQuestSvNotPartyQuestProgress() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPartyQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPartyQuestProgress::MyDTI cQuestSvNotPartyQuestProgress::DTI("cQuestSvNotPartyQuestProgress", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPartyQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPartyQuestProgress;
}

const MtDTI& cQuestSvNotPlayAddTimer::getDTI() const {
    return cQuestSvNotPlayAddTimer::DTI;
}

void* cQuestSvNotPlayAddTimer::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPlayAddTimer::~cQuestSvNotPlayAddTimer() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPlayAddTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPlayAddTimer::MyDTI cQuestSvNotPlayAddTimer::DTI("cQuestSvNotPlayAddTimer", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPlayAddTimer::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPlayAddTimer;
}

const MtDTI& cQuestSvNotPlayStartTimer::getDTI() const {
    return cQuestSvNotPlayStartTimer::DTI;
}

void* cQuestSvNotPlayStartTimer::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPlayStartTimer::~cQuestSvNotPlayStartTimer() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPlayStartTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPlayStartTimer::MyDTI cQuestSvNotPlayStartTimer::DTI("cQuestSvNotPlayStartTimer", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPlayStartTimer::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPlayStartTimer;
}

const MtDTI& cQuestSvNotPlayTimeup::getDTI() const {
    return cQuestSvNotPlayTimeup::DTI;
}

void* cQuestSvNotPlayTimeup::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotPlayTimeup::~cQuestSvNotPlayTimeup() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotPlayTimeup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotPlayTimeup::MyDTI cQuestSvNotPlayTimeup::DTI("cQuestSvNotPlayTimeup", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotPlayTimeup::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotPlayTimeup;
}

const MtDTI& cQuestSvNotQuestCancel::getDTI() const {
    return cQuestSvNotQuestCancel::DTI;
}

void* cQuestSvNotQuestCancel::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestCancel::~cQuestSvNotQuestCancel() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestCancel::MyDTI cQuestSvNotQuestCancel::DTI("cQuestSvNotQuestCancel", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestCancel::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestCancel;
}

const MtDTI& cQuestSvNotQuestComplete::getDTI() const {
    return cQuestSvNotQuestComplete::DTI;
}

void* cQuestSvNotQuestComplete::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestComplete::~cQuestSvNotQuestComplete() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestComplete::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestComplete::MyDTI cQuestSvNotQuestComplete::DTI("cQuestSvNotQuestComplete", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestComplete::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestComplete;
}

const MtDTI& cQuestSvNotQuestEnable::getDTI() const {
    return cQuestSvNotQuestEnable::DTI;
}

void* cQuestSvNotQuestEnable::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestEnable::~cQuestSvNotQuestEnable() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestEnable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestEnable::MyDTI cQuestSvNotQuestEnable::DTI("cQuestSvNotQuestEnable", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestEnable::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestEnable;
}

const MtDTI& cQuestSvNotQuestOrder::getDTI() const {
    return cQuestSvNotQuestOrder::DTI;
}

void* cQuestSvNotQuestOrder::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestOrder::~cQuestSvNotQuestOrder() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestOrder::MyDTI cQuestSvNotQuestOrder::DTI("cQuestSvNotQuestOrder", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestOrder::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestOrder;
}

const MtDTI& cQuestSvNotQuestPhase::getDTI() const {
    return cQuestSvNotQuestPhase::DTI;
}

void* cQuestSvNotQuestPhase::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestPhase::~cQuestSvNotQuestPhase() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestPhase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestPhase::MyDTI cQuestSvNotQuestPhase::DTI("cQuestSvNotQuestPhase", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestPhase::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestPhase;
}

const MtDTI& cQuestSvNotQuestProgress::getDTI() const {
    return cQuestSvNotQuestProgress::DTI;
}

void* cQuestSvNotQuestProgress::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestProgress::~cQuestSvNotQuestProgress() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestProgress::MyDTI cQuestSvNotQuestProgress::DTI("cQuestSvNotQuestProgress", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestProgress;
}

const MtDTI& cQuestSvNotQuestProgressWorkSave::getDTI() const {
    return cQuestSvNotQuestProgressWorkSave::DTI;
}

void* cQuestSvNotQuestProgressWorkSave::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestProgressWorkSave::~cQuestSvNotQuestProgressWorkSave() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestProgressWorkSave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestProgressWorkSave::MyDTI cQuestSvNotQuestProgressWorkSave::DTI("cQuestSvNotQuestProgressWorkSave", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestProgressWorkSave::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestProgressWorkSave;
}

const MtDTI& cQuestSvNotQuestTimer::getDTI() const {
    return cQuestSvNotQuestTimer::DTI;
}

void* cQuestSvNotQuestTimer::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotQuestTimer::~cQuestSvNotQuestTimer() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotQuestTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotQuestTimer::MyDTI cQuestSvNotQuestTimer::DTI("cQuestSvNotQuestTimer", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotQuestTimer::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotQuestTimer;
}

const MtDTI& cQuestSvNotReleaseSetQuestArea::getDTI() const {
    return cQuestSvNotReleaseSetQuestArea::DTI;
}

void* cQuestSvNotReleaseSetQuestArea::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotReleaseSetQuestArea::~cQuestSvNotReleaseSetQuestArea() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotReleaseSetQuestArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotReleaseSetQuestArea::MyDTI cQuestSvNotReleaseSetQuestArea::DTI("cQuestSvNotReleaseSetQuestArea", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotReleaseSetQuestArea::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotReleaseSetQuestArea;
}

const MtDTI& cQuestSvNotRestartTimer::getDTI() const {
    return cQuestSvNotRestartTimer::DTI;
}

void* cQuestSvNotRestartTimer::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotRestartTimer::~cQuestSvNotRestartTimer() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotRestartTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotRestartTimer::MyDTI cQuestSvNotRestartTimer::DTI("cQuestSvNotRestartTimer", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotRestartTimer::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotRestartTimer;
}

const MtDTI& cQuestSvNotSendLeaderQuestOrderConditionInfo::getDTI() const {
    return cQuestSvNotSendLeaderQuestOrderConditionInfo::DTI;
}

void* cQuestSvNotSendLeaderQuestOrderConditionInfo::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotSendLeaderQuestOrderConditionInfo::~cQuestSvNotSendLeaderQuestOrderConditionInfo() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotSendLeaderQuestOrderConditionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotSendLeaderQuestOrderConditionInfo::MyDTI cQuestSvNotSendLeaderQuestOrderConditionInfo::DTI("cQuestSvNotSendLeaderQuestOrderConditionInfo", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotSendLeaderQuestOrderConditionInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotSendLeaderQuestOrderConditionInfo;
}

const MtDTI& cQuestSvNotSendLeaderWaitOrderQuestList::getDTI() const {
    return cQuestSvNotSendLeaderWaitOrderQuestList::DTI;
}

void* cQuestSvNotSendLeaderWaitOrderQuestList::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotSendLeaderWaitOrderQuestList::~cQuestSvNotSendLeaderWaitOrderQuestList() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotSendLeaderWaitOrderQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotSendLeaderWaitOrderQuestList::MyDTI cQuestSvNotSendLeaderWaitOrderQuestList::DTI("cQuestSvNotSendLeaderWaitOrderQuestList", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotSendLeaderWaitOrderQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotSendLeaderWaitOrderQuestList;
}

const MtDTI& cQuestSvNotSetQuestUnreleasedArea::getDTI() const {
    return cQuestSvNotSetQuestUnreleasedArea::DTI;
}

void* cQuestSvNotSetQuestUnreleasedArea::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotSetQuestUnreleasedArea::~cQuestSvNotSetQuestUnreleasedArea() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotSetQuestUnreleasedArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotSetQuestUnreleasedArea::MyDTI cQuestSvNotSetQuestUnreleasedArea::DTI("cQuestSvNotSetQuestUnreleasedArea", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotSetQuestUnreleasedArea::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotSetQuestUnreleasedArea;
}

const MtDTI& cQuestSvNotStopTimer::getDTI() const {
    return cQuestSvNotStopTimer::DTI;
}

void* cQuestSvNotStopTimer::getNoticePacket() const {
    return static_cast<void*>(mpPacket);
}

cQuestSvNotStopTimer::~cQuestSvNotStopTimer() {
    if (mpPacket == nullptr) {
        return;
    }
    delete mpPacket;
    mpPacket = nullptr;
}

inline cQuestSvNotStopTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotStopTimer::MyDTI cQuestSvNotStopTimer::DTI("cQuestSvNotStopTimer", &::cQuestSvNotice::DTI, 16ul, 0u, 0u);

MtObject* cQuestSvNotStopTimer::MyDTI::newInstance() const {
    return new (16u) cQuestSvNotStopTimer;
}

__attribute__((weak)) void cQuestSvNotice::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) void cQuestSvNotice::move() {
}

inline cQuestSvNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNotice::MyDTI cQuestSvNotice::DTI("cQuestSvNotice", &::MtObject::DTI, 8ul, 0u, 1u);

MtObject* cQuestSvNotice::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cQuestSvNoticeCallback::getDTI() const {
    return cQuestSvNoticeCallback::DTI;
}

const MtDTI& cQuestSvNoticeCallback::getNoticeClassDTI() const {
    return mNoticeClassDti;
}

cQuestSvNoticeCallback& cQuestSvNoticeCallback::setNoticeDTI(const MtDTI& noticeClassDti) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 56) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&noticeClassDti) + 48);
    mNoticeClassDti.mpLink = noticeClassDti.mpLink;
    mNoticeClassDti.mpParent = noticeClassDti.mpParent;
    mNoticeClassDti.mpChild = noticeClassDti.mpChild;
    const MT_CTSTR t0 = noticeClassDti.mName;
    mNoticeClassDti.mpNext = noticeClassDti.mpNext;
    mNoticeClassDti.mName = t0;
    return *this;
}

cQuestSvNoticeCallback& cQuestSvNoticeCallback::setFromClass(MtObject* pFrom) {
    mpFromClass = pFrom;
    return *this;
}

cQuestSvNoticeCallback& cQuestSvNoticeCallback::setCallbackFunc(cQuestSvNoticeCallback::PCallbackFunc pCallbackFunc) {
    mpCallbackFunc = pCallbackFunc;
    return *this;
}

__attribute__((weak)) void cQuestSvNoticeCallback::executeCallbackFunc(void* pPacket) {
    DDON_STUB("cQuestSvNoticeCallback::executeCallbackFunc")
    /* stub */
}

cQuestSvNoticeCallback::~cQuestSvNoticeCallback() {
}

__attribute__((weak)) void cQuestSvNoticeCallback::createProperty(MtPropertyList& s) {
}

inline cQuestSvNoticeCallback::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNoticeCallback::MyDTI cQuestSvNoticeCallback::DTI("cQuestSvNoticeCallback", &::MtObject::DTI, 88ul, 0u, 0u);

MtObject* cQuestSvNoticeCallback::MyDTI::newInstance() const {
    return new (16u) cQuestSvNoticeCallback;
}

