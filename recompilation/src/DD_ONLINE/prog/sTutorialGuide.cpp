// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "sTutorialGuide.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rTutorialDialogMessage.h"
#include "rTutorialList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sQuestManagerExt.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sTutorialGuide::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sTutorialGuide::MyDTI sTutorialGuide::DTI("sTutorialGuide", &::cSystem::DTI, 104ul, 0u, 0u);

sTutorialGuide* sTutorialGuide::mpInstance;

inline sTutorialGuide::cOpenGuideNo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sTutorialGuide::cOpenGuideNo::MyDTI sTutorialGuide::cOpenGuideNo::DTI("sTutorialGuide::cOpenGuideNo", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sTutorialGuide::MyDTI::newInstance() const {
    return new (16u) sTutorialGuide;
}

void* sTutorialGuide::operator new(size_t sz, u32 align) {
    return sTutorialGuide::getAllocator()->memAlloc(sz, align, sTutorialGuide::DTI.getID());
}

void sTutorialGuide::move() {
    for (u32 i = 0; i < mOpenGuideList.length(); i++) {
        mOpenGuideList[i]->move();
    }
    for (u32 i = 0; i < mpTutorialList->mArray.length(); i++) {
        if (!isOpenGuide(mpTutorialList->mArray[i]->mId)) {
            continue;
        }
        if (sQuestManagerExt::getInstance()->isClearedMainQuest(nQuest::QUEST_ID(mpTutorialList->mArray[i]->mOpenQuestId))
            || sQuestManagerExt::getInstance()->isClearedEndContents(nQuest::QUEST_ID(mpTutorialList->mArray[i]->mOpenQuestId))
            || sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(mpTutorialList->mArray[i]->mOpenQuestId))) {
            openGuide(mpTutorialList->mArray[i]->mId);
        }
    }
}

void sTutorialGuide::cOpenGuideNo::move() {
    if (mRno == 0) {
        if (isArcLoadFinish()) {
            MtString tagName;
            tagName.format("tutorial_guide_%d", mGuideNo);
            mpDialogMsg = static_cast<rTutorialDialogMessage*>(sArchiveManager::getInstance()->createRes(tagName.ptr(), "RES_ID_TGUIDE_TDM", 1u, false));
            mpMessage = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(tagName.ptr(), "RES_ID_TGUIDE_GMD", 1u, false));
            mRno = 1;
        }
    }
}

void sTutorialGuide::openGuide(u32 guideNo) {
    if (getTutorialNode(guideNo) == nullptr) {
        return;
    }
    cCharacterData::stTutorialGuide* pTutorialGuide = &sGame::getInstance()->mCharData.mCharData.mTutorialGuide;
    if (pTutorialGuide->mFinishTutorial[guideNo / 32] & (1u << (guideNo % 32))) {
        return;
    }
    addOpenGuideNo(guideNo);
    mOpenGuideList.sort(guideSort, 0);
    pTutorialGuide->mFinishTutorial[guideNo / 32] |= 1u << (guideNo % 32);
    registerLatestGuide(guideNo);
    sQuestManagerExt::getInstance()->isClearedMainQuest(nQuest::QUEST_ID(1));
    mDispGuideNo = guideNo;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_TUTORIAL, getGuideName(guideNo), nullptr);
    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_TUTORIAL, true);
}

void sTutorialGuide::loadGuideArc(u32 GuideNo) {
    for (u32 i = 0; i < mOpenGuideList.length(); i++) {
        mOpenGuideList[i]->releaseArchive();
    }
    for (u32 i = 0; i < mOpenGuideList.length(); i++) {
        if (mOpenGuideList[i]->mGuideNo == GuideNo) {
            mOpenGuideList[i]->requestArchive();
            break;
        }
    }
}

bool sTutorialGuide::isFinishLoadGuideData(u32 GuideNo) {
    if (mOpenGuideList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mOpenGuideList.getBuffer()[static_cast<int>(i)]) + 8)) == GuideNo) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOpenGuideList.getBuffer()[static_cast<int>(i)]) + 24)) != 0) && ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOpenGuideList.getBuffer()[static_cast<int>(i)]) + 16)) != 0)) {
                    return true;
                }
                return false;
            }
            i += 1u;
        } while (i < mOpenGuideList.mLength);
    }
    return false;
}

void sTutorialGuide::createGuideData(u32 GuideNo) {
    MT_CHAR tagname[64];
    snprintf(tagname, 64ul, "tutorial_guide_%d", static_cast<int>(GuideNo));
    rGUIMessage* pMsg = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(tagname, "RES_ID_TGUIDE_GMD", 1u, false));
    if (pMsg == nullptr) {
        return;
    }
    mpTutorialDetail = pMsg;
    pMsg->addRef();
    pMsg->release();
}

MT_CTSTR sTutorialGuide::getGuideName(u32 GuideNo) {
    if (mpTutorialList != nullptr) {
        u32 v0_3 = mpTutorialList->mArray.mLength;
        if (v0_3 != 0) {
            MtObject* * v0_1 = mpTutorialList->mArray.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                rTutorialList::cTutorialNode* pNode = static_cast<rTutorialList::cTutorialNode*>(v0_1[static_cast<int>(i0_2)]);
                if (pNode->mId == GuideNo) {
                    if (pNode != nullptr) {
                        if (mpTutorialName != nullptr) {
                            return mpTutorialName->getMessage(pNode->mTitleGmdIdx);
                        }
                    }
                    return "";
                } else {
                    if ((i0_2 + 1u) < v0_3) {
                        i0_2 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return "";
}

u32 sTutorialGuide::getCategory(u32 GuideNo) {
    unsigned int v2_0;
    if (mpTutorialList == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_3 = mpTutorialList->mArray.mLength;
        if (v0_3 == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_1 = mpTutorialList->mArray.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8)) != GuideNo) {
                    if ((i0_2 + 1u) < v0_3) {
                        i0_2 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_1[static_cast<int>(i0_2)] == nullptr) {
                        v2_0 = 0;
                    } else {
                        v2_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 20);
                    }
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

const MtTypedArray<sTutorialGuide::cOpenGuideNo>& sTutorialGuide::getOpenGuideList() const {
    return mOpenGuideList;
}

void sTutorialGuide::addOpenGuideNo(u32 openGuideNo) {
    cOpenGuideNo* pGuideNo = new (16u) cOpenGuideNo(openGuideNo, getSortNo(openGuideNo));
    mOpenGuideList.add(pGuideNo);
}

bool sTutorialGuide::guideSort(const sTutorialGuide::cOpenGuideNo* a, const sTutorialGuide::cOpenGuideNo* b, u32 param) {
    return a->mSortNo >= b->mSortNo;
}

sTutorialGuide::cOpenGuideNo* sTutorialGuide::getOpenGuideData(u32 GuideNo) {
    if (mOpenGuideList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mOpenGuideList.getBuffer()[static_cast<int>(i)]) + 8)) == GuideNo) {
                return static_cast<cOpenGuideNo*>(mOpenGuideList.getBuffer()[static_cast<int>(i)]);
            }
            i += 1u;
        } while (i < mOpenGuideList.mLength);
    }
    return nullptr;
}

void sTutorialGuide::createResouce() {
    rTutorialList* pList = static_cast<rTutorialList*>(sArchiveManager::getInstance()->createRes("tutorial_guide", "RES_ID_TUTO_GUIDE_LIST", 1u, false));
    if (pList != nullptr) {
        mpTutorialList = pList;
        pList->addRef();
        pList->release();
        rGUIMessage* pName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("tutorial_guide", "RES_ID_TUTO_GUIDE_NAME", 1u, false));
        if (pName != nullptr) {
            mpTutorialName = pName;
            pName->addRef();
            pName->release();
        }
    } else {
        rGUIMessage* pName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("tutorial_guide", "RES_ID_TUTO_GUIDE_NAME", 1u, false));
        if (pName != nullptr) {
            mpTutorialName = pName;
            pName->addRef();
            pName->release();
        }
    }
}

void sTutorialGuide::registerGuideFromSavedata() {
    cCharacterData::stTutorialGuide* pTutorialGuide = &sGame::getInstance()->mCharData.mCharData.mTutorialGuide;
    for (u32 i = 0; i < cCharacterData::stTutorialGuide::TUTORIAL_GUIDE_NUM; i++) {
        if (pTutorialGuide->mFinishTutorial[i / 32] & (1u << (i % 32))) {
            if (isOpenGuide(i)) {
                addOpenGuideNo(i);
            }
        }
    }
    mOpenGuideList.sort(guideSort, 0);
}

u32 sTutorialGuide::getLatestTutorialGuideNum() {
    u32 num = 0;
    cCharacterData::stTutorialGuide* pTutorialGuide = &sGame::getInstance()->mCharData.mCharData.mTutorialGuide;
    for (u32 i = 0; i < 5; i++) {
        if (pTutorialGuide->mLatestTutorial[i] == 0) {
            break;
        }
        num++;
    }
    return num;
}

u32 sTutorialGuide::getLatestTutorialGuide(u32 index) {
    return sGame::getInstance()->mCharData.mCharData.mTutorialGuide.mLatestTutorial[index];
}

void sTutorialGuide::finalGame() {
    if (mpTutorialDetail != nullptr) {
        mpTutorialDetail->release();
        mpTutorialDetail = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpTutorialName != nullptr) {
        mpTutorialName->release();
        mpTutorialName = nullptr;
    }
    if (mpTutorialList != nullptr) {
        mpTutorialList->release();
        mpTutorialList = nullptr;
    }
    if (mOpenGuideList.mLength != 0) {
        u32 v0_0 = mOpenGuideList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mOpenGuideList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mOpenGuideList.mpArray[i0_3];
                v1_0 = mOpenGuideList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOpenGuideList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOpenGuideList.mpArray));
    }
    mOpenGuideList.mpArray = nullptr;
    mOpenGuideList.mBufsiz = 0;
    mOpenGuideList.mLength = 0;
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicketTGuide != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketTGuide);
        mArcTicketTGuide = t0;
    }
    mDispGuideNo = 0;
}

sTutorialGuide::sTutorialGuide() {
    sTutorialGuide::mpInstance = this;
    mDispGuideNo = 0;
    mpTutorialDetail = nullptr;
    mpTutorialName = nullptr;
    mpTutorialList = nullptr;
    mpGUISystemMsg = nullptr;
    mArcTicketTGuide = sArchiveManager::INVALID_TICKET;
}

sTutorialGuide::~sTutorialGuide() {
    if (mOpenGuideList.mLength != 0) {
        u32 v0_0 = mOpenGuideList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mOpenGuideList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mOpenGuideList.mpArray[i0_3];
                v1_0 = mOpenGuideList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOpenGuideList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOpenGuideList.mpArray));
    }
    mOpenGuideList.mpArray = nullptr;
    mOpenGuideList.mBufsiz = 0;
    mOpenGuideList.mLength = 0;
    sTutorialGuide::mpInstance = nullptr;
}

void sTutorialGuide::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mOpenGuideList", static_cast<MtObject*>(&mOpenGuideList), 0u, 0u);
}

MtObject* sTutorialGuide::cOpenGuideNo::MyDTI::newInstance() const {
    return new (16u) sTutorialGuide::cOpenGuideNo(0, 0);
}

sTutorialGuide::cOpenGuideNo::~cOpenGuideNo() {
    if (mpMessage != nullptr) {
        mpMessage->release();
        mpMessage = nullptr;
    }
    if (mpDialogMsg != nullptr) {
        mpDialogMsg->release();
        mpDialogMsg = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
    }
}

void sTutorialGuide::cOpenGuideNo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mGuideNo", &mGuideNo, 0u, 0u);
}

u32 sTutorialGuide::cOpenGuideNo::getImageId(u32 PageIdx) {
    if (mpDialogMsg != nullptr) {
        if (PageIdx < mpDialogMsg->mPageInfo.mLength) {
            return static_cast<rTutorialDialogMessage::cDialogPage*>(mpDialogMsg->mPageInfo.getBuffer()[static_cast<int>(PageIdx)])->mImageId;
        }
    }
    return 0;
}

const MtDTI& sTutorialGuide::getDTI() const {
    return sTutorialGuide::DTI;
}

const MtDTI& sTutorialGuide::cOpenGuideNo::getDTI() const {
    return sTutorialGuide::cOpenGuideNo::DTI;
}

template MtTypedArray<sTutorialGuide::cOpenGuideNo>::~MtTypedArray();

