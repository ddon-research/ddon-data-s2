// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nCharacterEdit.h"
#include "Protocol/PacketData/Character.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cGUIUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sReward.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nGUIExt { using StringKeyCustomIconTag = MtStringEx<128>; }
namespace nCharacterEdit { using GuideIconTag = nGUIExt::StringKeyCustomIconTag; }
namespace nCharacterEdit { void getGuideIconTag(nCharacterEdit::GuideIconTag& guideIconTag, nKeyCustom::KB_CUSTOM keyCustom); }
using u32 = unsigned int;
namespace nCharacterEdit { bool isRewardRelease(nCharacter::E_EDIT_PALETTE_PARAM_TYPE rewardType, u32 rewardID); }

inline nCharacterEdit::cPaletteParams::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCharacterEdit::cPaletteParams::MyDTI nCharacterEdit::cPaletteParams::DTI("cPaletteParams", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* nCharacterEdit::cPaletteParams::MyDTI::newInstance() const {
    return new (16u) ::nCharacterEdit::cPaletteParams;
}

void* nCharacterEdit::cPaletteParams::operator new(size_t sz, u32 align) {
    return ::nCharacterEdit::cPaletteParams::getAllocator()->memAlloc(sz, align, ::nCharacterEdit::cPaletteParams::DTI.getID());
}

bool nCharacterEdit::isRewardRelease(nCharacter::E_EDIT_PALETTE_PARAM_TYPE rewardType, u32 rewardID) {
    const MtTypedArray<sReward::cReleaseRewardEdit>& rewardList = sReward::getInstance()->getReleaseEdit();
    for (u32 i = 0; i < rewardList.size(); i++) {
        const sReward::cReleaseRewardEdit* pInfo = rewardList[i];
        if (pInfo) {
            if (pInfo->mRewardType == rewardType && pInfo->mRewardNo == rewardID) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void nCharacterEdit::getGuideIconTag(nCharacterEdit::GuideIconTag& guideIconTag, nKeyCustom::KB_CUSTOM keyCustom) {
    DDON_STUB("nCharacterEdit::getGuideIconTag")
    /* stub */
}

const MtDTI& nCharacterEdit::cPaletteParams::getDTI() const {
    return nCharacterEdit::cPaletteParams::DTI;
}

