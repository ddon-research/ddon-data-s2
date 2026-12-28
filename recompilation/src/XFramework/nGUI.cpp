// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "nGUI.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "nDrawTexture.h"
#include "sCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MT_CTSTR nGUI::Language::LANGUAGE_SHORT_NAME[22] = {
    "jpn",
    "eng",
    "fre",
    "spa",
    "ger",
    "ita",
    "kor",
    "chT",
    "chS",
    "por",
    "rus",
    "pol",
    "dut",
    "fin",
    "swe",
    "dan",
    "nor",
    "cze",
    "hun",
    "slo",
    "oth",
    "ptB",
};

f32 nGUI::getFramerate(nGUI::FRAMERATE_MODE mode) {
    switch (mode) {
    case FRAMERATE_30FPS:
        return 30.0f;
    default:
        return 60.0f;
    }
}

__attribute__((weak)) void nGUI::initProperty(MtObject* pOwner, nGUI::INIT_PARAM* pInitParam) {
    DDON_STUB("nGUI::initProperty")
    /* stub */
}

void nGUI::PROP_SETTER::setVector4(MtObject* pOwner, const MtVector4& v) const {
    switch (type) {
    case MtProperty::TYPE_COLOR: {
        MtColor vv(v.x, v.y, v.z, v.w);
        typedef void (MtObject::*SETTER)(const MtColor&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_SIZE: {
        MtSize vv(static_cast<s32>(v.x), static_cast<s32>(v.y));
        typedef void (MtObject::*SETTER)(const MtSize&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_POINT: {
        MtPoint vv(static_cast<s32>(v.x), static_cast<s32>(v.y));
        typedef void (MtObject::*SETTER)(const MtPoint&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_RECT: {
        MtRect vv(static_cast<s32>(v.x), static_cast<s32>(v.y), static_cast<s32>(v.z), static_cast<s32>(v.w));
        typedef void (MtObject::*SETTER)(const MtRect&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_SIZEF: {
        MtSizeF vv(v.x, v.y);
        typedef void (MtObject::*SETTER)(const MtSizeF&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_POINTF: {
        MtPointF vv(v.x, v.y);
        typedef void (MtObject::*SETTER)(const MtPointF&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    case MtProperty::TYPE_RECTF: {
        MtRectF vv(v.x, v.y, v.z, v.w);
        typedef void (MtObject::*SETTER)(const MtRectF&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(vv);
        break;
    }
    default: {
        typedef void (MtObject::*SETTER)(const MtVector4&);
        SETTER pFunc = reinterpret_cast<SETTER>(func);
        (pOwner->*pFunc)(v);
        break;
    }
    }
}

__attribute__((weak)) void nGUI::playProperty(f32 frame, f32 bFrame, nGUI::PARAM_WORK* pParamWork, bool forcePlay) {
    DDON_STUB("nGUI::playProperty")
    /* stub */
}

u32 nGUI::popToUnicode(u32& code, MT_CTSTR& pStr) {
    const u32 byte = nGUI::getUTF8ByteCount(pStr);
    switch (byte) {
    case 1:
        code = pStr[0];
        break;
    case 2:
        code = ((pStr[0] & 0x1f) << 6) | (pStr[1] & 0x3f);
        break;
    case 3:
        code = ((pStr[0] & 0x0f) << 12) | ((pStr[1] & 0x3f) << 6) | (pStr[2] & 0x3f);
        break;
    case 4:
        code = ((pStr[0] & 0x07) << 18) | ((pStr[1] & 0x3f) << 12) | ((pStr[2] & 0x3f) << 6) | (pStr[3] & 0x3f);
        break;
    case 5:
        code = ((pStr[0] & 0x03) << 24) | ((pStr[1] & 0x3f) << 18) | ((pStr[2] & 0x3f) << 12) | ((pStr[3] & 0x3f) << 6) | (pStr[4] & 0x3f);
        break;
    case 6:
        code = ((pStr[0] & 0x01) << 30) | ((pStr[1] & 0x3f) << 24) | ((pStr[2] & 0x3f) << 18) | ((pStr[3] & 0x3f) << 12) | ((pStr[4] & 0x3f) << 6) | (pStr[5] & 0x3f);
        break;
    }
    pStr += byte;
    return byte;
}

MtVector4 nGUI::getScreenPos(const MtVector3& pos, const sCamera::VIEWPORT_NO vpNo, f32* pProjZ) {
    sCamera::Viewport* pViewport = sCamera::getInstance()->getViewport(vpNo);
    MtVector4 spos;
    spos = pos.transform(pViewport->getViewMat());
    const f32 viewZ = -spos.z;
    spos = spos.transformPos(pViewport->getProjMat());
    if (pProjZ != nullptr) {
        *pProjZ = spos.z / spos.w;
    }
    const MtRect region = pViewport->getRegion();
    spos.x = (spos.x / spos.w + 1.0f) * region.w() * 0.5f;
    spos.y = (1.0f - spos.y / spos.w) * region.h() * 0.5f;
    spos.z = viewZ;
    spos.w = 1.0f;
    return spos;
}

MtObject* nGUI::BlendState::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(BlendState::DTI)->memAlloc(sizeof(BlendState), 16u, BlendState::DTI.getID())) BlendState;
}

MtObject* nGUI::SamplerState::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(SamplerState::DTI)->memAlloc(sizeof(SamplerState), 16u, SamplerState::DTI.getID())) SamplerState;
}

MtObject* nGUI::Language::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(Language::DTI)->memAlloc(sizeof(Language), 16u, Language::DTI.getID())) Language;
}

MT_CTSTR nGUI::Language::getLanguageShortName(nGUI::LANGUAGE language) {
    if (static_cast<unsigned int>(language) <= 21) {
        return ::nGUI::Language::LANGUAGE_SHORT_NAME[static_cast<int>(language)];
    } else {
        return nullptr;
    }
}

MtObject* nGUI::WrapPoint::MyDTI::newInstance() const {
    return new (16u) ::nGUI::WrapPoint;
}

void nGUI::WrapPoint::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Unicode", &mUnicode, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Start a new line after continued wrap points", &mStartNewLineAfterContdWrapPts, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Valid", &mIsValid, 0u, 0u);
}

nGUI::MTAG* nGUI::MessageDrawState::searchDrawMTag(nGUI::MTAG* pMTag, nDraw::Texture* pTexture) const {
    for (nGUI::MTAG* pTempMTag = pMTag; pTempMTag != nullptr; pTempMTag = pTempMTag->pNext) {
        if (pTempMTag->type == nGUI::MTAG::TYPE_DRAW && pTempMTag->draw.pTexture == pTexture) {
            return pTempMTag;
        }
    }
    return nullptr;
}

nGUI::MTAG* nGUI::MessageDrawState::searchDrawExtendMTag(nGUI::MTAG* pMTag, nGUI::MTAG* pExtendMTag) const {
    if (pMTag != nullptr) {
        for (nGUI::MTAG* pTempMTag = pMTag;;) {
            if (pTempMTag->type == 22) {
                if (pExtendMTag == pTempMTag->draw.pExtend) {
                    return pTempMTag;
                }
            }
            if (pTempMTag->pNext != nullptr) {
                pTempMTag = pTempMTag->pNext;
            } else {
                break;
            }
        }
    }
    return nullptr;
}

nGUI::MTAG* nGUI::MessageDrawState::searchDrawLineMTag(nGUI::MTAG* pMTag, nGUI::MTAG* pLineMTag) const {
    if (pMTag != nullptr) {
        for (nGUI::MTAG* pTempMTag = pMTag;;) {
            if (pTempMTag->type == 24) {
                if (pLineMTag == pTempMTag->ffLine.pLine) {
                    return pTempMTag;
                }
            }
            if (pTempMTag->pNext != nullptr) {
                pTempMTag = pTempMTag->pNext;
            } else {
                break;
            }
        }
    }
    return nullptr;
}

const MtDTI& nGUI::WrapPoint::getDTI() const {
    return nGUI::WrapPoint::DTI;
}

const MtDTI& nGUI::Language::getDTI() const {
    return nGUI::Language::DTI;
}

const MtDTI& nGUI::SamplerState::getDTI() const {
    return nGUI::SamplerState::DTI;
}

const MtDTI& nGUI::BlendState::getDTI() const {
    return nGUI::BlendState::DTI;
}

inline nGUI::BlendState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGUI::BlendState::MyDTI nGUI::BlendState::DTI("nGUI::BlendState", &::MtObject::DTI, 8ul, 0u, 0u);

inline nGUI::SamplerState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGUI::SamplerState::MyDTI nGUI::SamplerState::DTI("nGUI::SamplerState", &::MtObject::DTI, 8ul, 0u, 0u);

inline nGUI::Language::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGUI::Language::MyDTI nGUI::Language::DTI("nGUI::Language", &::MtObject::DTI, 8ul, 0u, 0u);

inline nGUI::WrapPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGUI::WrapPoint::MyDTI nGUI::WrapPoint::DTI("nGUI::WrapPoint", &::MtObject::DTI, 16ul, 0u, 0u);

