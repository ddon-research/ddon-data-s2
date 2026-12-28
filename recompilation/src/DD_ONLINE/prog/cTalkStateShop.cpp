// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateShop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sNpcManager.h"
#include "sTalkManager.h"
#include "uGUIBase.h"
#include "uGUIShop.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 shopConvTbl[8][2] = {
    {3, 3},
    {4, 0},
    {5, 1},
    {6, 2},
    {8, 1},
    {9, 1},
    {19, 4},
    {20, 5},
};

MtObject* cTalkStateShop::MyDTI::newInstance() const {
    return nullptr;
}

void cTalkStateShop::initialize() {
    cTalkState::initialize();
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    u32 shopType = nTalk::talkState2FuncId(getState());
    mShopId = sNpcManager::getInstance()->getFunctionParam(pTalkCp->getNpcId(), shopType);
    for (u32 i = 0; i < 8; i++) {
        if (shopType == shopConvTbl[i][0]) {
            mShopType = shopConvTbl[i][1];
            break;
        }
    }
}

void cTalkStateShop::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateShop::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                sTalkManager::getInstance()->deleteGUISingleton();
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                routineCreate();
            }
        }
    } else {
        talkEnd();
    }
}

void cTalkStateShop::routineCreate() {
    if ((mShopType - 4u) <= 2u) {
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::ORB_SHOP, sGUIExt::SHOPTITLE_TYPE::DOGMAORB);
        uGUIShop* pGUIShop = static_cast<uGUIShop*>(sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIShop::DTI)));
        if (pGUIShop != nullptr) {
            pGUIShop->mType = static_cast<sItemManager::cShop::ShopType>(mShopType);
            pGUIShop->mShopID = mShopId;
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        } else {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::SHOP, sGUIExt::SHOPTITLE_TYPE::GOLD);
        uGUIShop* pGUIShop = static_cast<uGUIShop*>(sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIShop::DTI)));
        if (pGUIShop != nullptr) {
            pGUIShop->mType = static_cast<sItemManager::cShop::ShopType>(mShopType);
            pGUIShop->mShopID = mShopId;
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        } else {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    }
}

cTalkStateShop::cTalkStateShop() {
    mShopType = 0;
    mShopId = 0;
}

cTalkStateShop::~cTalkStateShop() {
}

void cTalkStateShop::createProperty(MtPropertyList& s) {
}

MtObject* cTalkStateShopGeneral::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopGeneral;
}

void* cTalkStateShopGeneral::operator new(size_t sz, u32 align) {
    return cTalkStateShopGeneral::getAllocator()->memAlloc(sz, align, cTalkStateShopGeneral::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopGeneral::getState() const {
    return nTalk::TALK_STATE_SHOP_GENERAL;
}

MtObject* cTalkStateShopItem::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopItem;
}

void* cTalkStateShopItem::operator new(size_t sz, u32 align) {
    return cTalkStateShopItem::getAllocator()->memAlloc(sz, align, cTalkStateShopItem::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopItem::getState() const {
    return nTalk::TALK_STATE_SHOP_ITEM;
}

MtObject* cTalkStateShopEquip::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopEquip;
}

void* cTalkStateShopEquip::operator new(size_t sz, u32 align) {
    return cTalkStateShopEquip::getAllocator()->memAlloc(sz, align, cTalkStateShopEquip::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopEquip::getState() const {
    return nTalk::TALK_STATE_SHOP_EQUIP;
}

MtObject* cTalkStateShopMaterial::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopMaterial;
}

void* cTalkStateShopMaterial::operator new(size_t sz, u32 align) {
    return cTalkStateShopMaterial::getAllocator()->memAlloc(sz, align, cTalkStateShopMaterial::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopMaterial::getState() const {
    return nTalk::TALK_STATE_SHOP_MATERIAL;
}

MtObject* cTalkStateShopWeapon::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopWeapon;
}

void* cTalkStateShopWeapon::operator new(size_t sz, u32 align) {
    return cTalkStateShopWeapon::getAllocator()->memAlloc(sz, align, cTalkStateShopWeapon::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopWeapon::getState() const {
    return nTalk::TALK_STATE_SHOP_WEAPON;
}

MtObject* cTalkStateShopArmor::MyDTI::newInstance() const {
    return new (16u) cTalkStateShopArmor;
}

void* cTalkStateShopArmor::operator new(size_t sz, u32 align) {
    return cTalkStateShopArmor::getAllocator()->memAlloc(sz, align, cTalkStateShopArmor::DTI.getID());
}

nTalk::TALK_STATE cTalkStateShopArmor::getState() const {
    return nTalk::TALK_STATE_SHOP_ARMOR;
}

MtObject* cTalkStateOrbCrest::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbCrest;
}

void* cTalkStateOrbCrest::operator new(size_t sz, u32 align) {
    return cTalkStateOrbCrest::getAllocator()->memAlloc(sz, align, cTalkStateOrbCrest::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbCrest::getState() const {
    return nTalk::TALK_STATE_ORB_CREST;
}

MtObject* cTalkStateOrbMaterial::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbMaterial;
}

void* cTalkStateOrbMaterial::operator new(size_t sz, u32 align) {
    return cTalkStateOrbMaterial::getAllocator()->memAlloc(sz, align, cTalkStateOrbMaterial::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbMaterial::getState() const {
    return nTalk::TALK_STATE_ORB_MATERIAL;
}

const MtDTI& cTalkStateShop::getDTI() const {
    return cTalkStateShop::DTI;
}

const MtDTI& cTalkStateShopGeneral::getDTI() const {
    return cTalkStateShopGeneral::DTI;
}

const MtDTI& cTalkStateShopItem::getDTI() const {
    return cTalkStateShopItem::DTI;
}

const MtDTI& cTalkStateShopEquip::getDTI() const {
    return cTalkStateShopEquip::DTI;
}

const MtDTI& cTalkStateShopMaterial::getDTI() const {
    return cTalkStateShopMaterial::DTI;
}

const MtDTI& cTalkStateShopWeapon::getDTI() const {
    return cTalkStateShopWeapon::DTI;
}

const MtDTI& cTalkStateShopArmor::getDTI() const {
    return cTalkStateShopArmor::DTI;
}

const MtDTI& cTalkStateOrbCrest::getDTI() const {
    return cTalkStateOrbCrest::DTI;
}

const MtDTI& cTalkStateOrbMaterial::getDTI() const {
    return cTalkStateOrbMaterial::DTI;
}

inline cTalkStateShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShop::MyDTI cTalkStateShop::DTI("cTalkStateShop", &::cTalkState::DTI, 24ul, 0u, 1u);

inline cTalkStateShopGeneral::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopGeneral::MyDTI cTalkStateShopGeneral::DTI("cTalkStateShopGeneral", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateShopItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopItem::MyDTI cTalkStateShopItem::DTI("cTalkStateShopItem", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateShopEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopEquip::MyDTI cTalkStateShopEquip::DTI("cTalkStateShopEquip", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateShopMaterial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopMaterial::MyDTI cTalkStateShopMaterial::DTI("cTalkStateShopMaterial", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateShopWeapon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopWeapon::MyDTI cTalkStateShopWeapon::DTI("cTalkStateShopWeapon", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateShopArmor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateShopArmor::MyDTI cTalkStateShopArmor::DTI("cTalkStateShopArmor", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateOrbCrest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbCrest::MyDTI cTalkStateOrbCrest::DTI("cTalkStateOrbCrest", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

inline cTalkStateOrbMaterial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbMaterial::MyDTI cTalkStateOrbMaterial::DTI("cTalkStateOrbMaterial", &::cTalkStateShop::DTI, 24ul, 0u, 0u);

