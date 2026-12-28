#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtXmlReader.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtTime;
class MtUI;
class cLayoutSet;
class cTexturePNG;
class cpCharacterEdit;
class cpEffectProvider;
class rAI;
class rAIConditionTree;
class rAIDynamicLayout;
class rAIFSM;
class rAIFSMList;
class rAIPathBase;
class rAIWayPoint;
class rAIWayPointGraph;
class rArchive;
class rCameraList;
class rCameraParamList;
class rCharacterEdit;
class rCnsJointOffset;
class rCnsLookAt;
class rCnsLookAtEyeball;
class rCnsMatrix;
class rCnsParent;
class rCnsParentN;
class rCnsRotateLimit;
class rCnsScaleNormalize;
class rCollisionHeightField;
class rCollisionObj;
class rDeformWeightMap;
class rDynamicSbc;
class rEditConvert;
class rEffect2D;
class rEffectAnim;
class rEffectList;
class rEffectStrip;
class rFacialAnimation;
class rGUI;
class rGUIIconInfo;
class rGUIMessage;
class rGeometry2;
class rGeometry2Group;
class rGrass;
class rGrass2Setting;
class rGrassWind;
class rImplicitSurface;
class rLineBuilder;
class rMaterial;
class rMetaSet;
class rModel;
class rMotionList;
class rNavigationMesh;
class rNpcEditData;
class rNulls;
class rOccluder;
class rRagdoll;
class rRenderTargetTexture;
class rScheduler;
class rShader2;
class rShaderCache;
class rShaderPackage;
class rShlParamList;
class rSky;
class rSoundAttributeSe;
class rSoundBank;
class rSoundCurveSet;
class rSoundDirectionalCurveXml;
class rSoundDirectionalSet;
class rSoundPhysicsJoint;
class rSoundPhysicsList;
class rSoundPhysicsSoftBody;
class rSoundSpeakerSetXml;
class rSoundSubMixer;
class rStageCustomParts;
class rStarCatalog;
class rSwingModel;
class rTable;
class rTexture;
class rTextureJpeg;
class rVertices;
class rVibration;
class rWaypoint;
class rWeatherEffectParam;
class rkThinkData;
class sArchiveManager;
class sBakingJointOrder;
class sCamera;
class sGame;
class sResource;
class sSoundExt;
class uBaseEffect;
class uBaseModel;
class uChain;
class uCnsChain;
class uCnsDDOIK;
class uCnsIK;
class uDDOActorModel;
class uDynamicSbc;
class uEffect;
class uEffect2D;
class uFacial;
class uGUI;
class uGUIBase;
class uModel;
class uSimSoftBody;

// Declarations
class cResource;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using time_t = long int;
using t64 = time_t;
using u32 = unsigned int;
using u64 = __uint64_t;

class cResource : public MtObject
{
    friend class cLayoutSet;
    friend class cTexturePNG;
    friend class cpCharacterEdit;
    friend class cpEffectProvider;
    friend class rAI;
    friend class rAIConditionTree;
    friend class rAIDynamicLayout;
    friend class rAIFSM;
    friend class rAIFSMList;
    friend class rAIPathBase;
    friend class rAIWayPoint;
    friend class rAIWayPointGraph;
    friend class rArchive;
    friend class rCameraList;
    friend class rCameraParamList;
    friend class rCharacterEdit;
    friend class rCnsJointOffset;
    friend class rCnsLookAt;
    friend class rCnsLookAtEyeball;
    friend class rCnsMatrix;
    friend class rCnsParent;
    friend class rCnsParentN;
    friend class rCnsRotateLimit;
    friend class rCnsScaleNormalize;
    friend class rCollisionHeightField;
    friend class rCollisionObj;
    friend class rDeformWeightMap;
    friend class rDynamicSbc;
    friend class rEditConvert;
    friend class rEffect2D;
    friend class rEffectAnim;
    friend class rEffectList;
    friend class rEffectStrip;
    friend class rFacialAnimation;
    friend class rGUI;
    friend class rGUIIconInfo;
    friend class rGUIMessage;
    friend class rGeometry2;
    friend class rGeometry2Group;
    friend class rGrass;
    friend class rGrass2Setting;
    friend class rGrassWind;
    friend class rImplicitSurface;
    friend class rLineBuilder;
    friend class rMaterial;
    friend class rMetaSet;
    friend class rModel;
    friend class rMotionList;
    friend class rNavigationMesh;
    friend class rNpcEditData;
    friend class rNulls;
    friend class rOccluder;
    friend class rRagdoll;
    friend class rRenderTargetTexture;
    friend class rScheduler;
    friend class rShader2;
    friend class rShaderCache;
    friend class rShaderPackage;
    friend class rShlParamList;
    friend class rSky;

    friend class rSoundSource;
    friend class rSoundAttributeSe;
    friend class rSoundBank;
    friend class rSoundCurveSet;
    friend class rSoundDirectionalCurveXml;
    friend class rSoundDirectionalSet;

    friend class rSoundAreaInfo;
    friend class rSoundRequest;
    friend class rSoundStreamRequest;
    friend class rZone;

    friend class rSoundReverb;
    friend class rSoundPhysicsJoint;
    friend class rSoundPhysicsList;
    friend class rSoundPhysicsSoftBody;
    friend class rSoundSpeakerSetXml;
    friend class rSoundSubMixer;
    friend class rStageCustomParts;
    friend class rStarCatalog;
    friend class rSwingModel;
    friend class rTable;
    friend class rTexture;
    friend class rTextureJpeg;
    friend class rVertices;
    friend class rVibration;
    friend class rWaypoint;
    friend class rWeatherEffectParam;
    friend class rkThinkData;
    friend class sArchiveManager;
    friend class sBakingJointOrder;
    friend class sCamera;
    friend class sGame;
    friend class sResource;
    friend class sSoundExt;
    friend class uBaseEffect;
    friend class uBaseModel;
    friend class uChain;
    friend class uCnsChain;
    friend class uCnsDDOIK;
    friend class uCnsIK;
    friend class uDDOActorModel;
    friend class uDynamicSbc;
    friend class uEffect;
    friend class uEffect2D;
    friend class uFacial;
    friend class uGUI;
    friend class uGUIBase;
    friend class uModel;
    friend class uSimSoftBody;
public:
    enum CONVERT_TYPE
    {
        CONVERT_DEFAULT = 0,
        CONVERT_360 = 8192,
        CONVERT_PS3 = 16384,
        CONVERT_VITA = 32768,
        CONVERT_CAFE = 65536,
        CONVERT_VITAEMU = 262144,
        CONVERT_XBOXONE = 1048576,
        CONVERT_PS4 = 524288,
    };
    enum QUALITY
    {
        QUALITY_LOWEST = 0,
        QUALITY_LOW = 1,
        QUALITY_NORMAL = 2,
        QUALITY_HIGH = 3,
        QUALITY_HIGHEST = 4,
        QUALITY_STREAM_LOW = 5,
        QUALITY_STREAM_HIGH = 6,
    };
    enum ATTR
    {
        ATTR_XMLNODE = 1,
        ATTR_SAVEABLE = 2,
        ATTR_CREATABLE = 4,
        ATTR_INTERMEDIATE = 8,
        ATTR_NATIVE = 16,
        ATTR_TEMP = 32,
        ATTR_USECACHE = 64,
        ATTR_ARCHIVE = 128,
        ATTR_BACKGROUND = 512,
        ATTR_USEGDATA = 1024,
        ATTR_STREAM = 2048,
        ATTR_COMPACTABLE = 4096,
        ATTR_CONVERTABLE_360 = 8192,
        ATTR_CONVERTABLE_PS3 = 16384,
        ATTR_CONVERTABLE_VITA = 32768,
        ATTR_CONVERTABLE_CAFE = 65536,
        ATTR_NOT_COPYABLE_VITA = 131072,
        ATTR_CONVERTABLE_VITAEMU = 262144,
        ATTR_CONVERTABLE_PS4 = 524288,
        ATTR_CONVERTABLE_XBOXONE = 1048576,
    };
    enum STATE
    {
        STATE_USAGE = 1,
        STATE_UPDATE = 2,
        STATE_MODIFY = 4,
        STATE_RELOAD = 8,
        STATE_FAILED = 16,
        STATE_UPDATEQUERY = 32,
        STATE_CANCEL = 64,
        STATE_RELOADED = 128,
    };
public:
    class MyDTI;
    class XmlHandler;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class XmlHandler : public MtXmlReader::Handler
    {
    public:
        XmlHandler(t64 base_time);
        virtual void startElement(MT_CTSTR localname, MtXmlReader::ATTRIBUTE* attr, u32 attr_num);  // vtable slot 8
        virtual void endElement(MT_CTSTR localname);  // vtable slot 3
    public:
        t64 mBaseTime;  // offset: 0x10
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
    u64 getID() const;
    u32 getSize() const;
    u32 getAttr() const;
    u32 getQuality() const;
    u32 getTag() const;
    bool isNative() const;
    bool isIntermediate() const;
    bool isUsage() const;
    bool isUpdate() const;
    bool isReloaded() const;
    bool isModified() const;
    bool isFailed() const;
    bool isCancel() const;
    MT_CTSTR getPath() const;
    void addRef();
    void release();
    u32 getRefCount() const;
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtTime getUpdateTime(MT_CTSTR fullpath);  // vtable slot 6
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void reload();
    bool saveAs(MT_CTSTR rpath);
    virtual bool compact(MtStream& out);  // vtable slot 8
    void setModify(bool);
    void setUsage(bool f);
    void updateRequest();
    void cancelRequest();
protected:
    cResource();
    virtual ~cResource();
    virtual bool create();  // vtable slot 9
    virtual bool loadEnd();  // vtable slot 10
    virtual bool load(MtStream&);  // vtable slot 11
    virtual bool save(MtStream&);  // vtable slot 12
    virtual bool convert(MtStream& out);  // vtable slot 13
    virtual bool convertEx(MtStream&, CONVERT_TYPE type);  // vtable slot 14
    virtual void clear();  // vtable slot 15
    void setAttribute(u32 attr);
    u32 getState();
    void errMagic() const;
    void errVer() const;
    void errDTI() const;
    void errSize() const;
    void errDeserializeXml();
    void errDeserializeBin();
private:
    void setState(u32 v);
    void setQuality(u32 q);
    void setTag(u32 tag);
    void setPath(const MtString& s);
private:
    u32 mMagicID : 16;  // offset: 0x8
    u32 mMagicTag : 16;  // offset: 0x8
    MT_CHAR mPath[64];  // offset: 0xc
    s32 mRefCount;  // offset: 0x4c
    u32 mAttr;  // offset: 0x50
    u32 mState : 8;  // offset: 0x54
    u32 mQuality : 3;  // offset: 0x54
    u32 mTag : 21;  // offset: 0x54
    u32 mSize;  // offset: 0x58
    u64 mID;  // offset: 0x60
    u32 _padding0;  // offset: 0x68
    u32 _padding1;  // offset: 0x6c
public:
    static MyDTI DTI;
    static const s32 MAX_RPATH = 64;
private:
    static MtAllocator* mpAllocator;
};

inline void* cResource::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u64 cResource::getID() const {
    return this->mID;
}

inline u32 cResource::getQuality() const {
    return this->mQuality;
}

inline u32 cResource::getTag() const {
    return this->mTag;
}

inline bool cResource::isIntermediate() const {
    return (this->mAttr & 8u) != 0;
}

inline bool cResource::isUsage() const {
    return (this->mState & 1u) != 0;
}

inline MT_CTSTR cResource::getPath() const {
    return &this->mPath[0];
}

inline void cResource::setAttribute(u32 attr) {
    this->mAttr = attr;
}

inline u32 cResource::getAttr() const {
    return this->mAttr;
}

inline bool cResource::isCancel() const {
    return (this->mState & STATE_CANCEL) != 0;
}

inline void cResource::cancelRequest() {
    this->mState |= STATE_CANCEL;
}

inline u32 cResource::getSize() const {
    return this->mSize;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* cResource::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline bool cResource::isFailed() const {
    // unproven
    return (this->mState & STATE_FAILED) != 0;
}

inline bool cResource::isUpdate() const {
    // unproven
    return (mState & (STATE_UPDATE | STATE_UPDATEQUERY)) != 0;
}

inline void cResource::setUsage(bool f) {
    // unproven
    if (f) {
        mState |= STATE_USAGE;
    } else {
        mState &= ~STATE_USAGE;
    }
}

inline void cResource::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cResource::DTI)->memFree(p_addr);
}
