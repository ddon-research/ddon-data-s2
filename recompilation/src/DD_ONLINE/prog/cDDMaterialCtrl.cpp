// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cDDMaterialCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cBakeModel.h"
#include "cComponentManager.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "nDrawDDMaterialStd.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawMaterialStdEst.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOActorModel.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "uScrModel.h"
#include "uSkyWaterModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cDDMaterialCtrl::getDTI() const {
    return cDDMaterialCtrl::DTI;
}

void* cDDMaterialCtrl::operator new(size_t sz, u32 align) {
    return cDDMaterialCtrl::getAllocator()->memAlloc(sz, align, cDDMaterialCtrl::DTI.getID());
}

__attribute__((noinline)) cDDMaterialCtrl::~cDDMaterialCtrl() {
    DDON_STUB("cDDMaterialCtrl::~cDDMaterialCtrl")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::createProperty(MtPropertyList& s) {
    DDON_STUB("cDDMaterialCtrl::createProperty")
    /* stub */
}

void cDDMaterialCtrl::update() {
    if ((mControlEnable & CONTROL_TYPE_FREEZE) != 0) {
        if (mShaderMode < 8u) {
            mShaderData.at(mShaderMode)->update();
        }
    }
    if (mMaterialMode < 25u) {
        mMaterialData.at(mMaterialMode)->update();
    }
    mAnimRetData.at(0)->update();
    mAnimAdvData.at(0)->update();
}

void cDDMaterialCtrl::setCommonState() {
    if (mpBakeModel != nullptr) {
        if (mpBakeModel->mMaterialNum != 0) {
            unsigned int i0_3 = 0;
            for (cBakeModel* v0_5 = mpBakeModel;;) {
                nDraw::Material* t0 = v0_5->getMaterial(i0_3);
                setCommonState(t0, mpBakeModel->getModel(), i0_3);
                if ((i0_3 + 1u) < mpBakeModel->mMaterialNum) {
                    i0_3 += 1u;
                    v0_5 = mpBakeModel;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mpOwner != nullptr) {
            if (mpOwner->mMaterialNum != 0) {
                unsigned int i2_3 = 0;
                for (uBaseModel* v2_5 = mpOwner;;) {
                    nDraw::Material* t1 = v2_5->getMaterial(i2_3);
                    setCommonState(t1, mpOwner->mpModel, i2_3);
                    if ((i2_3 + 1u) < mpOwner->mMaterialNum) {
                        i2_3 += 1u;
                        v2_5 = mpOwner;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    setCacheNone();
}

__attribute__((weak)) void cDDMaterialCtrl::setCommonState(nDraw::Material* pmaterial, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::setCommonState")
    /* stub */
}

void cDDMaterialCtrl::setCacheNone() {
    if (!static_cast<cShaderDataDamage*>(mBaseShaderData.mpArray[mBaseShaderMode])->mIsCacheNone) {
        if (!static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[mShaderMode])->mIsCacheNone) {
            if (!static_cast<cShaderDataEmission*>(mEmissionData.mpArray[mEmissionMode])->mIsCacheNone) {
                if (!static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mOutlineMode])->mIsCacheNone) {
                    if (!static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[mMaterialMode])->mIsCacheNone) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mAnimAdvData.mpArray) + 32)) == 0) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mAnimRetData.mpArray) + 32)) == 0) {
                                if (static_cast<cDDMaterialCtrl::cShaderData*>(*mOldData.mpArray)->getCacheFlag()) {
                                    if (mpOwner != nullptr) {
                                        mpOwner->mCommandCacheOffNow = true;
                                    }
                                }
                            } else {
                                if (mpOwner != nullptr) {
                                    mpOwner->mCommandCacheOffNow = true;
                                }
                            }
                        } else {
                            if (mpOwner != nullptr) {
                                mpOwner->mCommandCacheOffNow = true;
                            }
                        }
                    } else {
                        if (mpOwner != nullptr) {
                            mpOwner->mCommandCacheOffNow = true;
                        }
                    }
                } else {
                    if (mpOwner != nullptr) {
                        mpOwner->mCommandCacheOffNow = true;
                    }
                }
            } else {
                if (mpOwner != nullptr) {
                    mpOwner->mCommandCacheOffNow = true;
                }
            }
        } else {
            if (mpOwner != nullptr) {
                mpOwner->mCommandCacheOffNow = true;
            }
        }
    } else {
        if (mpOwner != nullptr) {
            mpOwner->mCommandCacheOffNow = true;
        }
    }
    static_cast<cShaderDataDamage*>(mBaseShaderData.mpArray[mBaseShaderMode])->mIsCacheNone = false;
    static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[mShaderMode])->mIsCacheNone = false;
    static_cast<cShaderDataEmission*>(mEmissionData.mpArray[mEmissionMode])->mIsCacheNone = false;
    static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mOutlineMode])->mIsCacheNone = false;
    static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[mMaterialMode])->mIsCacheNone = false;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mAnimAdvData.mpArray) + 32) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mAnimRetData.mpArray) + 32) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mOldData.mpArray) + 32) = 0;
}

__attribute__((weak)) void cDDMaterialCtrl::setBaseShaderMode(u32 mode) {
    DDON_STUB("cDDMaterialCtrl::setBaseShaderMode")
    /* stub */
}

static auto ddon_emit_0x01964320 __attribute__((used)) = &cDDMaterialCtrl::getBaseShaderMode;

void cDDMaterialCtrl::setShaderMode(u32 mode) {
    if (mode <= 7u) {
        if (mShaderMode != mode) {
            static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[mShaderMode])->end(mpOwner, mode);
            static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[mode])->init(mpOwner, mpBakeModel, this);
            mShaderMode = mode;
            copyModeToEquip(1u);
        }
    }
}

static auto ddon_emit_0x01964330 __attribute__((used)) = &cDDMaterialCtrl::getShaderMode;

void cDDMaterialCtrl::setEmissionMode(u32 mode) {
    if (mode <= 1u) {
        if (mEmissionMode != mode) {
            static_cast<cShaderDataEmission*>(mEmissionData.mpArray[mEmissionMode])->end(mpOwner, mode);
            static_cast<cShaderDataEmission*>(mEmissionData.mpArray[mode])->init(mpOwner, mpBakeModel, this);
            mEmissionMode = mode;
            getTargetModelArray(static_cast<MtTypedArray<uDDOModel>*>(nullptr));
        }
    }
}

static auto ddon_emit_0x01964340 __attribute__((used)) = &cDDMaterialCtrl::getEmissionMode;

void cDDMaterialCtrl::setOutlineMode(u32 mode) {
    if (mode <= 2u) {
        if (mOutlineMode != mode) {
            if (mOutlineMode != 2) {
                static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mOutlineMode])->end(mpOwner, mode);
                static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mode])->init(mpOwner, mpBakeModel, this);
                mOutlineMode = mode;
                getTargetModelArray(static_cast<MtTypedArray<uDDOModel>*>(nullptr));
            }
        }
    }
}

static auto ddon_emit_0x01964350 __attribute__((used)) = &cDDMaterialCtrl::getOutlineMode;

void cDDMaterialCtrl::setOutlineModeFromSdl(u32 mode) {
    if (mode <= 2u) {
        if (mOutlineMode != mode) {
            static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mOutlineMode])->end(mpOwner, mode);
            static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mode])->init(mpOwner, mpBakeModel, this);
            mOutlineMode = mode;
            getTargetModelArray(static_cast<MtTypedArray<uDDOModel>*>(nullptr));
        }
    }
}

void cDDMaterialCtrl::setMaterialMode(u32 mode) {
    u32 v0_1;
    if (mode != 0) {
        v0_1 = mode;
    } else {
        v0_1 = mDefMaterialMode;
    }
    if (v0_1 <= 24u) {
        if (mMaterialMode != v0_1) {
            static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[mMaterialMode])->end(mpOwner, v0_1);
            static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[v0_1])->init(mpOwner, mpBakeModel, this);
            mMaterialMode = v0_1;
            getTargetModelArray(static_cast<MtTypedArray<uDDOModel>*>(nullptr));
            return;
        }
    }
}

static auto ddon_emit_0x01964360 __attribute__((used)) = &cDDMaterialCtrl::getMaterialMode;

void cDDMaterialCtrl::setDataMaterialDiffuseColor(const MtVector4& color) {
    cShaderDataMaterialColor* p_sh = static_cast<cShaderDataMaterialColor*>(mMaterialData.getBuffer()[1]);
    if (p_sh == nullptr) {
        return;
    }
    p_sh->mDiffuseColor = color;
    p_sh->mDiffuseColorRate = 1.0f;
    p_sh->mIsCacheNone = true;
}

void cDDMaterialCtrl::setDataMaterialSpecularColor(const MtVector4& color) {
    cShaderDataMaterialColor* p_sh = static_cast<cShaderDataMaterialColor*>(mMaterialData.getBuffer()[1]);
    if (p_sh == nullptr) {
        return;
    }
    p_sh->mSpecularColor = color;
    p_sh->mSpecularColorRate = 1.0f;
    p_sh->mIsCacheNone = true;
}

void cDDMaterialCtrl::resetDataMaterialDefaultColors() {
    if ((*mMaterialData.mpArray) == nullptr) {
        return;
    }
    static_cast<cDDMaterialCtrl::cShaderDataMaterialToDefaultColor*>(*mMaterialData.mpArray)->createDefaultColors();
}

void cDDMaterialCtrl::getTargetModelArray(MtTypedArray<uDDOModel>* pTargetArray) {
    if (mpOwner == nullptr) {
        return;
    }
    cpDDMrlMgr* pOwnerMM = nullptr;
    if (mOwnerModelKind & 1) {
        uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpOwner);
        pOwnerMM = pDDOModel->mpDDMrlMgr;
    }
    if (mOwnerModelKind & 0x10) {
        uDDOActorModel* pDDOAcModel = static_cast<uDDOActorModel*>(mpOwner);
        pOwnerMM = pDDOAcModel->getMrlMgr();
    }
    MtTypedArray<uDDOModel> TargetArray;
    if (pOwnerMM != nullptr) {
        pOwnerMM->getTargetModelArray(&TargetArray, false);
    }
}

__attribute__((weak)) void cDDMaterialCtrl::copyModeToEquip(u32 mode) {
    DDON_STUB("cDDMaterialCtrl::copyModeToEquip")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::init() {
    DDON_STUB("cDDMaterialCtrl::init")
    /* stub */
}

void cDDMaterialCtrl::resetAllMode() {
    setBaseShaderMode(1);
    if (mShaderMode != 0) {
        static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[mShaderMode])->end(mpOwner, 0);
        static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[0])->init(mpOwner, mpBakeModel, this);
        mShaderMode = 0;
        getTargetModelArray(nullptr);
    }
    if (mClipMode != 0) {
        static_cast<cShaderData*>(mClipData.mpArray[mClipMode])->end(mpOwner, 0);
        static_cast<cShaderData*>(mClipData.mpArray[0])->init(mpOwner, mpBakeModel, this);
        mClipMode = 0;
        getTargetModelArray(nullptr);
    }
    if (mEmissionMode != 0) {
        static_cast<cShaderDataEmission*>(mEmissionData.mpArray[mEmissionMode])->end(mpOwner, 0);
        static_cast<cShaderDataEmission*>(mEmissionData.mpArray[0])->init(mpOwner, mpBakeModel, this);
        mEmissionMode = 0;
        getTargetModelArray(nullptr);
    }
    if (mTexBlendMode != 0) {
        static_cast<cShaderData*>(mTexBlendData.mpArray[mTexBlendMode])->end(mpOwner, 0);
        static_cast<cShaderData*>(mTexBlendData.mpArray[0])->init(mpOwner, mpBakeModel, this);
        mTexBlendMode = 0;
        getTargetModelArray(nullptr);
    }
    if (mOutlineMode != 0 && mOutlineMode != 2) {
        static_cast<cShaderDataOutline*>(mOutlineData.mpArray[mOutlineMode])->end(mpOwner, 0);
        static_cast<cShaderDataOutline*>(mOutlineData.mpArray[0])->init(mpOwner, mpBakeModel, this);
        mOutlineMode = 0;
        getTargetModelArray(nullptr);
    }
    u32 mode = mDefMaterialMode;
    if (mode <= 24 && mMaterialMode != mode) {
        static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[mMaterialMode])->end(mpOwner, mode);
        static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[mode])->init(mpOwner, mpBakeModel, this);
        mMaterialMode = mode;
        getTargetModelArray(nullptr);
    }
}

cDDMaterialCtrl::cShaderDataDamage* cDDMaterialCtrl::getBaseShaderData(u32 index) {
    return static_cast<cShaderDataDamage*>(mBaseShaderData.mpArray[index]);
}

cDDMaterialCtrl::cShaderDataStatusAilments* cDDMaterialCtrl::getShaderData(u32 index) {
    return static_cast<cShaderDataStatusAilments*>(mShaderData.mpArray[index]);
}

cDDMaterialCtrl::cShaderDataEmission* cDDMaterialCtrl::getEmissionData(u32 index) {
    return static_cast<cShaderDataEmission*>(mEmissionData.mpArray[index]);
}

cDDMaterialCtrl::cShaderDataOutline* cDDMaterialCtrl::getOutlineData(u32 index) {
    return static_cast<cShaderDataOutline*>(mOutlineData.mpArray[index]);
}

cDDMaterialCtrl::cShaderDataMaterial* cDDMaterialCtrl::getMaterialData(u32 index) {
    return static_cast<cShaderDataMaterial*>(mMaterialData.mpArray[index]);
}

void cDDMaterialCtrl::setBaseShaderData(cDDMaterialCtrl::cShaderDataDamage*, u32 index) {
}

void cDDMaterialCtrl::setShaderData(cDDMaterialCtrl::cShaderDataStatusAilments*, u32 index) {
}

void cDDMaterialCtrl::setEmissionData(cDDMaterialCtrl::cShaderDataEmission*, u32 index) {
}

void cDDMaterialCtrl::setOutlineData(cDDMaterialCtrl::cShaderDataOutline*, u32 index) {
}

void cDDMaterialCtrl::setMaterialData(cDDMaterialCtrl::cShaderDataMaterial*, u32 index) {
}

static auto ddon_emit_0x01964390 __attribute__((used)) = &cDDMaterialCtrl::getBaseShaderDataNum;

static auto ddon_emit_0x019643d0 __attribute__((used)) = &cDDMaterialCtrl::getShaderDataNum;

static auto ddon_emit_0x01964410 __attribute__((used)) = &cDDMaterialCtrl::getEmissionDataNum;

static auto ddon_emit_0x01964450 __attribute__((used)) = &cDDMaterialCtrl::getOutlineDataNum;

static auto ddon_emit_0x01964490 __attribute__((used)) = &cDDMaterialCtrl::getMaterialDataNum;

void cDDMaterialCtrl::setBaseShaderDataNum(u32 num) {
}

void cDDMaterialCtrl::setShaderDataNum(u32 num) {
}

void cDDMaterialCtrl::setEmissionDataNum(u32 num) {
}

void cDDMaterialCtrl::setOutlineDataNum(u32 num) {
}

void cDDMaterialCtrl::setMaterialDataNum(u32 num) {
}

MtObject* cDDMaterialCtrl::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl;
}

const MtDTI& cDDMaterialCtrl::cShaderDataDamage::getDTI() const {
    return cDDMaterialCtrl::cShaderDataDamage::DTI;
}

bool cDDMaterialCtrl::cShaderDataDamage::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    // Approximate from the ELF
    unsigned long v2_0;
    if (pm != nullptr) {
        const MtDTI& t0 = pm->getDTI();
        unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&nDraw::DDMrlStdEstObj::DTI) + 8);
        const MtDTI* v0_0 = &t0;
        unsigned long v1_0;
        TitleMaterial* v1_2;
        for (;;) {
            if (v0_1 == (*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 8))) {
                v1_0 = reinterpret_cast<unsigned long>(v0_0);
                v1_2 = pm;
                break;
            } else {
                if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32)) != 0) {
                    v0_0 = reinterpret_cast<const MtDTI*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32));
                } else {
                    v1_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32);
                    v1_2 = nullptr;
                    break;
                }
            }
        }
        v2_0 = (v1_0 & 0xFFFFFFFFFFFFFF00ul) | static_cast<unsigned long>(v1_2 != nullptr);
    } else {
        v2_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v2_0));
}

void cDDMaterialCtrl::cShaderDataDamage::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (!isSetCommonState(pm, pBaseModel, index)) {
        return;
    }
    const nDraw::ConstantTable* pct = pBaseModel->getMaterial(index)->getConstantBuffer(0x6d828326u);
    if (pct != nullptr) {
        setAlphaClipThreshold(pct->getScalarF(0xc9803001u));
        setBlendAlphaThreshold(pct->getScalarF(0xc9804001u));
        setBlendAlphaBand(pct->getScalarF(0xc9805001u));
        setAlbedoBlendRate(pct->getScalarF(0xc9807001u));
    }
    setCommonCB(pm, pBaseModel, index);
}

void cDDMaterialCtrl::cShaderDataDamage::setCommonCB(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        const MtDTI* v0_0 = &t0;
        nDraw::DDMrlStdEstObj* p_mseo;
        for (;;) {
            if (v0_1 == v0_0->mName) {
                p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
                break;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    p_mseo = nullptr;
                    break;
                }
            }
        }
        p_mseo->mBaseShaderMode = getMyShaderMode();
        p_mseo->mAlphaClipThreshold = getAlphaClipThreshold();
        p_mseo->mBlendAlphaThreshold = getBlendAlphaThreshold();
        p_mseo->mBlendAlphaBand = getBlendAlphaBand();
    }
}

void cDDMaterialCtrl::cShaderDataDamage::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAlphaClipThreshold", &mAlphaClipThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendAlphaThreshold", &mBlendAlphaThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendAlphaBand", &mBlendAlphaBand, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlbedoBlendRate", &mAlbedoBlendRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionFactor", &mEmissionFactor, 0u, 0u);
}

u32 cDDMaterialCtrl::cShaderDataDamage::getMyShaderMode() {
    return 0;
}

MtObject* cDDMaterialCtrl::cShaderDataDamage::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataDamage;
}

const MtDTI& cDDMaterialCtrl::cShaderData::getDTI() const {
    return cDDMaterialCtrl::cShaderData::DTI;
}

void cDDMaterialCtrl::cShaderData::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
}

bool cDDMaterialCtrl::cShaderData::isEnd() {
    return false;
}

bool cDDMaterialCtrl::cShaderData::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    return true;
}

MtVector3 cDDMaterialCtrl::cShaderData::getDefDiffuseColor(u32 index) {
    MtVector3 ret(1.0f, 1.0f, 1.0f);
    cDDMaterialCtrl* mc = getRootMaterialCtrl();
    if (mc != nullptr) {
        ret = mc->mMaterialData[0]->getDefDiffuseColor(index);
    }
    return ret;
}

__attribute__((weak)) MtVector4 cDDMaterialCtrl::cShaderData::getDefAlbedoBlendColor(u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderData::getDefAlbedoBlendColor")
    __builtin_unreachable();
}

MtVector3 cDDMaterialCtrl::cShaderData::getDefSpecularColor(u32 index) {
    MtVector3 ret(1.0f, 1.0f, 1.0f);
    cDDMaterialCtrl* mc = getRootMaterialCtrl();
    if (mc != nullptr) {
        ret = mc->mMaterialData[0]->getDefSpecularColor(index);
    }
    return ret;
}

MtVector3 cDDMaterialCtrl::cShaderData::getDefReflectiveColor(u32 index) {
    MtVector3 ret(1.0f, 1.0f, 1.0f);
    cDDMaterialCtrl* mc = getRootMaterialCtrl();
    if (mc != nullptr) {
        ret = mc->mMaterialData[0]->getDefReflectiveColor(index);
    }
    return ret;
}

MtVector3 cDDMaterialCtrl::cShaderData::getDefEmissionColor(u32 index) {
    MtVector3 ret(1.0f, 1.0f, 1.0f);
    cDDMaterialCtrl* mc = getRootMaterialCtrl();
    if (mc != nullptr) {
        ret = mc->mMaterialData[0]->getDefEmissionColor(index);
    }
    return ret;
}

MtVector3 cDDMaterialCtrl::cShaderData::getDefAlbedoColor(u32 index) {
    MtVector3 ret(1.0f, 1.0f, 1.0f);
    cDDMaterialCtrl* mc = getRootMaterialCtrl();
    if (mc != nullptr) {
        ret = mc->mMaterialData[0]->getDefAlbedoColor(index);
    }
    return ret;
}

MtObject* cDDMaterialCtrl::cShaderData::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderData;
}

const MtDTI& cDDMaterialCtrl::cShaderDataStatusAilments::getDTI() const {
    return cDDMaterialCtrl::cShaderDataStatusAilments::DTI;
}

void cDDMaterialCtrl::cShaderDataStatusAilments::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderData::init(bm, pBakeModel, pMaterialCtrl);
    MtFloat2 SetUVOffset(nDDOMath::random(0.001f, 0.999f), nDDOMath::random(0.001f, 0.999f));
    setUVOffset(SetUVOffset);
    if (getRootMaterialCtrl()->mOwnerModelKind & 4) {
        setUVScale(3.0f);
    } else {
        setUVScale(1.0f);
    }
}

void cDDMaterialCtrl::cShaderDataStatusAilments::update() {
    mResetFactorS = getFactorS();
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    f32 NightRate = sWeatherManager::getInstance()->getDayNightBlendRate();
    f32 SpecularRate = nDDOMath::lerp(1.0f, 4.0f, NightRate);
    mFactorS = mFactorS * (1.0f / SpecularRate);
}

bool cDDMaterialCtrl::cShaderDataStatusAilments::isEnd() {
    return mIsEnd;
}

bool cDDMaterialCtrl::cShaderDataStatusAilments::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    // Approximate from the ELF
    unsigned long v2_0;
    if (pm != nullptr) {
        const MtDTI& t0 = pm->getDTI();
        unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&nDraw::DDMrlStdEstObj::DTI) + 8);
        const MtDTI* v0_0 = &t0;
        unsigned long v1_0;
        TitleMaterial* v1_2;
        for (;;) {
            if (v0_1 == (*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 8))) {
                v1_0 = reinterpret_cast<unsigned long>(v0_0);
                v1_2 = pm;
                break;
            } else {
                if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32)) != 0) {
                    v0_0 = reinterpret_cast<const MtDTI*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32));
                } else {
                    v1_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32);
                    v1_2 = nullptr;
                    break;
                }
            }
        }
        v2_0 = (v1_0 & 0xFFFFFFFFFFFFFF00ul) | static_cast<unsigned long>(v1_2 != nullptr);
    } else {
        v2_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v2_0));
}

void cDDMaterialCtrl::cShaderDataStatusAilments::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    if (!isSetCommonState(pm, pBaseModel, index)) {
        return;
    } else {
        const MtDTI& t0 = pm->getDTI();
        v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        v0_0 = &t0;
    }
    for (;;) {
        if (v0_1 == v0_0->mName) {
            break;
        } else {
            v0_0 = v0_0->mpParent;
        }
    }
    nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
    p_mseo->mShaderMode = 2;
    pm->setFunction(0x13F1FAF9u, 0xBE967AFAu);
    pm->setFunction(0xC491CAFCu, 0x518F9AFDu);
    pm->setFunction(0x77E03AFFu, 0xECC1FB00u);
    pm->setFunction(0xC6DF3B02u, 0xC6DF3B02u);
    setCommonCB(pm);
    setExclusiveCB(pm);
    setTextureForMaterial(pm);
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataStatusAilments::setCommonCB(cDDMaterialCtrl::TitleMaterial* pm) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataStatusAilments::setCommonCB")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataStatusAilments::setTextureForMaterial(cDDMaterialCtrl::TitleMaterial* pm) {
    const MtDTI& t0 = pm->getDTI();
    MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pm == nullptr) {
            return;
        }
    }
    const rTexture* t1 = getStatusAilmentsTexture()->getNormalMap();
    const rTexture* t2 = getStatusAilmentsTexture()->getSpecularMap();
    if (getStatusAilmentsTexture()->getAlbedoMap() != nullptr) {
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mpAlbedoMapEx = getStatusAilmentsTexture()->getAlbedoMap()->getHandle();
        if (t1 != nullptr) {
            p_mseo->mpNormalMapEx = t1->getHandle();
        } else {
            p_mseo->mpNormalMapEx = nullptr;
        }
        if (t2 != nullptr) {
            p_mseo->mpSpecularMapEx = t2->getHandle();
        } else {
            p_mseo->mpSpecularMapEx = nullptr;
        }
        return;
    } else {
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mpAlbedoMapEx = nullptr;
        if (t1 != nullptr) {
            p_mseo->mpNormalMapEx = t1->getHandle();
        } else {
            p_mseo->mpNormalMapEx = nullptr;
        }
        if (t2 != nullptr) {
            p_mseo->mpSpecularMapEx = t2->getHandle();
        } else {
            p_mseo->mpSpecularMapEx = nullptr;
        }
        return;
    }
}

void cDDMaterialCtrl::cShaderDataStatusAilments::copy(cDDMaterialCtrl::cShaderData* sd) {
    mApplicateA = static_cast<cDDMaterialCtrl::cShaderDataStatusAilments*>(sd)->getApplicateA();
    mFactorN = static_cast<cDDMaterialCtrl::cShaderDataStatusAilments*>(sd)->getFactorN();
    mFactorS = static_cast<cDDMaterialCtrl::cShaderDataStatusAilments*>(sd)->getFactorS();
}

void cDDMaterialCtrl::cShaderDataStatusAilments::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mApplicateA", &mApplicateA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFactorN", &mFactorN, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFactorS", &mFactorS, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVOffset", &mUVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVScale", &mUVScale, 0u, 0u);
}

u32 cDDMaterialCtrl::cShaderDataStatusAilments::getAlimentsTextureId() {
    return 2;
}

MtObject* cDDMaterialCtrl::cShaderDataStatusAilments::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataStatusAilments;
}

const MtDTI& cDDMaterialCtrl::cShaderDataOutline::getDTI() const {
    return cDDMaterialCtrl::cShaderDataOutline::DTI;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataOutline::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataOutline::setCommonState")
    /* stub */
}

static auto ddon_emit_0x01964530 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getBlendType;

static auto ddon_emit_0x019644d0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getColorType;

static auto ddon_emit_0x019644e0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getOColor;

static auto ddon_emit_0x019644f0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getIColor;

static auto ddon_emit_0x01964500 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getBalanceOffset;

static auto ddon_emit_0x01964510 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getBalanceScale;

static auto ddon_emit_0x01964520 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::getBalance;

static auto ddon_emit_0x01964540 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::setBlendType;

static auto ddon_emit_0x01964550 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::setColorType;

void cDDMaterialCtrl::cShaderDataOutline::setOColor(MtVector4& set) {
    mOColor = set;
}

void cDDMaterialCtrl::cShaderDataOutline::setIColor(MtVector4& set) {
    mIColor = set;
}

static auto ddon_emit_0x01964580 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::setBalanceOffset;

static auto ddon_emit_0x01964590 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::setBalanceScale;

static auto ddon_emit_0x019645a0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataOutline::setBalance;

void cDDMaterialCtrl::cShaderDataOutline::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBlendType", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getBlendType), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setBlendType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mColorType", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getColorType), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setColorType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "mOColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getOColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setOColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "mIColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getIColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setIColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBalanceOffset", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getBalanceOffset), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setBalanceOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBalanceScale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getBalanceScale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setBalanceScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBalance", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::getBalance), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataOutline::setBalance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtObject* cDDMaterialCtrl::cShaderDataOutline::MyDTI::newInstance() const {
    return new (16u) cShaderDataOutline;
}

const MtDTI& cDDMaterialCtrl::cShaderDataEmission::getDTI() const {
    return cDDMaterialCtrl::cShaderDataEmission::DTI;
}

void cDDMaterialCtrl::cShaderDataEmission::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionColor", &mEmissionColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionBlendColor", &mEmissionBlendColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionBlendFactor", &mEmissionBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionIntensity", &mEmissionIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseColor", &mDiffuseColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBlendColor", &mDiffuseBlendColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBlendFactor", &mDiffuseBlendFactor, 0u, 0u);
}

MtObject* cDDMaterialCtrl::cShaderDataEmission::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataEmission;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterial::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterial::DTI;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterial::end(uBaseModel* bm, u32 next) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterial::end")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataMaterial::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
}

void cDDMaterialCtrl::cShaderDataMaterial::setEnd(bool f) {
    mIsEnd = f;
}

bool cDDMaterialCtrl::cShaderDataMaterial::isEnd() {
    return mIsEnd;
}

MtObject* cDDMaterialCtrl::cShaderDataMaterial::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterial;
}

const MtDTI& cDDMaterialCtrl::cShaderDataAnimation::getDTI() const {
    return cDDMaterialCtrl::cShaderDataAnimation::DTI;
}

cDDMaterialCtrl::cShaderDataAnimation::~cShaderDataAnimation() {
    if (mAnimData.mLength != 0) {
        u32 v0_0 = mAnimData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAnimData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAnimData.mpArray[i0_3];
                v1_0 = mAnimData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAnimData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnimData.mpArray));
    }
    mAnimData.mpArray = nullptr;
    mAnimData.mBufsiz = 0;
    mAnimData.mLength = 0;
}

void cDDMaterialCtrl::cShaderDataAnimation::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
    if (mAnimData.mLength != 0) {
        u32 v0_0 = mAnimData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAnimData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAnimData.mpArray[i0_3];
                v1_0 = mAnimData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAnimData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnimData.mpArray));
    }
    mAnimData.mpArray = nullptr;
    mAnimData.mBufsiz = 0;
    mAnimData.mLength = 0;
}

void cDDMaterialCtrl::cShaderDataAnimation::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (!judgeValidAnimation(pm)) {
        return;
    }
    nDraw::Animation* MaterialAnimation = pm->getAnimationData();
    for (u32 AnimDataNum = 0; AnimDataNum < mAnimData.length(); AnimDataNum++) {
        cAnimData* pAnimData = mAnimData.at(AnimDataNum);
        nDraw::Animation* pMateAnim = pm->getAnimationData();
        bool Possible = pMateAnim != nullptr;
        if (Possible) {
            u32 AnimMaterialId = pAnimData->getMaterialId();
            if (AnimMaterialId == 0 || AnimMaterialId == pm->getID()) {
                s32 animIndex = pMateAnim->getNo(pAnimData->getNextAnimationName());
                if (animIndex != -1) {
                    const nDraw::Animation::ANIMATION* anim = MaterialAnimation->getAnimation(animIndex);
                    for (u32 AnimParam = 0; AnimParam < anim->param_num; AnimParam++) {
                        nDraw::Animation::PARAM* param = anim->params[AnimParam];
                        setCacheFlag(true);
                        switch (param->type) {
                        case nDraw::Animation::TYPE_INT: {
                            const nDraw::Animation::PARAM_INT* ParamInt = static_cast<const nDraw::Animation::PARAM_INT*>(param);
                            SO_HANDLE soHandle = ParamInt->handle;
                            SV_HANDLE svHandle = ParamInt->svhandle;
                            s32 valueEnd = getEndValueInt(ParamInt, pm, pBaseModel, index);
                            nDraw::ConstantTable* pct = pm->getConstantBuffer(soHandle);
                            if (pct != nullptr) {
                                s32 valueNow = pct->getScalarI(svHandle);
                                pct->setScalarI(svHandle, calcCBValue<s32>(valueEnd, valueNow, pAnimData->getCostFrame()));
                            }
                            break;
                        }
                        case nDraw::Animation::TYPE_FLOAT: {
                            const nDraw::Animation::PARAM_FLOAT* ParamFloat = static_cast<const nDraw::Animation::PARAM_FLOAT*>(param);
                            SO_HANDLE soHandle = ParamFloat->handle;
                            SV_HANDLE svHandle = ParamFloat->svhandle;
                            f32 valueEnd = getEndValueFloat(ParamFloat, pm, pBaseModel, index);
                            nDraw::ConstantTable* pct = pm->getConstantBuffer(soHandle);
                            if (pct != nullptr) {
                                f32 valueNow = pct->getScalarF(svHandle);
                                pct->setScalarF(svHandle, calcCBValue<f32>(valueEnd, valueNow, pAnimData->getCostFrame()));
                            }
                            break;
                        }
                        case nDraw::Animation::TYPE_VECTOR: {
                            const nDraw::Animation::PARAM_VECTOR* ParamVector = static_cast<const nDraw::Animation::PARAM_VECTOR*>(param);
                            SO_HANDLE soHandle = ParamVector->handle;
                            SV_HANDLE svHandle = ParamVector->svhandle;
                            MtVector4 valueEnd = getEndValueVector(ParamVector, pm, pBaseModel, index);
                            nDraw::ConstantTable* pct = pm->getConstantBuffer(soHandle);
                            if (pct != nullptr) {
                                MtVector4 valueNow = pct->getVector4F(svHandle);
                                MtVector4 valueSet = valueEnd - valueNow;
                                f32 CostFrame = pAnimData->getCostFrame();
                                if (CostFrame <= 0.0f) {
                                    valueSet = valueEnd;
                                } else {
                                    valueSet = valueSet * (1.0f / CostFrame);
                                    valueSet += valueNow;
                                }
                                pct->setVectorF(svHandle, valueSet);
                            }
                            break;
                        }
                        }
                    }
                    if (pAnimData->getCostFrame() <= 0.0f) {
                        setAnimation(pm, animIndex, pAnimData->getNextAnimationName(), pAnimData->getStartFrame());
                    }
                }
            }
        }
        if (pAnimData->getCostFrame() <= 0.0f) {
            if (isLastMaterial(pm)) {
                mAnimData.erase(AnimDataNum);
                AnimDataNum--;
            }
        }
    }
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataAnimation::update() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataAnimation::update")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataAnimation::addRequestData(MT_CTSTR AnimName, u32 MaterialId, f32 CostFrame, f32 StartFrame) {
    u32 AnimNum = mAnimData.length();
    for (u32 AnimIdx = 0; AnimIdx < AnimNum; AnimIdx++) {
        cDDMaterialCtrl::cShaderDataAnimation::cAnimData* ck = mAnimData.at(AnimIdx);
        if (strcmp(ck->getNextAnimationName(), AnimName) == 0 && ck->getMaterialId() == MaterialId) {
            return;
        }
    }
    cDDMaterialCtrl::cShaderDataAnimation::cAnimData* ad = new (16) cDDMaterialCtrl::cShaderDataAnimation::cAnimData;
    ad->setNextAnimationName(AnimName);
    ad->setCostFrame(CostFrame);
    ad->setStartFrame(StartFrame);
    ad->setMaterialId(MaterialId);
    mAnimData.add(ad);
}

bool cDDMaterialCtrl::cShaderDataAnimation::judgeValidAnimation(cDDMaterialCtrl::TitleMaterial* pm) {
    return mAnimData.mLength != 0;
}

s32 cDDMaterialCtrl::cShaderDataAnimation::getEndValueInt(const nDraw::Animation::PARAM_INT* ParamInt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamInt != nullptr) {
        return ParamInt->keys[0].value;
    } else {
        return 0;
    }
}

f32 cDDMaterialCtrl::cShaderDataAnimation::getEndValueFloat(const nDraw::Animation::PARAM_FLOAT* ParamFloat, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamFloat != nullptr) {
        return ParamFloat->keys[0].value;
    } else {
        return 0.0f;
    }
}

MtFloat4 cDDMaterialCtrl::cShaderDataAnimation::getEndValueVector(const nDraw::Animation::PARAM_VECTOR* ParamVector, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamVector != nullptr) {
        return ParamVector->keys[0].value;
    }
    return MtVector4::Zero;
}

void cDDMaterialCtrl::cShaderDataAnimation::setAnimation(cDDMaterialCtrl::TitleMaterial* pm, s32 AnimIndex, MT_CTSTR AnimName, f32 StartFrame) {
    if (AnimName != nullptr) {
        int t0 = strcmp(AnimName, "Death");
        pm->setAnimation(static_cast<nDraw::Material::SLOT_TYPE>(t0 == 0), AnimIndex);
        pm->mAnimationState[t0 == 0].frame = StartFrame;
    } else {
        pm->setAnimation(nDraw::Material::SLOT_0, AnimIndex);
        pm->mAnimationState[0].frame = StartFrame;
    }
}

MtObject* cDDMaterialCtrl::cShaderDataAnimation::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataAnimation;
}

const MtDTI& cDDMaterialCtrl::cShaderDataAnimation::cAnimData::getDTI() const {
    return cDDMaterialCtrl::cShaderDataAnimation::cAnimData::DTI;
}

MtObject* cDDMaterialCtrl::cShaderDataAnimation::cAnimData::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataAnimation::cAnimData;
}

const MtDTI& cDDMaterialCtrl::cShaderDataAnimationToDefault::getDTI() const {
    return cDDMaterialCtrl::cShaderDataAnimationToDefault::DTI;
}

s32 cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueInt(const nDraw::Animation::PARAM_INT* ParamInt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamInt != nullptr && pm != nullptr && pBaseModel != nullptr) {
        const nDraw::Material* pmaterial = getResMaterial(pm, pBaseModel, index);
        if (pmaterial != nullptr) {
            nDraw::ConstantTable* pct = pmaterial->getConstantBuffer(ParamInt->handle);
            if (pct != nullptr) {
                return pct->getScalarI(ParamInt->svhandle);
            }
        }
    }
    return 0;
}

f32 cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueFloat(const nDraw::Animation::PARAM_FLOAT* ParamFloat, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamFloat != nullptr && pm != nullptr && pBaseModel != nullptr) {
        const nDraw::Material* pmaterial = getResMaterial(pm, pBaseModel, index);
        if (pmaterial != nullptr) {
            nDraw::ConstantTable* pct = pmaterial->getConstantBuffer(ParamFloat->handle);
            if (pct != nullptr) {
                return pct->getScalarF(ParamFloat->svhandle);
            }
        }
    }
    return 0.0f;
}

MtFloat4 cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueVector(const nDraw::Animation::PARAM_VECTOR* ParamVector, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (ParamVector != nullptr && pm != nullptr && pBaseModel != nullptr) {
        const nDraw::Material* pmaterial = getResMaterial(pm, pBaseModel, index);
        if (pmaterial != nullptr) {
            nDraw::ConstantTable* pct = pmaterial->getConstantBuffer(ParamVector->handle);
            if (pct != nullptr) {
                return pct->getVector4F(ParamVector->svhandle);
            }
        }
    }
    return MtVector4::Zero;
}

void cDDMaterialCtrl::cShaderDataAnimationToDefault::setAnimation(cDDMaterialCtrl::TitleMaterial* pm, s32 AnimIndex, MT_CTSTR AnimName, f32 StartFrame) {
    nDraw::Animation* pMateAnim = pm->getAnimationData();
    s32 DefAnimIndex = pMateAnim->getNo(*cpDDMrlMgr::ANIM_NAME_TBL);
    if (AnimIndex == pm->getAnimation(nDraw::Material::SLOT_0)) {
        pm->setAnimation(nDraw::Material::SLOT_0, DefAnimIndex);
    }
    pm->mAnimationState[0].frame = StartFrame;
    pm->setAnimation(nDraw::Material::SLOT_1, -1);
}

MtObject* cDDMaterialCtrl::cShaderDataAnimationToDefault::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataAnimationToDefault;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialOldData::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialOldData::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialOldData::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
    setEnd(false);
    createData();
}

void cDDMaterialCtrl::cShaderDataMaterialOldData::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    cpDDMrlMgr* mm = nullptr;
    if (mpOwner != nullptr) {
        if ((getRootMaterialCtrl()->mOwnerModelKind & 1) != 0) {
            mm = static_cast<cpDDMrlMgr*>(static_cast<uDDOModel*>(mpOwner)->getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
        } else if ((getRootMaterialCtrl()->mOwnerModelKind & 16) != 0) {
            mm = static_cast<cpDDMrlMgr*>(static_cast<uDDOActorModel*>(mpOwner)->getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
        }
    }
    if (pm == nullptr) {
        return;
    }
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6d828326);
    if (pct != nullptr && mpBAlphaClipThreshold != nullptr) {
        f32 NowACT = pct->getScalarF(0xc9803001);
        f32 OldACT = mpBAlphaClipThreshold[index];
        mpBAlphaClipThreshold[index] = NowACT;
        if (mm != nullptr && mm->isActionAnimation(cpDDMrlMgr::ANIM_NAME_TBL[2], 0) && OldACT > NowACT) {
            pct->setScalarF(0xc9803001, OldACT);
            mpBAlphaClipThreshold[index] = OldACT;
        }
    }
}

void cDDMaterialCtrl::cShaderDataMaterialOldData::createData() {
    if (getOwner() == nullptr) {
        return;
    }
    if (mpBAlphaClipThreshold != nullptr) {
        delete[] mpBAlphaClipThreshold;
        mpBAlphaClipThreshold = nullptr;
    }
    u32 MaterialNum = getMaterialNum();
    if (MaterialNum != 0) {
        mpBAlphaClipThreshold = new f32[MaterialNum];
    }
    for (u32 i = 0; i < getMaterialNum(); i++) {
        mpBAlphaClipThreshold[i] = 0.0f;
        cDDMaterialCtrl::TitleMaterial* pm = getMaterial(i);
        if (pm != nullptr) {
            nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6D828326u);
            if (pct != nullptr) {
                f32 NowACT = *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(pct) + 0xc);
                mpBAlphaClipThreshold[i] = NowACT;
            }
        }
    }
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialOldData::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialOldData;
}

const MtDTI& cDDMaterialCtrl::cShaderDataDamageDrawOn::getDTI() const {
    return cDDMaterialCtrl::cShaderDataDamageDrawOn::DTI;
}

u32 cDDMaterialCtrl::cShaderDataDamageDrawOn::getMyShaderMode() {
    return 1;
}

MtObject* cDDMaterialCtrl::cShaderDataDamageDrawOn::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataDamageDrawOn;
}

const MtDTI& cDDMaterialCtrl::cShaderDataDead::getDTI() const {
    return cDDMaterialCtrl::cShaderDataDead::DTI;
}

void cDDMaterialCtrl::cShaderDataDead::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mPassageFrame = 0.0f;
    mIsEnd = false;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataDead::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataDead::setCommonState")
    /* stub */
}

u32 cDDMaterialCtrl::cShaderDataDead::getMyShaderMode() {
    return 2;
}

bool cDDMaterialCtrl::cShaderDataDead::isEnd() {
    return mIsEnd;
}

MtObject* cDDMaterialCtrl::cShaderDataDead::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataDead;
}

const MtDTI& cDDMaterialCtrl::cShaderDataBloodStain::getDTI() const {
    return cDDMaterialCtrl::cShaderDataBloodStain::DTI;
}

u32 cDDMaterialCtrl::cShaderDataBloodStain::getMyShaderMode() {
    return 3;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataBloodStain::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataBloodStain::setCommonState")
    /* stub */
}

bool cDDMaterialCtrl::cShaderDataBloodStain::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (static_cast<unsigned int>(pm->mID - 100) > 9) {
                    if (static_cast<unsigned int>(pm->mID - 500) > 9) {
                        if (pm->mID != 110) {
                            if (pm->mID == 0x1FE) {
                                return true;
                            } else {
                                break;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

void cDDMaterialCtrl::cShaderDataBloodStain::requestPhase(u32 phase) {
    mPhase = (phase <= 3u) ? phase : 0u;
}

MtObject* cDDMaterialCtrl::cShaderDataBloodStain::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataBloodStain;
}

const MtDTI& cDDMaterialCtrl::cShaderDataHakuryuStone::getDTI() const {
    return cDDMaterialCtrl::cShaderDataHakuryuStone::DTI;
}

void cDDMaterialCtrl::cShaderDataHakuryuStone::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (!isSetCommonState(pm, pBaseModel, index)) {
        return;
    }
    setCommonCB(pm, pBaseModel, index);
}

u32 cDDMaterialCtrl::cShaderDataHakuryuStone::getMyShaderMode() {
    return 4;
}

bool cDDMaterialCtrl::cShaderDataHakuryuStone::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    return pm != nullptr;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataHakuryuStone::requestPhase(u32 phase) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataHakuryuStone::requestPhase")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataHakuryuStone::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataHakuryuStone;
}

const MtDTI& cDDMaterialCtrl::cShaderDataFireDamage::getDTI() const {
    return cDDMaterialCtrl::cShaderDataFireDamage::DTI;
}

u32 cDDMaterialCtrl::cShaderDataFireDamage::getMyShaderMode() {
    return 5;
}

bool cDDMaterialCtrl::cShaderDataFireDamage::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (static_cast<unsigned short>(pm->mID + 65336) <= 99) {
                    return true;
                } else {
                    break;
                }
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

MtObject* cDDMaterialCtrl::cShaderDataFireDamage::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataFireDamage;
}

const MtDTI& cDDMaterialCtrl::cShaderDataFire::getDTI() const {
    return cDDMaterialCtrl::cShaderDataFire::DTI;
}

void cDDMaterialCtrl::cShaderDataFire::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    mPassageFrame = 0.0f;
    mLoopFrame = 20.0f;
    if (getRootMaterialCtrl()->mOwnerModelKind & 4) {
        setApplicateA(0.5f);
        setFactorN(1.0f);
        setFactorS(0.1f);
    } else {
        setApplicateA(0.1f);
        setFactorN(0.1f);
        setFactorS(0.1f);
    }
    setResetFactorS(0.1f);
}

void cDDMaterialCtrl::cShaderDataFire::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                break;
            } else {
                v0_0 = v0_0->mpParent;
            }
        }
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mShaderMode = 2;
        pm->setFunction(0x13F1FAF9u, 0xBE967AFAu);
        pm->setFunction(0xC491CAFCu, 0x518F9AFDu);
        pm->setFunction(0x77E03AFFu, 0xECC1FB00u);
        pm->setFunction(0xC6DF3B02u, 0xC6DF3B02u);
        setCommonCB(pm);
        setExclusiveCB(pm);
        setTextureForMaterial(pm);
        mIsCacheNone = true;
    }
}

u32 cDDMaterialCtrl::cShaderDataFire::getAlimentsTextureId() {
    return 1;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataFire::update() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataFire::update")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataFire::createProperty(MtPropertyList& s) {
    this->cDDMaterialCtrl::cShaderDataStatusAilments::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLoopFrame", &mLoopFrame, 0u, 0u);
}

MtObject* cDDMaterialCtrl::cShaderDataFire::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataFire;
}

const MtDTI& cDDMaterialCtrl::cShaderDataFreeze::getDTI() const {
    return cDDMaterialCtrl::cShaderDataFreeze::DTI;
}

void cDDMaterialCtrl::cShaderDataFreeze::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    setApplicateA(0.4f);
    setFactorN(1.0f);
    setFactorS(0.8f);
    setResetFactorS(0.8f);
}

void cDDMaterialCtrl::cShaderDataFreeze::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                break;
            } else {
                v0_0 = v0_0->mpParent;
            }
        }
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mShaderMode = 2;
        pm->setFunction(0x13F1FAF9u, 0xBE967AFAu);
        pm->setFunction(0xC491CAFCu, 0x518F9AFDu);
        pm->setFunction(0x77E03AFFu, 0xECC1FB00u);
        pm->setFunction(0xC6DF3B02u, 0xC6DF3B02u);
        setCommonCB(pm);
        setExclusiveCB(pm);
        setTextureForMaterial(pm);
        mIsCacheNone = true;
    }
}

u32 cDDMaterialCtrl::cShaderDataFreeze::getAlimentsTextureId() {
    return 2;
}

void cDDMaterialCtrl::cShaderDataFreeze::update() {
    mFactorS = getResetFactorS();
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    f32 t0 = nDDOMath::lerp(1.0f, 4.0f, sWeatherManager::getInstance()->getDayNightBlendRate());
    mFactorS = mFactorS * (1.0f / t0);
}

MtObject* cDDMaterialCtrl::cShaderDataFreeze::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataFreeze;
}

const MtDTI& cDDMaterialCtrl::cShaderDataGeneral::getDTI() const {
    return cDDMaterialCtrl::cShaderDataGeneral::DTI;
}

void cDDMaterialCtrl::cShaderDataGeneral::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    mUVScrSpeed = 0.008f;
    setFactorS(0.1f);
    f32 applicateA;
    f32 factorN;
    if (getRootMaterialCtrl()->mOwnerModelKind & 4) {
        applicateA = 1.0f;
        factorN = 1.0f;
    } else {
        applicateA = 0.5f;
        factorN = 0.1f;
    }
    setApplicateA(applicateA);
    setFactorN(factorN);
    setResetFactorS(0.1f);
}

u32 cDDMaterialCtrl::cShaderDataGeneral::getAlimentsTextureId() {
    return 3;
}

void cDDMaterialCtrl::cShaderDataGeneral::update() {
    this->mUVOffset.y = [this]() -> MtFloat2 { return this->mUVOffset; }().y + (this->mUVScrSpeed * sMain::mpInstance->mDeltaTime);
    this->mFactorS = this->mResetFactorS;
    if (sWeatherManager::mpInstance != nullptr) {
        this->mFactorS *= 1.0f / nDDOMath::lerp(1.0f, 4.0f, sWeatherManager::mpInstance->mDayNightBlendRate);
    }
}

void cDDMaterialCtrl::cShaderDataGeneral::createProperty(MtPropertyList& s) {
    this->cDDMaterialCtrl::cShaderDataStatusAilments::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUVScrSpeed", &mUVScrSpeed, 0u, 0u);
}

MtObject* cDDMaterialCtrl::cShaderDataGeneral::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataGeneral;
}

const MtDTI& cDDMaterialCtrl::cShaderDataWetOil::getDTI() const {
    return cDDMaterialCtrl::cShaderDataWetOil::DTI;
}

void cDDMaterialCtrl::cShaderDataWetOil::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    mUVScrSpeed = -0.008f;
    setFactorN(1.0f);
    setApplicateA(1.0f);
    setFactorS(0.3f);
    mDefApplicateA = 1.0f;
    mDefFactorN = 1.0f;
    setResetFactorS(0.3f);
}

void cDDMaterialCtrl::cShaderDataWetOil::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                break;
            } else {
                v0_0 = v0_0->mpParent;
            }
        }
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mShaderMode = 2;
        pm->setFunction(0x13F1FAF9u, 0xBE967AFAu);
        pm->setFunction(0xC491CAFCu, 0x518F9AFDu);
        pm->setFunction(0x77E03AFFu, 0xECC1FB00u);
        pm->setFunction(0xC6DF3B02u, 0xC6DF3B02u);
        setCommonCB(pm);
        setExclusiveCB(pm);
        setTextureForMaterial(pm);
        mIsCacheNone = true;
    }
}

void cDDMaterialCtrl::cShaderDataWetOil::setExclusiveCB(cDDMaterialCtrl::TitleMaterial* pm) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0xcc68b335u);
    if (pct != nullptr) {
        MtVector4 MaterialUV(getUVOffset(), getUVScale(), getUVScale());
        pct->setVectorF(0xcd404801u, &MaterialUV.x);
    }
}

void cDDMaterialCtrl::cShaderDataWetOil::setTextureForMaterial(cDDMaterialCtrl::TitleMaterial* pm) {
    const MtDTI& t0 = pm->getDTI();
    MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pm == nullptr) {
            return;
        }
    }
    const rTexture* t1 = getStatusAilmentsTexture()->getNormalMap();
    const rTexture* t2 = getStatusAilmentsTexture()->getSpecularMap();
    if (getStatusAilmentsTexture()->getAlbedoMap() != nullptr) {
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mpAlbedoMapEx = getStatusAilmentsTexture()->getAlbedoMap()->getHandle();
        if (t1 != nullptr) {
            p_mseo->mpNormalMapEx = t1->getHandle();
        } else {
            p_mseo->mpNormalMapEx = nullptr;
        }
        if (t2 != nullptr) {
            p_mseo->mpSpecularMapEx = t2->getHandle();
        } else {
            p_mseo->mpSpecularMapEx = nullptr;
        }
        p_mseo->mpEnvMapEx = nullptr;
        return;
    } else {
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mpAlbedoMapEx = nullptr;
        if (t1 != nullptr) {
            p_mseo->mpNormalMapEx = t1->getHandle();
        } else {
            p_mseo->mpNormalMapEx = nullptr;
        }
        if (t2 != nullptr) {
            p_mseo->mpSpecularMapEx = t2->getHandle();
        } else {
            p_mseo->mpSpecularMapEx = nullptr;
        }
        p_mseo->mpEnvMapEx = nullptr;
        return;
    }
}

u32 cDDMaterialCtrl::cShaderDataWetOil::getAlimentsTextureId() {
    return 4;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataWetOil::update() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataWetOil::update")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataWetOil::createProperty(MtPropertyList& s) {
    this->cDDMaterialCtrl::cShaderDataStatusAilments::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUVScrSpeed", &mUVScrSpeed, 0u, 0u);
}

MtObject* cDDMaterialCtrl::cShaderDataWetOil::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataWetOil;
}

const MtDTI& cDDMaterialCtrl::cShaderDataStone::getDTI() const {
    return cDDMaterialCtrl::cShaderDataStone::DTI;
}

void cDDMaterialCtrl::cShaderDataStone::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    mPassageFrame = 0.0f;
    setApplicateA(0.0f);
    setFactorN(0.0f);
    setFactorS(0.0f);
    setResetFactorS(0.0f);
    MAX_FRAME = 10.0f;
}

void cDDMaterialCtrl::cShaderDataStone::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        const MtDTI& t0 = pm->getDTI();
        MT_CTSTR v0_1 = nDraw::DDMrlStdEstObj::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                break;
            } else {
                v0_0 = v0_0->mpParent;
            }
        }
        nDraw::DDMrlStdEstObj* p_mseo = static_cast<nDraw::DDMrlStdEstObj*>(pm);
        p_mseo->mShaderMode = 2;
        pm->setFunction(0x13F1FAF9u, 0xBE967AFAu);
        pm->setFunction(0xC491CAFCu, 0x518F9AFDu);
        pm->setFunction(0x77E03AFFu, 0xECC1FB00u);
        pm->setFunction(0xC6DF3B02u, 0xC6DF3B02u);
        setCommonCB(pm);
        setExclusiveCB(pm);
        setTextureForMaterial(pm);
        mIsCacheNone = true;
    }
}

u32 cDDMaterialCtrl::cShaderDataStone::getAlimentsTextureId() {
    return 5;
}

void cDDMaterialCtrl::cShaderDataStone::update() {
    mFactorS = getResetFactorS();
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = mPassageFrame;
    mPassageFrame = t0 + t1;
    if (mPassageFrame > MAX_FRAME) {
        mApplicateA = 1.0f;
        mFactorN = 1.0f;
        mFactorS = 0.1f;
    } else {
        mApplicateA = (t0 + t1) * (1.0f / MAX_FRAME);
        mFactorN = mApplicateA;
        mFactorS = (t0 + t1) * (0.1f / MAX_FRAME);
    }
    mResetFactorS = mFactorS;
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    f32 t2 = nDDOMath::lerp(1.0f, 4.0f, sWeatherManager::getInstance()->getDayNightBlendRate());
    mFactorS = mFactorS * (1.0f / t2);
}

MtObject* cDDMaterialCtrl::cShaderDataStone::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataStone;
}

const MtDTI& cDDMaterialCtrl::cShaderDataGold::getDTI() const {
    return cDDMaterialCtrl::cShaderDataGold::DTI;
}

void cDDMaterialCtrl::cShaderDataGold::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    mPassageFrame = 0.0f;
    setApplicateA(0.0f);
    setFactorN(0.0f);
    setFactorS(0.0f);
    setResetFactorS(0.0f);
    MAX_FRAME = 10.0f;
}

u32 cDDMaterialCtrl::cShaderDataGold::getAlimentsTextureId() {
    return 6;
}

void cDDMaterialCtrl::cShaderDataGold::update() {
    setFactorS(getResetFactorS());
    const f32 MAX_APPLICATEA = 0.3f;
    const f32 MAX_FACTORN = 1.0f;
    const f32 MAX_FACTORS = 1.0f;
    mPassageFrame += sMain::getInstance()->getDeltaTime();
    if (mPassageFrame > MAX_FRAME) {
        setApplicateA(MAX_APPLICATEA);
        setFactorN(MAX_FACTORN);
        setFactorS(MAX_FACTORS);
    } else {
        setApplicateA(mPassageFrame * (MAX_APPLICATEA / MAX_FRAME));
        setFactorN(MAX_FACTORN / MAX_FRAME * mPassageFrame);
        setFactorS(MAX_FACTORS / MAX_FRAME * mPassageFrame);
    }
    cShaderDataStatusAilments::update();
}

MtObject* cDDMaterialCtrl::cShaderDataGold::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataGold;
}

const MtDTI& cDDMaterialCtrl::cShaderDataErosion::getDTI() const {
    return cDDMaterialCtrl::cShaderDataErosion::DTI;
}

void cDDMaterialCtrl::cShaderDataErosion::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataStatusAilments::init(bm, pBakeModel, pMaterialCtrl);
    setApplicateA(0.0f);
    setFactorN(0.0f);
    setFactorS(0.0f);
    setResetFactorS(0.0f);
}

u32 cDDMaterialCtrl::cShaderDataErosion::getAlimentsTextureId() {
    return 7;
}

void cDDMaterialCtrl::cShaderDataErosion::update() {
    if (mLevel != -1) {
        mFactorS = getResetFactorS();
        f32 t0 = sMain::getInstance()->mDeltaTime;
        f32 t1 = mPassageFrame;
        mPassageFrame = t0 + t1;
        f32 t2 = USE_FRAME;
        if (mPassageFrame > t2) {
            mPassageFrame = t2;
            f32 t3 = nDDOMath::lerp(getApplicateA(), mApplicateATbl[mLevel], t2 / t2);
            f32 t4 = nDDOMath::lerp(getFactorN(), mFactorNTbl[mLevel], t2 / t2);
            f32 SetFactorS = nDDOMath::lerp(getFactorS(), mFactorSTbl[mLevel], t2 / t2);
            mApplicateA = t3;
            mFactorN = t4;
            mFactorS = SetFactorS;
            mResetFactorS = mFactorS;
            if (sWeatherManager::getInstance() != nullptr) {
                f32 t5 = nDDOMath::lerp(1.0f, 4.0f, sWeatherManager::getInstance()->getDayNightBlendRate());
                mFactorS = mFactorS * (1.0f / t5);
            }
        } else {
            f32 t3 = nDDOMath::lerp(getApplicateA(), mApplicateATbl[mLevel], (t0 + t1) / t2);
            f32 t4 = nDDOMath::lerp(getFactorN(), mFactorNTbl[mLevel], (t0 + t1) / t2);
            f32 SetFactorS = nDDOMath::lerp(getFactorS(), mFactorSTbl[mLevel], (t0 + t1) / t2);
            mApplicateA = t3;
            mFactorN = t4;
            mFactorS = SetFactorS;
            mResetFactorS = mFactorS;
            if (sWeatherManager::getInstance() != nullptr) {
                f32 t5 = nDDOMath::lerp(1.0f, 4.0f, sWeatherManager::getInstance()->getDayNightBlendRate());
                mFactorS = mFactorS * (1.0f / t5);
            }
        }
    } else {
        mApplicateA = 0.0f;
        mFactorN = 0.0f;
        mFactorS = 0.0f;
    }
}

void cDDMaterialCtrl::cShaderDataErosion::requestLevel(s32 OcdBadErisionLv) {
    // Approximate from the ELF
    mPassageFrame = 0.0f;
    mLevel = static_cast<s32>(((((OcdBadErisionLv - 4123) <= -2) ? 0xFFFFFFFFu : static_cast<unsigned int>(OcdBadErisionLv - 4123)) <= 3u) ? (((OcdBadErisionLv - 4123) <= -2) ? 0xFFFFFFFFu : static_cast<unsigned int>(OcdBadErisionLv - 4123)) : 3u);
}

MtObject* cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance() const {
    cDDMaterialCtrl::cShaderDataErosion* t1 = static_cast<cDDMaterialCtrl::cShaderDataErosion*>(
        MtMemoryAllocator::getAllocator(cDDMaterialCtrl::cShaderDataErosion::DTI)->memAlloc(
            sizeof(cDDMaterialCtrl::cShaderDataErosion), 16u, cDDMaterialCtrl::cShaderDataErosion::DTI.getID()));
    new (t1) cDDMaterialCtrl::cShaderData();
    new (t1) cDDMaterialCtrl::cShaderDataStatusAilments(*static_cast<cDDMaterialCtrl::cShaderDataStatusAilments*>(t1));
    t1->mApplicateA = 0.0f;
    t1->mFactorN = 0.0f;
    t1->mFactorS = 0.0f;
    t1->mUVOffset = MtFloat2::One;
    t1->mUVScale = 1.0f;
    t1->mResetFactorS = 0.0f;
    t1->mpTexture = reinterpret_cast<sEffectExt::cStatusAilmentsTexture*>(reinterpret_cast<char*>(sEffect::getInstance()) + 0x440);
    t1->mIsEnd = false;
    new (t1) cDDMaterialCtrl::cShaderDataErosion(*t1);
    MtFloat2 t2 = MtFloat2::Zero;
    t1->mApplicateA = 0.5f;
    t1->mFactorN = 0.5f;
    t1->mFactorS = 0.5f;
    t1->mUVOffset = t2;
    t1->mUVScale = 1.5f;
    t1->mpTexture = reinterpret_cast<sEffectExt::cStatusAilmentsTexture*>(reinterpret_cast<char*>(sEffect::getInstance()) + 0x4b8);
    t1->mLevel = -1;
    t1->USE_FRAME = 30.0f;
    t1->mPassageFrame = 0.0f;
    t1->mApplicateATbl[0] = 0.4f;
    t1->mFactorNTbl[0] = 0.4f;
    t1->mFactorSTbl[0] = 0.1f;
    t1->mApplicateATbl[1] = 0.6f;
    t1->mApplicateATbl[2] = 0.8f;
    t1->mFactorNTbl[1] = 0.6f;
    t1->mFactorNTbl[2] = 0.8f;
    t1->mFactorSTbl[1] = 0.1f;
    t1->mFactorSTbl[2] = 0.1f;
    return t1;
}

const MtDTI& cDDMaterialCtrl::cShaderDataOutlineOn::getDTI() const {
    return cDDMaterialCtrl::cShaderDataOutlineOn::DTI;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataOutlineOn::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataOutlineOn::setCommonState")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataOutlineOn::MyDTI::newInstance() const {
    return new (16u) cShaderDataOutlineOn;
}

const MtDTI& cDDMaterialCtrl::cShaderDataEmissionEye::getDTI() const {
    return cDDMaterialCtrl::cShaderDataEmissionEye::DTI;
}

bool cDDMaterialCtrl::cShaderDataEmissionEye::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return static_cast<unsigned short>(pm->mID + 65236) <= 99;
    } else {
        return false;
    }
}

void cDDMaterialCtrl::cShaderDataEmissionEye::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (isSetCommonState(pm, pBaseModel, index)) {
        f32 IntencityRate = 1.0f;
        if (sWeatherManager::getInstance() != nullptr) {
            if (sWeatherManager::getInstance()->getWeatherPhase() == sWeatherManager::WEATHER_PHASE_NIGHT) {
                if (pm->getID() >= 350) {
                    IntencityRate = pm->getID() < 400 ? 1.0f : 3.0f;
                } else {
                    IntencityRate = 3.0f;
                }
            }
        }
        MtVector3 color;
        color = getDefEmissionColor(index);
        color.x *= IntencityRate;
        color.y *= IntencityRate;
        color.z *= IntencityRate;
        pm->setVectorF(0x5b82c801u, &color.x);
    }
}

MtObject* cDDMaterialCtrl::cShaderDataEmissionEye::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataEmissionEye;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mPastFrame = 0.0f;
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
    setEnd(false);
    if (mpDiffuseColor != nullptr) {
        return;
    }
    if (mpSpecularColor == nullptr) {
        createDefaultColors();
    }
}

void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::update() {
    if (isEnd()) {
        return;
    }
    if (mPastFrame > (mEndFrame * 1.5f)) {
        setEnd(true);
    }
    mPastFrame = mPastFrame + sMain::getInstance()->mDeltaTime;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setCommonState")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::createDefaultColors() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::createDefaultColors")
    /* stub */
}

MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefDiffuseColor(u32 index) {
    if (this->mpDiffuseColor != nullptr) {
        return this->mpDiffuseColor[index];
    }
    return MtVector3(1.0f, 1.0f, 1.0f);
}

MtVector4 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefAlbedoBlendColor(u32 index) {
    if (mpAlbedoBlendColor != nullptr) {
        return mpAlbedoBlendColor[index];
    } else {
        return MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefSpecularColor(u32 index) {
    if (this->mpSpecularColor != nullptr) {
        return this->mpSpecularColor[index];
    }
    return MtVector3(1.0f, 1.0f, 1.0f);
}

MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefReflectiveColor(u32 index) {
    if (this->mpReflectiveColor != nullptr) {
        return this->mpReflectiveColor[index];
    }
    return MtVector3(1.0f, 1.0f, 1.0f);
}

MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefEmissionColor(u32 index) {
    if (this->mpEmissionColor != nullptr) {
        return this->mpEmissionColor[index];
    }
    return MtVector3(1.0f, 1.0f, 1.0f);
}

MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getDefAlbedoColor(u32 index) {
    if (this->mpAlbedoColor != nullptr) {
        return this->mpAlbedoColor[index];
    }
    return MtVector3(1.0f, 1.0f, 1.0f);
}

__attribute__((weak)) MtVector3 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getVectorF_FromCdt(cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::CALC_DATA_TABLEv3* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getVectorF_FromCdt")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector4 cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getVectorF_FromCdt(cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::CALC_DATA_TABLEv4* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::getVectorF_FromCdt")
    __builtin_unreachable();
}

__attribute__((weak)) bool cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::allocEnchantWeaponColor() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::allocEnchantWeaponColor")
    return {};
}

__attribute__((weak)) bool cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::allocEnchantEnemyColor() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::allocEnchantEnemyColor")
    return {};
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialToDefaultColor;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialColor::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialColor::DTI;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialColor::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialColor::setCommonState")
    /* stub */
}

bool cDDMaterialCtrl::cShaderDataMaterialColor::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return mTargetAll;
    } else {
        return false;
    }
}

void cDDMaterialCtrl::cShaderDataMaterialColor::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTargetAll", &mTargetAll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseColor", &mDiffuseColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpecularColor", &mSpecularColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseColorRate", &mDiffuseColorRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpecularColorRate", &mSpecularColorRate, 0u, 0u);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialColor::MyDTI::newInstance() const {
    cDDMaterialCtrl::cShaderDataMaterialColor* t1 = static_cast<cDDMaterialCtrl::cShaderDataMaterialColor*>(
        MtMemoryAllocator::getAllocator(cDDMaterialCtrl::cShaderDataMaterialColor::DTI)->memAlloc(
            sizeof(cDDMaterialCtrl::cShaderDataMaterialColor), 16u, cDDMaterialCtrl::cShaderDataMaterialColor::DTI.getID()));
    t1->mpOwner = nullptr;
    t1->mpBakeModel = nullptr;
    t1->mpMaterialCtrl = nullptr;
    t1->mIsCacheNone = false;
    t1->mIsEnd = false;
    new (t1) cDDMaterialCtrl::cShaderDataMaterialColor(*t1);
    t1->mTargetAll = true;
    t1->mDiffuseColorRate = 0.0f;
    t1->mSpecularColorRate = 0.0f;
    t1->mDiffuseColor = MtVector4(MtVector3::Zero, 1.0f);
    t1->mSpecularColor = MtVector4(MtVector3::Zero, 1.0f);
    return t1;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialDead::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialDead::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialDead::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    cShaderDataMaterial::init(bm, pBakeModel, pMaterialCtrl);
    bool isWhite = false;
    if (bm->getDTI() == uDDOModel::DTI) {
        uDDOModel* dom = getOwnerDDO();
        if (dom->mIsPlayer || dom->mIsPawn || dom->mIsNpc) {
            isWhite = true;
        } else {
            uCoord* pBParent = dom->getParent();
            if (pBParent != nullptr && pBParent->getDTI() == uDDOModel::DTI) {
                if (static_cast<uDDOModel*>(pBParent)->mIsPlayer || static_cast<uDDOModel*>(pBParent)->mIsPawn || static_cast<uDDOModel*>(pBParent)->mIsNpc) {
                    isWhite = true;
                }
            }
        }
    }
    MtFloat3 t1;
    if (!isWhite) {
        t1.x = -0.016666668f;
        t1.y = -0.016666668f;
        t1.z = -0.016666668f;
        mSubColor = t1;
    } else {
        t1.x = 0.7f;
        t1.y = 0.7f;
        t1.z = 0.7f;
        mSubColor = t1;
    }
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialDead::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialDead::setCommonState")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialDead::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialDead;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantFire::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantFire::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantFire::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        MtVector3 defSpe = getDefSpecularColor(index);
        MtVector3 defRef = getDefReflectiveColor(index);
        MtColorHLS DefSpeHls;
        MtColorHLS DefRefHls;
        f32 SpecularIntensity = convertRGBtoHLSRev(defSpe, &DefSpeHls);
        f32 ReflectiveIntensity = convertRGBtoHLSRev(defRef, &DefRefHls);
        CALC_DATA_TABLEv4 cdt4[1] = {
            { MtColorHLS(0.25f, 0.53f, 1.0f), MtColorHLS(0.25f, 0.53f, 1.0f), 2.0f, 1.0f },
        };
        CALC_DATA_TABLEv3 cdt3[3] = {
            { MtColorHLS(0.25f, DefSpeHls.l, 1.0f), MtColorHLS(0.25f, DefSpeHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(0.25f, DefRefHls.l, 1.0f), MtColorHLS(0.25f, DefRefHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(0.25f, 0.53f, 1.0f), MtColorHLS(0.25f, 0.53f, 1.0f), 100.0f, 50.0f },
        };
        MtVector4 SetCol4 = makeEnchantColor(&cdt4[0]);
        setFoundationAlbedoBlendColor(SetCol4);
        MtVector3 SetCol3 = makeEnchantColor(&cdt3[0]) * SpecularIntensity;
        setFoundationSpecularColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[1]) * ReflectiveIntensity;
        setFoundationReflectiveColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[2]);
        setFoundationEmissionColor(SetCol3);
    }
    cShaderDataMaterialEnchant::setCommonState(pm, pBaseModel, index);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantFire::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantFire;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchant::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchant::update() {
    mPassageFrame += getOwner()->getDeltaTime();
    if (mPassageFrame > 60.0f) {
        mPassageFrame = 0.0f;
    }
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialEnchant::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialEnchant::setCommonState")
    /* stub */
}

bool cDDMaterialCtrl::cShaderDataMaterialEnchant::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return static_cast<unsigned short>(pm->mID + 65436) <= 99;
    } else {
        return false;
    }
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchant::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchant;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantIce::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantIce::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantIce::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        MtVector3 defSpe = getDefSpecularColor(index);
        MtVector3 defRef = getDefReflectiveColor(index);
        MtColorHLS DefSpeHls;
        MtColorHLS DefRefHls;
        f32 SpecularIntensity = convertRGBtoHLSRev(defSpe, &DefSpeHls);
        f32 ReflectiveIntensity = convertRGBtoHLSRev(defRef, &DefRefHls);
        CALC_DATA_TABLEv4 cdt4[1] = {
            { MtColorHLS(3.5f, 0.65f, 1.0f), MtColorHLS(3.5f, 0.65f, 1.0f), 2.0f, 1.0f },
        };
        CALC_DATA_TABLEv3 cdt3[3] = {
            { MtColorHLS(3.5f, DefSpeHls.l, 1.0f), MtColorHLS(3.5f, DefSpeHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(3.5f, DefRefHls.l, 1.0f), MtColorHLS(3.5f, DefRefHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(3.5f, 0.65f, 1.0f), MtColorHLS(3.5f, 0.65f, 1.0f), 80.0f, 40.0f },
        };
        MtVector4 SetCol4 = makeEnchantColor(&cdt4[0]);
        setFoundationAlbedoBlendColor(SetCol4);
        MtVector3 SetCol3 = makeEnchantColor(&cdt3[0]) * SpecularIntensity;
        setFoundationSpecularColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[1]) * ReflectiveIntensity;
        setFoundationReflectiveColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[2]);
        setFoundationEmissionColor(SetCol3);
    }
    cShaderDataMaterialEnchant::setCommonState(pm, pBaseModel, index);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantIce::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantIce;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        MtVector3 defSpe = getDefSpecularColor(index);
        MtVector3 defRef = getDefReflectiveColor(index);
        MtColorHLS DefSpeHls;
        MtColorHLS DefRefHls;
        f32 SpecularIntensity = convertRGBtoHLSRev(defSpe, &DefSpeHls);
        f32 ReflectiveIntensity = convertRGBtoHLSRev(defRef, &DefRefHls);
        CALC_DATA_TABLEv4 cdt4[1] = {
            { MtColorHLS(3.9f, 0.65f, 1.0f), MtColorHLS(3.9f, 0.65f, 1.0f), 2.0f, 1.0f },
        };
        CALC_DATA_TABLEv3 cdt3[3] = {
            { MtColorHLS(3.9f, DefSpeHls.l, 1.0f), MtColorHLS(3.9f, DefSpeHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(3.9f, DefRefHls.l, 1.0f), MtColorHLS(3.9f, DefRefHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(3.9f, 0.65f, 1.0f), MtColorHLS(3.9f, 0.65f, 1.0f), 80.0f, 40.0f },
        };
        MtVector4 SetCol4 = makeEnchantColor(&cdt4[0]);
        setFoundationAlbedoBlendColor(SetCol4);
        MtVector3 SetCol3 = makeEnchantColor(&cdt3[0]) * SpecularIntensity;
        setFoundationSpecularColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[1]) * ReflectiveIntensity;
        setFoundationReflectiveColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[2]);
        setFoundationEmissionColor(SetCol3);
    }
    cShaderDataMaterialEnchant::setCommonState(pm, pBaseModel, index);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantThunder;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        MtVector3 defSpe = getDefSpecularColor(index);
        MtVector3 defRef = getDefReflectiveColor(index);
        MtColorHLS DefSpeHls;
        MtColorHLS DefRefHls;
        f32 SpecularIntensity = convertRGBtoHLSRev(defSpe, &DefSpeHls);
        f32 ReflectiveIntensity = convertRGBtoHLSRev(defRef, &DefRefHls);
        CALC_DATA_TABLEv4 cdt4[1] = {
            { MtColorHLS(0.7f, 0.7f, 1.0f), MtColorHLS(0.7f, 0.7f, 1.0f), 2.0f, 1.0f },
        };
        CALC_DATA_TABLEv3 cdt3[3] = {
            { MtColorHLS(0.7f, DefSpeHls.l, 1.0f), MtColorHLS(0.7f, DefSpeHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(0.7f, DefRefHls.l, 1.0f), MtColorHLS(0.7f, DefRefHls.l, 1.0f), 2.0f, 1.0f },
            { MtColorHLS(0.7f, 0.7f, 1.0f), MtColorHLS(0.7f, 0.7f, 1.0f), 50.0f, 25.0f },
        };
        MtVector4 SetCol4 = makeEnchantColor(&cdt4[0]);
        setFoundationAlbedoBlendColor(SetCol4);
        MtVector3 SetCol3 = makeEnchantColor(&cdt3[0]) * SpecularIntensity;
        setFoundationSpecularColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[1]) * ReflectiveIntensity;
        setFoundationReflectiveColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[2]);
        setFoundationEmissionColor(SetCol3);
    }
    cShaderDataMaterialEnchant::setCommonState(pm, pBaseModel, index);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantHoly;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantDark::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantDark::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantDark::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        CALC_DATA_TABLEv4 cdt4[1] = {
            { MtColorHLS(4.2f, 0.1f, 0.7f), MtColorHLS(4.2f, 0.1f, 0.7f), 10.0f, 1.0f },
        };
        CALC_DATA_TABLEv3 cdt3[4] = {
            { MtColorHLS(4.2f, 0.1f, 0.7f), MtColorHLS(4.2f, 0.1f, 0.7f), 10.0f, 1.0f },
            { MtColorHLS(4.2f, 0.1f, 0.7f), MtColorHLS(4.2f, 0.1f, 0.7f), 10.0f, 1.0f },
            { MtColorHLS(4.2f, 0.1f, 0.7f), MtColorHLS(4.2f, 0.1f, 0.7f), 10.0f, 1.0f },
            { MtColorHLS(4.2f, 0.1f, 0.7f), MtColorHLS(4.2f, 0.1f, 0.7f), 10.0f, 1.0f },
        };
        MtVector4 SetCol4 = makeEnchantColor(&cdt4[0]);
        setFoundationAlbedoBlendColor(SetCol4);
        MtVector3 SetCol3 = makeEnchantColor(&cdt3[0]);
        setFoundationSpecularColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[1]);
        setFoundationReflectiveColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[2]);
        setFoundationEmissionColor(SetCol3);
        SetCol3 = makeEnchantColor(&cdt3[3]);
        setFoundationAlbedoColor(SetCol3);
    }
    cShaderDataMaterialEnchant::setCommonState(pm, pBaseModel, index);
    if (isSetCommonState(pm, pBaseModel, index)) {
        nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
        if (pct != nullptr) {
            pm->setVectorF(0x5b801801u, getFoundationAlbedoColor());
            setCacheFlag(true);
        }
    }
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantDark::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantDark;
}

const MtDTI& cDDMaterialCtrl::cShaderDataWaterColor::getDTI() const {
    return cDDMaterialCtrl::cShaderDataWaterColor::DTI;
}

void cDDMaterialCtrl::cShaderDataWaterColor::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    if (mpDefWaterColorBottom == nullptr) {
        if (mpDefReflectiveColor == nullptr) {
            if (mpDefWaterColorTop == nullptr) {
                const MtDTI& t0 = bm->getDTI();
                MT_CTSTR v0_1 = uSkyWaterModel::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 == v0_0->mName) {
                        createDefaultColors();
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
                const MtDTI& t1 = getOwner()->getDTI();
                MT_CTSTR v2_1 = uScrBaseModel::DTI.mName;
                for (const MtDTI* v2_0 = &t1;;) {
                    if (v2_1 == v2_0->mName) {
                        createDefaultColors();
                        return;
                    } else {
                        if (v2_0->mpParent != nullptr) {
                            v2_0 = v2_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

bool cDDMaterialCtrl::cShaderDataWaterColor::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    return static_cast<unsigned short>(pm->mID + 65436) <= 99;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataWaterColor::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataWaterColor::setCommonState")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataWaterColor::createDefaultColors() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataWaterColor::createDefaultColors")
    /* stub */
}

void cDDMaterialCtrl::cShaderDataWaterColor::dungeonCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    u32 MaterialId = pm->getID();
    u32 MaterialIndex = index;
    f32 NightRate = sWeatherManager::getInstance()->getDayNightBlendRate();
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120e);
    nDraw::ConstantTable* pctEx = pm->getConstantBuffer(0x8347a334);
    if (pctEx != nullptr) {
        f32 WaterBorder = 0.2f;
        pctEx->setVectorF(0x800u, getDungeonRevisionLColor(WaterBorder, NightRate, mpDefWaterColorTop[MaterialIndex]));
        pctEx->setVectorF(0x4800u, getDungeonRevisionLColor(WaterBorder, NightRate, mpDefWaterColorBottom[MaterialIndex]));
    }
    if (pct != nullptr) {
        MtVector3 DefCol;
        f32 DiffuseBorder = 0.15f;
        DefCol = getDefDiffuseColor(MaterialIndex);
        pct->setVectorF(0x83800801, getDungeonRevisionLColor(DiffuseBorder, NightRate, DefCol));
        f32 SpecularBorder = 0.4f;
        DefCol = getDefSpecularColor(MaterialIndex);
        pm->setVectorF(0x5b828801, getDungeonRevisionLColor(SpecularBorder, NightRate, DefCol));
        f32 ReflectiveBorderL = 0.2f;
        f32 ReflectiveBorderS = 0.5f;
        pct->setVectorF(0x83804801, getDungeonRevisionLSColor(ReflectiveBorderL, ReflectiveBorderS, NightRate, mpDefReflectiveColor[MaterialIndex]));
    }
}

MtVector3 cDDMaterialCtrl::cShaderDataWaterColor::getDungeonRevisionLColor(f32 Border, f32 NightRate, MtVector3& DefCol) {
    MtColorHLS BuffBefore;
    MtVector3 RetCol = DefCol;
    f32 Intensity = convertRGBtoHLSRev(RetCol, &BuffBefore);
    if (BuffBefore.l > Border) {
        BuffBefore.l = MtMath::lerp(BuffBefore.l, Border, NightRate);
        RetCol = MtVector3(BuffBefore.toRGB().r, BuffBefore.toRGB().g, BuffBefore.toRGB().b) * Intensity;
        setCacheFlag(true);
    }
    return RetCol;
}

MtVector3 cDDMaterialCtrl::cShaderDataWaterColor::getDungeonRevisionLSColor(f32 BorderL, f32 BorderS, f32 NightRate, MtVector3& DefCol) {
    MtColorHLS BuffBefore;
    MtVector3 RetCol = DefCol;
    f32 Intensity = convertRGBtoHLSRev(RetCol, &BuffBefore);
    if (BuffBefore.l > BorderL) {
        BuffBefore.l = MtMath::lerp(BuffBefore.l, BorderL, NightRate);
        setCacheFlag(true);
    }
    if (BuffBefore.s > BorderS) {
        BuffBefore.s = MtMath::lerp(BuffBefore.s, BorderS, NightRate);
        setCacheFlag(true);
    }
    RetCol = MtVector3(BuffBefore.toRGB().r, BuffBefore.toRGB().g, BuffBefore.toRGB().b) * Intensity;
    return RetCol;
}

MtObject* cDDMaterialCtrl::cShaderDataWaterColor::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataWaterColor;
}

const MtDTI& cDDMaterialCtrl::cShaderDataConstantMaterialColor::getDTI() const {
    return cDDMaterialCtrl::cShaderDataConstantMaterialColor::DTI;
}

bool cDDMaterialCtrl::cShaderDataConstantMaterialColor::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    MT_CTSTR p_name = pBaseModel->mMaterialName ? pBaseModel->mMaterialName[index].name : "Invalid";
    return strstr(p_name, "constant") != nullptr;
}

MtObject* cDDMaterialCtrl::cShaderDataConstantMaterialColor::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataConstantMaterialColor;
}

const MtDTI& cDDMaterialCtrl::cShaderDataSdl::getDTI() const {
    return cDDMaterialCtrl::cShaderDataSdl::DTI;
}

cDDMaterialCtrl::cShaderDataSdl::~cShaderDataSdl() {
    if (mSdlData.mLength != 0) {
        u32 v0_0 = mSdlData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSdlData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSdlData.mpArray[i0_3];
                v1_0 = mSdlData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSdlData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSdlData.mpArray));
    }
    mSdlData.mpArray = nullptr;
    mSdlData.mBufsiz = 0;
    mSdlData.mLength = 0;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataSdl::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataSdl::init")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataSdl::update() {
    DDON_STUB("cDDMaterialCtrl::cShaderDataSdl::update")
    /* stub */
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataSdl::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataSdl::setCommonState")
    /* stub */
}

bool cDDMaterialCtrl::cShaderDataSdl::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        if (mTargetMaterialAll) {
            return true;
        } else {
            unsigned long v2_0;
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16)) != 0) {
                v2_0 = (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16)) + 88ul;
            } else {
                unsigned long v1_0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 8);
                if (v1_0 != 0) {
                    v2_0 = v1_0 + 304ul;
                } else {
                    return false;
                }
            }
            unsigned int v3_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_0) + 0);
            if (v3_0 == 0) {
                return false;
            }
            unsigned short v4_2 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pm) + 32);
            MtObject* * v4_3 = mSdlData.getBuffer();
            for (unsigned int i4_0 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_3[static_cast<int>(i4_0)]) + 8)) == v4_2) {
                    return (i4_0 != 0xFFFF) && (v4_2 != 0xFFFF);
                }
                if ((i4_0 + 1u) < v3_0) {
                    i4_0 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataSdl::copy(cDDMaterialCtrl::cShaderData* sd) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataSdl::copy")
    /* stub */
}

static auto ddon_emit_0x01964600 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::getTargetMaterialAll;

static auto ddon_emit_0x01964610 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::getTargetChildAll;

static auto ddon_emit_0x01964650 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::getUVTransformEnable;

static auto ddon_emit_0x01964630 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::setTargetMaterialAll;

static auto ddon_emit_0x01964640 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::setTargetChildAll;

static auto ddon_emit_0x01964660 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::setUVTransformEnable;

cDDMaterialCtrl::cShaderDataSdlData* cDDMaterialCtrl::cShaderDataSdl::getSdlData(u32 index) {
    return static_cast<cShaderDataSdlData*>(mSdlData.getBuffer()[static_cast<int>(index)]);
}

void cDDMaterialCtrl::cShaderDataSdl::setSdlData(cDDMaterialCtrl::cShaderDataSdlData* set, u32 index) {
}

static auto ddon_emit_0x01964680 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdl::getSdlDataNum;

void cDDMaterialCtrl::cShaderDataSdl::setSdlDataNum(u32 set) {
}

void cDDMaterialCtrl::cShaderDataSdl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mTargetMaterialAll", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::getTargetMaterialAll), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::setTargetMaterialAll), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mTargetChildAll", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::getTargetChildAll), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::setTargetChildAll), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUVTransformEnable", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::getUVTransformEnable), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::setUVTransformEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mSdlData", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::getSdlData), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::setSdlData), 160u, reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::getSdlDataNum), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdl::setSdlDataNum));
}

MtObject* cDDMaterialCtrl::cShaderDataSdl::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataSdl;
}

const MtDTI& cDDMaterialCtrl::cShaderDataSdlData::getDTI() const {
    return cDDMaterialCtrl::cShaderDataSdlData::DTI;
}

static auto ddon_emit_0x019646a0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getTargetMaterialId;

static auto ddon_emit_0x019646b0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Offset;

static auto ddon_emit_0x019646d0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Offset;

static auto ddon_emit_0x019646f0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Offset;

static auto ddon_emit_0x01964710 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Scale;

static auto ddon_emit_0x01964730 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Scale;

static auto ddon_emit_0x01964750 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Scale;

static auto ddon_emit_0x01964770 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalUVScale;

static auto ddon_emit_0x01964780 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalPower;

static auto ddon_emit_0x01964790 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getTransparency;

static auto ddon_emit_0x019647a0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getShininess;

static auto ddon_emit_0x019647b0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getAlbedoColor;

static auto ddon_emit_0x019647e0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getDiffuseColor;

static auto ddon_emit_0x01964810 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getSpecularColor;

static auto ddon_emit_0x01964850 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getEmissionColor;

static auto ddon_emit_0x01964890 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getReflectiveColor;

static auto ddon_emit_0x019648d0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getBAlphaClipThreshold;

static auto ddon_emit_0x019648e0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaBand;

static auto ddon_emit_0x019648f0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaThreshold;

static auto ddon_emit_0x01964900 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getBAlbedoBlendRate;

static auto ddon_emit_0x01964910 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getBBlendMapColor;

static auto ddon_emit_0x01964950 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getEmissionFactor;

static auto ddon_emit_0x01964960 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart;

static auto ddon_emit_0x01964970 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale;

static auto ddon_emit_0x01964980 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart2;

static auto ddon_emit_0x01964990 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale2;

static auto ddon_emit_0x019649a0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setTargetMaterialId;

static auto ddon_emit_0x019649b0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Offset;

static auto ddon_emit_0x019649d0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Offset;

static auto ddon_emit_0x019649f0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Offset;

static auto ddon_emit_0x01964a10 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Scale;

static auto ddon_emit_0x01964a30 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Scale;

static auto ddon_emit_0x01964a50 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Scale;

static auto ddon_emit_0x01964a70 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalUVScale;

static auto ddon_emit_0x01964a80 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalPower;

static auto ddon_emit_0x01964a90 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setTransparency;

static auto ddon_emit_0x01964aa0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setShininess;

void cDDMaterialCtrl::cShaderDataSdlData::setAlbedoColor(MtVector3& set) {
    mAlbedoColor = set;
}

void cDDMaterialCtrl::cShaderDataSdlData::setDiffuseColor(MtVector3& set) {
    mDiffuseColor = set;
}

void cDDMaterialCtrl::cShaderDataSdlData::setSpecularColor(MtVector3& set) {
    mSpecularColor = set;
}

void cDDMaterialCtrl::cShaderDataSdlData::setEmissionColor(MtVector3& set) {
    mEmissionColor = set;
}

void cDDMaterialCtrl::cShaderDataSdlData::setReflectiveColor(MtVector3& set) {
    mReflectiveColor = set;
}

static auto ddon_emit_0x01964bd0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setBAlphaClipThreshold;

static auto ddon_emit_0x01964be0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaBand;

static auto ddon_emit_0x01964bf0 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaThreshold;

static auto ddon_emit_0x01964c00 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setBAlbedoBlendRate;

void cDDMaterialCtrl::cShaderDataSdlData::setBBlendMapColor(MtVector3& set) {
    mBBlendMapColor = set;
}

static auto ddon_emit_0x01964c50 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setEmissionFactor;

static auto ddon_emit_0x01964c60 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart;

static auto ddon_emit_0x01964c70 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale;

static auto ddon_emit_0x01964c80 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart2;

static auto ddon_emit_0x01964c90 __attribute__((used)) = &cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale2;

void cDDMaterialCtrl::cShaderDataSdlData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTargetMaterialId", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getTargetMaterialId), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setTargetMaterialId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm0Offset", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Offset), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Offset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm1Offset", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Offset), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Offset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm2Offset", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Offset), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Offset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm0Scale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Scale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Scale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm1Scale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Scale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Scale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "mUVTransForm2Scale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Scale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Scale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDetailNormalUVScale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalUVScale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalUVScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDetailNormalPower", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalPower), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalPower), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mTransparency", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getTransparency), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setTransparency), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShininess", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getShininess), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setShininess), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAlbedoColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getAlbedoColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setAlbedoColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mDiffuseColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getDiffuseColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setDiffuseColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mSpecularColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getSpecularColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setSpecularColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mEmissionColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getEmissionColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setEmissionColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mReflectiveColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getReflectiveColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setReflectiveColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBAlphaClipThreshold", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getBAlphaClipThreshold), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setBAlphaClipThreshold), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBBlendAlphaBand", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaBand), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaBand), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBBlendAlphaThreshold", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaThreshold), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaThreshold), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBAlbedoBlendRate", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getBAlbedoBlendRate), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setBAlbedoBlendRate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mBBlendMapColor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getBBlendMapColor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setBBlendMapColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBEmissionFactor", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getEmissionFactor), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setEmissionFactor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVtxDispStart", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVtxDispScale", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVtxDispStart2", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart2), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart2), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVtxDispScale2", reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale2), reinterpret_cast<MT_MFUNC>(&::cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale2), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtObject* cDDMaterialCtrl::cShaderDataSdlData::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataSdlData;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::cShaderDataMaterialEnchantCraftFire() {
    setEmissionIntensity(80.0f);
    setAlbedoBlendColor(MtColorHLS(0.25f, 0.53f, 1.0f));
    setEmissionColor(MtColorHLS(0.25f, 0.53f, 1.0f));
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
    mPastFrame = 0.0f;
}

void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::update() {
    mPastFrame = getOwner()->getDeltaTime() + mPastFrame;
    if (mPastFrame > (mStayFrame + (mChangeFrame + mChangeFrame))) {
        mPastFrame = 0.0f;
    }
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::setCommonState")
    /* stub */
}

bool cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return static_cast<unsigned short>(pm->mID + 65436) <= 99;
    } else {
        return false;
    }
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraft;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::cShaderDataMaterialEnchantCraftIce() {
    setEmissionIntensity(65.0f);
    setAlbedoBlendColor(MtColorHLS(3.5f, 0.65f, 1.0f));
    setEmissionColor(MtColorHLS(3.5f, 0.65f, 1.0f));
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::cShaderDataMaterialEnchantCraftThunder() {
    setEmissionIntensity(65.0f);
    setAlbedoBlendColor(MtColorHLS(3.9f, 0.65f, 1.0f));
    setEmissionColor(MtColorHLS(3.9f, 0.65f, 1.0f));
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::cShaderDataMaterialEnchantCraftHoly() {
    setEmissionIntensity(40.0f);
    setAlbedoBlendColor(MtColorHLS(0.7f, 0.7f, 1.0f));
    setEmissionColor(MtColorHLS(0.7f, 0.7f, 1.0f));
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::cShaderDataMaterialEnchantCraftDark() {
    setEmissionIntensity(10.0f);
    mSpecularIntencity = 10.0f;
    mReflectiveIntencity = 10.0f;
    mAlbedoIntencity = 10.0f;
    setAlbedoBlendColor(MtColorHLS(4.2f, 0.1f, 0.7f));
    setEmissionColor(MtColorHLS(4.2f, 0.1f, 0.7f));
    setSpecularColor(MtColorHLS(4.2f, 0.1f, 0.7f));
    setReflectiveColor(MtColorHLS(4.2f, 0.1f, 0.7f));
    setAlbedoColor(MtColorHLS(4.2f, 0.1f, 0.7f));
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::setCommonState")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::update() {
    f32 DayNightBlendRate = 2.0f - sWeatherManager::getInstance()->mDayNightBlendRate;
    static const f32 EMISSON_INTENSITY_MIN[3] = {0.0f, 0.0f, 2.0f};
    static const f32 ANIM_LOOP_FRAME[3] = {30.0f, 30.0f, 10.0f};
    const f32 EMISSON_INTENSITY_MAX[3] = {DayNightBlendRate * 3.0f, DayNightBlendRate * 3.0f, DayNightBlendRate * 10.0f};
    const f32 HALF = ANIM_LOOP_FRAME[mLevel] * 0.5f;
    if (mPastFrame > ANIM_LOOP_FRAME[mLevel]) {
        mPastFrame = 0.0f;
    }
    if (HALF >= mPastFrame) {
        mEmissionIntensity = mPastFrame / HALF * EMISSON_INTENSITY_MAX[mLevel] + EMISSON_INTENSITY_MIN[mLevel];
    } else {
        mEmissionIntensity = (HALF - (mPastFrame - HALF)) / HALF * EMISSON_INTENSITY_MAX[mLevel] + EMISSON_INTENSITY_MIN[mLevel];
    }
    if (mEmissionIntensity < 0.0f) {
        mEmissionIntensity = 0.0f;
    }
    mPastFrame += sMain::getInstance()->mDeltaTime;
}

void cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (!isSetCommonState(pm, pBaseModel, index)) {
        return;
    }
    
    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120eu);
    if (!pct) {
        return;
    }
    
    MtVector4 AlbedoBlendColor;
    for (u32 t1 = 0; t1 < 4; ++t1) {
        (&AlbedoBlendColor.x)[t1] = mAlbedoBlendIntensity * (&mAlbedoBlendColor.x)[t1];
    }
    *reinterpret_cast<f32*>(reinterpret_cast<size_t>(&AlbedoBlendColor) + sizeof(MtFloat3)) =
        *reinterpret_cast<const f32*>(reinterpret_cast<size_t>(&mAlbedoBlendColor) + sizeof(MtFloat3));
    
    MtVector3 AlbedoColor(mAlbedoIntensity * mAlbedoColor.x,
                          mAlbedoIntensity * mAlbedoColor.y,
                          mAlbedoIntensity * mAlbedoColor.z);
    MtVector3 SpecularColor(mSpecularIntensity * mSpecularColor.x,
                            mSpecularIntensity * mSpecularColor.y,
                            mSpecularIntensity * mSpecularColor.z);
    MtVector3 ReflectiveColor(mReflectiveIntensity * mReflectiveColor.x,
                              mReflectiveIntensity * mReflectiveColor.y,
                              mReflectiveIntensity * mReflectiveColor.z);
    MtVector3 EmissionColor(mEmissionIntensity * mEmissionColor.x,
                            mEmissionIntensity * mEmissionColor.y,
                            mEmissionIntensity * mEmissionColor.z);
    
    pm->setVectorF(0x5b804c01u, &AlbedoBlendColor.x);
    pm->setVectorF(0x5b801801u, &AlbedoColor.x);
    pm->setVectorF(0x5b828801u, &SpecularColor.x);
    memcpy(reinterpret_cast<u32*>(pct) + 6,
           reinterpret_cast<const void*>(reinterpret_cast<size_t>(&ReflectiveColor) + sizeof(u64)),
           sizeof(f32));
    memcpy(reinterpret_cast<u32*>(pct) + 4, &ReflectiveColor, sizeof(u64));
    pm->setVectorF(0x5b82c801u, &EmissionColor.x);
}

bool cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    return pm != nullptr;
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::requestLevel(u32 level) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::requestLevel")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialAlchemyShell;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::cShaderDataMaterialElementEnemyFire() {
    setEmissionColorHLS(MtColorHLS(0.25f, 0.53f, 1.0f));
    setEndEmissionIntensity(30.0f);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemy::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mpOwner = bm;
    mpBakeModel = pBakeModel;
    mpMaterialCtrl = pMaterialCtrl;
    mIsCacheNone = true;
    mIsEnd = false;
    mPastFrame = 0.0f;
}

void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::update() {
    mPastFrame = sMain::getInstance()->mDeltaTime + mPastFrame;
}

bool cDDMaterialCtrl::cShaderDataMaterialElementEnemy::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return static_cast<unsigned short>(pm->mID + 65036) <= 20;
    } else {
        return false;
    }
}

void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (!isSetCommonState(pm, pBaseModel, index)) {
        return;
    }
    f32 SetIntensity;
    MtVector3 SetEmissionColor;
    if (mPastFrame > mInterpolateFrame) {
        f32 Rate = (mPastFrame - mInterpolateFrame) / mAnimationFrame;
        u32 UpDown = static_cast<u32>(Rate);
        if ((UpDown & 1u) == 0) {
            SetIntensity = nDDOMath::lerp(mStartEmissionIntensity, mEndEmissionIntensity, Rate - UpDown);
        } else {
            SetIntensity = nDDOMath::lerp(mEndEmissionIntensity, mStartEmissionIntensity, Rate - UpDown);
        }
        SetEmissionColor = mEmissionColor * SetIntensity;
    } else {
        f32 Rate = mPastFrame / mInterpolateFrame;
        MtVector3 NowEmissionColor = pm->getVector3F(0x5b82c801u);
        SetEmissionColor = MtVector3(nDDOMath::lerp(NowEmissionColor.x * 255.0f, mEmissionColor.x * mStartEmissionIntensity, Rate),
                                     nDDOMath::lerp(NowEmissionColor.y * 255.0f, mEmissionColor.y * mStartEmissionIntensity, Rate),
                                     nDDOMath::lerp(NowEmissionColor.z * 255.0f, mEmissionColor.z * mStartEmissionIntensity, Rate));
    }
    SetEmissionColor = SetEmissionColor * (1.0f / 255.0f);
    pm->setVectorF(0x5b82c801u, &SetEmissionColor.x);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemy::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemy;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::cShaderDataMaterialElementEnemyIce() {
    setEmissionColorHLS(MtColorHLS(3.6f, 0.53f, 1.0f));
    setEndEmissionIntensity(50.0f);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::cShaderDataMaterialElementEnemyThunder() {
    setEmissionColorHLS(MtColorHLS(3.9f, 0.55f, 1.0f));
    setEndEmissionIntensity(60.0f);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::cShaderDataMaterialElementEnemyHoly() {
    setEmissionColorHLS(MtColorHLS(0.9f, 0.8f, 1.0f));
    setEndEmissionIntensity(30.0f);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::DTI;
}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::cShaderDataMaterialElementEnemyDark() {
    setEmissionColorHLS(MtColorHLS(4.1f, 0.2f, 1.0f));
    setEndEmissionIntensity(40.0f);
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark;
}

const MtDTI& cDDMaterialCtrl::cShaderDataMaterialOmBlink::getDTI() const {
    return cDDMaterialCtrl::cShaderDataMaterialOmBlink::DTI;
}

void cDDMaterialCtrl::cShaderDataMaterialOmBlink::init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl) {
    mPassageFrame = 0.0f;
    mLoopFrame = sOmManager::getInstance()->getDiffuseTime() + sOmManager::getInstance()->getDiffuseTime();
    mIntensity = 1.0f;
}

void cDDMaterialCtrl::cShaderDataMaterialOmBlink::update() {
    if ((mPassageFrame * (360.0f / mLoopFrame)) >= 0.0f) {
        float t0 = _FSin(0.017453294f * ((mPassageFrame * (360.0f / mLoopFrame)) - (360.0f * static_cast<float>(static_cast<int>((mPassageFrame * (360.0f / mLoopFrame)) / 360.0f)))), 0u, 0);
        mIntensity = nDDOMath::lerp(sOmManager::getInstance()->getDiffuseIntensityMin(), sOmManager::getInstance()->getDiffuseIntensityMax(), __builtin_fabsf(t0));
    } else {
        float t0 = _FSin(0.017453294f * (360.0f + ((mPassageFrame * (360.0f / mLoopFrame)) - (360.0f * static_cast<float>(static_cast<int>((mPassageFrame * (360.0f / mLoopFrame)) / 360.0f))))), 0u, 0);
        mIntensity = nDDOMath::lerp(sOmManager::getInstance()->getDiffuseIntensityMin(), sOmManager::getInstance()->getDiffuseIntensityMax(), __builtin_fabsf(t0));
    }
    mPassageFrame = sMain::getInstance()->mDeltaTime + mPassageFrame;
}

bool cDDMaterialCtrl::cShaderDataMaterialOmBlink::isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if (pm != nullptr) {
        return pm->mID == 0;
    } else {
        return false;
    }
}

__attribute__((weak)) void cDDMaterialCtrl::cShaderDataMaterialOmBlink::setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    DDON_STUB("cDDMaterialCtrl::cShaderDataMaterialOmBlink::setCommonState")
    /* stub */
}

MtObject* cDDMaterialCtrl::cShaderDataMaterialOmBlink::MyDTI::newInstance() const {
    return new (16u) cDDMaterialCtrl::cShaderDataMaterialOmBlink;
}

inline cDDMaterialCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::MyDTI cDDMaterialCtrl::DTI("cDDMaterialCtrl", &::MtObject::DTI, 4784ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderData::MyDTI cDDMaterialCtrl::cShaderData::DTI("cDDMaterialCtrl::cShaderData", &::MtObject::DTI, 40ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataStatusAilments::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataStatusAilments::MyDTI cDDMaterialCtrl::cShaderDataStatusAilments::DTI("cDDMaterialCtrl::cShaderDataStatusAilments", &::cDDMaterialCtrl::cShaderData::DTI, 80ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataFire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataFire::MyDTI cDDMaterialCtrl::cShaderDataFire::DTI("cDDMaterialCtrl::cShaderDataFire", &::cDDMaterialCtrl::cShaderDataStatusAilments::DTI, 88ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataFreeze::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataFreeze::MyDTI cDDMaterialCtrl::cShaderDataFreeze::DTI("cDDMaterialCtrl::cShaderDataFreeze", &::cDDMaterialCtrl::cShaderDataStatusAilments::DTI, 80ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataGeneral::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataGeneral::MyDTI cDDMaterialCtrl::cShaderDataGeneral::DTI("cDDMaterialCtrl::cShaderDataGeneral", &::cDDMaterialCtrl::cShaderDataFreeze::DTI, 88ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataWetOil::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataWetOil::MyDTI cDDMaterialCtrl::cShaderDataWetOil::DTI("cDDMaterialCtrl::cShaderDataWetOil", &::cDDMaterialCtrl::cShaderDataStatusAilments::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataStone::MyDTI cDDMaterialCtrl::cShaderDataStone::DTI("cDDMaterialCtrl::cShaderDataStone", &::cDDMaterialCtrl::cShaderDataStatusAilments::DTI, 88ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataGold::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataGold::MyDTI cDDMaterialCtrl::cShaderDataGold::DTI("cDDMaterialCtrl::cShaderDataGold", &::cDDMaterialCtrl::cShaderDataStone::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataErosion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataErosion::MyDTI cDDMaterialCtrl::cShaderDataErosion::DTI("cDDMaterialCtrl::cShaderDataErosion", &::cDDMaterialCtrl::cShaderDataStatusAilments::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataDamage::MyDTI cDDMaterialCtrl::cShaderDataDamage::DTI("cDDMaterialCtrl::cShaderDataDamage", &::cDDMaterialCtrl::cShaderData::DTI, 56ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataDamageDrawOn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataDamageDrawOn::MyDTI cDDMaterialCtrl::cShaderDataDamageDrawOn::DTI("cDDMaterialCtrl::cShaderDataDamageDrawOn", &::cDDMaterialCtrl::cShaderDataDamage::DTI, 56ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataDead::MyDTI cDDMaterialCtrl::cShaderDataDead::DTI("cDDMaterialCtrl::cShaderDataDead", &::cDDMaterialCtrl::cShaderDataDamage::DTI, 64ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataBloodStain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataBloodStain::MyDTI cDDMaterialCtrl::cShaderDataBloodStain::DTI("cDDMaterialCtrl::cShaderDataBloodStain", &::cDDMaterialCtrl::cShaderDataDamage::DTI, 64ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataHakuryuStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataHakuryuStone::MyDTI cDDMaterialCtrl::cShaderDataHakuryuStone::DTI("cDDMaterialCtrl::cShaderDataHakuryuStone", &::cDDMaterialCtrl::cShaderDataBloodStain::DTI, 64ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataFireDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataFireDamage::MyDTI cDDMaterialCtrl::cShaderDataFireDamage::DTI("cDDMaterialCtrl::cShaderDataFireDamage", &::cDDMaterialCtrl::cShaderDataDamage::DTI, 56ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataEmission::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataEmission::MyDTI cDDMaterialCtrl::cShaderDataEmission::DTI("cDDMaterialCtrl::cShaderDataEmission", &::cDDMaterialCtrl::cShaderData::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataEmissionEye::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataEmissionEye::MyDTI cDDMaterialCtrl::cShaderDataEmissionEye::DTI("cDDMaterialCtrl::cShaderDataEmissionEye", &::cDDMaterialCtrl::cShaderDataEmission::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataOutline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataOutline::MyDTI cDDMaterialCtrl::cShaderDataOutline::DTI("cDDMaterialCtrl::cShaderDataOutline", &::cDDMaterialCtrl::cShaderData::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataOutlineOn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataOutlineOn::MyDTI cDDMaterialCtrl::cShaderDataOutlineOn::DTI("cDDMaterialCtrl::cShaderDataOutlineOn", &::cDDMaterialCtrl::cShaderData::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterial::MyDTI cDDMaterialCtrl::cShaderDataMaterial::DTI("cDDMaterialCtrl::cShaderDataMaterial", &::cDDMaterialCtrl::cShaderData::DTI, 40ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::MyDTI cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::DTI("cDDMaterialCtrl::cShaderDataMaterialToDefaultColor", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 104ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialColor::MyDTI cDDMaterialCtrl::cShaderDataMaterialColor::DTI("cDDMaterialCtrl::cShaderDataMaterialColor", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialDead::MyDTI cDDMaterialCtrl::cShaderDataMaterialDead::DTI("cDDMaterialCtrl::cShaderDataMaterialDead", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 64ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchant::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchant", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantFire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantFire::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantFire::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantFire", &::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantIce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantIce::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantIce::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantIce", &::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantThunder", &::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantHoly", &::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI, 128ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantDark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantDark::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantDark::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantDark", &::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI, 144ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraft", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 112ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 112ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 112ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 112ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 112ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::MyDTI cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::DTI("cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 160ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::MyDTI cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::DTI("cDDMaterialCtrl::cShaderDataMaterialAlchemyShell", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 160ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemy::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemy", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire", &::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce", &::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder", &::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly", &::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::MyDTI cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::DTI("cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark", &::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataWaterColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataWaterColor::MyDTI cDDMaterialCtrl::cShaderDataWaterColor::DTI("cDDMaterialCtrl::cShaderDataWaterColor", &::cDDMaterialCtrl::cShaderData::DTI, 64ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialOmBlink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialOmBlink::MyDTI cDDMaterialCtrl::cShaderDataMaterialOmBlink::DTI("cDDMaterialCtrl::cShaderDataMaterialOmBlink", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 48ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataConstantMaterialColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataConstantMaterialColor::MyDTI cDDMaterialCtrl::cShaderDataConstantMaterialColor::DTI("cDDMaterialCtrl::cShaderDataConstantMaterialColor", &::cDDMaterialCtrl::cShaderDataMaterialColor::DTI, 96ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataAnimation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataAnimation::MyDTI cDDMaterialCtrl::cShaderDataAnimation::DTI("cDDMaterialCtrl::cShaderDataAnimation", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 72ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataAnimationToDefault::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataAnimationToDefault::MyDTI cDDMaterialCtrl::cShaderDataAnimationToDefault::DTI("cDDMaterialCtrl::cShaderDataAnimationToDefault", &::cDDMaterialCtrl::cShaderDataAnimation::DTI, 72ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataAnimation::cAnimData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataAnimation::cAnimData::MyDTI cDDMaterialCtrl::cShaderDataAnimation::cAnimData::DTI("cDDMaterialCtrl::cShaderDataAnimation::cAnimData", &::MtObject::DTI, 280ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataSdlData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataSdlData::MyDTI cDDMaterialCtrl::cShaderDataSdlData::DTI("cDDMaterialCtrl::cShaderDataSdlData", &::MtObject::DTI, 224ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataSdl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataSdl::MyDTI cDDMaterialCtrl::cShaderDataSdl::DTI("cDDMaterialCtrl::cShaderDataSdl", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 72ul, 0u, 0u);

inline cDDMaterialCtrl::cShaderDataMaterialOldData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDMaterialCtrl::cShaderDataMaterialOldData::MyDTI cDDMaterialCtrl::cShaderDataMaterialOldData::DTI("cDDMaterialCtrl::cShaderDataMaterialOldData", &::cDDMaterialCtrl::cShaderDataMaterial::DTI, 48ul, 0u, 0u);

template MtTypedArray<cDDMaterialCtrl::cShaderData>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation::cAnimData>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataAnimationToDefault>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataDamage>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataEmission>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataMaterial>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataMaterialOldData>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataOutline>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataSdlData>::~MtTypedArray();

template MtTypedArray<cDDMaterialCtrl::cShaderDataStatusAilments>::~MtTypedArray();

