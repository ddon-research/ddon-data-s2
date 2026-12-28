// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uScrModelDayNight.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDDMaterialCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uScrModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern MtHermiteCurve elf_BlendRate_25b68c8 __asm__("_ZL9BlendRate") __attribute__((visibility("hidden")));

inline uScrBaseModelDayNight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrBaseModelDayNight::MyDTI uScrBaseModelDayNight::DTI("uScrBaseModelDayNight", &::uScrBaseModel::DTI, 9392ul, 0u, 0u);

MtObject* uScrBaseModelDayNight::MyDTI::newInstance() const {
    return new (16u) uScrBaseModelDayNight;
}

uScrBaseModelDayNight::~uScrBaseModelDayNight() {
}

void uScrBaseModelDayNight::setup() {
    this->uScrBaseModel::setup();
    mMatCtrl.mpOwner = static_cast<uBaseModel*>(this);
    mMatCtrl.init();
    mMatCtrl.setMaterialMode(9u);
}

void uScrBaseModelDayNight::move() {
    if (mMatCtrl.mMaterialMode == 9 && sWeatherManager::getInstance() != nullptr) {
        cDDMaterialCtrl::cShaderDataConstantMaterialColor* p_mat_ctrl = mMatCtrl.getConstantMaterialColor();
        if (p_mat_ctrl != nullptr) {
            f32 rate = ::elf_BlendRate_25b68c8.getValue(sWeatherManager::getInstance()->getDayNightBlendRate());
            p_mat_ctrl->setDiffuse(mNightColor, rate);
        }
    }
    uScrBaseModel::move();
}

void uScrBaseModelDayNight::moveAfter() {
    this->uScrBaseModel::moveAfter();
    mMatCtrl.setCommonState();
}

void uScrBaseModelDayNight::setModel(rModel* pmod) {
    this->uBaseModel::setModel(pmod);
    if ((mBeFlag & 7u) != 2) {
        return;
    }
    mMatCtrl.resetDataMaterialDefaultColors();
}

void uScrBaseModelDayNight::setMaterialMode(u32 mode) {
    mMatCtrl.setMaterialMode(mode);
}

u32 uScrBaseModelDayNight::getMaterialMode() {
    return mMatCtrl.mMaterialMode;
}

void uScrBaseModelDayNight::createProperty(MtPropertyList& s) {
    this->uScrBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNightColor", &mNightColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "MaterialMode", reinterpret_cast<MT_MFUNC>(&::uScrBaseModelDayNight::getMaterialMode), reinterpret_cast<MT_MFUNC>(&::uScrBaseModelDayNight::setMaterialMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

const MtDTI& uScrBaseModelDayNight::getDTI() const {
    return uScrBaseModelDayNight::DTI;
}

