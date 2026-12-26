// Reconstructed from the game's DWARF debug information.
#include <new>
#include <libsysmodule.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_service.h>
#include "sApp.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDebug.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRegistry.h"
#include "../MT/MtString.h"
#include "../MT/MtType.h"
#include "../generated/shared/app_content.h"
#include "cSystem.h"
#include "nAutomation.h"
#include "sMain.h"
#include "sRender.h"
#include "../generated/shared/video_out.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sApp::getDTI() const {
    return sApp::DTI;
}

void* sApp::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sApp::DTI)->memAlloc(sz, align, sApp::DTI.mID);
}

sApp::sApp(MT_CTSTR remote_config_name) {
    MtDebug::mInstance.setAbortHandler(&::sApp::abortHandler, static_cast<void*>(nullptr));
    mpMain = nullptr;
    sApp::mpInstance = this;
    mAbort = false;
    mActive = true;
    memset(static_cast<void*>(&mpItem[0]), 0, 2052ul);
    sApp::mArgumentCount = 0;
    sApp::mArgumentVector = nullptr;
    mEnterButtonAssign = 0;
    sceSystemServiceParamGetInt(1, &mLanguage);
    sceSysmoduleLoadModule(static_cast<uint16_t>(180));
    sceSysmoduleLoadModule(static_cast<uint16_t>(140));
}

sApp::~sApp() {
    this->sApp::saveItem();
    if (mItemNum != 0) {
        u32 v0_0 = mItemNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mpItem[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mpItem[i0_3];
                v1_0 = mItemNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpMain != nullptr) {
        delete mpMain;
    }
    mpMain = nullptr;
    sceSysmoduleUnloadModule(static_cast<uint16_t>(140));
    sceSysmoduleUnloadModule(static_cast<uint16_t>(180));
    nAutomation::finalize();
}

__attribute__((weak)) void sApp::createProperty(MtPropertyList& s) {
    DDON_STUB("sApp::createProperty")
    /* stub */
}

MtUI* sApp::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sApp::createMenu(MtPropertyList& s) {
    DDON_STUB("sApp::createMenu")
    /* stub */
}

void sApp::init(const MtDTI& dti, s32 argc, const char* * argv) {
    initApp();
    initPS4Resolution();
    mpMain = static_cast<sMain*>(dti.newInstance());
}

void sApp::execute() {
    if (!mpMain->mExit) {
        do {
            (sRender::mpInstance)->sRender::resetDevice();
            mpMain->move();
        } while (!mpMain->mExit);
    }
}

__attribute__((weak)) bool sApp::addEnumItem(u32 group, MtProperty prop, const MT_ENUM* penum, MT_MFUNC getmask, MT_MFUNC isenable, u32 attr) {
    DDON_STUB("sApp::addEnumItem")
    return {};
}

__attribute__((weak)) bool sApp::addFloatItem(u32 group, MtProperty prop, f32 minvalue, f32 maxvalue, MT_MFUNC isenable, u32 attr) {
    DDON_STUB("sApp::addFloatItem")
    return {};
}

__attribute__((weak)) bool sApp::addIntItem(u32 group, MtProperty prop, s32 minvalue, s32 maxvalue, MT_MFUNC isenable, u32 attr) {
    DDON_STUB("sApp::addIntItem")
    return {};
}

__attribute__((weak)) bool sApp::addBoolItem(u32 group, MtProperty prop, MT_MFUNC isenable, u32 attr) {
    DDON_STUB("sApp::addBoolItem")
    return {};
}

void sApp::resetItem(u32 group) {
}

__attribute__((weak)) void sApp::loadItem(u32 group_mask) {
    DDON_STUB("sApp::loadItem")
    /* stub */
}

__attribute__((weak)) void sApp::saveItem() {
    DDON_STUB("sApp::saveItem")
    /* stub */
}

void sApp::setItemGroupKeyword(u32 group, MT_CTSTR keyword) {
    if ((group & 1u) != 0) {
        strcpy(&mItemGroupKeyword[0][0], keyword);
    }
    if ((group & 2u) != 0) {
        strcpy(&mItemGroupKeyword[1][0], keyword);
    }
    if ((group & 8u) != 0) {
        strcpy(&mItemGroupKeyword[2][0], keyword);
    }
    if ((group & 16u) != 0) {
        strcpy(&mItemGroupKeyword[3][0], keyword);
    }
    if ((group & 32u) != 0) {
        strcpy(&mItemGroupKeyword[4][0], keyword);
    }
    if ((group & 4u) != 0) {
        strcpy(&mItemGroupKeyword[5][0], keyword);
    }
    if ((group & 64u) != 0) {
        strcpy(&mItemGroupKeyword[6][0], keyword);
    }
    if ((group & 128u) == 0) {
        return;
    }
    strcpy(&mItemGroupKeyword[7][0], keyword);
}

void sApp::abortHandler(MT_CTSTR buf, void* param) {
}

void sApp::finalAppInStableMem() {
}

inline sApp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sApp::MyDTI sApp::DTI("sApp", &::cSystem::DTI, 10320ul, 0u, 0u);

sApp* sApp::mpInstance;

s32 sApp::mArgumentCount;

MT_CHAR* * sApp::mArgumentVector;

MtObject* sApp::MyDTI::newInstance() const {
    return new (16u) sApp(nullptr);
}

const MtDTI& sApp::Item::getDTI() const {
    return sApp::Item::DTI;
}

void sApp::Item::createProperty(MtPropertyList& s) {
    switch (static_cast<unsigned int>(mType - 1)) {
        case 0:
        {
            s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, mProp.mName, reinterpret_cast<MT_MFUNC>(&::sApp::Item::getInt), reinterpret_cast<MT_MFUNC>(&::sApp::Item::setInt), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
            break;
        }
        case 1:
        {
            s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, mProp.mName, reinterpret_cast<MT_MFUNC>(&::sApp::Item::getInt), reinterpret_cast<MT_MFUNC>(&::sApp::Item::setInt), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
            break;
        }
        case 2:
        {
            s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, mProp.mName, reinterpret_cast<MT_MFUNC>(&::sApp::Item::getFloat), reinterpret_cast<MT_MFUNC>(&::sApp::Item::setFloat), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
            break;
        }
        case 3:
        {
            s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, mProp.mName, reinterpret_cast<MT_MFUNC>(&::sApp::Item::getInt), reinterpret_cast<MT_MFUNC>(&::sApp::Item::setInt), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
            break;
        }
        case 4:
        {
            s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, mProp.mName, reinterpret_cast<MT_MFUNC>(&::sApp::Item::getBool), reinterpret_cast<MT_MFUNC>(&::sApp::Item::setBool), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
            break;
        }
        default:
        {
            break;
        }
    }
}

void sApp::Item::createMenu(MtPropertyList& s) {
    if (mType == TYPE_ENUM) {
        s << MtProperty(this, MtProperty::TYPE_CSTRING, getName(), reinterpret_cast<MT_MFUNC>(&Item::getEnumName), reinterpret_cast<MT_MFUNC>(&Item::setEnumName), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
        for (u32 n = 0; mpEnum[n].name != nullptr; n++) {
            s << MtProperty(this, mpEnum[n].name, reinterpret_cast<MT_MFUNC32>(&Item::setEnumValue), 0, mpEnum[n].value);
        }
    } else {
        createProperty(s);
    }
}

MtUI* sApp::Item::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool sApp::Item::check(s32 v) {
    typedef bool (MtObject::*MT_ISENABLE)();
    if (mpIsEnable != nullptr && !(mProp.getOwner()->*reinterpret_cast<MT_ISENABLE>(mpIsEnable))()) {
        return false;
    }
    u32 mask = 0xffffffff;
    typedef u32 (MtObject::*MT_GETTER)();
    MT_GETTER pfunc = reinterpret_cast<MT_GETTER>(mpGetMask);
    if (pfunc != nullptr) {
        mask = (mProp.getOwner()->*pfunc)();
    }
    switch (mType) {
    case TYPE_BOOL:
        return true;
    case TYPE_INT:
        return mMinIValue <= v && v <= mMaxIValue;
    case TYPE_ENUM:
        if (mpEnum != nullptr) {
            for (u32 n = 0; mpEnum[n].name != nullptr; n++) {
                if (mpGetMask != nullptr && (mask & (1 << mpEnum[n].value)) == 0) {
                    continue;
                }
                if (mpEnum[n].value == v) {
                    return true;
                }
            }
        }
        break;
    case TYPE_FLAG:
        if (mpEnum != nullptr) {
            for (u32 n = 0; mpEnum[n].name != nullptr; n++) {
                if (mpGetMask != nullptr && (mask & mpEnum[n].value) == 0) {
                    continue;
                }
                if (mpEnum[n].value == v) {
                    return true;
                }
            }
        }
        break;
    default:
        break;
    }
    return false;
}

void sApp::Item::setInt(s32 v) {
    if (!check(v)) {
        return;
    }
    mProp.setInteger(v);
}

s32 sApp::Item::getInt() {
    return static_cast<const MtProperty&>(mProp).getInteger();
}

void sApp::Item::setBool(bool v) {
    if (mpIsEnable == nullptr || (mProp.mpOwner->*reinterpret_cast<bool (MtObject::*)()>(mpIsEnable))()) {
        mProp.setBool(v);
    }
}

bool sApp::Item::getBool() {
    return static_cast<const MtProperty&>(mProp).getBool();
}

void sApp::Item::setFloat(f32 v) {
    if (!check(v)) {
        return;
    }
    mProp.setF32(v);
}

f32 sApp::Item::getFloat() {
    return static_cast<const MtProperty&>(mProp).getF32();
}

__attribute__((weak)) void sApp::Item::toString(MT_STR str) {
    DDON_STUB("sApp::Item::toString")
    /* stub */
}

void sApp::Item::fromString(MT_CTSTR str) {
    switch (mType) {
    case TYPE_FLOAT:
        setFloat(static_cast<f32>(atof(str)));
        break;
    case TYPE_INT:
        setInt(atoi(str));
        break;
    case TYPE_ENUM: {
        u32 n = getEnumCount();
        for (u32 i = 0; i < n; i++) {
            const MT_ENUM& e = getEnum(i);
            if (strcasecmp(e.name, str) == 0) {
                setInt(e.value);
                return;
            }
        }
        break;
    }
    case TYPE_FLAG: {
        u32 n = getEnumCount();
        for (u32 i = 0; i < n; i++) {
            const MT_ENUM& e = getEnum(i);
            if (strcasecmp(e.name, str) == 0) {
                setInt(e.value);
                return;
            }
        }
        break;
    }
    case TYPE_BOOL:
        if (strcasecmp(str, "ON") == 0) {
            setBool(true);
        } else if (strcasecmp(str, "OFF") == 0) {
            setBool(false);
        } else if (strcasecmp(str, "TRUE") == 0) {
            setBool(true);
        } else if (strcasecmp(str, "FALSE") == 0) {
            setBool(true);
        } else {
            setBool(atoi(str) != 0);
        }
        break;
    }
}

void sApp::Item::setEnumValue(s32 v) {
    if (!check(v)) {
        return;
    }
    mProp.setInteger(v);
}

MT_CTSTR sApp::Item::getEnumName() {
    // Approximate from the ELF
    s32 v = mProp.getInteger();
    const MT_ENUM* v0_3 = mpEnum;
    const char* v2_1;
    if (v0_3->name != nullptr) {
        MT_CTSTR v0_1 = v0_3->name;
        unsigned int v0_2 = 0;
        for (unsigned int i0_4 = 1;;) {
            if (v0_3[v0_2].value == v) {
                v2_1 = v0_1;
                return v2_1;
            } else {
                if (v0_3[i0_4].name != nullptr) {
                    v0_1 = v0_3[i0_4].name;
                    v0_2 = i0_4;
                    i0_4 += 1u;
                } else {
                    break;
                }
            }
        }
        v2_1 = "Unknown";
    } else {
        v2_1 = "Unknown";
    }
    return v2_1;
}

void sApp::Item::setEnumName(MT_CTSTR) {
}

inline sApp::Item::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sApp::Item::MyDTI sApp::Item::DTI("sApp::Item", &::MtObject::DTI, 176ul, 0u, 0u);

__attribute__((weak)) MtObject* sApp::Item::MyDTI::newInstance() const {
    DDON_STUB("sApp::Item::MyDTI::newInstance")
    return nullptr;
}

inline sApp::Item* sApp::addItem(sApp::Item::TYPE type, u32 group, MtProperty& prop, MT_MFUNC isenable, u32 attr) {
    // unproven
    if (mItemNum >= MAX_ITEM) {
        return nullptr;
    }
    Item* pitem = new (16u) Item;
    pitem->mType = type;
    pitem->mGroup = group;
    pitem->mProp = prop;
    pitem->mpIsEnable = isenable;
    pitem->mAttr = attr;
    mpItem[mItemNum++] = pitem;
    return pitem;
}

inline void sApp::initApp() {
    // unproven
    extern s32 appContentInitialize(const SceAppContentInitParam*, SceAppContentBootParam*) __asm__("sceAppContentInitialize");
    extern s32 appContentAppParamGetInt(u32, s32*) __asm__("sceAppContentAppParamGetInt");
    SceAppContentInitParam t1;
    SceAppContentBootParam t2;
    memset(&t1, 0, sizeof(t1));
    memset(&t2, 0, sizeof(t2));
    appContentInitialize(&t1, &t2);
    memset(mUserDefinedParam, 0, sizeof(mUserDefinedParam));
    appContentAppParamGetInt(1, &mUserDefinedParam[USERDEFINEDPARAM_1]);
    appContentAppParamGetInt(2, &mUserDefinedParam[USERDEFINEDPARAM_2]);
    appContentAppParamGetInt(3, &mUserDefinedParam[USERDEFINEDPARAM_3]);
    appContentAppParamGetInt(4, &mUserDefinedParam[USERDEFINEDPARAM_4]);
}

inline void sApp::initPS4Resolution() {
    // unproven
    extern s32 videoOutOpen(s32, s32, s32, const void*) __asm__("sceVideoOutOpen");
    extern s32 videoOutGetResolutionStatus(s32, SceVideoOutResolutionStatus*) __asm__("sceVideoOutGetResolutionStatus");
    extern s32 videoOutClose(s32) __asm__("sceVideoOutClose");
    s32 t1 = videoOutOpen(255, 0, 0, nullptr);
    if (t1 >= 0) {
        SceVideoOutResolutionStatus t2;
        memset(&t2, 0, sizeof(t2));
        if (videoOutGetResolutionStatus(t1, &t2) >= 0) {
            mPS4Resolution = MtSize(t2.fullWidth, t2.fullHeight);
            if (videoOutClose(t1) >= 0) {
                return;
            }
        }
    }
    mPS4Resolution = MtSize::Zero;
}

inline bool sApp::Item::check(f32 v) {
    if (mType != TYPE_FLOAT) {
        return false;
    }
    if (mProp.getType() != MtProperty::TYPE_F32) {
        return false;
    }
    if (!isEnable()) {
        return false;
    }
    if (v < mMinFValue || v > mMaxFValue) {
        return false;
    }
    return true;
}

inline const MT_ENUM& sApp::Item::getEnum(u32 index) {
    return mpEnum[index];
}

inline u32 sApp::Item::getEnumCount() {
    u32 n = 0;
    if (mpEnum != nullptr) {
        while (mpEnum[n].name != nullptr) {
            n++;
        }
    }
    return n;
}

inline bool sApp::Item::isEnable() {
    // unproven
    return mpIsEnable == nullptr || (mProp.mpOwner->*reinterpret_cast<bool (MtObject::*)()>(mpIsEnable))();
}

