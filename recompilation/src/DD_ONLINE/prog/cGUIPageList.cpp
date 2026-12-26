// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIPageList.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cUIObject.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIPageList::getDTI() const {
    return cGUIPageList::DTI;
}

cGUIPageList::cGUIPageList() {
    mNumPager = nullptr;
    mCursor = nullptr;
    mControlMgr = nullptr;
    mOwner = nullptr;
    mListControlMgrId = 16;
    mParentControlMgrId = 16;
    mMoveParentPos = -1;
    mPageControlMgrId = 16;
    mItemIndex = 0;
    mFlags = 0;
    mCursorDefaultY = 0.0f;
}

cGUIPageList::~cGUIPageList() {
}

void cGUIPageList::setup(uGUIBase* owner, cGUIControlMgr* controlMgr, uGUIBase::cReferenceUIVlCursor* cursor, uGUIBase::cReferenceUINumPager* numPager) {
    if (owner == nullptr) {
        return;
    }
    if (controlMgr == nullptr) {
        return;
    }
    mOwner = owner;
    mControlMgr = controlMgr;
    mCursor = cursor;
    mNumPager = numPager;
    if (cursor == nullptr) {
        return;
    }
    mCursorDefaultY = cursor->mPosInit.y;
}

void cGUIPageList::setupControlList(u32 listControlMgrId, u32 categoryId, u32 listItemNum) {
    if (mControlMgr == nullptr || listControlMgrId >= cGUIControlMgr::MGR_MAX) {
        return;
    }
    mControlMgr->addControl(cGUIControlMgr::KIND_VLIST, listControlMgrId, categoryId, listItemNum, 0);
    mControlMgr->setEvent(listControlMgrId, &uGUIBase::evCtrlPageListMoveCursor, nGUIExt::TRG_UP, this);
    mControlMgr->setEvent(listControlMgrId, &uGUIBase::evCtrlPageListMoveCursor, nGUIExt::TRG_DOWN, this);
    mControlMgr->setEvent(listControlMgrId, &uGUIBase::evCtrlPageListMouseSelect, nGUIExt::MOUSE_MCLICK, this, 2);
    mControlMgr->setEvent(listControlMgrId, &uGUIBase::evCtrlPageListMouseDecide, nGUIExt::MOUSE_LCLICK, this, 2);
    mListControlMgrId = listControlMgrId;
    mParentControlMgrId = cGUIControlMgr::MGR_MAX;
    mMoveParentPos = -1;
}

__attribute__((weak)) void cGUIPageList::setupControlList(u32 listControlMgrId, u32 categoryId, u32 parentControlMgrId, s32 moveParentPos, u32 parentItemNum, u32 listItemNum) {
    DDON_STUB("cGUIPageList::setupControlList")
    /* stub */
}

void cGUIPageList::setupControlPage(u32 pageControlMgrId, u32 categoryId, u32 pageNum) {
    // Approximate from the ELF
    cGUIControlMgr* t0 = mControlMgr;
    if (t0 == nullptr) {
        return;
    }
    if (pageControlMgrId <= 15u) {
        t0->addControl(cGUIControlMgr::KIND_HLIST, pageControlMgrId, categoryId, pageNum, 0u, cGUIControlMgr::MOVE_PRIO_1);
        cGUIControlMgr* t2 = mControlMgr;
        uGUIBase::cScrollList* t3 = t2->mControl[pageControlMgrId].mpScrollList;
        if (t3 != nullptr) {
            uGUIBase::cVerticalList* t4 = t3->getCtrl();
            if (t4 != nullptr) {
                t4->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                t4->mpMessageEventData[2] = static_cast<void*>(this);
                t4->mAutoDispatch = true;
                cGUIControlMgr* t6 = mControlMgr;
                uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                if (t7 != nullptr) {
                    uGUIBase::cVerticalList* t8 = t7->getCtrl();
                    if (t8 != nullptr) {
                        t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t8->mpMessageEventData[3] = static_cast<void*>(this);
                        t8->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                } else {
                    cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                    if (t9 != nullptr) {
                        t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t9->mpMessageEventData[3] = static_cast<void*>(this);
                        t9->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                }
            } else {
                uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                if (t7 != nullptr) {
                    uGUIBase::cVerticalList* t8 = t7->getCtrl();
                    if (t8 != nullptr) {
                        t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t8->mpMessageEventData[3] = static_cast<void*>(this);
                        t8->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                } else {
                    cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                    if (t9 != nullptr) {
                        t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t9->mpMessageEventData[3] = static_cast<void*>(this);
                        t9->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                }
            }
        } else {
            cControl* t5 = t2->mControl[pageControlMgrId].mpCtrl;
            if (t5 != nullptr) {
                t5->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                t5->mpMessageEventData[2] = static_cast<void*>(this);
                t5->mAutoDispatch = true;
                cGUIControlMgr* t6 = mControlMgr;
                uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                if (t7 != nullptr) {
                    uGUIBase::cVerticalList* t8 = t7->getCtrl();
                    if (t8 != nullptr) {
                        t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t8->mpMessageEventData[3] = static_cast<void*>(this);
                        t8->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                } else {
                    cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                    if (t9 != nullptr) {
                        t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t9->mpMessageEventData[3] = static_cast<void*>(this);
                        t9->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                }
            } else {
                uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                if (t7 != nullptr) {
                    uGUIBase::cVerticalList* t8 = t7->getCtrl();
                    if (t8 != nullptr) {
                        t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t8->mpMessageEventData[3] = static_cast<void*>(this);
                        t8->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                } else {
                    cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                    if (t9 != nullptr) {
                        t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                        t9->mpMessageEventData[3] = static_cast<void*>(this);
                        t9->mAutoDispatch = true;
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    } else {
                        mPageControlMgrId = pageControlMgrId;
                        uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                        if (t10 != nullptr) {
                            cGUIControlMgr* t11 = mControlMgr;
                            uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                            if (t12 != nullptr) {
                                uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                t10->setOwnerCtrl(static_cast<cControl*>(t13));
                            } else {
                                cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                t10->setOwnerCtrl(t14);
                            }
                        }
                    }
                }
            }
        }
    }
}

void cGUIPageList::setupControlPage(u32 pageControlMgrId, u32 categoryId, u32 parentControlMgrId, s32 moveParentPos, u32 parentItemNum, u32 listItemNum) {
    // Approximate from the ELF
    cGUIControlMgr* t0 = mControlMgr;
    if (t0 == nullptr) {
        return;
    }
    if (pageControlMgrId <= 15u) {
        if (parentControlMgrId <= 15u) {
            t0->addChildControl(parentControlMgrId, moveParentPos, 0, cGUIControlMgr::KIND_HLIST, pageControlMgrId, listItemNum, 0u);
            cGUIControlMgr* t2 = mControlMgr;
            uGUIBase::cScrollList* t3 = t2->mControl[pageControlMgrId].mpScrollList;
            if (t3 != nullptr) {
                uGUIBase::cVerticalList* t4 = t3->getCtrl();
                if (t4 != nullptr) {
                    t4->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                    t4->mpMessageEventData[2] = static_cast<void*>(this);
                    t4->mAutoDispatch = true;
                    cGUIControlMgr* t6 = mControlMgr;
                    uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                    if (t7 != nullptr) {
                        uGUIBase::cVerticalList* t8 = t7->getCtrl();
                        if (t8 != nullptr) {
                            t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t8->mpMessageEventData[3] = static_cast<void*>(this);
                            t8->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    } else {
                        cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                        if (t9 != nullptr) {
                            t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t9->mpMessageEventData[3] = static_cast<void*>(this);
                            t9->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    }
                } else {
                    uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                    if (t7 != nullptr) {
                        uGUIBase::cVerticalList* t8 = t7->getCtrl();
                        if (t8 != nullptr) {
                            t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t8->mpMessageEventData[3] = static_cast<void*>(this);
                            t8->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    } else {
                        cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                        if (t9 != nullptr) {
                            t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t9->mpMessageEventData[3] = static_cast<void*>(this);
                            t9->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    }
                }
            } else {
                cControl* t5 = t2->mControl[pageControlMgrId].mpCtrl;
                if (t5 != nullptr) {
                    t5->messageEvent[2] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                    t5->mpMessageEventData[2] = static_cast<void*>(this);
                    t5->mAutoDispatch = true;
                    cGUIControlMgr* t6 = mControlMgr;
                    uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                    if (t7 != nullptr) {
                        uGUIBase::cVerticalList* t8 = t7->getCtrl();
                        if (t8 != nullptr) {
                            t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t8->mpMessageEventData[3] = static_cast<void*>(this);
                            t8->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    } else {
                        cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                        if (t9 != nullptr) {
                            t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t9->mpMessageEventData[3] = static_cast<void*>(this);
                            t9->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    }
                } else {
                    uGUIBase::cScrollList* t7 = mControlMgr->mControl[pageControlMgrId].mpScrollList;
                    if (t7 != nullptr) {
                        uGUIBase::cVerticalList* t8 = t7->getCtrl();
                        if (t8 != nullptr) {
                            t8->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t8->mpMessageEventData[3] = static_cast<void*>(this);
                            t8->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    } else {
                        cControl* t9 = mControlMgr->mControl[pageControlMgrId].mpCtrl;
                        if (t9 != nullptr) {
                            t9->messageEvent[3] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBase::evCtrlPageListMovePage);
                            t9->mpMessageEventData[3] = static_cast<void*>(this);
                            t9->mAutoDispatch = true;
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        } else {
                            mPageControlMgrId = pageControlMgrId;
                            uGUIBase::cReferenceUINumPager* t10 = mNumPager;
                            if (t10 != nullptr) {
                                cGUIControlMgr* t11 = mControlMgr;
                                uGUIBase::cScrollList* t12 = t11->mControl[pageControlMgrId].mpScrollList;
                                if (t12 != nullptr) {
                                    uGUIBase::cVerticalList* t13 = t12->getCtrl();
                                    t10->setOwnerCtrl(static_cast<cControl*>(t13));
                                } else {
                                    cControl* t14 = t11->mControl[pageControlMgrId].mpCtrl;
                                    t10->setOwnerCtrl(t14);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cGUIPageList::update() {
    DDON_STUB("cGUIPageList::update")
    /* stub */
}

s32 cGUIPageList::getPageNum() const {
    const s32 page_item_num = getPageItemNum();
    if (page_item_num > 0) {
        const s32 item_num = getItemNum();
        if (page_item_num != 1) {
            return ((page_item_num + item_num) - 1) / page_item_num;
        } else {
            return item_num;
        }
    } else {
        return 1;
    }
}

s32 cGUIPageList::getPageIndex() const {
    const s32 page_item_num = getPageItemNum();
    if (page_item_num > 0) {
        const s32 item_index = getItemIndex();
        if (item_index >= page_item_num) {
            return item_index / page_item_num;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

s32 cGUIPageList::getDispItemNum() const {
    return getDispItemNum(getPageIndex());
}

s32 cGUIPageList::getDispItemIndex() const {
    const s32 page_item_num = getPageItemNum();
    if (page_item_num > 0) {
        const s32 item_index = getItemIndex();
        if (item_index > -1) {
            return item_index % page_item_num;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

f32 cGUIPageList::getCursorPosY(s32 dispItemIndex) const {
    if (mCursor != nullptr) {
        return mCursorDefaultY + (mCursor->mDistY * static_cast<float>(dispItemIndex));
    } else {
        return 0.0f;
    }
}

void cGUIPageList::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    instance = nullptr;
    object = nullptr;
}

void cGUIPageList::clearMouseTouchList() {
    if (mControlMgr == nullptr) {
        return;
    }
    if (mListControlMgrId <= 15u) {
        if (mControlMgr->mControl[mListControlMgrId].mpScrollList != nullptr) {
            if (mControlMgr->mControl[mListControlMgrId].mpScrollList->getCtrl() != nullptr) {
                mControlMgr->mControl[mListControlMgrId].mpScrollList->getCtrl()->clearMouseTouchList();
            }
        } else {
            if (mControlMgr->mControl[mListControlMgrId].mpCtrl != nullptr) {
                mControlMgr->mControl[mListControlMgrId].mpCtrl->clearMouseTouchList();
            }
        }
    }
}

__attribute__((weak)) void cGUIPageList::updateMouseTouchList() {
    DDON_STUB("cGUIPageList::updateMouseTouchList")
    /* stub */
}

bool cGUIPageList::moveEvent(u32 eventId) {
    // Approximate from the ELF
    if ((mFlags & 1u) != 0) {
        if (static_cast<int>(eventId) <= 57) {
            if (eventId == 4) {
                return evMoveCursor();
            } else {
                return false;
            }
        } else {
            switch (eventId - 58u) {
                case 0:
                {
                    return evMoveParent(eventId);
                }
                case 1:
                {
                    return evMoveParent(eventId);
                }
                case 2:
                {
                    return evMoveParent(eventId);
                }
                case 3:
                {
                    return evMoveCursor();
                }
                case 4:
                {
                    return evMoveCursorLoop();
                }
                case 5:
                {
                    return evMovePage();
                }
                case 6:
                {
                    return evMoveCursor();
                }
                case 7:
                {
                    return evMoveCursor();
                }
                default:
                {
                    return false;
                }
            }
        }
    } else {
        return false;
    }
}

u32 cGUIPageList::evCtrlMoveParent(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::TRG_DOWN) {
            return 59;
        } else {
            if (msg->reason == nGUIExt::BTN_START) {
                return 58;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 cGUIPageList::evCtrlMoveCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender->getCurrentPos() != msg->pSender->getOldPos()) {
                if (msg->reason == nGUIExt::TRG_DOWN) {
                    return static_cast<u32>((msg->pSender->getCurrentPos() < msg->pSender->getOldPos()) ? 62 : 61);
                } else {
                    if (msg->reason == nGUIExt::BTN_START) {
                        return static_cast<u32>((msg->pSender->getOldPos() < msg->pSender->getCurrentPos()) ? 62 : 61);
                    } else {
                        return 61;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 cGUIPageList::evCtrlMovePage(cControl::Message* msg) {
    return 63;
}

u32 cGUIPageList::evCtrlMouseSelect(cControl::Message* msg) {
    u32 b2_3;
    if (mControlMgr == nullptr) {
        b2_3 = 0;
    } else {
        if (mListControlMgrId == 16) {
            b2_3 = 0;
        } else {
            if (mParentControlMgrId == 16) {
                b2_3 = 64;
            } else {
                s32 v1_0;
                cGUIControlMgr* v1_1;
                cControl* v1_3;
                if (mParentControlMgrId > 15u) {
                    v1_0 = 0;
                    v1_1 = mControlMgr;
                    v1_3 = nullptr;
                } else {
                    cControl* v0_1;
                    if (mControlMgr->mControl[mParentControlMgrId].mpScrollList != nullptr) {
                        v0_1 = mControlMgr->mControl[mParentControlMgrId].mpScrollList->getCtrl();
                    } else {
                        v0_1 = mControlMgr->mControl[mParentControlMgrId].mpCtrl;
                    }
                    if (v0_1 == nullptr) {
                        v1_0 = 0;
                        v1_1 = reinterpret_cast<cGUIControlMgr*>(v0_1);
                        v1_3 = nullptr;
                    } else {
                        v1_0 = v0_1->getCurrentPos();
                        v1_1 = reinterpret_cast<cGUIControlMgr*>(v0_1);
                        v1_3 = v0_1;
                    }
                }
                if (mMoveParentPos != v1_0) {
                    v1_3->setCurrentPos(mMoveParentPos, false);
                }
                b2_3 = 64;
            }
        }
    }
    return b2_3;
}

u32 cGUIPageList::evCtrlMouseDecide(cControl::Message* msg) {
    u32 event_id = 0;
    if (mControlMgr != nullptr && mListControlMgrId != 16) {
        if (mParentControlMgrId != 16) {
            cControl* const parent_control = mControlMgr->getControl(mParentControlMgrId);
            const s32 parent_pos_current = (parent_control != nullptr) ? parent_control->getCurrentPos() : 0;
            if (parent_pos_current != mMoveParentPos) {
                parent_control->setCurrentPos(mMoveParentPos, false);
            }
        }
        event_id = (mFlags & 4) ? 4 : 65;
    }
    return event_id;
}

__attribute__((weak)) bool cGUIPageList::evMoveParent(u32 eventId) {
    DDON_STUB("cGUIPageList::evMoveParent")
    return {};
}

bool cGUIPageList::evMoveCursor() {
    bool is_processed = false;
    if (mControlMgr != nullptr && mCursor != nullptr && mListControlMgrId != cGUIControlMgr::MGR_MAX) {
        const s32 cursor_pos = mControlMgr->getCurrentPos(mListControlMgrId);
        setDispItemIndex(cursor_pos);
        const f32 cursor_y = getCursorPosY(cursor_pos);
        mCursor->setPosTargetY(cursor_y, false);
        is_processed = true;
    }
    return is_processed;
}

bool cGUIPageList::evMoveCursorLoop() {
    bool is_processed = false;
    if (mControlMgr != nullptr && mCursor != nullptr && mListControlMgrId != cGUIControlMgr::MGR_MAX) {
        const s32 cursor_pos = mControlMgr->getCurrentPos(mListControlMgrId);
        setDispItemIndex(cursor_pos);
        const f32 cursor_y = getCursorPosY(cursor_pos);
        mCursor->setPosTargetY(cursor_y, true);
        is_processed = true;
    }
    return is_processed;
}

__attribute__((weak)) bool cGUIPageList::evMovePage() {
    DDON_STUB("cGUIPageList::evMovePage")
    return {};
}

s32 cGUIPageList::setItemIndex(s32 itemIndex) {
    // Approximate from the ELF
    const s32 item_num = getItemNum();
    if (item_num > 0) {
        mItemIndex = static_cast<s32>(((item_num - 1) < static_cast<int>((itemIndex <= -1) ? 0u : static_cast<unsigned int>(itemIndex))) ? static_cast<unsigned int>(item_num - 1) : ((itemIndex <= -1) ? 0u : static_cast<unsigned int>(itemIndex)));
        return mItemIndex;
    } else {
        mItemIndex = 0;
        return 0;
    }
}

s32 cGUIPageList::setDispItemIndex(s32 dispItemIndex) {
    const s32 page_index = getPageIndex();
    const s32 disp_item_num = getDispItemNum(page_index);
    const s32 disp_item_index =
        disp_item_num > 0 ? nDDOMath::clampValue(dispItemIndex, 0, disp_item_num - 1) : 0;
    mItemIndex = getPageItemNum() * page_index + disp_item_index;
    return disp_item_index;
}

inline cGUIPageList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIPageList::MyDTI cGUIPageList::DTI("cGUIPageList", &::cUIObject::DTI, 72ul, 0u, 1u);

MtObject* cGUIPageList::MyDTI::newInstance() const {
    return nullptr;
}

