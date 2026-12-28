// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rDDOModelMontage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cBakeModel.h"
#include "cComponentManager.h"
#include "../../XFramework/cResource.h"
#include "cpEquip.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModel.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"

#include "../../MT/MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rDDOModelMontage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rDDOModelMontage::MyDTI rDDOModelMontage::DTI("rDDOModelMontage", &::cResource::DTI, 120ul, 0u, 0u);

MtObject* rDDOModelMontage::MyDTI::newInstance() const {
    return new (16u) rDDOModelMontage;
}

rDDOModelMontage::~rDDOModelMontage() {
    MtMemoryAllocator::getAllocator(rDDOModelMontage::DTI)->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

void rDDOModelMontage::clear() {
    rDDOModelMontage::getAllocator()->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

bool rDDOModelMontage::isModelTypeNP(u32 no) {
    if (!mpHeader) {
        return false;
    }
    if (mpHeader->montage_num == 0) {
        return false;
    }
    MONTAGE* pmtg = mpHeader->mindex[mpHeader->mindex[no % mpHeader->montage_max] ? (no % mpHeader->montage_max) : 0];
    if (!pmtg) {
        return false;
    }
    return mpHeader->modelType == MODEL_TYPE_NP;
}

u32 rDDOModelMontage::applyParts(uModel* pmod, u32 no) {
    u32 v2_1;
    if (mpHeader != nullptr) {
        if (pmod != nullptr) {
            if (pmod->mpModel != nullptr) {
                if (mpHeader->montage_num != 0) {
                    MONTAGE* * v0_0 = mpHeader->mindex;
                    u32 v0_3;
                    if (v0_0[no % mpHeader->montage_max] == nullptr) {
                        v0_3 = 0;
                    } else {
                        v0_3 = no % mpHeader->montage_max;
                    }
                    MONTAGE* t0 = v0_0[v0_3];
                    if (t0 == nullptr) {
                        v2_1 = 0;
                    } else {
                        applyCoreParts(pmod, t0);
                        if (mpHeader->modelType == 9) {
                            applyColor(pmod, t0->modelColor, true);
                        }
                        v2_1 = v0_3;
                    }
                } else {
                    v2_1 = no;
                }
            } else {
                v2_1 = no;
            }
        } else {
            v2_1 = no;
        }
    } else {
        v2_1 = no;
    }
    return v2_1;
}

void rDDOModelMontage::applyCoreParts(uModel* pmod, rDDOModelMontage::MONTAGE* pmtg) {
    bool partsArray[512] = {};
    u32 n = mpHeader->parts_num;
    cpEquip* pEquip = nullptr;
    if (pmod->isKindOf(uArmor::DTI)) {
        uArmor* pArmor = static_cast<uArmor*>(pmod);
        if (pArmor != nullptr) {
            if (pArmor->getOwner()->isKindOf(uDDOModel::DTI)) {
                uDDOModel* pDDOModel = static_cast<uDDOModel*>(pArmor->getOwner());
                if (pDDOModel != nullptr) {
                    pEquip = pDDOModel->mpEquip;
                }
            } else if (pArmor->getOwner()->isKindOf(uDDOActorModel::DTI)) {
                uDDOActorModel* pActorModel = static_cast<uDDOActorModel*>(pArmor->getOwner());
                if (pActorModel != nullptr) {
                    pEquip = static_cast<cpEquip*>(pActorModel->mComponentMgr.find(cpEquip::DTI, true));
                }
            }
        }
    }
    for (u32 i = 0; i < n; i++) {
        PARTS* pp = &mpHeader->parts[i];
        if (partsArray[pp->no]) {
            continue;
        }
        u32 type = pp->type;
        if (type == 0) {
            continue;
        }
                u32 kind = (pmtg->kind[type / sizeof(u32)] >> ((type & 3) * 8)) & 0xff;
        if (kind == 0xff) {
            pmod->setPartsDisp(false, pp->no);
            partsArray[pp->no] = true;
            if (pEquip != nullptr) {
                pEquip->setEquipPartsDisp(false, pp->no);
            }
        } else {
            bool flg = (pp->group & (1u << kind)) != 0;
            pmod->setPartsDisp(flg, pp->no);
            if (pEquip != nullptr) {
                pEquip->setEquipPartsDisp(flg, pp->no);
            }
        }
    }
}

u32 rDDOModelMontage::applyPartsBJ(uModel* pmod, u32 no) {
    u32 v1_1;
    if (mpHeader != nullptr) {
        if (pmod != nullptr) {
            if (pmod->mpModel != nullptr) {
                if (mpHeader->montage_num != 0) {
                    MONTAGE* * v0_0 = mpHeader->mindex;
                    u32 v0_2;
                    if (v0_0[no % mpHeader->montage_max] == nullptr) {
                        v0_2 = 0;
                    } else {
                        v0_2 = no % mpHeader->montage_max;
                    }
                    if (v0_0[v0_2] == nullptr) {
                        v1_1 = 0;
                    } else {
                        applyCoreParts(pmod, v0_0[v0_2]);
                        v1_1 = v0_2;
                    }
                } else {
                    v1_1 = no;
                }
            } else {
                v1_1 = no;
            }
        } else {
            v1_1 = no;
        }
    } else {
        v1_1 = no;
    }
    return v1_1;
}

u32 rDDOModelMontage::applyColorBJ_NPC(cBakeModel* pBakeModel, u32 no) {
    u32 v1_1;
    if (mpHeader != nullptr) {
        if (pBakeModel != nullptr) {
            if (mpHeader->montage_num != 0) {
                MONTAGE* * v0_0 = mpHeader->mindex;
                u32 v0_2;
                if (v0_0[no % mpHeader->montage_max] == nullptr) {
                    v0_2 = 0;
                } else {
                    v0_2 = no % mpHeader->montage_max;
                }
                if (v0_0[v0_2] == nullptr) {
                    v1_1 = 0;
                } else {
                    applyColorBJ(pBakeModel, v0_0[v0_2]->modelColor, true);
                    v1_1 = v0_2;
                }
            } else {
                v1_1 = no;
            }
        } else {
            v1_1 = no;
        }
    } else {
        v1_1 = no;
    }
    return v1_1;
}

u32 rDDOModelMontage::applyColor(uModel* pmod, u32 no, bool compel) {
    if (mpHeader != nullptr) {
        if (pmod != nullptr) {
            if (pmod->mpModel != nullptr) {
                u32 t0 = mpHeader->color_num;
                if (t0 != 0) {
                    if (!compel && (mpHeader->modelType == 9)) {
                        return no;
                    }
                    applyCoreColor(pmod, &mpHeader->color[mpHeader->material_num * (no % t0)]);
                    return no % t0;
                } else {
                    return no;
                }
            } else {
                return no;
            }
        } else {
            return no;
        }
    } else {
        return no;
    }
}

void rDDOModelMontage::applyCoreColor(uModel* pmod, rDDOModelMontage::COLOR_INFO* pInfo) {
    u32 materialNum = pmod->getMaterialNum();
    for (u32 k = 0; k < mpHeader->material_num; k++, pInfo++) {
        if (pInfo->index < materialNum) {
            nDraw::Material* pMat = pmod->getMaterial(pInfo->index)->duplicate();
            if (pMat != nullptr) {
                nDraw::ConstantTable* pctl = pMat->getConstantBuffer(0x7b2c216eu);
                nDraw::ConstantTable* pctm = pMat->getConstantBuffer(0x6c80120eu);
                nDraw::ConstantTable* pctc = pMat->getConstantBuffer(0x6f016331u);
                if (pctl != nullptr) {
                    pctl->setVectorF(0x5b828801u, &pInfo->specular.x);
                }
                if (pctm != nullptr) {
                    pctm->setVectorF(0x83804801u, &pInfo->reflective.x);
                }
                if (pctc != nullptr) {
                    pctc->setVectorF(0xcc408c01u, &pInfo->colormask1.x);
                    pctc->setVectorF(0xcc40cc01u, &pInfo->colormask2.x);
                    pctc->setVectorF(0xcc410c01u, &pInfo->colormask3.x);
                }
                pmod->setMaterial(pMat, pInfo->index);
                pMat->release();
            }
        }
    }
}

u32 rDDOModelMontage::applyColorBJ(cBakeModel* pBakeModel, u32 no, bool compel) {
    if (mpHeader != nullptr) {
        if (pBakeModel != nullptr) {
            u32 t0 = mpHeader->color_num;
            if (t0 != 0) {
                if (!compel && (mpHeader->modelType == 9)) {
                    return no;
                }
                applyCoreColorBJ(pBakeModel, &mpHeader->color[mpHeader->material_num * (no % t0)]);
                return no % t0;
            } else {
                return no;
            }
        } else {
            return no;
        }
    } else {
        return no;
    }
}

void rDDOModelMontage::applyCoreColorBJ(cBakeModel* pBakeModel, rDDOModelMontage::COLOR_INFO* pInfo) {
    u32 materialNum = pBakeModel->getMaterialNum();
    for (u32 k = 0; k < mpHeader->material_num; k++, pInfo++) {
        if (pInfo->index < materialNum) {
            nDraw::Material* pMat = pBakeModel->getMaterial(pInfo->index)->duplicate();
            if (pMat != nullptr) {
                nDraw::ConstantTable* pctl = pMat->getConstantBuffer(0x7b2c216eu);
                nDraw::ConstantTable* pctm = pMat->getConstantBuffer(0x6c80120eu);
                nDraw::ConstantTable* pctc = pMat->getConstantBuffer(0x6f016331u);
                if (pctl != nullptr) {
                    pctl->setVectorF(0x5b828801u, &pInfo->specular.x);
                }
                if (pctm != nullptr) {
                    pctm->setVectorF(0x83804801u, &pInfo->reflective.x);
                }
                if (pctc != nullptr) {
                    pctc->setVectorF(0xcc408c01u, &pInfo->colormask1.x);
                    pctc->setVectorF(0xcc40cc01u, &pInfo->colormask2.x);
                    pctc->setVectorF(0xcc410c01u, &pInfo->colormask3.x);
                }
                pBakeModel->setMaterial(pMat, pInfo->index);
                pMat->release();
            }
        }
    }
}

u32 rDDOModelMontage::applyMontage(uModel* pmod, u32 no) {
    s8 t0 = mpHeader->montage[no].modelColor;
    if (t0 > -1) {
        u32 t1 = mpHeader->material_num;
        COLOR_INFO* t2 = mpHeader->color;
        applyCoreParts(pmod, &mpHeader->montage[no]);
        if ((&t2[t1 * t0]) != nullptr) {
            applyCoreColor(pmod, &t2[t1 * t0]);
        }
        return no;
    } else {
        applyCoreParts(pmod, &mpHeader->montage[no]);
        return no;
    }
}

u32 rDDOModelMontage::getHideInfo(u32 no) {
    u32 hideInfo = 0;
    switch (mpHeader->modelType) {
    case 0:
        hideInfo |= mpHeader->hide[no].mustacheOut << 0;
        hideInfo |= mpHeader->hide[no].mustacheIn << 1;
        hideInfo |= mpHeader->hide[no].hair << 2;
        hideInfo |= mpHeader->hide[no].face << 3;
        hideInfo |= mpHeader->hide[no].head << 4;
        hideInfo |= mpHeader->hide[no].ear << 5;
        hideInfo |= mpHeader->hide[no].neck << 6;
        hideInfo |= mpHeader->hide[no].collar << 7;
        break;
    case 1:
        hideInfo |= mpHeader->hide[no].neck << 6;
        hideInfo |= mpHeader->hide[no].body << 8;
        hideInfo |= mpHeader->hide[no].arm << 9;
        hideInfo |= mpHeader->hide[no].shoulderPlate << 12;
        hideInfo |= mpHeader->hide[no].exceptWBHand << 13;
        break;
    case 2:
        hideInfo |= mpHeader->hide[no].waist << 15;
        hideInfo |= mpHeader->hide[no].leg << 16;
        hideInfo |= mpHeader->hide[no].foot << 17;
        hideInfo |= mpHeader->hide[no].exceptWLFoot << 18;
        hideInfo |= mpHeader->hide[no].WLFoot << 19;
        break;
    case 3:
        hideInfo |= mpHeader->hide[no].arm << 9;
        hideInfo |= mpHeader->hide[no].hand << 10;
        hideInfo |= mpHeader->hide[no].WBHand << 14;
        break;
    case 4:
        hideInfo |= mpHeader->hide[no].neck << 6;
        hideInfo |= mpHeader->hide[no].body << 8;
        hideInfo |= mpHeader->hide[no].arm << 9;
        hideInfo |= mpHeader->hide[no].waist << 15;
        break;
    case 5:
        hideInfo |= mpHeader->hide[no].waist << 15;
        hideInfo |= mpHeader->hide[no].leg << 16;
        hideInfo |= mpHeader->hide[no].foot << 17;
        break;
    case 6:
        hideInfo |= mpHeader->hide[no].collar << 7;
        hideInfo |= mpHeader->hide[no].shoulderPad << 11;
        hideInfo |= mpHeader->hide[no].shoulderPlate << 12;
        break;
    case 7:
    case 9:
        hideInfo |= mpHeader->hide[no].mustacheOut << 0;
        hideInfo |= mpHeader->hide[no].mustacheIn << 1;
        hideInfo |= mpHeader->hide[no].hair << 2;
        hideInfo |= mpHeader->hide[no].face << 3;
        hideInfo |= mpHeader->hide[no].head << 4;
        hideInfo |= mpHeader->hide[no].ear << 5;
        hideInfo |= mpHeader->hide[no].neck << 6;
        hideInfo |= mpHeader->hide[no].body << 8;
        hideInfo |= mpHeader->hide[no].arm << 9;
        hideInfo |= mpHeader->hide[no].hand << 10;
        hideInfo |= mpHeader->hide[no].waist << 15;
        hideInfo |= mpHeader->hide[no].leg << 16;
        hideInfo |= mpHeader->hide[no].foot << 17;
        break;
    default:
        break;
    }
    return hideInfo;
}

u8 rDDOModelMontage::getSeType(u32 no) {
    return mpHeader->se[no].soundType;
}

bool rDDOModelMontage::isBodyShakeBust(u32 no) {
    if (getModelType() <= 9u) {
        if (((658u >> (getModelType() & 31u)) & 1u) != 0) {
            return static_cast<bool>(mpHeader->body[no].shakeBust);
        }
    }
    return true;
}

bool rDDOModelMontage::isPlayExpression(u32 no) {
    if (getModelType() <= 9u) {
        if (((641u >> (getModelType() & 31u)) & 1u) != 0) {
            return static_cast<bool>(mpHeader->expression[no].playExpression);
        }
    }
    return true;
}

bool rDDOModelMontage::load(MtStream& in) {
    u32 size = in.getLength();
    mpHeader = static_cast<HEADER*>(getAllocator()->memAlloc(size, 16u));
    in.read(mpHeader, size);
    if (mpHeader->magic != 0x00544d44u) {
        return false;
    }
    if (mpHeader->version != DATA_VERSION) {
        return false;
    }
    mpHeader->parts = reinterpret_cast<PARTS*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->parts));
    mpHeader->mindex = reinterpret_cast<MONTAGE**>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->mindex));
    mpHeader->montage = reinterpret_cast<MONTAGE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->montage));
    mpHeader->color = reinterpret_cast<COLOR_INFO*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->color));
    mpHeader->hide = reinterpret_cast<HIDE_INFO*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->hide));
    mpHeader->se = reinterpret_cast<SE_INFO*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->se));
    mpHeader->body = reinterpret_cast<BODY_INFO*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->body));
    mpHeader->expression = reinterpret_cast<EXPRESSION_INFO*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->expression));
    for (u32 i = 0; i < mpHeader->montage_max; i++) {
        if (mpHeader->mindex[i] != nullptr) {
            mpHeader->mindex[i] = reinterpret_cast<MONTAGE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->mindex[i]));
        }
    }
    return true;
}

const MtDTI& rDDOModelMontage::getDTI() const {
    return rDDOModelMontage::DTI;
}

MT_CTSTR rDDOModelMontage::getExt() const {
    return "dmt";
}

