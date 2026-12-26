// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateAreaMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cMenuBase.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateAreaMaster::getDTI() const {
    return cTalkStateAreaMaster::DTI;
}

void* cTalkStateAreaMaster::operator new(size_t sz, u32 align) {
    return cTalkStateAreaMaster::getAllocator()->memAlloc(sz, align, cTalkStateAreaMaster::DTI.getID());
}

nTalk::TALK_STATE cTalkStateAreaMaster::getState() const {
    return nTalk::TALK_STATE_AREA_MASTER;
}

void cTalkStateAreaMaster::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateAreaMaster::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateAreaMaster::update() {
    // Approximate from the ELF
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            sGame* t1 = sGame::mpInstance;
            u32 t2 = t1->getArea(static_cast<MtVector3*>(nullptr));
            if (((t1->mCharData.mCharData.mAreaMasterInfo.mAreaMasterTalked[t2 >> 5] >> (t2 & 31u)) & 1u) == 0) {
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
            break;
        }
        case 1:
        {
            routineFirstTalkInit();
            break;
        }
        case 2:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
            }
            break;
        }
        case 3:
        {
            sGame* t3 = sGame::mpInstance;
            u32 t4 = t3->getArea(static_cast<MtVector3*>(nullptr));
            t3->mCharData.mCharData.mAreaMasterInfo.mAreaMasterTalked[t4 >> 5] = static_cast<unsigned int>(static_cast<unsigned long>(t3->mCharData.mCharData.mAreaMasterInfo.mAreaMasterTalked[t4 >> 5]) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(t4) & 31)));
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
            break;
        }
        case 4:
        {
            routineUIInit();
            break;
        }
        case 5:
        {
            if (((sMenu::mpInstance)->mMenuAreaMaster.cMenuAreaMaster::moveAreaMaster() & -2) == 2) {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
                if (sMenu::getInstance()->mMenuAreaMasterRankUp.getRequestMessage() > -1) {
                    sTalkManager::getInstance()->requestMessageFromGroupSerial(static_cast<u32>(sMenu::getInstance()->mMenuAreaMasterRankUp.getRequestMessage()));
                    sMenu::getInstance()->mMenuAreaMasterRankUp.mRequestMessage = -1;
                } else {
                    if (sMenu::getInstance()->mMenuAreaMaster.getSuppliesTalkMsgNo() > -1) {
                        sTalkManager::getInstance()->requestMessageFromGroupType(static_cast<u32>(sMenu::getInstance()->mMenuAreaMaster.getSuppliesTalkMsgNo()));
                        sMenu::getInstance()->mMenuAreaMaster.mSuppliesTalkMsgNo = -1;
                    }
                }
            } else {
                if (sMenu::getInstance()->mMenuAreaMasterRankUp.getRequestMessage() > -1) {
                    sTalkManager::getInstance()->requestMessageFromGroupSerial(static_cast<u32>(sMenu::getInstance()->mMenuAreaMasterRankUp.getRequestMessage()));
                    sMenu::getInstance()->mMenuAreaMasterRankUp.mRequestMessage = -1;
                } else {
                    if (sMenu::getInstance()->mMenuAreaMaster.getSuppliesTalkMsgNo() > -1) {
                        sTalkManager::getInstance()->requestMessageFromGroupType(static_cast<u32>(sMenu::getInstance()->mMenuAreaMaster.getSuppliesTalkMsgNo()));
                        sMenu::getInstance()->mMenuAreaMaster.mSuppliesTalkMsgNo = -1;
                    }
                }
            }
            break;
        }
        case 6:
        {
            static_cast<sGUIExt*>(sGUI::mpInstance)->deleteShopTitle();
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateAreaMaster::routineFirstTalkInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(42u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(2), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

__attribute__((weak)) void cTalkStateAreaMaster::routineUIInit() {
    DDON_STUB("cTalkStateAreaMaster::routineUIInit")
    /* stub */
}

cTalkStateAreaMaster::cTalkStateAreaMaster() {
}

cTalkStateAreaMaster::~cTalkStateAreaMaster() {
}

void cTalkStateAreaMaster::createProperty(MtPropertyList& s) {
}

inline cTalkStateAreaMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAreaMaster::MyDTI cTalkStateAreaMaster::DTI("cTalkStateAreaMaster", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateAreaMaster::MyDTI::newInstance() const {
    return new (16u) cTalkStateAreaMaster;
}

