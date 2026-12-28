#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;
namespace nCaplink { class ContentAchievementGetReqCtx; }
namespace nCaplink { class ContentAchievementListGetReqCtx; }
namespace nCaplink { class ContentAchievementRelationGetReqCtx; }
class sCaplinkManager;
class uGUICaplinkProfile;
class uGUICaplinkTalk;

namespace nCaplink {
    enum PlatformID
    {
        Undefined = 0,
        Windows = 1,
        Android = 2,
        IOS = 3,
        Xbox360 = 4,
        PS3 = 5,
        WiiU = 6,
        Vita = 7,
        PS4 = 8,
        XboxOne = 9,
    };
}  // namespace nCaplink

// Declarations
namespace nCaplink { class cAchievementExtendedInfo; }
namespace nCaplink { class cAchievementListInfo; }
namespace nCaplink { class cAchievementRelationInfo; }
namespace nCaplink { class cAchievementRewardInfo; }
namespace nCaplink { class cChatGroupInfo; }
namespace nCaplink { class cChatUserInfo; }
namespace nCaplink { class cContentInfo; }
namespace nCaplink { class cContentInviteAvailableUserInfo; }
namespace nCaplink { class cContentInviteUserInfo; }
namespace nCaplink { class cContentTagInfo; }
namespace nCaplink { class cFreeTagAliveInfo; }
namespace nCaplink { class cFreeTagInfo; }
namespace nCaplink { class cFriendEntryInfo; }
namespace nCaplink { class cFriendInfo; }
namespace nCaplink { class cIgnoreUserInfo; }
namespace nCaplink { class cNotifyAppInfo; }
namespace nCaplink { class cResourceInfo; }
namespace nCaplink { class cTagInfo; }
namespace nCaplink { class cTagVisibleInfo; }
namespace nCaplink { class cTimelinePostCommentInfo; }
namespace nCaplink { class cTimelinePostInfo; }
namespace nCaplink { class cTimelinePostLikeInfo; }
namespace nCaplink { class cUserBaseInfo; }
namespace nCaplink { class cUserContentInfo; }
namespace nCaplink { class cUserProfile; }
namespace nCaplink { class cWebsocketServerInfo; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nCaplink {
    class cAchievementExtendedInfo : public ::MtObject
    {
        friend class nCaplink::ContentAchievementGetReqCtx;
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
        cAchievementExtendedInfo();
        void setId(s8 id);
        void setCount(s8 count);
        s8 getId() const;
        s8 getCount() const;
    private:
        s32 mId;  // offset: 0x8
        s32 mCount;  // offset: 0xc
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cAchievementListInfo : public ::MtObject
    {
        friend class nCaplink::ContentAchievementListGetReqCtx;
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
        cAchievementListInfo();
        void setDetail(MT_CTSTR detail);
        void setText(MT_CTSTR text);
        void setIconUrl(MT_CTSTR icon_url);
        void setStartAt(MT_CTSTR start_at);
        void setEndAt(MT_CTSTR end_at);
        void setId(s32 id);
        void setExtended(s8 extended);
        void setCategory(s8 category);
        void setAlive(s8 alive);
        void setDifficulty(s8 difficulty);
        void setIndefinite(s8 indefinite);
        void setBit(s8 bit);
        void setCount(s8 count);
        MT_CTSTR getDetail() const;
        MT_CTSTR getText() const;
        MT_CTSTR getIconUrl() const;
        MT_CTSTR getStartAt() const;
        MT_CTSTR getEndAt() const;
        s32 getId() const;
        s8 getExtended() const;
        s8 getCategory() const;
        s8 getAlive() const;
        s8 getDifficulty() const;
        s8 getIndefinite() const;
        s8 getBit() const;
        s8 getCount() const;
    private:
        char mDetail[257];  // offset: 0x8
        char mText[513];  // offset: 0x109
        char mIconUrl[257];  // offset: 0x30a
        char mStartAt[21];  // offset: 0x40b
        char mEndAt[21];  // offset: 0x420
        s32 mId;  // offset: 0x438
        s8 mExtended;  // offset: 0x43c
        s8 mCategory;  // offset: 0x43d
        s8 mAlive;  // offset: 0x43e
        s8 mDifficulty;  // offset: 0x43f
        s8 mIndefinite;  // offset: 0x440
        s8 mBit;  // offset: 0x441
        s8 mCount;  // offset: 0x442
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cAchievementRewardInfo : public ::MtObject
    {
        friend class nCaplink::ContentAchievementRelationGetReqCtx;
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
        cAchievementRewardInfo();
        void setType(MT_CTSTR type);
        void setId(MT_CTSTR id);
        void setAmount(s32 amount);
        MT_CTSTR getType() const;
        MT_CTSTR getId() const;
        s32 getAmount() const;
    private:
        char mType[33];  // offset: 0x8
        char mId[33];  // offset: 0x29
        s32 mAmount;  // offset: 0x4c
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cChatGroupInfo : public ::MtObject
    {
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
        cChatGroupInfo();
        cChatGroupInfo(s32 id_type, MT_CTSTR id, s32 status, s32 visible, MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR owner_unique_id, MT_CTSTR owner_nickname, MT_CTSTR owner_icon, s32 last_chat_id, s32 read_chat_id, s32 member_total, s32 member_limmit, MT_CTSTR update_at);
        s32 getIdType() const;
        MT_CTSTR getId() const;
        s32 getStatus() const;
        s32 getVisible() const;
        MT_CTSTR getGroupName() const;
        s32 getGroupSkinId() const;
        MT_CTSTR getOwnerUniqueId() const;
        MT_CTSTR getOwnerNickname() const;
        MT_CTSTR getOwnerIcon() const;
        s32 getLastChatId() const;
        s32 getReadChatId() const;
        s32 getMemberTotal() const;
        s32 getMemberLimit() const;
        MT_CTSTR getUpdatedAt() const;
    private:
        s32 mIdType;  // offset: 0x8
        char mId[33];  // offset: 0xc
        s32 mStatus;  // offset: 0x30
        s32 mVisible;  // offset: 0x34
        char mGroupName[257];  // offset: 0x38
        s32 mGroupSkinId;  // offset: 0x13c
        char mOwnerUniqueId[33];  // offset: 0x140
        char mOwnerNickname[1021];  // offset: 0x161
        char mOwnerIcon[256];  // offset: 0x55e
        s32 mLastChatId;  // offset: 0x660
        s32 mReadChatId;  // offset: 0x664
        s32 mMemberTotal;  // offset: 0x668
        s32 mMemberLimit;  // offset: 0x66c
        char mUpdatedAt[21];  // offset: 0x670
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cChatUserInfo : public ::MtObject
    {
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
        cChatUserInfo();
        cChatUserInfo(s32 chat_id, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, s32 chat_type, MT_CTSTR message, s32 stamp_id, MT_CTSTR stamp, MT_CTSTR stamp_comment, MT_CTSTR image, MT_CTSTR image_pixel_size, MT_CTSTR position, s32 platform_id, MT_CTSTR content_id, MT_CTSTR create_at);
        s32 getChatId() const;
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        s32 getChatType() const;
        MT_CTSTR getMessage() const;
        s32 getStampId() const;
        MT_CTSTR getStamp() const;
        MT_CTSTR getStampComment() const;
        MT_CTSTR getImage() const;
        MT_CTSTR getImagePixelSize() const;
        MT_CTSTR getPosition() const;
        s32 getPlatform_id() const;
        MT_CTSTR getContentId() const;
        MT_CTSTR getCreatedAt() const;
    private:
        s32 mChatId;  // offset: 0x8
        char mUniqueId[33];  // offset: 0xc
        char mNickname[81];  // offset: 0x2d
        char mIcon[257];  // offset: 0x7e
        s32 mChatType;  // offset: 0x180
        char mMessage[2049];  // offset: 0x184
        s32 mStampId;  // offset: 0x988
        char mStamp[257];  // offset: 0x98c
        char mStampComment[1025];  // offset: 0xa8d
        char mImage[257];  // offset: 0xe8e
        char mImagePixelSize[17];  // offset: 0xf8f
        char mPosition[2049];  // offset: 0xfa0
        s32 mPlatform_id;  // offset: 0x17a4
        char mContentId[33];  // offset: 0x17a8
        char mCreatedAt[21];  // offset: 0x17c9
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cContentInfo : public ::MtObject
    {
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
        cContentInfo();
        cContentInfo(MT_CTSTR content_id, MT_CTSTR content_name, s32 tag_id, MT_CTSTR tag_name, MT_CTSTR comment, MT_CTSTR appdata, s8 alive);
        MT_CTSTR getCotentId() const;
        MT_CTSTR getContentName() const;
        s32 getTagId() const;
        MT_CTSTR getTagName() const;
        MT_CTSTR getComment() const;
        MT_CTSTR getAppData() const;
        s8 getAlive() const;
    private:
        char mContentId[33];  // offset: 0x8
        char mContentName[257];  // offset: 0x29
        s32 mTagId;  // offset: 0x12c
        char mTagName[81];  // offset: 0x130
        char mComment[513];  // offset: 0x181
        char mAppData[1025];  // offset: 0x382
        s8 mAlive;  // offset: 0x783
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cContentInviteAvailableUserInfo : public ::MtObject
    {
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
        cContentInviteAvailableUserInfo();
        cContentInviteAvailableUserInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon);
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
    private:
        char mUniqueId[33];  // offset: 0x8
        char mNickname[81];  // offset: 0x29
        char mIcon[257];  // offset: 0x7a
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cContentInviteUserInfo : public ::MtObject
    {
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
        cContentInviteUserInfo();
        cContentInviteUserInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR content_id, MT_CTSTR message, s8 alive, MT_CTSTR create_at);
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        MT_CTSTR getContentId() const;
        MT_CTSTR getMessage() const;
        s8 getAlive() const;
        MT_CTSTR getCreateAt() const;
    private:
        char mUniqueId[33];  // offset: 0x8
        char mNickname[81];  // offset: 0x29
        char mIcon[257];  // offset: 0x7a
        char mContentId[33];  // offset: 0x17b
        char mMessage[513];  // offset: 0x19c
        s8 mAlive;  // offset: 0x39d
        char mCreateAt[21];  // offset: 0x39e
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cContentTagInfo : public ::MtObject
    {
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
        cContentTagInfo();
        cContentTagInfo(MT_CTSTR unique_id, s32 tag_id, MT_CTSTR character_name, s8 online, s8 visible, MT_CTSTR update_at);
        MT_CTSTR getUniqueId() const;
        s32 getTagId() const;
        MT_CTSTR getCharacterName() const;
        s8 getOnline() const;
        s8 getVisible() const;
        MT_CTSTR getUpdateAt() const;
    private:
        char mUniqueId[33];  // offset: 0x8
        s32 mTagId;  // offset: 0x2c
        char mCharacterName[513];  // offset: 0x30
        s8 mOnline;  // offset: 0x231
        s8 mVisible;  // offset: 0x232
        char mUpdateAt[21];  // offset: 0x233
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cFreeTagAliveInfo : public ::MtObject
    {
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
        cFreeTagAliveInfo();
        cFreeTagAliveInfo(s32 tag_id, s8 alive);
        s32 getTagId() const;
        s8 getAlive() const;
    private:
        s32 mTagId;  // offset: 0x8
        s8 mAlive;  // offset: 0xc
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cFreeTagInfo : public ::MtObject
    {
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
        cFreeTagInfo();
        cFreeTagInfo(MT_CTSTR unique_id, s32 tag_id, s8 alive, MT_CTSTR update_at);
        MT_CTSTR getUniqueId() const;
        s32 getTagId() const;
        s8 getAlive() const;
        MT_CTSTR getUpdateAt() const;
    private:
        char mUniqueId[33];  // offset: 0x8
        s32 mTagId;  // offset: 0x2c
        s8 mAlive;  // offset: 0x30
        char mUpdateAt[21];  // offset: 0x31
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cFriendEntryInfo : public ::MtObject
    {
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
        cFriendEntryInfo();
        cFriendEntryInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR message, s32 status, MT_CTSTR request_at, MT_CTSTR update_at);
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        MT_CTSTR getMessage() const;
        s32 getStatus() const;
        MT_CTSTR getRequestAt() const;
        MT_CTSTR getUpdateAt() const;
    private:
        char mUniqueId[33];  // offset: 0x8
        char mNickname[81];  // offset: 0x29
        char mIcon[257];  // offset: 0x7a
        char mMessage[513];  // offset: 0x17b
        s32 mStatus;  // offset: 0x37c
        char mRequestAt[21];  // offset: 0x380
        char mUpdatedAt[21];  // offset: 0x395
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cNotifyAppInfo : public ::MtObject
    {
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
        cNotifyAppInfo();
        cNotifyAppInfo(s32 notify_id, MT_CTSTR content_id, MT_CTSTR message, MT_CTSTR param, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, s32 notify_type, s32 view_type, MT_CTSTR update_at);
        s32 getNotifyId() const;
        MT_CTSTR getContentId() const;
        MT_CTSTR getMessage() const;
        MT_CTSTR getParam() const;
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        s32 getNotifyType() const;
        s32 getViewType() const;
        MT_CTSTR getUpdatedAt() const;
    private:
        s32 mNotifyId;  // offset: 0x8
        char mContentId[33];  // offset: 0xc
        char mMessage[513];  // offset: 0x2d
        char mParam[513];  // offset: 0x22e
        char mUniqueId[33];  // offset: 0x42f
        char mNickname[81];  // offset: 0x450
        char mIcon[257];  // offset: 0x4a1
        s32 mNotifyType;  // offset: 0x5a4
        s32 mViewType;  // offset: 0x5a8
        char mUpdatedAt[21];  // offset: 0x5ac
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cResourceInfo : public ::MtObject
    {
        friend class ::sCaplinkManager;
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
        cResourceInfo();
        cResourceInfo(s32 resource_id, s32 resource_category_id, s8 resource_tye, MT_CTSTR resource_tag, MT_CTSTR resource_url, s8 alive);
        s32 getResourceId() const;
        s32 getResourceCategoryId() const;
        s8 getResourceType() const;
        MT_CTSTR getResourceTag() const;
        MT_CTSTR getResourceUrl() const;
        s8 getAlive() const;
    private:
        s32 mResourceId;  // offset: 0x8
        s32 mResourceCategoryId;  // offset: 0xc
        s8 mResourceType;  // offset: 0x10
        char mResourceTag[81];  // offset: 0x11
        char mResourceUrl[257];  // offset: 0x62
        s8 mAlive;  // offset: 0x163
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cTagInfo : public ::MtObject
    {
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
        cTagInfo();
        cTagInfo(s32 tag_id, MT_CTSTR tag_name);
        s32 getTagId() const;
        MT_CTSTR getTagName() const;
    private:
        s32 mTagId;  // offset: 0x8
        char mTagName[81];  // offset: 0xc
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cTagVisibleInfo : public ::MtObject
    {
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
        cTagVisibleInfo();
        cTagVisibleInfo(s32 tag_id, MT_CTSTR tag_name, s8 visible);
        s32 getTagId() const;
        MT_CTSTR getTagName() const;
        s8 getVisible() const;
    private:
        s32 mTagId;  // offset: 0x8
        char mTagName[81];  // offset: 0xc
        s8 mVisible;  // offset: 0x5d
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cTimelinePostCommentInfo : public ::MtObject
    {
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
        cTimelinePostCommentInfo();
        cTimelinePostCommentInfo(s32, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, s32, MT_CTSTR);
        s32 getCommentId() const;
        MT_CTSTR getComment() const;
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        s32 getAlive() const;
        MT_CTSTR getCreatedAt() const;
    private:
        s32 mCommentId;  // offset: 0x8
        MtString mComment;  // offset: 0x10
        MtString mUniqueId;  // offset: 0x18
        MtString mNickname;  // offset: 0x20
        MtString mIcon;  // offset: 0x28
        s32 mAlive;  // offset: 0x30
        MtString mCreatedAt;  // offset: 0x38
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cTimelinePostInfo : public ::MtObject
    {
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
        cTimelinePostInfo();
        cTimelinePostInfo(s32, MT_CTSTR, MT_CTSTR, s32, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR, s8, s32, s32, s32, s8, s8, MT_CTSTR, MT_CTSTR);
        s32 getPostId() const;
        MT_CTSTR getContentId() const;
        MT_CTSTR getPostMessage() const;
        s32 getStampId() const;
        MT_CTSTR getStamp() const;
        MT_CTSTR getStampComment() const;
        MT_CTSTR getImage() const;
        MT_CTSTR getImagePixelSize() const;
        MT_CTSTR getPosition() const;
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        s8 getIsLike() const;
        s32 getLastLikeId() const;
        s32 getLikesTotal() const;
        s32 getLastCommentId() const;
        s8 getPrivacy() const;
        s8 getAlive() const;
        MT_CTSTR getCreatedAt() const;
        MT_CTSTR getUpdatedAt() const;
    private:
        s32 mPostId;  // offset: 0x8
        MtString mContentId;  // offset: 0x10
        MtString mPostMessage;  // offset: 0x18
        s32 mStampId;  // offset: 0x20
        MtString mStamp;  // offset: 0x28
        MtString mStampComment;  // offset: 0x30
        MtString mImage;  // offset: 0x38
        MtString mImagePixelSize;  // offset: 0x40
        MtString mPosition;  // offset: 0x48
        MtString mUniqueId;  // offset: 0x50
        MtString mNickname;  // offset: 0x58
        MtString mIcon;  // offset: 0x60
        s8 mIsLike;  // offset: 0x68
        s32 mLastLikeId;  // offset: 0x6c
        s32 mLikesTotal;  // offset: 0x70
        s32 mLastCommentId;  // offset: 0x74
        s8 mPrivacy;  // offset: 0x78
        s8 mAlive;  // offset: 0x79
        MtString mCreatedAt;  // offset: 0x80
        MtString mUpdatedAt;  // offset: 0x88
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cTimelinePostLikeInfo : public ::MtObject
    {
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
        cTimelinePostLikeInfo();
        cTimelinePostLikeInfo(s32, MT_CTSTR, MT_CTSTR, MT_CTSTR, MT_CTSTR);
        s32 getLikeId() const;
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIcon() const;
        MT_CTSTR getCreatedAt() const;
    private:
        s32 mLikeId;  // offset: 0x8
        MtString mUniqueId;  // offset: 0x10
        MtString mNickname;  // offset: 0x18
        MtString mIcon;  // offset: 0x20
        MtString mCreatedAt;  // offset: 0x28
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cUserBaseInfo : public ::MtObject
    {
        friend class ::sCaplinkManager;
        friend class ::uGUICaplinkProfile;
        friend class ::uGUICaplinkTalk;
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
        cUserBaseInfo();
        cUserBaseInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR icon_s);
        MT_CTSTR getUniqueId() const;
        MT_CTSTR getNickname() const;
        MT_CTSTR getIconNormalUrl() const;
        MT_CTSTR getIconSmallUrl() const;
    protected:
        char mUniqueId[33];  // offset: 0x8
        char mNickname[81];  // offset: 0x29
        char mIconNormalUrl[257];  // offset: 0x7a
        char mIconSmallUrl[257];  // offset: 0x17b
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cUserContentInfo : public ::MtObject
    {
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
        cUserContentInfo();
        cUserContentInfo(MT_CTSTR content_id, MT_CTSTR character_name, s8 online, MT_CTSTR comment, s8 online_privacy, s8 visible);
        MT_CTSTR getContentId() const;
        MT_CTSTR getCharacterName() const;
        s8 getOnline() const;
        MT_CTSTR getComment() const;
        s8 getOnlinePrivacy() const;
        s8 getVisible() const;
    private:
        char mContentId[33];  // offset: 0x8
        char mCharacterName[513];  // offset: 0x29
        s8 mOnline;  // offset: 0x22a
        char mComment[513];  // offset: 0x22b
        s8 mOnlinePrivacy;  // offset: 0x42c
        s8 mVisible;  // offset: 0x42d
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cUserProfile : public nCaplink::cUserBaseInfo
    {
        friend class ::uGUICaplinkProfile;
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
        cUserProfile();
        cUserProfile(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR icon_s, MT_CTSTR comment, s32 timeline_skin_id, MT_CTSTR timeline_skin_url, s32 profile_skin_id, MT_CTSTR profile_skin_url, s32 content_total, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_srearch, s32 friends_total, s32 tags_total, s32 friend_tags_total, s32 ignores_total);
        MT_CTSTR getComment() const;
        s32 getTimelineSkinId() const;
        MT_CTSTR getTimelineSkinUrl() const;
        s32 getProfileSkinId() const;
        MT_CTSTR getProfileSkinUrl() const;
        s32 getContentTotal() const;
        s8 getTimelinePrivacy() const;
        s8 getProfilePrivacy() const;
        s8 getCaptalkPrivacy() const;
        s8 getFindSearch() const;
        s32 getFriendsTotal() const;
        s32 getTagsTotal() const;
        s32 getFriendTagsTotal() const;
        s32 getIgnoresTotal() const;
    private:
        char mComment[513];  // offset: 0x27c
        s32 mTimelineSkinId;  // offset: 0x480
        char mTimelineSkinUrl[257];  // offset: 0x484
        s32 mProfileSkinId;  // offset: 0x588
        char mProfileSkinUrl[257];  // offset: 0x58c
        s32 mContentTotal;  // offset: 0x690
        s8 mTimelinePrivacy;  // offset: 0x694
        s8 mProfilePrivacy;  // offset: 0x695
        s8 mCaptalkPrivacy;  // offset: 0x696
        s8 mFindSearch;  // offset: 0x697
        s32 mFriendsTotal;  // offset: 0x698
        s32 mTagsTotal;  // offset: 0x69c
        s32 mFriendTagsTotal;  // offset: 0x6a0
        s32 mIgnoresTotal;  // offset: 0x6a4
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cWebsocketServerInfo : public ::MtObject
    {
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
        cWebsocketServerInfo();
        cWebsocketServerInfo(MT_CTSTR host_name, s32 port, MT_CTSTR path, s32 loadaverage, s32 connections, MT_CTSTR last_life_datetime);
        MT_CTSTR getHostname() const;
        s32 getPort() const;
        MT_CTSTR getPath() const;
        s32 getLoadaverage() const;
        s32 getConnections() const;
        MT_CTSTR getLastLifeDatetime() const;
    private:
        char mHostname[128];  // offset: 0x8
        s32 mPort;  // offset: 0x88
        char mPath[128];  // offset: 0x8c
        s32 mLoadaverage;  // offset: 0x10c
        s32 mConnections;  // offset: 0x110
        char mLastLifeDatetime[21];  // offset: 0x114
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cAchievementRelationInfo : public ::MtObject
    {
        friend class nCaplink::ContentAchievementRelationGetReqCtx;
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
        cAchievementRelationInfo();
        void addRewardData(nCaplink::cAchievementRewardInfo* pAddInfo);
        void setContentId(MT_CTSTR content_id);
        void setContentFullName(MT_CTSTR content_name);
        void setAchievementDetail(MT_CTSTR achievement_detail);
        void setAchievementText(MT_CTSTR achievement_text);
        void setIconUrl(MT_CTSTR icon_url);
        void setStartAt(MT_CTSTR start_at);
        void setEndAt(MT_CTSTR end_at);
        void setRewardName(MT_CTSTR reward_name);
        void setRewardDetail(MT_CTSTR reward_detail);
        void setAchievementId(s32 achievement_id);
        void setExtended(s8 extended);
        void setExtendedCount(s8 extended_count);
        void setCategory(s8 category);
        void setAlive(s8 alive);
        void setDifficulty(s8 difficulty);
        void setIndefinite(s8 indefinite);
        void setRewardCount(s8 reward_count);
        void setBit(s8 bit);
        void setAchievementCount(s8 achievement_count);
        const MtTypedArray<nCaplink::cAchievementRewardInfo>& getRewardData() const;
        MT_CTSTR getContentId() const;
        MT_CTSTR getContentFullName() const;
        MT_CTSTR getAchievementDetail() const;
        MT_CTSTR getAchievementText() const;
        MT_CTSTR getIconUrl() const;
        MT_CTSTR getStartAt() const;
        MT_CTSTR getEndAt() const;
        MT_CTSTR getRewardName() const;
        MT_CTSTR getRewardDetail() const;
        s32 getAchievementId() const;
        s8 getExtended() const;
        s8 getExtendedCount() const;
        s8 getCategory() const;
        s8 getAlive() const;
        s8 getDifficulty() const;
        s8 getIndefinite() const;
        s8 getRewardCount() const;
        s8 getBit() const;
        s8 getAchievementCount() const;
    private:
        MtTypedArray<nCaplink::cAchievementRewardInfo> mRewardData;  // offset: 0x8
        char mContentId[33];  // offset: 0x28
        char mContentFullName[257];  // offset: 0x49
        char mAchievementDetail[257];  // offset: 0x14a
        char mAchievementText[513];  // offset: 0x24b
        char mIconUrl[257];  // offset: 0x44c
        char mStartAt[21];  // offset: 0x54d
        char mEndAt[21];  // offset: 0x562
        char mRewardName[257];  // offset: 0x577
        char mRewardDetail[513];  // offset: 0x678
        s32 mAchievementId;  // offset: 0x87c
        s8 mExtended;  // offset: 0x880
        s8 mExtendedCount;  // offset: 0x881
        s8 mCategory;  // offset: 0x882
        s8 mAlive;  // offset: 0x883
        s8 mDifficulty;  // offset: 0x884
        s8 mIndefinite;  // offset: 0x885
        s8 mRewardCount;  // offset: 0x886
        s8 mBit;  // offset: 0x887
        s8 mAchievementCount;  // offset: 0x888
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cFriendInfo : public nCaplink::cUserBaseInfo
    {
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
        cFriendInfo();
        cFriendInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR labelname, MT_CTSTR memo, MT_CTSTR icon, MT_CTSTR comment, MT_CTSTR accordat, MT_CTSTR updateat, s8 privacy, s8 attribute, s8 alive);
        MT_CTSTR getLabelname() const;
        MT_CTSTR getMemo() const;
        MT_CTSTR getComment() const;
        MT_CTSTR getAccordAt() const;
        MT_CTSTR getUpdateAt() const;
        s8 getPrivacy() const;
        s8 getAttribute() const;
        s8 getAlive() const;
    private:
        char mLabelname[257];  // offset: 0x27c
        char mMemo[513];  // offset: 0x37d
        char mComment[513];  // offset: 0x57e
        char mAccordAt[21];  // offset: 0x77f
        char mUpdatedAt[21];  // offset: 0x794
        s8 mPrivacy;  // offset: 0x7a9
        s8 mAttribute;  // offset: 0x7aa
        s8 mAlive;  // offset: 0x7ab
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

namespace nCaplink {
    class cIgnoreUserInfo : public nCaplink::cUserBaseInfo
    {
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
        cIgnoreUserInfo();
        cIgnoreUserInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR message, MT_CTSTR ignore_at);
        MT_CTSTR getMessage() const;
        MT_CTSTR getIgnoreAt() const;
    private:
        char mMessage[513];  // offset: 0x27c
        char mIgnoreAt[21];  // offset: 0x47d
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::cAchievementExtendedInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cAchievementExtendedInfo::cAchievementExtendedInfo() {
    this->mId = -1;
    this->mCount = -1;
}

inline void* nCaplink::cAchievementListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cAchievementRelationInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cAchievementRewardInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cAchievementRewardInfo::cAchievementRewardInfo() {
    this->mAmount = -1;
    this->mId[31] = 0;
    this->mId[32] = 0;
    this->mId[23] = 0;
    this->mId[24] = 0;
    this->mId[25] = 0;
    this->mId[26] = 0;
    this->mId[27] = 0;
    this->mId[28] = 0;
    this->mId[29] = 0;
    this->mId[30] = 0;
    this->mId[15] = 0;
    this->mId[16] = 0;
    this->mId[17] = 0;
    this->mId[18] = 0;
    this->mId[19] = 0;
    this->mId[20] = 0;
    this->mId[21] = 0;
    this->mId[22] = 0;
    this->mId[7] = 0;
    this->mId[8] = 0;
    this->mId[9] = 0;
    this->mId[10] = 0;
    this->mId[11] = 0;
    this->mId[12] = 0;
    this->mId[13] = 0;
    this->mId[14] = 0;
    this->mType[32] = 0;
    this->mId[0] = 0;
    this->mId[1] = 0;
    this->mId[2] = 0;
    this->mId[3] = 0;
    this->mId[4] = 0;
    this->mId[5] = 0;
    this->mId[6] = 0;
    this->mType[24] = 0;
    this->mType[25] = 0;
    this->mType[26] = 0;
    this->mType[27] = 0;
    this->mType[28] = 0;
    this->mType[29] = 0;
    this->mType[30] = 0;
    this->mType[31] = 0;
    this->mType[16] = 0;
    this->mType[17] = 0;
    this->mType[18] = 0;
    this->mType[19] = 0;
    this->mType[20] = 0;
    this->mType[21] = 0;
    this->mType[22] = 0;
    this->mType[23] = 0;
    this->mType[8] = 0;
    this->mType[9] = 0;
    this->mType[10] = 0;
    this->mType[11] = 0;
    this->mType[12] = 0;
    this->mType[13] = 0;
    this->mType[14] = 0;
    this->mType[15] = 0;
    this->mType[0] = 0;
    this->mType[1] = 0;
    this->mType[2] = 0;
    this->mType[3] = 0;
    this->mType[4] = 0;
    this->mType[5] = 0;
    this->mType[6] = 0;
    this->mType[7] = 0;
}

inline void* nCaplink::cChatGroupInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cChatGroupInfo::cChatGroupInfo() {
}

inline void* nCaplink::cChatUserInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cChatUserInfo::cChatUserInfo() {
}

inline void* nCaplink::cContentInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cContentInfo::cContentInfo() {
}

inline void* nCaplink::cContentInviteAvailableUserInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cContentInviteAvailableUserInfo::cContentInviteAvailableUserInfo() {
}

inline void* nCaplink::cContentInviteUserInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cContentInviteUserInfo::cContentInviteUserInfo() {
}

inline void* nCaplink::cContentTagInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cContentTagInfo::cContentTagInfo() {
}

inline void* nCaplink::cFreeTagAliveInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cFreeTagAliveInfo::cFreeTagAliveInfo() {
}

inline void* nCaplink::cFreeTagInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cFreeTagInfo::cFreeTagInfo() {
}

inline s32 nCaplink::cFreeTagInfo::getTagId() const {
    return this->mTagId;
}

inline void* nCaplink::cFriendEntryInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cFriendEntryInfo::cFriendEntryInfo() {
}

inline void* nCaplink::cFriendInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cIgnoreUserInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cNotifyAppInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cNotifyAppInfo::cNotifyAppInfo() {
}

inline s32 nCaplink::cNotifyAppInfo::getNotifyId() const {
    return this->mNotifyId;
}

inline s32 nCaplink::cNotifyAppInfo::getNotifyType() const {
    return this->mNotifyType;
}

inline void* nCaplink::cResourceInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cResourceInfo::cResourceInfo() {
}

inline s32 nCaplink::cResourceInfo::getResourceId() const {
    return this->mResourceId;
}

inline s32 nCaplink::cResourceInfo::getResourceCategoryId() const {
    return this->mResourceCategoryId;
}

inline s8 nCaplink::cResourceInfo::getResourceType() const {
    return this->mResourceType;
}

inline void* nCaplink::cTagInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cTagInfo::cTagInfo() {
}

inline void* nCaplink::cTagVisibleInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cTagVisibleInfo::cTagVisibleInfo() {
}

inline void* nCaplink::cTimelinePostCommentInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cTimelinePostCommentInfo::cTimelinePostCommentInfo() {
}

inline void* nCaplink::cTimelinePostInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cTimelinePostInfo::cTimelinePostInfo() {
}

inline void* nCaplink::cTimelinePostLikeInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cTimelinePostLikeInfo::cTimelinePostLikeInfo() {
}

inline void* nCaplink::cUserBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cUserContentInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cUserContentInfo::cUserContentInfo() {
}

inline void* nCaplink::cUserProfile::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nCaplink::cWebsocketServerInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::cWebsocketServerInfo::cWebsocketServerInfo() {
}

inline MT_CTSTR nCaplink::cWebsocketServerInfo::getHostname() const {
    return &this->mHostname[0];
}

inline s32 nCaplink::cWebsocketServerInfo::getPort() const {
    return this->mPort;
}

inline MT_CTSTR nCaplink::cWebsocketServerInfo::getPath() const {
    return &this->mPath[0];
}

inline s32 nCaplink::cWebsocketServerInfo::getLoadaverage() const {
    return this->mLoadaverage;
}

inline s32 nCaplink::cWebsocketServerInfo::getConnections() const {
    return this->mConnections;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"

#include <string.h>
inline nCaplink::cAchievementListInfo::cAchievementListInfo() : mId(-1), mExtended(-1), mCategory(-1), mAlive(-1), mDifficulty(-1), mIndefinite(-1), mBit(-1), mCount(-1) {
    memset(mDetail, 0, sizeof(mDetail));
    memset(mText, 0, sizeof(mText));
    memset(mIconUrl, 0, sizeof(mIconUrl));
    memset(mStartAt, 0, sizeof(mStartAt));
    memset(mEndAt, 0, sizeof(mEndAt));
}

inline s8 nCaplink::cAchievementListInfo::getBit() const {
    return mBit;
}

inline MT_CTSTR nCaplink::cAchievementListInfo::getDetail() const {
    return mDetail;
}

inline s8 nCaplink::cAchievementListInfo::getDifficulty() const {
    return mDifficulty;
}

inline MT_CTSTR nCaplink::cAchievementListInfo::getIconUrl() const {
    return mIconUrl;
}

inline s32 nCaplink::cAchievementListInfo::getId() const {
    return mId;
}

inline MT_CTSTR nCaplink::cAchievementListInfo::getText() const {
    return mText;
}

inline nCaplink::cAchievementRelationInfo::cAchievementRelationInfo() : mAchievementId(-1), mExtended(-1), mExtendedCount(-1), mCategory(-1), mAlive(-1), mDifficulty(-1), mIndefinite(-1), mRewardCount(-1), mBit(-1), mAchievementCount(-1) {
    mRewardData.setAutoDelete(true);
    memset(mContentId, 0, sizeof(mContentId));
    memset(mContentFullName, 0, sizeof(mContentFullName));
    memset(mAchievementDetail, 0, sizeof(mAchievementDetail));
    memset(mAchievementText, 0, sizeof(mAchievementText));
    memset(mIconUrl, 0, sizeof(mIconUrl));
    memset(mStartAt, 0, sizeof(mStartAt));
    memset(mEndAt, 0, sizeof(mEndAt));
    memset(mRewardName, 0, sizeof(mRewardName));
    memset(mRewardDetail, 0, sizeof(mRewardDetail));
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getGroupName() const {
    return mGroupName;
}

inline s32 nCaplink::cChatGroupInfo::getGroupSkinId() const {
    return mGroupSkinId;
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getId() const {
    return mId;
}

inline s32 nCaplink::cChatGroupInfo::getIdType() const {
    return mIdType;
}

inline s32 nCaplink::cChatGroupInfo::getLastChatId() const {
    return mLastChatId;
}

inline s32 nCaplink::cChatGroupInfo::getMemberTotal() const {
    return mMemberTotal;
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getOwnerIcon() const {
    return mOwnerIcon;
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getOwnerNickname() const {
    return mOwnerNickname;
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getOwnerUniqueId() const {
    return mOwnerUniqueId;
}

inline s32 nCaplink::cChatGroupInfo::getReadChatId() const {
    return mReadChatId;
}

inline s32 nCaplink::cChatGroupInfo::getStatus() const {
    return mStatus;
}

inline MT_CTSTR nCaplink::cChatGroupInfo::getUpdatedAt() const {
    return mUpdatedAt;
}

inline s32 nCaplink::cChatGroupInfo::getVisible() const {
    // unproven
    return mVisible;
}

inline nCaplink::cContentInfo::cContentInfo(MT_CTSTR content_id, MT_CTSTR content_name, s32 tag_id, MT_CTSTR tag_name, MT_CTSTR comment, MT_CTSTR appdata, s8 alive) {
    memset(mContentId, 0, sizeof(mContentId));
    if (strlen(content_id) < sizeof(mContentId)) {
        memcpy(mContentId, content_id, strlen(content_id));
    }
    memset(mContentName, 0, sizeof(mContentName));
    if (strlen(content_name) < sizeof(mContentName)) {
        memcpy(mContentName, content_name, strlen(content_name));
    }
    mTagId = tag_id;
    memset(mTagName, 0, sizeof(mTagName));
    if (strlen(tag_name) < sizeof(mTagName)) {
        memcpy(mTagName, tag_name, strlen(tag_name));
    }
    memset(mComment, 0, sizeof(mComment));
    if (strlen(comment) < sizeof(mComment)) {
        memcpy(mComment, comment, strlen(comment));
    }
    memset(mAppData, 0, sizeof(mAppData));
    if (strlen(appdata) < sizeof(mAppData)) {
        memcpy(mAppData, appdata, strlen(appdata));
    }
    mAlive = alive;
}

inline s8 nCaplink::cContentInfo::getAlive() const {
    // unproven
    return mAlive;
}

inline MT_CTSTR nCaplink::cContentInfo::getContentName() const {
    return mContentName;
}

inline MT_CTSTR nCaplink::cContentInfo::getCotentId() const {
    return mContentId;
}

inline s32 nCaplink::cContentInfo::getTagId() const {
    return mTagId;
}

inline MT_CTSTR nCaplink::cContentInfo::getTagName() const {
    return mTagName;
}

inline nCaplink::cContentInviteAvailableUserInfo::cContentInviteAvailableUserInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon) {
    memset(mUniqueId, 0, sizeof(mUniqueId));
    if (strlen(unique_id) < sizeof(mUniqueId)) {
        memcpy(mUniqueId, unique_id, strlen(unique_id));
    }
    memset(mNickname, 0, sizeof(mNickname));
    if (strlen(nickname) < sizeof(mNickname)) {
        memcpy(mNickname, nickname, strlen(nickname));
    }
    memset(mIcon, 0, sizeof(mIcon));
    if (strlen(icon) < sizeof(mIcon)) {
        memcpy(mIcon, icon, strlen(icon));
    }
}

inline MT_CTSTR nCaplink::cContentInviteAvailableUserInfo::getUniqueId() const {
    return mUniqueId;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getContentId() const {
    return mContentId;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getCreateAt() const {
    return mCreateAt;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getIcon() const {
    return mIcon;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getMessage() const {
    return mMessage;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getNickname() const {
    return mNickname;
}

inline MT_CTSTR nCaplink::cContentInviteUserInfo::getUniqueId() const {
    return mUniqueId;
}

inline nCaplink::cContentTagInfo::cContentTagInfo(MT_CTSTR unique_id, s32 tag_id, MT_CTSTR character_name, s8 online, s8 visible, MT_CTSTR update_at) {
    memset(mUniqueId, 0, sizeof(mUniqueId));
    if (strlen(unique_id) < sizeof(mUniqueId)) {
        memcpy(mUniqueId, unique_id, strlen(unique_id));
    }
    mTagId = tag_id;
    memset(mCharacterName, 0, sizeof(mCharacterName));
    if (strlen(character_name) < sizeof(mCharacterName)) {
        memcpy(mCharacterName, character_name, strlen(character_name));
    }
    mOnline = online;
    mVisible = visible;
    memset(mUpdateAt, 0, sizeof(mUpdateAt));
    if (strlen(update_at) < sizeof(mUpdateAt)) {
        memcpy(mUpdateAt, update_at, strlen(update_at));
    }
}

inline nCaplink::cFreeTagAliveInfo::cFreeTagAliveInfo(s32 tag_id, s8 alive) {
    // unproven
    mTagId = tag_id;
    mAlive = alive;
}

inline s8 nCaplink::cFreeTagAliveInfo::getAlive() const {
    return mAlive;
}

inline s32 nCaplink::cFreeTagAliveInfo::getTagId() const {
    return mTagId;
}

inline nCaplink::cFreeTagInfo::cFreeTagInfo(MT_CTSTR unique_id, s32 tag_id, s8 alive, MT_CTSTR update_at) {
    memset(mUniqueId, 0, sizeof(mUniqueId));
    if (strlen(unique_id) < sizeof(mUniqueId)) {
        memcpy(mUniqueId, unique_id, strlen(unique_id));
    }
    mTagId = tag_id;
    mAlive = alive;
    memset(mUpdateAt, 0, sizeof(mUpdateAt));
    if (strlen(update_at) < sizeof(mUpdateAt)) {
        memcpy(mUpdateAt, update_at, strlen(update_at));
    }
}

inline MT_CTSTR nCaplink::cFreeTagInfo::getUniqueId() const {
    // unproven
    return mUniqueId;
}

inline MT_CTSTR nCaplink::cFriendEntryInfo::getIcon() const {
    return mIcon;
}

inline MT_CTSTR nCaplink::cFriendEntryInfo::getNickname() const {
    return mNickname;
}

inline MT_CTSTR nCaplink::cFriendEntryInfo::getRequestAt() const {
    return mRequestAt;
}

inline s32 nCaplink::cFriendEntryInfo::getStatus() const {
    // unproven
    return mStatus;
}

inline MT_CTSTR nCaplink::cFriendEntryInfo::getUniqueId() const {
    return mUniqueId;
}

inline nCaplink::cFriendInfo::cFriendInfo() {
    // unproven
}

inline MT_CTSTR nCaplink::cFriendInfo::getAccordAt() const {
    return mAccordAt;
}

inline s8 nCaplink::cFriendInfo::getAlive() const {
    // unproven
    return mAlive;
}

inline s8 nCaplink::cFriendInfo::getAttribute() const {
    return mAttribute;
}

inline s8 nCaplink::cFriendInfo::getPrivacy() const {
    return mPrivacy;
}

inline nCaplink::cIgnoreUserInfo::cIgnoreUserInfo() {
    // unproven
}

inline MT_CTSTR nCaplink::cIgnoreUserInfo::getIgnoreAt() const {
    return mIgnoreAt;
}

inline MT_CTSTR nCaplink::cNotifyAppInfo::getNickname() const {
    return mNickname;
}

inline nCaplink::cResourceInfo::cResourceInfo(s32 resource_id, s32 resource_category_id, s8 resource_tye, MT_CTSTR resource_tag, MT_CTSTR resource_url, s8 alive) {
    mResourceId = resource_id;
    mResourceCategoryId = resource_category_id;
    mResourceType = resource_tye;
    memset(mResourceTag, 0, sizeof(mResourceTag));
    if (strlen(resource_tag) < sizeof(mResourceTag)) {
        memcpy(mResourceTag, resource_tag, strlen(resource_tag));
    }
    memset(mResourceUrl, 0, sizeof(mResourceUrl));
    if (strlen(resource_url) < sizeof(mResourceUrl)) {
        memcpy(mResourceUrl, resource_url, strlen(resource_url));
    }
    mAlive = alive;
}

inline MT_CTSTR nCaplink::cResourceInfo::getResourceUrl() const {
    return mResourceUrl;
}

inline nCaplink::cTagInfo::cTagInfo(s32 tag_id, MT_CTSTR tag_name) {
    // unproven
    mTagId = tag_id;
    MtMemory::set(mTagName, 0, sizeof(mTagName));
    if (strlen(tag_name) < sizeof(mTagName)) {
        MtMemory::copy(mTagName, tag_name, strlen(tag_name));
    }
}

inline s32 nCaplink::cTagInfo::getTagId() const {
    // unproven
    return mTagId;
}

inline MT_CTSTR nCaplink::cTagInfo::getTagName() const {
    // unproven
    return mTagName;
}

inline nCaplink::cTagVisibleInfo::cTagVisibleInfo(s32 tag_id, MT_CTSTR tag_name, s8 visible) {
    // unproven
    mTagId = tag_id;
    memset(mTagName, 0, sizeof(mTagName));
    size_t len = strlen(tag_name);
    if (len <= sizeof(mTagName) - 1) {
        memcpy(mTagName, tag_name, len);
    }
    mVisible = visible;
}

inline nCaplink::cUserBaseInfo::cUserBaseInfo() {
    // unproven
}

inline nCaplink::cUserBaseInfo::cUserBaseInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR icon_s) {
    MtMemory::set(mUniqueId, 0, sizeof(mUniqueId));
    if (strlen(unique_id) < sizeof(mUniqueId)) {
        MtMemory::copy(mUniqueId, unique_id, strlen(unique_id));
    }
    MtMemory::set(mNickname, 0, sizeof(mNickname));
    if (strlen(nickname) < sizeof(mNickname)) {
        MtMemory::copy(mNickname, nickname, strlen(nickname));
    }
    MtMemory::set(mIconNormalUrl, 0, sizeof(mIconNormalUrl));
    if (strlen(icon) < sizeof(mIconNormalUrl)) {
        MtMemory::copy(mIconNormalUrl, icon, strlen(icon));
    }
    MtMemory::set(mIconSmallUrl, 0, sizeof(mIconSmallUrl));
    if (strlen(icon_s) < sizeof(mIconSmallUrl)) {
        MtMemory::copy(mIconSmallUrl, icon_s, strlen(icon_s));
    }
}

inline MT_CTSTR nCaplink::cUserBaseInfo::getIconNormalUrl() const {
    return mIconNormalUrl;
}

inline MT_CTSTR nCaplink::cUserBaseInfo::getIconSmallUrl() const {
    return mIconSmallUrl;
}

inline MT_CTSTR nCaplink::cUserBaseInfo::getNickname() const {
    return mNickname;
}

inline MT_CTSTR nCaplink::cUserBaseInfo::getUniqueId() const {
    return mUniqueId;
}

inline nCaplink::cUserContentInfo::cUserContentInfo(MT_CTSTR content_id, MT_CTSTR character_name, s8 online, MT_CTSTR comment, s8 online_privacy, s8 visible) {
    memset(mContentId, 0, sizeof(mContentId));
    if (strlen(content_id) < sizeof(mContentId)) {
        memcpy(mContentId, content_id, strlen(content_id));
    }
    memset(mCharacterName, 0, sizeof(mCharacterName));
    if (strlen(character_name) < sizeof(mCharacterName)) {
        memcpy(mCharacterName, character_name, strlen(character_name));
    }
    mOnline = online;
    memset(mComment, 0, sizeof(mComment));
    if (strlen(comment) < sizeof(mComment)) {
        memcpy(mComment, comment, strlen(comment));
    }
    mOnlinePrivacy = online_privacy;
    mVisible = visible;
}

inline nCaplink::cUserProfile::cUserProfile() {
    // unproven
}

inline s8 nCaplink::cUserProfile::getCaptalkPrivacy() const {
    return mCaptalkPrivacy;
}

inline MT_CTSTR nCaplink::cUserProfile::getComment() const {
    return mComment;
}

inline s8 nCaplink::cUserProfile::getFindSearch() const {
    return mFindSearch;
}

inline s8 nCaplink::cUserProfile::getProfilePrivacy() const {
    return mProfilePrivacy;
}

inline nCaplink::cWebsocketServerInfo::cWebsocketServerInfo(MT_CTSTR host_name, s32 port, MT_CTSTR path, s32 loadaverage, s32 connections, MT_CTSTR last_life_datetime) {
    if (strlen(host_name) < sizeof(mHostname)) {
        memset(mHostname, 0, sizeof(mHostname));
        memcpy(mHostname, host_name, strlen(host_name));
    }
    mPort = port;
    if (strlen(path) < sizeof(mPath)) {
        memset(mPath, 0, sizeof(mPath));
        memcpy(mPath, path, strlen(path));
    }
    mLoadaverage = loadaverage;
    mConnections = connections;
    memset(mLastLifeDatetime, 0, sizeof(mLastLifeDatetime));
    if (strlen(last_life_datetime) < sizeof(mLastLifeDatetime)) {
        memcpy(mLastLifeDatetime, last_life_datetime, strlen(last_life_datetime));
    }
}

inline void nCaplink::cContentTagInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cContentTagInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cFreeTagInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cFreeTagInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cFriendEntryInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cFriendEntryInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cFriendInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cFriendInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cIgnoreUserInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cIgnoreUserInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cNotifyAppInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cNotifyAppInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cResourceInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cResourceInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cTagVisibleInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cTagVisibleInfo::DTI)->memFree(p_addr);
}

inline void* nCaplink::cTimelinePostCommentInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostCommentInfo::DTI)->memAlloc(sz, align, ::nCaplink::cTimelinePostCommentInfo::DTI.::MtDTI::mID);
}

inline void nCaplink::cTimelinePostCommentInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostCommentInfo::DTI)->memFree(p_addr);
}

inline void* nCaplink::cTimelinePostInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostInfo::DTI)->memAlloc(sz, align, ::nCaplink::cTimelinePostInfo::DTI.::MtDTI::mID);
}

inline void nCaplink::cTimelinePostInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostInfo::DTI)->memFree(p_addr);
}

inline void* nCaplink::cTimelinePostLikeInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostLikeInfo::DTI)->memAlloc(sz, align, ::nCaplink::cTimelinePostLikeInfo::DTI.::MtDTI::mID);
}

inline void nCaplink::cTimelinePostLikeInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cTimelinePostLikeInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cUserContentInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cUserContentInfo::DTI)->memFree(p_addr);
}

inline void nCaplink::cWebsocketServerInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cWebsocketServerInfo::DTI)->memFree(p_addr);
}
