// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "uLightExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cUnit.h"
#include "cZoneUnitCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sLightExt.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uDDOModel.h"
#include "../../XFramework/uLight.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& Bind::getDTI() const {
    return Bind::DTI;
}

Bind::~Bind() {
}

void Bind::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBindType", &mBindType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
}

MtUI* Bind::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* Bind::MyDTI::newInstance() const {
    return new (16u) Bind;
}

const MtDTI& uBlinkPointLight::getDTI() const {
    return uBlinkPointLight::DTI;
}

void uBlinkPointLight::createProperty(MtPropertyList& s) {
    this->uPointLightExt::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkEnable", &mBlinkEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "LightColor", reinterpret_cast<MT_MFUNC>(&::uBlinkPointLight::getLightColor), reinterpret_cast<MT_MFUNC>(&::uBlinkPointLight::setLightColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMax", &mBlinkIntensityMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMin", &mBlinkIntensityMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeed", &mBlinkSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpRandom", &mBlinkAmpRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedRandom", &mBlinkSpeedRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkTimer", &mBlinkTimer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpScale", &mBlinkAmpScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedScale", &mBlinkSpeedScale, 1u, 0u);
}

MtUI* uBlinkPointLight::createUI(MtProperty& prop) {
    return this->uPointLight::createUI(prop);
}

__attribute__((weak)) void uBlinkPointLight::move() {
    DDON_STUB("uBlinkPointLight::move")
    /* stub */
}

static auto ddon_emit_0x01b08c90 __attribute__((used)) = &uBlinkPointLight::getLightColor;

void uBlinkPointLight::setLightColor(const MtVector3& v) {
    mLightColor = v;
}

MtObject* uBlinkPointLight::MyDTI::newInstance() const {
    return new (16u) uBlinkPointLight;
}

const MtDTI& uBlinkSpotLight::getDTI() const {
    return uBlinkSpotLight::DTI;
}

void uBlinkSpotLight::createProperty(MtPropertyList& s) {
    this->uSpotLightExt::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkEnable", &mBlinkEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "LightColor", reinterpret_cast<MT_MFUNC>(&::uBlinkSpotLight::getLightColor), reinterpret_cast<MT_MFUNC>(&::uBlinkSpotLight::setLightColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMax", &mBlinkIntensityMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMin", &mBlinkIntensityMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeed", &mBlinkSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpRandom", &mBlinkAmpRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedRandom", &mBlinkSpeedRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkTimer", &mBlinkTimer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpScale", &mBlinkAmpScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedScale", &mBlinkSpeedScale, 1u, 0u);
}

MtUI* uBlinkSpotLight::createUI(MtProperty& prop) {
    return this->uSpotLight::createUI(prop);
}

__attribute__((weak)) void uBlinkSpotLight::move() {
    DDON_STUB("uBlinkSpotLight::move")
    /* stub */
}

static auto ddon_emit_0x01b08d20 __attribute__((used)) = &uBlinkSpotLight::getLightColor;

void uBlinkSpotLight::setLightColor(const MtVector3& v) {
    mLightColor = v;
}

MtObject* uBlinkSpotLight::MyDTI::newInstance() const {
    return new (16u) uBlinkSpotLight;
}

const MtDTI& uEventPrioInfiniteLight::getDTI() const {
    return uEventPrioInfiniteLight::DTI;
}

MtObject* uEventPrioInfiniteLight::MyDTI::newInstance() const {
    return new (16u) uEventPrioInfiniteLight;
}

const MtDTI& uHemiSphereLightExt::getDTI() const {
    return uHemiSphereLightExt::DTI;
}

uHemiSphereLightExt::uHemiSphereLightExt() {
}

uHemiSphereLightExt::~uHemiSphereLightExt() {
}

void uHemiSphereLightExt::moveAfter() {
    this->uLight::moveAfter();
}

MtObject* uHemiSphereLightExt::MyDTI::newInstance() const {
    return new (16u) uHemiSphereLightExt;
}

const MtDTI& uInfiniteLightExt::getDTI() const {
    return uInfiniteLightExt::DTI;
}

void* uInfiniteLightExt::operator new(size_t sz, u32 align) {
    return uInfiniteLightExt::getAllocator()->memAlloc(sz, align, uInfiniteLightExt::DTI.getID());
}

uInfiniteLightExt::uInfiniteLightExt() {
}

uInfiniteLightExt::~uInfiniteLightExt() {
}

void uInfiniteLightExt::createProperty(MtPropertyList& s) {
    this->uInfiniteLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBind", static_cast<MtObject*>(&mBind), 0u, 0u);
}

void uInfiniteLightExt::move() {
    this->uLight::move();
}

void uInfiniteLightExt::moveAfter() {
    this->uInfiniteLight::moveAfter();
}

MtObject* uInfiniteLightExt::MyDTI::newInstance() const {
    return new (16u) uInfiniteLightExt;
}

const MtDTI& uLanternLight::getDTI() const {
    return uLanternLight::DTI;
}

void* uLanternLight::operator new(size_t sz, u32 align) {
    return uLanternLight::getAllocator()->memAlloc(sz, align, uLanternLight::DTI.getID());
}

uLanternLight::uLanternLight() {
}

uLanternLight::~uLanternLight() {
}

MtObject* uLanternLight::MyDTI::newInstance() const {
    return new (16u) uLanternLight;
}

const MtDTI& uPointLightExt::getDTI() const {
    return uPointLightExt::DTI;
}

void* uPointLightExt::operator new(size_t sz, u32 align) {
    return uPointLightExt::getAllocator()->memAlloc(sz, align, uPointLightExt::DTI.getID());
}

uPointLightExt::uPointLightExt() : mDisableZone(false), mEnableSchedulerWorldOffset(false), mEnableMoveDraw(false), mRnoPLE(false), mZoneIntensityBlend(1.0f) {
    mOffset = MtVector3::Zero;
    mMoveSkip = false;
}

uPointLightExt::~uPointLightExt() {
}

void uPointLightExt::setup() {
    this->cUnit::setup();
    mBaseLightColor.x = mColor.x;
    mBaseLightColor.y = mColor.y;
    mBaseLightColor.z = mColor.z;
    mBaseLightColor.pad_ = 0.0f;
}

__attribute__((weak)) void uPointLightExt::move() {
    DDON_STUB("uPointLightExt::move")
    /* stub */
}

__attribute__((weak)) void uPointLightExt::moveAfter() {
    DDON_STUB("uPointLightExt::moveAfter")
    /* stub */
}

void uPointLightExt::createProperty(MtPropertyList& s) {
    this->uPointLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRnoPLE", &mRnoPLE, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableSchedulerWorldOffset", &mEnableSchedulerWorldOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBind", static_cast<MtObject*>(&mBind), 0u, 0u);
}

void uPointLightExt::setOffset(const MtVector3& ofs) {
    if (mOffset == ofs) {
        return;
    }
    mOffset = ofs;
    mMoveSkip = false;
}

void uPointLightExt::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uPointLight::applyWorldOffset(offset, absolute_offset);
    mMoveSkip = false;
    mWPos.x = mPos.x;
    mWPos.y = mPos.y;
    mWPos.z = mPos.z;
    mWPos.pad_ = 0.0f;
    if (mpParent != nullptr) {
        const MtMatrix& t0 = mpParent->getWorldMatrix(mParentNo);
        const MtVector4 t1 = t0.m[0], t6 = t0.m[1], t7 = t0.m[2], t8 = t0.m[3];
        const f32 t2 = mWPos.x, t9 = mWPos.y, t10 = mWPos.z;
        const f32 t3 = t2 * t1.x + t9 * t6.x + t10 * t7.x + t8.x;
        const f32 t4 = t2 * t1.y + t9 * t6.y + t10 * t7.y + t8.y;
        const f32 t5 = t2 * t1.z + t9 * t6.z + t10 * t7.z + t8.z;
        mWPos.x = t3;
        mWPos.y = t4;
        mWPos.z = t5;
        mWPos.pad_ = 0.0f;
    }
}

void uPointLightExt::resetZoneUnitCtrl() {
    MtVector3 frame40;
    frame40.x = mPos.x + mOffset.x;
    frame40.y = mPos.y + mOffset.y;
    frame40.z = mPos.z + mOffset.z;
    frame40.pad_ = 0.0f;
    mZoneUnitCtrl.initZoneUnitCtrl(frame40, ZONE_UNIT_CTRL_TYPE_LIGHT, 1u);
}

MtObject* uPointLightExt::MyDTI::newInstance() const {
    return new (16u) uPointLightExt;
}

uBlinkPointLight::~uBlinkPointLight() {
}

const MtDTI& uSpotLightExt::getDTI() const {
    return uSpotLightExt::DTI;
}

uSpotLightExt::uSpotLightExt() : mDisableZone(false), mEnableSchedulerWorldOffset(false), mEnableMoveDraw(false), mRnoSLE(false), mZoneIntensityBlend(1.0f) {
    mOffset = MtVector3::Zero;
    mMoveSkip = false;
}

uSpotLightExt::~uSpotLightExt() {
}

void uSpotLightExt::setup() {
    this->cUnit::setup();
    mBaseLightColor.x = mColor.x;
    mBaseLightColor.y = mColor.y;
    mBaseLightColor.z = mColor.z;
    mBaseLightColor.pad_ = 0.0f;
}

__attribute__((weak)) void uSpotLightExt::move() {
    DDON_STUB("uSpotLightExt::move")
    /* stub */
}

__attribute__((weak)) void uSpotLightExt::moveAfter() {
    DDON_STUB("uSpotLightExt::moveAfter")
    /* stub */
}

void uSpotLightExt::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uSpotLight::applyWorldOffset(offset, absolute_offset);
    mMoveSkip = false;
}

void uSpotLightExt::createProperty(MtPropertyList& s) {
    this->uSpotLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRnoSLE", &mRnoSLE, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableSchedulerWorldOffset", &mEnableSchedulerWorldOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBind", static_cast<MtObject*>(&mBind), 0u, 0u);
}

void uSpotLightExt::setOffset(const MtVector3& ofs) {
    if (mOffset == ofs) {
        return;
    }
    mOffset = ofs;
    mMoveSkip = false;
}

void uSpotLightExt::resetZoneUnitCtrl() {
    MtVector3 frame40;
    frame40.x = mPos.x + mOffset.x;
    frame40.y = mPos.y + mOffset.y;
    frame40.z = mPos.z + mOffset.z;
    frame40.pad_ = 0.0f;
    mZoneUnitCtrl.initZoneUnitCtrl(frame40, ZONE_UNIT_CTRL_TYPE_LIGHT, 1u);
}

MtObject* uSpotLightExt::MyDTI::newInstance() const {
    return new (16u) uSpotLightExt;
}

uBlinkSpotLight::~uBlinkSpotLight() {
}

inline Bind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

Bind::MyDTI Bind::DTI("Bind", &::MtObject::DTI, 48ul, 0u, 0u);

inline uInfiniteLightExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uInfiniteLightExt::MyDTI uInfiniteLightExt::DTI("uInfiniteLightExt", &::uInfiniteLight::DTI, 1056ul, 0u, 0u);

inline uPointLightExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointLightExt::MyDTI uPointLightExt::DTI("uPointLightExt", &::uPointLight::DTI, 1280ul, 0u, 0u);

inline uLanternLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLanternLight::MyDTI uLanternLight::DTI("uLanternLight", &::uPointLight::DTI, 1152ul, 0u, 0u);

inline uSpotLightExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSpotLightExt::MyDTI uSpotLightExt::DTI("uSpotLightExt", &::uSpotLight::DTI, 1344ul, 0u, 0u);

inline uHemiSphereLightExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHemiSphereLightExt::MyDTI uHemiSphereLightExt::DTI("uHemiSphereLightExt", &::uHemiSphereLight::DTI, 1024ul, 0u, 0u);

inline uBlinkPointLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBlinkPointLight::MyDTI uBlinkPointLight::DTI("uBlinkPointLight", &::uPointLightExt::DTI, 1344ul, 0u, 0u);

inline uBlinkSpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBlinkSpotLight::MyDTI uBlinkSpotLight::DTI("uBlinkSpotLight", &::uSpotLightExt::DTI, 1408ul, 0u, 0u);

inline uEventPrioInfiniteLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEventPrioInfiniteLight::MyDTI uEventPrioInfiniteLight::DTI("uEventPrioInfiniteLight", &::uInfiniteLightExt::DTI, 1056ul, 0u, 0u);

