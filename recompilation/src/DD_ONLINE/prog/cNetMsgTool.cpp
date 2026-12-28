// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetMsgTool.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cNetMsgBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../generated/shared/nSound.constants.h"
#include "sToolExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNetMsgData { namespace ToolNormal { nNetMsgData::ToolNormal::stMsgToolNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolNormal { void freeData(nNetMsgData::ToolNormal::stMsgToolNormalData* pData); } }
namespace nNetMsgData { namespace ToolBase { nNetMsgData::ToolBase::stMsgToolBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolBase { void freeData(nNetMsgData::ToolBase::stMsgToolBaseData* pData); } }
namespace nNetMsgData { namespace ToolEasy { nNetMsgData::ToolEasy::stMsgToolEasyData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolEasy { void freeData(nNetMsgData::ToolEasy::stMsgToolEasyData* pData); } }

MtObject* nNetMsg::cNetMsgToolBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* nNetMsg::cNetMsgToolNormal::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgToolNormal;
}

bool nNetMsg::cNetMsgToolNormal::sendMessage(sToolExt& rTool) {
    return sendMessageCore();
}

bool nNetMsg::cNetMsgToolNormal::receiveMessage(sToolExt& rTool) {
    if (!receiveMessageCore()) {
        return false;
    }
    mpMsgToolBaseData = ::nNetMsgData::ToolBase::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgToolBaseData == nullptr) {
        return false;
    }
    ::nNetMsgData::ToolBase::freeData(mpMsgToolBaseData);
    mpMsgToolNormalData = ::nNetMsgData::ToolNormal::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgToolNormalData == nullptr) {
        return false;
    }
    ::nNetMsgData::ToolNormal::freeData(mpMsgToolNormalData);
    return true;
}

MtObject* nNetMsg::cNetMsgToolEasy::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgToolEasy;
}

bool nNetMsg::cNetMsgToolEasy::sendMessage(sToolExt& rTool) {
    if (sendMessageCore()) {
        return static_cast<unsigned int>(mMsgId - 5) > 2;
    } else {
        return false;
    }
}

bool nNetMsg::cNetMsgToolEasy::receiveMessage(sToolExt& rTool) {
    if (!receiveMessageCore()) {
        return false;
    }
    mpMsgToolBaseData = ::nNetMsgData::ToolBase::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgToolBaseData == nullptr) {
        return false;
    }
    ::nNetMsgData::ToolBase::freeData(mpMsgToolBaseData);
    mpMsgToolEasyData = ::nNetMsgData::ToolEasy::deserialize(*mpMsgHead, getDecoder());
    if (mpMsgToolEasyData == nullptr) {
        return false;
    }
    switch (getMsgId()) {
    case nNetMsgData::nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_START:
    case nNetMsgData::nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_END:
    case nNetMsgData::nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_NODE:
        return false;
    }
    ::nNetMsgData::ToolEasy::freeData(mpMsgToolEasyData);
    return true;
}

const MtDTI& nNetMsg::cNetMsgToolNormal::getDTI() const {
    return nNetMsg::cNetMsgToolNormal::DTI;
}

const MtDTI& nNetMsg::cNetMsgToolEasy::getDTI() const {
    return nNetMsg::cNetMsgToolEasy::DTI;
}

inline nNetMsg::cNetMsgToolBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgToolBase::MyDTI nNetMsg::cNetMsgToolBase::DTI("cNetMsgToolBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgToolNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgToolNormal::MyDTI nNetMsg::cNetMsgToolNormal::DTI("cNetMsgToolNormal", &::nNetMsg::cNetMsgToolBase::DTI, 120ul, 0x4F000000u, 0u);

inline nNetMsg::cNetMsgToolEasy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgToolEasy::MyDTI nNetMsg::cNetMsgToolEasy::DTI("cNetMsgToolEasy", &::nNetMsg::cNetMsgToolBase::DTI, 120ul, 0x4F010000u, 0u);

