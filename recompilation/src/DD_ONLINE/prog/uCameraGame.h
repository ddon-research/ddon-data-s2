#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCamInterporate.h"
#include "../../generated/shared/nCameraGame.h"
#include "nDDOUtility.h"
#include "../../XFramework/sCamera.h"
#include "uCameraBase.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtHermiteCurve;
class MtMatrix;
class MtObject;
class MtPropertyList;
class MtString;
class MtVector3;
class cCamExParamNml;
class cCamImpAnim;
class cCamImpAnimTar;
class cCamImpLock;
class cCamImpMot;
class cCamImpMotTar;
class cCamImpNml;
class cCamImpPhoto;
class cCamImpTemplate;
class cCamImpTps;
class cCamInterAll;
class cCamInterporateAng3Time;
class cCamInterporateRange;
class cCamInterporateRangeAng;
class cCamInterporateRangeF32;
class cCamInterporateVec3;
class cJob06IceSpearChargeShotSpear;
class cJob06IceSpearShotSpearPre;
class cJob10Custom05Fire;
class cJob10Custom05FireAir;
class cJob10Custom05FireAirPre;
class cJob10Custom05FirePre;
class rCameraParamList;
class sCameraExt;
class uBaseModel;
class uCamera;
class uCoord;
class uDDOModel;
class uDOFFilter;
class uMotionBlurFilter;

// Declarations
class cCamExParam;
class cCamExParamSdr;
class cCamExParamTarget;
class cCamImpBase;
class cCamImpSdr;
class cCamImpTarget;
class cCamInterPreset;
namespace nCameraGame { class cTemplateParam; }
class uCameraGame;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using cCamInterporateF32 = cCamInterporate<float>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;
using uintptr = __uintptr_t;

class cCamInterPreset
{
    friend class uCameraGame;
public:
    enum FRAME_TYPE
    {
        FRAME_NORMAL = 0,
        FRAME_CAMERA_DIST_SPEED = 1,
        FRAME_TARGET_DIST_SPEED = 2,
    };
    enum INTER_TYPE
    {
        INTER_TYPE_PL_LINER = 0,
        INTER_TYPE_PL_ROTATE = 1,
        INTER_TYPE_WORLD_LINER = 2,
        INTER_TYPE_WORLD_ROTATE = 3,
    };
public:
    cCamInterPreset();
    ~cCamInterPreset();
    bool isEnd() const;
    f32 getInterRate() const;
    void end();
    cCamInterPreset& operator=(const cCamInterPreset& r);
    void copy(const cCamInterPreset* pParam);
    void initialize(const MtVector3& cameraPos, const MtVector3& targetPos, f32 roll, f32 fov, const MtVector3& playerPos, const MtHermiteCurve& curve, f32 time, INTER_TYPE type, FRAME_TYPE fType);
    void interporate(MtVector3& cameraPos, MtVector3& targetPos, f32& roll, f32& fov, const MtVector3& playerPos, f32 time);
    void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);
private:
    FRAME_TYPE mFType;  // offset: 0x0
    u32 mInitializeCnt;  // offset: 0x4
    f32 mTimer;  // offset: 0x8
    f32 mTimeMax;  // offset: 0xc
    MtVector3 mInitTargetOffset;  // offset: 0x10
    f32 mInitAngX;  // offset: 0x20
    f32 mInitAngY;  // offset: 0x24
    f32 mInitDist;  // offset: 0x28
    f32 mInitFov;  // offset: 0x2c
    f32 mInitRoll;  // offset: 0x30
    MtVector3 mInitCameraPos;  // offset: 0x40
    MtVector3 mInitTargetPos;  // offset: 0x50
    MtHermiteCurve mInterCurve;  // offset: 0x60
    INTER_TYPE mInterType;  // offset: 0xa0
};

namespace nCameraGame {
    class cTemplateParam : public ::MtObject
    {
    public:
        enum UNIT_TYPE
        {
            UNIT_TYPE_NPC = 0,
            UNIT_TYPE_EM = 1,
            UNIT_TYPE_OM = 2,
        };
        enum
        {
            CH_NONE = 0,
            CH_TIME = 1,
            CH_ANIM_END = 2,
            CH_NEXT = 4,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cTemplateParam();
        virtual ~cTemplateParam() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const uCoord* getTempTargetA() const;
        const uCoord* getTempTargetB() const;
    private:
        const uCoord* getTempTarget(UNIT_TYPE type, u32 group, u32 id) const;
    public:
        u32 mIndex;  // offset: 0x8
        u32 mChFlag;  // offset: 0xc
        f32 mFrame;  // offset: 0x10
        nCameraGame::TEMP_TYPE mTargetTypeA;  // offset: 0x14
        MtMatrix mOffsetA;  // offset: 0x20
        UNIT_TYPE mUnitTypeA;  // offset: 0x60
        s32 mTargetJoint_A;  // offset: 0x64
        u32 mTargetGroup_A;  // offset: 0x68
        u32 mTargetID_A;  // offset: 0x6c
        nCameraGame::TEMP_TYPE mTargetTypeB;  // offset: 0x70
        MtMatrix mOffsetB;  // offset: 0x80
        UNIT_TYPE mUnitTypeB;  // offset: 0xc0
        s32 mTargetJoint_B;  // offset: 0xc4
        u32 mTargetGroup_B;  // offset: 0xc8
        u32 mTargetID_B;  // offset: 0xcc
        f32 mAnimSpeed;  // offset: 0xd0
        f32 mAnimStartFrame;  // offset: 0xd4
        f32 mAnimDistScale;  // offset: 0xd8
        bool mIsUseCustomInter;  // offset: 0xdc
        cCamInterPreset::INTER_TYPE mInterType;  // offset: 0xe0
        cCamInterPreset::FRAME_TYPE mInterFrameType;  // offset: 0xe4
        f32 mInterFrame;  // offset: 0xe8
        MtHermiteCurve mInterCurve;  // offset: 0xec
        static MyDTI DTI;
    };
}  // namespace nCameraGame

class uCameraGame : public uCameraBase
{
    friend class cCamImpAnim;
    friend class cCamImpAnimTar;
    friend class cCamImpBase;
    friend class cCamImpLock;
    friend class cCamImpMot;
    friend class cCamImpMotTar;
    friend class cCamImpNml;
    friend class cCamImpPhoto;
    friend class cCamImpTemplate;
    friend class cCamImpTps;
    friend class cJob06IceSpearChargeShotSpear;
    friend class cJob06IceSpearShotSpearPre;
    friend class cJob10Custom05Fire;
    friend class cJob10Custom05FireAir;
    friend class cJob10Custom05FireAirPre;
    friend class cJob10Custom05FirePre;
    friend class sCameraExt;
public:
    enum FOV_TYPE
    {
        FOV_V = 0,
        FOV_H = 1,
    };
    enum CHANGE_MODE
    {
        CHANGE_LINER = 0,
        CHANGE_ROT = 1,
    };
    enum
    {
        PRESET_NONE = 0,
        PRESET_0 = 1,
        PRESET_1 = 2,
        PRESET_2 = 3,
        DEF_CAM_NUM = 4,
    };
public:
    class MyDTI;
    struct stReqHistory;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stReqHistory
    {
    public:
        stReqHistory();
    public:
        uintptr thisid;  // offset: 0x0
        f32 frame;  // offset: 0x8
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
    uCameraGame();
    virtual ~uCameraGame();
    virtual void init();  // vtable slot 27
    virtual void update(const f32 deltaTime, const f32 deltaSec);  // vtable slot 28
    virtual void updatePtr();  // vtable slot 17
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void kill();  // vtable slot 16
    uCameraGame& operator=(const uCameraGame&);
    void copy(const uCameraGame* pParam);
    const cCamImpBase* getCamImp() const;
    bool isStageCamera(u32 no) const;
    bool isCmnCamera(u32 no) const;
    bool isEventCamera(u32 no) const;
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual MtMatrix getViewMat();  // vtable slot 25
    virtual MtMatrix getProjMat();  // vtable slot 26
    bool requestExCamera(const cCamExParam* pParam, const uDDOModel* pResourceOwner, const uDDOModel* pOwner, bool isForceSet);
    bool canChangeExCamera(const cCamExParam* pParam, const uDDOModel* pOwner) const;
    void setInter(f32 frame, CHANGE_MODE mode, f32 startSpring);
    void setInter(uCamera* pCamera, f32 frame, CHANGE_MODE mode, f32 startSpring);
    bool isInter() const;
    f32 getInterRate() const;
    void setInterporate(const MtHermiteCurve& curve, f32 frame, cCamInterPreset::INTER_TYPE type, cCamInterPreset::FRAME_TYPE fType);
    void endInterporate();
    bool isActEnd() const;
    bool isAnmEnd() const;
    s32 getCut() const;
    void requestReset();
    void setNoCtrl();
    void forceAdjust();
    void addPhotoFov(f32 fov);
    void addPhotoOffsetX(f32 offsetX);
    void addPhotoHeight(f32 height);
    f32 getPhotoFov() const;
    f32 getPhotoOffsetX() const;
    f32 getPhotoHeight() const;
    void resetPhotoParam();
    bool finalPhotoMode();
    void setCamLength(f32 len);
    f32 getCamLength() const;
    void setPushVec(const MtVector3& vec);
    MtVector3 getPushVec() const;
    bool isUseOldAdjustFlag() const;
    u32 getOldAdjustFlag() const;
    s32 getOldAdjustType() const;
    f32 getOldAdjustHeight() const;
    void initDOFFilterParam();
    void setDOFFilterParam(f32 Near, f32 NearBlurLimit);
    void setDOFFilterNear(f32 val);
    void setDOFFilterNearBlurLimit(f32 nearBlurLimit);
    void setDOFFilterFarBlurLimit(f32 farBlurLimit);
    void setDOFFilterFar(f32 val);
    void setDOFFilterFocal(f32 focal);
    void setDOFFilterGradateColor(const MtVector3& col);
    void resetDOFFilterParam();
    void createMotionBlurFilter();
    void killMotionBlurFilter();
    const cCamExParam* getCamExParam() const;
protected:
    void resetPos();
public:
    void setCameraPreset(s32 no);
    void camCtrl(bool isRStick);
    void initInterParam(f32 camSpring, f32 tarSpring);
    void initInterSpring(f32 camSpring, f32 tarSpring);
    void exeInterporate();
    void behindPlayer(f32& angX, f32& angY);
    void lookTarget(f32& angX, f32& angY);
    void dodgeScroll();
    f32 getCameraWorkRate() const;
    nCameraGame::CAMERA_TYPE getCamType() const;
    void setCamType(u32);
    nCameraGame::TARGET_TYPE getCameraTargetType() const;
    u32 getPresetNo() const;
    const uDDOModel* getCameraReqOwner() const;
    const MtVector3& getCameraPosOld() const;
    const MtVector3& getTargetPosOld() const;
    const MtVector3& getIdealPosCam() const;
    const MtVector3& getIdealPosTar() const;
    const MtVector3& getIdealPosCamOld() const;
    const MtVector3& getIdealPosTarOld() const;
    f32 getRotationSpeed() const;
    f32 getAngX() const;
    void setAngX(f32 ang);
    f32 getAngY() const;
    void setAngY(f32 ang);
    bool isCtrlX() const;
    bool isCtrlY() const;
    f32 getCtrlXValue() const;
    f32 getCtrlYValue() const;
    void setMovCam();
    bool isMovCam() const;
    bool isCancelCamRevise() const;
    void setCancelCamRevise(bool flag);
    bool isAngInterEnd();
    bool isPresetInterEnd();
    void setRotSpeedSclX(f32 x);
    void setRotSpeedSclY(f32 y);
    f32 getRotSpeedSclX() const;
    f32 getRotSpeedSclY() const;
    bool isCtrlRevX() const;
    bool isCtrlRevY() const;
    f32 getObjPushDist() const;
    nCameraGame::CAMERA_TYPE getOldCameraType() const;
    void setOldCameraType(nCameraGame::CAMERA_TYPE type);
    bool isPlTarCamOldCamera() const;
    void setIsPlTarCamOldCamera(bool b);
    void setTemplateParam(const nCameraGame::cTemplateParam* pParam);
    const nCameraGame::cTemplateParam* getTemplateParam();
    void lookAtTarget(const MtVector3& pos, f32 offsetH, f32 offsetV, f32 marginH, f32 marginV);
    void setSleep(bool);
    bool isSleep();
    void setFallinstantdeathOld(bool flag);
    bool isFallinstantdeathOld();
    void setInvalidPresetInter();
private:
    void callbackCameraImpFinal(cCamImpBase* pImp);
    void updateChangeCamera();
private:
    nDDOUtility::cArray<stReqHistory, 20> mReqHistory;  // offset: 0xa90
    sCamera::VIEWPORT_NO mViewportNo;  // offset: 0xbd0
    const uDDOModel* mpCameraReqOwner;  // offset: 0xbd8
    cCamImpBase* mpImple;  // offset: 0xbe0
    cCamImpNml* mpImpNml;  // offset: 0xbe8
    cCamExParamNml* mpParamNml;  // offset: 0xbf0
    const cCamExParam* mpRequestParam;  // offset: 0xbf8
    const uDDOModel* mpRequestOwner;  // offset: 0xc00
    const uDDOModel* mpRequestResourceOwner;  // offset: 0xc08
    cCamImpBase* mpImpEx;  // offset: 0xc10
    nCameraGame::CAMERA_TYPE mOldCameraType;  // offset: 0xc18
    bool mIsPlTarCamOldCamera;  // offset: 0xc1c
    s32 mId;  // offset: 0xc20
    u32 mPresetNo;  // offset: 0xc24
    FOV_TYPE mFovType;  // offset: 0xc28
    MtVector3 mCameraPosOld;  // offset: 0xc30
    MtVector3 mTargetPosOld;  // offset: 0xc40
    f32 mAngX;  // offset: 0xc50
    f32 mAngY;  // offset: 0xc54
    MtVector3 mMargin;  // offset: 0xc60
    bool mIsRevX;  // offset: 0xc70
    bool mIsRevY;  // offset: 0xc71
    f32 mRotSpeed;  // offset: 0xc74
    f32 mRotSpeedSclX;  // offset: 0xc78
    f32 mRotSpeedSclY;  // offset: 0xc7c
    bool mIsCtrlX;  // offset: 0xc80
    bool mIsCtrlY;  // offset: 0xc81
    bool mIsMoveCam;  // offset: 0xc82
    f32 mCtrlXValue;  // offset: 0xc84
    f32 mCtrlYValue;  // offset: 0xc88
    bool mIsFallinstantdeathOld;  // offset: 0xc8c
    bool mIsCancelCamRevise;  // offset: 0xc8d
    MtVector3 mIdealPosCam;  // offset: 0xc90
    MtVector3 mIdealPosTar;  // offset: 0xca0
    MtVector3 mIdealPosCamOld;  // offset: 0xcb0
    MtVector3 mIdealPosTarOld;  // offset: 0xcc0
    cCamInterporateVec3 mPushVecInter;  // offset: 0xcd0
    CHANGE_MODE mChMode;  // offset: 0xd10
    cCamInterAll mChInter;  // offset: 0xd20
    cCamInterPreset mInterPreset;  // offset: 0xe60
    cCamInterporateAng3Time mInterAng;  // offset: 0xf10
    f32 mResetAngX;  // offset: 0xf70
    f32 mResetAngY;  // offset: 0xf74
    cCamInterporateAng3Time mInterCamAng;  // offset: 0xf80
    cCamInterporateF32 mInterCamDist;  // offset: 0xfe0
    cCamInterporateRange mInterRange;  // offset: 0x1000
    MtVector3 mLastPlPos;  // offset: 0x1040
    bool mIsNoCtrlReq;  // offset: 0x1050
    bool mIsResetReq;  // offset: 0x1051
    bool mIsUseOldAdjustFlag;  // offset: 0x1052
    u32 mOldAdjustFlag;  // offset: 0x1054
    s32 mOldAdjustType;  // offset: 0x1058
    f32 mOldAdjustHeight;  // offset: 0x105c
    f32 mCamLength;  // offset: 0x1060
    cCamInterporateF32 mObjPushDistInter;  // offset: 0x1068
    const nCameraGame::cTemplateParam* mpTemplateParam;  // offset: 0x1080
    bool mInvalidPresetInter;  // offset: 0x1088
    bool mbSleep;  // offset: 0x1089
    uDOFFilter* mpDOFFilter;  // offset: 0x1090
    f32 mDOFFiltterNearBlurLimit;  // offset: 0x1098
    f32 mDOFFiltterFarBlurLimit;  // offset: 0x109c
    f32 mDOFFiltterNear;  // offset: 0x10a0
    f32 mDOFFiltterFar;  // offset: 0x10a4
    f32 mDOFFiltterFocal;  // offset: 0x10a8
    MtVector3 mDOFFiltterGradateColor;  // offset: 0x10b0
    uMotionBlurFilter* mpMotionBlurFilter;  // offset: 0x10c0
    f32 mPhotoAddFov;  // offset: 0x10c8
    f32 mPhotoAddOffsetX;  // offset: 0x10cc
    f32 mPhotoAddHeight;  // offset: 0x10d0
    f32 mChangeCameraTimer;  // offset: 0x10d4
    u8 mStatusChangeCamera;  // offset: 0x10d8
public:
    static MyDTI DTI;
private:
    static const u32 REQ_HISTORY_NUM = 20;
    static const u32 REQ_HISTORY_NO_GROUP = 5;
};

class cCamExParam : public MtObject
{
public:
    enum SCR_ADJST_TYPE
    {
        SCR_ADJUST_NORMAL = 0,
        SCR_ADJUST_T2C = 1,
        SCR_ADJUST_CAUGHT = 2,
    };
    enum KEEP_ANGLE_TYPE
    {
        KEEP_ANGLE_NOW_CAM = 0,
        KEEP_ANGLE_PL2LOOK = 1,
        KEEP_ANGLE_PL2POS = 2,
        KEEP_ANGLE_RESET = 3,
        KEEP_ANGLE_RESET_X = 4,
    };
    enum
    {
        SYS_NONE = 0,
        SYS_OWNER_WORK_RATE = 2,
        SYS_RELATION_POS = 4,
        SYS_NO_ADJUST_END_INTER = 16,
        SYS_USE_JOINT_OFFSET = 128,
    };
    enum
    {
        CONDITION_PL_DIST = 1,
        CONDITION_PL_RAY = 2,
        CONDITION_CAM_DIST = 4,
        CONDITION_CAM_RAY = 8,
    };
    enum
    {
        DOF_NEAR_BLUR_LIMIT = 1,
        DOF_NEAR = 2,
        DOF_FAR = 4,
        DOF_FOCAL = 8,
        DOF_GRADATE_COLOR = 16,
        DOF_FAR_BLUR_LIMIT = 32,
    };
    enum
    {
        SCR_ADJUST_NML = 1,
        SCR_ADJUST_EX_0 = 2,
        SCR_ADJUST_HEIGHT_TAR = 4,
        SCR_ADJUST_WATER = 8,
    };
    enum
    {
        CO_NONE = 0,
        CO_CANT_CTRL = 1,
    };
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
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void createPropertyCommon(MtPropertyList& s);
    void createPropertyCameraTarget(MtPropertyList& s);
    void createPropertyCoord(MtPropertyList& s);
    void createPropertyInterporate(MtPropertyList& s);
    void createPropertyCtrl(MtPropertyList& s);
    void createPropertyChangeInterporate(MtPropertyList& s);
    void createPropertyAdjust(MtPropertyList& s);
    void createPropertyEx(MtPropertyList& s);
    cCamExParam();
    virtual ~cCamExParam();
    virtual cCamImpBase* createCamImpInstance(uCameraGame*) const = 0;  // vtable slot 6
    virtual cCamExParam* createParamInstanceFromType();  // vtable slot 7
    cCamExParam& operator=(const cCamExParam&);
    virtual void copy(const cCamExParam* pParam);  // vtable slot 8
public:
    nCameraGame::CAMERA_TYPE mType;  // offset: 0x8
    MtString mComment;  // offset: 0x10
    u16 mRelVer;  // offset: 0x18
    s32 mPriority;  // offset: 0x1c
    u32 mConditionFlag;  // offset: 0x20
    f32 mConditionPlDist;  // offset: 0x24
    f32 mConditionCamDist;  // offset: 0x28
    s32 mQuakeNo;  // offset: 0x2c
    bool mIsWaitCameraEnd;  // offset: 0x30
    f32 mEnableFrame;  // offset: 0x34
    f32 mCantReqFrame;  // offset: 0x38
    s32 mRequestGroup;  // offset: 0x3c
    u32 mCantReqGroupBit;  // offset: 0x40
    f32 mCangReqFrameGroup;  // offset: 0x44
    nCameraGame::TARGET_TYPE mCameraTarget;  // offset: 0x48
    u32 mGroup;  // offset: 0x4c
    u32 mId;  // offset: 0x50
    s32 mTargetJoint;  // offset: 0x54
    f32 mDistance;  // offset: 0x58
    f32 mHeight;  // offset: 0x5c
    f32 mOffsetX;  // offset: 0x60
    f32 mOffsetZ;  // offset: 0x64
    f32 mFov;  // offset: 0x68
    f32 mRoll;  // offset: 0x6c
    u32 mCtrlOption;  // offset: 0x70
    f32 mAngLimitXMin;  // offset: 0x74
    f32 mAngLimitXMax;  // offset: 0x78
    MtHermiteCurve mCtrlCurve;  // offset: 0x7c
    f32 mInterCamRate;  // offset: 0xbc
    MtVector3 mMargin;  // offset: 0xc0
    f32 mMarginAdjPow;  // offset: 0xd0
    cCamInterPreset::INTER_TYPE mStartInterType;  // offset: 0xd4
    cCamInterPreset::FRAME_TYPE mStartFrameType;  // offset: 0xd8
    f32 mStartInterFrame;  // offset: 0xdc
    MtHermiteCurve mStartInterCurve;  // offset: 0xe0
    cCamInterPreset::INTER_TYPE mEndInterType;  // offset: 0x120
    cCamInterPreset::FRAME_TYPE mEndFrameType;  // offset: 0x124
    MtHermiteCurve mEndInterCurve;  // offset: 0x128
    f32 mEndInterFrame;  // offset: 0x168
    u32 mDofFilterFlag;  // offset: 0x16c
    f32 mDOFFilterNearBlurLimit;  // offset: 0x170
    f32 mDOFFilterFarBlurLimit;  // offset: 0x174
    f32 mDOFFilterNear;  // offset: 0x178
    f32 mDOFFilterFar;  // offset: 0x17c
    f32 mDOFFilterFocal;  // offset: 0x180
    MtVector3 mDOFFilterGradateColor;  // offset: 0x190
    rCameraParamList* mprCameraParamList;  // offset: 0x1a0
    u32 mCameraParamListIndex;  // offset: 0x1a8
    SCR_ADJST_TYPE mScrAdjustType;  // offset: 0x1ac
    u32 mScrAdjustFlag;  // offset: 0x1b0
    f32 mScrAdjustHeight;  // offset: 0x1b4
    bool mIsKeepAngle;  // offset: 0x1b8
    KEEP_ANGLE_TYPE mKeepAngleType;  // offset: 0x1bc
    MtVector3 mKeepTargetPos;  // offset: 0x1c0
    u32 mSysFlag;  // offset: 0x1d0
    static MyDTI DTI;
};

class cCamExParamSdr : public cCamExParam
{
public:
    class MyDTI;
    class cSdrParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSdrParam : public MtObject
    {
    public:
        enum
        {
            CH_NONE = 0,
            CH_TIME = 1,
            CH_ANIM_END = 2,
            CH_NEXT = 4,
        };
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
        cSdrParam();
        virtual ~cSdrParam() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        u32 mChFlag;  // offset: 0x8
        u32 mIndex;  // offset: 0xc
        f32 mFrame;  // offset: 0x10
        static MyDTI DTI;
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
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cCamExParamSdr();
    virtual ~cCamExParamSdr();
    virtual cCamImpBase* createCamImpInstance(uCameraGame* pCamera) const;  // vtable slot 6
    virtual void copy(const cCamExParam* pParam);  // vtable slot 8
    const cSdrParam* getSdrParam(u32 index) const;
    u32 getSdrParamNum() const;
public:
    MtArray mSdrParamArray;  // offset: 0x1d8
    static MyDTI DTI;
};

class cCamExParamTarget : public cCamExParam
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
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cCamExParamTarget();
    virtual ~cCamExParamTarget();
    virtual cCamImpBase* createCamImpInstance(uCameraGame* pCamera) const;  // vtable slot 6
    virtual void copy(const cCamExParam* pParam);  // vtable slot 8
public:
    MtVector3 mCameraOffset;  // offset: 0x1e0
    nCameraGame::TARGET_TYPE mTargetType;  // offset: 0x1f0
    u32 mTargetGroup;  // offset: 0x1f4
    u32 mTargetId;  // offset: 0x1f8
    s32 mTargetJoint;  // offset: 0x1fc
    MtVector3 mTargetOffset;  // offset: 0x200
    MtVector3 mTargetMargin;  // offset: 0x210
    f32 mMoveDirLookScale;  // offset: 0x220
    f32 mMoveDirLookRate;  // offset: 0x224
    u32 mOptionFlag;  // offset: 0x228
    static MyDTI DTI;
};

class cCamImpBase : public MtObject
{
    friend class cCamImpNml;
    friend class cCamImpPhoto;
    friend class cCamImpSdr;
    friend class uCameraGame;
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
    cCamImpBase();
    virtual ~cCamImpBase();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {}  // vtable slot 6
    void setParam(const cCamExParam* pParam);
    const cCamExParam* getParam() const;
    virtual nCameraGame::CAMERA_TYPE getType() const = 0;  // vtable slot 7
    void setUp(uCameraGame* pCam);
    void init(const uDDOModel* pOwner, MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY, bool isInterporate);
    void ctrl(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);
    void move(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);
    void interporate(MtVector3& cameraPos, MtVector3& targetPos);
    void adjust(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar);
    void final(bool isInterporate);
    void setEndInterporate(const cCamExParam* pParam);
    const uDDOModel* getOwner();
    void updatePtr();
    bool isActEnd() const;
    bool isAnmEnd() const;
    bool canFinish() const;
    bool isEndWithAnm() const;
    u32 getPriority() const;
    u32 getScrAdjustFlag() const;
    s32 getScrAdjustType() const;
    f32 getScrAdjustHeight() const;
    u32 getSysFlag() const;
    const uCoord* getCameraTarget() const;
    MtVector3 getCameraTargetPos() const;
    static const uBaseModel* getCameraTarget(const uCameraGame* pCam, const cCamExParam* pParam, nCameraGame::TARGET_TYPE type, u32 group, u32 id);
    static void calcTargetPos(uCameraGame* pCam, nCameraGame::TARGET_TYPE targetType, MtVector3& pos, const MtVector3& ofs, s32 joint, u32 group, u32 id, u32 sysFlag);
    virtual f32 adjustAddPlayerHeight(f32 addHeight);  // vtable slot 8
    f32 adjustAddPlayerDistance(f32 addHeight);
    s32 getCut() const;
protected:
    void cameraCtrl(bool isRStick);
    void initInterParam(f32 camSpring, f32 tarSpring);
    void initInterSpring(f32 camSpring, f32 tarSpring);
    void dodgeScroll();
    bool isWallAdjust() const;
    bool isKeepAngle() const;
    f32 getCameraWorkRate() const;
    bool checkCameraReset() const;
private:
    virtual void initSub(MtVector3&, MtVector3&, f32&, f32&) = 0;  // vtable slot 9
    virtual void ctrlSub(MtVector3&, MtVector3&, f32&, f32&) = 0;  // vtable slot 10
    virtual void moveSub(MtVector3&, MtVector3&, f32&, f32&) = 0;  // vtable slot 11
    virtual void interporateSub(MtVector3&, MtVector3&) = 0;  // vtable slot 12
    virtual void adjustSub(MtVector3&, MtVector3&, MtVector3&, MtVector3&) = 0;  // vtable slot 13
    virtual void finalSub() = 0;  // vtable slot 14
protected:
    uCameraGame* mpC;  // offset: 0x8
    const uDDOModel* mpOwner;  // offset: 0x10
    bool mIsActEnd;  // offset: 0x18
    bool mIsFinal;  // offset: 0x19
    bool mIsInterporate;  // offset: 0x1a
    bool mIsEndWithAnm;  // offset: 0x1b
private:
    const cCamExParam* mpParam;  // offset: 0x20
    bool mIsFinalEnd;  // offset: 0x28
    f32 mCameraFrame;  // offset: 0x2c
    bool mIsWallAdjust;  // offset: 0x30
    s32 mAdjustCnt;  // offset: 0x34
    u32 mPriority;  // offset: 0x38
    f32 mEndInterFrame;  // offset: 0x3c
    cCamInterPreset::INTER_TYPE mEndInterType;  // offset: 0x40
    cCamInterPreset::FRAME_TYPE mEndFrameType;  // offset: 0x44
    MtHermiteCurve mEndInterCurve;  // offset: 0x48
    s32 mQuakeNo;  // offset: 0x88
    u32 mSysFlag;  // offset: 0x8c
    u32 mDofFilterFlag;  // offset: 0x90
    s32 mScrAdjustType;  // offset: 0x94
    u32 mScrAdjustFlag;  // offset: 0x98
    f32 mScrAdjustHeight;  // offset: 0x9c
    bool mIsKeepAngle;  // offset: 0xa0
    u32 mKeepAngleType;  // offset: 0xa4
    nCameraGame::TARGET_TYPE mCameraTarget;  // offset: 0xa8
protected:
    s32 mCut;  // offset: 0xac
public:
    static MyDTI DTI;
};

class cCamImpSdr : public cCamImpBase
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
    cCamImpSdr();
    virtual ~cCamImpSdr();
protected:
    virtual void initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY);  // vtable slot 9
    virtual void ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);  // vtable slot 10
    virtual void moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);  // vtable slot 11
    virtual void interporateSub(MtVector3& cameraPos, MtVector3& targetPos);  // vtable slot 12
    virtual void adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar);  // vtable slot 13
    virtual void finalSub();  // vtable slot 14
    virtual nCameraGame::CAMERA_TYPE getType() const;  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    const cCamExParam* getExParam(u32 index);
public:
    const cCamImpBase* getCamImp() const;
protected:
    const cCamExParamSdr* mpParamSdr;  // offset: 0xb0
private:
    cCamImpBase* mpImple;  // offset: 0xb8
    f32 mFrame;  // offset: 0xc0
    f32 mExtendFrame;  // offset: 0xc4
    u32 mIndex;  // offset: 0xc8
public:
    static MyDTI DTI;
};

class cCamImpTarget : public cCamImpBase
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
    cCamImpTarget();
    virtual ~cCamImpTarget();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 6
protected:
    virtual void initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY);  // vtable slot 9
    virtual void ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);  // vtable slot 10
    virtual void moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY);  // vtable slot 11
    virtual void interporateSub(MtVector3& cameraPos, MtVector3& targetPos);  // vtable slot 12
    virtual void adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar);  // vtable slot 13
    virtual void finalSub();  // vtable slot 14
    virtual nCameraGame::CAMERA_TYPE getType() const;  // vtable slot 7
protected:
    const cCamExParamTarget* mpParamTar;  // offset: 0xb0
    cCamInterporateRange mInterTarget;  // offset: 0xc0
    cCamInterporateRangeAng mInterCamAngX;  // offset: 0x100
    cCamInterporateRangeAng mInterCamAngY;  // offset: 0x118
    cCamInterporateRangeF32 mInterCamDist;  // offset: 0x130
    cCamInterporateVec3 mInterMoveVec;  // offset: 0x150
private:
    f32 mCtrlX;  // offset: 0x190
    f32 mCtrlY;  // offset: 0x194
    MtVector3 mLastTargetPos;  // offset: 0x1a0
    MtVector3 mMoveDirLookVec;  // offset: 0x1b0
public:
    static MyDTI DTI;
};

inline void* cCamExParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamExParam::~cCamExParam() {
}

inline void* cCamExParamSdr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamExParamSdr::cCamExParamSdr() {
    this->::cCamExParam::mType = static_cast<nCameraGame::CAMERA_TYPE>(8);
    mSdrParamArray.setAutoDelete(true);
    mStartInterFrame = mEndInterFrame = 0.0f;
    mScrAdjustFlag = 248u;
}

inline cCamExParamSdr::~cCamExParamSdr() {
}

inline void* cCamExParamSdr::cSdrParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamExParamSdr::cSdrParam::cSdrParam() {
    this->mChFlag = 2;
    this->mIndex = 0;
    this->mFrame = 0.0f;
}

inline void* cCamExParamTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamExParamTarget::cCamExParamTarget() : mCameraOffset(0.0f, 0.0f, 0.0f), mTargetType(static_cast<nCameraGame::TARGET_TYPE>(2)), mTargetGroup(0u), mTargetId(0u), mTargetJoint(0), mTargetOffset(0.0f, 0.0f, 0.0f), mTargetMargin(0.0f, 0.0f, 0.0f), mMoveDirLookScale(0.0f), mMoveDirLookRate(0.0f), mOptionFlag(0u) {
    this->::cCamExParam::mType = static_cast<nCameraGame::CAMERA_TYPE>(12);
}

inline cCamExParamTarget::~cCamExParamTarget() {
}

inline void* cCamImpBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline const cCamExParam* cCamImpBase::getParam() const {
    return this->mpParam;
}

inline bool cCamImpBase::isAnmEnd() const {
    return this->mIsFinal;
}

inline s32 cCamImpBase::getCut() const {
    return this->mCut;
}

inline void* cCamImpSdr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamImpSdr::cCamImpSdr() {
    this->mIndex = 0;
    this->mFrame = 0.0f;
    this->mExtendFrame = 0.0f;
    this->mpImple = nullptr;
    this->mpParamSdr = nullptr;
}

inline const cCamImpBase* cCamImpSdr::getCamImp() const {
    return this->mpImple;
}

inline void* cCamImpTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterPreset::cCamInterPreset() : mFType(static_cast<cCamInterPreset::FRAME_TYPE>(1)), mInitializeCnt(0u) {
    this->mInterType = static_cast<cCamInterPreset::INTER_TYPE>(0);
    this->mTimer = 0.0f;
    this->mTimeMax = 0.0f;
    this->mInitFov = 0.0f;
    this->mInitRoll = 0.0f;
    this->mInitAngY = 0.0f;
    this->mInitDist = 0.0f;
    this->mInitTargetOffset.pad_ = 0.0f;
    this->mInitAngX = 0.0f;
}

inline void* nCameraGame::cTemplateParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCameraGame::cTemplateParam::cTemplateParam() : mIndex(0u), mChFlag(1u), mFrame(0.0f), mTargetTypeA(static_cast<nCameraGame::TEMP_TYPE>(0)), mOffsetA(MtMatrix::Identity), mUnitTypeA(static_cast<UNIT_TYPE>(0)), mTargetJoint_A(-1), mTargetGroup_A(0u), mTargetID_A(0u), mTargetTypeB(static_cast<nCameraGame::TEMP_TYPE>(0)), mOffsetB(MtMatrix::Identity), mUnitTypeB(static_cast<UNIT_TYPE>(0)), mTargetJoint_B(-1), mTargetGroup_B(0u), mTargetID_B(0u), mAnimSpeed(1.0f), mAnimStartFrame(0.0f), mAnimDistScale(1.0f), mIsUseCustomInter(true), mInterType(static_cast<cCamInterPreset::INTER_TYPE>(3)), mInterFrameType(static_cast<cCamInterPreset::FRAME_TYPE>(0)), mInterFrame(0.0f), mInterCurve(0.0f, 0.0f, 0.25f, 0.15625f, 0.5f, 0.5f, 0.75f, 0.84375f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f) {
}

inline void* uCameraGame::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline const cCamImpBase* uCameraGame::getCamImp() const {
    return this->mpImple;
}

inline void uCameraGame::requestReset() {
    this->mIsResetReq = true;
}

inline void uCameraGame::setNoCtrl() {
    this->mIsNoCtrlReq = true;
}

inline f32 uCameraGame::getPhotoFov() const {
    return this->mPhotoAddFov;
}

inline void uCameraGame::resetPhotoParam() {
    this->mPhotoAddHeight = 0.0f;
    this->mPhotoAddOffsetX = 0.0f;
    this->mPhotoAddFov = 0.0f;
}

inline void uCameraGame::setCamLength(f32 len) {
    this->mCamLength = len;
}

inline u32 uCameraGame::getPresetNo() const {
    return this->mPresetNo;
}

inline const uDDOModel* uCameraGame::getCameraReqOwner() const {
    return this->mpCameraReqOwner;
}

inline const MtVector3& uCameraGame::getIdealPosCam() const {
    return this->mIdealPosCam;
}

inline f32 uCameraGame::getRotationSpeed() const {
    return this->mRotSpeed;
}

inline void uCameraGame::setAngX(f32 ang) {
    this->mAngX = ang;
}

inline void uCameraGame::setAngY(f32 ang) {
    this->mAngY = ang;
}

inline f32 uCameraGame::getCtrlXValue() const {
    return this->mCtrlXValue;
}

inline f32 uCameraGame::getCtrlYValue() const {
    return this->mCtrlYValue;
}

inline void uCameraGame::setMovCam() {
    this->mIsMoveCam = true;
}

inline void uCameraGame::setRotSpeedSclX(f32 x) {
    this->mRotSpeedSclX = x;
}

inline nCameraGame::CAMERA_TYPE uCameraGame::getOldCameraType() const {
    return this->mOldCameraType;
}

inline void uCameraGame::setOldCameraType(nCameraGame::CAMERA_TYPE type) {
    this->mOldCameraType = type;
}

inline void uCameraGame::setInvalidPresetInter() {
    this->mInvalidPresetInter = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpWorkRate.h"
#include "rCameraParamList.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#include "../../XFramework/uFilter.h"

inline cCamExParam::cCamExParam() : mType(static_cast<nCameraGame::CAMERA_TYPE>(0)), mRelVer(0), mPriority(1), mConditionFlag(0u), mConditionPlDist(0.0f), mConditionCamDist(0.0f), mQuakeNo(-1), mIsWaitCameraEnd(false), mEnableFrame(-1.0f), mCantReqFrame(-1.0f), mRequestGroup(-1), mCantReqGroupBit(0u), mCangReqFrameGroup(0.0f), mCameraTarget(static_cast<nCameraGame::TARGET_TYPE>(0)), mGroup(0u), mId(0u), mTargetJoint(-1), mDistance(350.0f), mHeight(120.0f), mOffsetX(0.0f), mOffsetZ(0.0f), mFov(50.0f), mRoll(0.0f), mCtrlOption(0u), mAngLimitXMin(-45.0f), mAngLimitXMax(30.0f), mCtrlCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f), mInterCamRate(0.3f), mMargin(5.0f, 5.0f, 5.0f), mMarginAdjPow(0.4f), mStartInterType(static_cast<cCamInterPreset::INTER_TYPE>(0)), mStartFrameType(static_cast<cCamInterPreset::FRAME_TYPE>(0)), mStartInterFrame(30.0f), mStartInterCurve(0.0f, 0.0f, 0.25f, 0.15625f, 0.5f, 0.5f, 0.75f, 0.84375f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f), mEndInterType(static_cast<cCamInterPreset::INTER_TYPE>(0)), mEndFrameType(static_cast<cCamInterPreset::FRAME_TYPE>(0)), mEndInterCurve(0.0f, 0.0f, 0.25f, 0.15625f, 0.5f, 0.5f, 0.75f, 0.84375f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f), mEndInterFrame(30.0f), mDofFilterFlag(0u), mDOFFilterNearBlurLimit(0.0f), mDOFFilterFarBlurLimit(0.0f), mDOFFilterNear(0.0f), mDOFFilterFar(200000.0f), mDOFFilterFocal(1000.0f), mDOFFilterGradateColor(1.0f, 1.0f, 1.0f), mprCameraParamList(nullptr), mCameraParamListIndex(0u), mScrAdjustType(static_cast<cCamExParam::SCR_ADJST_TYPE>(0)), mScrAdjustFlag(255u), mScrAdjustHeight(0.0f), mIsKeepAngle(true), mKeepAngleType(static_cast<cCamExParam::KEEP_ANGLE_TYPE>(0)), mKeepTargetPos(0.0f), mSysFlag(0u) {
}

inline MtAllocator* cCamExParamSdr::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cCamExParamSdr::DTI);
}

inline const cCamExParamSdr::cSdrParam* cCamExParamSdr::getSdrParam(u32 index) const {
    return static_cast<const cSdrParam*>(mSdrParamArray.at(index));
}

inline u32 cCamExParamSdr::getSdrParamNum() const {
    return mSdrParamArray.mLength;
}

inline MtAllocator* cCamExParamTarget::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cCamExParamTarget::DTI);
}

inline void* cCamExParamTarget::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cCamExParamTarget::DTI.::MtDTI::getID());
}

inline f32 cCamImpBase::getCameraWorkRate() const {
    if ((getParam()->mSysFlag & cCamExParam::SYS_OWNER_WORK_RATE) != 0) {
        const uCoord* pCoord = getCameraTarget();
        if (pCoord != nullptr) {
            return pCoord->getDeltaTime();
        }
    }
    return sWorkRate::getInstance()->calc(1);
}

inline void cCamImpBase::initInterParam(f32 camSpring, f32 tarSpring) {
    mIsInterporate = true;
    mpC->initInterParam(camSpring, tarSpring);
}

inline void cCamImpBase::initInterSpring(f32 camSpring, f32 tarSpring) {
    mIsInterporate = true;
    mpC->initInterSpring(camSpring, tarSpring);
}

inline bool cCamImpBase::isActEnd() const {
    return mIsActEnd;
}

inline bool cCamImpBase::isEndWithAnm() const {
    return mIsEndWithAnm;
}

inline void cCamImpBase::setParam(const cCamExParam* pParam) {
    mpParam = const_cast<cCamExParam*>(pParam);
}

inline void cCamImpBase::setUp(uCameraGame* pCam) {
    mpC = pCam;
}

inline const cCamExParam* cCamImpSdr::getExParam(u32 index) {
    const rCameraParamList* pList = mpParamSdr->mprCameraParamList;
    if (pList == nullptr) {
        return nullptr;
    }
    return pList->getParam(mpParamSdr->getSdrParam(index)->mIndex);
}

inline cCamImpTarget::cCamImpTarget() : mpParamTar(nullptr), mCtrlX(0.0f), mCtrlY(0.0f), mMoveDirLookVec(0.0f) {
}

inline MtAllocator* cCamImpTarget::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCamImpTarget::DTI);
}

inline void* cCamImpTarget::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cCamImpTarget::DTI.getID());
}

inline void cCamInterPreset::end() {
    mTimer = mTimeMax;
}

inline f32 cCamInterPreset::getInterRate() const {
    if (mTimeMax > 1.1920929e-07f) {
        return mTimer / mTimeMax;
    }
    return 1.0f;
}

inline bool cCamInterPreset::isEnd() const {
    return mTimer >= mTimeMax;
}

inline cCamInterPreset::~cCamInterPreset() {
    // unproven
}

inline const uCoord* nCameraGame::cTemplateParam::getTempTargetA() const {
    return getTempTarget(mUnitTypeA, mTargetGroup_A, mTargetID_A);
}

inline const uCoord* nCameraGame::cTemplateParam::getTempTargetB() const {
    return getTempTarget(mUnitTypeB, mTargetGroup_B, mTargetID_B);
}

inline void uCameraGame::endInterporate() {
    mInterPreset.end();
}

inline void uCameraGame::forceAdjust() {
    mCameraPosOld = mCameraPos = mIdealPosCamOld = mIdealPosCam;
    mTargetPosOld = mTargetPos = mIdealPosTarOld = mIdealPosTar;
    mInterRange.setNow(mTargetPos);
    mInterRange.setVelocity(MtVector3::Zero);
    MtVector3 ang3;
    calcAngle(ang3.x, ang3.y, mCameraPos, mTargetPos);
    mInterCamAng.setNow(MtVector3(ang3.x, ang3.y, 0.0f));
    mInterCamAng.setVelocity(MtVector3::Zero);
    mInterCamDist.setNow((mCameraPos - mTargetPos).length());
    mInterCamDist.setVelocity(0.0f);
}

inline f32 uCameraGame::getAngX() const {
    return mAngX;
}

inline const cCamExParam* uCameraGame::getCamExParam() const {
    return mpRequestParam;
}

inline const MtVector3& uCameraGame::getCameraPosOld() const {
    return mCameraPosOld;
}

inline const MtVector3& uCameraGame::getIdealPosTar() const {
    return mIdealPosTar;
}

inline f32 uCameraGame::getInterRate() const {
    return mInterPreset.getInterRate();
}

inline f32 uCameraGame::getRotSpeedSclX() const {
    // unproven
    return this->mRotSpeedSclX;
}

inline f32 uCameraGame::getRotSpeedSclY() const {
    // unproven
    return this->mRotSpeedSclY;
}

inline const nCameraGame::cTemplateParam* uCameraGame::getTemplateParam() {
    return mpTemplateParam;
}

inline bool uCameraGame::isAngInterEnd() {
    return mInterAng.isEnd();
}

inline bool uCameraGame::isCtrlRevX() const {
    return this->mIsRevX;
}

inline bool uCameraGame::isCtrlRevY() const {
    return this->mIsRevY;
}

inline bool uCameraGame::isInter() const {
    return !mInterPreset.isEnd();
}

inline bool uCameraGame::isPlTarCamOldCamera() const {
    return mIsPlTarCamOldCamera;
}

inline bool uCameraGame::isPresetInterEnd() {
    return mInterPreset.isEnd();
}

inline void uCameraGame::setDOFFilterGradateColor(const MtVector3& col) {
    if (mpDOFFilter != nullptr && mpDOFFilter->isEnable()) {
        MtPropertyList s;
        mpDOFFilter->createProperty(s);
        MtProperty* prop = s.find("mGradateColor");
        if (prop != nullptr) {
            prop->setVector3(col);
        }
    }
}

inline void uCameraGame::setInterporate(const MtHermiteCurve& curve, f32 frame, cCamInterPreset::INTER_TYPE type, cCamInterPreset::FRAME_TYPE fType) {
    mInterPreset.initialize(mCameraPosOld, mTargetPosOld, mRoll, mFov, mLastPlPos, curve, frame, type, fType);
}

inline void uCameraGame::setRotSpeedSclY(f32 y) {
    mRotSpeedSclY = y;
}

inline void uCameraGame::setTemplateParam(const nCameraGame::cTemplateParam* pParam) {
    mpTemplateParam = pParam;
}

inline uCameraGame::stReqHistory::stReqHistory() {
    thisid = 0;
    frame = 0.0f;
}

inline void cCamExParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamExParam::DTI)->memFree(p_addr);
}

inline void* cCamExParamSdr::cSdrParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamExParamSdr::cSdrParam::DTI)->memAlloc(sz, align, ::cCamExParamSdr::cSdrParam::DTI.::MtDTI::getID());
}

inline void cCamExParamSdr::cSdrParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamExParamSdr::cSdrParam::DTI)->memFree(p_addr);
}

inline void cCamImpBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamImpBase::DTI)->memFree(p_addr);
}

inline void cCamImpBase::updatePtr() {
    if (this->mpOwner == nullptr) {
        return;
    }
    if ((this->mpOwner->::cUnit::mBeFlag - 1u) > 1u) {
        this->mpOwner = nullptr;
    }
}

inline void* cCamImpSdr::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamImpSdr::DTI)->memAlloc(sz, align, ::cCamImpSdr::DTI.::MtDTI::getID());
}

inline void cCamImpSdr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamImpSdr::DTI)->memFree(p_addr);
}

inline void cCamImpTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamImpTarget::DTI)->memFree(p_addr);
}

inline MtAllocator* nCameraGame::cTemplateParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nCameraGame::cTemplateParam::DTI);
}

inline MtAllocator* uCameraGame::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uCameraGame::DTI);
}

inline void uCameraGame::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCameraGame::DTI)->memFree(p_addr);
}
