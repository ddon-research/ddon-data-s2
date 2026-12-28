#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "sCamera.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRay;
class MtRect;
class MtSize;
class MtUI;
class MtVector3;
class MtVector4;
class cGUIInstMessage;
class cGUIInstText;
class cGUIObjRoot;
class cGUIObject;
class cGUIUtility;
class cGUIVariable;
namespace nGUI { struct ANIM_SECTION; }
namespace nGUI { class Draw; }
namespace nGUI { struct INIT_PARAM; }
namespace nGUI { struct PROP_SETTER; }
class rGUI;
class uGUI;
class uGUIActionPalette;
class uGUIAreaMaster;
class uGUIArisenCard;
class uGUIBase;
class uGUIBazaar;
class uGUIBazaarHistory;
class uGUIBazaarItemSearch;
class uGUIBoxGachaInfo;
class uGUIChargesHUD;
class uGUIClanList;
class uGUIClanSearch;
class uGUIClanStatusBase;
class uGUIClock;
class uGUICommunityList;
class uGUIDamage;
class uGUIDogmaOrb;
class uGUIFKeyPalette;
class uGUIGauge;
class uGUIGaugeNpc;
class uGUIGiveAndTake;
class uGUIHudCustomSkillPallet;
class uGUIMail;
class uGUIMapMini;
class uGUIMissionResult;
class uGUINewspaper;
class uGUINpcWindow;
class uGUIOption;
class uGUIPawnReview;
class uGUIPhoto;
class uGUIPhotoAlbum;
class uGUIPointer;
class uGUIPopRmcQuestInfo;
class uGUIQuestInfo;
class uGUIQuestList;
class uGUIRetry;
class uGUIServerSelectBase;
class uGUIShakeStick;

// Declarations
class cGUIInstAnimControl;
class cGUIInstAnimVariable;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstRoot;
class cGUIInstScissorMask;
class cGUIInstance;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGUIInstance : public MtObject
{
    friend class cGUIInstAnimVariable;
    friend class cGUIInstAnimation;
    friend class cGUIInstMessage;
    friend class cGUIInstNull;
    friend class cGUIInstRoot;
    friend class cGUIInstScissorMask;
    friend class cGUIInstText;
    friend class cGUIUtility;
    friend class uGUI;
    friend class uGUIBase;
    friend class uGUIBoxGachaInfo;
    friend class uGUIChargesHUD;
    friend class uGUIClanList;
    friend class uGUICommunityList;
    friend class uGUIDamage;
    friend class uGUIGiveAndTake;
    friend class uGUIHudCustomSkillPallet;
    friend class uGUIMissionResult;
    friend class uGUINewspaper;
    friend class uGUINpcWindow;
    friend class uGUIOption;
    friend class uGUIPawnReview;
    friend class uGUIPopRmcQuestInfo;
    friend class uGUIRetry;
    friend class uGUIServerSelectBase;
    friend class uGUIShakeStick;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstance();
    virtual ~cGUIInstance();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createEditProperty(MtPropertyList& s);  // vtable slot 6
    virtual void createEventProperty(MtPropertyList& s);  // vtable slot 7
    virtual void init();  // vtable slot 8
    virtual void clear();  // vtable slot 9
    void msgPlay(f32 delta);
    void msgDraw(nGUI::Draw& drawObj);
    void msgCalcMatrix(const MtMatrix& wmat);
    u32 msgCheckHit(const MtVector3& pt, bool checkMouseReaction, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat);
    void setPriority(u32 prio);
    u32 getPriority() const;
    uGUI* getUnit() const;
    rGUI* getResource() const;
    u32 getId() const;
    u32 getDuplicateId() const;
    bool isVisible() const;
    void setVisible(bool v);
    bool isPlay() const;
    void setPlay(bool e);
    bool isMouseReaction() const;
    void setMouseReaction(bool e);
    bool isExecute() const;
    void setExecute(bool v);
    bool isPlayable() const;
    virtual bool isAnimationEnd() const;  // vtable slot 10
    bool isAutoClear() const;
    void setAutoClear(bool);
    bool is3D() const;
    bool isCreateDynamic() const;
    bool isExecutePlay() const;
    void setExecuteTree(bool e);
    const MtMatrix& getMatrix() const;
    cGUIInstance* getChild() const;
    cGUIInstance* getNext() const;
    cGUIInstance* getParent() const;
    u32 getChildNum() const;
    void addChild(cGUIInstance* pInstance);
    cGUIInstance* getInstanceFromId(u32 id);
    cGUIInstance* getDuplicateInstanceFromId(u32 id) const;
    cGUIInstance* getDuplicateInstanceFromIndex(u32 index) const;
    void setDrawView(u32);
    u32 getDrawView() const;
    MtRect getBoundingBox2D() const;
    MtAABB getBoundingBox3D(const MtMatrix* pInvViewMat) const;
    nGUI::INIT_PARAM* getInitParamPtr() const;
    u32 getInitParamNum() const;
protected:
    virtual void play(f32) = 0;  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj) {}  // vtable slot 12
    virtual void draw(nGUI::Draw&) = 0;  // vtable slot 13
    virtual void endDraw(nGUI::Draw& drawObj) {}  // vtable slot 14
    virtual void calcMatrix(const MtMatrix&) = 0;  // vtable slot 15
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const;  // vtable slot 16
    void calcBillboardMatrix(MtMatrix& mat, const u32 type, const MtMatrix* pInvViewMat) const;
    void sort();
    void msgInvisible();
    virtual void invisible() {}  // vtable slot 17
    void setPlayable(bool v);
    void setUpdateMatrix(bool v);
    bool isUpdateMatrix() const;
    void setUpdateMatrixOld(bool v);
    bool isUpdateMatrixOld() const;
    void setUpdatePriority(bool v);
    bool isUpdatePriority() const;
    void setExecuteMsg(bool v);
    bool isExecuteMsg() const;
    static void* memAlloc(u32 size);
    static void memFree(void* p_addr);
    virtual MtAABB calcBoundingBox(const MtMatrix* pInvViewMat) const;  // vtable slot 18
private:
    void setUnit(uGUI* pUnit);
    void setResource(rGUI* pResource);
    void setId(const u32 id);
    void setDuplicateId(const u32 id);
    void set3D(bool v);
    void setCreateDynamic(bool v);
    void setUpdateParentMatrix(bool v);
    virtual bool isUpdateParentMatrix() const;  // vtable slot 19
    void setChild(cGUIInstance* pInstance);
    void setNext(cGUIInstance* pInstance);
    void setParent(cGUIInstance* pInstance);
    void setupParent();
    void setInitParam(nGUI::INIT_PARAM* pInitParam, u32 num);
    virtual void setExtendData(void* pData) {}  // vtable slot 20
    virtual void copyExtendData(cGUIInstance* pInstance) {}  // vtable slot 21
    bool isDeleteChild() const;
    void setDeleteChild(bool IsNewDeleteChild);
private:
    u32 mId;  // offset: 0x8
    u32 mPriority;  // offset: 0xc
protected:
    MtMatrix mMat;  // offset: 0x10
    bool mIsDeleteChild;  // offset: 0x50
private:
    u32 mDuplicateId;  // offset: 0x54
    u32 mAttr;  // offset: 0x58
    u32 mDrawView : 16;  // offset: 0x5c
    u32 mInitParamNum : 16;  // offset: 0x5c
    nGUI::INIT_PARAM* mpInitParam;  // offset: 0x60
    cGUIInstance* mpChild;  // offset: 0x68
    cGUIInstance* mpNext;  // offset: 0x70
    cGUIInstance* mpParent;  // offset: 0x78
    uGUI* mpUnit;  // offset: 0x80
    rGUI* mpResource;  // offset: 0x88
public:
    static MyDTI DTI;
    static const nGUI::PROP_SETTER PROP_SETTER_EXECUTE;
private:
    static const u32 ATTR_VISIBLE = 1;
    static const u32 ATTR_PLAY = 2;
    static const u32 ATTR_MOUSE_REACTION = 4;
    static const u32 ATTR_EXECUTE = 8;
    static const u32 ATTR_PLAYABLE = 16;
    static const u32 ATTR_AUTO_CLEAR = 64;
    static const u32 ATTR_UPDATE_MATRIX = 65536;
    static const u32 ATTR_UPDATE_MATRIX_OLD = 131072;
    static const u32 ATTR_UPDATE_PRIORITY = 262144;
    static const u32 ATTR_SORT_CHILD = 524288;
    static const u32 ATTR_EXECUTE_MSG = 1048576;
    static const u32 ATTR_3D = 2097152;
    static const u32 ATTR_CREATE_DYNAMIC = 4194304;
    static const u32 ATTR_UPDATE_PARENT_MATRIX = 8388608;
    static const u32 ATTR_EXECUTE_PLAY = 10;
};

class cGUIInstNull : public cGUIInstance
{
    friend class cGUIInstAnimation;
    friend class cGUIUtility;
    friend class uGUIActionPalette;
    friend class uGUIAreaMaster;
    friend class uGUIArisenCard;
    friend class uGUIBase;
    friend class uGUIBazaar;
    friend class uGUIBazaarHistory;
    friend class uGUIBazaarItemSearch;
    friend class uGUIClanSearch;
    friend class uGUIClock;
    friend class uGUICommunityList;
    friend class uGUIDogmaOrb;
    friend class uGUIFKeyPalette;
    friend class uGUIGauge;
    friend class uGUIGaugeNpc;
    friend class uGUIMail;
    friend class uGUINpcWindow;
    friend class uGUIPhoto;
    friend class uGUIPhotoAlbum;
    friend class uGUIPointer;
    friend class uGUIQuestInfo;
    friend class uGUIQuestList;
    friend class uGUIServerSelectBase;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstNull();
    virtual ~cGUIInstNull();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setDrawPass(u32 pass);
    u32 getDrawPass() const;
    void setDepthState(u32 state);
    u32 getDepthState() const;
    void setAlignment(u32 align);
    u32 getAlignment() const;
    void setColorControl(u32 type);
    u32 getColorControl() const;
    virtual void setResolutionAdjust(u32 type);  // vtable slot 22
    u32 getResolutionAdjust() const;
    u32 getValidResolutionAdjust() const;
    u32 getParentResolutionAdjust() const;
    void setReferencePosition(bool v);
    bool isReferencePosition() const;
    void setReferenceRotation(bool v);
    bool isReferenceRotation() const;
    void setReferenceScaleX(u32 type);
    u32 getReferenceScaleX() const;
    void setReferenceScaleY(u32 type);
    u32 getReferenceScaleY() const;
    void setReferenceScaleZ(u32 type);
    u32 getReferenceScaleZ() const;
    void setPosition(const MtVector4& pos);
    const MtVector4& getPosition() const;
    void setPositionX(f32 v);
    f32 getPositionX() const;
    void setPositionY(f32 v);
    f32 getPositionY() const;
    void setPositionZ(f32 v);
    f32 getPositionZ() const;
    void setScaleX(f32 v);
    f32 getScaleX() const;
    void setScaleY(f32 v);
    f32 getScaleY() const;
    void setScaleZ(f32 v);
    f32 getScaleZ() const;
    void setRotation(const MtVector4& rot);
    const MtVector4& getRotation() const;
    void setRotationX(f32 v);
    f32 getRotationX() const;
    void setRotationY(f32 v);
    f32 getRotationY() const;
    void setRotationZ(f32 v);
    f32 getRotationZ() const;
    void setColorScale(const MtVector4& color);
    MtVector4 getColorScale() const;
    void setAmbientColor(const MtColor& color);
    MtColor getAmbientColor() const;
    void setSaturation(f32 v);
    f32 getSaturation() const;
protected:
    virtual void play(f32 delta) {}  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    void setCDrawPass(nGUI::Draw& drawObj);
    virtual void setParentResolutionAdjust(u32 type);  // vtable slot 23
private:
    void setChildResolutionAdjust(cGUIInstance* pInstance, u32 type);
private:
    u32 mDrawPass : 4;  // offset: 0x90
    u32 mDepthState : 4;  // offset: 0x90
    u32 mAlignment : 4;  // offset: 0x90
    u32 mColorControl : 4;  // offset: 0x90
    u32 mResolutionAdjust : 4;  // offset: 0x90
    u32 mParentResolutionAdjust : 4;  // offset: 0x90
    u32 mReferencePosition : 1;  // offset: 0x90
    u32 mReferenceRotation : 1;  // offset: 0x90
    u32 mReferenceScaleX : 2;  // offset: 0x90
    u32 mReferenceScaleY : 2;  // offset: 0x90
    u32 mReferenceScaleZ : 2;  // offset: 0x90
    MtColor mAmbientColor;  // offset: 0x94
    MtVector4 mColorScale;  // offset: 0xa0
    MtVector4 mPosition;  // offset: 0xb0
    MtVector4 mScale;  // offset: 0xc0
    MtVector4 mRotation;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class cGUIInstRoot : public cGUIInstance
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstRoot();
    virtual ~cGUIInstRoot();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual void play(f32 delta) {}  // vtable slot 11
    virtual void draw(nGUI::Draw& drawObj) {}  // vtable slot 13
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    void triggerEvent(u32 eventNo);
public:
    static MyDTI DTI;
};

class cGUIInstScissorMask : public cGUIInstNull
{
    friend class uGUIMapMini;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstScissorMask();
    virtual ~cGUIInstScissorMask();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setEnableScissor(bool v);
    bool isEnableScissor() const;
    void setSize(const MtSize& size);
    MtSize getSize() const;
protected:
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const;  // vtable slot 16
private:
    void setUpdateSize(bool v);
    bool isUpdateSize() const;
    void setEnabledScissor(bool v);
    bool isEnabledScissor() const;
    void calcScissorMask(MtRect& rect) const;
private:
    u32 mEnableScissor : 1;  // offset: 0xe0
    u32 mUpdateSize : 1;  // offset: 0xe0
    u32 mEnabledScissor : 1;  // offset: 0xe0
    u32 : 29;
    MtSize mSize;  // offset: 0xe8
    MtRect mScissorRect;  // offset: 0xf0
    MtRect mParentScissorRect;  // offset: 0x100
public:
    static MyDTI DTI;
};

class cGUIInstAnimation : public cGUIInstNull
{
    friend class cGUIInstAnimVariable;
    friend class uGUIBase;
    friend class uGUIBazaarHistory;
    friend class uGUIClanStatusBase;
    friend class uGUIGauge;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstAnimation();
    virtual ~cGUIInstAnimation();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createEventProperty(MtPropertyList& s);  // vtable slot 7
    virtual void init();  // vtable slot 8
    virtual void clear();  // vtable slot 9
    void setMaskType(u32 v);
    u32 getMaskType() const;
    void setSpeed(f32 speed);
    f32 getSpeed() const;
    void setFoundation(bool v);
    bool isFoundation() const;
    void setResourceId(u32 id);
    u32 getResourceId() const;
    rGUI* getAnimationResource() const;
    void setAnimationId(u32 id);
    u32 getAnimationId() const;
    static cGUIObjRoot* createAnimation(uGUI* pUnit, rGUI* pResource, u32 animationId, cGUIObject* * & pObjectTable, bool& IsAllocByPlacementNew);
    void setSequenceId(u32 id);
    u32 getSequenceId() const;
    void setSequenceFromName(MT_CTSTR pName);
    void setBillboard(u32 type);
    u32 getBillboard() const;
    virtual void resetCurrentFrame();  // vtable slot 24
    void setCurrentFrame(f32 frame, bool changeFixFrame);
    f32 getCurrentFrame() const;
    virtual bool isAnimationEnd() const;  // vtable slot 10
    void setStopFrame(f32);
    f32 getStopFrame() const;
    void gotoAndPlay(f32 frame, bool changeFixFrame);
    void gotoAndStop(f32 frame, bool changeFixFrame);
    void clearInvisibleMessage(bool visible);
    cGUIObjRoot* getRootObject() const;
    u32 getObjectNum() const;
    cGUIObject* getObjectFromId(u32 id) const;
    cGUIObject* getObjectFromIndex(u32 index) const;
    cGUIObject* getObjectFromName(MT_CTSTR name) const;
    f32 getObjectCurrentFrameFromId(u32) const;
    f32 getObjectCurrentFrameFromIndex(u32) const;
    f32 getObjectCurrentFrameFromName(MT_CTSTR) const;
    f32 getObjectCurrentFrame(cGUIObject*) const;
    u32 getHitObjectId(const MtVector3& pt, f32 ratio);
    u32 getFrameCount() const;
    virtual void setResolutionAdjust(u32 type);  // vtable slot 22
    bool isHitObject(cGUIObject* pObject, const MtVector3& pt, f32 ratio) const;
    bool isHitObject(u32, const MtVector3&, f32) const;
    bool isHitObject3D(cGUIObject* pObject, const MtVector3& pt, sCamera::VIEWPORT_NO viewNo, f32 ratio) const;
    bool isHitObject3D(u32, const MtVector3&, sCamera::VIEWPORT_NO, f32) const;
    bool isDeleteGUIObject() const;
    void setDeleteGUIObject(bool IsDelete);
    bool isDeleteObjectBuffer() const;
    void setDeleteObjectBuffer(bool IsDelete);
    u32 getInsideAllocateSize() const;
protected:
    virtual void play(f32 delta);  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    void drawFinaly(nGUI::Draw& drawObj);
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    virtual void invisible();  // vtable slot 17
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const;  // vtable slot 16
    virtual MtAABB calcBoundingBox(const MtMatrix* pInvViewMat) const;  // vtable slot 18
    virtual void setParentResolutionAdjust(u32 type);  // vtable slot 23
private:
    void setCurrentFrame(cGUIObject* pObject, f32 frame, bool changeFixFrame);
    void clearInvisibleMessage(cGUIObject* pObject, bool visible);
private:
    f32 mCurrentFrame;  // offset: 0xe0
    f32 mStopFrame;  // offset: 0xe4
    u32 mMaskType : 4;  // offset: 0xe8
    u32 mBillboard : 4;  // offset: 0xe8
    u32 mFoundation : 1;  // offset: 0xe8
    u32 mDeleteGUIObject : 1;  // offset: 0xe8
    u32 mDelete_pObjectBuffer : 1;  // offset: 0xe8
    u32 padding : 21;  // offset: 0xe8
    f32 mSpeed;  // offset: 0xec
    u32 mResourceId;  // offset: 0xf0
    u32 mAnimationId;  // offset: 0xf4
    cGUIObject* * mpObject;  // offset: 0xf8
    cGUIObjRoot* mpObjRoot;  // offset: 0x100
public:
    static MyDTI DTI;
};

class cGUIInstAnimVariable : public cGUIInstAnimation
{
    friend class cGUIInstAnimControl;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstAnimVariable();
    virtual ~cGUIInstAnimVariable();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void init();  // vtable slot 8
    virtual void setVariableId(u32 id);  // vtable slot 25
    u32 getVariableId() const;
    virtual bool isAnimationEnd() const;  // vtable slot 10
protected:
    cGUIVariable* getVariable() const;
private:
    virtual void play(f32 delta);  // vtable slot 11
private:
    u32 mVariableId;  // offset: 0x108
    cGUIVariable* mpVariable;  // offset: 0x110
public:
    static MyDTI DTI;
};

class cGUIInstAnimControl : public cGUIInstAnimVariable
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstAnimControl();
    virtual ~cGUIInstAnimControl();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void init();  // vtable slot 8
    bool isSectionEnd() const;
    bool isLoopSection() const;
    virtual bool isAnimationEnd() const;  // vtable slot 10
    virtual void restart();  // vtable slot 26
    virtual void resetCurrentFrame();  // vtable slot 24
protected:
    virtual void play(f32 delta);  // vtable slot 11
private:
    void setUseSequence(bool v);
    bool isUseSequence() const;
    void playSection(f32 delta);
    void playSequence(f32 delta);
    nGUI::ANIM_SECTION* searchSection(s32 value) const;
    virtual void setExtendData(void* pData);  // vtable slot 20
    virtual void copyExtendData(cGUIInstance* pInstance);  // vtable slot 21
private:
    u32 mAnimSectionNum;  // offset: 0x118
    s32 mNowValue;  // offset: 0x11c
    f32 mSectionCurrentFrame;  // offset: 0x120
    bool mUseSequence;  // offset: 0x124
    nGUI::ANIM_SECTION* mpAnimSection;  // offset: 0x128
    nGUI::ANIM_SECTION* mpNowAnimSection;  // offset: 0x130
public:
    static MyDTI DTI;
};

inline u32 cGUIInstAnimVariable::getVariableId() const {
    return this->mVariableId;
}

inline void cGUIInstAnimation::setMaskType(u32 v) {
    this->mMaskType = v;
}

inline u32 cGUIInstAnimation::getMaskType() const {
    return this->mMaskType;
}

inline void cGUIInstAnimation::setSpeed(f32 speed) {
    this->mSpeed = speed;
}

inline f32 cGUIInstAnimation::getSpeed() const {
    return this->mSpeed;
}

inline void cGUIInstAnimation::setFoundation(bool v) {
    this->mFoundation = v;
}

inline bool cGUIInstAnimation::isFoundation() const {
    return this->mFoundation;
}

inline u32 cGUIInstAnimation::getResourceId() const {
    return this->mResourceId;
}

inline u32 cGUIInstAnimation::getAnimationId() const {
    return this->mAnimationId;
}

inline u32 cGUIInstAnimation::getBillboard() const {
    return this->mBillboard;
}

inline f32 cGUIInstAnimation::getCurrentFrame() const {
    return this->mCurrentFrame;
}

inline cGUIObjRoot* cGUIInstAnimation::getRootObject() const {
    return this->mpObjRoot;
}

inline void cGUIInstNull::setDrawPass(u32 pass) {
    this->mDrawPass = pass;
}

inline u32 cGUIInstNull::getDrawPass() const {
    return this->mDrawPass;
}

inline void cGUIInstNull::setDepthState(u32 state) {
    this->mDepthState = state;
}

inline u32 cGUIInstNull::getDepthState() const {
    return this->mDepthState;
}

inline u32 cGUIInstNull::getAlignment() const {
    return this->mAlignment;
}

inline u32 cGUIInstNull::getColorControl() const {
    return this->mColorControl;
}

inline u32 cGUIInstNull::getResolutionAdjust() const {
    return this->mResolutionAdjust;
}

inline bool cGUIInstNull::isReferencePosition() const {
    return this->mReferencePosition;
}

inline bool cGUIInstNull::isReferenceRotation() const {
    return this->mReferenceRotation;
}

inline u32 cGUIInstNull::getReferenceScaleX() const {
    return this->mReferenceScaleX;
}

inline u32 cGUIInstNull::getReferenceScaleY() const {
    return this->mReferenceScaleY;
}

inline u32 cGUIInstNull::getReferenceScaleZ() const {
    return this->mReferenceScaleZ;
}

inline f32 cGUIInstNull::getPositionX() const {
    return this->mPosition.x;
}

inline f32 cGUIInstNull::getPositionY() const {
    return this->mPosition.y;
}

inline f32 cGUIInstNull::getPositionZ() const {
    return this->mPosition.z;
}

inline f32 cGUIInstNull::getScaleX() const {
    return this->mScale.x;
}

inline f32 cGUIInstNull::getScaleY() const {
    return this->mScale.y;
}

inline f32 cGUIInstNull::getScaleZ() const {
    return this->mScale.z;
}

inline f32 cGUIInstNull::getRotationX() const {
    return this->mRotation.x * 57.295776f;
}

inline f32 cGUIInstNull::getRotationY() const {
    return this->mRotation.y * 57.295776f;
}

inline f32 cGUIInstNull::getRotationZ() const {
    return this->mRotation.z * 57.295776f;
}

inline MtVector4 cGUIInstNull::getColorScale() const {
    return this->mColorScale;
}

inline void cGUIInstNull::setSaturation(f32 v) {
    this->mColorScale.w = v;
}

inline f32 cGUIInstNull::getSaturation() const {
    return this->mColorScale.w;
}

inline void* cGUIInstRoot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtSize cGUIInstScissorMask::getSize() const {
    return this->mSize;
}

inline void* cGUIInstance::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cGUIInstance::getPriority() const {
    return this->mPriority;
}

inline u32 cGUIInstance::getDuplicateId() const {
    return this->mDuplicateId;
}

inline void cGUIInstance::setPlay(bool e) {
    this->mAttr = !e ? (this->mAttr & 0xFFFFFFFDu) : (this->mAttr | 2u);
}

inline void cGUIInstance::setMouseReaction(bool e) {
    this->mAttr = !e ? (this->mAttr & 0xFFFFFFFBu) : (this->mAttr | 4u);
}

inline cGUIInstance* cGUIInstance::getChild() const {
    return this->mpChild;
}

inline cGUIInstance* cGUIInstance::getNext() const {
    return this->mpNext;
}

inline cGUIInstance* cGUIInstance::getParent() const {
    return this->mpParent;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cGUIObject.h"

inline cGUIObject* cGUIInstAnimation::getObjectFromId(u32 id) const {
    return this->mpObjRoot != nullptr ? this->mpObjRoot->getObjectFromId(id) : nullptr;
}

inline bool cGUIInstAnimation::isDeleteGUIObject() const {
    return mDeleteGUIObject;
}

inline bool cGUIInstAnimation::isDeleteObjectBuffer() const {
    return mDelete_pObjectBuffer;
}

inline void cGUIInstAnimation::setDeleteGUIObject(bool IsDelete) {
    mDeleteGUIObject = IsDelete;
}

inline void cGUIInstAnimation::setDeleteObjectBuffer(bool IsDelete) {
    mDelete_pObjectBuffer = IsDelete;
}

inline u32 cGUIInstNull::getParentResolutionAdjust() const {
    return mParentResolutionAdjust;
}

inline const MtVector4& cGUIInstNull::getPosition() const {
    return mPosition;
}

inline u32 cGUIInstNull::getValidResolutionAdjust() const {
    return mResolutionAdjust != 0 ? mResolutionAdjust : mParentResolutionAdjust;
}

inline MtAllocator* cGUIInstance::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline const MtMatrix& cGUIInstance::getMatrix() const {
    return mMat;
}

inline rGUI* cGUIInstance::getResource() const {
    // unproven
    return mpResource;
}

inline uGUI* cGUIInstance::getUnit() const {
    return mpUnit;
}

inline bool cGUIInstance::is3D() const {
    return (mAttr & ATTR_3D) != 0;
}

inline bool cGUIInstance::isExecute() const {
    // unproven
    return (mAttr & ATTR_EXECUTE) != 0;
}

inline bool cGUIInstance::isExecuteMsg() const {
    return (mAttr & ATTR_EXECUTE_MSG) != 0;
}

inline bool cGUIInstance::isExecutePlay() const {
    return (mAttr & ATTR_EXECUTE_PLAY) == ATTR_EXECUTE_PLAY;
}

inline bool cGUIInstance::isUpdateMatrix() const {
    return (mAttr & ATTR_UPDATE_MATRIX) != 0;
}

__attribute__((used)) inline bool cGUIInstance::isVisible() const {
    return (mAttr & ATTR_VISIBLE) != 0;
}

inline void* cGUIInstance::memAlloc(u32 size) {
    return getAllocator()->memAlloc(size, 16);
}

inline void cGUIInstance::memFree(void* p_addr) {
    getAllocator()->memFree(p_addr);
}

inline void cGUIInstance::setExecuteMsg(bool v) {
    if (v) {
        mAttr |= ATTR_EXECUTE_MSG;
    } else {
        mAttr &= ~ATTR_EXECUTE_MSG;
    }
}

inline void cGUIInstance::setUpdateMatrix(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_MATRIX;
    } else {
        mAttr &= ~ATTR_UPDATE_MATRIX;
    }
}

inline void cGUIInstance::setUpdateMatrixOld(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_MATRIX_OLD;
    } else {
        mAttr &= ~ATTR_UPDATE_MATRIX_OLD;
    }
}

inline void cGUIInstance::setUpdateParentMatrix(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_PARENT_MATRIX;
    } else {
        mAttr &= ~ATTR_UPDATE_PARENT_MATRIX;
    }
}

inline void* cGUIInstAnimControl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIInstAnimControl::DTI)->memAlloc(sz, align, ::cGUIInstAnimControl::DTI.::MtDTI::mID);
}

inline void* cGUIInstAnimVariable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIInstAnimVariable::DTI)->memAlloc(sz, align, ::cGUIInstAnimVariable::DTI.::MtDTI::mID);
}

inline void* cGUIInstAnimation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIInstAnimation::DTI)->memAlloc(sz, align, ::cGUIInstAnimation::DTI.::MtDTI::mID);
}

inline void* cGUIInstNull::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIInstNull::DTI)->memAlloc(sz, align, ::cGUIInstNull::DTI.::MtDTI::mID);
}

inline void cGUIInstNull::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstNull::DTI)->memFree(p_addr);
}

inline void cGUIInstRoot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstRoot::DTI)->memFree(p_addr);
}

inline void* cGUIInstScissorMask::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIInstScissorMask::DTI)->memAlloc(sz, align, ::cGUIInstScissorMask::DTI.::MtDTI::mID);
}

inline void cGUIInstScissorMask::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstScissorMask::DTI)->memFree(p_addr);
}

inline void cGUIInstance::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstance::DTI)->memFree(p_addr);
}
