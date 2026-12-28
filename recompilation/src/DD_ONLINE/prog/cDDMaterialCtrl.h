#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/nDrawMaterial.h"
#include "sEffectExt.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtColorHLS;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
struct MtFloat4;
class MtPropertyList;
class MtVector2;
class MtVector3;
class MtVector4;
class cBakeModel;
class cpDDMrlMgr;
namespace nDraw { class ConstantTable; }
namespace nDraw { class Material; }
namespace nDraw { class MaterialStdEst; }
class rModel;
class uBaseModel;
class uDDOModel;

// Declarations
class cDDMaterialCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_STR = MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;

class cDDMaterialCtrl : public MtObject
{
public:
    enum CONTROL_TYPE
    {
        CONTROL_TYPE_BURN = 1,
        CONTROL_TYPE_FREEZE = 2,
        CONTROL_TYPE_CLIP = 4,
        CONTROL_TYPE_EMISSION = 8,
        CONTROL_TYPE_TEXBLEND = 16,
        CONTROL_TYPE_OUTLINE = 32,
        CONTROL_TYPE_MATERIAL = 64,
        CONTROL_TYPE_ALL = -1,
    };
public:
    class MyDTI;
    class cShaderDataDamage;
    class cShaderData;
    class cShaderDataStatusAilments;
    class cShaderDataOutline;
    class cShaderDataEmission;
    class cShaderDataMaterial;
    class cShaderDataAnimation;
    class cShaderDataAnimationToDefault;
    class cShaderDataMaterialOldData;
    class cShaderDataDamageDrawOn;
    class cShaderDataDead;
    class cShaderDataBloodStain;
    class cShaderDataHakuryuStone;
    class cShaderDataFireDamage;
    class cShaderDataFire;
    class cShaderDataFreeze;
    class cShaderDataGeneral;
    class cShaderDataWetOil;
    class cShaderDataStone;
    class cShaderDataGold;
    class cShaderDataErosion;
    class cShaderDataOutlineOn;
    class cShaderDataEmissionEye;
    class cShaderDataMaterialToDefaultColor;
    class cShaderDataMaterialColor;
    class cShaderDataMaterialDead;
    class cShaderDataMaterialEnchantFire;
    class cShaderDataMaterialEnchant;
    class cShaderDataMaterialEnchantIce;
    class cShaderDataMaterialEnchantThunder;
    class cShaderDataMaterialEnchantHoly;
    class cShaderDataMaterialEnchantDark;
    class cShaderDataWaterColor;
    class cShaderDataConstantMaterialColor;
    class cShaderDataSdl;
    class cShaderDataSdlData;
    class cShaderDataMaterialEnchantCraftFire;
    class cShaderDataMaterialEnchantCraft;
    class cShaderDataMaterialEnchantCraftIce;
    class cShaderDataMaterialEnchantCraftThunder;
    class cShaderDataMaterialEnchantCraftHoly;
    class cShaderDataMaterialEnchantCraftDark;
    class cShaderDataMaterialAlchemyShell;
    class cShaderDataMaterialElementEnemyFire;
    class cShaderDataMaterialElementEnemy;
    class cShaderDataMaterialElementEnemyIce;
    class cShaderDataMaterialElementEnemyThunder;
    class cShaderDataMaterialElementEnemyHoly;
    class cShaderDataMaterialElementEnemyDark;
    class cShaderDataMaterialOmBlink;
public:
    using TitleMaterial = nDraw::MaterialStdEst;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cShaderData : public MtObject
    {
        friend class cDDMaterialCtrl;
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
        cShaderData();
        virtual ~cShaderData() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update() {}  // vtable slot 7
        virtual void end(uBaseModel* bm, u32 next) {}  // vtable slot 8
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {}  // vtable slot 9
        virtual bool isEnd();  // vtable slot 10
        virtual void copy(cDDMaterialCtrl::cShaderData* sd) {}  // vtable slot 11
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        uBaseModel* getOwner();
        uDDOModel* getOwnerDDO();
        cBakeModel* getBakeModel();
        u32 getMaterialNum();
        cDDMaterialCtrl::TitleMaterial* getMaterial(u32 index);
        bool isLastMaterial(cDDMaterialCtrl::TitleMaterial* pm);
        f32 convertRGBtoHLSRev(MtVector3& col, MtColorHLS* RetHLS);
        cpDDMrlMgr* getRootMaterialManager();
        cDDMaterialCtrl* getRootMaterialCtrl();
        virtual MtVector3 getDefDiffuseColor(u32 index);  // vtable slot 13
        virtual MtVector4 getDefAlbedoBlendColor(u32 index);  // vtable slot 14
        virtual MtVector3 getDefSpecularColor(u32 index);  // vtable slot 15
        virtual MtVector3 getDefReflectiveColor(u32 index);  // vtable slot 16
        virtual MtVector3 getDefEmissionColor(u32 index);  // vtable slot 17
        virtual MtVector3 getDefAlbedoColor(u32 index);  // vtable slot 18
        bool getCacheFlag();
        void setCacheFlag(bool set);
    private:
        uBaseModel* mpOwner;  // offset: 0x8
        cBakeModel* mpBakeModel;  // offset: 0x10
        cDDMaterialCtrl* mpMaterialCtrl;  // offset: 0x18
        bool mIsCacheNone;  // offset: 0x20
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataStatusAilments : public cDDMaterialCtrl::cShaderData
    {
        friend class cDDMaterialCtrl;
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
        cShaderDataStatusAilments();
        virtual ~cShaderDataStatusAilments() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual bool isEnd();  // vtable slot 10
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual void setCommonCB(cDDMaterialCtrl::TitleMaterial* pm);  // vtable slot 19
        virtual void setExclusiveCB(cDDMaterialCtrl::TitleMaterial* pm) {}  // vtable slot 20
        virtual void setTextureForMaterial(cDDMaterialCtrl::TitleMaterial* pm);  // vtable slot 21
        virtual void copy(cDDMaterialCtrl::cShaderData* sd);  // vtable slot 11
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        f32 getApplicateA();
        f32 getFactorN();
        f32 getFactorS();
        f32 getResetFactorS();
        MtFloat2 getUVOffset();
        f32 getUVScale();
        void setApplicateA(f32 set);
        void setFactorN(f32 set);
        void setFactorS(f32 set);
        void setResetFactorS(f32 set);
        void setUVOffset(MtFloat2& set);
        void setUVScale(f32 set);
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        sEffectExt::cStatusAilmentsTexture* getStatusAilmentsTexture();
        void setStatusAilmentsTexture(sEffectExt::cStatusAilmentsTexture* set);
        void setEnd(bool);
    private:
        sEffectExt::cStatusAilmentsTexture* mpTexture;  // offset: 0x28
        f32 mApplicateA;  // offset: 0x30
        f32 mFactorN;  // offset: 0x34
        f32 mFactorS;  // offset: 0x38
        f32 mResetFactorS;  // offset: 0x3c
        MtFloat2 mUVOffset;  // offset: 0x40
        f32 mUVScale;  // offset: 0x48
        bool mIsEnd;  // offset: 0x4c
    public:
        static MyDTI DTI;
        static const u32 SHADER_TARGET_MATERIAL_MAX_NUM = 8;
        static const u32 SHADER_MATERIAL_ID_DEFAULT = 255;
    };
public:
    class cShaderDataOutline : public cDDMaterialCtrl::cShaderData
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
        cShaderDataOutline();
        virtual ~cShaderDataOutline() {}
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        u32 getBlendType();
        u32 getColorType();
        MtVector4 getOColor();
        MtVector4 getIColor();
        f32 getBalanceOffset();
        f32 getBalanceScale();
        f32 getBalance();
        void setBlendType(u32 set);
        void setColorType(u32 set);
        void setOColor(MtVector4& set);
        void setIColor(MtVector4& set);
        void setBalanceOffset(f32 set);
        void setBalanceScale(f32 set);
        void setBalance(f32 set);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        u32 mBlendType;  // offset: 0x24
        MtVector4 mOColor;  // offset: 0x30
        MtVector4 mIColor;  // offset: 0x40
        u32 mColorType;  // offset: 0x50
        f32 mBalanceOffset;  // offset: 0x54
        f32 mBalanceScale;  // offset: 0x58
        f32 mBalance;  // offset: 0x5c
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataEmission : public cDDMaterialCtrl::cShaderData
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
        cShaderDataEmission();
        virtual ~cShaderDataEmission() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MtVector3 getEmissionColor();
        MtVector3 getEmissionBlendColor();
        f32 getEmissionBlendFactor();
        f32 getEmissionIntensity();
        MtVector3 getDiffuseColor();
        MtVector3 getDiffuseBlendColor();
        f32 getDiffuseBlendFactor();
        void setEmissionColor(MtVector3&);
        void setEmissionBlendColor(MtVector3&);
        void setEmissionBlendFactor(f32);
        void setEmissionIntensity(f32);
        void setDiffuseColor(MtVector3&);
        void setDiffuseBlendColor(MtVector3&);
        void setDiffuseBlendFactor(f32);
    private:
        MtVector3 mEmissionColor;  // offset: 0x30
        MtVector3 mEmissionBlendColor;  // offset: 0x40
        f32 mEmissionBlendFactor;  // offset: 0x50
        f32 mEmissionIntensity;  // offset: 0x54
        f32 mDiffuseBlendFactor;  // offset: 0x58
        MtVector3 mDiffuseColor;  // offset: 0x60
        MtVector3 mDiffuseBlendColor;  // offset: 0x70
    public:
        static MyDTI DTI;
        static const u32 SHADER_MATERIAL_ID_DEFAULT = 255;
    };
public:
    class cShaderDataMaterial : public cDDMaterialCtrl::cShaderData
    {
        friend class cDDMaterialCtrl;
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
        cShaderDataMaterial();
        virtual ~cShaderDataMaterial() {}
        virtual void end(uBaseModel* bm, u32 next);  // vtable slot 8
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setEnd(bool f);  // vtable slot 19
        virtual bool isEnd();  // vtable slot 10
    private:
        bool mIsEnd;  // offset: 0x21
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataAnimation : public cDDMaterialCtrl::cShaderDataMaterial
    {
    public:
        class MyDTI;
        class cAnimData;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class cAnimData : public MtObject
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
            cAnimData();
            void setNextAnimationName(MT_CTSTR AnimName);
            MT_STR getNextAnimationName();
            void setCostFrame(f32 set);
            s32 getCostFrame();
            void setStartFrame(f32 set);
            s32 getStartFrame();
            void setMaterialId(u32 set);
            u32 getMaterialId();
        private:
            char mAnimName[256];  // offset: 0x8
            f32 mCostFrame;  // offset: 0x108
            f32 mStartFrame;  // offset: 0x10c
            u32 mMaterialId;  // offset: 0x110
        public:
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
        cShaderDataAnimation();
        virtual ~cShaderDataAnimation();
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual void update();  // vtable slot 7
        virtual void addRequestData(MT_CTSTR AnimName, u32 MaterialId, f32 CostFrame, f32 StartFrame);  // vtable slot 20
        virtual bool judgeValidAnimation(cDDMaterialCtrl::TitleMaterial* pm);  // vtable slot 21
        virtual s32 getEndValueInt(const nDraw::Animation::PARAM_INT* ParamInt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 22
        virtual f32 getEndValueFloat(const nDraw::Animation::PARAM_FLOAT* ParamFloat, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 23
        virtual MtFloat4 getEndValueVector(const nDraw::Animation::PARAM_VECTOR* ParamVector, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 24
        virtual void setAnimation(cDDMaterialCtrl::TitleMaterial* pm, s32 AnimIndex, MT_CTSTR AnimName, f32 StartFrame);  // vtable slot 25
        const nDraw::Material* getResMaterial(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);
        template <typename T> T calcCBValue(const T& valueEnd, const T& valueNow, f32 CostFrame);
    private:
        MtTypedArray<cAnimData> mAnimData;  // offset: 0x28
    public:
        static MyDTI DTI;
        static const f32 CHANGE_MRL_ANIM_FRAME;
        static const u32 MRL_ANIM_LEVEL_START_MATERIAL_ID;
    };
public:
    class cShaderDataAnimationToDefault : public cDDMaterialCtrl::cShaderDataAnimation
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
        cShaderDataAnimationToDefault();
        virtual ~cShaderDataAnimationToDefault();
        virtual s32 getEndValueInt(const nDraw::Animation::PARAM_INT* ParamInt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 22
        virtual f32 getEndValueFloat(const nDraw::Animation::PARAM_FLOAT* ParamFloat, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 23
        virtual MtFloat4 getEndValueVector(const nDraw::Animation::PARAM_VECTOR* ParamVector, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 24
        virtual void setAnimation(cDDMaterialCtrl::TitleMaterial* pm, s32 AnimIndex, MT_CTSTR AnimName, f32 StartFrame);  // vtable slot 25
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialOldData : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialOldData();
        virtual ~cShaderDataMaterialOldData();
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void createData();
        void resetData();
        f32 getBAlphaClipThresholdOld(u32);
    private:
        f32* mpBAlphaClipThreshold;  // offset: 0x28
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataFire : public cDDMaterialCtrl::cShaderDataStatusAilments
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
        cShaderDataFire();
        virtual ~cShaderDataFire() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        f32 mPassageFrame;  // offset: 0x50
        f32 mLoopFrame;  // offset: 0x54
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataFreeze : public cDDMaterialCtrl::cShaderDataStatusAilments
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
        cShaderDataFreeze();
        virtual ~cShaderDataFreeze() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataGeneral : public cDDMaterialCtrl::cShaderDataFreeze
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
        cShaderDataGeneral();
        virtual ~cShaderDataGeneral() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        f32 mUVScrSpeed;  // offset: 0x50
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataWetOil : public cDDMaterialCtrl::cShaderDataStatusAilments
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
        cShaderDataWetOil();
        virtual ~cShaderDataWetOil() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual void setExclusiveCB(cDDMaterialCtrl::TitleMaterial* pm);  // vtable slot 20
        virtual void setTextureForMaterial(cDDMaterialCtrl::TitleMaterial* pm);  // vtable slot 21
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        f32 mUVScrSpeed;  // offset: 0x50
        f32 mDefApplicateA;  // offset: 0x54
        f32 mDefFactorN;  // offset: 0x58
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataStone : public cDDMaterialCtrl::cShaderDataStatusAilments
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
        cShaderDataStone();
        virtual ~cShaderDataStone() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        void setPassageFrame(f32 set);
    private:
        f32 MAX_FRAME;  // offset: 0x50
        f32 mPassageFrame;  // offset: 0x54
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataGold : public cDDMaterialCtrl::cShaderDataStone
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
        cShaderDataGold();
        virtual ~cShaderDataGold() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        void setPassageFrame(f32 set);
    private:
        f32 MAX_FRAME;  // offset: 0x58
        f32 mPassageFrame;  // offset: 0x5c
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataErosion : public cDDMaterialCtrl::cShaderDataStatusAilments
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
        cShaderDataErosion();
        virtual ~cShaderDataErosion() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual u32 getAlimentsTextureId();  // vtable slot 22
        virtual void update();  // vtable slot 7
        void requestLevel(s32 OcdBadErisionLv);
    private:
        s32 mLevel;  // offset: 0x50
        f32 mApplicateATbl[3];  // offset: 0x54
        f32 mFactorNTbl[3];  // offset: 0x60
        f32 mFactorSTbl[3];  // offset: 0x6c
        f32 USE_FRAME;  // offset: 0x78
        f32 mPassageFrame;  // offset: 0x7c
    public:
        static MyDTI DTI;
        static const u32 EROSION_LEVEL_NUM = 3;
    };
public:
    class cShaderDataOutlineOn : public cDDMaterialCtrl::cShaderDataOutline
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
        cShaderDataOutlineOn();
        virtual ~cShaderDataOutlineOn() {}
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataEmissionEye : public cDDMaterialCtrl::cShaderDataEmission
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
        cShaderDataEmissionEye();
        virtual ~cShaderDataEmissionEye() {}
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
        static const u16 MATERIAL_EMISSION_EYE_ID_START = 300;
        static const u16 MATERIAL_EMISSION_EYE_FIXDRATE_ID_END = 349;
        static const u16 MATERIAL_EMISSION_EYE_ID_END = 399;
        static const f32 FIXED_EYE_INTENSITY;
    };
public:
    class cShaderDataMaterialToDefaultColor : public cDDMaterialCtrl::cShaderDataMaterial
    {
    public:
        class MyDTI;
        struct CALC_DATA_TABLEv3;
        struct CALC_DATA_TABLEv4;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct CALC_DATA_TABLEv3
        {
        public:
            bool mIsEnd;  // offset: 0x0
            bool mIsCB;  // offset: 0x1
            SO_HANDLE mSoHandle;  // offset: 0x4
            MtVector3* mpFColor;  // offset: 0x8
            MtVector3 mNColor;  // offset: 0x10
        };
    public:
        struct CALC_DATA_TABLEv4
        {
        public:
            bool mIsEnd;  // offset: 0x0
            bool mIsCB;  // offset: 0x1
            SO_HANDLE mSoHandle;  // offset: 0x4
            MtVector4* mpFColor;  // offset: 0x8
            MtVector4 mNColor;  // offset: 0x10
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
        cShaderDataMaterialToDefaultColor();
        virtual ~cShaderDataMaterialToDefaultColor() {
            if (this->mpDiffuseColor != nullptr) {
                ::operator delete[](static_cast<void*>(this->mpDiffuseColor));
                this->mpDiffuseColor = nullptr;
            }
            if (this->mpSpecularColor != nullptr) {
                ::operator delete[](static_cast<void*>(this->mpSpecularColor));
                this->mpSpecularColor = nullptr;
            }
            if (this->mpAlbedoBlendColor != nullptr) {
                ::operator delete[](static_cast<void*>(this->mpAlbedoBlendColor));
                this->mpAlbedoBlendColor = nullptr;
            }
            if (this->mpReflectiveColor != nullptr) {
                ::operator delete[](static_cast<void*>(this->mpReflectiveColor));
                this->mpReflectiveColor = nullptr;
            }
            if (this->mpEmissionColor != nullptr) {
                ::operator delete[](static_cast<void*>(this->mpEmissionColor));
                this->mpEmissionColor = nullptr;
            }
            if (this->mpAlbedoColor == nullptr) {
                return;
            }
            ::operator delete[](static_cast<void*>(this->mpAlbedoColor));
            this->mpAlbedoColor = nullptr;
        }
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void createDefaultColors();
        void resetDefaultColors();
        void setForceEquip(bool set);
        virtual MtVector3 getDefDiffuseColor(u32 index);  // vtable slot 13
        virtual MtVector4 getDefAlbedoBlendColor(u32 index);  // vtable slot 14
        virtual MtVector3 getDefSpecularColor(u32 index);  // vtable slot 15
        virtual MtVector3 getDefReflectiveColor(u32 index);  // vtable slot 16
        virtual MtVector3 getDefEmissionColor(u32 index);  // vtable slot 17
        virtual MtVector3 getDefAlbedoColor(u32 index);  // vtable slot 18
        void setVectorF_FromCdt(CALC_DATA_TABLEv3* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct);
        void setVectorF_FromCdt(CALC_DATA_TABLEv4* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct);
        MtVector3 getVectorF_FromCdt(CALC_DATA_TABLEv3* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct);
        MtVector4 getVectorF_FromCdt(CALC_DATA_TABLEv4* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct);
        bool isCreateEnchantColor();
        void setEndFrame(f32 set);
        f32 getEndFrame();
        bool allocEnchantWeaponColor();
        bool allocEnchantEnemyColor();
    private:
        MtVector3* mpDiffuseColor;  // offset: 0x28
        MtVector3* mpSpecularColor;  // offset: 0x30
        MtVector4* mpAlbedoBlendColor;  // offset: 0x38
        MtVector3* mpReflectiveColor;  // offset: 0x40
        MtVector3* mpEmissionColor;  // offset: 0x48
        MtVector3* mpAlbedoColor;  // offset: 0x50
        f32 mPastFrame;  // offset: 0x58
        f32 mEndFrame;  // offset: 0x5c
        bool mForceEquip;  // offset: 0x60
        bool mIsCreateEnchantColor;  // offset: 0x61
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialColor : public cDDMaterialCtrl::cShaderDataMaterial
    {
        friend class cDDMaterialCtrl;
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
        cShaderDataMaterialColor();
        virtual ~cShaderDataMaterialColor() {}
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void setTargetAll(bool);
        void setDiffuse(const MtVector4& color, f32 rate);
        void setSpecular(const MtVector4& color, f32 rate);
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        bool mTargetAll;  // offset: 0x22
        MtVector4 mDiffuseColor;  // offset: 0x30
        MtVector4 mSpecularColor;  // offset: 0x40
        f32 mDiffuseColorRate;  // offset: 0x50
        f32 mSpecularColorRate;  // offset: 0x54
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialDead : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialDead();
        virtual ~cShaderDataMaterialDead() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    private:
        MtVector3 mSubColor;  // offset: 0x30
    public:
        static MyDTI DTI;
        static const f32 PL_COLOR_DOWN;
        static const f32 EM_COLOR_DOWN;
        static const f32 PL_DEAD_COLMAX;
        static const f32 CL_DEAD_COLMIN;
    };
public:
    class cShaderDataMaterialEnchant : public cDDMaterialCtrl::cShaderDataMaterial
    {
    public:
        class MyDTI;
        struct CALC_DATA_TABLEv3;
        struct CALC_DATA_TABLEv4;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct CALC_DATA_TABLEv3
        {
        public:
            MtColorHLS EndColHLS;  // offset: 0x0
            MtColorHLS StaColHLS;  // offset: 0x10
            f32 EndIntensity;  // offset: 0x20
            f32 StaIntensity;  // offset: 0x24
        };
    public:
        struct CALC_DATA_TABLEv4
        {
        public:
            MtColorHLS EndColHLS;  // offset: 0x0
            MtColorHLS StaColHLS;  // offset: 0x10
            f32 EndIntensity;  // offset: 0x20
            f32 StaIntensity;  // offset: 0x24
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
        cShaderDataMaterialEnchant();
        virtual ~cShaderDataMaterialEnchant() {}
        virtual void update();  // vtable slot 7
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        MtVector4 getFoundationAlbedoBlendColor();
        MtVector3 getFoundationSpecularColor();
        MtVector3 getFoundationReflectiveColor();
        MtVector3 getFoundationEmissionColor();
        f32 getPassageFrame();
        void setFoundationAlbedoBlendColor(MtVector4& set);
        void setFoundationSpecularColor(MtVector3& set);
        void setFoundationReflectiveColor(MtVector3& set);
        void setFoundationEmissionColor(MtVector3& set);
        void setPassageFrame(f32);
        MtVector3 makeEnchantColor(CALC_DATA_TABLEv3* cdt);
        MtVector4 makeEnchantColor(CALC_DATA_TABLEv4* cdt);
    private:
        MtVector4 mFoundationAlbedoBlendColor;  // offset: 0x30
        MtVector3 mFoundationSpecularColor;  // offset: 0x40
        MtVector3 mFoundationReflectiveColor;  // offset: 0x50
        MtVector3 mFoundationEmissionColor;  // offset: 0x60
        f32 mPassageFrame;  // offset: 0x70
    public:
        static MyDTI DTI;
        static const f32 USE_FRAME;
    };
public:
    class cShaderDataMaterialEnchantIce : public cDDMaterialCtrl::cShaderDataMaterialEnchant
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
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantThunder : public cDDMaterialCtrl::cShaderDataMaterialEnchant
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
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantHoly : public cDDMaterialCtrl::cShaderDataMaterialEnchant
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
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantDark : public cDDMaterialCtrl::cShaderDataMaterialEnchant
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
        cShaderDataMaterialEnchantDark();
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        MtVector3 getFoundationAlbedoColor();
        void setFoundationAlbedoColor(MtVector3& set);
    private:
        MtVector3 mFoundationAlbedoColor;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataWaterColor : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataWaterColor();
        virtual ~cShaderDataWaterColor();
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void createDefaultColors();
        bool isCreatedDefaultColors();
        void dungeonCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);
        MtVector3 getDungeonRevisionLColor(f32 Border, f32 NightRate, MtVector3& DefCol);
        MtVector3 getDungeonRevisionLSColor(f32 BorderL, f32 BorderS, f32 NightRate, MtVector3& DefCol);
    private:
        MtVector3* mpDefWaterColorBottom;  // offset: 0x28
        MtVector3* mpDefReflectiveColor;  // offset: 0x30
        MtVector3* mpDefWaterColorTop;  // offset: 0x38
    public:
        static MyDTI DTI;
        static const u32 MATERIAL_DAYNIGHT_ID_START = 100;
        static const u32 MATERIAL_DAYNIGHT_ID_END = 199;
        static const u32 MATERIAL_DAYNIGHT_WEATHER_ID_START = 110;
        static const u32 MATERIAL_DAYNIGHT_WEATHER_ID_END = 119;
        static const u32 MATERIAL_DAYNIGHT_WEATHER_DUNGEON_ID_START = 120;
        static const u32 MATERIAL_DAYNIGHT_WEATHER_DUNGEON_ID_END = 129;
    };
public:
    class cShaderDataConstantMaterialColor : public cDDMaterialCtrl::cShaderDataMaterialColor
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
        cShaderDataConstantMaterialColor();
        virtual ~cShaderDataConstantMaterialColor() {}
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataSdlData : public MtObject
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
        cShaderDataSdlData();
        virtual ~cShaderDataSdlData() {}
        void copy(cDDMaterialCtrl::cShaderDataSdlData* sdsd);
        u32 getTargetMaterialId();
        MtVector2 getUVTransForm0Offset();
        MtVector2 getUVTransForm1Offset();
        MtVector2 getUVTransForm2Offset();
        MtVector2 getUVTransForm0Scale();
        MtVector2 getUVTransForm1Scale();
        MtVector2 getUVTransForm2Scale();
        f32 getDetailNormalUVScale();
        f32 getDetailNormalPower();
        f32 getTransparency();
        f32 getShininess();
        MtVector3 getAlbedoColor();
        MtVector3 getDiffuseColor();
        MtVector3 getSpecularColor();
        MtVector3 getEmissionColor();
        MtVector3 getReflectiveColor();
        f32 getBAlphaClipThreshold();
        f32 getBBlendAlphaBand();
        f32 getBBlendAlphaThreshold();
        f32 getBAlbedoBlendRate();
        MtVector3 getBBlendMapColor();
        f32 getEmissionFactor();
        f32 getVtxDispStart();
        f32 getVtxDispScale();
        f32 getVtxDispStart2();
        f32 getVtxDispScale2();
        void setTargetMaterialId(u32 set);
        void setUVTransForm0Offset(MtVector2& set);
        void setUVTransForm1Offset(MtVector2& set);
        void setUVTransForm2Offset(MtVector2& set);
        void setUVTransForm0Scale(MtVector2& set);
        void setUVTransForm1Scale(MtVector2& set);
        void setUVTransForm2Scale(MtVector2& set);
        void setDetailNormalUVScale(f32 set);
        void setDetailNormalPower(f32 set);
        void setTransparency(f32 set);
        void setShininess(f32 set);
        void setAlbedoColor(MtVector3& set);
        void setDiffuseColor(MtVector3& set);
        void setSpecularColor(MtVector3& set);
        void setEmissionColor(MtVector3& set);
        void setReflectiveColor(MtVector3& set);
        void setBAlphaClipThreshold(f32 set);
        void setBBlendAlphaBand(f32 set);
        void setBBlendAlphaThreshold(f32 set);
        void setBAlbedoBlendRate(f32 set);
        void setBBlendMapColor(MtVector3& set);
        void setEmissionFactor(f32 set);
        void setVtxDispStart(f32 set);
        void setVtxDispScale(f32 set);
        void setVtxDispStart2(f32 set);
        void setVtxDispScale2(f32 set);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        u32 mTargetMaterialId;  // offset: 0x8
        MtVector2 mUVTransForm0Offset;  // offset: 0x10
        MtVector2 mUVTransForm1Offset;  // offset: 0x18
        MtVector2 mUVTransForm2Offset;  // offset: 0x20
        MtVector2 mUVTransForm0Scale;  // offset: 0x28
        MtVector2 mUVTransForm1Scale;  // offset: 0x30
        MtVector2 mUVTransForm2Scale;  // offset: 0x38
        f32 mDetailNormalUVScale;  // offset: 0x40
        f32 mDetailNormalPower;  // offset: 0x44
        f32 mTransparency;  // offset: 0x48
        f32 mShininess;  // offset: 0x4c
        f32 mVtxDispStart;  // offset: 0x50
        f32 mVtxDispScale;  // offset: 0x54
        MtVector3 mAlbedoColor;  // offset: 0x60
        MtVector3 mDiffuseColor;  // offset: 0x70
        MtVector3 mSpecularColor;  // offset: 0x80
        MtVector3 mEmissionColor;  // offset: 0x90
        MtVector3 mReflectiveColor;  // offset: 0xa0
        f32 mBAlphaClipThreshold;  // offset: 0xb0
        f32 mBBlendAlphaBand;  // offset: 0xb4
        f32 mBBlendAlphaThreshold;  // offset: 0xb8
        f32 mBAlbedoBlendRate;  // offset: 0xbc
        MtVector3 mBBlendMapColor;  // offset: 0xc0
        f32 mBEmissionFactor;  // offset: 0xd0
        f32 mVtxDispStart2;  // offset: 0xd4
        f32 mVtxDispScale2;  // offset: 0xd8
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantCraft : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialEnchantCraft();
        cShaderDataMaterialEnchantCraft(MtColorHLS, MtColorHLS);
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        f32 getCoef();
        void setAlbedoBlendColor(MtColorHLS Color);
        void setEmissionColor(MtColorHLS Color);
        void setEmissionIntensity(f32 set);
    private:
        MtVector4 mAlbedoBlendColor;  // offset: 0x30
        MtVector3 mEmissionColor;  // offset: 0x40
        f32 mAlbedoIntensity;  // offset: 0x50
        f32 mEmissionIntensity;  // offset: 0x54
        f32 mChangeFrame;  // offset: 0x58
        f32 mStayFrame;  // offset: 0x5c
        f32 mPastFrame;  // offset: 0x60
    public:
        static MyDTI DTI;
        static const f32 CRAFT_ENCHANT_CHANGE_FRAME;
        static const f32 CRAFT_ENCHANT_STAY_FRAME;
        static const f32 CRAFT_ENCHANT_ALBEDOBLEND_INTENSITY;
        static const f32 CRAFT_ENCHANT_EMISSION_INTENSITY;
    };
public:
    class cShaderDataMaterialEnchantCraftIce : public cDDMaterialCtrl::cShaderDataMaterialEnchantCraft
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
        cShaderDataMaterialEnchantCraftIce();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantCraftThunder : public cDDMaterialCtrl::cShaderDataMaterialEnchantCraft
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
        cShaderDataMaterialEnchantCraftThunder();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantCraftHoly : public cDDMaterialCtrl::cShaderDataMaterialEnchantCraft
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
        cShaderDataMaterialEnchantCraftHoly();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantCraftDark : public cDDMaterialCtrl::cShaderDataMaterialEnchantCraft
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
        cShaderDataMaterialEnchantCraftDark();
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void setSpecularColor(MtColorHLS Color);
        void setReflectiveColor(MtColorHLS Color);
        void setAlbedoColor(MtColorHLS Color);
    private:
        f32 mSpecularIntencity;  // offset: 0x64
        f32 mReflectiveIntencity;  // offset: 0x68
        f32 mAlbedoIntencity;  // offset: 0x6c
        MtVector3 mSpecularColor;  // offset: 0x70
        MtVector3 mReflectiveColor;  // offset: 0x80
        MtVector3 mAlbedoColor;  // offset: 0x90
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialAlchemyShell : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialAlchemyShell();
        virtual ~cShaderDataMaterialAlchemyShell() {}
        virtual void update();  // vtable slot 7
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        void requestLevel(u32 level);
    private:
        MtVector3 mAlbedoColor;  // offset: 0x30
        MtVector4 mAlbedoBlendColor;  // offset: 0x40
        MtVector3 mSpecularColor;  // offset: 0x50
        MtVector3 mReflectiveColor;  // offset: 0x60
        MtVector3 mEmissionColor;  // offset: 0x70
        f32 mAlbedoBlendIntensity;  // offset: 0x80
        f32 mAlbedoIntensity;  // offset: 0x84
        f32 mSpecularIntensity;  // offset: 0x88
        f32 mReflectiveIntensity;  // offset: 0x8c
        f32 mEmissionIntensity;  // offset: 0x90
        f32 mPastFrame;  // offset: 0x94
        u32 mLevel;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialElementEnemy : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialElementEnemy();
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        void setEmissionColorHLS(MtColorHLS set);
        void setEmissionColorColor(MtColor&);
        void setEndEmissionIntensity(f32 set);
        MtColorHLS getEmissionColorHLS();
        MtColor getEmissionColorColor();
    private:
        MtVector3 mEmissionColor;  // offset: 0x30
        f32 mStartEmissionIntensity;  // offset: 0x40
        f32 mEndEmissionIntensity;  // offset: 0x44
        f32 mPastFrame;  // offset: 0x48
        f32 mAnimationFrame;  // offset: 0x4c
        f32 mInterpolateFrame;  // offset: 0x50
    public:
        static MyDTI DTI;
        static const u16 MATERIAL_ELEMENT_ENEMY_ID_START = 500;
        static const u16 MATERIAL_ELEMENT_ENEMY_ID_END = 520;
    };
public:
    class cShaderDataMaterialElementEnemyIce : public cDDMaterialCtrl::cShaderDataMaterialElementEnemy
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
        cShaderDataMaterialElementEnemyIce();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialElementEnemyThunder : public cDDMaterialCtrl::cShaderDataMaterialElementEnemy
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
        cShaderDataMaterialElementEnemyThunder();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialElementEnemyHoly : public cDDMaterialCtrl::cShaderDataMaterialElementEnemy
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
        cShaderDataMaterialElementEnemyHoly();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialElementEnemyDark : public cDDMaterialCtrl::cShaderDataMaterialElementEnemy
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
        cShaderDataMaterialElementEnemyDark();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialOmBlink : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataMaterialOmBlink();
        virtual ~cShaderDataMaterialOmBlink() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    private:
        f32 mPassageFrame;  // offset: 0x24
        f32 mLoopFrame;  // offset: 0x28
        f32 mIntensity;  // offset: 0x2c
    public:
        static MyDTI DTI;
        static const u32 TARGET_MATERIAL_ID = 0;
    };
public:
    class cShaderDataDamage : public cDDMaterialCtrl::cShaderData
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
        cShaderDataDamage();
        virtual ~cShaderDataDamage() {}
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual void setCommonCB(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 19
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual u32 getMyShaderMode();  // vtable slot 20
        f32 getAlphaClipThreshold();
        f32 getBlendAlphaThreshold();
        f32 getBlendAlphaBand();
        f32 getAlbedoBlendRate();
        f32 getEmissionFactor();
        void setAlphaClipThreshold(f32 set);
        void setBlendAlphaThreshold(f32 set);
        void setBlendAlphaBand(f32 set);
        void setAlbedoBlendRate(f32 set);
        void setEmissionFactor(f32);
    private:
        f32 mAlphaClipThreshold;  // offset: 0x24
        f32 mBlendAlphaThreshold;  // offset: 0x28
        f32 mBlendAlphaBand;  // offset: 0x2c
        f32 mAlbedoBlendRate;  // offset: 0x30
        f32 mEmissionFactor;  // offset: 0x34
    public:
        static MyDTI DTI;
        static const u32 SHADER_TARGET_MATERIAL_MAX_NUM = 8;
        static const u32 SHADER_MATERIAL_ID_DEFAULT = 255;
    };
public:
    class cShaderDataDamageDrawOn : public cDDMaterialCtrl::cShaderDataDamage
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
        virtual u32 getMyShaderMode();  // vtable slot 20
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataDead : public cDDMaterialCtrl::cShaderDataDamage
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
        cShaderDataDead();
        virtual ~cShaderDataDead() {}
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual u32 getMyShaderMode();  // vtable slot 20
        virtual bool isEnd();  // vtable slot 10
    private:
        f32 mPassageFrame;  // offset: 0x38
        bool mIsEnd;  // offset: 0x3c
    public:
        static MyDTI DTI;
        static const f32 ALL_USE_FRAME;
        static const f32 BLACK_USE_FRAME;
        static const f32 ALPHA_USE_FRAME;
        static const f32 CLIP_USE_FRAME;
    };
public:
    class cShaderDataBloodStain : public cDDMaterialCtrl::cShaderDataDamage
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
        cShaderDataBloodStain();
        virtual ~cShaderDataBloodStain() {}
        bool isBloodStainMild(u32 MaterialId);
        bool isBloodStainStrong(u32 MaterialId);
        virtual u32 getMyShaderMode();  // vtable slot 20
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void requestPhase(u32 phase);  // vtable slot 21
    private:
        u32 mPhase;  // offset: 0x38
    public:
        static MyDTI DTI;
        static const u32 PARAM_NUM = 2;
        static const u32 PHASE_NUM = 4;
        static const u16 MATERIAL_BLOOD_ID_START = 100;
        static const u16 MATERIAL_BLOOD_ID_END = 199;
        static const u16 MATERIAL_BLOOD_MILD_ID_START = 100;
        static const u16 MATERIAL_BLOOD_MILD_ID_END = 109;
        static const u16 MATERIAL_CAUSED_LOSS_ID_START = 400;
        static const u16 MATERIAL_CAUSED_LOSS_ID_END = 499;
        static const u16 MATERIAL_BLOOD_MILD_ID_START2 = 500;
        static const u16 MATERIAL_BLOOD_MILD_ID_END2 = 509;
        static const u16 MATERIAL_BLOOD_STRONG_ID1 = 110;
        static const u16 MATERIAL_BLOOD_STRONG_ID2 = 510;
    };
public:
    class cShaderDataHakuryuStone : public cDDMaterialCtrl::cShaderDataBloodStain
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
        cShaderDataHakuryuStone();
        virtual ~cShaderDataHakuryuStone() {}
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual u32 getMyShaderMode();  // vtable slot 20
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void requestPhase(u32 phase);  // vtable slot 21
    public:
        static MyDTI DTI;
        static const u32 PARAM_NUM = 2;
        static const u32 PHASE_NUM = 4;
    };
public:
    class cShaderDataFireDamage : public cDDMaterialCtrl::cShaderDataDamage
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
        cShaderDataFireDamage();
        virtual ~cShaderDataFireDamage() {}
        virtual u32 getMyShaderMode();  // vtable slot 20
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        void requestPhase(u32 phase);
    public:
        static MyDTI DTI;
        static const u32 PARAM_NUM = 2;
        static const u32 PHASE_NUM = 4;
    };
public:
    class cShaderDataMaterialEnchantFire : public cDDMaterialCtrl::cShaderDataMaterialEnchant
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
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataSdl : public cDDMaterialCtrl::cShaderDataMaterial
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
        cShaderDataSdl();
        virtual ~cShaderDataSdl();
        virtual void init(uBaseModel* bm, cBakeModel* pBakeModel, cDDMaterialCtrl* pMaterialCtrl);  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual void setCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 9
        virtual bool isSetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index);  // vtable slot 12
        virtual void copy(cDDMaterialCtrl::cShaderData* sd);  // vtable slot 11
        u32 getTargetArrayPos(cDDMaterialCtrl::TitleMaterial* pm);
        void allDelete();
        bool getTargetMaterialAll();
        bool getTargetChildAll();
        bool getUVTransformEnable();
        MtVector2 getUVOffset1(u32 index);
        MtVector2 getUVOffset2(u32 index);
        MtVector2 getUVScale1(u32 index);
        MtVector2 getUVScale2(u32 index);
        void setTargetMaterialAll(bool set);
        void setTargetChildAll(bool set);
        void setUVTransformEnable(bool set);
        void setUVOffset1(MtVector2& set, u32 index);
        void setUVOffset2(MtVector2& set, u32 index);
        void setUVScale1(MtVector2& set, u32 index);
        void setUVScale2(MtVector2& set, u32 index);
        cDDMaterialCtrl::cShaderDataSdlData* getSdlData(u32 index);
        void setSdlData(cDDMaterialCtrl::cShaderDataSdlData* set, u32 index);
        u32 getSdlDataNum();
        void setSdlDataNum(u32 set);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    private:
        bool mTargetMaterialAll;  // offset: 0x22
        bool mTargetChildAll;  // offset: 0x23
        bool mUVTransformEnable;  // offset: 0x24
        MtTypedArray<cDDMaterialCtrl::cShaderDataSdlData> mSdlData;  // offset: 0x28
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialEnchantCraftFire : public cDDMaterialCtrl::cShaderDataMaterialEnchantCraft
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
        cShaderDataMaterialEnchantCraftFire();
    public:
        static MyDTI DTI;
    };
public:
    class cShaderDataMaterialElementEnemyFire : public cDDMaterialCtrl::cShaderDataMaterialElementEnemy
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
        cShaderDataMaterialElementEnemyFire();
    public:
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
    cDDMaterialCtrl();
    virtual ~cDDMaterialCtrl();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void update();
    void setCommonState();
    void setCommonState(nDraw::Material* * pamaterial, const u32 num, rModel* pBaseModel);
    void setCommonState(nDraw::Material* pmaterial, rModel* pBaseModel, const u32 index);
    void setCacheNone();
    void setBaseShaderCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setShaderCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setClipCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setEmissionCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setTexBlendCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setOutlineCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setMaterialCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setAnimRetCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setAnimAdvCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setOldDataCommonState(TitleMaterial* pm, rModel* pBaseModel, const u32 index);
    void setControlEnable(u32 flag);
    u32 getControlEnable() const;
    void setBaseShaderMode(u32 mode);
    u32 getBaseShaderMode() const;
    void setShaderMode(u32 mode);
    u32 getShaderMode() const;
    void setClipMode(u32 mode);
    u32 getClipMode() const;
    void setEmissionMode(u32 mode);
    u32 getEmissionMode() const;
    void setTexBlendMode(u32 mode);
    u32 getTexBlendMode() const;
    void setOutlineMode(u32 mode);
    u32 getOutlineMode() const;
    void setOutlineModeFromSdl(u32 mode);
    void setMaterialMode(u32 mode);
    u32 getMaterialMode() const;
    void setDefaultMaterialMode(u32 set);
    void setOwnerModelKind(u32 set);
    void setDataMaterialDiffuseColor(const MtVector4& color);
    void setDataMaterialSpecularColor(const MtVector4& color);
    void resetDataMaterialDefaultColors();
    void getTargetModelArray(MtTypedArray<uDDOModel>* pTargetArray);
    void copyMode(uDDOModel* pObject, u32 mode);
    void copyModeToEquip(u32 mode);
    void copyDataToEquip(cShaderData* sd, u32 mode, u32 index);
    void setOwner(uBaseModel* pOwner);
    void setBakeModel(cBakeModel* pBakeModel);
    void init();
    void resetAllMode();
    cShaderData* getShaderData(u32 mode, u32 index);
    cShaderDataDamage* getDamageData();
    cShaderDataBloodStain* getBloodStainData();
    cShaderDataBloodStain* getHakuryuStoneData();
    cShaderDataFireDamage* getFireDamageData();
    cShaderDataDamage* getDeadData();
    cShaderDataOutline* getOutlineData();
    cShaderDataConstantMaterialColor* getConstantMaterialColor();
    cShaderDataMaterialAlchemyShell* getAlchemyShellData();
    cShaderDataMaterialToDefaultColor* getToDefaultData();
    cShaderDataAnimation* getAdvAnimData();
    cShaderDataAnimationToDefault* getRetAnimData();
    cShaderDataDamage* getBaseShaderData(u32 index);
    cShaderDataStatusAilments* getShaderData(u32 index);
    cShaderDataEmission* getEmissionData(u32 index);
    cShaderDataOutline* getOutlineData(u32 index);
    cShaderDataMaterial* getMaterialData(u32 index);
    void setBaseShaderData(cShaderDataDamage*, u32 index);
    void setShaderData(cShaderDataStatusAilments*, u32 index);
    void setEmissionData(cShaderDataEmission*, u32 index);
    void setOutlineData(cShaderDataOutline*, u32 index);
    void setMaterialData(cShaderDataMaterial*, u32 index);
    u32 getBaseShaderDataNum();
    u32 getShaderDataNum();
    u32 getEmissionDataNum();
    u32 getOutlineDataNum();
    u32 getMaterialDataNum();
    void setBaseShaderDataNum(u32 num);
    void setShaderDataNum(u32 num);
    void setEmissionDataNum(u32 num);
    void setOutlineDataNum(u32 num);
    void setMaterialDataNum(u32 num);
public:
    MtTypedArray<cShaderDataDamage> mBaseShaderData;  // offset: 0x8
    MtTypedArray<cShaderDataStatusAilments> mShaderData;  // offset: 0x28
    MtTypedArray<cShaderDataOutline> mOutlineData;  // offset: 0x48
    MtTypedArray<cShaderDataEmission> mEmissionData;  // offset: 0x68
    MtTypedArray<cShaderData> mClipData;  // offset: 0x88
    MtTypedArray<cShaderData> mTexBlendData;  // offset: 0xa8
    MtTypedArray<cShaderDataMaterial> mMaterialData;  // offset: 0xc8
    MtTypedArray<cShaderDataAnimation> mAnimAdvData;  // offset: 0xe8
    MtTypedArray<cShaderDataAnimationToDefault> mAnimRetData;  // offset: 0x108
    MtTypedArray<cShaderDataMaterialOldData> mOldData;  // offset: 0x128
    cShaderDataDamage mBaseShaderMode_DefaultDrawOff;  // offset: 0x148
    cShaderDataDamageDrawOn mBaseShaderMode_DefaultDrawOn;  // offset: 0x180
    cShaderDataDead mBaseShaderMode_BurnEM;  // offset: 0x1b8
    cShaderDataBloodStain mBaseShaderMode_BloodStain;  // offset: 0x1f8
    cShaderDataHakuryuStone mBaseShaderMode_HakuryuStone;  // offset: 0x238
    cShaderDataFireDamage mBaseShaderMode_FireDamage;  // offset: 0x278
    cShaderDataStatusAilments mShaderMode_ModeDefault;  // offset: 0x2b0
    cShaderDataFire mShaderMode_ModeFire;  // offset: 0x300
    cShaderDataFreeze mShaderMode_ModeFreeze;  // offset: 0x358
    cShaderDataGeneral mShaderMode_ModeGeneral;  // offset: 0x3a8
    cShaderDataWetOil mShaderMode_ModeWetOil;  // offset: 0x400
    cShaderDataStone mShaderMode_ModeStone;  // offset: 0x460
    cShaderDataGold mShaderMode_ModeGold;  // offset: 0x4b8
    cShaderDataErosion mShaderMode_ModeErosion;  // offset: 0x518
    cShaderDataOutline mOutlineMode_None;  // offset: 0x5a0
    cShaderDataOutlineOn mOutlineMode_Default;  // offset: 0x600
    cShaderDataOutlineOn mOutlineMode_Event;  // offset: 0x660
    cShaderDataEmission mEmissionMode_None;  // offset: 0x6c0
    cShaderDataEmissionEye mEmissionMode_Eye;  // offset: 0x740
    cShaderDataMaterialToDefaultColor mMaterialMode_Default;  // offset: 0x7c0
    cShaderDataMaterialColor mMaterialMode_Color;  // offset: 0x830
    cShaderDataMaterialDead mMaterialMode_Dead;  // offset: 0x890
    cShaderDataMaterialEnchantFire mMaterialMode_EnchantFire;  // offset: 0x8d0
    cShaderDataMaterialEnchantIce mMaterialMode_EnchantIce;  // offset: 0x950
    cShaderDataMaterialEnchantThunder mMaterialMode_EnchantThunder;  // offset: 0x9d0
    cShaderDataMaterialEnchantHoly mMaterialMode_EnchantHoly;  // offset: 0xa50
    cShaderDataMaterialEnchantDark mMaterialMode_EnchantDark;  // offset: 0xad0
    cShaderDataWaterColor mMaterialMode_WaterColor;  // offset: 0xb60
    cShaderDataConstantMaterialColor mMaterialMode_ConstantColor;  // offset: 0xba0
    cShaderDataMaterial mMaterialMode_NoUse_Animation;  // offset: 0xc00
    cShaderDataMaterial mMaterialMode_NoUse_AnimDefault;  // offset: 0xc28
    cShaderDataSdl mMaterialMode_SDL;  // offset: 0xc50
    cShaderDataMaterialEnchantCraftFire mMaterialMode_EnchantCraftFire;  // offset: 0xca0
    cShaderDataMaterialEnchantCraftIce mMaterialMode_EnchantCraftIce;  // offset: 0xd10
    cShaderDataMaterialEnchantCraftThunder mMaterialMode_EnchantCraftThunder;  // offset: 0xd80
    cShaderDataMaterialEnchantCraftHoly mMaterialMode_EnchantCraftHoly;  // offset: 0xdf0
    cShaderDataMaterialEnchantCraftDark mMaterialMode_EnchantCraftDark;  // offset: 0xe60
    cShaderDataMaterialAlchemyShell mMaterialMode_AlchemyShell;  // offset: 0xf00
    cShaderDataMaterialElementEnemyFire mMaterialMode_ElementEmFire;  // offset: 0xfa0
    cShaderDataMaterialElementEnemyIce mMaterialMode_ElementEmIce;  // offset: 0x1000
    cShaderDataMaterialElementEnemyThunder mMaterialMode_ElementEmThunder;  // offset: 0x1060
    cShaderDataMaterialElementEnemyHoly mMaterialMode_ElementEmHoly;  // offset: 0x10c0
    cShaderDataMaterialElementEnemyDark mMaterialMode_ElementEmDark;  // offset: 0x1120
    cShaderDataMaterialOmBlink mMaterialMode_OmBlink;  // offset: 0x1180
    cShaderDataAnimation mAnimAdvDataElement;  // offset: 0x11b0
    cShaderDataAnimationToDefault mAnimRetDataElement;  // offset: 0x11f8
    cShaderDataMaterialOldData mOldDataElement;  // offset: 0x1240
    u32 mControlEnable;  // offset: 0x1270
    u32 mBaseShaderMode;  // offset: 0x1274
    u32 mShaderMode;  // offset: 0x1278
    u32 mClipMode;  // offset: 0x127c
    u32 mEmissionMode;  // offset: 0x1280
    u32 mTexBlendMode;  // offset: 0x1284
    u32 mOutlineMode;  // offset: 0x1288
    u32 mMaterialMode;  // offset: 0x128c
    u32 mDefMaterialMode;  // offset: 0x1290
    u32 mOwnerModelKind;  // offset: 0x1294
    uBaseModel* mpOwner;  // offset: 0x1298
    cBakeModel* mpBakeModel;  // offset: 0x12a0
    static const SO_HANDLE outlineBlendType[4];
    static const SO_HANDLE outlineColorType[3];
    static const MtFloat3 outlineColorMaskType[3];
    static const MtFloat4 outlineBlendMaskType[4];
    static MyDTI DTI;
};

inline void* cDDMaterialCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cDDMaterialCtrl::getBaseShaderMode() const {
    return this->mBaseShaderMode;
}

inline u32 cDDMaterialCtrl::getShaderMode() const {
    return this->mShaderMode;
}

inline u32 cDDMaterialCtrl::getEmissionMode() const {
    return this->mEmissionMode;
}

inline u32 cDDMaterialCtrl::getOutlineMode() const {
    return this->mOutlineMode;
}

inline u32 cDDMaterialCtrl::getMaterialMode() const {
    return this->mMaterialMode;
}

inline u32 cDDMaterialCtrl::getBaseShaderDataNum() {
    return this->mBaseShaderData.::MtArray::mLength;
}

inline u32 cDDMaterialCtrl::getShaderDataNum() {
    return this->mShaderData.::MtArray::mLength;
}

inline u32 cDDMaterialCtrl::getEmissionDataNum() {
    return this->mEmissionData.::MtArray::mLength;
}

inline u32 cDDMaterialCtrl::getOutlineDataNum() {
    return this->mOutlineData.::MtArray::mLength;
}

inline u32 cDDMaterialCtrl::getMaterialDataNum() {
    return this->mMaterialData.::MtArray::mLength;
}

inline void* cDDMaterialCtrl::cShaderDataDamage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataDamage::cShaderDataDamage() {
    this->mBlendAlphaBand = 0.0f;
    this->mAlbedoBlendRate = 0.0f;
    this->mAlphaClipThreshold = 0.0f;
    this->mBlendAlphaThreshold = 0.0f;
    this->mEmissionFactor = 1.0f;
}

inline f32 cDDMaterialCtrl::cShaderDataDamage::getAlphaClipThreshold() {
    return this->mAlphaClipThreshold;
}

inline f32 cDDMaterialCtrl::cShaderDataDamage::getBlendAlphaThreshold() {
    return this->mBlendAlphaThreshold;
}

inline f32 cDDMaterialCtrl::cShaderDataDamage::getBlendAlphaBand() {
    return this->mBlendAlphaBand;
}

inline void cDDMaterialCtrl::cShaderDataDamage::setAlphaClipThreshold(f32 set) {
    this->mAlphaClipThreshold = set;
}

inline void cDDMaterialCtrl::cShaderDataDamage::setBlendAlphaThreshold(f32 set) {
    this->mBlendAlphaThreshold = set;
}

inline void cDDMaterialCtrl::cShaderDataDamage::setBlendAlphaBand(f32 set) {
    this->mBlendAlphaBand = set;
}

inline void cDDMaterialCtrl::cShaderDataDamage::setAlbedoBlendRate(f32 set) {
    this->mAlbedoBlendRate = set;
}

inline void* cDDMaterialCtrl::cShaderData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderData::cShaderData() {
    this->mIsCacheNone = false;
    this->mpMaterialCtrl = nullptr;
    this->mpBakeModel = nullptr;
    this->mpOwner = nullptr;
}

inline uBaseModel* cDDMaterialCtrl::cShaderData::getOwner() {
    return this->mpOwner;
}

inline bool cDDMaterialCtrl::cShaderData::getCacheFlag() {
    return this->mIsCacheNone;
}

inline void* cDDMaterialCtrl::cShaderDataStatusAilments::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 cDDMaterialCtrl::cShaderDataStatusAilments::getApplicateA() {
    return this->mApplicateA;
}

inline f32 cDDMaterialCtrl::cShaderDataStatusAilments::getFactorN() {
    return this->mFactorN;
}

inline f32 cDDMaterialCtrl::cShaderDataStatusAilments::getFactorS() {
    return this->mFactorS;
}

inline f32 cDDMaterialCtrl::cShaderDataStatusAilments::getResetFactorS() {
    return this->mResetFactorS;
}

inline f32 cDDMaterialCtrl::cShaderDataStatusAilments::getUVScale() {
    return this->mUVScale;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setFactorS(f32 set) {
    this->mFactorS = set;
}

inline sEffectExt::cStatusAilmentsTexture* cDDMaterialCtrl::cShaderDataStatusAilments::getStatusAilmentsTexture() {
    return this->mpTexture;
}

inline void* cDDMaterialCtrl::cShaderDataOutline::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cDDMaterialCtrl::cShaderDataOutline::getBlendType() {
    return this->mBlendType;
}

inline u32 cDDMaterialCtrl::cShaderDataOutline::getColorType() {
    return this->mColorType;
}

inline MtVector4 cDDMaterialCtrl::cShaderDataOutline::getOColor() {
    return this->mOColor;
}

inline MtVector4 cDDMaterialCtrl::cShaderDataOutline::getIColor() {
    return this->mIColor;
}

inline f32 cDDMaterialCtrl::cShaderDataOutline::getBalanceOffset() {
    return this->mBalanceOffset;
}

inline f32 cDDMaterialCtrl::cShaderDataOutline::getBalanceScale() {
    return this->mBalanceScale;
}

inline f32 cDDMaterialCtrl::cShaderDataOutline::getBalance() {
    return this->mBalance;
}

inline void cDDMaterialCtrl::cShaderDataOutline::setBlendType(u32 set) {
    this->mBlendType = set;
}

inline void cDDMaterialCtrl::cShaderDataOutline::setColorType(u32 set) {
    this->mColorType = set;
}

inline void cDDMaterialCtrl::cShaderDataOutline::setBalanceOffset(f32 set) {
    this->mBalanceOffset = set;
}

inline void cDDMaterialCtrl::cShaderDataOutline::setBalanceScale(f32 set) {
    this->mBalanceScale = set;
}

inline void cDDMaterialCtrl::cShaderDataOutline::setBalance(f32 set) {
    this->mBalance = set;
}

inline void* cDDMaterialCtrl::cShaderDataEmission::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataMaterial::cShaderDataMaterial() {
    this->mIsEnd = false;
}

inline void* cDDMaterialCtrl::cShaderDataAnimation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataAnimation::cShaderDataAnimation() {
    this->mAnimData.::MtArray::mpArray = nullptr;
    this->mAnimData.::MtArray::mBufsiz = 0;
    this->mAnimData.::MtArray::mLength = 0;
    this->mAnimData.::MtArray::mAutoDelete = true;
}

inline void* cDDMaterialCtrl::cShaderDataAnimation::cAnimData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataAnimation::cAnimData::cAnimData() {
    this->mAnimName[0] = 0;
    this->mCostFrame = 60.0f;
    this->mStartFrame = 0.0f;
    this->mMaterialId = 0;
}

inline void* cDDMaterialCtrl::cShaderDataAnimationToDefault::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataAnimationToDefault::~cShaderDataAnimationToDefault() {
}

inline void* cDDMaterialCtrl::cShaderDataMaterialOldData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataMaterialOldData::cShaderDataMaterialOldData() {
    this->mpBAlphaClipThreshold = nullptr;
}

inline cDDMaterialCtrl::cShaderDataMaterialOldData::~cShaderDataMaterialOldData() {
    if (this->mpBAlphaClipThreshold == nullptr) {
        return;
    }
    ::operator delete[](static_cast<void*>(this->mpBAlphaClipThreshold));
    this->mpBAlphaClipThreshold = nullptr;
}

inline void* cDDMaterialCtrl::cShaderDataDamageDrawOn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataDead::cShaderDataDead() {
    this->mPassageFrame = 0.0f;
    this->mIsEnd = false;
}

inline void* cDDMaterialCtrl::cShaderDataBloodStain::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataBloodStain::cShaderDataBloodStain() {
    this->mPhase = 0;
}

inline void* cDDMaterialCtrl::cShaderDataHakuryuStone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataHakuryuStone::cShaderDataHakuryuStone() {
}

inline void* cDDMaterialCtrl::cShaderDataFireDamage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataFireDamage::cShaderDataFireDamage() {
}

inline void* cDDMaterialCtrl::cShaderDataFire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataFreeze::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataGeneral::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataWetOil::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataStone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataGold::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataErosion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataOutlineOn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataEmissionEye::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataEmissionEye::cShaderDataEmissionEye() {
}

inline void* cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::cShaderDataMaterialToDefaultColor() {
    this->mPastFrame = 0.0f;
    this->mpAlbedoColor = nullptr;
    this->mpEmissionColor = nullptr;
    this->mpReflectiveColor = nullptr;
    this->mpAlbedoBlendColor = nullptr;
    this->mpSpecularColor = nullptr;
    this->mpDiffuseColor = nullptr;
    this->mEndFrame = 20.0f;
    this->mForceEquip = false;
    this->mIsCreateEnchantColor = false;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantFire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantIce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantDark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataWaterColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataWaterColor::cShaderDataWaterColor() {
    this->mpDefWaterColorTop = nullptr;
    this->mpDefReflectiveColor = nullptr;
    this->mpDefWaterColorBottom = nullptr;
}

inline cDDMaterialCtrl::cShaderDataWaterColor::~cShaderDataWaterColor() {
    if (this->mpDefWaterColorBottom != nullptr) {
        ::operator delete[](static_cast<void*>(this->mpDefWaterColorBottom));
        this->mpDefWaterColorBottom = nullptr;
    }
    if (this->mpDefReflectiveColor != nullptr) {
        ::operator delete[](static_cast<void*>(this->mpDefReflectiveColor));
        this->mpDefReflectiveColor = nullptr;
    }
    if (this->mpDefWaterColorTop == nullptr) {
        return;
    }
    ::operator delete[](static_cast<void*>(this->mpDefWaterColorTop));
    this->mpDefWaterColorTop = nullptr;
}

inline void* cDDMaterialCtrl::cShaderDataConstantMaterialColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataSdl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cDDMaterialCtrl::cShaderDataSdl::getTargetMaterialAll() {
    return this->mTargetMaterialAll;
}

inline bool cDDMaterialCtrl::cShaderDataSdl::getTargetChildAll() {
    return this->mTargetChildAll;
}

inline bool cDDMaterialCtrl::cShaderDataSdl::getUVTransformEnable() {
    return this->mUVTransformEnable;
}

inline void cDDMaterialCtrl::cShaderDataSdl::setTargetMaterialAll(bool set) {
    this->mTargetMaterialAll = set;
}

inline void cDDMaterialCtrl::cShaderDataSdl::setTargetChildAll(bool set) {
    this->mTargetChildAll = set;
}

inline void cDDMaterialCtrl::cShaderDataSdl::setUVTransformEnable(bool set) {
    this->mUVTransformEnable = set;
}

inline u32 cDDMaterialCtrl::cShaderDataSdl::getSdlDataNum() {
    return this->mSdlData.::MtArray::mLength;
}

inline void* cDDMaterialCtrl::cShaderDataSdlData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataSdlData::cShaderDataSdlData() {
    this->mTargetMaterialId = 0;
    this->mVtxDispStart = 0.0f;
    this->mVtxDispScale = 0.0f;
    this->mTransparency = 0.0f;
    this->mShininess = 0.0f;
    this->mDetailNormalUVScale = 0.0f;
    this->mDetailNormalPower = 0.0f;
    this->mUVTransForm2Scale.x = 0.0f;
    this->mUVTransForm2Scale.y = 0.0f;
    this->mUVTransForm1Scale.x = 0.0f;
    this->mUVTransForm1Scale.y = 0.0f;
    this->mUVTransForm0Scale.x = 0.0f;
    this->mUVTransForm0Scale.y = 0.0f;
    this->mUVTransForm2Offset.x = 0.0f;
    this->mUVTransForm2Offset.y = 0.0f;
    this->mUVTransForm1Offset.x = 0.0f;
    this->mUVTransForm1Offset.y = 0.0f;
    this->mUVTransForm0Offset.x = 0.0f;
    this->mUVTransForm0Offset.y = 0.0f;
    this->mVtxDispScale2 = 0.0f;
    this->mBEmissionFactor = 0.0f;
    this->mVtxDispStart2 = 0.0f;
    this->mBBlendMapColor.z = 0.0f;
    this->mBBlendMapColor.pad_ = 0.0f;
    this->mBBlendMapColor.x = 0.0f;
    this->mBBlendMapColor.y = 0.0f;
    this->mBBlendAlphaThreshold = 0.0f;
    this->mBAlbedoBlendRate = 0.0f;
    this->mBAlphaClipThreshold = 0.0f;
    this->mBBlendAlphaBand = 0.0f;
    this->mReflectiveColor.z = 0.0f;
    this->mReflectiveColor.pad_ = 0.0f;
    this->mReflectiveColor.x = 0.0f;
    this->mReflectiveColor.y = 0.0f;
    this->mEmissionColor.z = 0.0f;
    this->mEmissionColor.pad_ = 0.0f;
    this->mEmissionColor.x = 0.0f;
    this->mEmissionColor.y = 0.0f;
    this->mSpecularColor.z = 0.0f;
    this->mSpecularColor.pad_ = 0.0f;
    this->mSpecularColor.x = 0.0f;
    this->mSpecularColor.y = 0.0f;
    this->mDiffuseColor.z = 0.0f;
    this->mDiffuseColor.pad_ = 0.0f;
    this->mDiffuseColor.x = 0.0f;
    this->mDiffuseColor.y = 0.0f;
    this->mAlbedoColor.z = 0.0f;
    this->mAlbedoColor.pad_ = 0.0f;
    this->mAlbedoColor.x = 0.0f;
    this->mAlbedoColor.y = 0.0f;
}

inline u32 cDDMaterialCtrl::cShaderDataSdlData::getTargetMaterialId() {
    return this->mTargetMaterialId;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Offset() {
    return this->mUVTransForm0Offset;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Offset() {
    return this->mUVTransForm1Offset;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Offset() {
    return this->mUVTransForm2Offset;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm0Scale() {
    return this->mUVTransForm0Scale;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm1Scale() {
    return this->mUVTransForm1Scale;
}

inline MtVector2 cDDMaterialCtrl::cShaderDataSdlData::getUVTransForm2Scale() {
    return this->mUVTransForm2Scale;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalUVScale() {
    return this->mDetailNormalUVScale;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getDetailNormalPower() {
    return this->mDetailNormalPower;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getTransparency() {
    return this->mTransparency;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getShininess() {
    return this->mShininess;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getAlbedoColor() {
    return this->mAlbedoColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getDiffuseColor() {
    return this->mDiffuseColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getSpecularColor() {
    return this->mSpecularColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getEmissionColor() {
    return this->mEmissionColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getReflectiveColor() {
    return this->mReflectiveColor;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getBAlphaClipThreshold() {
    return this->mBAlphaClipThreshold;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaBand() {
    return this->mBBlendAlphaBand;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getBBlendAlphaThreshold() {
    return this->mBBlendAlphaThreshold;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getBAlbedoBlendRate() {
    return this->mBAlbedoBlendRate;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataSdlData::getBBlendMapColor() {
    return this->mBBlendMapColor;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getEmissionFactor() {
    return this->mBEmissionFactor;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart() {
    return this->mVtxDispStart;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale() {
    return this->mVtxDispScale;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getVtxDispStart2() {
    return this->mVtxDispStart2;
}

inline f32 cDDMaterialCtrl::cShaderDataSdlData::getVtxDispScale2() {
    return this->mVtxDispScale2;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setTargetMaterialId(u32 set) {
    this->mTargetMaterialId = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Offset(MtVector2& set) {
    this->mUVTransForm0Offset.x = set.x;
    this->mUVTransForm0Offset.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Offset(MtVector2& set) {
    this->mUVTransForm1Offset.x = set.x;
    this->mUVTransForm1Offset.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Offset(MtVector2& set) {
    this->mUVTransForm2Offset.x = set.x;
    this->mUVTransForm2Offset.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm0Scale(MtVector2& set) {
    this->mUVTransForm0Scale.x = set.x;
    this->mUVTransForm0Scale.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm1Scale(MtVector2& set) {
    this->mUVTransForm1Scale.x = set.x;
    this->mUVTransForm1Scale.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setUVTransForm2Scale(MtVector2& set) {
    this->mUVTransForm2Scale.x = set.x;
    this->mUVTransForm2Scale.y = set.y;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalUVScale(f32 set) {
    this->mDetailNormalUVScale = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setDetailNormalPower(f32 set) {
    this->mDetailNormalPower = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setTransparency(f32 set) {
    this->mTransparency = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setShininess(f32 set) {
    this->mShininess = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setBAlphaClipThreshold(f32 set) {
    this->mBAlphaClipThreshold = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaBand(f32 set) {
    this->mBBlendAlphaBand = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setBBlendAlphaThreshold(f32 set) {
    this->mBBlendAlphaThreshold = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setBAlbedoBlendRate(f32 set) {
    this->mBAlbedoBlendRate = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setEmissionFactor(f32 set) {
    this->mBEmissionFactor = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart(f32 set) {
    this->mVtxDispStart = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale(f32 set) {
    this->mVtxDispScale = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setVtxDispStart2(f32 set) {
    this->mVtxDispStart2 = set;
}

inline void cDDMaterialCtrl::cShaderDataSdlData::setVtxDispScale2(f32 set) {
    this->mVtxDispScale2 = set;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::cShaderDataMaterialAlchemyShell() {
    this->mAlbedoColor.x = 1.0f;
    this->mAlbedoColor.y = 1.0f;
    this->mAlbedoColor.z = 1.0f;
    this->mAlbedoColor.pad_ = 0.0f;
    this->mAlbedoBlendColor.x = 1.0f;
    this->mAlbedoBlendColor.y = 1.0f;
    this->mAlbedoBlendColor.z = 1.0f;
    this->mAlbedoBlendColor.w = 1.0f;
    this->mSpecularColor.x = 1.0f;
    this->mSpecularColor.y = 1.0f;
    this->mSpecularColor.z = 1.0f;
    this->mSpecularColor.pad_ = 0.0f;
    this->mEmissionColor.x = 1.0f;
    this->mEmissionColor.y = 1.0f;
    this->mEmissionColor.z = 1.0f;
    this->mEmissionColor.pad_ = 0.0f;
    this->mReflectiveColor.x = 1.0f;
    this->mReflectiveColor.y = 1.0f;
    this->mReflectiveColor.z = 1.0f;
    this->mReflectiveColor.pad_ = 0.0f;
    this->mAlbedoBlendIntensity = 1.0f;
    this->mAlbedoIntensity = 1.0f;
    this->mSpecularIntensity = 1.0f;
    this->mReflectiveIntensity = 1.0f;
    this->mEmissionIntensity = 1.0f;
    this->mPastFrame = 0.0f;
    this->mLevel = 0;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialOmBlink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDMaterialCtrl::cShaderDataMaterialOmBlink::cShaderDataMaterialOmBlink() {
    this->mPassageFrame = 0.0f;
    this->mLoopFrame = 30.0f;
    this->mIntensity = 1.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cBakeModel.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterialStdEst.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"

template <typename T>
T cDDMaterialCtrl::cShaderDataAnimation::calcCBValue(const T& valueEnd, const T& valueNow, f32 CostFrame) {
    T valueSet = valueEnd - valueNow;
    if (CostFrame <= 0.0f) {
        return valueEnd;
    }
    valueSet = valueSet / CostFrame;
    return valueNow + valueSet;
}

#include <algorithm>
#include <string.h>
inline cDDMaterialCtrl::cShaderDataAnimation* cDDMaterialCtrl::getAdvAnimData() {
    return mAnimAdvData.at(0);
}

inline cDDMaterialCtrl::cShaderDataBloodStain* cDDMaterialCtrl::getBloodStainData() {
    return static_cast<cShaderDataBloodStain*>(mBaseShaderData.at(3));
}

inline cDDMaterialCtrl::cShaderDataConstantMaterialColor* cDDMaterialCtrl::getConstantMaterialColor() {
    // unproven
    return static_cast<cShaderDataConstantMaterialColor*>(mMaterialData.at(9));
}

inline cDDMaterialCtrl::cShaderDataBloodStain* cDDMaterialCtrl::getHakuryuStoneData() {
    return static_cast<cShaderDataBloodStain*>(mBaseShaderData.at(4));
}

__attribute__((used)) inline cDDMaterialCtrl::cShaderDataMaterial* cDDMaterialCtrl::getMaterialData(u32 index) {
    return mMaterialData.at(index);
}

inline cDDMaterialCtrl::cShaderDataOutline* cDDMaterialCtrl::getOutlineData() {
    return mOutlineData.at(1);
}

inline cDDMaterialCtrl::cShaderDataAnimationToDefault* cDDMaterialCtrl::getRetAnimData() {
    return mAnimRetData.at(0);
}

inline cDDMaterialCtrl::cShaderData* cDDMaterialCtrl::getShaderData(u32 mode, u32 index) {
    switch (mode) {
    case 6:
        if (index < mMaterialData.length()) {
            return mMaterialData.at(index);
        }
        break;
    }
    return nullptr;
}

inline cDDMaterialCtrl::cShaderDataMaterialToDefaultColor* cDDMaterialCtrl::getToDefaultData() {
    return static_cast<cShaderDataMaterialToDefaultColor*>(mMaterialData[0]);
}

inline void cDDMaterialCtrl::setAnimAdvCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    mAnimAdvData.at(0)->setCommonState(pm, pBaseModel, index);
}

inline void cDDMaterialCtrl::setAnimRetCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    mAnimRetData.at(0)->setCommonState(pm, pBaseModel, index);
}

inline void cDDMaterialCtrl::setBakeModel(cBakeModel* pBakeModel) {
    this->mpBakeModel = pBakeModel;
}

inline void cDDMaterialCtrl::setBaseShaderCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if ((mControlEnable & CONTROL_TYPE_BURN) && mBaseShaderMode <= 5) {
        mBaseShaderData.at(mBaseShaderMode)->setCommonState(pm, pBaseModel, index);
    }
}

inline void cDDMaterialCtrl::setDefaultMaterialMode(u32 set) {
    this->mDefMaterialMode = set;
}

inline void cDDMaterialCtrl::setEmissionCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if ((mControlEnable & CONTROL_TYPE_EMISSION) && mEmissionMode <= 1) {
        mEmissionData.at(mEmissionMode)->setCommonState(pm, pBaseModel, index);
    }
}

inline void cDDMaterialCtrl::setMaterialCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if ((mControlEnable & CONTROL_TYPE_MATERIAL) && mMaterialMode <= 24) {
        mMaterialData.at(mMaterialMode)->setCommonState(pm, pBaseModel, index);
    }
}

inline void cDDMaterialCtrl::setOldDataCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    mOldData.at(0)->setCommonState(pm, pBaseModel, index);
}

inline void cDDMaterialCtrl::setOutlineCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if ((mControlEnable & CONTROL_TYPE_OUTLINE) && mOutlineMode <= 2) {
        mOutlineData.at(mOutlineMode)->setCommonState(pm, pBaseModel, index);
    }
}

inline void cDDMaterialCtrl::setOwner(uBaseModel* pOwner) {
    mpOwner = pOwner;
}

inline void cDDMaterialCtrl::setOwnerModelKind(u32 set) {
    mOwnerModelKind |= set;
}

inline void cDDMaterialCtrl::setShaderCommonState(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    if ((mControlEnable & CONTROL_TYPE_FREEZE) && mShaderMode <= 7) {
        mShaderData.at(mShaderMode)->setCommonState(pm, pBaseModel, index);
    }
}

inline f32 cDDMaterialCtrl::cShaderData::convertRGBtoHLSRev(MtVector3& col, MtColorHLS* RetHLS) {
    MtVector3 SpeBuff0 = col;
    f32 Max = std::max(SpeBuff0.x, SpeBuff0.y);
    Max = std::max(Max, SpeBuff0.z);
    if (Max > 1.0f) {
        SpeBuff0 = SpeBuff0 * (1.0f / Max);
    } else {
        Max = 1.0f;
    }
    MtColorF SpeBuff1(SpeBuff0.x, SpeBuff0.y, SpeBuff0.z);
    MtColorHLS SpeBuff2 = MtColorHLS::fromRGB(SpeBuff1);
    *RetHLS = SpeBuff2;
    return Max;
}

inline cDDMaterialCtrl::TitleMaterial* cDDMaterialCtrl::cShaderData::getMaterial(u32 index) {
    nDraw::Material* mrl;
    if (mpBakeModel != nullptr) {
        mrl = mpBakeModel->getMaterial(index);
    } else {
        mrl = mpOwner->getMaterial(index);
    }
    return (mrl != nullptr && mrl->cast(TitleMaterial::DTI) != nullptr) ? static_cast<TitleMaterial*>(mrl) : nullptr;
}

inline u32 cDDMaterialCtrl::cShaderData::getMaterialNum() {
    if (mpBakeModel != nullptr) {
        return mpBakeModel->getMaterialNum();
    }
    if (mpOwner != nullptr) {
        return mpOwner->getMaterialNum();
    }
    return 0;
}

inline cDDMaterialCtrl* cDDMaterialCtrl::cShaderData::getRootMaterialCtrl() {
    return mpMaterialCtrl;
}

inline bool cDDMaterialCtrl::cShaderData::isLastMaterial(cDDMaterialCtrl::TitleMaterial* pm) {
    return getMaterial(getMaterialNum() - 1) == pm;
}

inline void cDDMaterialCtrl::cShaderData::setCacheFlag(bool set) {
    mIsCacheNone = set;
}

inline const nDraw::Material* cDDMaterialCtrl::cShaderDataAnimation::getResMaterial(cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index) {
    return pBaseModel->getMaterial(index);
}

inline s32 cDDMaterialCtrl::cShaderDataAnimation::cAnimData::getCostFrame() {
    return static_cast<s32>(mCostFrame);
}

inline u32 cDDMaterialCtrl::cShaderDataAnimation::cAnimData::getMaterialId() {
    // unproven
    return this->mMaterialId;
}

inline MT_STR cDDMaterialCtrl::cShaderDataAnimation::cAnimData::getNextAnimationName() {
    return this->mAnimName;
}

inline s32 cDDMaterialCtrl::cShaderDataAnimation::cAnimData::getStartFrame() {
    return static_cast<s32>(mStartFrame);
}

inline void cDDMaterialCtrl::cShaderDataAnimation::cAnimData::setCostFrame(f32 set) {
    this->mCostFrame = set;
}

inline void cDDMaterialCtrl::cShaderDataAnimation::cAnimData::setMaterialId(u32 set) {
    this->mMaterialId = set;
}

inline void cDDMaterialCtrl::cShaderDataAnimation::cAnimData::setNextAnimationName(MT_CTSTR AnimName) {
    strcpy(this->mAnimName, AnimName);
}

inline void cDDMaterialCtrl::cShaderDataAnimation::cAnimData::setStartFrame(f32 set) {
    this->mStartFrame = set;
}

inline cDDMaterialCtrl::cShaderDataAnimationToDefault::cShaderDataAnimationToDefault() {
    // unproven
}

inline void* cDDMaterialCtrl::cShaderDataAnimationToDefault::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimationToDefault::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataAnimationToDefault::DTI.::MtDTI::getID());
}

inline bool cDDMaterialCtrl::cShaderDataBloodStain::isBloodStainMild(u32 MaterialId) {
    if (MaterialId >= 100 && MaterialId <= 109) {
        return true;
    }
    if (MaterialId >= 500 && MaterialId <= 509) {
        return true;
    }
    return false;
}

inline cDDMaterialCtrl::cShaderDataConstantMaterialColor::cShaderDataConstantMaterialColor() {
    // unproven
}

inline void* cDDMaterialCtrl::cShaderDataConstantMaterialColor::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataConstantMaterialColor::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataConstantMaterialColor::DTI.::MtDTI::getID());
}

inline cDDMaterialCtrl::cShaderDataFire::cShaderDataFire() {
    MtFloat2 SetUVOffset = MtFloat2::Zero;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.0f);
    mPassageFrame = 0.0f;
    mLoopFrame = 20.0f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::FIRE));
}

inline void* cDDMaterialCtrl::cShaderDataFire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFire::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataFire::DTI.::MtDTI::getID());
}

inline cDDMaterialCtrl::cShaderDataFreeze::cShaderDataFreeze() {
    MtFloat2 SetUVOffset = MtFloat2::Zero;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.0f);
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::FREEZE));
}

inline void* cDDMaterialCtrl::cShaderDataFreeze::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFreeze::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataFreeze::DTI.::MtDTI::getID());
}

inline cDDMaterialCtrl::cShaderDataGeneral::cShaderDataGeneral() {
    MtFloat2 SetUVOffset = MtFloat2::Zero;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.0f);
    mUVScrSpeed = 0.008f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::GENERAL));
}

inline void* cDDMaterialCtrl::cShaderDataGeneral::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataGeneral::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataGeneral::DTI.::MtDTI::getID());
}

inline cDDMaterialCtrl::cShaderDataGold::cShaderDataGold() {
    MtFloat2 SetUVOffset = MtFloat2::Zero;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.5f);
    mPassageFrame = 0.0f;
    MAX_FRAME = 300.0f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::GOLD));
}

inline void* cDDMaterialCtrl::cShaderDataGold::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataGold::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataGold::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataGold::setPassageFrame(f32 set) {
    mPassageFrame = set;
}

inline cDDMaterialCtrl::cShaderDataMaterialColor::cShaderDataMaterialColor() {
    mTargetAll = true;
    mDiffuseColorRate = 0.0f;
    mSpecularColorRate = 0.0f;
    mDiffuseColor = MtVector4(MtVector3::Zero, 1.0f);
    mSpecularColor = MtVector4(MtVector3::Zero, 1.0f);
}

inline void cDDMaterialCtrl::cShaderDataMaterialColor::setDiffuse(const MtVector4& color, f32 rate) {
    // unproven
    mDiffuseColor = color;
    mDiffuseColorRate = rate;
    setCacheFlag(true);
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::setEmissionColorHLS(MtColorHLS set) {
    MtColor ColRGB = set.toRGB();
    mEmissionColor = MtVector3(ColRGB.r, ColRGB.g, ColRGB.b);
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::setEndEmissionIntensity(f32 set) {
    mEndEmissionIntensity = set;
}

inline cDDMaterialCtrl::cShaderDataMaterialEnchant::cShaderDataMaterialEnchant() : mFoundationAlbedoBlendColor(1.0f, 1.0f, 1.0f, 1.0f), mFoundationSpecularColor(1.0f, 1.0f, 1.0f), mFoundationReflectiveColor(1.0f, 1.0f, 1.0f), mFoundationEmissionColor(1.0f, 1.0f, 1.0f) {
    mPassageFrame = 0.0f;
}

inline MtVector4 cDDMaterialCtrl::cShaderDataMaterialEnchant::getFoundationAlbedoBlendColor() {
    return mFoundationAlbedoBlendColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataMaterialEnchant::getFoundationEmissionColor() {
    return mFoundationEmissionColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataMaterialEnchant::getFoundationReflectiveColor() {
    return mFoundationReflectiveColor;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataMaterialEnchant::getFoundationSpecularColor() {
    return mFoundationSpecularColor;
}

inline f32 cDDMaterialCtrl::cShaderDataMaterialEnchant::getPassageFrame() {
    return mPassageFrame;
}

inline MtVector3 cDDMaterialCtrl::cShaderDataMaterialEnchant::makeEnchantColor(cDDMaterialCtrl::cShaderDataMaterialEnchant::CALC_DATA_TABLEv3* cdt) {
    MtColorF StaColColF = cdt->StaColHLS.toRGB();
    MtVector3 StaColRGB(StaColColF.r, StaColColF.g, StaColColF.b);
    f32 Judge = std::max(std::max(StaColColF.r, StaColColF.g), StaColColF.b);
    f32 PassageFrame = getPassageFrame();
    if (Judge == 0.0f && PassageFrame == 0.0f) {
        PassageFrame += 1.0f;
    }
    MtColorF Buffer = cdt->EndColHLS.toRGB();
    MtVector3 EndColor(Buffer.r, Buffer.g, Buffer.b);
    MtVector3 StaColor = StaColRGB;
    f32 HUseFrame = 30.0f;
    MtVector3 AddColor = (EndColor - StaColor) * (1.0f / HUseFrame);
    MtVector3 SetColor;
    if (PassageFrame >= HUseFrame) {
        SetColor = EndColor - AddColor * (PassageFrame - HUseFrame);
    } else {
        SetColor = StaColor + AddColor * PassageFrame;
    }
    f32 SetInt = cdt->EndIntensity - cdt->StaIntensity;
    SetInt *= 1.0f / HUseFrame;
    if (PassageFrame >= HUseFrame) {
        SetInt = cdt->EndIntensity - SetInt * (PassageFrame - HUseFrame);
    } else {
        SetInt = cdt->StaIntensity + SetInt * PassageFrame;
    }
    return SetColor * SetInt;
}

inline MtVector4 cDDMaterialCtrl::cShaderDataMaterialEnchant::makeEnchantColor(cDDMaterialCtrl::cShaderDataMaterialEnchant::CALC_DATA_TABLEv4* cdt) {
    CALC_DATA_TABLEv3 cdt3;
    cdt3.EndColHLS = cdt->EndColHLS;
    cdt3.StaColHLS = cdt->StaColHLS;
    cdt3.EndIntensity = cdt->EndIntensity;
    cdt3.StaIntensity = cdt->StaIntensity;
    MtVector4 ret(makeEnchantColor(&cdt3), 1.0f);
    return ret;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchant::setFoundationAlbedoBlendColor(MtVector4& set) {
    mFoundationAlbedoBlendColor = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchant::setFoundationEmissionColor(MtVector3& set) {
    mFoundationEmissionColor = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchant::setFoundationReflectiveColor(MtVector3& set) {
    mFoundationReflectiveColor = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchant::setFoundationSpecularColor(MtVector3& set) {
    mFoundationSpecularColor = set;
}

inline cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::cShaderDataMaterialEnchantCraft() {
    mAlbedoBlendColor = MtVector4::Identity;
    mEmissionColor = MtVector4::Identity;
    mChangeFrame = 20.0f;
    mStayFrame = 40.0f;
    mPastFrame = 0.0f;
    mAlbedoIntensity = 6.0f;
    mEmissionIntensity = 80.0f;
}

inline f32 cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::getCoef() {
    f32 Coef = 0.0f;
    if (mPastFrame <= mChangeFrame) {
        Coef = mPastFrame / mChangeFrame;
    } else if (mPastFrame > mChangeFrame && mPastFrame <= mChangeFrame * 2.0f) {
        Coef = 1.0f - (mPastFrame - mChangeFrame) / mChangeFrame;
    }
    return Coef;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::setAlbedoBlendColor(MtColorHLS Color) {
    f32 Scal = mAlbedoIntensity / 255.0f;
    MtColor ColRGB = Color.toRGB();
    mAlbedoBlendColor = MtVector4(Scal * ColRGB.r, Scal * ColRGB.g, Scal * ColRGB.b, 1.0f);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::setEmissionColor(MtColorHLS Color) {
    f32 Scal = mEmissionIntensity / 255.0f;
    MtColor ColRGB = Color.toRGB();
    mEmissionColor = MtVector3(Scal * ColRGB.r, Scal * ColRGB.g, Scal * ColRGB.b);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::setEmissionIntensity(f32 set) {
    mEmissionIntensity = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::setAlbedoColor(MtColorHLS Color) {
    f32 Scal = mAlbedoIntencity / 255.0f;
    MtColor ColRGB = Color.toRGB();
    mAlbedoColor = MtVector3(Scal * ColRGB.r, Scal * ColRGB.g, Scal * ColRGB.b);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::setReflectiveColor(MtColorHLS Color) {
    f32 Scal = mReflectiveIntencity / 255.0f;
    MtColor ColRGB = Color.toRGB();
    mReflectiveColor = MtVector3(Scal * ColRGB.r, Scal * ColRGB.g, Scal * ColRGB.b);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::setSpecularColor(MtColorHLS Color) {
    f32 Scal = mSpecularIntencity / 255.0f;
    MtColor ColRGB = Color.toRGB();
    mSpecularColor = MtVector4(Scal * ColRGB.r, Scal * ColRGB.g, Scal * ColRGB.b, 1.0f);
}

inline cDDMaterialCtrl::cShaderDataMaterialEnchantDark::cShaderDataMaterialEnchantDark() {
    mFoundationAlbedoColor = MtVector3(1.0f, 1.0f, 1.0f);
}

inline MtVector3 cDDMaterialCtrl::cShaderDataMaterialEnchantDark::getFoundationAlbedoColor() {
    return mFoundationAlbedoColor;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantDark::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantDark::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantDark::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantDark::setFoundationAlbedoColor(MtVector3& set) {
    mFoundationAlbedoColor = set;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantFire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantFire::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantFire::DTI.::MtDTI::getID());
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::DTI.::MtDTI::getID());
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantIce::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantIce::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantIce::DTI.::MtDTI::getID());
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::DTI.::MtDTI::getID());
}

inline bool cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::isCreateEnchantColor() {
    return mIsCreateEnchantColor;
}

inline void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setEndFrame(f32 set) {
    mEndFrame = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setForceEquip(bool set) {
    this->mForceEquip = set;
}

inline void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setVectorF_FromCdt(cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::CALC_DATA_TABLEv3* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct) {
    MtVector3 color = getVectorF_FromCdt(cdt, pm, pBaseModel, index, pct);
    const SV_HANDLE handle = cdt->mSoHandle;
    if (cdt->mIsCB) {
        pct->setVectorF(handle, color);
    } else {
        pm->setVectorF(handle, color);
    }
}

inline void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::setVectorF_FromCdt(cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::CALC_DATA_TABLEv4* cdt, cDDMaterialCtrl::TitleMaterial* pm, rModel* pBaseModel, const u32 index, nDraw::ConstantTable* pct) {
    MtVector4 color = getVectorF_FromCdt(cdt, pm, pBaseModel, index, pct);
    pm->setVectorF(0x5b804c01u, color);
}

inline cDDMaterialCtrl::cShaderDataOutline::cShaderDataOutline() {
    mBlendType = 0;
    mColorType = 0;
    mOColor = MtVector4(0.95f, 0.85f, 0.5f, 1.0f);
    mIColor = MtVector4(0.15f, 0.25f, 0.75f, 1.0f);
    mBalanceOffset = 0.0f;
    mBalanceScale = 1.0f;
    mBalance = 5.0f;
}

inline MtAllocator* cDDMaterialCtrl::cShaderDataOutline::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataOutline::DTI);
}

inline void* cDDMaterialCtrl::cShaderDataOutline::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataOutline::DTI.getID());
}

__attribute__((used)) inline void cDDMaterialCtrl::cShaderDataOutline::setIColor(MtVector4& set) {
    mIColor = set;
}

__attribute__((used)) inline void cDDMaterialCtrl::cShaderDataOutline::setOColor(MtVector4& set) {
    mOColor = set;
}

inline cDDMaterialCtrl::cShaderDataOutlineOn::cShaderDataOutlineOn() {
    // unproven
}

inline MtAllocator* cDDMaterialCtrl::cShaderDataOutlineOn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataOutlineOn::DTI);
}

inline void* cDDMaterialCtrl::cShaderDataOutlineOn::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataOutlineOn::DTI.getID());
}

inline cDDMaterialCtrl::cShaderDataSdl::cShaderDataSdl() : mTargetMaterialAll(false), mTargetChildAll(false), mUVTransformEnable(false) {
}

inline void* cDDMaterialCtrl::cShaderDataSdl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataSdl::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataSdl::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataSdlData::copy(cDDMaterialCtrl::cShaderDataSdlData* sdsd) {
    mTargetMaterialId = sdsd->getTargetMaterialId();
    mUVTransForm0Offset = sdsd->getUVTransForm0Offset();
    mUVTransForm1Offset = sdsd->getUVTransForm1Offset();
    mUVTransForm2Offset = sdsd->getUVTransForm2Offset();
    mUVTransForm0Scale = sdsd->getUVTransForm0Scale();
    mUVTransForm1Scale = sdsd->getUVTransForm1Scale();
    mUVTransForm2Scale = sdsd->getUVTransForm2Scale();
    mDetailNormalUVScale = sdsd->getDetailNormalUVScale();
    mDetailNormalPower = sdsd->getDetailNormalPower();
    mTransparency = sdsd->getTransparency();
    mShininess = sdsd->getShininess();
    mAlbedoColor = sdsd->getAlbedoColor();
    mDiffuseColor = sdsd->getDiffuseColor();
    mSpecularColor = sdsd->getSpecularColor();
    mEmissionColor = sdsd->getEmissionColor();
    mReflectiveColor = sdsd->getReflectiveColor();
    mBAlphaClipThreshold = sdsd->getBAlphaClipThreshold();
    mBBlendAlphaBand = sdsd->getBBlendAlphaBand();
    mBBlendAlphaThreshold = sdsd->getBBlendAlphaThreshold();
    mBAlbedoBlendRate = sdsd->getBAlbedoBlendRate();
    mBBlendMapColor = sdsd->getBBlendMapColor();
    mBEmissionFactor = sdsd->getEmissionFactor();
    mVtxDispStart = sdsd->getVtxDispStart();
    mVtxDispScale = sdsd->getVtxDispScale();
    mVtxDispStart2 = sdsd->getVtxDispStart2();
    mVtxDispScale2 = sdsd->getVtxDispScale2();
}

inline cDDMaterialCtrl::cShaderDataStatusAilments::cShaderDataStatusAilments() {
    mApplicateA = 0.0f;
    mFactorN = 0.0f;
    mFactorS = 0.0f;
    mUVOffset = MtFloat2::One;
    mUVScale = 1.0f;
    mResetFactorS = 0.0f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::FREEZE));
    mIsEnd = false;
}

inline MtFloat2 cDDMaterialCtrl::cShaderDataStatusAilments::getUVOffset() {
    return mUVOffset;
}

inline void* cDDMaterialCtrl::cShaderDataStatusAilments::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataStatusAilments::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataStatusAilments::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setApplicateA(f32 set) {
    this->mApplicateA = set;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setFactorN(f32 set) {
    this->mFactorN = set;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setResetFactorS(f32 set) {
    mResetFactorS = set;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setStatusAilmentsTexture(sEffectExt::cStatusAilmentsTexture* set) {
    this->mpTexture = set;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setUVOffset(MtFloat2& set) {
    this->mUVOffset = set;
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::setUVScale(f32 set) {
    this->mUVScale = set;
}

inline cDDMaterialCtrl::cShaderDataStone::cShaderDataStone() {
    MtFloat2 SetUVOffset = MtFloat2::Zero;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.5f);
    mPassageFrame = 0.0f;
    MAX_FRAME = 300.0f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::STONE));
}

inline void* cDDMaterialCtrl::cShaderDataStone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataStone::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataStone::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataStone::setPassageFrame(f32 set) {
    mPassageFrame = set;
}

inline bool cDDMaterialCtrl::cShaderDataWaterColor::isCreatedDefaultColors() {
    bool Ret = mpDefWaterColorBottom != nullptr || mpDefReflectiveColor != nullptr || mpDefWaterColorTop != nullptr;
    return Ret;
}

inline cDDMaterialCtrl::cShaderDataWetOil::cShaderDataWetOil() {
    MtFloat2 SetUVOffset;
    SetUVOffset.x = 1.5f;
    SetUVOffset.y = 1.5f;
    setApplicateA(0.5f);
    setFactorN(0.5f);
    setFactorS(0.5f);
    setUVOffset(SetUVOffset);
    setUVScale(1.0f);
    mDefApplicateA = 0.5f;
    mDefFactorN = 0.5f;
    mUVScrSpeed = -0.008f;
    setStatusAilmentsTexture(static_cast<sEffectExt*>(sEffect::getInstance())->getStatusAilmentsTextureData(sEffectExt::OIL_WET));
}

inline void* cDDMaterialCtrl::cShaderDataWetOil::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataWetOil::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataWetOil::DTI.::MtDTI::getID());
}

inline MtAllocator* cDDMaterialCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::DTI);
}

inline void cDDMaterialCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataDamage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDamage::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataDamage::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataDamage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDamage::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderData::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderData::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderData::DTI)->memFree(p_addr);
}

inline uDDOModel* cDDMaterialCtrl::cShaderData::getOwnerDDO() {
    return static_cast<uDDOModel*>(this->mpOwner);
}

inline void cDDMaterialCtrl::cShaderDataStatusAilments::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataStatusAilments::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataOutline::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataOutline::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataEmission::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataEmission::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataEmission::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataEmission::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataEmission::DTI)->memFree(p_addr);
}

inline cDDMaterialCtrl::cShaderDataEmission::cShaderDataEmission() {
    this->mEmissionColor = ::MtVector3::Zero;
    this->mEmissionBlendColor = ::MtVector3::Zero;
    this->mEmissionBlendFactor = 0.0f;
    this->mEmissionIntensity = 1.0f;
    this->mDiffuseColor = ::MtVector3::Zero;
    this->mDiffuseBlendColor = ::MtVector3::Zero;
    this->mDiffuseBlendFactor = 0.0f;
}

inline void* cDDMaterialCtrl::cShaderDataMaterial::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterial::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterial::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterial::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterial::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataAnimation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimation::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataAnimation::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataAnimation::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimation::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataAnimation::cAnimData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimation::cAnimData::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataAnimation::cAnimData::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataAnimation::cAnimData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimation::cAnimData::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataAnimationToDefault::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataAnimationToDefault::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialOldData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialOldData::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialOldData::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialOldData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialOldData::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataDamageDrawOn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDamageDrawOn::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataDamageDrawOn::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataDamageDrawOn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDamageDrawOn::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDead::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataDead::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataDead::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataBloodStain::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataBloodStain::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataBloodStain::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataBloodStain::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataBloodStain::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataHakuryuStone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataHakuryuStone::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataHakuryuStone::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataHakuryuStone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataHakuryuStone::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataFireDamage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFireDamage::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataFireDamage::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataFireDamage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFireDamage::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataFire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFire::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataFreeze::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataFreeze::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataGeneral::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataGeneral::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataWetOil::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataWetOil::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataStone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataStone::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataGold::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataGold::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataErosion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataErosion::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataOutlineOn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataOutlineOn::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataEmissionEye::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataEmissionEye::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataEmissionEye::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataEmissionEye::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataEmissionEye::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialColor::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialDead::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialDead::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialDead::DTI)->memFree(p_addr);
}

inline cDDMaterialCtrl::cShaderDataMaterialDead::cShaderDataMaterialDead() {
    this->mSubColor.x = ::MtVector4::Zero.x;
    this->mSubColor.y = ::MtVector4::Zero.y;
    this->mSubColor.z = ::MtVector4::Zero.z;
    this->mSubColor.pad_ = 0.0f;
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantFire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantFire::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchant::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantIce::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantIce::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantThunder::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantHoly::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantDark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantDark::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataWaterColor::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataWaterColor::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataWaterColor::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataWaterColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataWaterColor::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataConstantMaterialColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataConstantMaterialColor::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataSdl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataSdl::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataSdlData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataSdlData::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataSdlData::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataSdlData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataSdlData::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire::DTI)->memFree(p_addr);
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialAlchemyShell::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemy::DTI)->memFree(p_addr);
}

inline cDDMaterialCtrl::cShaderDataMaterialElementEnemy::cShaderDataMaterialElementEnemy() {
    this->mEmissionColor.x = ::MtVector3::Zero.x;
    this->mEmissionColor.y = ::MtVector3::Zero.y;
    this->mEmissionColor.z = ::MtVector3::Zero.z;
    this->mEmissionColor.pad_ = 0.0f;
    this->mStartEmissionIntensity = 10.0f;
    this->mEndEmissionIntensity = 40.0f;
    this->mPastFrame = 0.0f;
    this->mAnimationFrame = 20.0f;
    this->mInterpolateFrame = 15.0f;
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark::DTI)->memFree(p_addr);
}

inline void* cDDMaterialCtrl::cShaderDataMaterialOmBlink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialOmBlink::DTI)->memAlloc(sz, align, ::cDDMaterialCtrl::cShaderDataMaterialOmBlink::DTI.::MtDTI::getID());
}

inline void cDDMaterialCtrl::cShaderDataMaterialOmBlink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDMaterialCtrl::cShaderDataMaterialOmBlink::DTI)->memFree(p_addr);
}
