// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetMsgSet.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cNetMsgBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../generated/shared/nSound.constants.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNetMsgData { namespace SetBase { nNetMsgData::SetBase::stMsgSetBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetBase { void freeData(nNetMsgData::SetBase::stMsgSetBaseData* pData); } }
namespace nNetMsgData { namespace SetNormal { nNetMsgData::SetNormal::stMsgSetNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void freeData(nNetMsgData::SetNormal::stMsgSetNormalData* pData); } }

inline nNetMsg::cNetMsgSetBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgSetBase::MyDTI nNetMsg::cNetMsgSetBase::DTI("cNetMsgSetBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgSetNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgSetNormal::MyDTI nNetMsg::cNetMsgSetNormal::DTI("cNetMsgSetNormal", &::nNetMsg::cNetMsgSetBase::DTI, 120ul, 0x43000000u, 0u);

MtObject* nNetMsg::cNetMsgSetBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* nNetMsg::cNetMsgSetNormal::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgSetNormal;
}

bool nNetMsg::cNetMsgSetNormal::sendMessage(sSetManager& rSetMgr) {
    if (sendMessageCore()) {
        return static_cast<unsigned int>(mMsgId - 2) <= 6;
    } else {
        return false;
    }
}

bool nNetMsg::cNetMsgSetNormal::receiveMessage(sSetManager& rSetMgr) {
    if (!receiveMessageCore()) {
        return false;
    }
    mpMsgSetBaseData = ::nNetMsgData::SetBase::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgSetBaseData == nullptr) {
        return false;
    }
    ::nNetMsgData::SetBase::freeData(mpMsgSetBaseData);
    mpMsgSetNormalData = ::nNetMsgData::SetNormal::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgSetNormalData == nullptr) {
        return false;
    }
    ::nNetMsgData::SetNormal::freeData(mpMsgSetNormalData);
    return true;
}

const MtDTI& nNetMsg::cNetMsgSetNormal::getDTI() const {
    return nNetMsg::cNetMsgSetNormal::DTI;
}

