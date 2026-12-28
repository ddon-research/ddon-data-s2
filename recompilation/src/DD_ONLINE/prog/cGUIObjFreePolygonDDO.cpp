// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIObjFreePolygonDDO.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawVertexBuffer.h"
#include "../../XFramework/nGUI.h"
#include "../../XFramework/nGUIDraw.h"
#include "../../XFramework/sGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIObjFreePolygonDDO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjFreePolygonDDO::MyDTI cGUIObjFreePolygonDDO::DTI("cGUIObjFreePolygonDDO", &::cGUIObj2D::DTI, 256ul, 0u, 0u);

MtObject* cGUIObjFreePolygonDDO::MyDTI::newInstance() const {
    return new (16u) cGUIObjFreePolygonDDO;
}

cGUIObjFreePolygonDDO::~cGUIObjFreePolygonDDO() {
    nGUI::FreePolygonPoint* t0 = mPoints;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(cGUIObject::DTI)->memFree(static_cast<void*>(t0));
        mPoints = nullptr;
    }
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
}

MtUI* cGUIObjFreePolygonDDO::createUI(MtProperty& prop) {
    return this->cGUIObj2D::createUI(prop);
}

void cGUIObjFreePolygonDDO::createProperty(MtPropertyList& s) {
    this->cGUIObj2D::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "BlendState", reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::getBlendState), reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::setBlendState), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "Color", reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::getColor), reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "Alpha", reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::getAlpha), reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::setAlpha), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "RGB", reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::getRGB), reinterpret_cast<MT_MFUNC>(&::cGUIObjFreePolygonDDO::setRGB), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 cGUIObjFreePolygonDDO::getBlendState() const {
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 240)) >> 8) & 255u;
}

static auto ddon_emit_0x0196ef80 __attribute__((used)) = &cGUIObjFreePolygonDDO::setBlendState;

const MtColor cGUIObjFreePolygonDDO::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIObjFreePolygonDDO::setColor(const MtColor& value) {
    const u32 t0 = value.rgba;
    if (t0 != mColor.rgba) {
        mColor.rgba = t0;
        if (t0 > 0xFFFFFFu) {
            if (mPointNum != 0) {
                if (mPoints != nullptr) {
                    setDrawable(true);
                } else {
                    setDrawable(false);
                }
            } else {
                setDrawable(false);
            }
        } else {
            setDrawable(false);
        }
        setUpdateDraw();
    }
}

u8 cGUIObjFreePolygonDDO::getAlpha() const {
    return static_cast<u8>(mColor.a);
}

void cGUIObjFreePolygonDDO::setAlpha(u8 value) {
    if (mColor.a == value) {
        return;
    }
    mColor.a = value;
    updateDrawable();
    setUpdateDraw();
}

MtColor cGUIObjFreePolygonDDO::getRGB() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIObjFreePolygonDDO::setRGB(const MtColor& value) {
    if ((mColor.rgba & 0xFFFFFFu) != (value.rgba & 0xFFFFFFu)) {
        mColor.rgba = value.rgba & 0xFFFFFFu;
        setDrawable(false);
        setUpdateDraw();
    }
}

nGUI::FreePolygonPoint* cGUIObjFreePolygonDDO::createPolygon(u32 num) {
    if (mPointNum != num) {
        if (mPoints != nullptr) {
            memFree(mPoints);
            mPoints = nullptr;
        }
        if (num != 0) {
            mPoints = static_cast<nGUI::FreePolygonPoint*>(memAlloc(sizeof(nGUI::FreePolygonPoint) * num));
        }
        mPointNum = num;
    }
    updateDrawable();
    freeDrawBuffer();
    return mPoints;
}

MtAABB cGUIObjFreePolygonDDO::calcBoundingBox() const {
    return MtAABB::Zero;
}

void cGUIObjFreePolygonDDO::draw(nGUI::Draw& drawObj) {
    if (!mVertexObject.isValid()) {
        if (!sGUI::getInstance()->allocVertexBuffer(mVertexObject, mPointNum * sizeof(nGUI::VERTEX))) {
            return;
        }
    }
    if (sGUI::getInstance()->isUpdateBuffer(mVertexObject)) {
        updateDrawBuffer();
        sGUI::getInstance()->resetUpdateBuffer(mVertexObject);
    }
    if (is3D()) {
        drawObj.setMatrix3D(mMat);
    } else {
        drawObj.setMatrix2D(mMat);
    }
    drawObj.setBlendState(static_cast<nGUI::BlendState::BLEND_MODE>(getBlendState()));
    drawObj.setTechnique(0);
    drawObj.setVertexBuffer(sGUI::getInstance()->getVertexBuffer(), mVertexObject.pos);
    cDraw* pDraw = drawObj.getDraw();
    pDraw->beginDraw();
    pDraw->draw(mPointNum, 0);
    pDraw->endDraw();
}

const MtDTI& cGUIObjFreePolygonDDO::getDTI() const {
    return cGUIObjFreePolygonDDO::DTI;
}

bool cGUIObjFreePolygonDDO::isDrawableStatic() const {
    return true;
}

bool cGUIObjFreePolygonDDO::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    return false;
}

void cGUIObjFreePolygonDDO::setUpdateDraw() {
    mVertexObject.update = sGUI::getInstance()->getBufferUpdateFlag();
}

