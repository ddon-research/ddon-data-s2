#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtUI;
class MtVector3;
class cResPathEx;

// Declarations
class rEditStageParam;

// Type aliases from DWARF
using u32 = unsigned int;
using ARC_TAGID = u32;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u64 = __uint64_t;
using u8 = unsigned char;

class rEditStageParam : public cResource
{
public:
    enum
    {
        WEATHER_NUM = 2,
    };
    enum
    {
        TYPE_PLAYER_EDIT = 0,
        TYPE_PAWN_EDIT = 1,
        TYPE_BEAUTY_PARLOR = 2,
    };
    enum
    {
        FLAG_WORLD_OFFSET = 1,
    };
public:
    class MyDTI;
    class Info;
    class List;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Info : public MtObject
    {
    public:
        class MyDTI;
        class WeatherData;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class WeatherData : public MtObject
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
            WeatherData();
            virtual ~WeatherData() {}
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        public:
            u32 mWeatherID;  // offset: 0x8
            u32 mHour;  // offset: 0xc
            u32 mMinite;  // offset: 0x10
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
        Info();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void setModelName(const MtString& name);
        MT_CTSTR getModelName() const;
        void setFilterName(const MtString& name);
        MT_CTSTR getFilterName() const;
        void setLightName(const MtString& name);
        MT_CTSTR getLightName() const;
        void setOmListName(const MtString& name);
        MT_CTSTR getOmListName() const;
        void setWeatherStageInfoName(const MtString& name);
        MT_CTSTR getWeatherStageInfoName() const;
        void setWeatherParamInfoName(const MtString& name);
        MT_CTSTR getWeatherParamInfoName() const;
        u32 getWeatherID(u32 idx);
        u32 getHour(u32 idx);
        u32 getMinite(u32 idx);
        u32 getWeatherNum();
        u64 getSkyWepResId() const;
        u64 getRoomWepResId() const;
        u64 getEpvResId() const;
        s32 getEpvIndexAlways() const;
        s32 getEpvIndexDay() const;
        s32 getEpvIndexNight() const;
        bool isWorldOffset();
        bool isChangeTime();
    public:
        MT_CHAR mModelSdl[64];  // offset: 0x8
        MT_CHAR mFilterSdl[64];  // offset: 0x48
        MT_CHAR mLightSdl[64];  // offset: 0x88
        MT_CHAR mOmListSdl[64];  // offset: 0xc8
        u32 mReverb;  // offset: 0x108
        MtVector3 mPlPos;  // offset: 0x110
        f32 mPlRotY;  // offset: 0x120
        MT_CHAR mWeatherStageInfo[64];  // offset: 0x124
        MT_CHAR mWeatherParamInfo[64];  // offset: 0x164
        WeatherData mWeatherData[2];  // offset: 0x1a8
        cResPathEx mpSkyWep;  // offset: 0x1d8
        cResPathEx mpRoomWep;  // offset: 0x1e0
        cResPathEx mpEpv;  // offset: 0x1e8
        s32 mEpvIndexAlways;  // offset: 0x1f0
        s32 mEpvIndexDay;  // offset: 0x1f4
        s32 mEpvIndexNight;  // offset: 0x1f8
        u32 mFlag;  // offset: 0x1fc
        static MyDTI DTI;
    };
public:
    class List : public MtObject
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
        List();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        s8 getListNo(u32 idx);
        void setListNo(s8 no, u32 idx);
        u32 getListNoNum();
        void setListNoNum(u32);
    public:
        s8 mListTbl[8];  // offset: 0x8
        static MyDTI DTI;
        static const u32 LIST_TBL_NUM = 8;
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
    rEditStageParam();
    virtual ~rEditStageParam();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getMagicHeader() const;
    u32 getDataVersion() const;
    void destruct();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual Info* getInfo(u32 index) const;  // vtable slot 16
    virtual u32 getNum() const;  // vtable slot 17
    virtual List* getList(u32 index) const;  // vtable slot 18
    virtual u32 getListNum() const;  // vtable slot 19
    void getStageList(u32 type, MtArray& ar);
    s32 getStageListNo(u32 type, u32 index);
    u32 getStageListNum(u32 type);
    ARC_TAGID getStageArcTagId(u32 type, u32 index);
public:
    Info* mpArrayInfo;  // offset: 0x70
    u32 mArrayInfoNum;  // offset: 0x78
    List* mpArrayList;  // offset: 0x80
    u32 mArrayListNum;  // offset: 0x88
    static MyDTI DTI;
    static const u8 DATA_VERSION = 12;
};

inline void* rEditStageParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rEditStageParam::Info::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MT_CTSTR rEditStageParam::Info::getModelName() const {
    return &this->mModelSdl[0];
}

inline MT_CTSTR rEditStageParam::Info::getFilterName() const {
    return &this->mFilterSdl[0];
}

inline MT_CTSTR rEditStageParam::Info::getLightName() const {
    return &this->mLightSdl[0];
}

inline MT_CTSTR rEditStageParam::Info::getOmListName() const {
    return &this->mOmListSdl[0];
}

inline MT_CTSTR rEditStageParam::Info::getWeatherStageInfoName() const {
    return &this->mWeatherStageInfo[0];
}

inline MT_CTSTR rEditStageParam::Info::getWeatherParamInfoName() const {
    return &this->mWeatherParamInfo[0];
}

inline void* rEditStageParam::Info::WeatherData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rEditStageParam::Info::WeatherData::WeatherData() {
    this->mWeatherID = 1;
    this->mHour = 12;
    this->mMinite = 0;
}

inline void* rEditStageParam::List::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s8 rEditStageParam::List::getListNo(u32 idx) {
    return this->mListTbl[idx];
}

inline void rEditStageParam::List::setListNo(s8 no, u32 idx) {
    this->mListTbl[idx] = no;
}

inline u32 rEditStageParam::List::getListNoNum() {
    return 8;
}

#include <stdio.h>
#include <string.h>
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* rEditStageParam::getAllocator() {
    return MtMemoryAllocator::getAllocator(rEditStageParam::DTI);
}

inline rEditStageParam::Info::Info() {
    memset(mModelSdl, 0, sizeof(mModelSdl));
    memset(mFilterSdl, 0, sizeof(mFilterSdl));
    memset(mLightSdl, 0, sizeof(mLightSdl));
    memset(mOmListSdl, 0, sizeof(mOmListSdl));
    mReverb = 0;
    mPlPos = MtVector3::Zero;
    mPlRotY = 0.0f;
    memset(mWeatherStageInfo, 0, sizeof(mWeatherStageInfo));
    memset(mWeatherParamInfo, 0, sizeof(mWeatherParamInfo));
    mEpvIndexAlways = 0;
    mEpvIndexDay = 1;
    mEpvIndexNight = 2;
    mFlag = 0;
    snprintf(mWeatherStageInfo, sizeof(mWeatherStageInfo), "WeatherStageInfo");
    snprintf(mWeatherParamInfo, sizeof(mWeatherParamInfo), "WeatherParamInfo");
}

inline rEditStageParam::List::List() {
    for (u32 i = 0; i < LIST_TBL_NUM; ++i) {
        mListTbl[i] = -1;
    }
}

inline bool rEditStageParam::List::load(MtDataReader& r) {
    for (u32 i = 0; i < LIST_TBL_NUM; ++i) {
        mListTbl[i] = r.readS8();
    }
    return true;
}

inline bool rEditStageParam::List::save(MtDataWriter& w) {
    for (u32 i = 0; i < LIST_TBL_NUM; ++i) {
        w.writeS8(mListTbl[i]);
    }
    return true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 rEditStageParam::Info::getHour(u32 idx) {
    return mWeatherData[idx].mHour;
}

inline u32 rEditStageParam::Info::getMinite(u32 idx) {
    return mWeatherData[idx].mMinite;
}

inline bool rEditStageParam::Info::isWorldOffset() {
    return (mFlag & 1) != 0;
}

inline void* rEditStageParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEditStageParam::DTI)->memAlloc(sz, align, ::rEditStageParam::DTI.::MtDTI::getID());
}

inline void rEditStageParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditStageParam::DTI)->memFree(p_addr);
}

inline rEditStageParam::rEditStageParam() {
    this->::cResource::setAttribute(18u);
    this->::cResource::clear();
    this->mpArrayInfo = nullptr;
    this->mArrayInfoNum = 0;
    this->mpArrayList = nullptr;
    this->mArrayListNum = 0;
}

inline void rEditStageParam::Info::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditStageParam::Info::DTI)->memFree(p_addr);
}

inline void* rEditStageParam::Info::WeatherData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEditStageParam::Info::WeatherData::DTI)->memAlloc(sz, align, ::rEditStageParam::Info::WeatherData::DTI.::MtDTI::getID());
}

inline void rEditStageParam::Info::WeatherData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditStageParam::Info::WeatherData::DTI)->memFree(p_addr);
}

inline void* rEditStageParam::List::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEditStageParam::List::DTI)->memAlloc(sz, align, ::rEditStageParam::List::DTI.::MtDTI::getID());
}

inline void rEditStageParam::List::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditStageParam::List::DTI)->memFree(p_addr);
}
