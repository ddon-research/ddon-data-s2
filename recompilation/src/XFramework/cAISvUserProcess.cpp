// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAISvUserProcess.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cAIService.h"
#include "cAIUserProcess.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAISvUserProcess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvUserProcess::MyDTI cAISvUserProcess::DTI("cAISvUserProcess", &::cAIService::DTI, 80ul, 0u, 0u);

inline cAISvUserProcess::UserObjectInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvUserProcess::UserObjectInfo::MyDTI cAISvUserProcess::UserObjectInfo::DTI("cAISvUserProcess::UserObjectInfo", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cAISvUserProcess::MyDTI::newInstance() const {
    return new (16u) cAISvUserProcess;
}

cAISvUserProcess::~cAISvUserProcess() {
    eraseContainerAll();
    eraseUserObjectInfoAll();
}

MtUI* cAISvUserProcess::createUI(MtProperty& prop) {
    return nullptr;
}

void cAISvUserProcess::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "ContainerList", reinterpret_cast<MT_MFUNC>(&::cAISvUserProcess::getContainer), reinterpret_cast<MT_MFUNC>(&::cAISvUserProcess::setContainer), 160u, reinterpret_cast<MT_MFUNC>(&::cAISvUserProcess::getContainerNum), reinterpret_cast<MT_MFUNC>(&::cAISvUserProcess::setContainerNum));
}

cAIUserProcessContainer* cAISvUserProcess::getContainer(u32 index) {
    cAIUserProcessContainer* v1_0;
    if (index == 0) {
        v1_0 = mpContainerListTop;
    } else {
        if (mpContainerListTop == nullptr) {
            v1_0 = mpContainerListTop;
        } else {
            cAIUserProcessContainer* v0_0 = mpContainerListTop;
            for (unsigned int i0_1 = 1;;) {
                if (i0_1 >= index) {
                    v1_0 = v0_0->mpNext;
                    break;
                } else {
                    if (v0_0->mpNext != nullptr) {
                        v0_0 = v0_0->mpNext;
                        i0_1 += 1u;
                    } else {
                        v1_0 = v0_0->mpNext;
                        break;
                    }
                }
            }
        }
    }
    return v1_0;
}

void cAISvUserProcess::setContainer(cAIUserProcessContainer* pc, u32 index) {
}

u32 cAISvUserProcess::getContainerNum() {
    unsigned int i0_0 = 0;
    for (cAIUserProcessContainer* pc = mpContainerListTop;;) {
        if (pc == nullptr) {
            break;
        } else {
            i0_0 += 1u;
            pc = pc->mpNext;
        }
    }
    return i0_0;
}

void cAISvUserProcess::setContainerNum(u32 num) {
}

void cAISvUserProcess::reset() {
}

void cAISvUserProcess::move() {
}

void cAISvUserProcess::addContainer(cAIUserProcessContainer* pContainer) {
    if (pContainer == nullptr) {
        return;
    }
    if (searchContainer(pContainer->mName) != nullptr) {
        delete pContainer;
        return;
    }
    if (mpContainerListTop == nullptr) {
        mpContainerListTop = pContainer;
        pContainer->mpPrev = nullptr;
    } else {
        mpContainerListBottom->mpNext = pContainer;
        pContainer->mpPrev = mpContainerListBottom;
    }
    pContainer->mpNext = nullptr;
    mpContainerListBottom = pContainer;
    for (u32 i = 0; i < pContainer->getProcessNum(); i++) {
        cAIUserProcess* pProcess = pContainer->getProcess(i);
        entryUserObject(pProcess->getOwnerDTI(), nullptr);
    }
}

cAIUserProcessContainer* cAISvUserProcess::searchContainer(MT_CTSTR n) {
    cAIUserProcessContainer* pc;
    for (pc = mpContainerListTop; pc != nullptr; pc = pc->mpNext) {
        s32 diff = (pc->mName.value != nullptr) ? strcmp(n, reinterpret_cast<MT_CTSTR>(pc->mName.value->str)) : strcmp(n, "");
        if (diff == 0) {
            break;
        }
    }
    return pc;
}

void cAISvUserProcess::entryUserObject(const MtDTI* pDTI, MT_CTSTR listName) {
    UserObjectInfo* pInfo = searchUserObjectInfo(pDTI);
    if (pInfo != nullptr) {
        return;
    }
    pInfo = new (16u) UserObjectInfo;
    if (pInfo != nullptr) {
        addUserObjectInfo(pInfo);
        pInfo->mpObjectDTI = pDTI;
        pInfo->mpObjectInstance = nullptr;
    }
}

cAIUserProcessContainer* cAISvUserProcess::searchContainer(MT_CTSTR n, const MtDTI& dti) {
    cAIUserProcessContainer* v4_8;
    if (mpContainerListTop == nullptr) {
        v4_8 = nullptr;
    } else {
        cAIUserProcessContainer* pc = mpContainerListTop;
        const MtDTI* v1_0;
        for (;;) {
            const MtDTI& t0 = pc->getDTI();
            MT_CTSTR v1_1 = dti.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (pc->mName.value != nullptr) {
                        if (strcmp(n, reinterpret_cast<const char*>(pc->mName.value->str)) != 0) {
                            break;
                        }
                    } else {
                        if ((*n) != '\0') {
                            break;
                        }
                    }
                    v4_8 = pc;
                    return v4_8;
                }
            }
            if (pc->mpNext != nullptr) {
                pc = pc->mpNext;
            } else {
                break;
            }
        }
        v4_8 = nullptr;
    }
    return v4_8;
}

cAISvUserProcess::UserObjectInfo* cAISvUserProcess::searchUserObjectInfo(MT_CTSTR n) {
    UserObjectInfo* v2_8;
    if (mpUserObjectInfoListTop == nullptr) {
        v2_8 = nullptr;
    } else {
        for (UserObjectInfo* pc = mpUserObjectInfoListTop;;) {
            if (strcmp(pc->mpObjectDTI->mName, n) != 0) {
                if (pc->mpNext != nullptr) {
                    pc = pc->mpNext;
                } else {
                    break;
                }
            } else {
                v2_8 = pc;
                return v2_8;
            }
        }
        v2_8 = nullptr;
    }
    return v2_8;
}

MtObject* cAISvUserProcess::UserObjectInfo::MyDTI::newInstance() const {
    return new (16u) cAISvUserProcess::UserObjectInfo;
}

const MtDTI& cAISvUserProcess::getDTI() const {
    return cAISvUserProcess::DTI;
}

const MtDTI& cAISvUserProcess::UserObjectInfo::getDTI() const {
    return cAISvUserProcess::UserObjectInfo::DTI;
}

inline void cAISvUserProcess::addUserObjectInfo(cAISvUserProcess::UserObjectInfo* pInfo) {
    if (pInfo == nullptr) {
        return;
    }
    if (mpUserObjectInfoListTop == nullptr) {
        mpUserObjectInfoListTop = pInfo;
        pInfo->mpPrev = nullptr;
    } else {
        mpUserObjectInfoListBottom->mpNext = pInfo;
        pInfo->mpPrev = mpUserObjectInfoListBottom;
    }
    pInfo->mpNext = nullptr;
    mpUserObjectInfoListBottom = pInfo;
}

inline void cAISvUserProcess::eraseContainerAll() {
    cAIUserProcessContainer* pc = mpContainerListTop;
    while (pc != nullptr) {
        cAIUserProcessContainer* pdel = pc;
        pc = pc->mpNext;
        delete pdel;
    }
    mpContainerListTop = mpContainerListBottom = nullptr;
}

inline void cAISvUserProcess::eraseUserObjectInfoAll() {
    cAISvUserProcess::UserObjectInfo* pc = mpUserObjectInfoListTop;
    while (pc != nullptr) {
        cAISvUserProcess::UserObjectInfo* pdel = pc;
        pc = pc->mpNext;
        delete pdel;
    }
    mpUserObjectInfoListTop = mpUserObjectInfoListBottom = nullptr;
}

inline cAISvUserProcess::UserObjectInfo* cAISvUserProcess::searchUserObjectInfo(const MtDTI* pdti) {
    for (UserObjectInfo* pc = mpUserObjectInfoListTop; pc != nullptr; pc = pc->mpNext) {
        if (pc->mpObjectDTI == pdti) {
            return pc;
        }
    }
    return nullptr;
}

