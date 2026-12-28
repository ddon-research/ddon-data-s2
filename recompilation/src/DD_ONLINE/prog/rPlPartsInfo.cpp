// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rPlPartsInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cEditParam.h"
#include "../../XFramework/cResource.h"
#include "cpCharacterEdit.h"
#include "cpEquip.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModelPl.h"
#include "uHuman.h"
#include "uMockUpModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rPlPartsInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rPlPartsInfo::MyDTI rPlPartsInfo::DTI("rPlPartsInfo", &::cResource::DTI, 120ul, 0u, 0u);

MtObject* rPlPartsInfo::MyDTI::newInstance() const {
    return new (16u) rPlPartsInfo;
}

rPlPartsInfo::~rPlPartsInfo() {
    MtMemoryAllocator::getAllocator(rPlPartsInfo::DTI)->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

void rPlPartsInfo::clear() {
    rPlPartsInfo::getAllocator()->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

bool rPlPartsInfo::load(MtStream& in) {
    u32 size = in.getLength();
    void* t0 = MtMemoryAllocator::getAllocator(rPlPartsInfo::DTI)->memAlloc(size, 16u);
    mpHeader = static_cast<HEADER*>(t0);
    in.read(t0, size);
    if (mpHeader->magic == 0x495350) {
        if (mpHeader->version == 1) {
            mpHeader->parts = reinterpret_cast<s16*>(reinterpret_cast<char*>(mpHeader) + reinterpret_cast<long>(mpHeader->parts));
            return true;
        }
    }
    return false;
}

void rPlPartsInfo::setParts(uModel* pModel, s32 parts, bool flag, cpEquip* pEquip) {
    if (pModel == nullptr) {
        return;
    }
    if (getPartsNum() <= parts) {
        return;
    }
    for (s32 i = 0;; i++) {
        bool newFlag = flag;
        s16 id = getPartsID(parts, i);
        if (id < 0) {
            break;
        }
        if (flag && pEquip != nullptr) { newFlag = pEquip->isEquipPartsDisp(id); }
        pModel->setPartsDisp(newFlag, id);
    }
}

void rPlPartsInfo::setScar(uModel* pModel, s32 parts, bool flag, cpEquip* pEquip) {
    if (pModel == nullptr || pEquip == nullptr) {
        return;
    }
    u32 scarParts, dispFlag, setFlag;
    if (parts == 8) {
        scarParts = PARTS_ARISEN_SCAR;
        dispFlag = cEditParam::FLAG_ARISEN_SCAR_DISP;
        setFlag = cEditParam::FLAG_ARISEN_SCAR_SET;
    } else if (parts == 10) {
        scarParts = PARTS_PAWN_SCAR;
        dispFlag = cEditParam::FLAG_PAWN_SCAR_DISP;
        setFlag = cEditParam::FLAG_PAWN_SCAR_SET;
    } else {
        return;
    }
    cpCharacterEdit* pEdit = nullptr;
    if (pModel->isKindOf(uHuman::DTI)) {
        pEdit = static_cast<uHuman*>(pModel)->mpCharacterEdit;
    } else if (pModel->isKindOf(uDDOActorModelPl::DTI)) {
        pEdit = static_cast<uDDOActorModelPl*>(pModel)->mpCharacterEdit;
    } else if (pModel->isKindOf(uMockUpModel::DTI)) {
        pEdit = static_cast<uMockUpModel*>(pModel)->mpCharacterEdit;
    }
    if (pEdit != nullptr) {
        cEditParam& EditParam = *pEdit->getResource()->mpEditParam;
        bool newFlag = flag;
        if (EditParam.mFlag & setFlag) {
            if (newFlag) {
                newFlag = pEquip->isEquipPartsDisp(scarParts);
            }
        } else {
            newFlag = false;
        }
        if (newFlag) {
            EditParam.mFlag |= dispFlag;
        } else {
            EditParam.mFlag &= ~dispFlag;
        }
        if (EditParam.mFlag & cEditParam::FLAG_ARISEN_SCAR_DISP) {
            pModel->setPartsDisp(true, PARTS_ARISEN_SCAR);
        } else {
            pModel->setPartsDisp(false, PARTS_ARISEN_SCAR);
        }
        if (EditParam.mFlag & cEditParam::FLAG_PAWN_SCAR_DISP) {
            pModel->setPartsDisp(true, PARTS_PAWN_SCAR);
        } else {
            pModel->setPartsDisp(false, PARTS_PAWN_SCAR);
        }
    }
}

const MtDTI& rPlPartsInfo::getDTI() const {
    return rPlPartsInfo::DTI;
}

MT_CTSTR rPlPartsInfo::getExt() const {
    return "psi";
}

