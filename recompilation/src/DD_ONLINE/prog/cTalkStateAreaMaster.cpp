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
#include "cCharacterData.h"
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

inline cTalkStateAreaMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAreaMaster::MyDTI cTalkStateAreaMaster::DTI("cTalkStateAreaMaster", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateAreaMaster::MyDTI::newInstance() const {
    return new (16u) cTalkStateAreaMaster;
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
    cTalkState::update();
    switch (getRno0()) {
    case R0_START:
        routineStart();
        break;
    case R0_FIRST_TALK_INIT:
        routineFirstTalkInit();
        break;
    case R0_FIRST_TALK_DISP:
        routineFirstTalkDisp();
        break;
    case R0_FIRST_TALK_END:
        routineFirstTalkEnd();
        break;
    case R0_UI_INIT:
        routineUIInit();
        break;
    case R0_UI_MAIN:
        routineUIMain();
        break;
    case R0_END:
        routineEnd();
        break;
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

void cTalkStateAreaMaster::routineUIInit() {
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::AREA_MASTER, sGUIExt::SHOPTITLE_TYPE::GOLD);
    uNpc* pNpc = static_cast<uNpc*>(sTalkManager::getInstance()->getTalkTarget());
    if (pNpc != nullptr) {
        MtVector3 pos = pNpc->getPos();
        u32 areaId = sGame::getInstance()->getArea(&pos);
        sQuestManagerExt::getInstance()->setAreaId(areaId);
    }
    sMenu::getInstance()->getMenuAreaMaster()->initAreaMaster();
    sQuestManagerExt::getInstance()->notifyOpenAreaMaster();
    setRno0(R0_UI_MAIN, 0);
}

cTalkStateAreaMaster::cTalkStateAreaMaster() {
}

cTalkStateAreaMaster::~cTalkStateAreaMaster() {
}

void cTalkStateAreaMaster::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateAreaMaster::getDTI() const {
    return cTalkStateAreaMaster::DTI;
}

