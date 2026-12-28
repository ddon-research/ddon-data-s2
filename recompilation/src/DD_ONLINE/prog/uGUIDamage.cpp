// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIDamage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtColor elf_DEFAULT_STAMINA_COLOR_25b1570 __asm__("_ZL21DEFAULT_STAMINA_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_ENEMY_DAMAGE_COLOR_25b154c __asm__("_ZL26DEFAULT_ENEMY_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_PARTY_DAMAGE_COLOR_25b1538 __asm__("_ZL26DEFAULT_PARTY_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_ENEMY_RECOVER_COLOR_25b1554 __asm__("_ZL27DEFAULT_ENEMY_RECOVER_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_PARTY_RECOVER_COLOR_25b1540 __asm__("_ZL27DEFAULT_PARTY_RECOVER_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_BAD_STATUS_END_COLOR_25b156c __asm__("_ZL28DEFAULT_BAD_STATUS_END_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_GOOD_STATUS_END_COLOR_25b1564 __asm__("_ZL29DEFAULT_GOOD_STATUS_END_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_BAD_STATUS_START_COLOR_25b1568 __asm__("_ZL30DEFAULT_BAD_STATUS_START_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_ENEMY_SLIP_DAMAGE_COLOR_25b1558 __asm__("_ZL31DEFAULT_ENEMY_SLIP_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_GOOD_STATUS_START_COLOR_25b1560 __asm__("_ZL31DEFAULT_GOOD_STATUS_START_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_PARTY_SLIP_DAMAGE_COLOR_25b1544 __asm__("_ZL31DEFAULT_PARTY_SLIP_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_ENEMY_FATAL_DAMAGE_COLOR_25b1550 __asm__("_ZL32DEFAULT_ENEMY_FATAL_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_ENEMY_SLIP_RECOVER_COLOR_25b155c __asm__("_ZL32DEFAULT_ENEMY_SLIP_RECOVER_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_PARTY_FATAL_DAMAGE_COLOR_25b153c __asm__("_ZL32DEFAULT_PARTY_FATAL_DAMAGE_COLOR") __attribute__((visibility("hidden")));
extern const MtColor elf_DEFAULT_PARTY_SLIP_RECOVER_COLOR_25b1548 __asm__("_ZL32DEFAULT_PARTY_SLIP_RECOVER_COLOR") __attribute__((visibility("hidden")));

static const f32 SlipValueOffsetYs[2] = {
    -0x1.ep+3f,
    0x1.68p+5f,
};

static const f32 NormalValueOffsetYs[2] = {
    -0x1.68p+5f,
    0x1.ep+3f,
};

static const MtColor DEFAULT_PARTY_DAMAGE_COLOR(0x001e1e6e);

static const MtColor DEFAULT_PARTY_FATAL_DAMAGE_COLOR(0x001e1e6e);

static const MtColor DEFAULT_PARTY_RECOVER_COLOR(0x00004619);

static const MtColor DEFAULT_PARTY_SLIP_DAMAGE_COLOR(0x001e1e6e);

static const MtColor DEFAULT_PARTY_SLIP_RECOVER_COLOR(0x00004619);

static const MtColor DEFAULT_ENEMY_DAMAGE_COLOR(0x000049ab);

static const MtColor DEFAULT_ENEMY_FATAL_DAMAGE_COLOR(0x000026d2);

static const MtColor DEFAULT_ENEMY_RECOVER_COLOR(0x0000ff00);

static const MtColor DEFAULT_ENEMY_SLIP_DAMAGE_COLOR(0x000000ff);

static const MtColor DEFAULT_ENEMY_SLIP_RECOVER_COLOR(0x0000ff00);

static const MtColor DEFAULT_GOOD_STATUS_START_COLOR(0x00004619);

static const MtColor DEFAULT_GOOD_STATUS_END_COLOR(0x001e1e6e);

static const MtColor DEFAULT_BAD_STATUS_START_COLOR(0x001e1e6e);

static const MtColor DEFAULT_BAD_STATUS_END_COLOR(0x00004619);

static const MtColor DEFAULT_STAMINA_COLOR(0x00007f00);

inline uGUIDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIDamage::MyDTI uGUIDamage::DTI("uGUIDamage", &::uGUIBase::DTI, 12560ul, 0u, 0u);

MtObject* uGUIDamage::MyDTI::newInstance() const {
    return new (16u) uGUIDamage;
}

void* uGUIDamage::operator new(size_t sz, u32 align) {
    return uGUIDamage::getAllocator()->memAlloc(sz, align, uGUIDamage::DTI.getID());
}

uGUIDamage::uGUIDamage() : uGUIBase(0u, false) {
    mpINST_Null_damege = nullptr;
    mpGUIRes = nullptr;
    for (u32 i = 0; i < NUMBER_INSTINFO_MAX; i++) {
        mInstInfos[i].init();
    }
    for (u32 i = 0; i < TYPE_NUMBER_NUM; i++) {
        mSlipInstInfos[i].init();
    }
    for (u32 i = 0; i < TEXT_INSTINFO_MAX; i++) {
        mTextInstInfos[i].init();
    }
    memset(mTextCoreInfos, 0, sizeof(mTextCoreInfos));
    mGenerateHead = 0u;
    mPriorityTop = 0u;
    mInstInfoIdx = 0u;
    mTextInstInfoIndex = 0u;
    mTextCoreInfoHead = 0u;
    mTextCoreInfoNum = 0u;
    mDispTime = 15.0f;
    mSlipDispTime = 90.0f;
    mFadeInTime = 7.5f;
    mFadeOutTime = 30.0f;
    mFatalDamageScale = 1.7f;
    mPartyDamageColor = ::elf_DEFAULT_PARTY_DAMAGE_COLOR_25b1538;
    mPartyFatalDamageColor = ::elf_DEFAULT_PARTY_FATAL_DAMAGE_COLOR_25b153c;
    mPartyRecoverColor = ::elf_DEFAULT_PARTY_RECOVER_COLOR_25b1540;
    mPartySlipDamageColor = ::elf_DEFAULT_PARTY_SLIP_DAMAGE_COLOR_25b1544;
    mPartySlipRecoverColor = ::elf_DEFAULT_PARTY_SLIP_RECOVER_COLOR_25b1548;
    mEnemyDamageColor = ::elf_DEFAULT_ENEMY_DAMAGE_COLOR_25b154c;
    mEnemyFatalDamageColor = ::elf_DEFAULT_ENEMY_FATAL_DAMAGE_COLOR_25b1550;
    mEnemyRecoverColor = ::elf_DEFAULT_ENEMY_RECOVER_COLOR_25b1554;
    mEnemySlipDamageColor = ::elf_DEFAULT_ENEMY_SLIP_DAMAGE_COLOR_25b1558;
    mEnemySlipRecoverColor = ::elf_DEFAULT_ENEMY_SLIP_RECOVER_COLOR_25b155c;
    mGoodStatusStartColor = ::elf_DEFAULT_GOOD_STATUS_START_COLOR_25b1560;
    mGoodStatusEndColor = ::elf_DEFAULT_GOOD_STATUS_END_COLOR_25b1564;
    mBadStatusStartColor = ::elf_DEFAULT_BAD_STATUS_START_COLOR_25b1568;
    mBadStatusEndColor = ::elf_DEFAULT_BAD_STATUS_END_COLOR_25b156c;
    mStaminaColor = ::elf_DEFAULT_STAMINA_COLOR_25b1570;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIDamage"), 0u, false);
}

uGUIDamage::~uGUIDamage() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIDamage::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DAMAGE_GUI"), 129u, 1427088956l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIDamage::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_LOW), true);
    setPlay(true);
    setFlowAndInit(3, false);
    getCastInstance(mpINST_Null_damege, 13);
    for (u32 i = 0; i < NUMBER_INSTINFO_MAX; ++i) {
        prepareInstInfo(mInstInfos[i]);
    }
    for (u32 i = 0; i < 2; ++i) {
        prepareInstInfo(mSlipInstInfos[i]);
    }
    for (u32 i = 0; i < TEXT_INSTINFO_MAX; ++i) {
        prepareInstInfo(mTextInstInfos[i]);
    }
    cGUIUtility::setVisible(mpINST_Null_damege, false);
    cGUIUtility::setExecute(mpINST_Null_damege, false);
    setNextFunc(&uGUIDamage::updateInit);
}

void uGUIDamage::prepareInstInfo(uGUIDamage::stInstInfo& instInfo) {
    if (instInfo.mpINST_Null_damege != nullptr) {
        return;
    }
    if (mpINST_Null_damege == nullptr) {
        return;
    }
    cGUIInstNull* inst_null_damage = static_cast<cGUIInstNull*>(ManageDuplicate(static_cast<cGUIInstance*>(mpINST_Null_damege), mpINST_Null_damege->getParent()));
    if (inst_null_damage == nullptr) {
        return;
    }
    instInfo.mpINST_Null_damege = inst_null_damage;
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(inst_null_damage), true);
    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
        cGUIInstance* t0 = inst_null_damage->getDuplicateInstanceFromId(2u);
        if (t0 != nullptr) {
            instInfo.mpINST_msg_damage = static_cast<cGUIInstAnimation*>(t0);
            instInfo.mpOBJ_msg_damage_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t0, 10u));
            instInfo.mpOBJ_msg_damage_m_damage = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 2u));
            t0->setVisible(false);
            t0->setExecute(false);
        }
        if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
            cGUIInstance* t2 = inst_null_damage->getDuplicateInstanceFromId(6u);
            if (t2 != nullptr) {
                instInfo.mpINST_msg_system = static_cast<cGUIInstAnimation*>(t2);
                instInfo.mpOBJ_msg_system_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t2, 4u));
                instInfo.mpOBJ_msg_system_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t2, 2u));
                t2->setVisible(false);
                t2->setExecute(false);
            }
            if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                cGUIInstance* t4 = inst_null_damage->getDuplicateInstanceFromId(8u);
                if (t4 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t4);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t4->setVisible(false);
                    t4->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            } else {
                cGUIInstance* t5 = inst_null_damage->getInstanceFromId(8u);
                if (t5 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t5);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t5->setVisible(false);
                    t5->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            }
        } else {
            cGUIInstance* t3 = inst_null_damage->getInstanceFromId(6u);
            if (t3 != nullptr) {
                instInfo.mpINST_msg_system = static_cast<cGUIInstAnimation*>(t3);
                instInfo.mpOBJ_msg_system_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t3, 4u));
                instInfo.mpOBJ_msg_system_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 2u));
                t3->setVisible(false);
                t3->setExecute(false);
            }
            if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                cGUIInstance* t4 = inst_null_damage->getDuplicateInstanceFromId(8u);
                if (t4 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t4);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t4->setVisible(false);
                    t4->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            } else {
                cGUIInstance* t5 = inst_null_damage->getInstanceFromId(8u);
                if (t5 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t5);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t5->setVisible(false);
                    t5->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            }
        }
    } else {
        cGUIInstance* t1 = inst_null_damage->getInstanceFromId(2u);
        if (t1 != nullptr) {
            instInfo.mpINST_msg_damage = static_cast<cGUIInstAnimation*>(t1);
            instInfo.mpOBJ_msg_damage_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t1, 10u));
            instInfo.mpOBJ_msg_damage_m_damage = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 2u));
            t1->setVisible(false);
            t1->setExecute(false);
        }
        if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
            cGUIInstance* t2 = inst_null_damage->getDuplicateInstanceFromId(6u);
            if (t2 != nullptr) {
                instInfo.mpINST_msg_system = static_cast<cGUIInstAnimation*>(t2);
                instInfo.mpOBJ_msg_system_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t2, 4u));
                instInfo.mpOBJ_msg_system_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t2, 2u));
                t2->setVisible(false);
                t2->setExecute(false);
            }
            if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                cGUIInstance* t4 = inst_null_damage->getDuplicateInstanceFromId(8u);
                if (t4 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t4);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t4->setVisible(false);
                    t4->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            } else {
                cGUIInstance* t5 = inst_null_damage->getInstanceFromId(8u);
                if (t5 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t5);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t5->setVisible(false);
                    t5->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            }
        } else {
            cGUIInstance* t3 = inst_null_damage->getInstanceFromId(6u);
            if (t3 != nullptr) {
                instInfo.mpINST_msg_system = static_cast<cGUIInstAnimation*>(t3);
                instInfo.mpOBJ_msg_system_ColorAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(t3, 4u));
                instInfo.mpOBJ_msg_system_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 2u));
                t3->setVisible(false);
                t3->setExecute(false);
            }
            if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                cGUIInstance* t4 = inst_null_damage->getDuplicateInstanceFromId(8u);
                if (t4 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t4);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t4->setVisible(false);
                    t4->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            } else {
                cGUIInstance* t5 = inst_null_damage->getInstanceFromId(8u);
                if (t5 != nullptr) {
                    instInfo.mpINST_Null_status = static_cast<cGUIInstNull*>(t5);
                    if (inst_null_damage->mDuplicateId != 0xFFFFFFFFu) {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getDuplicateInstanceFromId(7u));
                    } else {
                        instInfo.mpINST_fix_status = static_cast<cGUIInstAnimation*>(inst_null_damage->getInstanceFromId(7u));
                    }
                    t5->setVisible(false);
                    t5->setExecute(false);
                }
                inst_null_damage->setVisible(false);
                inst_null_damage->setExecute(false);
            }
        }
    }
}

void uGUIDamage::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDamage::updateWait);
}

void uGUIDamage::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIDamage::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (unsigned int i0_0 = 0;;) {
        if (mInstInfos[i0_0].mEnable) {
            mInstInfos[i0_0].mPos.x = offset.x + mInstInfos[i0_0].mPos.x;
            mInstInfos[i0_0].mPos.y = offset.y + mInstInfos[i0_0].mPos.y;
            mInstInfos[i0_0].mPos.z = offset.z + mInstInfos[i0_0].mPos.z;
        }
        if (i0_0 != 31) {
            i0_0 = i0_0 + 1u;
        } else {
            break;
        }
    }
    if (mSlipInstInfos[0].mEnable) {
        mSlipInstInfos[0].mPos.x = offset.x + mSlipInstInfos[0].mPos.x;
        mSlipInstInfos[0].mPos.y = offset.y + mSlipInstInfos[0].mPos.y;
        mSlipInstInfos[0].mPos.z = offset.z + mSlipInstInfos[0].mPos.z;
    }
    if (mSlipInstInfos[1].mEnable) {
        mSlipInstInfos[1].mPos.x = offset.x + mSlipInstInfos[1].mPos.x;
        mSlipInstInfos[1].mPos.y = offset.y + mSlipInstInfos[1].mPos.y;
        mSlipInstInfos[1].mPos.z = offset.z + mSlipInstInfos[1].mPos.z;
    }
    if (mTextInstInfos[0].mEnable) {
        mTextInstInfos[0].mPos.x = offset.x + mTextInstInfos[0].mPos.x;
        mTextInstInfos[0].mPos.y = offset.y + mTextInstInfos[0].mPos.y;
        mTextInstInfos[0].mPos.z = offset.z + mTextInstInfos[0].mPos.z;
    }
    if (mTextInstInfos[1].mEnable) {
        mTextInstInfos[1].mPos.x = offset.x + mTextInstInfos[1].mPos.x;
        mTextInstInfos[1].mPos.y = offset.y + mTextInstInfos[1].mPos.y;
        mTextInstInfos[1].mPos.z = offset.z + mTextInstInfos[1].mPos.z;
    }
    if (mTextInstInfos[2].mEnable) {
        mTextInstInfos[2].mPos.x = offset.x + mTextInstInfos[2].mPos.x;
        mTextInstInfos[2].mPos.y = offset.y + mTextInstInfos[2].mPos.y;
        mTextInstInfos[2].mPos.z = offset.z + mTextInstInfos[2].mPos.z;
    }
    if (mTextInstInfos[3].mEnable) {
        mTextInstInfos[3].mPos.x = offset.x + mTextInstInfos[3].mPos.x;
        mTextInstInfos[3].mPos.y = offset.y + mTextInstInfos[3].mPos.y;
        mTextInstInfos[3].mPos.z = offset.z + mTextInstInfos[3].mPos.z;
    }
}

bool uGUIDamage::fixCameraRelatedScreenPos() {
    for (u32 i = 0; i < 32; i++) {
        uGUIDamage::stInstInfo& inst_info = mInstInfos[i];
        if (inst_info.mEnable) {
            inst_info.updatePos();
        }
    }
    for (u32 i = 0; i < 2; i++) {
        uGUIDamage::stInstInfo& inst_info = mSlipInstInfos[i];
        if (inst_info.mEnable) {
            inst_info.updatePos();
        }
    }
    for (u32 i = 0; i < 4; i++) {
        uGUIDamage::stInstInfo& inst_info = mTextInstInfos[i];
        if (inst_info.mEnable) {
            inst_info.updatePos();
        }
    }
    return true;
}

void uGUIDamage::stInstInfo::updatePos() {
    bool is_visible = false;
    if ((mFlags & (FLAG_ENEMY | FLAG_PARTY_MEMBER)) == 0) {
        uPlayer* const player = sPlayerManager::getInstance()->getMyPlayer();
        if (player != nullptr) {
            MtVector3 pos = player->getWorldPos();
            const s32 joint_no = 2;
            uModel::Joint* const joint = player->getJointFromNo(joint_no);
            if (joint != nullptr) {
                pos.y = joint->getWorldPos().y;
            }
            mPos = pos;
        }
    }
    MtVector4 screen_pos = nGUI::getScreenPos(mPos, sCamera::VIEWPORT_0, nullptr);
    if (screen_pos.z >= 0.0f) {
        screen_pos.x += mPosOfs.x;
        screen_pos.y += mPosOfs.y + mPosMoveY;
        screen_pos.z = 0.0f;
        cGUIUtility::setPos(mpINST_msg, screen_pos);
        const f32 msg_width = mpOBJ_msg_m_txt != nullptr ? mpOBJ_msg_m_txt->getMessageWidth() * 0.5f : 0.0f;
        screen_pos.x -= msg_width * mpINST_Null_status->getScaleX();
        is_visible = true;
        cGUIUtility::setPos(mpINST_Null_status, screen_pos);
    }
    cGUIUtility::setVisible(mpINST_Null_damege, is_visible);
}

void uGUIDamage::adjustScale() {
    f32 fScaleRate;
    fScaleRate = getScaleForDefaultResolution(1.0f);
    if (fScaleRate != 1.0f) {
        for (u32 i = 0; i < 32; i++) {
            uGUIDamage::stInstInfo & inst_info = mInstInfos[i];
            if (inst_info.mEnable) {
                setInstanceScale(inst_info.mpINST_msg, fScaleRate * inst_info.mDamageScale);
                setInstanceScale(inst_info.mpINST_Null_status, fScaleRate * inst_info.mDamageScale);
            }
        }
        for (u32 i = 0; i < 2; i++) {
            uGUIDamage::stInstInfo & inst_info = mSlipInstInfos[i];
            if (inst_info.mEnable) {
                setInstanceScale(inst_info.mpINST_msg, fScaleRate * inst_info.mDamageScale);
                setInstanceScale(inst_info.mpINST_Null_status, fScaleRate * inst_info.mDamageScale);
            }
        }
        for (u32 i = 0; i < 4; i++) {
            uGUIDamage::stInstInfo & inst_info = mTextInstInfos[i];
            if (inst_info.mEnable) {
                setInstanceScale(inst_info.mpINST_msg, fScaleRate * inst_info.mDamageScale);
                setInstanceScale(inst_info.mpINST_Null_status, fScaleRate * inst_info.mDamageScale);
            }
        }
    }
}

void uGUIDamage::updateWait() {
    mPriorityTop = 0;
    const f32 delta_time = getDeltaTime();
    for (u32 i = 0; i < NUMBER_INSTINFO_MAX; i++) {
        stInstInfo& inst_info = mInstInfos[i];
        inst_info.update(*this, mDispTime, mFadeInTime, mFadeOutTime, delta_time);
        if (inst_info.mEnable && inst_info.mpINST_msg != nullptr) {
            const u32 inst_priority = inst_info.mpINST_msg->getPriority();
            if (mPriorityTop != 0 && inst_priority > mPriorityTop) {
                mPriorityTop = inst_priority;
            }
        }
    }
    for (u32 i = 0; i < 2; i++) {
        mSlipInstInfos[i].update(*this, mSlipDispTime, mFadeInTime, mFadeOutTime, delta_time);
    }
    updateTextInstInfo(delta_time);
}

void uGUIDamage::stInstInfo::update(uGUIDamage& guiDamage, f32 dispTime, f32 fadeInTime, f32 fadeOutTime, f32 deltaTime) {
    if (!mEnable) {
        return;
    }
    switch (mStep) {
    case STEP_FADEIN: {
        MtVector4 t1(1.0f, 1.0f, 1.0f, 1.0f);
        f32 t2 = mElapsedTime + deltaTime;
        if (t2 >= fadeInTime) {
            mStep = STEP_DISP;
        } else {
            t1.w = t2 / fadeInTime;
        }
        mElapsedTime = t2;
        if (mpOBJ_msg_ColorAdjust) {
            mpOBJ_msg_ColorAdjust->setColorScale(t1);
        }
        if (mpINST_Null_status) {
            mpINST_Null_status->setColorScale(t1);
        }
        break;
    }
    case STEP_DISP: {
        f32 t3 = mElapsedTime + deltaTime;
        if (t3 >= fadeInTime + dispTime) {
            mStep = STEP_FADEOUT;
        }
        mElapsedTime = t3;
        break;
    }
    case STEP_FADEOUT:
        updateFadeOut(guiDamage, fadeInTime, dispTime, fadeOutTime, deltaTime);
        break;
    default:
        break;
    }
    if (mType != 0) {
        if (mType >= 2) {
            mPosMoveY = mElapsedTime * 96.0f / (dispTime + fadeInTime + fadeOutTime) + 75.0f;
        }
    } else if (!(mFlags & 0x25)) {
        mPosMoveY = mElapsedTime * -32.0f / (dispTime + fadeInTime + fadeOutTime);
    }
}

void uGUIDamage::updateTextInstInfo(f32 deltaTime) {
    stInstInfo& inst_info = mTextInstInfos[mTextInstInfoIndex];
    if (inst_info.mEnable) {
        if (inst_info.mPosMoveY >= 99.0f) {
            mTextInstInfoIndex = (mTextInstInfoIndex + 1) % TEXT_INSTINFO_MAX;
        }
    } else {
        CoreInfo core_info;
        if (popTextCoreInfo(core_info)) {
            initInstInfo(inst_info, core_info.mType, core_info.mValue, core_info.mRate, core_info.mFlags);
        }
    }
    for (u32 i = 0; i < TEXT_INSTINFO_MAX; i++) {
        mTextInstInfos[i].update(*this, mDispTime, mFadeInTime, mFadeOutTime, deltaTime);
    }
}

void uGUIDamage::generateInstance(u8 uType, s32 sValue, f32 fRate, u32 uFlags, const MtVector3* vPos) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    if (uType <= 1) {
        if ((uFlags & 4u) != 0) {
            if (mSlipInstInfos[uType].mEnable) {
                if (sValue != 0) {
                    reapplyInstInfo(mSlipInstInfos[uType], static_cast<s32>(mSlipInstInfos[uType].mValue + ((sValue <= 0) ? static_cast<unsigned int>(-sValue) : static_cast<unsigned int>(sValue))));
                }
            } else {
                initInstInfo(mSlipInstInfos[uType], uType, sValue, fRate, uFlags);
                mSlipInstInfos[uType].mPosOfs.y = SlipValueOffsetYs[uType];
            }
            if ((uFlags & 33u) != 0) {
                if (vPos != nullptr) {
                    mSlipInstInfos[uType].mPos.x = vPos->x;
                    mSlipInstInfos[uType].mPos.y = vPos->y;
                    mSlipInstInfos[uType].mPos.z = vPos->z;
                    mSlipInstInfos[uType].mPos.pad_ = 0.0f;
                }
            }
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        } else {
            u32 t0 = mGenerateHead;
            if (t0 <= 31u) {
                initInstInfo(mInstInfos[t0], uType, sValue, fRate, uFlags);
                if ((uFlags & 33u) != 0) {
                    if (vPos != nullptr) {
                        mInstInfos[t0].mPos.x = vPos->x;
                        mInstInfos[t0].mPos.y = vPos->y;
                        mInstInfos[t0].mPos.z = vPos->z;
                        mInstInfos[t0].mPos.pad_ = 0.0f;
                    }
                    mGenerateHead = (mGenerateHead + 1u) & 31u;
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                } else {
                    mInstInfos[t0].mPosOfs.y = NormalValueOffsetYs[uType];
                    u32 t1 = MtRandom::instance.nrand();
                    mInstInfos[t0].mPosOfs.x = -32.0f + (64.0f * (2.3283064e-10f * static_cast<float>(t1)));
                    mGenerateHead = (mGenerateHead + 1u) & 31u;
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (uType <= 4) {
            pushTextCoreInfo(uType, sValue, fRate, uFlags);
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void uGUIDamage::reapplyInstInfo(uGUIDamage::stInstInfo& instInfo, s32 sValue) {
    instInfo.mValue = sValue;
    instInfo.updateValue();
    switch (instInfo.mStep) {
    case stInstInfo::STEP_DISP: {
        instInfo.mElapsedTime = 0.0f;
        break;
    }
    case stInstInfo::STEP_FADEOUT: {
        instInfo.mElapsedTime = 0.0f;
        cGUIObjColorAdjust* const obj_msg_coloradjust = instInfo.mpOBJ_msg_ColorAdjust;
        if (obj_msg_coloradjust != nullptr) {
            obj_msg_coloradjust->setColorScale(MtVector4(1.0f));
        }
        break;
    }
    default:
        break;
    }
    instInfo.setSequence(static_cast<u16>(instInfo.mFlags));
    instInfo.setColor(getFontColor(instInfo.mType, static_cast<u16>(instInfo.mFlags), instInfo.mValue));
}

__attribute__((weak)) void uGUIDamage::initInstInfo(uGUIDamage::stInstInfo& instInfo, u8 uType, s32 sValue, f32 fRate, u32 uFlags) {
    DDON_STUB("uGUIDamage::initInstInfo")
    /* stub */
}

void uGUIDamage::pushTextCoreInfo(u8 uType, s32 sValue, f32 fRate, u32 uFlags) {
    if (mTextCoreInfoNum >= TEXT_CORE_INFO_NUM) {
        return;
    }
    bool is_valid = false;
    u8 wait_frame = 0;
    switch (uType) {
        case TYPE_OCD_START:
        case TYPE_OCD_END:
            is_valid = cGUIUtility::IsValidOcdId(sValue);
            if (uType == TYPE_OCD_START) {
                s32 prev_ocd_id = 0;
                switch (sValue) {
                    case 0x101c:
                        prev_ocd_id = 0x101b;
                        break;
                    case 0x101d:
                        prev_ocd_id = 0x101c;
                        break;
                    case 0x101e:
                        prev_ocd_id = 0x101d;
                        break;
                }
                if (prev_ocd_id != 0) {
                    for (u32 i = 0; i < mTextCoreInfoNum; i++) {
                        const u32 index = (mTextCoreInfoHead + i) % TEXT_CORE_INFO_NUM;
                        CoreInfo& core_info = mTextCoreInfos[index];
                        if (core_info.mType == TYPE_OCD_END && core_info.mValue == prev_ocd_id) {
                            if (is_valid) {
                                core_info.mEnable = true;
                                core_info.mWaitFrame = 0;
                                core_info.mType = TYPE_OCD_START;
                                core_info.mValue = sValue;
                                core_info.mFlags = uFlags;
                                core_info.mRate = fRate;
                                return;
                            }
                            mTextCoreInfoNum--;
                            for (u32 j = i; j < mTextCoreInfoNum; j++) {
                                const u32 dst_i = (mTextCoreInfoHead + j) % TEXT_CORE_INFO_NUM;
                                const u32 src_i = (mTextCoreInfoHead + j + 1) % TEXT_CORE_INFO_NUM;
                                mTextCoreInfos[dst_i] = mTextCoreInfos[src_i];
                            }
                            break;
                        }
                    }
                }
            } else {
                switch (sValue) {
                    case 0x101b:
                    case 0x101c:
                    case 0x101d:
                        wait_frame = 2;
                        break;
                }
            }
            break;
        case TYPE_STAMINA:
            is_valid = true;
            break;
    }
    if (is_valid) {
        const u32 core_info_index = (mTextCoreInfoHead + mTextCoreInfoNum) % TEXT_CORE_INFO_NUM;
        CoreInfo& core_info = mTextCoreInfos[core_info_index];
        core_info.mEnable = true;
        core_info.mWaitFrame = wait_frame;
        core_info.mType = uType;
        core_info.mValue = sValue;
        core_info.mFlags = uFlags;
        core_info.mRate = fRate;
        mTextCoreInfoNum++;
    }
}

MtColor uGUIDamage::getFontColor(u8 uType, u16 uFlags, s32 sValue) const {
    MtColor ambient_color(255, 255, 255, 0);
    if (uType == 0 || uType == 1) {
        if (uFlags & FLAG_SLIP) {
            const MtColor slip_colors[2][2] = {
                {mPartySlipDamageColor, mPartySlipRecoverColor},
                {mEnemySlipDamageColor, mEnemySlipRecoverColor},
            };
            const u32 index = uFlags & FLAG_ENEMY;
            ambient_color = slip_colors[index][uType];
        } else {
            const MtColor colors[4][2] = {
                {mPartyDamageColor, mPartyRecoverColor},
                {mEnemyDamageColor, mEnemyRecoverColor},
                {mPartyFatalDamageColor, mPartyRecoverColor},
                {mEnemyFatalDamageColor, mEnemyRecoverColor},
            };
            const u32 index = uFlags & (FLAG_ENEMY | FLAG_FATAL);
            ambient_color = colors[index][uType];
        }
    } else {
        switch (uType) {
        case 2:
        case 3:
            if (sValue == nObjCondition::OCD_HUMAN_GOLD_STONE_BUFF || (nObjCondition::OCD_GOOD_TYPE_INIT <= sValue && sValue < nObjCondition::OCD_GOOD_TYPE_END)) {
                ambient_color = uType == 2 ? mGoodStatusStartColor : mGoodStatusEndColor;
            } else if (sValue == nObjCondition::OCD_HUMAN_WEAKENING || (nObjCondition::OCD_BAD_TYPE_INIT <= sValue && sValue < nObjCondition::OCD_BAD_TYPE_END)) {
                ambient_color = uType == 2 ? mBadStatusStartColor : mBadStatusEndColor;
            }
            break;
        case 4:
            ambient_color = mStaminaColor;
            break;
        }
    }
    return ambient_color;
}

__attribute__((weak)) void uGUIDamage::stInstInfo::updateValue() {
    DDON_STUB("uGUIDamage::stInstInfo::updateValue")
    /* stub */
}

void uGUIDamage::stInstInfo::updateFadeOut(uGUIDamage& guiDamage, f32 fadeInTime, f32 dispTime, f32 fadeOutTime, f32 deltaTime) {
    MtVector4 color_scale(1.0f);
    const f32 max_time = fadeInTime + dispTime + fadeOutTime;
    const f32 elapsed_time = mElapsedTime + deltaTime;
    if (elapsed_time >= max_time) {
        mEnable = false;
        mStep = STEP_INVALID;
        mElapsedTime = max_time;
        if (mpOBJ_msg_damage_m_damage != nullptr) {
            mpOBJ_msg_damage_m_damage->setMessage(nullptr);
        }
        if (mpOBJ_msg_system_m_txt != nullptr) {
            mpOBJ_msg_system_m_txt->setMessage(nullptr);
        }
        cGUIUtility::setVisible(mpINST_msg, false);
        cGUIUtility::setExecute(mpINST_msg, false);
        cGUIUtility::setVisible(mpINST_Null_damege, false);
        cGUIUtility::setExecute(mpINST_Null_damege, false);
        color_scale.w = 0.0f;
    } else {
        mElapsedTime = elapsed_time;
        color_scale.w = (max_time - elapsed_time) / fadeOutTime;
    }
    setColorScale(color_scale);
}

const MtDTI& uGUIDamage::getDTI() const {
    return uGUIDamage::DTI;
}

