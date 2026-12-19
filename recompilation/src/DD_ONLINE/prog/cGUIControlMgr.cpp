// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cGUIControlMgr.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "cUIObject.h"
#include "nGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIControlMgr::getDTI() const {
    return cGUIControlMgr::DTI;
}

void cGUIControlMgr::setup(uGUIBase* pParent) {
    mpParent = pParent;
}

__attribute__((weak)) void cGUIControlMgr::moveInput() {
    DDON_STUB("cGUIControlMgr::moveInput")
    /* stub */
}

u32 cGUIControlMgr::addChildControl(u32 ParentMgrId, s32 MovePos, s32 TopOfs, cGUIControlMgr::CONTROL_KIND Kind, u32 MgrId, u32 ItemNum, u32 InitPos) {
    // Approximate from the ELF
    if (ParentMgrId <= 15u) {
        if (mControl[ParentMgrId].mpScrollList != nullptr) {
            if (mControl[ParentMgrId].mpScrollList->getCtrl() != nullptr) {
                if (cGUIControlMgr::mCTKindTable[Kind] != mControl[ParentMgrId].mType) {
                    u32 t0 = addControl(Kind, MgrId, mControl[ParentMgrId].mCategoryId, ItemNum, InitPos, MOVE_PRIO_2);
                    if (t0 <= 15u) {
                        if (mControl[t0].mpScrollList != nullptr) {
                            if (mControl[t0].mpScrollList->getCtrl() != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        } else {
                            if (mControl[t0].mpCtrl != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        }
                    }
                    return t0;
                } else {
                    u32 t0 = addControl(Kind, MgrId, mControl[ParentMgrId].mCategoryId, ItemNum, InitPos, MOVE_PRIO_0);
                    if (t0 <= 15u) {
                        if (mControl[t0].mpScrollList != nullptr) {
                            if (mControl[t0].mpScrollList->getCtrl() != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        } else {
                            if (mControl[t0].mpCtrl != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        }
                    }
                    return t0;
                }
            } else {
                return 255;
            }
        } else {
            if (mControl[ParentMgrId].mpCtrl != nullptr) {
                if (cGUIControlMgr::mCTKindTable[Kind] != mControl[ParentMgrId].mType) {
                    u32 t0 = addControl(Kind, MgrId, mControl[ParentMgrId].mCategoryId, ItemNum, InitPos, MOVE_PRIO_2);
                    if (t0 <= 15u) {
                        if (mControl[t0].mpScrollList != nullptr) {
                            if (mControl[t0].mpScrollList->getCtrl() != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        } else {
                            if (mControl[t0].mpCtrl != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        }
                    }
                    return t0;
                } else {
                    u32 t0 = addControl(Kind, MgrId, mControl[ParentMgrId].mCategoryId, ItemNum, InitPos, MOVE_PRIO_0);
                    if (t0 <= 15u) {
                        if (mControl[t0].mpScrollList != nullptr) {
                            if (mControl[t0].mpScrollList->getCtrl() != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        } else {
                            if (mControl[t0].mpCtrl != nullptr) {
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[t0].mType == mControl[ParentMgrId].mType) {
                                    mControl[t0].mpCtrl->setTrgLoop(false);
                                    mControl[t0].mpCtrl->mIsSetNoMoveEvent = false;
                                }
                            }
                        }
                    }
                    return t0;
                }
            } else {
                return 255;
            }
        }
    } else {
        return 255;
    }
}

u32 cGUIControlMgr::addChildControl(u32 ParentMgrId, s32 MovePos, s32 TopOfs, uGUIBase::cScrollList* pScrollList, u32 MgrId) {
    // Approximate from the ELF
    if (ParentMgrId <= 15u) {
        if (mControl[ParentMgrId].mpScrollList != nullptr) {
            if (mControl[ParentMgrId].mpScrollList->getCtrl() != nullptr) {
                if (pScrollList != nullptr) {
                    if (mControl[ParentMgrId].mType != TYPE_V) {
                        u32 t0 = addControl(TYPE_SCROLLLIST, MgrId, mControl[ParentMgrId].mCategoryId, 0u, 0u, MOVE_PRIO_2);
                        if (t0 <= 15u) {
                            mControl[t0].mpScrollList = pScrollList;
                            cControl* pctrl = pScrollList->getCtrl();
                            if (pctrl != nullptr) {
                                mControl[t0].mItemNum = static_cast<u32>(pctrl->getItemNum());
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[ParentMgrId].mType == TYPE_V) {
                                    pctrl->setTrgLoop(false);
                                    pctrl->mIsSetNoMoveEvent = false;
                                }
                            } else {
                                mControl[t0].mItemNum = 0;
                            }
                            return t0;
                        } else {
                            return t0;
                        }
                    } else {
                        u32 t0 = addControl(TYPE_SCROLLLIST, MgrId, mControl[ParentMgrId].mCategoryId, 0u, 0u, MOVE_PRIO_0);
                        if (t0 <= 15u) {
                            mControl[t0].mpScrollList = pScrollList;
                            cControl* pctrl = pScrollList->getCtrl();
                            if (pctrl != nullptr) {
                                mControl[t0].mItemNum = static_cast<u32>(pctrl->getItemNum());
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[ParentMgrId].mType == TYPE_V) {
                                    pctrl->setTrgLoop(false);
                                    pctrl->mIsSetNoMoveEvent = false;
                                }
                            } else {
                                mControl[t0].mItemNum = 0;
                            }
                            return t0;
                        } else {
                            return t0;
                        }
                    }
                } else {
                    return 255;
                }
            } else {
                return 255;
            }
        } else {
            if (mControl[ParentMgrId].mpCtrl != nullptr) {
                if (pScrollList != nullptr) {
                    if (mControl[ParentMgrId].mType != TYPE_V) {
                        u32 t0 = addControl(TYPE_SCROLLLIST, MgrId, mControl[ParentMgrId].mCategoryId, 0u, 0u, MOVE_PRIO_2);
                        if (t0 <= 15u) {
                            mControl[t0].mpScrollList = pScrollList;
                            cControl* pctrl = pScrollList->getCtrl();
                            if (pctrl != nullptr) {
                                mControl[t0].mItemNum = static_cast<u32>(pctrl->getItemNum());
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[ParentMgrId].mType == TYPE_V) {
                                    pctrl->setTrgLoop(false);
                                    pctrl->mIsSetNoMoveEvent = false;
                                }
                            } else {
                                mControl[t0].mItemNum = 0;
                            }
                            return t0;
                        } else {
                            return t0;
                        }
                    } else {
                        u32 t0 = addControl(TYPE_SCROLLLIST, MgrId, mControl[ParentMgrId].mCategoryId, 0u, 0u, MOVE_PRIO_0);
                        if (t0 <= 15u) {
                            mControl[t0].mpScrollList = pScrollList;
                            cControl* pctrl = pScrollList->getCtrl();
                            if (pctrl != nullptr) {
                                mControl[t0].mItemNum = static_cast<u32>(pctrl->getItemNum());
                                mControl[t0].mParentMgrId = static_cast<unsigned char>(ParentMgrId);
                                mControl[t0].mTopOfs = static_cast<s8>(static_cast<unsigned char>(TopOfs));
                                mControl[t0].mMovePos = MovePos;
                                if (mControl[ParentMgrId].mType == TYPE_V) {
                                    pctrl->setTrgLoop(false);
                                    pctrl->mIsSetNoMoveEvent = false;
                                }
                            } else {
                                mControl[t0].mItemNum = 0;
                            }
                            return t0;
                        } else {
                            return t0;
                        }
                    }
                } else {
                    return 255;
                }
            } else {
                return 255;
            }
        }
    } else {
        return 255;
    }
}

void cGUIControlMgr::addMouseTouchList(u32 MgrId, cGUIInstance* pInst, cGUIObject* pObj, s32 sPos, cGUIObject* pObjMO, u32 uMOType, u32 uAnmType, s32 sClickVol) {
    if (mpParent == nullptr) {
        return;
    }
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                mControl[MgrId].mpScrollList->getCtrl()->addMouseTouchList(pInst, pObj, sPos, pObjMO, uMOType, uAnmType, sClickVol);
            }
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                mControl[MgrId].mpCtrl->addMouseTouchList(pInst, pObj, sPos, pObjMO, uMOType, uAnmType, sClickVol);
            }
        }
    }
}

void cGUIControlMgr::addMouseTouchListLight(u32 MgrId, cGUIInstance* pInst, cGUIObject* pObj, s32 sPos, s32 sClickVol) {
    if (mpParent == nullptr) {
        return;
    }
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                mControl[MgrId].mpScrollList->getCtrl()->addMouseTouchList(pInst, pObj, sPos, static_cast<cGUIObject*>(nullptr), 1u, 1u, sClickVol);
            }
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                mControl[MgrId].mpCtrl->addMouseTouchList(pInst, pObj, sPos, static_cast<cGUIObject*>(nullptr), 1u, 1u, sClickVol);
            }
        }
    }
}

__attribute__((weak)) void cGUIControlMgr::setEventCancelCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventCancelCommon")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::setEventStartCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventStartCommon")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::setEventDecideCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventDecideCommon")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::setEventTabCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventTabCommon")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::setEventVListCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventVListCommon")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::setEventHListCommon(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::setEventHListCommon")
    /* stub */
}

void cGUIControlMgr::setCategoryFocus(u32 CategoryId, bool IsActive) {
    // Approximate from the ELF
    for (u32 idx = 0;;) {
        if (mControl[idx].mCategoryId == CategoryId) {
            mControl[idx].mIsActive = IsActive;
        }
        if (idx != 15) {
            idx = idx + 1u;
        } else {
            break;
        }
    }
}

void cGUIControlMgr::offAllFocus() {
    mControl[0].mIsActive = false;
    mControl[1].mIsActive = false;
    mControl[2].mIsActive = false;
    mControl[3].mIsActive = false;
    mControl[4].mIsActive = false;
    mControl[5].mIsActive = false;
    mControl[6].mIsActive = false;
    mControl[7].mIsActive = false;
    mControl[8].mIsActive = false;
    mControl[9].mIsActive = false;
    mControl[10].mIsActive = false;
    mControl[11].mIsActive = false;
    mControl[12].mIsActive = false;
    mControl[13].mIsActive = false;
    mControl[14].mIsActive = false;
    mControl[15].mIsActive = false;
}

void cGUIControlMgr::setFocus(u32 MgrId, bool IsActive) {
    // Approximate from the ELF
    if (MgrId <= 15u) {
        mControl[MgrId].mIsActive = IsActive;
    }
    for (u32 idx = 0;;) {
        if (mControl[idx].mParentMgrId == MgrId) {
            mControl[idx].mIsActive = IsActive;
        }
        if (idx != 15) {
            idx = idx + 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) bool cGUIControlMgr::enablePadControls(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::enablePadControls")
    return {};
}

__attribute__((weak)) void cGUIControlMgr::disablePadControls(u32 CategoryId) {
    DDON_STUB("cGUIControlMgr::disablePadControls")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::enablePadControl(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::enablePadControl")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::disablePadControl(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::disablePadControl")
    /* stub */
}

bool cGUIControlMgr::isEnablePadControl(u32 MgrId) {
    // Approximate from the ELF
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                return (mControl[MgrId].mpScrollList->getCtrl()->mCtrlF & 8u) == 0;
            }
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                return (mControl[MgrId].mpCtrl->mCtrlF & 8u) == 0;
            }
        }
    }
    return false;
}

s32 cGUIControlMgr::getCurrentPos(u32 MgrId) const {
    // Approximate from the ELF
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                return mControl[MgrId].mpScrollList->getCtrl()->getCurrentPos();
            }
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                return mControl[MgrId].mpCtrl->getCurrentPos();
            }
        }
    }
    return 0;
}

s32 cGUIControlMgr::getOldPos(u32 MgrId) const {
    // Approximate from the ELF
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                return mControl[MgrId].mpScrollList->getCtrl()->getOldPos();
            }
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                return mControl[MgrId].mpCtrl->getOldPos();
            }
        }
    }
    return 0;
}

void cGUIControlMgr::setCurrentPos(u32 MgrId, s32 Pos) {
    if (MgrId <= 15u) {
        if (mControl[MgrId].mpScrollList != nullptr) {
            mControl[MgrId].mpScrollList->setListPos(static_cast<u32>(Pos), false);
        } else {
            if (mControl[MgrId].mpCtrl != nullptr) {
                mControl[MgrId].mpCtrl->setCurrentPos(Pos, false);
            }
        }
    }
}

__attribute__((weak)) s32 cGUIControlMgr::getCurrentChildPos(u32 ParentMgrId) const {
    DDON_STUB("cGUIControlMgr::getCurrentChildPos")
    return {};
}

__attribute__((weak)) void cGUIControlMgr::resetItemNum(u32 MgrId, u32 ItemNum, u32 ResetPos) {
    DDON_STUB("cGUIControlMgr::resetItemNum")
    /* stub */
}

void cGUIControlMgr::setMovePos(u32 MgrId, s32 movePos) {
    if (MgrId <= 15u) {
        if (mControl[MgrId].mParentMgrId <= 15) {
            mControl[MgrId].mMovePos = movePos;
        }
    }
}

cGUIControlMgr::cGUIControlMgr() {
    DDON_STUB("cGUIControlMgr::cGUIControlMgr")
    /* stub */
}

cGUIControlMgr::~cGUIControlMgr() {
}

__attribute__((weak)) u32 cGUIControlMgr::addControl(cGUIControlMgr::CONTROL_TYPE Type, u32 MgrId, u32 CategoryId, u32 ItemNum, u32 InitPos, cGUIControlMgr::MOVE_PRIO MovePrio) {
    DDON_STUB("cGUIControlMgr::addControl")
    return {};
}

__attribute__((weak)) u32 cGUIControlMgr::addControl(cGUIControlMgr::CONTROL_KIND Kind, u32 MgrId, u32 CategoryId, u32 ItemNum, u32 InitPos, cGUIControlMgr::MOVE_PRIO MovePrio) {
    DDON_STUB("cGUIControlMgr::addControl")
    return {};
}

u32 cGUIControlMgr::addControl(uGUIBase::cScrollList* pScrollList, u32 MgrId, u32 CategoryId, cGUIControlMgr::MOVE_PRIO MovePrio) {
    if (pScrollList != nullptr) {
        u32 t0 = addControl(TYPE_SCROLLLIST, MgrId, CategoryId, 0u, 0u, MovePrio);
        if (t0 <= 15u) {
            mControl[t0].mpScrollList = pScrollList;
            if (pScrollList->getCtrl() != nullptr) {
                mControl[t0].mItemNum = static_cast<u32>(pScrollList->getCtrl()->getItemNum());
            } else {
                mControl[t0].mItemNum = 0;
            }
        }
        return t0;
    } else {
        return 255;
    }
}

void cGUIControlMgr::manageChildControl(u32 MgrId) {
    // Approximate from the ELF
    if (mControl[MgrId].mParentMgrId <= 15) {
        if (mControl[mControl[MgrId].mParentMgrId].mpScrollList != nullptr) {
            if (mControl[mControl[MgrId].mParentMgrId].mpScrollList->getCtrl() != nullptr) {
                if (mControl[mControl[MgrId].mParentMgrId].mpScrollList->getCtrl()->getCurrentPos() == mControl[MgrId].mMovePos) {
                    if ((mControl[mControl[MgrId].mParentMgrId].mpScrollList->getCtrl()->mCtrlF & 8u) != 0) {
                        if (mControl[MgrId].mpScrollList != nullptr) {
                            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                                mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF | 8u;
                            }
                        } else {
                            if (mControl[MgrId].mpCtrl != nullptr) {
                                mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF | 8u;
                            }
                        }
                    } else {
                        if (mControl[MgrId].mpScrollList != nullptr) {
                            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                                mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            if (mControl[MgrId].mpCtrl != nullptr) {
                                mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    }
                    if (!mControl[MgrId].mIsChildActive) {
                        initStartChild(MgrId);
                    }
                } else {
                    if (mControl[MgrId].mpScrollList != nullptr) {
                        if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                            mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF | 8u;
                        }
                    } else {
                        if (mControl[MgrId].mpCtrl != nullptr) {
                            mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF | 8u;
                        }
                    }
                }
            }
        } else {
            if (mControl[mControl[MgrId].mParentMgrId].mpCtrl != nullptr) {
                if (mControl[mControl[MgrId].mParentMgrId].mpCtrl->getCurrentPos() == mControl[MgrId].mMovePos) {
                    if ((mControl[mControl[MgrId].mParentMgrId].mpCtrl->mCtrlF & 8u) != 0) {
                        if (mControl[MgrId].mpScrollList != nullptr) {
                            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                                mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF | 8u;
                            }
                        } else {
                            if (mControl[MgrId].mpCtrl != nullptr) {
                                mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF | 8u;
                            }
                        }
                    } else {
                        if (mControl[MgrId].mpScrollList != nullptr) {
                            if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                                mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            if (mControl[MgrId].mpCtrl != nullptr) {
                                mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    }
                    if (!mControl[MgrId].mIsChildActive) {
                        initStartChild(MgrId);
                    }
                } else {
                    if (mControl[MgrId].mpScrollList != nullptr) {
                        if (mControl[MgrId].mpScrollList->getCtrl() != nullptr) {
                            mControl[MgrId].mpScrollList->getCtrl()->mCtrlF = mControl[MgrId].mpScrollList->getCtrl()->mCtrlF | 8u;
                        }
                    } else {
                        if (mControl[MgrId].mpCtrl != nullptr) {
                            mControl[MgrId].mpCtrl->mCtrlF = mControl[MgrId].mpCtrl->mCtrlF | 8u;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cGUIControlMgr::initStartChild(u32 MgrId) {
    DDON_STUB("cGUIControlMgr::initStartChild")
    /* stub */
}

__attribute__((weak)) void cGUIControlMgr::afterExecute(cGUIControlMgr::stControl& Control) {
    DDON_STUB("cGUIControlMgr::afterExecute")
    /* stub */
}

inline cGUIControlMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIControlMgr::MyDTI cGUIControlMgr::DTI("cGUIControlMgr", &::cUIObject::DTI, 1200ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIControlMgr::MyDTI::newInstance() const {
    DDON_STUB("cGUIControlMgr::MyDTI::newInstance")
    return nullptr;
}

