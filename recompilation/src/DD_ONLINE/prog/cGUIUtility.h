#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtString.h"
#include "nCharacterData.h"
#include "nGUIExt.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "nQuest.h"
#include "rItemList.h"
#include "sItemManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sPadExt.h"
#include "../../XFramework/sUnit.h"

// Forward declarations
class CDataCharacterName;
class CDataJobChangeInfo;
class CDataNormalSkillParam;
class MtColor;
struct MtFloat2;
class MtString;
class MtTime;
class MtVector2;
class MtVector3;
class MtVector4;
class cContextInstHm;
class cContextPlayerInfo;
class cEquipData;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObj2D;
class cGUIObjChildAnimationRoot;
class cGUIObjColorAdjust;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObject;
class cHitInfoAfter;
class cItemParam;
class cUnit;
namespace nCharacterData { struct stCharacterName; }
namespace nGUIExt { struct HeadUiInfo; }
namespace nGUIExt { struct JobParam; }
namespace nGUIExt { class OcdIconInterface; }
namespace nGUIExt { struct stLearnNormalSkill; }
namespace nGUIExt { struct stNormalSkill; }
namespace rAcquirement { class cNormalSkillData; }
class rGUIMessage;
class uCharacter;
class uCoord;
class uDDOModel;
class uGUIBase;
class uGUIPopCmd01;
class uGUISystemMsg;
class uHuman;
class uPlayer;

// Declarations
struct CrestElementParam;
struct PawnFeedbackComment;
class cGUIUtility;

// Type aliases from DWARF
using CCharacterName = CDataCharacterName;
using CHAR_NAME = nCharacterData::stCharacterName;
using CJobChangeInfo = CDataJobChangeInfo;
using JobChangeInfoVec = MtTypedArray<CDataJobChangeInfo>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_STR = MT_CHAR*;
using NormalSkillParamVec = MtTypedArray<CDataNormalSkillParam>;
using __uint64_t = long unsigned int;
using f32 = float;
namespace nGUIExt { using StringItemCategoryName = MtStringEx<128>; }
namespace nGUIExt { using StringKeyCustomIconTag = MtStringEx<128>; }
namespace nGUIExt { using StringKeyName = MtStringEx<128>; }
using s32 = int;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

struct CrestElementParam
{
public:
    enum TYPE
    {
        TYPE_HIDE = 0,
        TYPE_PLUS_NUMBER = 1,
        TYPE_MINUS_PERCENT = 2,
        TYPE_ABILITY = 3,
    };
public:
    TYPE mType;  // offset: 0x0
    u32 mMsgId;  // offset: 0x4
};

struct PawnFeedbackComment
{
public:
    const u32* commentMsgIds;  // offset: 0x0
    u8 commentNum;  // offset: 0x8
    u8 commentIds[5][5];  // offset: 0x9
};

class cGUIUtility
{
public:
    enum ICON_TAG_JOINT_TYPE
    {
        ICON_TAG_JOINT_TYPE_NONE = 0,
        ICON_TAG_JOINT_TYPE_PLUS = 1,
    };
    enum ICON_TAG_OUT_TYPE
    {
        ICON_TAG_OUT_TYPE_ALL = 0,
        ICON_TAG_OUT_TYPE_BASE = 1,
        ICON_TAG_OUT_TYPE_MODIFIER = 2,
    };
    enum
    {
        MTSTYPE_BIT_YEAR = 32,
        MTSTYPE_BIT_MONTH = 16,
        MTSTYPE_BIT_DAY = 8,
        MTSTYPE_BIT_HOUR = 4,
        MTSTYPE_BIT_MINUTE = 2,
        MTSTYPE_BIT_SEC = 1,
    };
    enum
    {
        MTSTYPE_ALL = 62,
        MTSTYPE_MONTH = 30,
        MTSTYPE_DAY = 14,
        MTSTYPE_HOUR = 6,
        MTSTYPE_MINUTE = 2,
        MTSTYPE_DATE = 56,
    };
public:
    struct stJobItemEquipInfo;
public:
    struct stJobItemEquipInfo
    {
    public:
        rItemList::rItemParam* param;  // offset: 0x0
        u32 num;  // offset: 0x8
        u32 dispNum;  // offset: 0xc
    };
public:
    static void makeDateString(u64 time, MtString& rStr);
    static void makeDateString(MtTime& rTime, MtString& rStr);
    static void makeDateTimeString(u64 time, MtString& rStr, u8 uType);
    static void makeDateTimeString(MtTime& rTime, MtString& rStr, u8 uType);
    static void makeMinuteAndSecondString(s32 frame, MtString& rStr);
    static void makeTimeUnitString(MtStringEx<32>& rStr, u64 seconds, bool isRoundUp);
    static void makePastTime(u64 time, MtString& rStr);
    static void makeFutureTimeAfter(u64 time, MtString& rStr);
    static void makeFutureTimeLimit(u64 time, MtString& rStr);
    static void makeNumberString(MtString& rStr, s32 num, bool bSigned);
    static void makeExpString(s32 sExp, MtString& rStr, bool bSigned);
    static void makeMoneyString(s32 sMoney, MtString& rStr, bool bSigned);
    static void makeRimString(s32 sRim, MtString& rStr, bool bSigned);
    static void makeJpString(s32 sJp, MtString& rStr, bool bSigned);
    static void makeGpString(s32 sGp, MtString& rStr, bool bSigned);
    static void makeDogmaString(s32 sDogma, MtString& rStr, bool bSigned);
    static void makePointString(s32 num, u32 type, MtString& rStr, bool bSigned);
    static void makeItemName(MtString& rStr, cItemParam* pParam);
    static void makeItemName(MtString& rStr, u32 item_id, u32 plus_value);
    static void makeItemName(MtString& rStr, MT_CTSTR name, u32 plus_value);
    static MT_CTSTR getItemName(u32 item_id);
    static void makeItemNameWithGrade(MtString& Str, u32 ItemId);
    static void makeItemParamAbilityName(MtStringEx<128>& rStr, rItemList::rParam* param);
    static MT_CTSTR toLowerString(MT_CHAR* pSrc);
    static MT_CTSTR toUpperString(MT_CHAR* pSrc);
    static MT_CTSTR toEnd3Dots(MT_CHAR* pSrc, u32 uLen);
    static u32 getCharNum(MT_CTSTR pSrc);
    static void getStrFromCharNum(MT_STR pDst, MT_CTSTR pSrc, u32 uCharNum, u32 uLenMax);
    static void TruncateStr(MtString& rStr, MT_CTSTR pSrc, u32 num, u32 truncateNum, MT_CHAR truncateChar);
    static void convSJIStoUTF8(const MT_CHAR* pSrcSjis, MT_CHAR* pDstUtf8, u32 bufSizeUtf8);
    static void convUTF8toSJIS(MT_CTSTR pSrcUtf8, MT_CHAR* pDstSjis, u32 bufSizeSjis);
    static void makeCharName(MtString& rStr, nGUIExt::NAME_TYPE type, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanShortName);
    static void makeCharName(MtString& rStr, const CCharacterName& name);
    static void makeCharName(MtString& rStr, const cContextInstHm* pContext, nGUIExt::NAME_TYPE type);
    static nGUIExt::NAME_TYPE ConvertNameDispToNameType(u8 nameDispType, bool isClanName);
    static void TruncateCharName(MtString& rStr, nGUIExt::NAME_TYPE type, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanShortName);
    static void convertEditNameString(MtString& str, MT_CTSTR name);
    static void makeColorTag(MtString& rStr, const MtColor& col);
    static bool SetFitString(MT_STR buffer, u32 bufferSize, MT_CTSTR str, const cGUIObjMessage* targetObjMessage, MT_CTSTR ellipsis);
    static f32 GetStringWidth(MT_CTSTR str, const cGUIObjMessage* targetObjMessage);
    static void GetItemEquipCategoryName(nGUIExt::StringItemCategoryName& itemCategoryName, const rItemList::rItemParam* itemParam, const rGUIMessage* resGmdParameter, const rGUIMessage* resGmdJewelryCategory);
    static void GetItemEquipCategoryName(nGUIExt::StringItemCategoryName& itemCategoryName, u32 itemId, const rGUIMessage* resGmdParameter, const rGUIMessage* resGmdJewelryCategory);
    static bool getCrestElementParamMsg(rItemList::rItemParam* pItemParam, u32 element_index, const rGUIMessage* pMsgParam, MtStringEx<128>& ret_str);
    static bool isSalon(nGUIExt::CHARA_EDIT edit);
    static void convertMtColorFromIntensityColor(MtVector4& src, MtColor& dest);
    static s32 getOnBitIndex(u32 bit, u32 index);
    static s32 getKetaNum(s32 val);
    static f32 getScaleForDefaultResolution(f32 fScaleRate);
    static void AdjustMouseCollisionSize(cGUIObjPolygon* objMouseCollision, f32 height);
    static cContextInstHm* getContext(nGUIExt::TARGET who, u32 charaId);
    static u32 getJobId(nGUIExt::TARGET who, u32 charaId);
    static void getEquipData(nGUIExt::TARGET who, u32 charaId, cEquipData* pData);
    static cItemParam* getItemParamFromUID(MT_CTSTR uid, sItemManager::STORAGE_FILLTER_TYPE filter_type);
    static u32 getCrestItemId(cItemParam* pParam, u32 index);
    static f32 getCrestIconFrame(rItemList::rItemParam* pItemParam);
    static f32 getCrestIconFrame(u32 item_id);
    static f32 getCrestIconFrame(cItemParam* pParam, u32 index);
    static const MtColor& getColorFromCraftColorNo(u32 color_no);
    static bool isEnableEquipIcon(u32 SlotNo, u32 JobId, u32 EquipJewelryNum);
    static s32 getItemParamPhysicalTypeFixFrame(u32 itemParamPhysicalType);
    static s32 getPhysicalTypeFixFrame(const rItemList::rItemParam* pParam);
    static s32 getPhysicalTypeFixFrame(const cEquipData& equipData, bool isMain);
    static s32 getItemParamElementTypeFixFrame(u32 itemParamElementType);
    static s32 getElementTypeFixFrame(const rItemList::rItemParam* pParam);
    static s32 getGameElementTypeFixFrame(u32 gameElementType);
    static s32 getElementTypeFixFrame(const cEquipData& equipData, bool isMain);
    static f32 getQuestFrame(nQuest::QUEST_TYPE quest_type);
    static void copyParameter(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag);
    static bool isEquipLantern();
    static void convertNormalSkillList(const cContextPlayerInfo* pPlinfo, nHuman::JOB_ENUM JobId, nGUIExt::stNormalSkill(&OutBuff)[20]);
    static void convertNormalSkillLearnList(const NormalSkillParamVec& LearnedList, nHuman::JOB_ENUM JobId, nGUIExt::stLearnNormalSkill(&OutBuff)[20]);
    static const rAcquirement::cNormalSkillData* getNormalSkillData(nHuman::JOB_ENUM JobId, u32 SkillNo);
    static nHuman::HM_SKILL_LV getNormalSkillLevel(nHuman::JOB_ENUM JobId, u32 Index, u32 SlotNo);
    static nHuman::HM_SKILL_LV getNormalSkillMaxLevel(nHuman::JOB_ENUM JobId, u32 SlotNo);
    static void setGUIUnitEnable(uGUIBase* pBase, bool b);
    static void setVisible(cGUIInstance* p, bool b);
    static void setVisible(cGUIObject* p, bool b);
    static void setVisible(cUnit* p, bool b);
    static bool isVisible(const cGUIInstance* p);
    static bool isVisible(const cGUIObject* p);
    static void setExecute(cGUIInstance* p, bool b);
    static void setExecuteTree(cGUIInstance* p, bool b);
    static bool isExecute(cGUIInstance* p);
    static MtVector4 getPos(const cGUIInstNull* p);
    static MtVector4 getPos(const cGUIObj2D* p);
    static MtVector3 getPos(const uCoord*);
    static void setPos(cGUIInstNull* p, const MtVector4& pos);
    static void setPos(cGUIObj2D* p, const MtVector4& pos);
    static void setPos(uCoord*, const MtVector3&);
    static f32 getPosX(const cGUIInstNull* p);
    static f32 getPosX(const cGUIObj2D* p);
    static f32 getPosY(const cGUIInstNull* p);
    static f32 getPosY(const cGUIObj2D* p);
    static void setPosX(cGUIInstNull* p, f32 v);
    static void setPosX(cGUIObj2D* p, f32 v);
    static void setPosY(cGUIInstNull* p, f32 v);
    static void setPosY(cGUIObj2D* p, f32 v);
    static void setScaleX(cGUIInstNull* p, f32 v);
    static void setScaleY(cGUIInstNull* p, f32 v);
    static void setMessage(cGUIObjMessage* p, MT_CTSTR msg);
    static void setMessage(cGUIObjMessage* p, MT_CTSTR msg, u32 length);
    static f32 getMsgWidth(const cGUIObjMessage* p);
    static f32 getMsgHeight(const cGUIObjMessage* p);
    static u32 getMsgLineNum(const cGUIObjMessage* p);
    static void setAnalyzeTag(cGUIObjMessage* p, bool b);
    static void clearMessage(cGUIObjMessage* p);
    static MtVector2 getScreenPos(const cGUIInstance* p);
    static MtVector2 getScreenPos(const cGUIObject* p);
    static void setCurrentFrame(cGUIInstAnimation* pInst, f32 frame, bool fix);
    static void setCurrentFrame(cGUIObject* pObj, f32 frame, bool fix);
    static void setCurrentFrame(cGUIObjChildAnimationRoot* pObj, f32 frame);
    static void setCurrentFrameTree(cGUIObject* pObj, f32 frame, bool fix);
    static void setCurrentFrameTree(cGUIInstAnimation* pInstAnim, f32 frame, bool fix);
    static f32 getCurrentFrame(const cGUIInstAnimation* pInst);
    static f32 getCurrentFrame(const cGUIObjChildAnimationRoot* pObjChildAnimRoot);
    static f32 getCurrentFrame(const cGUIObject* pObj);
    static void setSequenceId(cGUIInstAnimation* pInst, u32 id, bool reset);
    static void setSequenceId(cGUIObjChildAnimationRoot* pObjChildAnimRoot, u32 id, bool reset);
    static u32 getSequenceId(const cGUIInstAnimation* pInst);
    static u32 getSequenceId(const cGUIObjChildAnimationRoot* pObjChildAnimRoot);
    static f32 getStopFrame(const cGUIInstAnimation*);
    static f32 getFrameCount(const cGUIInstAnimation* pInst);
    static f32 getFrameCount(const cGUIObject* pObj);
    static MtVector3 toVector3(const MtVector2& v);
    static MtVector2 toVector2(const MtVector3&);
    static void setAmbientColor(cGUIInstAnimation* pInst, const MtColor& color);
    static void setAmbientColor(cGUIObjColorAdjust* pObj, const MtColor& color);
    static void setColor(cGUIObjPolygon* pObj, const MtColor& color);
    static void setColor(cGUIObjMessage* pObj, const MtColor& color);
    static void setAlpha(cGUIObjMessage* pObj, u8 alpha);
    static MtVector4 getColorScale(const cGUIInstNull*);
    static MtVector4 getColorScale(const cGUIObjColorAdjust*);
    static void setColorScale(cGUIInstNull* pInst, const MtVector4& colorScale);
    static void setColorScale(cGUIObjColorAdjust* obj, const MtVector4& colorScale);
    static void addChildUnit(uGUIBase* pParent, uGUIBase* pChild);
    static MT_CTSTR GetStageName(s32 stageNo);
    static MT_CTSTR GetSpotName(s32 spotId);
    static MT_CTSTR GetMsgFromIndexName(const rGUIMessage* pGmd, MT_CTSTR index_name);
    static MT_CTSTR GetMsgFromIndexName(const rGUIMessage* pGmd, MT_CTSTR index_seed, u32 id);
    static MT_CTSTR GetFuncClassName(u32 funcClassId);
    static MT_CTSTR GetOmMapIconName(u32 omMapIcon);
    static MT_CTSTR GetOmFuncClassName(u32 omId);
    static MT_CTSTR GetOcdName(u32 ocdId);
    static MT_CTSTR getPawnStatusStr(uGUIBase* pGUI, u32 status);
    static MT_CTSTR getPawnShareRangeStr(uGUIBase* pGUI, u32 shareRange);
    static MT_CTSTR getWeightRankMsg(rGUIMessage* pMsgData, u32 rank);
    static MT_CTSTR GetPawnPersonalityStr(uGUIBase* pGUI, u32 pawnPersonality);
    static MT_CTSTR getPlayPurposeMainStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getPlayPurposeSubStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getPlayStyleStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getClanMottoStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getClanDayStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getClanHourStr(uGUIBase* pGUI, u32 index);
    static MT_CTSTR getClanFeatureStr(uGUIBase* pGUI, u32 index);
    static f32 getClanRankAnimFrame(u32 Rank);
    static MT_CTSTR GetChargeCourseName(u32 courseId);
    static void GetChargeEffectMessage(MtString& ret_str, u32 effect, bool isAdd);
    static bool IsChargeAttributeEnable(u32 attr);
    static void GetChargeEffectFromAttribute(MtString& ret_str, u32 attr);
    static MT_CTSTR getEquipPartsName(rGUIMessage* pGMDRes, u32 Slot);
    static MT_CTSTR getEquipPartsNameFromCategory(rGUIMessage* pGMDRes, u32 category);
    static MT_CTSTR getEquipPartsNameFromItemParam(rGUIMessage* pGMDRes, rItemList::rItemParam* pItemParam);
    static void getCustomSkillIconTagForTrgBtn(nGUIExt::StringKeyCustomIconTag& outIconTag, nGUIExt::CUSTOM_SKILL_PALLET PalletId);
    static void getCustomSkillIconTagForBtn(nGUIExt::StringKeyCustomIconTag& outIconTag, nGUIExt::CUSTOM_SKILL_PALLET PalletId);
    static MT_CTSTR getIconRCFromBtn(sPadExt::PAD_BTN_TYPE btn, bool bKeyAll);
    static MT_CTSTR getIconRCFromKB(sKeyboard::KB_TYPE key);
    static MT_CTSTR getRawPadIconTag(u32 pad);
    static MT_CTSTR getRawKeyIconTag(u32 key);
    static MT_CTSTR getRawMouseIconTag(u32 mouse);
    static void getPadIconTag(nGUIExt::StringKeyCustomIconTag* outBaseIconTag, nGUIExt::StringKeyCustomIconTag* outModifierIconTag, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlankTag, bool isModifierBlankTag);
    static void getKeyIconTag(nGUIExt::StringKeyCustomIconTag* outBaseIconTag, nGUIExt::StringKeyCustomIconTag* outModifierIconTag, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlankTag, bool isModifierBlankTag);
    static void getIconTag(nGUIExt::StringKeyCustomIconTag* outBaseIconTag, nGUIExt::StringKeyCustomIconTag* outModifierIconTag, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlankTag, bool isModifierBlankTag);
    static void joinIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, MT_CTSTR baseIconTag, MT_CTSTR modifierIconTag, ICON_TAG_JOINT_TYPE jointType, bool isInvert);
    static void getPadIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static void getKeyIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static void getIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static void getRawPadText(nGUIExt::StringKeyName& keyName, u32 pad);
    static void getRawKeyText(nGUIExt::StringKeyName& keyName, u32 key);
    static void getPadText(nGUIExt::StringKeyName* outBaseText, nGUIExt::StringKeyName* outModifierText, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlank, bool isModifierBlank);
    static void getKeyText(nGUIExt::StringKeyName* outBaseText, nGUIExt::StringKeyName* outModifierText, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlank, bool isModifierBlank);
    static void getKeyCustomText(nGUIExt::StringKeyName* outBaseText, nGUIExt::StringKeyName* outModifierText, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlank, bool isModifierBlank);
    static void joinKeyCustomText(nGUIExt::StringKeyName& outText, MT_CTSTR baseText, MT_CTSTR modifierText, ICON_TAG_JOINT_TYPE jointType, bool isInvert);
    static void getPadText(nGUIExt::StringKeyName& outText, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static void getKeyText(nGUIExt::StringKeyName& outText, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static void getKeyCustomText(nGUIExt::StringKeyName& outText, nKeyCustom::KB_CUSTOM keyCustom, ICON_TAG_OUT_TYPE outType, ICON_TAG_JOINT_TYPE jointType, u32 flags);
    static s32 GetJobParamNum();
    static const nGUIExt::JobParam* GetJobParam(s32 dispIndex);
    static const nGUIExt::JobParam* GetJobParamFromJobId(u32 jobId);
    static s32 GetValidJobNum();
    static nHuman::JOB_ENUM GetValidJobId(s32 dispIndex);
    static s32 GetValidJobIndex(nHuman::JOB_ENUM jobId);
    static MT_CTSTR GetJobInfoMsg(rGUIMessage* pGMDRes, u32 jobId);
    static const CJobChangeInfo* GetJobChangeInfo(const JobChangeInfoVec& jobChangeList, s32 dispIndex);
    static void setupGradeIcon(cGUIInstAnimation* (&grade_icon)[4], rItemList::rItemParam* pItemParam);
    static u32 getPlayerTotalJobLevel();
    static u32 getMyPawnTotalJobLevel(u32 PawnId);
    static u32 getTotalJobLevel(const cContextInstHm* pContext);
    static bool IsDirectChat();
    static s32 CalcPageNum(s32 itemNum, s32 itemNumPerPage);
    static s32 CalcDispNum(s32 itemNum, s32 itemNumPerPage, s32 pageIndex);
    static const nGUIExt::HeadUiInfo* GetHeadUiInfoPtr(nGUIExt::HEAD_UI_TYPE headUiType);
    static void GetHeadUiInfo(nGUIExt::HeadUiInfo& headUiInfo, nGUIExt::HEAD_UI_TYPE headUiType);
    static f32 CalcHeadUiAlpha(const nGUIExt::HeadUiInfo& headUiInfo, const MtVector3& targetPos, const MtVector3& uiPos, uPlayer* player, f32 sizeRate);
    static bool IsPartyEntry(const cContextInstHm* contextInstHm);
    static f32 GetCurseHpRate(const uCharacter* character);
    static void SetCurseGaugeObj(cGUIObject* curseGaugeObj, f32 hpRate);
    static bool IsValidOcdId(u32 ocdId);
    static bool IsValidAccumulationOcdId(u32 ocdId);
    static u32 GetDispOcdId(u32 ocdId);
    static u32 UpdateOcdIcon(nGUIExt::OcdIconInterface& ocdIconInterface, f32 deltaTime);
    static nGUIExt::DAMAGE_UI_MODEL_TYPE GetDamageUiModelType(uDDOModel* model);
    static uDDOModel* GetDamageUiAttackerModel(cHitInfoAfter& hitInfo);
    static bool GetJobItemEquipInfo(stJobItemEquipInfo& jobItemEquipInfo, uHuman* human, nCharacterData::EQUIP_SLOT_TYPE equipSlotType);
    static bool GetJobItemEquipInfo(stJobItemEquipInfo& jobItemEquipInfo, uHuman* human, nCharacterData::ARROW_EQUIP arrowEquip);
    static bool IsItemEnableSeal(const rItemList::rItemParam* itemParam);
    static MT_CTSTR GetPawnFeedbackComment(uGUIBase* pGUI, u8 feedbackType, u8 starNum, u8 commentNo);
    static uGUISystemMsg* reqDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4, bool isChatSubMenu);
    static uGUISystemMsg* reqDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, bool isCancelOff, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4, bool isChatSubMenu);
    static uGUISystemMsg* createPawnSelectDialog(MT_CTSTR title, u32 select_pawn_id);
    static uGUIPopCmd01* createPopCmd01(MOVE_LINE moveLine, u32 pointerPriority, u64 unitGroup, bool isChatSubMenu, bool isSingleton);
    static u64 getPastTime(u64 time);
    static u64 getFutureTime(u64 time);
    static void setURL(MtString& Str, u32 Type, MT_CTSTR pAddStr);
    static void setItemAddURL(MtString& Str, u32 Type, u32 LineupID, u32 ItemID);
    static bool replaceNGWord(MtString& DestStr, MT_CTSTR pSrcStr, u32 Length);
    static bool replaceNGWord(MtString& DestStr, const MtString& SrcStr);
    static u32 getCaplinkFriendAttrMsgIndex(u32 attr);
private:
    static bool copyParameterlValueSet(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag);
    static bool copyParameterCheck(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag);
    static bool copyParameterLoop(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag);
    static f32 adjustResolutionScaleNum(f32 OrgScale);
public:
    template <typename T> static void setSizeX(T p, f32 val);
    template <int T> static MT_CTSTR getNumberString(MtStringEx<T>& tmp, s32 n);
    template <typename T> static MtFloat2 getSize(const T* p);
    template <typename T> static void setSize(T p, MtFloat2 val);
    template <typename T> static void setSizeY(T p, f32 val);
    template <typename T> static MtColor getColor(T* p);
    template <typename T> static void setClanRankIcon(T* pIcon, u32 Rank);
    template <int size> static MT_CTSTR makeCharName(MtStringEx<size>& rStr, MT_CTSTR firstName, MT_CTSTR lastName);
    template <int size> static MT_CTSTR makeCharName(MtStringEx<size>& rStr, const CHAR_NAME& name);
    template <int size> static MT_CTSTR makeCharName(MtStringEx<size>& rStr, const CCharacterName& name);
    template <typename T> static void copyParameter(T& obj, u32 flag);
    template <int _size> static MT_CTSTR getServerLobbyStr(MtStringEx<_size>& tmp, u32 server, u32 lobby, u8 onlineStatus);
    template <int SIZE> static void makeTotalClanPoint(MtStringEx<SIZE>& out, u32 totalClanPoint, u32 nextClanPoint);
    template <typename T> static u32 getPriority(T* p);
    template <typename T> static void setPriority(T* p, u32 prio);
public:
    static const MT_CTSTR DefaultEllipsis;
    static const u32 FLAG_COPY_PRM_SEQ = 1;
    static const u32 FLAG_COPY_PRM_POS_X = 2;
    static const u32 FLAG_COPY_PRM_POS_Y = 4;
    static const u32 FLAG_COPY_PRM_POS = 8;
    static const u32 FLAG_COPY_PRM_DEFAULT = 1;
    static const u32 ICON_TAG_FLAG_NONE = 0;
    static const u32 ICON_TAG_FLAG_INVERT = 1;
    static const u32 ICON_TAG_FLAG_BLANK_OFF = 2;
};

// Included after the classes: the generic bodies below need these complete.
#include "Protocol/PacketData/JobMaster.h"
#include "cAcquirementData.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cUnit.h"
#include "rAcquirement.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uHuman.h"

template <typename T>
void cGUIUtility::setSizeX(T p, f32 val) {
    if (p != nullptr) {
        MtFloat2 size(val, p->getSize().y);
        p->setSize(size);
    }
}

template <int T>
MT_CTSTR cGUIUtility::getNumberString(MtStringEx<T>& tmp, s32 n) {
    tmp.format("%d", n);
    return tmp;
}

template <typename T>
MtFloat2 cGUIUtility::getSize(const T* p) {
    return p != nullptr ? p->getSize() : MtFloat2::Zero;
}

template <typename T>
void cGUIUtility::setSize(T p, MtFloat2 val) {
    if (p != nullptr) {
        p->setSize(val);
    }
}

template <typename T>
void cGUIUtility::setSizeY(T p, f32 val) {
    if (p != nullptr) {
        MtFloat2 size(p->getSize().x, val);
        p->setSize(size);
    }
}

template <typename T>
MtColor cGUIUtility::getColor(T* p) {
    return p != nullptr ? p->getColor() : sGUIExt::FONT_COLOR_DEFAULT;
}

template <int size>
MT_CTSTR cGUIUtility::makeCharName(MtStringEx<size>& rStr, MT_CTSTR firstName, MT_CTSTR lastName) {
    if (firstName[0] != 0) {
        if (lastName[0] != 0) {
            rStr.format("%s %s", firstName, lastName);
        } else {
            rStr = firstName;
        }
    } else {
        rStr = static_cast<MT_CTSTR>(nullptr);
    }
    return rStr.ptr();
}

template <int size>
MT_CTSTR cGUIUtility::makeCharName(MtStringEx<size>& rStr, const CCharacterName& name) {
    return makeCharName(rStr, name.m_wstrFirstName, name.m_wstrLastName);
}

template <int _size>
MT_CTSTR cGUIUtility::getServerLobbyStr(MtStringEx<_size>& tmp, u32 server, u32 lobby, u8 onlineStatus) {
    if (onlineStatus == 12) {
        tmp = "";
    } else {
        tmp.format("%03d", server);
    }
    return tmp;
}

template <int SIZE>
void cGUIUtility::makeTotalClanPoint(MtStringEx<SIZE>& out, u32 totalClanPoint, u32 nextClanPoint) {
    if (nextClanPoint != 0) {
        out.format("%u/%u", totalClanPoint, nextClanPoint);
    } else {
        out.format("%u/-", totalClanPoint);
    }
}

template <typename T>
void cGUIUtility::setPriority(T* p, u32 prio) {
    if (p != nullptr) {
        p->setPriority(prio);
    }
}

#include <stdio.h>
inline MT_CTSTR cGUIUtility::GetFuncClassName(u32 funcClassId) {
    MT_CTSTR func_class_name = nullptr;
    if (funcClassId != 0) {
        rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFuncClassName();
        if (r_msg != nullptr) {
            MtStringEx<32> func_class_msg_name;
            func_class_msg_name.format("FUNC_CLASS_NAME_%d", funcClassId);
            const rGUIMessage::INDEX* const r_msg_index = r_msg->getIndex(func_class_msg_name);
            if (r_msg_index != nullptr) {
                func_class_name = r_msg->getMessage(r_msg_index->index);
            }
        }
    }
    return func_class_name;
}

inline const nGUIExt::HeadUiInfo* cGUIUtility::GetHeadUiInfoPtr(nGUIExt::HEAD_UI_TYPE headUiType) {
    // workaround
    extern const nGUIExt::HeadUiInfo elf_HeadUiInfos_253b220[15] __asm__("_ZL11HeadUiInfos") __attribute__((visibility("hidden")));
    if (headUiType < 0 || static_cast<u32>(headUiType) >= nGUIExt::HEAD_UI_TYPE_NUM) {
        return nullptr;
    }
    return &elf_HeadUiInfos_253b220[headUiType];
}

inline bool cGUIUtility::GetJobItemEquipInfo(cGUIUtility::stJobItemEquipInfo& jobItemEquipInfo, uHuman* human, nCharacterData::EQUIP_SLOT_TYPE equipSlotType) {
    bool result = false;
    if (human != nullptr) {
        switch (equipSlotType) {
        case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
        case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
        {
            const u32 item_id = human->getContextInterface().getContextEquip().getEquip(equipSlotType, nCharacterData::EQUIP_TYPE_PERFORMANCE, true);
            if (item_id != 0) {
                rItemList::rItemParam* const item_param = sItemManager::getInstance()->getItemParam(item_id);
                if (item_param != nullptr) {
                    u32 item_num = 0;
                    sItemManager::cItemBag* const item_bag = human->mpItemBag;
                    if (item_bag != nullptr) {
                        item_num = item_bag->getItemTotalNum(item_id);
                    }
                    jobItemEquipInfo.param = item_param;
                    jobItemEquipInfo.num = item_num;
                    jobItemEquipInfo.dispNum = item_num < 999u ? item_num : 999u;
                    result = true;
                }
            }
            break;
        }
        }
    }
    return result;
}

inline void cGUIUtility::clearMessage(cGUIObjMessage* p) {
    setMessage(p, nullptr);
}

inline f32 cGUIUtility::getCrestIconFrame(cItemParam* pParam, u32 index) {
    return getCrestIconFrame(getCrestItemId(pParam, index));
}

inline f32 cGUIUtility::getCurrentFrame(const cGUIObjChildAnimationRoot* pObjChildAnimRoot) {
    return pObjChildAnimRoot != nullptr ? pObjChildAnimRoot->getChildAnimationCurrentFrame() : 0.0f;
}

inline f32 cGUIUtility::getFrameCount(const cGUIObject* pObj) {
    // unproven
    return pObj != nullptr ? static_cast<f32>(pObj->getFrameCount()) : 0.0f;
}

inline s32 cGUIUtility::getGameElementTypeFixFrame(u32 gameElementType) {
    rItemList::rItemParam::ELEMENT_TYPE item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_NUM;
    switch (gameElementType) {
    case 1:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_NONE;
        break;
    case 2:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_FIRE;
        break;
    case 3:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_ICE;
        break;
    case 4:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_THUNDER;
        break;
    case 5:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_SAINT;
        break;
    case 6:
        item_param_element_type = rItemList::rItemParam::ELEMENT_TYPE_DARK;
        break;
    default:
        break;
    }
    return getItemParamElementTypeFixFrame(item_param_element_type);
}

inline s32 cGUIUtility::getItemParamElementTypeFixFrame(u32 itemParamElementType) {
    switch (itemParamElementType) {
    case rItemList::rItemParam::ELEMENT_TYPE_NONE:
        return 0;
    case rItemList::rItemParam::ELEMENT_TYPE_FIRE:
        return 1;
    case rItemList::rItemParam::ELEMENT_TYPE_ICE:
        return 2;
    case rItemList::rItemParam::ELEMENT_TYPE_THUNDER:
        return 3;
    case rItemList::rItemParam::ELEMENT_TYPE_SAINT:
        return 5;
    case rItemList::rItemParam::ELEMENT_TYPE_DARK:
        return 4;
    default:
        return 0;
    }
}

inline s32 cGUIUtility::getItemParamPhysicalTypeFixFrame(u32 itemParamPhysicalType) {
    switch (itemParamPhysicalType) {
    case rItemList::rItemParam::PHYSICAL_TYPE_SWORD:
        return 20;
    case rItemList::rItemParam::PHYSICAL_TYPE_HIT:
        return 21;
    case rItemList::rItemParam::PHYSICAL_TYPE_ARROW:
        return 22;
    }
    return 0;
}

inline u32 cGUIUtility::getMsgLineNum(const cGUIObjMessage* p) {
    return p != nullptr ? p->getLineNum(0u) : 0u;
}

inline f32 cGUIUtility::getMsgWidth(const cGUIObjMessage* p) {
    if (p != nullptr) {
        return p->getMessageWidth();
    }
    return 0.0f;
}

inline nHuman::HM_SKILL_LV cGUIUtility::getNormalSkillLevel(nHuman::JOB_ENUM JobId, u32 Index, u32 SlotNo) {
    u32 lv = 0;
    const cAcquirement::cNormalSkillData* pSkillData = static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(JobId);
    if (pSkillData != nullptr) {
        for (u32 i = 0; i < pSkillData->length(); i++) {
            const rAcquirement::cNormalSkillData* pData = pSkillData->getData(i);
            if (pData != nullptr && pData->mSlotNo == SlotNo && pData->mSkillNo != 0) {
                if (lv < nHuman::HM_SKILL_LV_MAX) {
                    lv++;
                }
                if (pData->mIndex == Index) {
                    break;
                }
            }
        }
    }
    return static_cast<nHuman::HM_SKILL_LV>(lv);
}

inline MtVector4 cGUIUtility::getPos(const cGUIInstNull* p) {
    return p != nullptr ? p->getPosition() : MtVector4::Zero;
}

inline MtVector4 cGUIUtility::getPos(const cGUIObj2D* p) {
    return p != nullptr ? p->getPosition() : MtVector4::Zero;
}

inline f32 cGUIUtility::getPosX(const cGUIInstNull* p) {
    return p != nullptr ? p->getPositionX() : 0.0f;
}

inline f32 cGUIUtility::getPosX(const cGUIObj2D* p) {
    return p != nullptr ? p->getPositionX() : 0.0f;
}

inline f32 cGUIUtility::getPosY(const cGUIInstNull* p) {
    return p != nullptr ? p->getPositionY() : 0.0f;
}

inline f32 cGUIUtility::getPosY(const cGUIObj2D* p) {
    return p != nullptr ? p->getPositionY() : 0.0f;
}

inline MtVector2 cGUIUtility::getScreenPos(const cGUIInstance* p) {
    if (p != nullptr) {
        MtVector2 pos;
        pos.x = p->mMat.m[3].x;
        pos.y = p->mMat.m[3].y;
        return pos;
    }
    return MtVector2::Zero;
}

inline MtVector2 cGUIUtility::getScreenPos(const cGUIObject* p) {
    // unproven
    return p != nullptr ? MtVector2(p->mMat.m[3].x, p->mMat.m[3].y) : MtVector2::Zero;
}

inline u32 cGUIUtility::getSequenceId(const cGUIInstAnimation* pInst) {
    return pInst != nullptr ? pInst->getSequenceId() : 0;
}

inline u32 cGUIUtility::getSequenceId(const cGUIObjChildAnimationRoot* pObjChildAnimRoot) {
    return pObjChildAnimRoot != nullptr ? pObjChildAnimRoot->getChildSequenceId() : 0;
}

inline u32 cGUIUtility::getTotalJobLevel(const cContextInstHm* pContext) {
    u32 total = 0;
    if (pContext != nullptr) {
        const cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pInfo != nullptr) {
            const JobChangeInfoVec& list = static_cast<sGUIExt*>(sGUI::getInstance())->getJobChangeList(cContextInterface::getPawnId(pContext));
            for (u32 i = 0; i < list.length(); i++) {
                total += pInfo->getLevelJob(list[i]->m_ucJobID);
            }
        }
    }
    return total;
}

inline bool cGUIUtility::isExecute(cGUIInstance* p) {
    return p != nullptr && p->isExecute();
}

inline bool cGUIUtility::isVisible(const cGUIInstance* p) {
    return p != nullptr && p->isVisible();
}

inline bool cGUIUtility::isVisible(const cGUIObject* p) {
    return p != nullptr && p->isVisible();
}

inline void cGUIUtility::setAnalyzeTag(cGUIObjMessage* p, bool b) {
    if (p != nullptr) {
        p->setAnalyzeTag(b);
    }
}

inline void cGUIUtility::setColor(cGUIObjMessage* pObj, const MtColor& color) {
    if (pObj != nullptr) {
        pObj->setColor(color);
    }
}

inline void cGUIUtility::setColorScale(cGUIInstNull* pInst, const MtVector4& colorScale) {
    // unproven
    if (pInst != nullptr) {
        pInst->setColorScale(colorScale);
    }
}

inline void cGUIUtility::setCurrentFrame(cGUIInstAnimation* pInst, f32 frame, bool fix) {
    if (pInst != nullptr) {
        pInst->setCurrentFrame(frame, fix);
    }
}

inline void cGUIUtility::setCurrentFrame(cGUIObject* pObj, f32 frame, bool fix) {
    if (pObj != nullptr) {
        pObj->setCurrentFrame(frame, fix);
    }
}

inline void cGUIUtility::setCurrentFrame(cGUIObjChildAnimationRoot* pObj, f32 frame) {
    // unproven
    if (pObj != nullptr) {
        pObj->setChildAnimationCurrentFrame(frame);
    }
}

inline void cGUIUtility::setExecute(cGUIInstance* p, bool b) {
    if (p != nullptr) {
        p->setExecute(b);
    }
}

inline void cGUIUtility::setMessage(cGUIObjMessage* p, MT_CTSTR msg) {
    if (p != nullptr) {
        p->setMessage(msg);
    }
}

inline void cGUIUtility::setMessage(cGUIObjMessage* p, MT_CTSTR msg, u32 length) {
    if (p != nullptr) {
        p->setMessage(msg, length);
    }
}

inline void cGUIUtility::setPos(cGUIInstNull* p, const MtVector4& pos) {
    if (p != nullptr) {
        p->setPosition(pos);
    }
}

inline void cGUIUtility::setPos(cGUIObj2D* p, const MtVector4& pos) {
    if (p != nullptr) {
        p->setPosition(pos);
    }
}

inline void cGUIUtility::setPosX(cGUIInstNull* p, f32 v) {
    if (p != nullptr) {
        p->setPositionX(v);
    }
}

inline void cGUIUtility::setPosX(cGUIObj2D* p, f32 v) {
    if (p != nullptr) {
        p->setPositionX(v);
    }
}

inline void cGUIUtility::setPosY(cGUIInstNull* p, f32 v) {
    if (p != nullptr) {
        p->setPositionY(v);
    }
}

inline void cGUIUtility::setPosY(cGUIObj2D* p, f32 v) {
    if (p != nullptr) {
        p->setPositionY(v);
    }
}

inline void cGUIUtility::setSequenceId(cGUIInstAnimation* pInst, u32 id, bool reset) {
    if (pInst != nullptr) {
        if (reset) {
            pInst->setSequenceId(1);
        }
        pInst->setSequenceId(id);
    }
}

inline void cGUIUtility::setSequenceId(cGUIObjChildAnimationRoot* pObjChildAnimRoot, u32 id, bool reset) {
    if (pObjChildAnimRoot != nullptr) {
        if (reset) {
            pObjChildAnimRoot->setChildSequenceId(1);
        }
        pObjChildAnimRoot->setChildSequenceId(id);
    }
}

inline void cGUIUtility::setVisible(cGUIInstance* p, bool b) {
    if (p != nullptr) {
        p->setVisible(b);
    }
}

inline void cGUIUtility::setVisible(cGUIObject* p, bool b) {
    if (p != nullptr) {
        p->setVisible(b);
    }
}

inline void cGUIUtility::setVisible(cUnit* p, bool b) {
    if (p != nullptr) { p->setVisible(b); }
}

inline MtVector3 cGUIUtility::toVector3(const MtVector2& v) {
    return MtVector3(v.x, v.y, 0.0f);
}

inline void cGUIUtility::setColor(cGUIObjPolygon* pObj, const MtColor& color) {
    if (pObj == nullptr) {
        return;
    }
    pObj->::cGUIObjPolygon::setColor(color, 0u);
    pObj->::cGUIObjPolygon::setColor(color, 1u);
    pObj->::cGUIObjPolygon::setColor(color, 2u);
    pObj->::cGUIObjPolygon::setColor(color, 3u);
}
