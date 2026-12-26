// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "nMenuKeyConfig.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cKeyCustom.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nGUIKeyConfig.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rKeyConfigTextTable.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 nMenuKeyConfig::CategoryListItems::getItemNum() const {
    return 3;
}

MT_CTSTR nMenuKeyConfig::CategoryListItems::getName(u32 itemIndex) const {
    if (itemIndex < getItemNum()) {
        if (mBaseKeyCustomManagers != nullptr) {
            if (itemIndex <= 2u) {
                if (mBaseKeyCustomManagers->mKeyCustomManagers[itemIndex] != nullptr) {
                    return mBaseKeyCustomManagers->mKeyCustomManagers[itemIndex]->mUserName.::MtString::ptr();
                }
            }
            return "";
        } else {
            return ::sInputManager::getInstance()->mCommonKeyCustomManager[itemIndex].mUserName.ptr();
        }
    } else {
        return "";
    }
}

nGUIKeyConfig::CATEGORY_STATE nMenuKeyConfig::CategoryListItems::getState(u32 itemIndex) const {
    if (itemIndex < getItemNum()) {
        if (itemIndex <= 2u) {
            if (mKeyCustomManagers.mKeyCustomManagers[itemIndex] != nullptr) {
                if (!mKeyCustomManagers.mKeyCustomManagers[itemIndex]->::cKeyCustomManager::isExistOverlap()) {
                    if (mKeyCustomManagers.mKeyCustomManagers[itemIndex] != nullptr) {
                        return static_cast<nGUIKeyConfig::CATEGORY_STATE>(!::sInputManager::getInstance()->editCompare(*mKeyCustomManagers.mKeyCustomManagers[itemIndex], itemIndex, false));
                    } else {
                        return ::nGUIKeyConfig::CATEGORY_STATE_NONE;
                    }
                } else {
                    return ::nGUIKeyConfig::CATEGORY_STATE_OVERLAPPED;
                }
            } else {
                return ::nGUIKeyConfig::CATEGORY_STATE_NONE;
            }
        } else {
            return ::nGUIKeyConfig::CATEGORY_STATE_NONE;
        }
    } else {
        return ::nGUIKeyConfig::CATEGORY_STATE_NONE;
    }
}

nMenuKeyConfig::KeyCustomManagers::KeyCustomManagers() {
    mKeyCustomManagers[2] = nullptr;
    mKeyCustomManagers[1] = nullptr;
    mKeyCustomManagers[0] = nullptr;
}

nMenuKeyConfig::KeyCustomManagers::~KeyCustomManagers() {
    if (mKeyCustomManagers[0] != nullptr) {
        delete mKeyCustomManagers[0];
        mKeyCustomManagers[0] = nullptr;
    }
    if (mKeyCustomManagers[1] != nullptr) {
        delete mKeyCustomManagers[1];
        mKeyCustomManagers[1] = nullptr;
    }
    if (mKeyCustomManagers[2] == nullptr) {
        return;
    }
    delete mKeyCustomManagers[2];
    mKeyCustomManagers[2] = nullptr;
}

void nMenuKeyConfig::KeyCustomManagers::init() {
    for (u32 i = 0; i < sizeof(mKeyCustomManagers) / sizeof(mKeyCustomManagers[0]); ++i) {
        cKeyCustomManager* const new_key_custom_manager = new (16u) cKeyCustomManager;
        if (new_key_custom_manager != nullptr) {
            mKeyCustomManagers[i] = new_key_custom_manager;
            ::sInputManager::getInstance()->editCancel(*new_key_custom_manager, i);
            new_key_custom_manager->checkOverlap();
        }
    }
}

void nMenuKeyConfig::KeyCustomManagers::init(const nMenuKeyConfig::KeyCustomManagers& source) {
    for (u32 i = 0; i < 3; ++i) {
        cKeyCustomManager* const new_key_custom_manager = new (16u) cKeyCustomManager();
        if (new_key_custom_manager != nullptr) {
            mKeyCustomManagers[i] = new_key_custom_manager;
            cKeyCustomManager* const key_custom_manager = source.mKeyCustomManagers[i];
            if (key_custom_manager != nullptr) {
                *new_key_custom_manager = *key_custom_manager;
                new_key_custom_manager->checkOverlap();
            }
        }
    }
}

void nMenuKeyConfig::KeyCustomManagers::release() {
    if (mKeyCustomManagers[0] != nullptr) {
        delete mKeyCustomManagers[0];
        mKeyCustomManagers[0] = nullptr;
    }
    if (mKeyCustomManagers[1] != nullptr) {
        delete mKeyCustomManagers[1];
        mKeyCustomManagers[1] = nullptr;
    }
    if (mKeyCustomManagers[2] == nullptr) {
        return;
    }
    delete mKeyCustomManagers[2];
    mKeyCustomManagers[2] = nullptr;
}

void nMenuKeyConfig::KeyCustomManagers::apply(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers& source, u32 sourceCategoryNo) {
    cKeyCustomManager* const key_custom_manager = getManager(categoryNo);
    cKeyCustomManager* const other_key_custom_manager = source.getManager(sourceCategoryNo);
    if (other_key_custom_manager == nullptr) {
        return;
    }
    if (key_custom_manager == nullptr) {
        return;
    }
    if (key_custom_manager == other_key_custom_manager) {
        return;
    }
    *key_custom_manager = *other_key_custom_manager;
    key_custom_manager->checkOverlap();
}

void nMenuKeyConfig::KeyCustomManagers::apply(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers& source) {
    if (categoryNo <= 2u) {
        cKeyCustomManager* const other_key_custom_manager = source.mKeyCustomManagers[categoryNo];
        if (other_key_custom_manager != nullptr) {
            cKeyCustomManager* const key_custom_manager = mKeyCustomManagers[categoryNo];
            if (key_custom_manager != nullptr) {
                if (other_key_custom_manager != key_custom_manager) {
                    *key_custom_manager = *other_key_custom_manager;
                    key_custom_manager->checkOverlap();
                }
            }
        }
    }
}

bool nMenuKeyConfig::KeyCustomManagers::isExistChange(bool isCheckName) const {
    u32 category_no = 0;
    do {
        if (mKeyCustomManagers[category_no] != nullptr) {
            if (!::sInputManager::getInstance()->editCompare(*mKeyCustomManagers[category_no], category_no, isCheckName)) {
                return true;
            }
        }
        category_no += 1u;
    } while (category_no <= 2u);
    return false;
}

bool nMenuKeyConfig::KeyCustomManagers::isExistChange(u32 categoryNo, bool isCheckName) const {
    if (categoryNo <= 2u) {
        if (mKeyCustomManagers[categoryNo] != nullptr) {
            return !::sInputManager::getInstance()->editCompare(*mKeyCustomManagers[categoryNo], categoryNo, isCheckName);
        }
    }
    return false;
}

bool nMenuKeyConfig::KeyCustomManagers::isExistChange(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers* source, bool isCheckName) const {
    if (source != nullptr) {
        if (categoryNo <= 2u) {
            if (source->mKeyCustomManagers[categoryNo] != nullptr) {
                if (mKeyCustomManagers[categoryNo] != nullptr) {
                    if (source->mKeyCustomManagers[categoryNo] != mKeyCustomManagers[categoryNo]) {
                        return !mKeyCustomManagers[categoryNo]->::cKeyCustomManager::isEqual(*source->mKeyCustomManagers[categoryNo], isCheckName);
                    }
                }
            }
        }
    } else {
        if (categoryNo <= 2u) {
            if (mKeyCustomManagers[categoryNo] != nullptr) {
                return !::sInputManager::getInstance()->editCompare(*mKeyCustomManagers[categoryNo], categoryNo, isCheckName);
            }
        }
    }
    return false;
}

bool nMenuKeyConfig::KeyCustomManagers::isExistOverlap() const {
    u32 category_no = 0;
    do {
        if (mKeyCustomManagers[category_no] != nullptr) {
            if (mKeyCustomManagers[category_no]->::cKeyCustomManager::isExistOverlap()) {
                return true;
            }
        }
        category_no += 1u;
    } while (category_no <= 2u);
    return false;
}

bool nMenuKeyConfig::KeyCustomManagers::isExistOverlap(u32 categoryNo) const {
    if (categoryNo <= 2u) {
        if (mKeyCustomManagers[categoryNo] != nullptr) {
            return mKeyCustomManagers[categoryNo]->::cKeyCustomManager::isExistOverlap();
        }
    }
    return false;
}

void nMenuKeyConfig::KeyCustomManagers::setBlank(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom) {
    if (categoryNo <= 2u) {
        cKeyCustomManager* const key_custom_manager = mKeyCustomManagers[categoryNo];
        if (key_custom_manager != nullptr) {
            cKeyCustom* const key_custom_data = static_cast<cKeyCustom*>(key_custom_manager->mCustomArray.mpArray[keyCustom]);
            if (key_custom_data != nullptr) {
                key_custom_data->setKbmBlank();
                key_custom_manager->checkOverlap();
            }
        }
    }
}

void nMenuKeyConfig::KeyCustomManagers::restore(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom) {
    if (categoryNo <= 2u) {
        cKeyCustomManager* const key_custom_manager = mKeyCustomManagers[categoryNo];
        if (key_custom_manager != nullptr) {
            ::sInputManager::getInstance()->editCancel(*key_custom_manager, categoryNo, keyCustom);
            key_custom_manager->checkOverlap();
        }
    }
}

void nMenuKeyConfig::KeyCustomManagers::setDefault(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom) {
    if (categoryNo <= 2u) {
        cKeyCustomManager* const key_custom_manager = mKeyCustomManagers[categoryNo];
        if (key_custom_manager != nullptr) {
            ::sInputManager::getInstance()->editDefault(*key_custom_manager, keyCustom);
            key_custom_manager->checkOverlap();
        }
    }
}

cKeyCustomManager* nMenuKeyConfig::KeyCustomManagers::getManager(u32 categoryNo) const {
    if (categoryNo <= 2u) {
        return mKeyCustomManagers[categoryNo];
    } else {
        return nullptr;
    }
}

MT_CTSTR nMenuKeyConfig::KeyCustomManagers::getName(u32 categoryNo) const {
    if (categoryNo <= 2u) {
        if (mKeyCustomManagers[categoryNo] != nullptr) {
            return mKeyCustomManagers[categoryNo]->mUserName.::MtString::ptr();
        }
    }
    return "";
}

void nMenuKeyConfig::KeyCustomManagers::setName(u32 categoryNo, MT_CTSTR name) {
    cKeyCustomManager* key_custom_manager = getManager(categoryNo);
    if (key_custom_manager != nullptr) {
        key_custom_manager->setUserName(name);
    }
}

MT_CTSTR nMenuKeyConfig::KeyListItems::getGroupName(s32 groupId) const {
    if (mResMsgGroup != nullptr) {
        if (static_cast<unsigned int>(groupId) <= 3) {
            return static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgFromIdxInfo(mResMsgGroup, static_cast<u32>(groupId));
        }
    }
    return "";
}

u32 nMenuKeyConfig::KeyListItems::getItemNum(u32 categoryListIndex) const {
    if (mResTextTable != nullptr) {
        return mResTextTable->mSortedArray.mLength;
    } else {
        return 0;
    }
}

s32 nMenuKeyConfig::KeyListItems::getGroupId(u32 itemIndex, u32 categoryListIndex) const {
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* const key_text = mResTextTable->getSortedData(itemIndex);
        if (key_text != nullptr) {
            return static_cast<s32>(key_text->mGroupMsgId);
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

s32 nMenuKeyConfig::KeyListItems::getSerialNumber(u32 itemIndex, u32 categoryListIndex) const {
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* const key_text = mResTextTable->getSortedData(itemIndex);
        if (key_text != nullptr) {
            return static_cast<s32>(key_text->mSerialNumber);
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

__attribute__((weak)) nGUIKeyConfig::Key nMenuKeyConfig::KeyListItems::getKey(u32 itemIndex, u32 categoryListIndex) const {
    DDON_STUB("nMenuKeyConfig::KeyListItems::getKey")
    __builtin_unreachable();
}

MT_CTSTR nMenuKeyConfig::KeyListItems::getDetail(u32 itemIndex, u32 categoryListIndex) const {
    if (mResMsgDetail != nullptr) {
        if (mResTextTable != nullptr) {
            const nKeyConfigTextTable::cKeyText* const key_text = mResTextTable->getSortedData(itemIndex);
            if (key_text != nullptr) {
                const u32 detail_msg_id = key_text->mDetailMsgId;
                if (detail_msg_id != 0xFFFFFFFFu) {
                    return static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgFromIdxInfo(mResMsgDetail, detail_msg_id);
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

nGUIKeyConfig::KEY_STATE nMenuKeyConfig::KeyListItems::getState(u32 itemIndex, u32 categoryListIndex) const {
    // Approximate from the ELF
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* t0 = mResTextTable->getSortedData(itemIndex);
        if (t0 != nullptr) {
            if (t0->mKeyCustom != 0) {
                if (categoryListIndex <= 2u) {
                    cKeyCustomManager* const key_custom_manager = mKeyCustomManagers.mKeyCustomManagers[categoryListIndex];
                    if (key_custom_manager != nullptr) {
                        cKeyCustom* const key_custom_data = static_cast<cKeyCustom*>(key_custom_manager->mCustomArray.mpArray[t0->mKeyCustom]);
                        if (key_custom_data != nullptr) {
                            u8 t1 = key_custom_data->mSt.mKbcIndex;
                            if (static_cast<cKeyCustom*>(::sInputManager::getInstance()->mCommonKeyDefaultManager.mCustomArray.mpArray[t1])->isKbmNoChange()) {
                                return static_cast<nGUIKeyConfig::KEY_STATE>(static_cast<unsigned long>(key_custom_data->isOverlap()) | 2);
                            } else {
                                if (!key_custom_data->isOverlap()) {
                                    if (::sInputManager::getInstance()->editCompare(*key_custom_manager, categoryListIndex, static_cast<nKeyCustom::KB_CUSTOM>(t1))) {
                                        return static_cast<nGUIKeyConfig::KEY_STATE>(!::sInputManager::getInstance()->editCompareDefault(*key_custom_manager, static_cast<nKeyCustom::KB_CUSTOM>(t1)) * 5);
                                    } else {
                                        return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK_DIFFERED_FROM_CURRENT;
                                    }
                                } else {
                                    return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_NG;
                                }
                            }
                        } else {
                            return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
                        }
                    } else {
                        return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
                    }
                } else {
                    return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
                }
            } else {
                return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
            }
        } else {
            return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
        }
    } else {
        return ::nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
    }
}

s32 nMenuKeyConfig::KeyListItems::getOverlapSerialNumber(u32 itemIndex, u32 categoryListIndex) const {
    u32 v3_9;
    if (mResTextTable == nullptr) {
        v3_9 = 0xFFFFFFFF;
    } else {
        const nKeyConfigTextTable::cKeyText* t0 = mResTextTable->getSortedData(itemIndex);
        if (t0 == nullptr) {
            v3_9 = 0xFFFFFFFF;
        } else {
            if (t0->mKeyCustom == 0) {
                v3_9 = 0xFFFFFFFF;
            } else {
                if (categoryListIndex > 2u) {
                    v3_9 = 0xFFFFFFFF;
                } else {
                    if (mKeyCustomManagers.mKeyCustomManagers[categoryListIndex] == nullptr) {
                        v3_9 = 0xFFFFFFFF;
                    } else {
                        if (mKeyCustomManagers.mKeyCustomManagers[categoryListIndex]->mCustomArray.::MtArray::mpArray[t0->mKeyCustom] == nullptr) {
                            v3_9 = 0xFFFFFFFF;
                        } else {
                            nKeyCustom::KB_CUSTOM v0_10 = static_cast<cKeyCustom*>(mKeyCustomManagers.mKeyCustomManagers[categoryListIndex]->mCustomArray.::MtArray::mpArray[t0->mKeyCustom])->mOverlapKeyCustom;
                            if (v0_10 == ::nKeyCustom::KEY_CUSTOM_NOTHING) {
                                v3_9 = 0xFFFFFFFF;
                            } else {
                                u32 v0_11 = getItemNum(categoryListIndex);
                                if (v0_11 == 0) {
                                    v3_9 = 0xFFFFFFFF;
                                } else {
                                    for (unsigned int i0_3 = 0;;) {
                                        if (mResTextTable != nullptr) {
                                            const nKeyConfigTextTable::cKeyText* t1 = mResTextTable->getSortedData(i0_3);
                                            if (t1 != nullptr) {
                                                if (t1->mKeyCustom == static_cast<unsigned int>(v0_10)) {
                                                    v3_9 = t1->mSerialNumber;
                                                    return static_cast<s32>(v3_9);
                                                }
                                            }
                                        }
                                        if ((i0_3 + 1u) < v0_11) {
                                            i0_3 += 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                    v3_9 = 0xFFFFFFFF;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return static_cast<s32>(v3_9);
}

u32 nMenuKeyConfig::KeyListItems::getOption(u32 itemIndex, u32 categoryListIndex) const {
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* t0 = mResTextTable->getSortedData(itemIndex);
        if (t0 != nullptr) {
            if (t0->mKeyCustom != 0) {
                if (categoryListIndex <= 2u) {
                    if (mKeyCustomManagers.mKeyCustomManagers[categoryListIndex] != nullptr) {
                        cKeyCustom* const key_custom_data = static_cast<cKeyCustom*>(mKeyCustomManagers.mKeyCustomManagers[categoryListIndex]->mCustomArray.::MtArray::mpArray[t0->mKeyCustom]);
                        if (key_custom_data != nullptr) {
                            return static_cast<u32>(key_custom_data->mStR.mKbmResFlag & 1);
                        } else {
                            return 0;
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
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

nKeyCustom::KB_CUSTOM nMenuKeyConfig::KeyListItems::getKeyCustom(u32 itemIndex) const {
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* const key_text = mResTextTable->getSortedData(itemIndex);
        if (key_text != nullptr) {
            return static_cast<nKeyCustom::KB_CUSTOM>(key_text->mKeyCustom);
        } else {
            return ::nKeyCustom::KEY_CUSTOM_NOTHING;
        }
    } else {
        return ::nKeyCustom::KEY_CUSTOM_NOTHING;
    }
}

cKeyCustom* nMenuKeyConfig::KeyListItems::getKeyCustomData(u32 itemIndex, u32 categoryListIndex) const {
    if (mResTextTable != nullptr) {
        const nKeyConfigTextTable::cKeyText* t0 = mResTextTable->getSortedData(itemIndex);
        if (t0 != nullptr) {
            if (t0->mKeyCustom != 0) {
                if (categoryListIndex <= 2u) {
                    if (mKeyCustomManagers.mKeyCustomManagers[categoryListIndex] != nullptr) {
                        return static_cast<cKeyCustom*>(mKeyCustomManagers.mKeyCustomManagers[categoryListIndex]->mCustomArray.::MtArray::mpArray[t0->mKeyCustom]);
                    }
                }
            }
        }
        return nullptr;
    } else {
        return nullptr;
    }
}

