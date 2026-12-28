// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sItemManager.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Shop.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rShopGoods.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sCraftManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const nItem::E_STORAGE_TYPE elf_convTable_1bf4500[7] __asm__("_ZZN12sItemManager23convStorageTypeToServerEN14nCharacterData13ITEM_BAG_TYPEEE9convTable") __attribute__((visibility("hidden")));

sItemManager* sItemManager::mpInstance;

MtObject* sItemManager::cEquipList::cEquipData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cEquipList::cEquipData;
}

MtObject* sItemManager::cEquipList::MyDTI::newInstance() const {
    return new (16u) sItemManager::cEquipList;
}

void* sItemManager::cEquipList::operator new(size_t sz, u32 align) {
    return sItemManager::cEquipList::getAllocator()->memAlloc(sz, align, sItemManager::cEquipList::DTI.getID());
}

sItemManager::cEquipList::cEquipList() {
    mPawnId = 0;
    mStorageType = 1;
    mEquipList.mAutoDelete = true;
    mServerEquipList.mAutoDelete = true;
    mpPacket = nullptr;
}

sItemManager::cEquipList::~cEquipList() {
    if (mEquipList.mLength != 0) {
        u32 v0_0 = mEquipList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEquipList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEquipList.mpArray[i0_3];
                v1_0 = mEquipList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEquipList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEquipList.mpArray));
    }
    mEquipList.mpArray = nullptr;
    mEquipList.mBufsiz = 0;
    mEquipList.mLength = 0;
    if (mServerEquipList.mLength != 0) {
        u32 v3_0 = mServerEquipList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mServerEquipList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mServerEquipList.mpArray[i3_3];
                v4_0 = mServerEquipList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mServerEquipList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerEquipList.mpArray));
    }
    mServerEquipList.mpArray = nullptr;
    mServerEquipList.mBufsiz = 0;
    mServerEquipList.mLength = 0;
}

bool sItemManager::cEquipList::addEquipList(cItemParam* pItem, u32 category, u32 type, bool isNone) {
    CDataC2SChangeCharacterEquipInfo* pEquipData = nullptr;
    if (!isNone) {
        pEquipData = new (16u) CDataC2SChangeCharacterEquipInfo(pItem->getUID(), static_cast<u8>(category), static_cast<u8>(type));
    } else {
        pEquipData = new (16u) CDataC2SChangeCharacterEquipInfo(nullptr, static_cast<u8>(category), static_cast<u8>(type));
    }
    if (pEquipData != nullptr) {
        mServerEquipList.add(pEquipData);
        return true;
    }
    return false;
}

MtObject* sItemManager::cChangeJob::MyDTI::newInstance() const {
    return new (16u) sItemManager::cChangeJob;
}

MtObject* sItemManager::cHideEquip::MyDTI::newInstance() const {
    return new (16u) sItemManager::cHideEquip;
}

void sItemManager::cHideEquip::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPlType", &mPlType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEquipType", &mEquipType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsHideOff", &mIsHideOff, 0u, 0u);
}

MtObject* sItemManager::cItemParamList::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemParamList;
}

MtObject* sItemManager::cItemList::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemList;
}

void* sItemManager::cItemList::operator new(size_t sz, u32 align) {
    return sItemManager::cItemList::getAllocator()->memAlloc(sz, align, sItemManager::cItemList::DTI.getID());
}

void sItemManager::cItemList::operator delete(void* p_addr) {
    sItemManager::cItemList::getAllocator()->memFree(p_addr);
}

MtObject* sItemManager::cSortParam::MyDTI::newInstance() const {
    return new (16u) sItemManager::cSortParam;
}

bool sItemManager::cSortParam::sortBySpace(const cItemParam* src, const cItemParam* dst, u32 param) {
    if ((*src->mWstrUID.ptr()) == 0) {
        if ((*dst->mWstrUID.ptr()) == 0) {
            return dst->mItemParam.mKey < src->mItemParam.mKey;
        }
    }
    return true;
}

bool sItemManager::cSortParam::sortByItemId(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
            return true;
        } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
            if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                return true;
            } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                if (pSrcItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                    if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                        return true;
                    } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                        if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                            return true;
                        } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                            if (src->mEquipPoint > dst->mEquipPoint) {
                                return true;
                            } else if (src->mEquipPoint == dst->mEquipPoint) {
                                if (src->getColorSortNo() > dst->getColorSortNo()) {
                                    return true;
                                } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
            return true;
        } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
            if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                return true;
            } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                if (pSrcItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                    if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                        return true;
                    } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                        if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                            return true;
                        } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                            if (src->mEquipPoint > dst->mEquipPoint) {
                                return true;
                            } else if (src->mEquipPoint == dst->mEquipPoint) {
                                if (src->getColorSortNo() > dst->getColorSortNo()) {
                                    return true;
                                } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByName(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getNameSortNo() > pDstItemParam->getNameSortNo()) {
            return true;
        } else if (pSrcItemParam->getNameSortNo() == pDstItemParam->getNameSortNo()) {
            if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                return true;
            } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                if (pSrcItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                    if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                        return true;
                    } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                        if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                            return true;
                        } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                            if (src->mEquipPoint > dst->mEquipPoint) {
                                return true;
                            } else if (src->mEquipPoint == dst->mEquipPoint) {
                                if (src->getColorSortNo() > dst->getColorSortNo()) {
                                    return true;
                                } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getNameSortNo() < pDstItemParam->getNameSortNo()) {
            return true;
        } else if (pSrcItemParam->getNameSortNo() == pDstItemParam->getNameSortNo()) {
            if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                return true;
            } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                if (pSrcItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                    if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                        return true;
                    } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                        if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                            return true;
                        } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                            if (src->mEquipPoint > dst->mEquipPoint) {
                                return true;
                            } else if (src->mEquipPoint == dst->mEquipPoint) {
                                if (src->getColorSortNo() > dst->getColorSortNo()) {
                                    return true;
                                } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByGrade(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getGrade() > pDstItemParam->getGrade()) {
            return true;
        } else if (pSrcItemParam->getGrade() == pDstItemParam->getGrade()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getGrade() < pDstItemParam->getGrade()) {
            return true;
        } else if (pSrcItemParam->getGrade() == pDstItemParam->getGrade()) {
            if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByRank(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getRank() > pDstItemParam->getRank()) {
            return true;
        } else if (pSrcItemParam->getRank() == pDstItemParam->getRank()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getRank() < pDstItemParam->getRank()) {
            return true;
        } else if (pSrcItemParam->getRank() == pDstItemParam->getRank()) {
            if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortBySell(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getPrice() > pDstItemParam->getPrice()) {
            return true;
        } else if (pSrcItemParam->getPrice() == pDstItemParam->getPrice()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getPrice() < pDstItemParam->getPrice()) {
            return true;
        } else if (pSrcItemParam->getPrice() == pDstItemParam->getPrice()) {
            if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByUseItemCategory(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getUseType() > pDstItemParam->getUseType()) {
            return true;
        } else if (pSrcItemParam->getUseType() == pDstItemParam->getUseType()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getUseType() < pDstItemParam->getUseType()) {
            return true;
        } else if (pSrcItemParam->getUseType() == pDstItemParam->getUseType()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (strcmp(src->getUID(), dst->getUID()) > 0) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByMaterialItemCategory(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getMaterialCategory() > pDstItemParam->getMaterialCategory()) {
            return true;
        } else if (pSrcItemParam->getMaterialCategory() == pDstItemParam->getMaterialCategory()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                }
            }
        }
    } else {
        if (pSrcItemParam->getMaterialCategory() < pDstItemParam->getMaterialCategory()) {
            return true;
        } else if (pSrcItemParam->getMaterialCategory() == pDstItemParam->getMaterialCategory()) {
            if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByArmsItemCategory(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (pSrcItemParam->getEquipCategory() > pDstItemParam->getEquipCategory()) {
            return true;
        } else if (pSrcItemParam->getEquipCategory() == pDstItemParam->getEquipCategory()) {
            if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (src->mEquipPoint > dst->mEquipPoint) {
                        return true;
                    }
                }
            }
        }
    } else {
        if (pSrcItemParam->getEquipCategory() < pDstItemParam->getEquipCategory()) {
            return true;
        } else if (pSrcItemParam->getEquipCategory() == pDstItemParam->getEquipCategory()) {
            if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                return true;
            } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                    return true;
                } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                    if (src->mEquipPoint > dst->mEquipPoint) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sItemManager::cSortParam::sortByCustomSort(const cItemParam* src, const cItemParam* dst, u32 param) {
    if (src->getUID()[0] == '\0') {
        return true;
    }
    if (dst->getUID()[0] == '\0') {
        return false;
    }
    rItemList::rItemParam* pSrcItemParam = const_cast<cItemParam*>(src)->getItemParam();
    rItemList::rItemParam* pDstItemParam = const_cast<cItemParam*>(dst)->getItemParam();
    if (pSrcItemParam == nullptr || pDstItemParam == nullptr) {
        return false;
    }
    if (param == SORT_DIR_INC) {
        if (src->getCustomSort() > dst->getCustomSort()) {
            return true;
        } else if (src->getCustomSort() == dst->getCustomSort()) {
            switch (pSrcItemParam->getItemCategory()) {
            case rItemList::CATEGORY_MATERIAL_ITEM:
                if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            case rItemList::CATEGORY_ARMS:
                if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                        if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                            return true;
                        } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                            if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                                return true;
                            } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                                if (src->mEquipPoint > dst->mEquipPoint) {
                                    return true;
                                } else if (src->mEquipPoint == dst->mEquipPoint) {
                                    if (src->getColorSortNo() > dst->getColorSortNo()) {
                                        return true;
                                    } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                        if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case rItemList::CATEGORY_USE_ITEM:
                if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            case rItemList::CATEGORY_JOB_ITEM:
                if (pSrcItemParam->getSortNo() > pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            default:
                break;
            }
        }
    } else {
        if (src->getCustomSort() < dst->getCustomSort()) {
            return true;
        } else if (src->getCustomSort() == dst->getCustomSort()) {
            switch (pSrcItemParam->getItemCategory()) {
            case rItemList::CATEGORY_MATERIAL_ITEM:
                if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            case rItemList::CATEGORY_ARMS:
                if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    } else if (src->mItemParam.mItemNum_Guard == dst->mItemParam.mItemNum_Guard) {
                        if (src->getCraftPlusParam() > dst->getCraftPlusParam()) {
                            return true;
                        } else if (src->getCraftPlusParam() == dst->getCraftPlusParam()) {
                            if (src->getElementEquipNum() > dst->getElementEquipNum()) {
                                return true;
                            } else if (src->getElementEquipNum() == dst->getElementEquipNum()) {
                                if (src->mEquipPoint > dst->mEquipPoint) {
                                    return true;
                                } else if (src->mEquipPoint == dst->mEquipPoint) {
                                    if (src->getColorSortNo() > dst->getColorSortNo()) {
                                        return true;
                                    } else if (src->getColorSortNo() == dst->getColorSortNo()) {
                                        if (strcmp(src->getUID(), dst->getUID()) > 0) {
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case rItemList::CATEGORY_USE_ITEM:
                if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            case rItemList::CATEGORY_JOB_ITEM:
                if (pSrcItemParam->getSortNo() < pDstItemParam->getSortNo()) {
                    return true;
                } else if (pSrcItemParam->getSortNo() == pDstItemParam->getSortNo()) {
                    if (src->mItemParam.mItemNum_Guard > dst->mItemParam.mItemNum_Guard) {
                        return true;
                    }
                }
                break;
            default:
                break;
            }
        }
    }
    return false;
}

MtObject* sItemManager::cItemBag::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag;
}

MtObject* sItemManager::cItemBag::cGetItemListData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cGetItemListData;
}

MtObject* sItemManager::cItemBag::cGatheringItemData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cGatheringItemData;
}

void sItemManager::cItemBag::cGatheringItemData::operator delete(void* p_addr) {
    sItemManager::cItemBag::cGatheringItemData::getAllocator()->memFree(p_addr);
}

MtObject* sItemManager::cItemBag::cCraftStartData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cCraftStartData;
}

void sItemManager::cItemBag::cCraftStartData::operator delete(void* p_addr) {
    sItemManager::cItemBag::cCraftStartData::getAllocator()->memFree(p_addr);
}

MtObject* sItemManager::cItemBag::cCraftUpGradeData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cCraftUpGradeData;
}

void sItemManager::cItemBag::cCraftUpGradeData::operator delete(void* p_addr) {
    sItemManager::cItemBag::cCraftUpGradeData::getAllocator()->memFree(p_addr);
}

MtObject* sItemManager::cItemBag::cCraftColorChange::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cCraftColorChange;
}

void sItemManager::cItemBag::cCraftColorChange::operator delete(void* p_addr) {
    sItemManager::cItemBag::cCraftColorChange::getAllocator()->memFree(p_addr);
}

MtObject* sItemManager::cItemBag::cAreaMasterSuppyData::MyDTI::newInstance() const {
    return new (16u) sItemManager::cItemBag::cAreaMasterSuppyData;
}

sItemManager::cItemBag::cGetItemListData::~cGetItemListData() {
}

void sItemManager::cItemBag::cAreaMasterSuppyData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "エリアID", &mAreaID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "破棄", &mIsCancel, 0u, 0u);
}

sItemManager::cItemBag::cItemBag() {
    mIsEffective = false;
    for (u32 i = 0; i < 7; i++) {
        mItem[i].setAutoDelete(true);
        mItem[i].reserve(250);
        mItemSortData[i].setAutoDelete(false);
        mItemSortData[i].reserve(250);
    }
    mItemList.setAutoDelete(true);
    mItemList.reserve(250);
    mItemListNum = 0;
    setUseItemSlotNum(0);
    setArmItemSlotNum(0);
    setMaterialItemSlotNum(0);
    setKeyItemSlotNum(0);
    setJobItemSlotNum(0);
    setEquipItemSlotNum(0);
    setAllItemSlotNum(0);
    mIsBusy = false;
    mResult = 0;
    mIsServerSort = true;
    mTargetNo = 0;
}

sItemManager::cItemBag::~cItemBag() {
    for (u32 i = 0; i < 7; i++) {
        mItem[i].deleteAll(true);
    }
    mItemList.deleteAll(true);
}

void sItemManager::cItemBag::releaseBag() {
    mIsEffective = false;
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_3;
    u32 v2_0;
    u32 v4_0;
    unsigned int i4_7;
    u32 v5_0;
    u32 v6_1;
    for (;;) {
        if (mItem[i].mLength != 0) {
            v1_0 = mItem[i].mLength;
            i1_3 = 0;
            for (;;) {
                if (mItem[i].mpArray[i1_3] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mItem[i].mpArray[i1_3];
                    v2_0 = mItem[i].mLength;
                }
                if ((i1_3 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mItem[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItem[i].mpArray));
        }
        mItem[i].mpArray = nullptr;
        mItem[i].mBufsiz = 0;
        mItem[i].mLength = 0;
        if (mItemSortData[i].mAutoDelete) {
            if (mItemSortData[i].mLength == 0) {
                v6_1 = 0;
            } else {
                v4_0 = mItemSortData[i].mLength;
                i4_7 = 0;
                for (;;) {
                    if (mItemSortData[i].mpArray[i4_7] == nullptr) {
                        v5_0 = v4_0;
                    } else {
                        delete mItemSortData[i].mpArray[i4_7];
                        v5_0 = mItemSortData[i].mLength;
                    }
                    if ((i4_7 + 1u) < v5_0) {
                        v4_0 = v5_0;
                        i4_7 += 1u;
                    } else {
                        v6_1 = v5_0;
                        break;
                    }
                }
            }
            memset(static_cast<void*>(mItemSortData[i].mpArray), 0, static_cast<size_t>(v6_1) * 8);
        }
        mItemSortData[i].mLength = 0;
        if ((i + 1u) != 7) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mItemList.mLength != 0) {
        u32 v9_0 = mItemList.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mItemList.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mItemList.mpArray[i9_3];
                v10_0 = mItemList.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemList.mpArray));
    }
    mItemList.mpArray = nullptr;
    mItemList.mBufsiz = 0;
    mItemList.mLength = 0;
    mItemListNum = 0;
}

u32 sItemManager::cItemBag::getCategoryIndex(sItemManager::cItemBag::ITEM_CATEGORY category) {
    for (u32 i = 0; i < 7; i++) {
        if (ItemCategoryTbl[i] == category) {
            return i;
        }
    }
    return 0;
}

sItemManager::cItemBag::ITEM_CATEGORY sItemManager::cItemBag::getIndexCategory(u32 cateIdx) {
    return static_cast<ITEM_CATEGORY>(sItemManager::cItemBag::ItemCategoryTbl[cateIdx]);
}

sItemManager::cItemBag::ITEM_CATEGORY sItemManager::cItemBag::getStorageCategotyToItemCategory(rItemList::ITEM_CATEGORY category) {
    switch (mTargetNo) {
    case nCharacterData::ITEM_BAG_TYPE_PL:
    case nCharacterData::ITEM_BAG_TYPE_TEMPORARY:
        switch (category) {
        case rItemList::CATEGORY_USE_ITEM:
            return ITEM_CATEGORY_USE_ITEM;
        case rItemList::CATEGORY_MATERIAL_ITEM:
            return ITEM_CATEGORY_MATERIAL_ITEM;
        case rItemList::CATEGORY_ARMS:
            return ITEM_CATEGORY_ARMS_ITEM;
        case rItemList::CATEGORY_KEY_ITEM:
            return ITEM_CATEGORY_KEY_ITEM;
        case rItemList::CATEGORY_JOB_ITEM:
            return ITEM_CATEGORY_JOB_ITEM;
        case rItemList::CATEGORY_NUM:
            return ITEM_CATEGORY_EQUIP_ITEM;
        default:
            return ITEM_CATEGORY_NONE;
        }
    default:
        break;
    }
    return ITEM_CATEGORY_ALL_ITEM;
}

u32 sItemManager::cItemBag::getStorageCategoryIndex(sItemManager::cItemBag::ITEM_CATEGORY category) {
    for (u32 i = 0; i < 7; i++) {
        if (ItemCategoryTbl[i] == category) {
            return i;
        }
    }
    return 0;
}

void sItemManager::cItemBag::createSlot(sItemManager::cItemBag::ITEM_CATEGORY category, u32 num) {
    cItemParam * pItem;
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 i = 0; i < num; i++) {
        pItem = new (16u) cItemParam();
        if (pItem != nullptr) {
            pItem->setSlotNo(i);
            mItem[cateIdx].add(pItem);
            mItemSortData[cateIdx].add(pItem);
        }
    }
}

void sItemManager::cItemBag::createSortDataToServer(sItemManager::cItemBag::ITEM_CATEGORY category) {
    u32 sortIdx = sItemManager::getInstance()->getSortBinaryIndex(static_cast<nCharacterData::ITEM_BAG_TYPE>(mTargetNo), category);
    sItemManager::stSortData* pSortData = &sItemManager::getInstance()->mSortData[sortIdx];
    if (pSortData->mpSortData == nullptr) {
        return;
    }
    u32 sortNo = 0;
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 i = 0; i < mItem[cateIdx].length(); i++) {
        u16 serverSlot = pSortData->mpSortData[i];
        u32 index = 0;
        for (; index < mItemSortData[cateIdx].length(); index++) {
            cItemParam* pSortSlotParam = mItemSortData[cateIdx].at(index);
            if (pSortSlotParam != nullptr && pSortSlotParam->getSlotNo() == serverSlot) {
                mItemSortData[cateIdx].erase(index);
                mItemSortData[cateIdx].insert(pSortSlotParam, sortNo);
                sortNo++;
                break;
            }
        }
    }
}

u8 sItemManager::getSortBinaryIndex(nCharacterData::ITEM_BAG_TYPE bagType, sItemManager::cItemBag::ITEM_CATEGORY category) {
    u32 index = 0;
    cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bagType);
    if (pBag == nullptr) {
        return 0;
    }
    switch (bagType) {
    case nCharacterData::ITEM_BAG_TYPE_PL:
        switch (category) {
        case cItemBag::ITEM_CATEGORY_USE_ITEM:
            index = 1;
            break;
        case cItemBag::ITEM_CATEGORY_MATERIAL_ITEM:
            index = 2;
            break;
        case cItemBag::ITEM_CATEGORY_ARMS_ITEM:
            index = 3;
            break;
        case cItemBag::ITEM_CATEGORY_KEY_ITEM:
            index = 4;
            break;
        case cItemBag::ITEM_CATEGORY_JOB_ITEM:
            index = 5;
            break;
        default:
            break;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_STORAGE:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 6;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_EX_STORAGE:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 7;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 8;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 11;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_POST:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 9;
        }
        break;
    case nCharacterData::ITEM_BAG_TYPE_TEMPORARY:
        if (category == cItemBag::ITEM_CATEGORY_ALL_ITEM) {
            index = 10;
        }
        break;
    default:
        break;
    }
    return index;
}

void sItemManager::cItemBag::createList(u32 num) {
    for (u32 i = 0; i < num; i++) {
        cItemParamList* pItemParamList = new (16) cItemParamList;
        mItemList.add(pItemParamList);
    }
}

__attribute__((weak)) void sItemManager::cItemBag::removeEquipList(u32 no) {
    DDON_STUB("sItemManager::cItemBag::removeEquipList")
    /* stub */
}

cItemParam* sItemManager::cItemBag::getItemParam(u32 no) {
    if (mItemList.mpArray[no] != nullptr) {
        return static_cast<sItemManager::cItemParamList*>(mItemList.mpArray[no])->getItemParam();
    } else {
        return nullptr;
    }
}

cItemParam* sItemManager::cItemBag::getItemParamToCategory(sItemManager::cItemBag::ITEM_CATEGORY category, u32 no) {
    u32 cateIdx = getStorageCategoryIndex(category);
    if (no < mItem[cateIdx].size()) {
        return mItem[cateIdx].at(no);
    }
    return nullptr;
}

cItemParam* sItemManager::cItemBag::getItemParamToSort(sItemManager::cItemBag::ITEM_CATEGORY category, u32 no) {
    u32 cateIdx = getStorageCategoryIndex(category);
    if (no < mItemSortData[cateIdx].size()) {
        return mItemSortData[cateIdx].at(no);
    }
    return nullptr;
}

u32 sItemManager::cItemBag::getItemBagSlotMaxNum(sItemManager::cItemBag::ITEM_CATEGORY category) {
    switch (static_cast<unsigned int>(category - 2)) {
        case 0:
        {
            return mMaterialItemSlotNum;
        }
        case 1:
        {
            return mArmItemSlotNum;
        }
        case 2:
        {
            return mKeyItemSlotNum;
        }
        case 3:
        {
            return mJobItemSlotNum;
        }
        case 6:
        {
            return mEquipItemSlotNum;
        }
        case 7:
        {
            return mAllItemSlotNum;
        }
        default:
        {
            return mUseItemSlotNum;
        }
    }
}

u32 sItemManager::cItemBag::getItemBagNum() {
    u32 length = 0;
    for (u32 i = 0; i < sizeof(ItemCategoryTbl) / sizeof(ItemCategoryTbl[0]); i++) {
        length += getItemBagNum(static_cast<ITEM_CATEGORY>(ItemCategoryTbl[i]));
    }
    return length;
}

u32 sItemManager::cItemBag::getItemBagNum(sItemManager::cItemBag::ITEM_CATEGORY category) {
    u32 length = 0;
    u32 slotMax = getSlotMaxNum(category);
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 j = 0; j < slotMax; j++) {
        cItemParam* pItem = mItem[cateIdx].at(j);
        if (pItem != nullptr) {
            if (pItem->getUID()[0] != '\0') {
                length++;
            }
        }
    }
    return length;
}

u32 sItemManager::cItemBag::getSlotMaxNum(sItemManager::cItemBag::ITEM_CATEGORY category) {
    switch (static_cast<unsigned int>(category - 1)) {
        case 0:
        {
            return mUseItemSlotNum;
        }
        case 1:
        {
            return mMaterialItemSlotNum;
        }
        case 2:
        {
            return mArmItemSlotNum;
        }
        case 3:
        {
            return mKeyItemSlotNum;
        }
        case 4:
        {
            return mJobItemSlotNum;
        }
        case 7:
        {
            return mEquipItemSlotNum;
        }
        case 8:
        {
            return mAllItemSlotNum;
        }
        default:
        {
            return mUseItemSlotNum;
        }
    }
}

u32 sItemManager::cItemBag::getSlotMaxNumToUse(sItemManager::cItemBag::ITEM_CATEGORY category) {
    u32 cateIdx = getStorageCategoryIndex(category);
    return mItem[cateIdx].length();
}

u32 sItemManager::cItemBag::getEmptySlotNum(sItemManager::cItemBag::ITEM_CATEGORY category) {
    u32 useSlotNum = getItemBagNum(category);
    u32 maxSlotNum = 0;
    switch (category) {
    case ITEM_CATEGORY_USE_ITEM:
        maxSlotNum = getUseItemSlotNum();
        break;
    case ITEM_CATEGORY_ARMS_ITEM:
        maxSlotNum = getArmItemSlotNum();
        break;
    case ITEM_CATEGORY_MATERIAL_ITEM:
        maxSlotNum = getMaterialItemSlotNum();
        break;
    case ITEM_CATEGORY_KEY_ITEM:
        maxSlotNum = getKeyItemSlotNum();
        break;
    case ITEM_CATEGORY_JOB_ITEM:
        maxSlotNum = getJobItemSlotNum();
        break;
    case ITEM_CATEGORY_ALL_ITEM:
        maxSlotNum = getAllItemSlotNum();
        break;
    default:
        break;
    }
    if (maxSlotNum < useSlotNum) {
        return 0;
    }
    return maxSlotNum - useSlotNum;
}

__attribute__((weak)) u32 sItemManager::cItemBag::getMaterialItemEmptySlotNum() {
    DDON_STUB("sItemManager::cItemBag::getMaterialItemEmptySlotNum")
    return {};
}

void sItemManager::cItemBag::sortSpaceSlot2(u32 cateIdx) {
    u32 spaceSortSlot = 0;
    MtTypedArray<cItemParam> mSpaceSlotData;
    for (spaceSortSlot = 0; mItemSortData[cateIdx].length() > spaceSortSlot; spaceSortSlot++) {
        cItemParam* pSortSlotParam = mItemSortData[cateIdx].at(spaceSortSlot);
        if (pSortSlotParam != nullptr && pSortSlotParam->getUID()[0] == '\0') {
            mSpaceSlotData.add(pSortSlotParam);
        }
    }
    mSpaceSlotData.sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, u32)>(&sItemManager::cSortParam::sortBySpace), mSortParam[cateIdx].mSortDir);
    u32 spaceSlot = 0;
    for (spaceSortSlot = 0; mItemSortData[cateIdx].length() > spaceSortSlot; ) {
        cItemParam* pSortSlotParam = mItemSortData[cateIdx].at(spaceSortSlot);
        if (mSpaceSlotData.length() > spaceSlot) {
            if (pSortSlotParam != nullptr && pSortSlotParam->getUID()[0] == '\0') {
                cItemParam* pSpaceSlotParam = mSpaceSlotData.at(spaceSlot);
                if (pSpaceSlotParam != nullptr) {
                    mItemSortData[cateIdx][spaceSortSlot] = pSpaceSlotParam;
                    spaceSortSlot++;
                    spaceSlot++;
                    continue;
                }
            }
        }
        spaceSortSlot++;
    }
}

void sItemManager::cItemBag::sortSpaceSlot(u32 cateIdx) {
    u32 spaceServerSlot = 0;
    for (u32 spaceSortSlot = 0; mItemSortData[cateIdx].length() > spaceSortSlot; spaceSortSlot++) {
        cItemParam* pSortSlotParam = mItemSortData[cateIdx].at(spaceSortSlot);
        if (pSortSlotParam == nullptr || *pSortSlotParam->getUID() != 0) {
            continue;
        }
        for (; mItem[cateIdx].length() > spaceServerSlot; spaceServerSlot++) {
            cItemParam* pServerSlotParam = mItem[cateIdx].at(spaceServerSlot);
            if (pServerSlotParam != nullptr && *pServerSlotParam->getUID() == 0) {
                mItemSortData[cateIdx].erase(static_cast<s32>(spaceSortSlot));
                mItemSortData[cateIdx].insert(pServerSlotParam, spaceSortSlot);
                spaceServerSlot++;
                break;
            }
        }
    }
}

bool sItemManager::cItemBag::isBazaarExhibitItem() {
    ITEM_CATEGORY category = getStorageCategotyToItemCategory(rItemList::CATEGORY_MATERIAL_ITEM);
    u32 slotMax = getSlotMaxNumToUse(category);
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 i = 0; i < slotMax; i++) {
        cItemParam* pItemSlot = mItem[cateIdx].at(i);
        if (pItemSlot != nullptr) {
            if (*pItemSlot->getUID() != '\0') {
                rItemList::rItemParam* prParam = pItemSlot->getItemParam();
                if (prParam != nullptr) {
                    if (prParam->mFlag & 0x2) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

u32 sItemManager::cItemBag::getItemNum(u32 index) {
    if (mItemList.mpArray[index] != nullptr) {
        if (static_cast<sItemManager::cItemParamList*>(mItemList.mpArray[index])->getItemParam() != nullptr) {
            return static_cast<sItemManager::cItemParamList*>(mItemList.mpArray[index])->getItemParam()->mItemParam.mItemNum_Guard;
        }
    }
    return 0;
}

u32 sItemManager::cItemBag::getItemTotalNum(u32 ItemNo) {
    u32 itemTotalNum = 0;
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(ItemNo);
    if (pItemParam != nullptr) {
        ITEM_CATEGORY category = getStorageCategotyToItemCategory(pItemParam->getItemCategory());
        u32 itemSlotNum = getSlotMaxNum(category);
        for (u32 i = 0; i < itemSlotNum; i++) {
            cItemParam* param = getItemParamToCategory(category, i);
            if (param != nullptr) {
                if (param->getUID()[0] != '\0') {
                    if (param->getItemNo() == ItemNo) {
                        itemTotalNum += param->getItemNum();
                    }
                }
            }
        }
    }
    return itemTotalNum;
}

rItemList::rItemParam* sItemManager::getItemParam(u32 ItemNo) const {
    if (mpItemParamList != nullptr) {
        return mpItemParamList->getItemList(ItemNo);
    } else {
        return nullptr;
    }
}

u32 sItemManager::cItemBag::getItemTotalNum(u32 ItemNo, rItemList::ITEM_CATEGORY rCategory) {
    u32 itemTotalNum = 0;
    ITEM_CATEGORY category = getStorageCategotyToItemCategory(rCategory);
    u32 itemSlotNum = getSlotMaxNum(category);
    for (u32 i = 0; i < itemSlotNum; i++) {
        cItemParam* param = getItemParamToCategory(category, i);
        if (param != nullptr) {
            if (param->getUID()[0] != '\0') {
                if (param->getItemNo() == ItemNo) {
                    itemTotalNum += param->getItemNum();
                }
            }
        }
    }
    return itemTotalNum;
}

u32 sItemManager::cItemBag::getItemTotalNum(cItemParam* pItemParam, sItemManager::cItemBag::ITEM_CATEGORY category) {
    if (pItemParam == nullptr) {
        return 0;
    }
    u32 total = 0;
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 i = 0; i < mItem[cateIdx].size(); i++) {
        cItemParam* pBase = mItem[cateIdx].at(i);
        if (pBase != nullptr) {
            if (pItemParam->getItemNo() == pBase->getItemNo()) {
                total += pBase->getItemNum();
            }
        }
    }
    return total;
}

u32 sItemManager::cItemBag::getItemTotalNumMyPL(cItemParam* pItemParam, sItemManager::cItemBag::ITEM_CATEGORY category) {
    if (pItemParam == nullptr) {
        return 0;
    }
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    if (pContext == nullptr) {
        return 0;
    }
    u32 total = 0;
    u32 cateIdx = getStorageCategoryIndex(category);
    for (u32 i = 0; i < mItem[cateIdx].size(); i++) {
        cItemParam* pBase = mItem[cateIdx].at(i);
        if (pBase != nullptr) {
            if (pItemParam->getItemNo() == pBase->getItemNo()) {
                if (pBase->mEquipCharType == 1 && cContextInterface::getPlCharacterId(pContext) == pBase->mEquipCharID) {
                    total += pBase->getItemNum();
                }
            }
        }
    }
    return total;
}

bool sItemManager::cItemBag::searchItem(u32 ItemNo, u32* pIndex) {
    u32 bagItemNum = getItemBagNumToUse();
    for (u32 i = 0; i < bagItemNum; i++) {
        cItemParam* pParam = getItemParam(i);
        if (pParam != nullptr && pParam->mItemParam.mItemNo == ItemNo) {
            *pIndex = i;
            return true;
        }
    }
    return false;
}

bool sItemManager::cItemBag::searchItemToSetStartIndex(u32 ItemNo, u32* pIndex) {
    u32 bagItemNum = getItemBagNumToUse();
    u32 startIndex = *pIndex;
    for (u32 i = startIndex; i < bagItemNum; i++) {
        cItemParam* pParam = getItemParam(i);
        if (pParam != nullptr && pParam->mItemParam.mItemNo == ItemNo) {
            *pIndex = i;
            return true;
        }
    }
    return false;
}

bool sItemManager::cItemBag::searchItemToNumLessIndex(u32 ItemNo, u32* pIndex) {
    u32 num = 0;
    u32 numIdx = 0;
    u32 numTmpIdx = 0;
    bool result = false;
    bool isFind;
    do {
        isFind = searchItemToSetStartIndex(ItemNo, &numTmpIdx);
        if (isFind) {
            cItemParam* pItemParam = getItemParam(numTmpIdx);
            if (pItemParam != nullptr) {
                if (result) {
                    if (num > pItemParam->getItemNum()) {
                        num = pItemParam->getItemNum();
                        numIdx = numTmpIdx;
                    }
                } else {
                    num = pItemParam->getItemNum();
                    numIdx = numTmpIdx;
                    result = true;
                }
            }
        }
        numTmpIdx++;
    } while (isFind);
    if (result) {
        *pIndex = numIdx;
        return true;
    }
    return false;
}

bool sItemManager::cItemBag::searchItemUID(MT_CTSTR UID, u32* pIndex) {
    u32 bagItemNum = getItemBagNumToUse();
    for (u32 i = 0; i < bagItemNum; i++) {
        cItemParam* pParam = getItemParam(i);
        if (pParam != nullptr && strcmp(pParam->getUID(), UID) == 0) {
            *pIndex = i;
            return true;
        }
    }
    return false;
}

bool sItemManager::cItemBag::searchItemUIDForCategory(sItemManager::cItemBag::ITEM_CATEGORY category, MT_CTSTR UID, u32* pIndex) {
    if (UID[0] != '\0') {
        u32 bagItemNum = getSlotMaxNumToUse(category);
        for (u32 i = 0; i < bagItemNum; i++) {
            cItemParam* pParam = getItemParamToCategory(category, i);
            if (pParam != nullptr && strcmp(pParam->getUID(), UID) == 0) {
                *pIndex = i;
                return true;
            }
        }
    }
    return false;
}

u32 sItemManager::cItemBag::getItemMaxStackSlotNo(u32 ItemNo, s32* pSlotNo) {
    rItemList::rItemParam* resParam = sItemManager::getInstance()->getItemParam(ItemNo);
    if (resParam != nullptr && pSlotNo != nullptr) {
        u32 stackMaxNum = resParam->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(getTargetNo()));
        rItemList::ITEM_CATEGORY category = resParam->getItemCategory();
        u32 gap = stackMaxNum + 1;
        u32 slotNo = 0;
        ITEM_CATEGORY storageCategory = getStorageCategotyToItemCategory(category);
        u32 itemSlotNum = getSlotMaxNum(storageCategory);
        for (u32 i = 0; i < itemSlotNum; i++) {
            cItemParam* param = getItemParamToCategory(storageCategory, i);
            if (param != nullptr) {
                if (param->getItemNo() == ItemNo) {
                    u32 tmpGap = stackMaxNum - param->getItemNum();
                    if (tmpGap != 0 && gap > tmpGap) {
                        slotNo = param->getSlotNo();
                        gap = tmpGap;
                    }
                }
            }
        }
        if (slotNo == 0) {
            gap = 0;
        }
        *pSlotNo = slotNo;
        return gap;
    }
    return 0;
}

u32 sItemManager::cItemBag::getItemAddMaxNum(u32 ItemNo) {
    rItemList::rItemParam* resParam = sItemManager::getInstance()->getItemParam(ItemNo);
    if (resParam == nullptr) {
        return 0;
    }
    if (resParam->getItemCategory() == rItemList::CATEGORY_KEY_ITEM) {
        return 999;
    }
    u32 addMaxNum = getEmptySlotNum(getStorageCategotyToItemCategory(resParam->getItemCategory())) * resParam->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(getTargetNo()));
    addMaxNum += getItemAddMaxInExistSlot(ItemNo);
    return addMaxNum;
}

u32 sItemManager::cItemBag::getItemAddMaxInExistSlot(u32 ItemNo) {
    u32 addMaxNum = 0;
    rItemList::rItemParam* resParam = sItemManager::getInstance()->getItemParam(ItemNo);
    if (resParam != nullptr) {
        u32 stackMaxNum = resParam->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(getTargetNo()));
        rItemList::ITEM_CATEGORY category = resParam->getItemCategory();
        ITEM_CATEGORY storageCategory = getStorageCategotyToItemCategory(category);
        u32 itemSlotNum = getSlotMaxNum(storageCategory);
        for (u32 i = 0; i < itemSlotNum; i++) {
            cItemParam* param = getItemParamToCategory(storageCategory, i);
            if (param != nullptr) {
                if (param->getItemNo() == ItemNo) {
                    u32 gap = stackMaxNum - param->getItemNum();
                    addMaxNum += gap;
                }
            }
        }
    }
    return addMaxNum;
}

__attribute__((weak)) bool sItemManager::cItemBag::isEmptySlotItemAdd(MtTypedArray<sItemManager::cItemList>& list) {
    DDON_STUB("sItemManager::cItemBag::isEmptySlotItemAdd")
    return {};
}

u32 sItemManager::cItemBag::getEmptySlotNumWhenItemAdd(u32 ItemNo, u32 Num, sItemManager::cItemBag::ITEM_CATEGORY searchCategory) {
    ITEM_CATEGORY category = searchCategory;
    rItemList::rItemParam* param = sItemManager::getInstance()->getItemParam(ItemNo);
    if (param == nullptr) {
        return 0;
    }
    if (searchCategory == ITEM_CATEGORY_NONE_ITEM) {
        category = getStorageCategotyToItemCategory(param->getItemCategory());
    }
    u32 emptySlotNum = getEmptySlotNum(category);
    u32 addMaxNumInExistSlot = getItemAddMaxInExistSlot(ItemNo);
    if (addMaxNumInExistSlot >= Num) {
        return emptySlotNum;
    }
    Num -= addMaxNumInExistSlot;
    u32 stackMax = param->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(getTargetNo()));
    u32 requireSlotNum = Num / stackMax;
    if (Num % stackMax != 0) {
        requireSlotNum++;
    }
    return getEmptySlotNum(category) - requireSlotNum;
}

__attribute__((weak)) bool sItemManager::cItemBag::isEmptyItemAdd(MtTypedArray<sItemManager::cItemList>& list, MtTypedArray<sItemManager::cItemList>* pRetList) {
    DDON_STUB("sItemManager::cItemBag::isEmptyItemAdd")
    return {};
}

bool sItemManager::cItemBag::getItemList(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

__attribute__((weak)) bool sItemManager::cItemBag::resetItemListCommon(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::resetItemListCommon")
    return {};
}

sItemManager::cItemBag::ITEM_CATEGORY sItemManager::cItemBag::convServerSlotType(nItem::E_STORAGE_TYPE type) {
    switch (type) {
        case nItem::STORAGE_TYPE_INVALID:
        {
            return ITEM_CATEGORY_NONE;
        }
        case nItem::STORAGE_TYPE_TOP:
        {
            return ITEM_CATEGORY_USE_ITEM;
        }
        case nItem::STORAGE_TYPE_BAG_MATERIAL:
        {
            return ITEM_CATEGORY_MATERIAL_ITEM;
        }
        case nItem::STORAGE_TYPE_BAG_EQUIP:
        {
            return ITEM_CATEGORY_ARMS_ITEM;
        }
        case nItem::STORAGE_TYPE_KEY:
        {
            return ITEM_CATEGORY_KEY_ITEM;
        }
        case nItem::STORAGE_TYPE_CHAR_EQUIP:
        {
            return ITEM_CATEGORY_ARMS_ITEM;
        }
        case nItem::STORAGE_TYPE_PAWN_EQUIP:
        {
            return ITEM_CATEGORY_ARMS_ITEM;
        }
        case nItem::STORAGE_TYPE_BAG_JOB:
        {
            return ITEM_CATEGORY_JOB_ITEM;
        }
        case nItem::STORAGE_TYPE_POST:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_STORAGE_ALL:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_CHAR_VISUAL_EQUIP:
        {
            return ITEM_CATEGORY_ARMS_ITEM;
        }
        case nItem::STORAGE_TYPE_PAWN_VISUAL_EQUIP:
        {
            return ITEM_CATEGORY_ARMS_ITEM;
        }
        case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
        {
            return ITEM_CATEGORY_USE_ITEM;
        }
        case nItem::STORAGE_TYPE_BAGGAGE:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_BAGGAGE_FREE:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_BAGGAGE_RENTAL01:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        case nItem::STORAGE_TYPE_BAGGAGE_RENTAL02:
        {
            return ITEM_CATEGORY_ALL_ITEM;
        }
        default:
        {
            return ITEM_CATEGORY_NONE;
        }
    }
}

__attribute__((weak)) bool sItemManager::cItemBag::addItem(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::addItem")
    return {};
}

void sItemManager::cItemBag::addSortData(u32 cateIdx, u32 slotNo, cItemParam* pItemParam) {
    s32 sortSlotNo = mItemSortData[cateIdx].find(pItemParam);
    if (sortSlotNo >= 0) {
        return;
    }
    if (mIsServerSort) {
        mItemSortData[cateIdx].erase(slotNo);
        mItemSortData[cateIdx].insert(pItemParam, slotNo);
        return;
    }
    u32 catecory = cateIdx;
    for (u32 spaceSlot = 0; spaceSlot < mItemSortData[catecory].length(); spaceSlot++) {
        cItemParam* pSlotParam = mItemSortData[catecory].at(spaceSlot);
        if (pSlotParam != nullptr && pSlotParam->getUID()[0] == '\0') {
            cItemParam* pDst = pSlotParam;
            s32 exSlotNo = mItemSortData[catecory].find(pItemParam);
            if (exSlotNo >= 0) {
                mItemSortData[catecory].erase(spaceSlot);
                mItemSortData[catecory].insert(pItemParam, spaceSlot);
                mItemSortData[catecory].erase(exSlotNo);
                mItemSortData[catecory].insert(pDst, exSlotNo);
            }
            break;
        }
    }
}

__attribute__((weak)) bool sItemManager::cItemBag::addItemNotice(CItemList* pUpdateItem) {
    DDON_STUB("sItemManager::cItemBag::addItemNotice")
    return {};
}

sItemManager::cShop::~cShop() {
    if (mpGoodsList != nullptr) {
        mpGoodsList->release();
        mpGoodsList = nullptr;
    }
    if (mGoods.mLength != 0) {
        u32 v0_0 = mGoods.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGoods.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGoods.mpArray[i0_3];
                v1_0 = mGoods.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGoods.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGoods.mpArray));
    }
    mGoods.mpArray = nullptr;
    mGoods.mBufsiz = 0;
    mGoods.mLength = 0;
}

__attribute__((weak)) bool sItemManager::cShop::setGoodsList(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cShop::setGoodsList")
    return {};
}

u32 sItemManager::getItemListNum() {
    if (mpItemParamList != nullptr) {
        return mpItemParamList->getListNum();
    } else {
        return 0;
    }
}

rItemList::rItemParam* sItemManager::getItemParamByIndex(u32 index) {
    if (mpItemParamList != nullptr) {
        return mpItemParamList->getItemListByIndex(index);
    } else {
        return nullptr;
    }
}

sItemManager::cItemBag* sItemManager::setLinkItem(nCharacterData::ITEM_BAG_TYPE no) {
    if (static_cast<unsigned int>(no) < mBag.mLength) {
        return static_cast<cItemBag*>(mBag.mpArray[no]);
    } else {
        return nullptr;
    }
}

nCharacterData::ITEM_BAG_TYPE sItemManager::getItemBagTypeToServer(nItem::E_STORAGE_TYPE type) {
    switch (static_cast<unsigned int>(type - 1)) {
        case 0:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 1:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 2:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 6:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 10:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 11:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 12:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 14:
        {
            return nCharacterData::ITEM_BAG_TYPE_POST;
        }
        case 15:
        {
            return nCharacterData::ITEM_BAG_TYPE_STORAGE;
        }
        case 16:
        {
            return nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
        }
        case 18:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 19:
        {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
        case 22:
        {
            return nCharacterData::ITEM_BAG_TYPE_TEMPORARY;
        }
        case 29:
        {
            return nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE;
        }
        case 30:
        {
            return nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01;
        }
        default:
        {
            return nCharacterData::ITEM_BAG_TYPE_MAX;
        }
    }
}

void* sItemManager::stRequest::operator new(size_t sz, u32 align) {
    return sItemManager::stRequest::getAllocator()->memAlloc(sz, align, sItemManager::stRequest::DTI.getID());
}

void sItemManager::cItemBag::deleteSortDataCore(u32 cateIdx, cItemParam* pDst, s32 eraseSlot) {
    if (mItem[cateIdx].find(pDst) >= 0) {
        return;
    }
    if (pDst->getUID()[0] == '\0') {
        return;
    }
    s32 eraseSortSlot = -1;
    if (eraseSlot < 0) {
        eraseSortSlot = mItemSortData[cateIdx].find(pDst);
    } else {
        eraseSortSlot = eraseSlot;
    }
    if (eraseSortSlot >= 0 && mItemSortData[cateIdx].length() > static_cast<u32>(eraseSortSlot)) {
        mItemSortData[cateIdx].erase(eraseSortSlot);
        mItemSortData[cateIdx].insert(&mItemSortDummy, eraseSlot);
    }
}

void sItemManager::cItemBag::deleteSortDataToItemList(u32 cateIdx, cItemParam* pDst) {
    s32 eraseSortSlot = mItemSortData[cateIdx].find(pDst);
    if (eraseSortSlot >= 0) {
        if (pDst->getUID()[0] != '\0') {
            mItemSortData[cateIdx].erase(eraseSortSlot);
            mItemSortData[cateIdx].insert(&mItemSortDummy, eraseSortSlot);
        }
    }
}

bool sItemManager::cItemBag::moveItems(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::checkItem(sItemManager::stRequest* pReq) {
    u32 index = 0;
    MT_CTSTR UID = reinterpret_cast<MT_CTSTR>(pReq->mpParam[0]);
    u32 ItemNum = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[1]));
    if (!searchItemUID(UID, &index)) {
        return false;
    }
    cItemParam* pParam = getItemParam(index);
    if (pParam == nullptr) {
        return false;
    }
    rItemList::rItemParam* pResParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
    if (pResParam == nullptr) {
        return false;
    }
    u32 stackMax = pResParam->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(mTargetNo));
    if (stackMax != 0) {
        u32 num = pParam->getItemNum();
        if (num >= ItemNum) {
            return true;
        }
    }
    return false;
}

bool sItemManager::cItemBag::useItem(sItemManager::stRequest* pReq) {
    u32 index = 0;
    u32 num = 0;
    MT_CTSTR UID = reinterpret_cast<MT_CTSTR>(pReq->mpParam[0]);
    u32 ItemNum = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[1]));
    if (searchItemUID(UID, &index)) {
        cItemParam* pParam = getItemParam(index);
        if (pParam != nullptr) {
            rItemList::rItemParam* prParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
            u32 stackMax = (prParam != nullptr) ? prParam->getStackMax(static_cast<nCharacterData::ITEM_BAG_TYPE>(getTargetNo())) : 0;
            if (stackMax != 0) {
                num = pParam->getItemNum();
                if (num > stackMax) {
                    num = stackMax;
                }
                u32 slotNo = pParam->getSlotNo();
                if (slotNo != 0) {
                    slotNo--;
                    if (num >= ItemNum) {
                        num -= ItemNum;
                        if (num == 0) {
                            ITEM_CATEGORY category = getStorageCategotyToItemCategory(prParam->getItemCategory());
                            u32 cateIdx = getStorageCategoryIndex(category);
                            mItem[cateIdx].at(slotNo)->init(0);
                            sortSpaceSlot(cateIdx);
                            removeList(index);
                        } else {
                            if (num > stackMax) {
                                num = stackMax;
                            }
                            pParam->setItemNum(num);
                            pParam->setItemLocalNum(num);
                        }
                    } else {
                        ITEM_CATEGORY category = getStorageCategotyToItemCategory(prParam->getItemCategory());
                        u32 cateIdx = getStorageCategoryIndex(category);
                        deleteSortDataToItemList(cateIdx, mItem[cateIdx].at(slotNo));
                        mItem[cateIdx].at(slotNo)->init(0);
                        removeList(index);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool sItemManager::cItemBag::deleteItem(sItemManager::stRequest* pReq) {
    return useItem(pReq);
}

bool sItemManager::cItemBag::slotControlItem(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::addGatheringItems(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::addDropItems(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::addPawnExpeditionRewardDropItems(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::deliverItem(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::getRewardBoxItem(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::startCraft(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

bool sItemManager::cItemBag::getCraftItem(sItemManager::stRequest* pReq) {
    resetItemListCommon(pReq);
    return true;
}

__attribute__((weak)) cContextInstHm* sItemManager::cItemBag::upGradeEquipChange(MT_CTSTR UID, sItemManager::cItemBag::UPGRADE_RESULT& result, bool isUpGrade) {
    DDON_STUB("sItemManager::cItemBag::upGradeEquipChange")
    return nullptr;
}

bool sItemManager::cItemBag::startCraftUpGrade(sItemManager::stRequest* pReq) {
    UPGRADE_RESULT result;
    cCraftUpGradeData CraftData = *static_cast<cCraftUpGradeData*>(pReq->mpParam[0]);
    upGradeEquipChange(reinterpret_cast<MtString*>(reinterpret_cast<char*>(&CraftData) + 0x10)->ptr(), result, true);
    return true;
}

__attribute__((weak)) bool sItemManager::cItemBag::startCraftElementAttach(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::startCraftElementAttach")
    return {};
}

__attribute__((weak)) bool sItemManager::cItemBag::startCraftElementDetach(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::startCraftElementDetach")
    return {};
}

__attribute__((weak)) bool sItemManager::cItemBag::startCraftColorChange(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::startCraftColorChange")
    return {};
}

__attribute__((weak)) bool sItemManager::cItemBag::setEquip(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::cItemBag::setEquip")
    return {};
}

bool sItemManager::cItemBag::changeJob(sItemManager::stRequest* pReq) {
    cChangeJob* pJob = static_cast<cChangeJob*>(pReq->mpParam[0]);
    cContextInstHm* pContext = nullptr;
    cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    if (pBag == nullptr) {
        return false;
    }
    const S2CCharacterEquipInfoVec* pEquipList;
    if (pJob->getPawnId() == 0) {
        pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext == nullptr) {
            return false;
        }
        nUserSession::CPacket_S2C_CHANGE_JOB_RES* pPacket = static_cast<nUserSession::CPacket_S2C_CHANGE_JOB_RES*>(sItemManager::getInstance()->mJobParam.getPacket());
        pEquipList = &pPacket->CharacterEquipList();
    } else {
        pContext = sContextManager::getInstance()->getMyPawnContext(pJob->getPawnId(), 0);
        nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES* pPacket = static_cast<nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES*>(sItemManager::getInstance()->mJobParam.getPacket());
        pEquipList = &pPacket->CharacterEquipList();
    }
    const S2CCharacterEquipInfoVec& equipList = *pEquipList;
    for (u32 i = 0; i < equipList.length(); i++) {
        CDataS2CCharacterEquipInfo* pInfo = equipList.at(i);
        if (pInfo == nullptr) {
            continue;
        }
        u8 equipType = 0;
        if (pInfo->m_ucEquipType == 2) {
            equipType = 1;
        }
        u32 category = pInfo->m_ucEquipCategory;
        if (category == 0 || category > 15) {
            continue;
        }
        u32 ItemNo = 0;
        cItemParam* pItem = nullptr;
        if (pInfo->m_wstrEquipItemUID[0] != '\0') {
            u32 index = 0;
            if (!pBag->searchItemUID(pInfo->m_wstrEquipItemUID, &index)) {
                continue;
            }
            pItem = pBag->getItemParam(index);
            if (pItem == nullptr) {
                continue;
            }
            ItemNo = pItem->getItemNo();
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(ItemNo);
            if (pParam == nullptr) {
                continue;
            }
            if (pParam->mCategory != rItemList::CATEGORY_ARMS) {
                continue;
            }
            if (!pParam->isCanEquip(category)) {
                continue;
            }
        }
        if (pJob->getPawnId() == 0) {
            sGame::getInstance()->mCharData.getEquip().setEquip(category, ItemNo, equipType);
        }
        cItemParam tmpItemParam;
        if (ItemNo == 0) {
            tmpItemParam.setItemNo(0);
            pItem = &tmpItemParam;
        }
        cContextInterface::getContextEquip(pContext).setEquip(category, equipType, pItem);
    }
    if (pContext != nullptr) {
        cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pInfo != nullptr) {
            uHuman* pOwner = pInfo->getOwner();
            if (pOwner != nullptr && (pOwner->mIsPlayer || pOwner->mIsPawn)) {
                for (u32 i = 0; i < equipList.length(); i++) {
                    CDataS2CCharacterEquipInfo* pEquipInfo = equipList.at(i);
                    if (pEquipInfo != nullptr) {
                        u32 category = pEquipInfo->m_ucEquipCategory;
                        u32 type = pEquipInfo->m_ucEquipType;
                        if (type > 0) {
                            type--;
                        }
                        pOwner->callbackEquip(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category), static_cast<nCharacterData::EQUIP_TYPE>(type));
                    }
                }
            }
        }
    }
    return true;
}

bool sItemManager::cItemBag::getAreaMasterSupply(sItemManager::stRequest* pReq) {
    return true;
}

void sItemManager::cItemBag::setBusy(bool isBusy, s32 err_code) {
    mIsBusy = isBusy;
    mResult = err_code;
}

void sItemManager::cShop::setBusy(bool isBusy, s32 err_code) {
    mIsBusy = isBusy;
    mResult = err_code;
}

void sItemManager::cShop::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpGoodsList", reinterpret_cast<MtObject* *>(&mpGoodsList), 0u, 0u);
}

void sItemManager::getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE type, CommonU32Vec& list) {
    static const u32 fillter_all_list_table[7] = { 0, 1, 2, 3, 4, 5, 6 };
    static const u32 fillter_craft_list_table[5] = { 6, 5, 2, 0, 1 };
    static const u32 fillter_deliver_list_table[3] = { 0, 1, 2 };
    static const u32 fillter_shop_list_table[3] = { 0, 1, 2 };
    static const u32 fillter_equip_list_table[3] = { 0, 1, 2 };
    static const u32 fillter_post_list_table[4] = { 0, 1, 2, 4 };
    static const u32 fillter_baggage_free_list_table[6] = { 0, 1, 2, 4, 5, 6 };
    static const u32 fillter_baggage_list_table[6] = { 0, 1, 2, 4, 5, 6 };
    static const u32 fillter_itemlist_list_table[3] = { 0, 1, 2 };
    static const u32 fillter_login_list_table[4] = { 0, 1, 2, 3 };
    typedef struct {
        const u32* mpTable;
        u32 mNum;
    } TABLE_DATA;
    static const TABLE_DATA storage_list_table[10] = {
        { fillter_all_list_table, 7 },
        { fillter_craft_list_table, 5 },
        { fillter_deliver_list_table, 3 },
        { fillter_shop_list_table, 3 },
        { fillter_equip_list_table, 3 },
        { fillter_post_list_table, 4 },
        { fillter_baggage_free_list_table, 6 },
        { fillter_baggage_list_table, 6 },
        { fillter_itemlist_list_table, 3 },
        { fillter_login_list_table, 4 },
    };
    if (static_cast<u32>(type) < sItemManager::STORAGE_FILLTER_TYPE_NUM) {
        for (u32 i = 0; i < storage_list_table[type].mNum; ++i) {
            const u32* pTable = storage_list_table[type].mpTable;
            CDataCommonU32* pData = new (16u) CDataCommonU32(pTable[i]);
            if (pData != nullptr) {
                list.add(pData);
            }
        }
    }
}

bool sItemManager::isInGameLimitBagType(nCharacterData::ITEM_BAG_TYPE type, sItemManager::LIMIT_TYPE limit) {
    if (static_cast<int>(type) <= 6) {
        if (limit == LIMIT_TYPE_IN) {
            if (static_cast<unsigned int>(type - 5) > 1) {
                if (type != nCharacterData::ITEM_BAG_TYPE_TEMPORARY) {
                    if ((type == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) && !sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                        return false;
                    }
                    return true;
                }
            }
        } else {
            if (limit == LIMIT_TYPE_OUT) {
                return type != nCharacterData::ITEM_BAG_TYPE_TEMPORARY;
            }
        }
    }
    return false;
}

bool sItemManager::cItemBag::isCategoryOverFlow(u32 itemNo, u32 Num) {
    if (sItemManager::getInstance()->mpItemParamList != nullptr) {
        rItemList::rItemParam* prItemParam = sItemManager::getInstance()->mpItemParamList->getItemList(itemNo);
        if (prItemParam != nullptr) {
            if (prItemParam->mCategory == 4) {
                return true;
            } else {
                if (prItemParam->mCategory == 1) {
                    u32 v0_11 = prItemParam->getItemParamNum();
                    if (v0_11 != 0) {
                        for (unsigned int i0_10 = 0;;) {
                            rItemList::rParam* t0 = prItemParam->getItemParam(i0_10);
                            if (t0 != nullptr) {
                                if (t0->mKindType == 124) {
                                    return true;
                                }
                            }
                            if ((i0_10 + 1u) < v0_11) {
                                i0_10 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    u32 t1 = getItemAddMaxNum(itemNo);
    return t1 >= Num;
}

void sItemManager::cItemBag::sortStrageItem(sItemManager::cItemBag::ITEM_CATEGORY category, sItemManager::cSortParam::SORT_TYPE sortType, sItemManager::cSortParam::SORT_DIR sortDir) {
    u32 index = getStorageCategoryIndex(category);
    mSortParam[index].mSortType = sortType;
    mSortParam[index].mSortDir = sortDir;
    
    switch (mSortParam[index].mSortType) {
    case cSortParam::SORT_TYPE_ID:
    default:
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByItemId), sortDir);
        break;
    case cSortParam::SORT_TYPE_NAME:
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByName), sortDir);
        break;
    case cSortParam::SORT_TYPE_GRADE:
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByGrade), sortDir);
        break;
    case cSortParam::SORT_TYPE_RANK:
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByRank), sortDir);
        break;
    case cSortParam::SORT_TYPE_SELL:
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortBySell), sortDir);
        break;
    case cSortParam::SORT_TYPE_CATEGORY:
        switch (category) {
        case ITEM_CATEGORY_USE_ITEM:
            mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByUseItemCategory), sortDir);
            break;
        case ITEM_CATEGORY_MATERIAL_ITEM:
            mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByMaterialItemCategory), sortDir);
            break;
        case ITEM_CATEGORY_ARMS_ITEM:
            mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByArmsItemCategory), sortDir);
            break;
        case ITEM_CATEGORY_KEY_ITEM:
        case ITEM_CATEGORY_JOB_ITEM:
            mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByItemId), sortDir);
            break;
        default:
            break;
        }
        break;
    case cSortParam::SORT_TYPE_MATERIAL_PRI:
    case cSortParam::SORT_TYPE_WEAPON_PRI:
        for (u32 i = 0; i < mItemSortData[index].length(); i++) {
            cItemParam* pItemParam = mItemSortData[index].at(i);
            if (pItemParam && pItemParam->getUID()[0] != '\0') {
                if (pItemParam->getItemCategory() < 8) {
                    if (mSortParam[index].mSortType == cSortParam::SORT_TYPE_MATERIAL_PRI) {
                        pItemParam->setCustomSort(customSortPrioMaterial[pItemParam->getItemCategory()]);
                    } else {
                        pItemParam->setCustomSort(customSortPrioEquip[pItemParam->getItemCategory()]);
                    }
                } else {
                    pItemParam->setCustomSort(0xff);
                }
            }
        }
        mItemSortData[index].sort(this, static_cast<bool (MtObject::*)(const cItemParam*, const cItemParam*, const u32)>(&cSortParam::sortByCustomSort), sortDir);
        break;
    }
    
    sortSpaceSlot(index);
    sItemManager::getInstance()->setSortBinary(static_cast<nCharacterData::ITEM_BAG_TYPE>(mTargetNo), category, sortType, mItemSortData[index], true);
}

void sItemManager::setSortBinary(nCharacterData::ITEM_BAG_TYPE bagType, sItemManager::cItemBag::ITEM_CATEGORY category, u8 sortType, MtTypedArray<cItemParam>& list, bool isOverWrite) {
    u32 index = getSortBinaryIndex(bagType, category);
    if (index == 0 || index == 10) {
        return;
    }
    if (mSortData[index].mpSortData == nullptr) {
        mSortData[index].mpSortData = static_cast<u16*>(MtMemory::getAllocator(7)->memAlloc(1024, 16));
        if (mSortData[index].mpSortData == nullptr) {
            return;
        }
    }
    if (mSortData[index].mSortType == sortType && !isOverWrite) {
        return;
    }
    memset(mSortData[index].mpSortData, 0, 1024);
    mSortData[index].mIsUpdate = true;
    mSortData[index].mSortType = sortType;
    mSortData[index].mSendSize = list.length();
    mSortData[index].mStorageType = index;
    for (u32 i = 0; i < list.length(); i++) {
        cItemParam* pItem = list.at(i);
        if (pItem != nullptr) {
            mSortData[index].mpSortData[i] = pItem->getSlotNo();
        }
    }
}

MtObject* sItemManager::cGPDetail::MyDTI::newInstance() const {
    return new (16u) sItemManager::cGPDetail;
}

MtObject* sItemManager::stRequest::MyDTI::newInstance() const {
    return new (16u) sItemManager::stRequest;
}

sItemManager::stRequest::stRequest() {
    mStatus = 0;
    mpParam[1] = nullptr;
    mpParam[0] = nullptr;
    mpRecvFunc = static_cast<sItemManager::RECV_FUNC>(0);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 24) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16) = 0;
    mpParent = nullptr;
    mRno2 = 0;
    mResult = false;
    mIsResultCancel = false;
    mType = 0;
    mIsWaitNotice = false;
    mErrCode = 0;
    mRno = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 112) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 96) = 0;
    mpBagParent = nullptr;
}

bool sItemManager::stRequest::isExit(void* ptr) {
    if (ptr == mpParent) {
        return mStatus != 1;
    } else {
        return true;
    }
}

MtObject* sItemManager::MyDTI::newInstance() const {
    return new (16u) sItemManager;
}

void* sItemManager::operator new(size_t sz, u32 align) {
    return sItemManager::getAllocator()->memAlloc(sz, align, sItemManager::DTI.getID());
}

sItemManager::sItemManager() {
    sItemManager::mpInstance = this;
    mpItemParamList = nullptr;
    mRequest.setAutoDelete(true);
    mBag.setAutoDelete(true);
    mEquipList.setAutoDelete(true);
    mSlotControlList.setAutoDelete(true);
    for (u32 i = 0; i < 9; i++) {
        mPoint[i] = 0u;
    }
    mEquipItemSlotNum = 30u;
    mMyPawnSlotNum = 10u;
    mActiveShop = nullptr;
    mShopArcTicket = sArchiveManager::INVALID_TICKET;
    mActiveShop = new cShop;
    setShopBuyLimit(999u);
    mUpGradeItemInBag = 0u;
    mUpGradeItemToPawnId = 0u;
    mUpGradeItemToCharType = 0u;
    mprItemInfoGmd = nullptr;
    mprItemNameGmd = nullptr;
    for (u32 i = 0; i < STORAGE_FILLTER_TYPE_NUM; i++) {
        mUseItemList[i].setAutoDelete(true);
    }
    for (u32 i = 0; i < 12; i++) {
        mSortData[i].setDefaultData();
    }
    initJewelryEquipLimit();
}

sItemManager::~sItemManager() {
    if (mpItemParamList != nullptr) {
        mpItemParamList->release();
        mpItemParamList = nullptr;
    }
    mRequest.deleteAll(true);
    mBag.deleteAll(true);
    mEquipList.deleteAll(true);
    mSlotControlList.deleteAll(true);
    for (u32 i = 0; i < 10; i++) {
        mUseItemList[i].deleteAll(true);
    }
    if (mShopArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mShopArcTicket);
        mShopArcTicket = sArchiveManager::INVALID_TICKET;
    }
    if (mActiveShop != nullptr) {
        delete mActiveShop;
        mActiveShop = nullptr;
    }
    for (u32 i = 0; i < 12; i++) {
        if (mSortData[i].mpSortData != nullptr) {
            MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mSortData[i].mpSortData);
            mSortData[i].mpSortData = nullptr;
        }
    }
}

void sItemManager::loadResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("base");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_ITEM_PARAM"), 1u, false);
    if (t2 != nullptr) {
        t2->addRef();
        mpItemParamList = static_cast<rItemList*>(t2);
        static_cast<rItemList*>(t2)->createIndexTable();
        t2->release();
        mShopArcTicket = sArchiveManager::getInstance()->IssueTicket();
        u32 tagId = rArchiveListArray::convTagId("sg300000");
        sArchiveManager::getInstance()->addTagEx(mShopArcTicket, tagId);
        sArchiveManager::getInstance()->attestationTicket(mShopArcTicket);
    } else {
        mShopArcTicket = sArchiveManager::getInstance()->IssueTicket();
        u32 tagId = rArchiveListArray::convTagId("sg300000");
        sArchiveManager::getInstance()->addTagEx(mShopArcTicket, tagId);
        sArchiveManager::getInstance()->attestationTicket(mShopArcTicket);
    }
}

void sItemManager::releaseResource() {
    if (mpItemParamList != nullptr) {
        mpItemParamList->release();
        mpItemParamList = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mShopArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mShopArcTicket);
            mShopArcTicket = t0;
            cShop* t1 = mActiveShop;
            if (t1 != nullptr) {
                if (t1->mpGoodsList != nullptr) {
                    t1->mpGoodsList->release();
                    t1->mpGoodsList = nullptr;
                }
            }
        } else {
            cShop* t1 = mActiveShop;
            if (t1 != nullptr) {
                if (t1->mpGoodsList != nullptr) {
                    t1->mpGoodsList->release();
                    t1->mpGoodsList = nullptr;
                }
            }
        }
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mShopArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mShopArcTicket);
            mShopArcTicket = t0;
            cShop* t1 = mActiveShop;
            if (t1 != nullptr) {
                if (t1->mpGoodsList != nullptr) {
                    t1->mpGoodsList->release();
                    t1->mpGoodsList = nullptr;
                }
            }
        } else {
            cShop* t1 = mActiveShop;
            if (t1 != nullptr) {
                if (t1->mpGoodsList != nullptr) {
                    t1->mpGoodsList->release();
                    t1->mpGoodsList = nullptr;
                }
            }
        }
    }
}

void sItemManager::releaseGame() {
    initSwitchStorage();
    releaseItemBag();
}

void sItemManager::move() {
    callMethod();
    if (mGPControl.mRepeatWaitTime > 0.0f) {
        mGPControl.mRepeatWaitTime = mGPControl.mRepeatWaitTime - sMain::getInstance()->mDeltaTime;
    }
}

void sItemManager::callMethod() {
    u32 stockNum = mRequest.length();
    u32 length = stockNum;
    u32 index = 0;
    for (u32 i = 0; i < length && index < stockNum; i++) {
        stRequest* pReq = mRequest.at(index);
        if (pReq == nullptr || pReq->mpFunc == nullptr) {
            continue;
        }
        bool result = pReq->getResult();
        if (result) {
            mRequest.erase(static_cast<s32>(index));
            stockNum--;
            continue;
        }
        pReq->mResult = (this->*pReq->mpFunc)(pReq);
        if (!pReq->mResult) {
            break;
        }
        index++;
    }
}

void sItemManager::reset() {
    if (mpItemParamList != nullptr) {
        mpItemParamList->release();
        mpItemParamList = nullptr;
    }
    mRequest.deleteAll(true);
    mBag.deleteAll(true);
    for (u32 i = 0; i < 12; i++) {
        releaseSortBinary(i, false);
    }
}

void sItemManager::releaseSortBinary(u32 index, bool isUpdate) {
    if (mSortData[index].mpSortData == nullptr) {
        return;
    }
    if (isUpdate) {
        if (!mSortData[index].mIsUpdate) {
            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mSortData[index].mpSortData));
            mSortData[index].mpSortData = nullptr;
            mSortData[index].mIsUpdate = false;
        }
    } else {
        MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mSortData[index].mpSortData));
        mSortData[index].mpSortData = nullptr;
        mSortData[index].mIsUpdate = false;
    }
}

__attribute__((weak)) bool sItemManager::getItemListFunc(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::getItemListFunc")
    return {};
}

void sItemManager::getServerStorageList(CommonU8Vec& storageList, nCharacterData::ITEM_BAG_TYPE type) {
    static const u32 bag_type_storage_table[1] = { 16 };
    static const u32 bag_type_pl_table[9] = { 1, 2, 3, 13, 7, 11, 19, 12, 20 };
    static const u32 bag_type_ex_table[1] = { 17 };
    static const u32 bag_type_temp_table[1] = { 23 };
    static const u32 bag_type_post_table[1] = { 15 };
    static const u32 bag_type_baggage_free_table[1] = { 30 };
    static const u32 bag_type_baggage_rental01_table[1] = { 31 };
    typedef struct {
        const u32* mpTable;
        u32 mNum;
    } TABLE_DATA;
    static const TABLE_DATA storage_list_table[7] = {
        { bag_type_storage_table, 1 },
        { bag_type_pl_table, 9 },
        { bag_type_ex_table, 1 },
        { bag_type_temp_table, 1 },
        { bag_type_post_table, 1 },
        { bag_type_baggage_free_table, 1 },
        { bag_type_baggage_rental01_table, 1 },
    };
    for (u32 i = 0; i < storage_list_table[type].mNum; ++i) {
        const u32* pTable = storage_list_table[type].mpTable;
        CDataCommonU8* pData = new (16u) CDataCommonU8(pTable[i]);
        if (pData != nullptr) {
            storageList.add(pData);
        }
    }
}

bool sItemManager::moveItemsFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 myNo = pReq->getParam(2);
    u32 targetNo = pReq->getParam(3);
    if (myNo >= nItem::STORAGE_TYPE_KEY) {
        pReq->mStatus = stRequest::REQ_STATUS_FINISH;
        pReq->mErrCode = -1;
        pReq->mIsWaitNotice = false;
    }
      switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->moveItem(targetNo, *static_cast<MoveItemUIDFromToVec*>(pReq->mpParam[0]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                u32 reqType = 0;
                switch (targetNo) {
                case nItem::STORAGE_TYPE_BAG_USE:
                case nItem::STORAGE_TYPE_BAG_MATERIAL:
                case nItem::STORAGE_TYPE_BAG_EQUIP:
                case nItem::STORAGE_TYPE_BAG_JOB:
                case nItem::STORAGE_TYPE_GROUP_BAG:
                    reqType = 8;
                    break;
                case nItem::STORAGE_TYPE_STORAGE_ALL:
                case nItem::STORAGE_TYPE_GROUP_STORAGE:
                    reqType = 9;
                    break;
                case nItem::STORAGE_TYPE_BAGGAGE_FREE:
                case nItem::STORAGE_TYPE_BAGGAGE_RENTAL01:
                case nItem::STORAGE_TYPE_BAGGAGE_RENTAL02:
                    reqType = 48;
                    break;
                case nItem::STORAGE_TYPE_POST:
                    reqType = 30;
                    break;
                case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
                    reqType = 22;
                    break;
                case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
                    reqType = 49;
                    break;
                }
                pReq->mType = reqType;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_MOVE_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->isResultCancel()) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::checkItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case 0:
    case 1:
        pReq->mStatus = 2;
        pReq->mErrCode = 0;
        return false;
    case 2: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    default:
        return true;
    }
}

bool sItemManager::useItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<uintptr_t>(pReq->mpParam[2]));
    if (targetNo >= nCharacterData::ITEM_BAG_TYPE_MAX) {
        pReq->mStatus = stRequest::REQ_STATUS_FINISH;
        pReq->mErrCode = -1;
        pReq->mIsWaitNotice = false;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ:
            {
                bool isReq = false;
                u32 index = 0;
                rItemList::ITEM_CATEGORY category;
                cItemBag* pBag = setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(targetNo));
                if (pBag != nullptr) {
                    if (pBag->searchItemUID(reinterpret_cast<MT_CTSTR>(pReq->mpParam[0]), &index)) {
                        cItemParam* pItemParam = pBag->getItemParam(index);
                        if (pItemParam != nullptr) {
                            category = pItemParam->getItemCategory();
                            if (category == rItemList::CATEGORY_USE_ITEM || category == rItemList::CATEGORY_MATERIAL_ITEM) {
                                if (targetNo != nCharacterData::ITEM_BAG_TYPE_STORAGE) {
                                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->useBagItem(
                                        reinterpret_cast<MT_CTSTR>(pReq->mpParam[0]),
                                        static_cast<u32>(reinterpret_cast<uintptr_t>(pReq->mpParam[1])));
                                }
                                pReq->mType = 3;
                            }
                        }
                    }
                }
                if (isReq) {
                    pReq->mRno = stRequest::RNO_WAIT;
                    pReq->mpParam[3] = reinterpret_cast<MtObject*>(static_cast<uintptr_t>(
                        sItemManager::getInstance()->getItemIdToUID(
                            reinterpret_cast<MT_CTSTR>(pReq->mpParam[0]),
                            static_cast<u32>(reinterpret_cast<uintptr_t>(pReq->mpParam[2])))));
                    pReq->mIsWaitNotice = true;
                } else {
                    pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                    pReq->mErrCode = -1;
                    pReq->mIsWaitNotice = false;
                }
            }
            break;
        case stRequest::RNO_WAIT:
            {
                sNetworkExt::NET_STAT stat;
                if (targetNo == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(99);
                } else {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(94);
                }
                if (stat != sNetworkExt::NET_STAT_REQ) {
                    if (stat == sNetworkExt::NET_STAT_ERROR) {
                        pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                        pReq->mErrCode = -1;
                        pReq->mIsWaitNotice = false;
                    } else {
                        pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                        pReq->mErrCode = 0;
                    }
                }
            }
            break;
        default:
            break;
        }
        return false;
    case stRequest::REQ_STATUS_FINISH:
        if (pReq->mIsWaitNotice) {
            return false;
        }
        {
            MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
            sItemManager::RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
            (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
            if (!pReq->mIsResultCancel) {
                MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
                sItemManager::RECV_FUNC pFunc = pReq->mpRecvFunc;
                (pParent->*pFunc)(pReq);
            }
        }
        break;
    default:
        break;
    }
    return true;
}

__attribute__((weak)) bool sItemManager::useItemsFunc(sItemManager::stRequest* pReq) {
    DDON_STUB("sItemManager::useItemsFunc")
    return {};
}

bool sItemManager::deleteItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[2]));
    if (targetNo > 6) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->consumeStorageItem(*static_cast<StorageItemUIDListVec*>(pReq->mpParam[0]));
            switch (targetNo) {
            case 0:
                pReq->mType = 5;
                break;
            case 2:
                pReq->mType = 23;
                break;
            case 1:
            case 3:
                pReq->mType = 4;
                break;
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearConsumeStorageItemList();
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CONSUME_STORAGE_ITEM)) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::slotControlItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 myNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[2]));
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[3]));
    if (myNo > nItem::STORAGE_TYPE_NO_USE_2) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->exchangeSlotItem(targetNo, *static_cast<MoveItemUIDFromToVec*>(pReq->mpParam[0]));
            switch (targetNo) {
            case nItem::STORAGE_TYPE_GROUP_BAG:
                pReq->mType = 8;
                break;
            case nItem::STORAGE_TYPE_GROUP_STORAGE:
                pReq->mType = 9;
                break;
            case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
                pReq->mType = 22;
                break;
            case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
                pReq->mType = 49;
                break;
            }
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_MOVE_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::addGatheringItemsFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            cItemBag::cGatheringItemData GatherData = *static_cast<cItemBag::cGatheringItemData*>(pReq->mpParam[0]);
            CDataStageLayoutID SLID = nLayout::createStageLayoutId(GatherData.mStageId, GatherData.mLayerNo, GatherData.mGroupId);
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGatheringItem(SLID, GatherData.mPosId, *static_cast<GatheringItemGetRequestVec*>(pReq->mpParam[1]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mType = 1;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_GATHERING_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::addDropItemsFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            cItemBag::cGatheringItemData GatherData = *static_cast<cItemBag::cGatheringItemData*>(pReq->mpParam[0]);
            CDataStageLayoutID SLID = nLayout::createStageLayoutId(GatherData.mStageId, GatherData.mLayerNo, GatherData.mGroupId);
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItem(SLID, GatherData.mPosId, *static_cast<GatheringItemGetRequestVec*>(pReq->mpParam[1]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mType = 2;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_DROP_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::addPawnExpeditionRewardDropsFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case 0:
    case 1:
        pReq->mStatus = 1;
        if (pReq->mRno == 1) {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(552);
            if (stat == 1) {
                return false;
            }
            if (stat != 4) {
                pReq->mStatus = 2;
                pReq->mErrCode = 0;
                return false;
            }
        } else if (pReq->mRno == 0) {
            cItemBag::cGatheringItemData* pGatherData = static_cast<cItemBag::cGatheringItemData*>(pReq->mpParam[0]);
            GatheringItemGetRequestVec* pItemList = static_cast<GatheringItemGetRequestVec*>(pReq->mpParam[1]);
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionRewardDropItem(pGatherData->mStageId, pGatherData->mGroupId, pGatherData->mPosId, *pItemList)) {
                pReq->mRno = 1;
                pReq->mType = 51;
                pReq->mIsWaitNotice = true;
                return false;
            }
        } else {
            return false;
        }
        pReq->mStatus = 2;
        pReq->mErrCode = -1;
        pReq->mIsWaitNotice = false;
        return false;
    case 2:
        if (pReq->mIsWaitNotice) {
            return false;
        }
        (static_cast<MtObject*>(pReq->mpBagParent)->*pReq->mpBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            (static_cast<MtObject*>(pReq->mpParent)->*pReq->mpRecvFunc)(pReq);
        }
        return true;
    default:
        return true;
    }
}

bool sItemManager::deliverItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[3]));
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            u32 scheduleId = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[0]));
            u16 processNo = static_cast<u16>(reinterpret_cast<u64>(pReq->mpParam[2]));
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deliverItem(scheduleId, processNo, *reinterpret_cast<ItemUIDListVec*>(pReq->mpParam[1]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_DELIVER_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                bool isReq = false;
                CommonU8Vec storageList;
                storageList.setAutoDelete(true);
                getServerStorageList(storageList, static_cast<nCharacterData::ITEM_BAG_TYPE>(targetNo));
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStorageItemList(storageList);
                storageList.deleteAll(true);
                if (isReq) {
                    pReq->mRno = stRequest::RNO_DEBUG_ITEM_ADD;
                } else {
                    pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                    pReq->mErrCode = -1;
                }
                break;
            }
            }
            break;
        }
        case stRequest::RNO_DEBUG_ITEM_ADD: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_STORAGE_ITEM_LIST);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                pReq->mpParam[0] = pReq->mpParam[3];
                pReq->mpBagFunc = reinterpret_cast<RECV_FUNC2>(&cItemBag::getItemList);
                break;
            }
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    }
    return true;
}

bool sItemManager::getRewardBoxItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[2]));
    bool isNormalReward = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[3])) == 0;
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            u32 listNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[0]));
            if (isNormalReward) {
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRewardBoxItem(listNo, *reinterpret_cast<GetRewardBoxItemVec*>(pReq->mpParam[1]));
            } else {
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardItem(listNo, *reinterpret_cast<GetRewardBoxItemVec*>(pReq->mpParam[1]));
            }
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            u32 com_id = isNormalReward ? cNetGameServer::COM_GET_REWARD_BOX_ITEM : cNetGameServer::COM_GET_CYCLE_CONTENTS_REWARD_ITEM;
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(com_id);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                bool isReq = false;
                CommonU8Vec storageList;
                storageList.setAutoDelete(true);
                getServerStorageList(storageList, static_cast<nCharacterData::ITEM_BAG_TYPE>(targetNo));
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStorageItemList(storageList);
                storageList.deleteAll(true);
                if (isReq) {
                    pReq->mRno = stRequest::RNO_DEBUG_ITEM_ADD;
                } else {
                    pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                    pReq->mErrCode = -1;
                }
                break;
            }
            }
            break;
        }
        case stRequest::RNO_DEBUG_ITEM_ADD: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_STORAGE_ITEM_LIST);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                pReq->mpParam[0] = pReq->mpParam[2];
                pReq->mpBagFunc = reinterpret_cast<RECV_FUNC2>(&cItemBag::getItemList);
                break;
            }
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    }
    return true;
}

bool sItemManager::startCraftFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cItemBag::cCraftStartData CraftData = *static_cast<cItemBag::cCraftStartData*>(pReq->mpParam[0]);
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startCraft(CraftData.getRecipeId(), *static_cast<CraftMaterialVec*>(pReq->mpParam[1]), CraftData.getToppingUID(), CraftData.getMainPawnId(), *static_cast<CraftSupportPawnIDVec*>(pReq->mpParam[2]), CraftData.getCreateCount());
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_START_CRAFT);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    }
    return true;
}

bool sItemManager::getCraftItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[1]));
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            u32 serverTarget = getItemBagGroupeType(static_cast<nCharacterData::ITEM_BAG_TYPE>(targetNo));
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftProduct(static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[0])), serverTarget, 0);
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CRAFT_PRODUCT);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                bool isReq = false;
                CommonU8Vec storageList;
                storageList.setAutoDelete(true);
                getServerStorageList(storageList, static_cast<nCharacterData::ITEM_BAG_TYPE>(targetNo));
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStorageItemList(storageList);
                storageList.deleteAll(true);
                if (isReq) {
                    pReq->mRno = stRequest::RNO_DEBUG_ITEM_ADD;
                } else {
                    pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                    pReq->mErrCode = -1;
                }
                break;
            }
            }
            break;
        }
        case stRequest::RNO_DEBUG_ITEM_ADD: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_STORAGE_ITEM_LIST);
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default: {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                pReq->mpParam[0] = pReq->mpParam[1];
                pReq->mpBagFunc = reinterpret_cast<RECV_FUNC2>(&cItemBag::getItemList);
                break;
            }
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    }
    return true;
}

nItem::E_STORAGE_TYPE sItemManager::getItemBagGroupeType(nCharacterData::ITEM_BAG_TYPE type) {
    if (static_cast<int>(type) <= 6) {
        return elf_convTable_1bf4500[type];
    } else {
        return nItem::STORAGE_TYPE_INVALID;
    }
}

bool sItemManager::startCraftUpGradeFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cItemBag::cCraftUpGradeData CraftData = *static_cast<cItemBag::cCraftUpGradeData*>(pReq->mpParam[0]);
            u32 index = 0;
            u32 bagType = getBagTypeToUID(CraftData.getUID(), &index);
            mUpGradeItemInBag = bagType;
            mUpGradeItemToPawnId = 0;
            mUpGradeItemToCharType = 0;
            mUpGradeItemUID = "";
            if (bagType != nCharacterData::ITEM_BAG_TYPE_MAX) {
                cItemBag* pBag = setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(bagType));
                if (pBag != nullptr) {
                    cItemParam* pItemSlotParam = pBag->getItemParam(index);
                    if (pItemSlotParam != nullptr) {
                        if (pItemSlotParam->isEquip()) {
                            mUpGradeItemToPawnId = pItemSlotParam->mEquipCharID;
                            mUpGradeItemToCharType = pItemSlotParam->getEquipCharType();
                            mUpGradeItemUID = CraftData.getUID();
                        }
                    }
                }
            }
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEquipGradeUp(CraftData.getUID(), *static_cast<CraftMaterialVec*>(pReq->mpParam[1]), CraftData.getMainPawnId(), *static_cast<CraftSupportPawnIDVec*>(pReq->mpParam[2]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_START_EQUIP_GRADE_UP);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::startCraftElementAttachFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cItemBag::cCraftUpGradeData CraftData = *static_cast<cItemBag::cCraftUpGradeData*>(pReq->mpParam[0]);
            u32 index = 0;
            u32 bagType = getBagTypeToUID(CraftData.getUID(), &index);
            mUpGradeItemInBag = bagType;
            mUpGradeItemToPawnId = 0;
            mUpGradeItemToCharType = 0;
            mUpGradeItemUID = "";
            if (bagType != nCharacterData::ITEM_BAG_TYPE_MAX) {
                cItemBag* pBag = setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(bagType));
                if (pBag != nullptr) {
                    cItemParam* pItemSlotParam = pBag->getItemParam(index);
                    if (pItemSlotParam != nullptr) {
                        if (pItemSlotParam->isEquip()) {
                            mUpGradeItemToPawnId = pItemSlotParam->mEquipCharID;
                            mUpGradeItemToCharType = pItemSlotParam->getEquipCharType();
                            mUpGradeItemUID = CraftData.getUID();
                        }
                    }
                }
            }
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startAttachElement(CraftData.getUID(), *static_cast<CraftElementVec*>(pReq->mpParam[1]), CraftData.getMainPawnId(), *static_cast<CraftSupportPawnIDVec*>(pReq->mpParam[2]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_START_ATTACH_ELEMENT);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::startCraftElementDetachFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cItemBag::cCraftUpGradeData CraftData = *static_cast<cItemBag::cCraftUpGradeData*>(pReq->mpParam[0]);
            u32 index = 0;
            u32 bagType = getBagTypeToUID(CraftData.getUID(), &index);
            mUpGradeItemInBag = bagType;
            mUpGradeItemToPawnId = 0;
            mUpGradeItemToCharType = 0;
            mUpGradeItemUID = "";
            if (bagType != nCharacterData::ITEM_BAG_TYPE_MAX) {
                cItemBag* pBag = setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(bagType));
                if (pBag != nullptr) {
                    cItemParam* pItemSlotParam = pBag->getItemParam(index);
                    if (pItemSlotParam != nullptr) {
                        if (pItemSlotParam->isEquip()) {
                            mUpGradeItemToPawnId = pItemSlotParam->mEquipCharID;
                            mUpGradeItemToCharType = pItemSlotParam->getEquipCharType();
                            mUpGradeItemUID = CraftData.getUID();
                        }
                    }
                }
            }
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startDetachElement(CraftData.getUID(), *static_cast<CraftElementVec*>(pReq->mpParam[1]), CraftData.getMainPawnId(), *static_cast<CraftSupportPawnIDVec*>(pReq->mpParam[2]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_START_DETACH_ELEMENT);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

bool sItemManager::startCraftColorChangeFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cItemBag::cCraftColorChange CraftData = *static_cast<cItemBag::cCraftColorChange*>(pReq->mpParam[0]);
            u32 index = 0;
            u32 bagType = getBagTypeToUID(CraftData.getUID(), &index);
            mUpGradeItemInBag = bagType;
            mUpGradeItemToPawnId = 0;
            mUpGradeItemToCharType = 0;
            mUpGradeItemUID = "";
            if (bagType != nCharacterData::ITEM_BAG_TYPE_MAX) {
                cItemBag* pBag = setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(bagType));
                if (pBag != nullptr) {
                    cItemParam* pItemSlotParam = pBag->getItemParam(index);
                    if (pItemSlotParam != nullptr) {
                        if (pItemSlotParam->isEquip()) {
                            mUpGradeItemToPawnId = pItemSlotParam->mEquipCharID;
                            mUpGradeItemToCharType = pItemSlotParam->getEquipCharType();
                            mUpGradeItemUID = CraftData.getUID();
                        }
                    }
                }
            }
            isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEquipColorChange(CraftData.getUID(), CraftData.getColor(), *static_cast<CraftColorantVec*>(pReq->mpParam[1]), CraftData.getMainPawnId(), *static_cast<CraftSupportPawnIDVec*>(pReq->mpParam[2]));
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_START_EQUIP_COLOR_CHANGE);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        break;
    }
    }
    return true;
}

s32 sItemManager::getItemSysLogCallSub(CItemUpdateResult* pData) {
    if (pData != nullptr) {
        u8 t0 = pData->m_ItemInfo.m_ucStorageType;
        if (t0 <= 33) {
            if (((0x2E09BB88Eul >> (t0 & 63)) & 1ul) != 0) {
                if (static_cast<unsigned int>(t0 - 1) <= 30) {
                    unsigned int t1 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 1; case 1u: return 1; case 2u: return 1; case 3u: return 7; case 4u: return 7; case 5u: return 7; case 6u: return 1; case 7u: return 7; case 8u: return 7; case 9u: return 7; case 10u: return 1; case 11u: return 1; case 12u: return 1; case 13u: return 7; case 14u: return 4; case 15u: return 0; case 16u: return 2; case 17u: return 7; case 18u: return 1; case 19u: return 1; case 20u: return 7; case 21u: return 7; case 22u: return 3; case 23u: return 7; case 24u: return 7; case 25u: return 7; case 26u: return 7; case 27u: return 7; case 28u: return 7; case 29u: return 5; case 30u: return 6; default: return 1; } }(static_cast<unsigned int>(t0 - 1));
                    if (((0x604DDC47ul >> (static_cast<unsigned int>(t0 - 1) & 63)) & 1ul) != 0) {
                        u32 t2 = mBag.mLength;
                        if (t1 < t2) {
                            MtObject* * t3 = mBag.mpArray;
                            MtObject* t4 = t3[t1];
                            if (t4 != nullptr) {
                                u32 itemNum = pData->m_ItemInfo.m_unItemNum;
                                u32 index = 0;
                                if (static_cast<sItemManager::cItemBag*>(t4)->searchItemUID(pData->m_ItemInfo.m_wstrUID.ptr(), &index)) {
                                    cItemBag* pBag = static_cast<cItemBag*>(t4);
                                    if (pBag->mItemList.mpArray[index] != nullptr) {
                                        if (static_cast<sItemManager::cItemParamList*>(pBag->mItemList.mpArray[index])->getItemParam() != nullptr) {
                                            return static_cast<s32>(itemNum - static_cast<sItemManager::cItemParamList*>(pBag->mItemList.mpArray[index])->getItemParam()->mItemParam.mItemNum_Guard);
                                        }
                                    }
                                }
                                return static_cast<s32>(itemNum);
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) void sItemManager::getItemSysLogCall(void* packet) {
    DDON_STUB("sItemManager::getItemSysLogCall")
    /* stub */
}

void sItemManager::addGoldToServer(u32 addNum, u32 totalNum, u32 type, u32 extraNum, bool isLog) {
    switch (type - 1u) {
        case 0:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(1u, static_cast<s32>(addNum), static_cast<s32>(extraNum));
            mPoint[1] = totalNum;
            if (totalNum > 0x7A11Fu) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(8);
                if (static_cast<int>(addNum) > 0) {
                    if (isLog) {
                        sChat* t0 = sChat::getInstance();
                        t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 128u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    }
                }
            } else {
                if (static_cast<int>(addNum) > 0) {
                    if (isLog) {
                        sChat* t0 = sChat::getInstance();
                        t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 128u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    }
                }
            }
            break;
        }
        case 1:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(2u, static_cast<s32>(addNum), static_cast<s32>(extraNum));
            mPoint[2] = totalNum;
            if (static_cast<int>(addNum) > 0) {
                if (isLog) {
                    sChat* t1 = sChat::getInstance();
                    t1->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 129u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 2:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(3u, static_cast<s32>(addNum), static_cast<s32>(extraNum));
            mPoint[3] = totalNum;
            if (static_cast<int>(addNum) > 0) {
                if (isLog) {
                    sChat* t2 = sChat::getInstance();
                    t2->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 130u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 3:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(5u, static_cast<s32>(addNum), static_cast<s32>(extraNum));
            mPoint[4] = totalNum;
            if (static_cast<int>(addNum) > 0) {
                if (isLog) {
                    sChat* t3 = sChat::getInstance();
                    t3->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 190u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 4:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(4u, static_cast<s32>(addNum), 0);
            mPoint[5] = totalNum;
            if (static_cast<int>(addNum) > 0) {
                if (isLog) {
                    sChat* t4 = sChat::getInstance();
                    t4->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 189u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 5:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(6u, static_cast<s32>(addNum), static_cast<s32>(extraNum));
            mPoint[6] = totalNum;
            if (static_cast<int>(addNum) > 0) {
                if (isLog) {
                    sChat* t5 = sChat::getInstance();
                    t5->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 229u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(addNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 7:
        {
            mPoint[8] = totalNum;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sItemManager::subGoldToServer(u32 subNum, u32 totalNum, u32 type, bool isLog) {
    switch (type - 1u) {
        case 0:
        {
            mPoint[1] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t0 = sChat::getInstance();
                    t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 201u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 1:
        {
            mPoint[2] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t1 = sChat::getInstance();
                    t1->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 200u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 2:
        {
            mPoint[3] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t2 = sChat::getInstance();
                    t2->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 199u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 3:
        {
            mPoint[4] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t3 = sChat::getInstance();
                    t3->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 197u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 4:
        {
            mPoint[5] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t4 = sChat::getInstance();
                    t4->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 198u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 5:
        {
            mPoint[6] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t5 = sChat::getInstance();
                    t5->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 231u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<s32>(subNum), static_cast<s32>(totalNum), 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        case 7:
        {
            mPoint[8] = totalNum;
            if (subNum != 0) {
                if (isLog) {
                    sChat* t6 = sChat::getInstance();
                    MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 238u);
                    t6->addMessage(t7, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 114u), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void sItemManager::setGoldToServer(u32 totalNum, u32 type) {
    switch (type - 1u) {
        case 0:
        {
            mPoint[1] = totalNum;
            break;
        }
        case 1:
        {
            mPoint[2] = totalNum;
            break;
        }
        case 2:
        {
            mPoint[3] = totalNum;
            break;
        }
        case 3:
        {
            mPoint[4] = totalNum;
            break;
        }
        case 5:
        {
            mPoint[6] = totalNum;
            break;
        }
        case 7:
        {
            mPoint[8] = totalNum;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sItemManager::setGoldToServerDirect(u32 totalNum, u32 type) {
    if (static_cast<int>(type) <= 8) {
        mPoint[type] = totalNum;
    }
}

__attribute__((weak)) void sItemManager::updateGP(void* packet) {
    DDON_STUB("sItemManager::updateGP")
    /* stub */
}

void sItemManager::setGpUseLimit(s64 useLimit) {
    mGPControl.mUseLimit = static_cast<u64>(useLimit);
    mGPControl.mServerResult = 0;
}

u64 sItemManager::getGp() {
    if (scePthreadMutexLock(&mGPControl.mCS.mCSection) != 0) {
        abort();
    }
    if (mGPControl.mServerResult == 0) {
        if (mGPControl.mUseLimit != 0) {
            if (static_cast<long>(mGPControl.mUseLimit) < static_cast<long>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sNetwork::getInstance()) + 4384))) {
                if (mGPControl.mRepeatWaitTime > 0.0f) {
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGP()) {
                        mGPControl.mServerResult = 1;
                        mGPControl.mRepeatWaitTime = 30.0f;
                    }
                }
            }
        }
    }
    if (scePthreadMutexUnlock(&mGPControl.mCS.mCSection) != 0) {
        abort();
    }
    return mPoint[5];
}

u32 sItemManager::reqGetGP() {
    if (scePthreadMutexLock(&mGPControl.mCS.mCSection) != 0) {
        abort();
    }
    if (mGPControl.mServerResult == 0) {
        if (mGPControl.mRepeatWaitTime > 0.0f) {
            if (scePthreadMutexUnlock(&mGPControl.mCS.mCSection) != 0) {
                abort();
            }
            return 1;
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGP()) {
                mGPControl.mServerResult = 1;
                mGPControl.mRepeatWaitTime = 30.0f;
                if (scePthreadMutexUnlock(&mGPControl.mCS.mCSection) != 0) {
                    abort();
                }
                return 0;
            } else {
                if (scePthreadMutexUnlock(&mGPControl.mCS.mCSection) != 0) {
                    abort();
                }
                return 2;
            }
        }
    } else {
        if (scePthreadMutexUnlock(&mGPControl.mCS.mCSection) != 0) {
            abort();
        }
        return 1;
    }
}

bool sItemManager::getGoodsListFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 shopNo = static_cast<u32>(reinterpret_cast<uintptr>(pReq->mpParam[0]));
    switch (pReq->mStatus) {
    case 0:
    case 1:
        pReq->mStatus = 1;
        switch (pReq->mRno) {
        case 0: {
            u32 reqShopID = shopNo;
            if (reqShopID == 7) {
                pReq->mStatus = 2;
                pReq->mErrCode = 0;
                return false;
            }
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getShopGoodsList(reqShopID);
            if (isReq) {
                pReq->mRno = 1;
                return false;
            }
            pReq->mStatus = 2;
            pReq->mErrCode = -1;
            return false;
        }
        case 1: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(357);
            switch (stat) {
            case 1:
                return false;
            case 4:
                pReq->mStatus = 2;
                pReq->mErrCode = -1;
                return false;
            default:
                pReq->mStatus = 2;
                pReq->mErrCode = 0;
                return false;
            }
        }
        default:
            break;
        }
        return false;
    case 2: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    default:
        return true;
    }
}

bool sItemManager::buyGoodsFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[0]));
    u32 goodsIndex = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[1]));
    u32 dealNum = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[2]));
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            u32 storageType;
            if (targetNo == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
                storageType = nItem::STORAGE_TYPE_GROUP_STORAGE;
            } else if (targetNo == nCharacterData::ITEM_BAG_TYPE_PL) {
                storageType = nItem::STORAGE_TYPE_GROUP_BAG;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            }
            u32 price = 0;
            if (mActiveShop != nullptr) {
                cShopGoods* pGoods = mActiveShop->getGoodsInfo(goodsIndex);
                if (pGoods != nullptr) {
                    price = pGoods->mPrice * dealNum;
                }
            }
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->buyShopGoods(goodsIndex, dealNum, storageType, price);
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mType = 10;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_BUY_SHOP_GOODS);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pBagParent != nullptr) {
            if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
                bool result = (pBagParent->*pBagFunc)(pReq);
                if (!result) {
                    pReq->mErrCode = -1;
                }
            }
            if (pBagResultFunc != nullptr) {
                (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
            }
        }
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            if (pParent != nullptr && pFunc != nullptr) {
                (pParent->*pFunc)(pReq);
            }
        }
        return true;
    }
    default:
        return true;
    }
}

bool sItemManager::sellItemFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sellItem(*static_cast<StorageItemUIDListVec*>(pReq->mpParam[0]));
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearConsumeStorageItemList();
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mType = 11;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_SHOP_SELL_ITEM);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pBagParent != nullptr && pBagResultFunc != nullptr) {
            (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        }
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            if (pParent != nullptr && pFunc != nullptr) {
                (pParent->*pFunc)(pReq);
            }
        }
        break;
    }
    }
    return true;
}

bool sItemManager::setEquipFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cEquipList* pEquip = static_cast<cEquipList*>(pReq->mpParam[0]);
            if (pEquip->getPawnId() == 0) {
                if (pEquip->getStorageType() == 1) {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCharacterEquip(pEquip->mServerEquipList);
                    pReq->mType = 36;
                } else {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCharacterStorageEquip(pEquip->mServerEquipList);
                    pReq->mType = 38;
                }
            } else {
                if (pEquip->getStorageType() == 1) {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changePawnEquip(pEquip->getPawnId(), pEquip->mServerEquipList);
                    pReq->mType = 37;
                } else {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changePawnStorageEquip(pEquip->getPawnId(), pEquip->mServerEquipList);
                    pReq->mType = 39;
                }
            }
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat;
            cEquipList* pEquip = static_cast<cEquipList*>(pReq->mpParam[0]);
            if (pEquip->getPawnId() == 0) {
                if (pEquip->getStorageType() == 1) {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_CHARACTER_EQUIP);
                } else {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_CHARACTER_STORAGE_EQUIP);
                }
            } else {
                if (pEquip->getStorageType() == 1) {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_PAWN_EQUIP);
                } else {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_PAWN_STORAGE_EQUIP);
                }
            }
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pBagParent != nullptr) {
            if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
                cEquipList* pEquip = static_cast<cEquipList*>(pReq->mpParam[0]);
                pEquip->setStorageType(1);
                bool result = (pBagParent->*pBagFunc)(pReq);
                if (!result) {
                    pReq->mErrCode = -1;
                }
            }
            if (pBagResultFunc != nullptr) {
                (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
            }
        }
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            if (pParent != nullptr && pFunc != nullptr) {
                (pParent->*pFunc)(pReq);
            }
        }
        return true;
    }
    }
    return true;
}

void sItemManager::reqKeyItemGetAnnounce(u32 ItemId) {
    if (sItemManager::getInstance()->mpItemParamList == nullptr) {
        return;
    }
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->mpItemParamList->getItemList(ItemId);
    if (pItemParam == nullptr) {
        return;
    }
    if (pItemParam->mCategory != 4) {
        return;
    }
    sGUI* t0 = sGUI::getInstance();
    static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgSystemLog(), 133u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), ItemId, 1u, true);
}

bool sItemManager::updateHideEquipFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cHideEquip* pData = static_cast<cHideEquip*>(pReq->mpParam[0]);
            if (pData->getPlType() == cHideEquip::PL_TYPE_MY_PLAYER) {
                if (pData->getEquipType() == cHideEquip::EQUIP_TYPE_HEAD) {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateHideCharacterHeadArmor(pData->isHideOff());
                } else {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateHideCharacterLantern(pData->isHideOff());
                }
            } else {
                if (pData->getEquipType() == cHideEquip::EQUIP_TYPE_HEAD) {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateHidePawnHeadArmor(pData->isHideOff());
                } else {
                    isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateHidePawnLantern(pData->isHideOff());
                }
            }
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            cHideEquip* pData = static_cast<cHideEquip*>(pReq->mpParam[0]);
            sNetworkExt::NET_STAT stat;
            if (pData->getPlType() == cHideEquip::PL_TYPE_MY_PLAYER) {
                if (pData->getEquipType() == cHideEquip::EQUIP_TYPE_HEAD) {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_UPDATE_HIDE_CHARACTER_HEAD_ARMOR);
                } else {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_UPDATE_HIDE_CHARACTER_LANTERN);
                }
            } else {
                if (pData->getEquipType() == cHideEquip::EQUIP_TYPE_HEAD) {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_UPDATE_HIDE_PAWN_HEAD_ARMOR);
                } else {
                    stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_UPDATE_HIDE_PAWN_LANTERN);
                }
            }
            switch (stat) {
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            case sNetworkExt::NET_STAT_REQ:
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
            bool result = (pBagParent->*pBagFunc)(pReq);
            if (!result) {
                pReq->mErrCode = -1;
            }
        }
        (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            (pParent->*pFunc)(pReq);
        }
        return true;
    }
    }
    return true;
}

bool sItemManager::changeJobFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            bool isReq = false;
            cChangeJob* pJob = static_cast<cChangeJob*>(pReq->mpParam[0]);
            if (pJob->mJob >= 11) {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            }
            if (pJob->getPawnId() == 0) {
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqChangeJob(pJob->mJob);
                pReq->mType = 40;
            } else {
                isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqChangePawnJob(pJob->getPawnId(), pJob->mJob);
                pReq->mType = 41;
            }
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat;
            cChangeJob* pJob = static_cast<cChangeJob*>(pReq->mpParam[0]);
            if (pJob->getPawnId() == 0) {
                stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_JOB);
            } else {
                stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CHANGE_PAWN_JOB);
            }
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pBagParent != nullptr) {
            if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
                bool result = (pBagParent->*pBagFunc)(pReq);
                if (!result) {
                    pReq->mErrCode = -1;
                }
            }
            if (pBagResultFunc != nullptr) {
                (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
            }
        }
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            if (pParent != nullptr && pFunc != nullptr) {
                (pParent->*pFunc)(pReq);
            }
        }
        return true;
    }
    }
    return true;
}

bool sItemManager::getAreaMasterSupplyFunc(sItemManager::stRequest* pReq) {
    if (pReq == nullptr) {
        return true;
    }
    u32 targetNo = static_cast<u32>(reinterpret_cast<u64>(pReq->mpParam[1]));
    switch (pReq->mStatus) {
    case stRequest::REQ_STATUS_WAIT:
    case stRequest::REQ_STATUS_BUSY:
        pReq->mStatus = stRequest::REQ_STATUS_BUSY;
        switch (pReq->mRno) {
        case stRequest::RNO_REQ: {
            cItemBag::cAreaMasterSuppyData SupplyData = *static_cast<cItemBag::cAreaMasterSuppyData*>(pReq->mpParam[0]);
            nItem::E_STORAGE_TYPE serverTarget = nItem::STORAGE_TYPE_GROUP_BAG;
            if (targetNo == 0) {
                serverTarget = nItem::STORAGE_TYPE_GROUP_STORAGE;
            }
            bool isReq = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->receiveAreaSupply(SupplyData.mAreaID, serverTarget, SupplyData.isCancel());
            if (isReq) {
                pReq->mRno = stRequest::RNO_WAIT;
                pReq->mType = 12;
                pReq->mIsWaitNotice = true;
            } else {
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
            }
            break;
        }
        case stRequest::RNO_WAIT: {
            sNetworkExt::NET_STAT stat = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_RECEIVE_AREA_SUPPLY);
            switch (stat) {
            case sNetworkExt::NET_STAT_REQ:
                break;
            case sNetworkExt::NET_STAT_ERROR:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = -1;
                pReq->mIsWaitNotice = false;
                break;
            default:
                pReq->mStatus = stRequest::REQ_STATUS_FINISH;
                pReq->mErrCode = 0;
                break;
            }
            break;
        }
        }
        return false;
    case stRequest::REQ_STATUS_FINISH: {
        if (pReq->mIsWaitNotice) {
            return false;
        }
        MtObject* pBagParent = static_cast<MtObject*>(pReq->mpBagParent);
        RECV_FUNC2 pBagFunc = pReq->mpBagFunc;
        RECV_FUNC3 pBagResultFunc = pReq->mpBagResultFunc;
        if (pBagParent != nullptr) {
            if (pReq->mErrCode == 0 && pBagFunc != nullptr) {
                bool result = (pBagParent->*pBagFunc)(pReq);
                if (!result) {
                    pReq->mErrCode = -1;
                }
            }
            if (pBagResultFunc != nullptr) {
                (pBagParent->*pBagResultFunc)(false, pReq->mErrCode);
            }
        }
        if (!pReq->mIsResultCancel) {
            MtObject* pParent = static_cast<MtObject*>(pReq->mpParent);
            RECV_FUNC pFunc = pReq->mpRecvFunc;
            if (pParent != nullptr && pFunc != nullptr) {
                (pParent->*pFunc)(pReq);
            }
        }
        break;
    }
    }
    return true;
}

void sItemManager::releseRequestCommand() {
    if (mRequest.length() == 0) {
        return;
    }
    for (u32 i = 0; i < mRequest.length(); i++) {
        mRequest.erase(i);
    }
}

void sItemManager::resetWaitNotice(u8 type) {
    if (mRequest.length() == 0) {
        return;
    }
    u32 length = mRequest.length();
    u32 stockNum = length;
    u32 index = 0;
    for (u32 i = 0; i < length && stockNum != 0; i++) {
        stRequest* pReq = mRequest.at(index);
        if (pReq == nullptr || pReq->mpFunc == nullptr) {
            continue;
        }
        bool result = pReq->getResult();
        if (result) {
            stockNum--;
            continue;
        }
        if (pReq->mType == type) {
            pReq->mIsWaitNotice = false;
        }
        break;
    }
}

__attribute__((weak)) void sItemManager::noticeItemUpdate(ItemUpdateResultVec& list) {
    DDON_STUB("sItemManager::noticeItemUpdate")
    /* stub */
}

void sItemManager::setItemBag(u32 TargetNo) {
    cItemBag* pBag = new (MtMemoryAllocator::getAllocator(cItemBag::DTI)->memAlloc(sizeof(cItemBag), 16u, cItemBag::DTI.MtDTI::getID())) cItemBag;
    pBag->mTargetNo = TargetNo;
    pBag->mUseItemSlotNum = 0;
    mBag.add(pBag);
}

void sItemManager::createItemSlot(u32 TargetNo) {
    // Approximate from the ELF
    unsigned int i0_0;
    MtObject* v0_9;
    if (TargetNo >= mBag.mLength) {
        return;
    } else {
        v0_9 = mBag.mpArray[TargetNo];
        if (v0_9 == nullptr) {
            return;
        } else {
            cItemBag* pBag = static_cast<cItemBag*>(v0_9);
            pBag->mIsEffective = true;
            switch (TargetNo) {
                case 0:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM, sGame::getInstance()->getUseItemSlotLimitByStorage());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM, sGame::getInstance()->getArmItemSlotLimitByStorage());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM, sGame::getInstance()->getMaterialItemSlotLimitByStorage());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM, sGame::getInstance()->getJobItemSlotLimitByStorage());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, sGame::getInstance()->getAllItemSlotLimitByStorage());
                    pBag->createList((((sGame::getInstance()->getArmItemSlotLimitByStorage() + sGame::getInstance()->mUseItemSlotLimitByStorage) + sGame::getInstance()->mMaterialItemSlotLimitByStorage) + sGame::getInstance()->mJobItemSlotLimitByStorage) + sGame::getInstance()->mAllItemSlotLimitByStorage);
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    for (unsigned int i39_3 = 2;;) {
                        if ((i39_3 - 1u) != 0) {
                            i39_3 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
                    for (unsigned int i41_0 = 3;;) {
                        if ((i41_0 - 1u) != 0) {
                            i41_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
                    for (unsigned int i43_0 = 4;;) {
                        if ((i43_0 - 1u) != 0) {
                            i43_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
                    for (unsigned int i45_0 = 5;;) {
                        if ((i45_0 - 1u) != 0) {
                            i45_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    goto region_7da5e4;
                }
                case 1:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM, sGame::getInstance()->getUseItemSlotLimitByMyBag());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM, sGame::getInstance()->getArmItemSlotLimitByMyBag());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM, sGame::getInstance()->getMaterialItemSlotLimitByMyBag());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_KEY_ITEM, sGame::getInstance()->getKeyItemSlotLimitByMyBag());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM, sGame::getInstance()->getJobItemSlotLimitByMyBag());
                    u32 t0 = mEquipItemSlotNum;
                    pBag->mEquipItemSlotNum = t0 * (static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum() + 1u);
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_EQUIP_ITEM, t0 * (sItemManager::getInstance()->getMyPawnSlotNum() + 1u));
                    pBag->createList(((((sGame::getInstance()->getArmItemSlotLimitByMyBag() + sGame::getInstance()->mUseItemSlotLimitByMyBag) + sGame::getInstance()->mMaterialItemSlotLimitByMyBag) + sGame::getInstance()->mKeyItemSlotLimitByMyBag) + sGame::getInstance()->mJobItemSlotLimitByMyBag) + pBag->mEquipItemSlotNum);
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    for (unsigned int i31_3 = 2;;) {
                        if ((i31_3 - 1u) != 0) {
                            i31_3 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
                    for (unsigned int i33_0 = 3;;) {
                        if ((i33_0 - 1u) != 0) {
                            i33_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
                    for (unsigned int i35_0 = 4;;) {
                        if ((i35_0 - 1u) != 0) {
                            i35_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
                    for (unsigned int i37_0 = 5;;) {
                        if ((i37_0 - 1u) != 0) {
                            i37_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    goto region_7da5e4;
                }
                case 2:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM, sGame::getInstance()->getUseItemSlotLimitByStorageEx());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM, sGame::getInstance()->getArmItemSlotLimitByStorageEx());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM, sGame::getInstance()->getMaterialItemSlotLimitByStorageEx());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM, sGame::getInstance()->getJobItemSlotLimitByStorageEx());
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, sGame::getInstance()->getAllItemSlotLimitByStorageEx());
                    pBag->createList((((sGame::getInstance()->getArmItemSlotLimitByStorageEx() + sGame::getInstance()->mUseItemSlotLimitByStorageEx) + sGame::getInstance()->mMaterialItemSlotLimitByStorageEx) + sGame::getInstance()->mJobItemSlotLimitByStorageEx) + sGame::getInstance()->mAllItemSlotLimitByStorageEx);
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    for (unsigned int i23_3 = 2;;) {
                        if ((i23_3 - 1u) != 0) {
                            i23_3 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
                    for (unsigned int i25_0 = 3;;) {
                        if ((i25_0 - 1u) != 0) {
                            i25_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
                    for (unsigned int i27_0 = 4;;) {
                        if ((i27_0 - 1u) != 0) {
                            i27_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
                    for (unsigned int i29_0 = 5;;) {
                        if ((i29_0 - 1u) != 0) {
                            i29_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    goto region_7da5e4;
                }
                case 3:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM, pBag->getUseItemSlotNum());
                    pBag->createList(pBag->getUseItemSlotNum());
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    for (unsigned int i15_0 = 2;;) {
                        if ((i15_0 - 1u) != 0) {
                            i15_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
                    for (unsigned int i17_0 = 3;;) {
                        if ((i17_0 - 1u) != 0) {
                            i17_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
                    for (unsigned int i19_0 = 4;;) {
                        if ((i19_0 - 1u) != 0) {
                            i19_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
                    for (unsigned int i21_0 = 5;;) {
                        if ((i21_0 - 1u) != 0) {
                            i21_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    goto region_7da5e4;
                }
                case 4:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, pBag->getAllItemSlotNum());
                    pBag->createList(pBag->getAllItemSlotNum());
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    for (unsigned int i8_0 = 2;;) {
                        if ((i8_0 - 1u) != 0) {
                            i8_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
                    for (unsigned int i10_0 = 3;;) {
                        if ((i10_0 - 1u) != 0) {
                            i10_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
                    for (unsigned int i12_0 = 4;;) {
                        if ((i12_0 - 1u) != 0) {
                            i12_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
                    for (unsigned int i14_0 = 5;;) {
                        if ((i14_0 - 1u) != 0) {
                            i14_0 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    goto region_7da5e4;
                }
                case 5:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, pBag->getAllItemSlotNum());
                    pBag->createList(pBag->getAllItemSlotNum());
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    i0_0 = 2;
                    break;
                }
                case 6:
                {
                    pBag->createSlot(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, pBag->getAllItemSlotNum());
                    pBag->createList(pBag->getAllItemSlotNum());
                    static_cast<cItemBag*>(v0_9)->mSortParam[0].mSortType = 1;
                    pBag->mSortParam[0].mSortDir = 1;
                    i0_0 = 2;
                    break;
                }
                default:
                {
                    return;
                }
            }
        }
    }
    for (;;) {
        if ((i0_0 - 1u) != 0) {
            i0_0 += 0xFFFFFFFFu;
        } else {
            break;
        }
    }
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 616) = 257;
    for (unsigned int i2_0 = 3;;) {
        if ((i2_0 - 1u) != 0) {
            i2_0 += 0xFFFFFFFFu;
        } else {
            break;
        }
    }
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 632) = 257;
    for (unsigned int i4_0 = 4;;) {
        if ((i4_0 - 1u) != 0) {
            i4_0 += 0xFFFFFFFFu;
        } else {
            break;
        }
    }
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 648) = 257;
    for (unsigned int i6_0 = 5;;) {
        if ((i6_0 - 1u) != 0) {
            i6_0 += 0xFFFFFFFFu;
        } else {
            break;
        }
    }
    region_7da5e4:;
    cItemBag* pBag = static_cast<cItemBag*>(v0_9);
    pBag->mSortParam[4].mSortType = 1;
    pBag->mSortParam[4].mSortDir = 1;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_9) + 696) = 257;
}

sItemManager::cItemBag* sItemManager::setLinkItem(nItem::E_STORAGE_TYPE no) {
    nCharacterData::ITEM_BAG_TYPE type = nCharacterData::ITEM_BAG_TYPE_MAX;
    switch (no) {
    case static_cast<nItem::E_STORAGE_TYPE>(0):
    case static_cast<nItem::E_STORAGE_TYPE>(1):
    case static_cast<nItem::E_STORAGE_TYPE>(2):
    case static_cast<nItem::E_STORAGE_TYPE>(3):
    case static_cast<nItem::E_STORAGE_TYPE>(13):
    case static_cast<nItem::E_STORAGE_TYPE>(220):
        type = nCharacterData::ITEM_BAG_TYPE_PL;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(15):
        type = nCharacterData::ITEM_BAG_TYPE_POST;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(16):
        type = nCharacterData::ITEM_BAG_TYPE_STORAGE;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(17):
        type = nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(23):
        type = nCharacterData::ITEM_BAG_TYPE_TEMPORARY;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(30):
        type = nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE;
        break;
    case static_cast<nItem::E_STORAGE_TYPE>(31):
        type = nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01;
        break;
    default:
        break;
    }
    return this->setLinkItem(type);
}

nItem::E_STORAGE_TYPE sItemManager::getItemNetStorageType(nItem::E_STORAGE_TYPE group, rItemList::rItemParam* pParam) {
    nItem::E_STORAGE_TYPE netStorageType = nItem::STORAGE_TYPE_INVALID;
    if (pParam == nullptr) {
        return netStorageType;
    }
    switch (group) {
    case nItem::STORAGE_TYPE_GROUP_BAG:
        switch (pParam->getItemCategory()) {
        case rItemList::CATEGORY_USE_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_USE;
            break;
        case rItemList::CATEGORY_MATERIAL_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_MATERIAL;
            break;
        case rItemList::CATEGORY_ARMS:
            netStorageType = nItem::STORAGE_TYPE_BAG_EQUIP;
            break;
        case rItemList::CATEGORY_KEY_ITEM:
            netStorageType = nItem::STORAGE_TYPE_KEY;
            break;
        case rItemList::CATEGORY_JOB_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_JOB;
            break;
        default:
            break;
        }
        break;
    case nItem::STORAGE_TYPE_GROUP_STORAGE:
        netStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        break;
    case nItem::STORAGE_TYPE_REWARD:
        netStorageType = nItem::STORAGE_TYPE_REWARD;
        break;
    case nItem::STORAGE_TYPE_POST:
        netStorageType = nItem::STORAGE_TYPE_POST;
        break;
    case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
        netStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
        break;
    case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
        netStorageType = nItem::STORAGE_TYPE_TEMPORARY_USE_BAG;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_FREE:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_FREE;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL01:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL02:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL02;
        break;
    default:
        if (static_cast<s32>(group) < nItem::STORAGE_TYPE_MAX) {
            netStorageType = group;
        }
        break;
    }
    return netStorageType;
}

nItem::E_STORAGE_TYPE sItemManager::getItemNetStorageType(nCharacterData::ITEM_BAG_TYPE type, sItemManager::cItemBag::ITEM_CATEGORY category) {
    nItem::E_STORAGE_TYPE netStorageType = nItem::STORAGE_TYPE_INVALID;
    nItem::E_STORAGE_TYPE group = getItemBagGroupeType(type);
    switch (group) {
    case nItem::STORAGE_TYPE_GROUP_BAG:
        switch (category) {
        case cItemBag::ITEM_CATEGORY_USE_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_USE;
            break;
        case cItemBag::ITEM_CATEGORY_MATERIAL_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_MATERIAL;
            break;
        case cItemBag::ITEM_CATEGORY_ARMS_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_EQUIP;
            break;
        case cItemBag::ITEM_CATEGORY_KEY_ITEM:
            netStorageType = nItem::STORAGE_TYPE_KEY;
            break;
        case cItemBag::ITEM_CATEGORY_JOB_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_JOB;
            break;
        default:
            break;
        }
        break;
    case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
        switch (category) {
        case cItemBag::ITEM_CATEGORY_USE_ITEM:
            netStorageType = nItem::STORAGE_TYPE_TEMPORARY_USE_BAG;
            break;
        case cItemBag::ITEM_CATEGORY_MATERIAL_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_MATERIAL;
            break;
        case cItemBag::ITEM_CATEGORY_ARMS_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_EQUIP;
            break;
        case cItemBag::ITEM_CATEGORY_KEY_ITEM:
            netStorageType = nItem::STORAGE_TYPE_KEY;
            break;
        case cItemBag::ITEM_CATEGORY_JOB_ITEM:
            netStorageType = nItem::STORAGE_TYPE_BAG_JOB;
            break;
        default:
            break;
        }
        break;
    case nItem::STORAGE_TYPE_GROUP_STORAGE:
        netStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        break;
    case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
        netStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
        break;
    case nItem::STORAGE_TYPE_REWARD:
        netStorageType = nItem::STORAGE_TYPE_REWARD;
        break;
    case nItem::STORAGE_TYPE_POST:
        netStorageType = nItem::STORAGE_TYPE_POST;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_FREE:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_FREE;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL01:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
        break;
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL02:
        netStorageType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL02;
        break;
    default:
        break;
    }
    return netStorageType;
}

nCharacterData::ITEM_BAG_TYPE sItemManager::getItemBagType(nItem::E_STORAGE_TYPE group) {
    if (group <= 219) {
        if (group <= 29) {
            if (group != nItem::STORAGE_TYPE_POST) {
                if (group == nItem::STORAGE_TYPE_STORAGE_EX1_ALL) {
                    return nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
                } else {
                    if (group == nItem::STORAGE_TYPE_TEMPORARY_USE_BAG) {
                        return nCharacterData::ITEM_BAG_TYPE_TEMPORARY;
                    } else {
                        return nCharacterData::ITEM_BAG_TYPE_MAX;
                    }
                }
            } else {
                return nCharacterData::ITEM_BAG_TYPE_POST;
            }
        } else {
            if (group == nItem::STORAGE_TYPE_BAGGAGE_FREE) {
                return nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE;
            } else {
                if (group == nItem::STORAGE_TYPE_BAGGAGE_RENTAL01) {
                    return nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01;
                } else {
                    return nCharacterData::ITEM_BAG_TYPE_MAX;
                }
            }
        }
    } else {
        if (group != nItem::STORAGE_TYPE_GROUP_BAG) {
            if (group == nItem::STORAGE_TYPE_GROUP_STORAGE) {
                return nCharacterData::ITEM_BAG_TYPE_STORAGE;
            } else {
                return nCharacterData::ITEM_BAG_TYPE_MAX;
            }
        } else {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
    }
}

nItem::E_STORAGE_TYPE sItemManager::getItemBagGroupeType(nItem::E_STORAGE_TYPE type) {
    nItem::E_STORAGE_TYPE group = nItem::STORAGE_TYPE_INVALID;
    switch (type) {
    case nItem::STORAGE_TYPE_BAG_USE:
    case nItem::STORAGE_TYPE_BAG_MATERIAL:
    case nItem::STORAGE_TYPE_BAG_EQUIP:
    case nItem::STORAGE_TYPE_BAG_JOB:
    case nItem::STORAGE_TYPE_GROUP_BAG: {
        group = nItem::STORAGE_TYPE_GROUP_BAG;
        break;
    }
    case nItem::STORAGE_TYPE_STORAGE_ALL: {
        group = nItem::STORAGE_TYPE_GROUP_STORAGE;
        break;
    }
    case nItem::STORAGE_TYPE_POST: {
        group = nItem::STORAGE_TYPE_POST;
        break;
    }
    case nItem::STORAGE_TYPE_STORAGE_EX1_ALL: {
        group = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
        break;
    }
    case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG: {
        group = nItem::STORAGE_TYPE_TEMPORARY_USE_BAG;
        break;
    }
    case nItem::STORAGE_TYPE_BAGGAGE_FREE: {
        group = nItem::STORAGE_TYPE_BAGGAGE_FREE;
        break;
    }
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL01: {
        group = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
        break;
    }
    case nItem::STORAGE_TYPE_BAGGAGE_RENTAL02: {
        group = nItem::STORAGE_TYPE_BAGGAGE_RENTAL02;
        break;
    }
    default: {
        break;
    }
    }
    return group;
}

void sItemManager::setJobEquip(nCharacterData::stEquipData& Data, u8 job) {
    u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job));
    Data.setEquip(static_cast<u8>(1), sItemManager::equip_tbl[jobIndex].wepMain, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(2), sItemManager::equip_tbl[jobIndex].wepSub, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(5), sItemManager::equip_tbl[jobIndex].wearBody, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(8), sItemManager::equip_tbl[jobIndex].wearLeg, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(3), sItemManager::equip_tbl[jobIndex].protectHelm, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(4), sItemManager::equip_tbl[jobIndex].protectBody, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(6), sItemManager::equip_tbl[jobIndex].protectArm, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(7), sItemManager::equip_tbl[jobIndex].protectLeg, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(9), sItemManager::equip_tbl[jobIndex].accessory, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(10), sItemManager::equip_tbl[jobIndex].jewelry1, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(11), sItemManager::equip_tbl[jobIndex].jewelry2, static_cast<u8>(0));
}

bool sItemManager::isWeaponCategory(nCharacterData::EQUIP_CATEGORY category) {
    static const nCharacterData::EQUIP_CATEGORY mEquipCategoey[2] = {
        static_cast<const nCharacterData::EQUIP_CATEGORY>(1),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(2),
    };
    u32 index = 0;
    const nCharacterData::EQUIP_CATEGORY* p2 = mEquipCategoey;
    do {
        if ((*p2) == category) {
            return true;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 1u);
    return false;
}

bool sItemManager::isArmorCategory(nCharacterData::EQUIP_CATEGORY category) {
    static const nCharacterData::EQUIP_CATEGORY mEquipCategoey[9] = {
        static_cast<const nCharacterData::EQUIP_CATEGORY>(3),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(4),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(5),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(6),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(7),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(8),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(9),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(10),
        static_cast<const nCharacterData::EQUIP_CATEGORY>(11),
    };
    u32 index = 0;
    const nCharacterData::EQUIP_CATEGORY* p2 = mEquipCategoey;
    do {
        if ((*p2) == category) {
            return true;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 8u);
    return false;
}

__attribute__((weak)) void sItemManager::setEquipToServer(void* packet, u32 type) {
    DDON_STUB("sItemManager::setEquipToServer")
    /* stub */
}

void sItemManager::setEquipElementContext(cContextInstHm* pContext, const MtTypedArray<CDataEquipElementParam>* pElementList, u8 slotNo, u8 equipType, bool calcEquip) {
    if (pContext == nullptr || pElementList == nullptr) {
        return;
    }
    const cItemParam* pItemParam = cContextInterface::getContextEquip(pContext).getEquipParam(slotNo, equipType, false);
    if (pItemParam != nullptr) {
        cItemParam tmpItemParam;
        cCraftParam tmpCraftParam;
        tmpItemParam.copyParam(pItemParam);
        tmpCraftParam.copyParam(pItemParam->getCraftParam(), const_cast<cItemParam*>(pItemParam)->getItemParam());
        for (u32 i = 0; i < pElementList->length(); i++) {
            CDataEquipElementParam* pElement = pElementList->at(i);
            u8 elementSlotNo = pElement->m_ucSlotNo;
            if (elementSlotNo != 0 && elementSlotNo <= 4) {
                elementSlotNo--;
                tmpCraftParam.setElementItemNo(elementSlotNo, pElement->m_unItemID);
            }
        }
        tmpItemParam.getCraftParam()->copyParam(&tmpCraftParam, const_cast<cItemParam*>(pItemParam)->getItemParam());
        cContextInterface::getContextEquip(pContext).setEquip(slotNo, equipType, &tmpItemParam);
    }
    if (calcEquip) {
        cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pInfo != nullptr) {
            uHuman* pOwner = pInfo->getOwner();
            if (pOwner != nullptr && (pOwner->mIsPlayer || pOwner->mIsPawn)) {
                pOwner->callbackEquip(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slotNo), static_cast<nCharacterData::EQUIP_TYPE>(equipType));
            }
        }
    }
}

void sItemManager::setEquipContext(cContextInstHm* pContext, const EquipItemInfoVec* pEquipList, bool calcEquip) {
    if (pContext != nullptr && pEquipList != nullptr) {
        for (u32 i = 0; i < pEquipList->mLength; i++) {
            {
                CDataEquipItemInfo * pInfo = pEquipList->at(i);
                if (pInfo == nullptr) {
                    continue;
                }
                u32 category = pInfo->m_ucEquipSlot;
                if (static_cast<u8>(category - 1) > 14) {
                    continue;
                }
                cItemParam tmpItemParam;
                if (pInfo->m_unItemID == 0) {
                    tmpItemParam.setItemNo(0);
                } else {
                    tmpItemParam.setItemNo(pInfo->m_unItemID);
                    tmpItemParam.setColorNo(pInfo->m_ucColor);
                    tmpItemParam.mCraftParam.setPlusParam(pInfo->m_ucPlusValue, getInstance()->getItemParam(pInfo->m_unItemID));
                    for (u32 i = 0; i < pInfo->m_EquipElementParamList.length(); i++) {
                        CDataEquipElementParam * pElement = pInfo->m_EquipElementParamList.at(i);
                        u8 elementSlotNo;
                        if (pElement->m_ucSlotNo != 0 && pElement->m_ucSlotNo <= 4) {
                            elementSlotNo = pElement->m_ucSlotNo - 1;
                            tmpItemParam.mCraftParam.setElementItemNo(elementSlotNo, pElement->m_unItemID);
                        }
                    }
                    tmpItemParam.copyParam(&tmpItemParam);
                }
                u8 equipType = pInfo->m_ucEquipType == 2;
                cContextInterface::getContextEquip(pContext).setEquip(category, equipType, &tmpItemParam);
            }
        }
        if (calcEquip) {
                cContextPlayerInfo * pInfo = cContextInterface::getContextPlayerInfo(pContext);
                if (pInfo != nullptr) {
                    uHuman * pOwner = pInfo->getOwner();
                    if (pOwner != nullptr && (pOwner->mUnitId & 72) != 0) {
                        for (u32 i = 0; i < pEquipList->length(); i++) {
                            CDataEquipItemInfo * pEquipInfo = pEquipList->at(i);
                            if (pEquipInfo == nullptr) {
                                continue;
                            }
                            u32 category = pEquipInfo->m_ucEquipSlot;
                            u32 type = pEquipInfo->m_ucEquipType;
                            if (type != 0) {
                                type--;
                            }
                            pOwner->callbackEquip(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category), static_cast<nCharacterData::EQUIP_TYPE>(type));
                        }
                    }
                }
        }
    }
}

__attribute__((weak)) void sItemManager::updateHideEquip(void* packet, u32 plType, u32 equipType) {
    DDON_STUB("sItemManager::updateHideEquip")
    /* stub */
}

void sItemManager::loadItemNameGmd() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("gui_cmn");
    rGUIMessage* pReq = static_cast<rGUIMessage*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_ITEM_NAME_GMD"), 1u, false));
    if (pReq != nullptr) {
        mprItemNameGmd = pReq;
        pReq->addRef();
        pReq->release();
    } else {
        mprItemNameGmd = nullptr;
    }
}

void sItemManager::releaseItemNameGmd() {
    if (mprItemNameGmd == nullptr) {
        return;
    }
    mprItemNameGmd->release();
    mprItemNameGmd = nullptr;
}

rGUIMessage* sItemManager::getItemInfoGmd() const {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("item_info");
    return static_cast<rGUIMessage*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_ITEM_INFO_GMD"), 129u, false));
}

void sItemManager::releaseItemInfoGmd() {
    if (mprItemInfoGmd == nullptr) {
        return;
    }
    mprItemInfoGmd->release();
    mprItemInfoGmd = nullptr;
}

void sItemManager::callbackItemResult(void* param) {
}

__attribute__((weak)) s32 sItemManager::getEquipItemToTotalBagEmptySlotNum(u32 charID, u8 charType) {
    DDON_STUB("sItemManager::getEquipItemToTotalBagEmptySlotNum")
    return {};
}

s32 sItemManager::createUseItemList(sItemManager::cItemBag* pBag, u32 itemId, u32 needNum, u32* pShortNum, bool isCountOnly) {
    s32 ticket = -1;
    if (pBag == nullptr || needNum == 0 || pShortNum == nullptr) {
        return ticket;
    }
    if (!isCountOnly) {
        for (s32 i = 0; i < 10u; i++) {
            if (mUseItemList[i].length() == 0) {
                ticket = i;
                break;
            }
        }
        if (ticket < 0) {
            return ticket;
        }
    } else {
        ticket = 0;
    }
    u32 uIdx = 0;
    u32 useTotal = needNum;
    for (; useTotal != 0 && pBag->searchItemToSetStartIndex(itemId, &uIdx); uIdx++) {
        u32 useNum = 0;
        cItemParam* pItemParam = pBag->getItemParam(uIdx);
        if (pItemParam != nullptr) {
            useNum = pItemParam->getItemNum();
        }
        if (useNum != 0) {
            if (!isCountOnly) {
                CDataItemUIDList* pNew = new (16u) CDataItemUIDList();
                if (pNew != nullptr) {
                    pNew->m_wstrUID = pItemParam->getUID();
                    if (useTotal >= useNum) {
                        pNew->m_unNum = useNum;
                        mUseItemList[ticket].add(pNew);
                        useTotal -= useNum;
                    } else {
                        pNew->m_unNum = useTotal;
                        mUseItemList[ticket].add(pNew);
                        useTotal = 0;
                    }
                }
            } else {
                if (useTotal >= useNum) {
                    useTotal -= useNum;
                } else {
                    useTotal = 0;
                }
            }
        }
    }
    if (useTotal == needNum) {
        ticket = -1;
    }
    *pShortNum = useTotal;
    return ticket;
}

__attribute__((weak)) bool sItemManager::isEmptyItemAdd(nCharacterData::ITEM_BAG_TYPE type, MtTypedArray<sItemManager::cItemList>& list, MtTypedArray<sItemManager::cItemList>& retList) {
    DDON_STUB("sItemManager::isEmptyItemAdd")
    return {};
}

nCharacter::E_WALLET_POINT_TYPE sItemManager::isCurrency(u32 itemNo) {
    nCharacter::E_WALLET_POINT_TYPE b3_8;
    if (mpItemParamList == nullptr) {
        b3_8 = nCharacter::WALLET_POINT_TYPE_INVALID;
    } else {
        rItemList::rItemParam* pItemParam = mpItemParamList->getItemList(itemNo);
        if (pItemParam == nullptr) {
            b3_8 = nCharacter::WALLET_POINT_TYPE_INVALID;
        } else {
            if (pItemParam->mParamNum == 0) {
                b3_8 = nCharacter::WALLET_POINT_TYPE_INVALID;
            } else {
                for (unsigned int i0_3 = 0;;) {
                    rItemList::rParam* t0 = pItemParam->getItemParam(i0_3);
                    if (t0 != nullptr) {
                        if (t0->mKindType == 124) {
                            b3_8 = static_cast<nCharacter::E_WALLET_POINT_TYPE>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(t0) + 10));
                            return b3_8;
                        }
                    }
                    if ((i0_3 + 1u) < pItemParam->mParamNum) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
                b3_8 = nCharacter::WALLET_POINT_TYPE_INVALID;
            }
        }
    }
    return b3_8;
}

void sItemManager::sendSortData(bool isTimeOff) {
    for (u32 i = 0; i < 12; i++) {
        sendSortDataOnce(i, isTimeOff);
    }
}

void sItemManager::sendSortDataOnce(u32 sortType, bool isTimeOff) {
    if (sortType < 12) {
        if (mSortData[sortType].mIsUpdate) {
            const MtTime rTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
            MtTime rTmpTime = mSortData[sortType].mSendTime;
            if (rTmpTime < rTime || isTimeOff) {
                mSortData[sortType].mIsUpdate = false;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setItemSortData(sortType);
                MtTime rTmpTime = rTime.getTime() + 300;
                mSortData[sortType].mSendTime = rTmpTime.getTime();
            }
        }
    }
}

__attribute__((weak)) u32 sItemManager::getItemNumAllBag(sItemManager::STORAGE_FILLTER_TYPE type, u32 ItemId) {
    DDON_STUB("sItemManager::getItemNumAllBag")
    return {};
}

__attribute__((weak)) cItemParam* sItemManager::getItemParamToEquipCharacter(u32 charID, u32 type, u32 itemID, u8 equipSlot) {
    DDON_STUB("sItemManager::getItemParamToEquipCharacter")
    return nullptr;
}

bool sItemManager::isUseBaggageStorage() {
    return true;
}

void sItemManager::releaseBag() {
    // Approximate from the ELF
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isMyRoomStage()) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isCraftStage()) {
            if (mBag.mLength > 5u) {
                if (mBag.mpArray[5] != nullptr) {
                    static_cast<sItemManager::cItemBag*>(mBag.mpArray[5])->releaseBag();
                }
                if (mBag.mLength > 6u) {
                    if (mBag.mpArray[6] != nullptr) {
                        static_cast<sItemManager::cItemBag*>(mBag.mpArray[6])->releaseBag();
                    }
                }
            }
            if (mBag.mLength > 4u) {
                if (mBag.mpArray[4] != nullptr) {
                    static_cast<sItemManager::cItemBag*>(mBag.mpArray[4])->releaseBag();
                }
            }
        }
    } else {
        if (mBag.mLength > 5u) {
            if (mBag.mpArray[5] != nullptr) {
                static_cast<sItemManager::cItemBag*>(mBag.mpArray[5])->releaseBag();
            }
            if (mBag.mLength > 6u) {
                if (mBag.mpArray[6] != nullptr) {
                    static_cast<sItemManager::cItemBag*>(mBag.mpArray[6])->releaseBag();
                }
            }
        }
        if (mBag.mLength > 4u) {
            if (mBag.mpArray[4] != nullptr) {
                static_cast<sItemManager::cItemBag*>(mBag.mpArray[4])->releaseBag();
            }
        }
    }
}

void sItemManager::setSwitchStorage(bool isSwitch, nItem::E_STORAGE_TYPE target, nItem::E_STORAGE_TYPE change) {
    mSwitchStorage.mIsSwitch = isSwitch;
    mSwitchStorage.mTargetStorage = target;
    mSwitchStorage.mChangeStorage = change;
}

bool sItemManager::isSwitchStorage() {
    return mSwitchStorage.mIsSwitch;
}

nItem::E_STORAGE_TYPE sItemManager::getSwitchTargetStorage() {
    return mSwitchStorage.mTargetStorage;
}

nItem::E_STORAGE_TYPE sItemManager::getSwitchChangeStorage() {
    return mSwitchStorage.mChangeStorage;
}

nCharacterData::ITEM_BAG_TYPE sItemManager::getSwitchStorageType(nItem::E_STORAGE_TYPE type) {
    if (mSwitchStorage.mIsSwitch) {
        if (mSwitchStorage.mTargetStorage == type) {
            if (static_cast<unsigned int>(sItemManager::getInstance()->mSwitchStorage.mChangeStorage - 1) <= 30) {
                return static_cast<nCharacterData::ITEM_BAG_TYPE>([](unsigned int x) -> unsigned int { switch (x) { case 0u: return 1; case 1u: return 1; case 2u: return 1; case 3u: return 7; case 4u: return 7; case 5u: return 7; case 6u: return 1; case 7u: return 7; case 8u: return 7; case 9u: return 7; case 10u: return 1; case 11u: return 1; case 12u: return 1; case 13u: return 7; case 14u: return 4; case 15u: return 0; case 16u: return 2; case 17u: return 7; case 18u: return 1; case 19u: return 1; case 20u: return 7; case 21u: return 7; case 22u: return 3; case 23u: return 7; case 24u: return 7; case 25u: return 7; case 26u: return 7; case 27u: return 7; case 28u: return 7; case 29u: return 5; case 30u: return 6; default: return 1; } }(static_cast<unsigned int>(sItemManager::getInstance()->mSwitchStorage.mChangeStorage - 1)));
            }
        } else {
            if (static_cast<unsigned int>(type - 1) <= 30) {
                return static_cast<nCharacterData::ITEM_BAG_TYPE>([](unsigned int x) -> unsigned int { switch (x) { case 0u: return 1; case 1u: return 1; case 2u: return 1; case 3u: return 7; case 4u: return 7; case 5u: return 7; case 6u: return 1; case 7u: return 7; case 8u: return 7; case 9u: return 7; case 10u: return 1; case 11u: return 1; case 12u: return 1; case 13u: return 7; case 14u: return 4; case 15u: return 0; case 16u: return 2; case 17u: return 7; case 18u: return 1; case 19u: return 1; case 20u: return 7; case 21u: return 7; case 22u: return 3; case 23u: return 7; case 24u: return 7; case 25u: return 7; case 26u: return 7; case 27u: return 7; case 28u: return 7; case 29u: return 5; case 30u: return 6; default: return 1; } }(static_cast<unsigned int>(type - 1)));
            }
        }
    } else {
        if (static_cast<unsigned int>(type - 1) <= 30) {
            return static_cast<nCharacterData::ITEM_BAG_TYPE>([](unsigned int x) -> unsigned int { switch (x) { case 0u: return 1; case 1u: return 1; case 2u: return 1; case 3u: return 7; case 4u: return 7; case 5u: return 7; case 6u: return 1; case 7u: return 7; case 8u: return 7; case 9u: return 7; case 10u: return 1; case 11u: return 1; case 12u: return 1; case 13u: return 7; case 14u: return 4; case 15u: return 0; case 16u: return 2; case 17u: return 7; case 18u: return 1; case 19u: return 1; case 20u: return 7; case 21u: return 7; case 22u: return 3; case 23u: return 7; case 24u: return 7; case 25u: return 7; case 26u: return 7; case 27u: return 7; case 28u: return 7; case 29u: return 5; case 30u: return 6; default: return 1; } }(static_cast<unsigned int>(type - 1)));
        }
    }
    return nCharacterData::ITEM_BAG_TYPE_MAX;
}

sItemManager::cItemBag* sItemManager::getEnableUseItemStorage() {
    MtObject* v1_0;
    if (mSwitchStorage.mIsSwitch) {
        unsigned int v0_1;
        if (mSwitchStorage.mTargetStorage != nItem::STORAGE_TYPE_TOP) {
            v0_1 = 1;
        } else {
            if (static_cast<unsigned int>(sItemManager::getInstance()->mSwitchStorage.mChangeStorage - 1) > 30) {
                v0_1 = 7;
            } else {
                v0_1 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 1; case 1u: return 1; case 2u: return 1; case 3u: return 7; case 4u: return 7; case 5u: return 7; case 6u: return 1; case 7u: return 7; case 8u: return 7; case 9u: return 7; case 10u: return 1; case 11u: return 1; case 12u: return 1; case 13u: return 7; case 14u: return 4; case 15u: return 0; case 16u: return 2; case 17u: return 7; case 18u: return 1; case 19u: return 1; case 20u: return 7; case 21u: return 7; case 22u: return 3; case 23u: return 7; case 24u: return 7; case 25u: return 7; case 26u: return 7; case 27u: return 7; case 28u: return 7; case 29u: return 5; case 30u: return 6; default: return 1; } }(static_cast<unsigned int>(sItemManager::getInstance()->mSwitchStorage.mChangeStorage - 1));
            }
        }
        if (v0_1 < mBag.mLength) {
            return static_cast<cItemBag*>(mBag.mpArray[v0_1]);
        } else {
            v1_0 = nullptr;
        }
    } else {
        if (mBag.mLength <= 1u) {
            v1_0 = nullptr;
        } else {
            v1_0 = mBag.mpArray[1];
        }
    }
    return static_cast<cItemBag*>(v1_0);
}

u32 sItemManager::getWalletItemToPoint(u32 itemId, u32 num, nCharacter::E_WALLET_POINT_TYPE& walletType) {
    walletType = nCharacter::WALLET_POINT_TYPE_INVALID;
    if (mpItemParamList != nullptr) {
        rItemList::rItemParam* pItemParam = mpItemParamList->getItemList(itemId);
        if (pItemParam != nullptr) {
            rItemList::rParam* pKindParam = pItemParam->getItemParam(rItemList::rParam::CURRENCY);
            if (pKindParam != nullptr) {
                if (pKindParam->mKindType == 124) {
                    if (static_cast<unsigned int>((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pKindParam) + 10)) - 1) <= 4) {
                        unsigned short t0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pKindParam) + 12);
                        walletType = static_cast<nCharacter::E_WALLET_POINT_TYPE>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pKindParam) + 10));
                        return num * t0;
                    }
                }
            }
            return 0;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void sItemManager::settingJewelryEquipLimit(const MtTypedArray<CDataJewelryEquipLimit>& list) {
    for (u32 i = 0; i < list.length(); i++) {
        CDataJewelryEquipLimit* pData = list.at(i);
        if (pData != nullptr) {
            mJewelryEquipLimit[i].mCategory = pData->m_ucJewelryType;
            mJewelryEquipLimit[i].mLimit = pData->m_ucEquipNumMax;
        }
    }
}

u8 sItemManager::getJewelryEquipLimit(rItemList::rItemParam::EQUIP_SUB_CATEGORY category) {
    u8 limit = 0;
    switch (category) {
    case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_COMMON:
    case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_RING:
    case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_BRACELET:
    case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_PIERCE:
        for (u32 i = 0; i < 4; i++) {
            if (mJewelryEquipLimit[i].mCategory == category) {
                limit = mJewelryEquipLimit[i].mLimit;
                break;
            }
        }
        break;
    default:
        break;
    }
    return limit;
}

const MtDTI& sItemManager::cHideEquip::getDTI() const {
    return sItemManager::cHideEquip::DTI;
}

const MtDTI& sItemManager::cItemBag::cAreaMasterSuppyData::getDTI() const {
    return sItemManager::cItemBag::cAreaMasterSuppyData::DTI;
}

const MtDTI& sItemManager::cEquipList::getDTI() const {
    return sItemManager::cEquipList::DTI;
}

const MtDTI& sItemManager::cItemBag::cGetItemListData::getDTI() const {
    return sItemManager::cItemBag::cGetItemListData::DTI;
}

const MtDTI& sItemManager::cItemBag::getDTI() const {
    return sItemManager::cItemBag::DTI;
}

const MtDTI& sItemManager::getDTI() const {
    return sItemManager::DTI;
}

const MtDTI& sItemManager::cEquipList::cEquipData::getDTI() const {
    return sItemManager::cEquipList::cEquipData::DTI;
}

const MtDTI& sItemManager::cSortParam::getDTI() const {
    return sItemManager::cSortParam::DTI;
}

const MtDTI& sItemManager::cGPDetail::getDTI() const {
    return sItemManager::cGPDetail::DTI;
}

const MtDTI& sItemManager::stRequest::getDTI() const {
    return sItemManager::stRequest::DTI;
}

const MtDTI& sItemManager::cItemBag::cCraftStartData::getDTI() const {
    return sItemManager::cItemBag::cCraftStartData::DTI;
}

const MtDTI& sItemManager::cItemBag::cGatheringItemData::getDTI() const {
    return sItemManager::cItemBag::cGatheringItemData::DTI;
}

const MtDTI& sItemManager::cItemBag::cCraftColorChange::getDTI() const {
    return sItemManager::cItemBag::cCraftColorChange::DTI;
}

const MtDTI& sItemManager::cItemBag::cCraftUpGradeData::getDTI() const {
    return sItemManager::cItemBag::cCraftUpGradeData::DTI;
}

const MtDTI& sItemManager::cItemList::getDTI() const {
    return sItemManager::cItemList::DTI;
}

const MtDTI& sItemManager::cItemParamList::getDTI() const {
    return sItemManager::cItemParamList::DTI;
}

const MtDTI& sItemManager::cChangeJob::getDTI() const {
    return sItemManager::cChangeJob::DTI;
}

inline sItemManager::cEquipList::cEquipData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cEquipList::cEquipData::MyDTI sItemManager::cEquipList::cEquipData::DTI("sItemManager::cEquipList::cEquipData", &::MtObject::DTI, 32ul, 0u, 0u);

inline sItemManager::cEquipList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cEquipList::MyDTI sItemManager::cEquipList::DTI("sItemManager::cEquipList", &::MtObject::DTI, 88ul, 0u, 0u);

inline sItemManager::cChangeJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cChangeJob::MyDTI sItemManager::cChangeJob::DTI("sItemManager::cChangeJob", &::MtObject::DTI, 24ul, 0u, 0u);

inline sItemManager::cHideEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cHideEquip::MyDTI sItemManager::cHideEquip::DTI("sItemManager::cHideEquip", &::MtObject::DTI, 16ul, 0u, 0u);

inline sItemManager::cItemParamList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemParamList::MyDTI sItemManager::cItemParamList::DTI("sItemManager::cItemParamList", &::MtObject::DTI, 16ul, 0u, 0u);

inline sItemManager::cItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemList::MyDTI sItemManager::cItemList::DTI("sItemManager::cItemList", &::MtObject::DTI, 16ul, 0u, 0u);

inline sItemManager::cSortParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cSortParam::MyDTI sItemManager::cSortParam::DTI("sItemManager::cSortParam", &::MtObject::DTI, 16ul, 0u, 0u);

inline sItemManager::cItemBag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::MyDTI sItemManager::cItemBag::DTI("sItemManager::cItemBag", &::MtObject::DTI, 928ul, 0u, 0u);

inline sItemManager::cItemBag::cGetItemListData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cGetItemListData::MyDTI sItemManager::cItemBag::cGetItemListData::DTI("sItemManager::cItemBag::cGetItemListData", &::MtObject::DTI, 104ul, 0u, 0u);

inline sItemManager::cItemBag::cGatheringItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cGatheringItemData::MyDTI sItemManager::cItemBag::cGatheringItemData::DTI("sItemManager::cItemBag::cGatheringItemData", &::MtObject::DTI, 24ul, 0u, 0u);

inline sItemManager::cItemBag::cCraftStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cCraftStartData::MyDTI sItemManager::cItemBag::cCraftStartData::DTI("sItemManager::cItemBag::cCraftStartData", &::MtObject::DTI, 32ul, 0u, 0u);

inline sItemManager::cItemBag::cCraftUpGradeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cCraftUpGradeData::MyDTI sItemManager::cItemBag::cCraftUpGradeData::DTI("sItemManager::cItemBag::cCraftUpGradeData", &::MtObject::DTI, 24ul, 0u, 0u);

inline sItemManager::cItemBag::cCraftColorChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cCraftColorChange::MyDTI sItemManager::cItemBag::cCraftColorChange::DTI("sItemManager::cItemBag::cCraftColorChange", &::MtObject::DTI, 24ul, 0u, 0u);

inline sItemManager::cItemBag::cAreaMasterSuppyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cItemBag::cAreaMasterSuppyData::MyDTI sItemManager::cItemBag::cAreaMasterSuppyData::DTI("sItemManager::cItemBag::cAreaMasterSuppyData", &::MtObject::DTI, 16ul, 0u, 0u);

inline sItemManager::cGPDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::cGPDetail::MyDTI sItemManager::cGPDetail::DTI("sItemManager::cGPDetail", &::MtObject::DTI, 40ul, 0u, 0u);

inline sItemManager::stRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::stRequest::MyDTI sItemManager::stRequest::DTI("sItemManager::stRequest", &::MtObject::DTI, 152ul, 0u, 0u);

inline sItemManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sItemManager::MyDTI sItemManager::DTI("sItemManager", &::cSystem::DTI, 992ul, 0u, 0u);

template MtTypedArray<sItemManager::cEquipList::cEquipData>::~MtTypedArray();

template MtTypedArray<CDataC2SChangeCharacterEquipInfo>::~MtTypedArray();

template MtTypedArray<sItemManager::cItemParamList>::~MtTypedArray();

template MtTypedArray<cShopGoods>::~MtTypedArray();

template MtTypedArray<sItemManager::cEquipList>::~MtTypedArray();

template MtTypedArray<sItemManager::cItemBag>::~MtTypedArray();

template MtTypedArray<sItemManager::stRequest>::~MtTypedArray();

template void MtTypedArray<cItemParam>::insert(cItemParam*, unsigned int);

