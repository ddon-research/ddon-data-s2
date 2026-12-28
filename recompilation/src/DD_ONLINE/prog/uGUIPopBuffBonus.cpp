// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopBuffBonus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "Protocol/UserSession/S2C.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopBuffBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopBuffBonus::MyDTI uGUIPopBuffBonus::DTI("uGUIPopBuffBonus", &::uGUIBase::DTI, 2544ul, 0u, 0u);

MtObject* uGUIPopBuffBonus::MyDTI::newInstance() const {
    return new (16u) uGUIPopBuffBonus;
}

void* uGUIPopBuffBonus::operator new(size_t sz, u32 align) {
    return uGUIPopBuffBonus::getAllocator()->memAlloc(sz, align, uGUIPopBuffBonus::DTI.getID());
}

uGUIPopBuffBonus::uGUIPopBuffBonus() : uGUIBase(0u, false), mpGUIRes(nullptr) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopBuffBonus"), 0u, false);
}

uGUIPopBuffBonus::~uGUIPopBuffBonus() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPopBuffBonus::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BNSINFO_GUI"), 129u, 1419228881l))) == nullptr)) {
        return false;
    }
    loadGMD("RES_ID_PAWN_EXPEDITION_GMD", 0u);
    loadGMD("RES_ID_CLAN_SHOP_LINEUPS_GMD", 1u);
    return true;
}

void uGUIPopBuffBonus::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(10), true);
    setPlay(true);
    setPlayingFlow(getFlow(3), true);
    play(0.0f);
    applyCast(mMain.mpInstNull, getInstance(3, false));
    setInstNull(mMain.mpInstNull, true);
    cGUIUtility::setVisible(mMain.mpInstNull, false);
    mVar.mBaseSize = getVariableInitParamS32FromId(5);
    mVar.mOneLineOffset = getVariableInitParamS32FromId(6);
    setObjectMessageFromId(0x110, 0xb, "Special Bonus Buff", 0, false);
    for (u32 i = 0; i < stMain::item_num; i++) {
        stBonusItem& bonus = mMain.mItem[i];
        if (i == 0) {
            applyCast(bonus.mpInstNull, getInstance(0x135, false));
            applyCast(bonus.mpInstAnim, getInstance(0x130, false));
            cGUIUtility::setVisible(getInstance(0x138, false), false);
        } else {
            applyCast(bonus.mpInstNull, ManageDuplicateAuto(mMain.mItem[0].mpInstNull));
            if (bonus.mpInstNull != nullptr) {
                setInstanceExecuteTree(bonus.mpInstNull, true);
                applyCast(bonus.mpInstAnim, bonus.mpInstNull->getDuplicateInstanceFromId(0x130));
                cGUIUtility::setVisible(bonus.mpInstNull->getDuplicateInstanceFromId(0x138), false);
            }
        }
        applyCast(bonus.mpObjMsgBonus, getObjectFromId(bonus.mpInstAnim, 4));
        applyCast(bonus.mpObjMsgExp, getObjectFromId(bonus.mpInstAnim, 7));
        applyCast(bonus.mpObjPolyLine, getObjectFromId(bonus.mpInstAnim, 2));
    }
    mMain.mLineBasePos = cGUIUtility::getPosY(mMain.mItem[0].mpObjPolyLine);
    cGUIObjPolygon* pObjPolyMask = static_cast<cGUIObjPolygon*>(getObjectFromId(0x133, 3));
    mMain.mHeightMax = static_cast<s32>(cGUIUtility::getSize(pObjPolyMask).y);
    setupItem();
    setNextFunc(&uGUIPopBuffBonus::updateWait);
}

void uGUIPopBuffBonus::setupItem() {
    for (unsigned int i0_3 = 0;;) {
        cGUIInstNull* t0 = mMain.mItem[i0_3].mpInstNull;
        if (t0 != nullptr) {
            t0->setVisible(false);
        }
        cGUIObjMessage* t2 = mMain.mItem[i0_3].mpObjMsgBonus;
        setObjectMessage(static_cast<cGUIObject*>(t2), "", 0u, false);
        cGUIObjMessage* t4 = mMain.mItem[i0_3].mpObjMsgExp;
        setObjectMessage(static_cast<cGUIObject*>(t4), "", 0u, false);
        if (i0_3 != 5) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
    mMain.mHeight = 0;
    mMain.mTimer = 0.0f;
    sNetwork* t5 = sNetwork::getInstance();
    cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
    const nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES* pData = t6->getPawnExpeditionSallyInfoPacket();
    if (pData != nullptr) {
        const u32 t8 = pData->m_ActiveBuffLineupList.mLength;
        if (t8 != 0) {
            cGUIInstNull* t9 = mMain.mpInstNull;
            if (t9 != nullptr) {
                t9->setVisible(true);
            }
            u32 t10 = mMain.mCurrent;
            u32 v3_1 = t10;
            unsigned int i3_10 = 0;
            u32 v4_1;
            for (;;) {
                const u32 t11 = pData->m_ActiveBuffLineupList.mLength;
                if (v3_1 >= t11) {
                    v4_1 = v3_1;
                    break;
                } else {
                    MtObject* * t12 = pData->m_ActiveBuffLineupList.mpArray;
                    MtObject* t13 = t12[v3_1];
                    if (t13 == nullptr) {
                        v4_1 = v3_1;
                        break;
                    } else {
                        cGUIObjMessage* t14 = mMain.mItem[i3_10].mpObjMsgBonus;
                        sNetwork* t15 = sNetwork::getInstance();
                        cNetGameServer* t16 = static_cast<sNetworkExt*>(t15)->getGameServer();
                        const MtTypedArray<CDataCommonU32>& list = static_cast<const MtTypedArray<CDataCommonU32>&>(*t13);
                        const u32 t17 = list.::MtArray::mLength;
                        MT_CTSTR t18 = t16->getClanShopLineupName(t17);
                        setObjectMessage(static_cast<cGUIObject*>(t14), t18, 0u, false);
                        cGUIObjMessage* t21 = mMain.mItem[i3_10].mpObjMsgExp;
                        const u32 t22 = list.::MtArray::mLength;
                        rGUIMessage* t23 = mpGUIMsgs.elems[1];
                        MT_CTSTR t24 = cGUIUtility::GetMsgFromIndexName(t23, "CLAN_SHOP_LINEUP_ID_%d", t22);
                        setObjectMessage(static_cast<cGUIObject*>(t21), t24, 0u, false);
                        bool t0_ = setupBonusPos(mMain.mItem[i3_10]);
                        u32 t27 = mMain.mCurrent;
                        if (t0_) {
                            mMain.mCurrent = t27 + 1u;
                            if ((i3_10 + 1u) <= 5u) {
                                v3_1 = t27 + 1u;
                                i3_10 += 1u;
                            } else {
                                v4_1 = t27 + 1u;
                                break;
                            }
                        } else {
                            v4_1 = t27;
                            break;
                        }
                    }
                }
            }
            const u32 t28 = pData->m_ActiveBuffLineupList.mLength;
            if (v4_1 < t28) {
                mMain.mIsChangePage = true;
                sMain* t30 = sMain::getInstance();
                f32 t31 = t30->getFps();
                float t32 = 5.0f;
                mMain.mTimer = t31 * t32;
            } else {
                mMain.mCurrent = 0;
                bool t29 = mMain.mIsChangePage;
                if (t29) {
                    sMain* t30 = sMain::getInstance();
                    f32 t31 = t30->getFps();
                    float t32 = 5.0f;
                    mMain.mTimer = t31 * t32;
                }
            }
        }
    }
}

void uGUIPopBuffBonus::updateWait() {
    if (!mMain.mIsChangePage) {
        return;
    }
    mMain.mTimer = mMain.mTimer - mDeltaTime;
    if (0.0f >= mMain.mTimer) {
        setupItem();
    }
}

void uGUIPopBuffBonus::kill() {
    this->uGUIBase::kill();
}

bool uGUIPopBuffBonus::setupBonusPos(uGUIPopBuffBonus::stBonusItem& bonus) {
    const u32 line_num = cGUIUtility::getMsgLineNum(bonus.mpObjMsgExp);
    const s32 line_height = line_num * mVar.mOneLineOffset;
    const s32 height = mVar.mBaseSize + line_height;
    if (mMain.mHeight + height < mMain.mHeightMax) {
        cGUIUtility::setVisible(bonus.mpInstNull, true);
        cGUIUtility::setPosY(bonus.mpInstNull, mMain.mHeight);
        cGUIUtility::setPosY(bonus.mpObjPolyLine, mMain.mLineBasePos + line_height);
        mMain.mHeight += height;
        return true;
    }
    setObjectMessage(bonus.mpObjMsgBonus, "", 0, false);
    setObjectMessage(bonus.mpObjMsgExp, "", 0, false);
    return false;
}

const MtDTI& uGUIPopBuffBonus::getDTI() const {
    return uGUIPopBuffBonus::DTI;
}

