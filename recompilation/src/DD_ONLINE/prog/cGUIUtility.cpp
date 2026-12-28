// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ctype.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cGUIUtility.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "aStage.h"
#include "cAcquirementData.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "cOcdBase.h"
#include "../../XFramework/cUnit.h"
#include "cpOcdCtrl.h"
#include "nCharacterData.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nKeyCustom.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAcquirement.h"
#include "../../XFramework/rGUIFont.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rStageInfo.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sKeyboard.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "uCharacter.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUISystemMsg.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const CrestElementParam CrestElementParams[89] = {
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(2), 18},
    {static_cast<CrestElementParam::TYPE>(1), 54},
    {static_cast<CrestElementParam::TYPE>(1), 55},
    {static_cast<CrestElementParam::TYPE>(1), 56},
    {static_cast<CrestElementParam::TYPE>(1), 57},
    {static_cast<CrestElementParam::TYPE>(1), 58},
    {static_cast<CrestElementParam::TYPE>(1), 21},
    {static_cast<CrestElementParam::TYPE>(1), 22},
    {static_cast<CrestElementParam::TYPE>(1), 25},
    {static_cast<CrestElementParam::TYPE>(1), 26},
    {static_cast<CrestElementParam::TYPE>(1), 45},
    {static_cast<CrestElementParam::TYPE>(1), 46},
    {static_cast<CrestElementParam::TYPE>(1), 47},
    {static_cast<CrestElementParam::TYPE>(1), 48},
    {static_cast<CrestElementParam::TYPE>(1), 49},
    {static_cast<CrestElementParam::TYPE>(1), 50},
    {static_cast<CrestElementParam::TYPE>(1), 51},
    {static_cast<CrestElementParam::TYPE>(1), 52},
    {static_cast<CrestElementParam::TYPE>(1), 53},
    {static_cast<CrestElementParam::TYPE>(1), 59},
    {static_cast<CrestElementParam::TYPE>(1), 60},
    {static_cast<CrestElementParam::TYPE>(1), 61},
    {static_cast<CrestElementParam::TYPE>(1), 62},
    {static_cast<CrestElementParam::TYPE>(1), 63},
    {static_cast<CrestElementParam::TYPE>(1), 64},
    {static_cast<CrestElementParam::TYPE>(1), 65},
    {static_cast<CrestElementParam::TYPE>(1), 66},
    {static_cast<CrestElementParam::TYPE>(1), 67},
    {static_cast<CrestElementParam::TYPE>(1), 68},
    {static_cast<CrestElementParam::TYPE>(1), 69},
    {static_cast<CrestElementParam::TYPE>(1), 70},
    {static_cast<CrestElementParam::TYPE>(1), 71},
    {static_cast<CrestElementParam::TYPE>(1), 72},
    {static_cast<CrestElementParam::TYPE>(1), 73},
    {static_cast<CrestElementParam::TYPE>(1), 4294967295},
    {static_cast<CrestElementParam::TYPE>(1), 74},
    {static_cast<CrestElementParam::TYPE>(1), 75},
    {static_cast<CrestElementParam::TYPE>(1), 76},
    {static_cast<CrestElementParam::TYPE>(1), 77},
    {static_cast<CrestElementParam::TYPE>(1), 78},
    {static_cast<CrestElementParam::TYPE>(1), 79},
    {static_cast<CrestElementParam::TYPE>(1), 80},
    {static_cast<CrestElementParam::TYPE>(1), 81},
    {static_cast<CrestElementParam::TYPE>(1), 82},
    {static_cast<CrestElementParam::TYPE>(1), 83},
    {static_cast<CrestElementParam::TYPE>(1), 84},
    {static_cast<CrestElementParam::TYPE>(1), 85},
    {static_cast<CrestElementParam::TYPE>(1), 86},
    {static_cast<CrestElementParam::TYPE>(1), 87},
    {static_cast<CrestElementParam::TYPE>(1), 88},
    {static_cast<CrestElementParam::TYPE>(1), 89},
    {static_cast<CrestElementParam::TYPE>(1), 90},
    {static_cast<CrestElementParam::TYPE>(1), 91},
    {static_cast<CrestElementParam::TYPE>(1), 92},
    {static_cast<CrestElementParam::TYPE>(1), 93},
    {static_cast<CrestElementParam::TYPE>(1), 94},
    {static_cast<CrestElementParam::TYPE>(1), 95},
    {static_cast<CrestElementParam::TYPE>(1), 96},
    {static_cast<CrestElementParam::TYPE>(1), 97},
    {static_cast<CrestElementParam::TYPE>(1), 98},
    {static_cast<CrestElementParam::TYPE>(1), 99},
    {static_cast<CrestElementParam::TYPE>(1), 100},
    {static_cast<CrestElementParam::TYPE>(1), 101},
    {static_cast<CrestElementParam::TYPE>(1), 102},
    {static_cast<CrestElementParam::TYPE>(1), 103},
    {static_cast<CrestElementParam::TYPE>(1), 30},
    {static_cast<CrestElementParam::TYPE>(1), 31},
    {static_cast<CrestElementParam::TYPE>(1), 32},
    {static_cast<CrestElementParam::TYPE>(1), 33},
    {static_cast<CrestElementParam::TYPE>(1), 34},
    {static_cast<CrestElementParam::TYPE>(1), 35},
    {static_cast<CrestElementParam::TYPE>(1), 36},
    {static_cast<CrestElementParam::TYPE>(1), 37},
    {static_cast<CrestElementParam::TYPE>(1), 38},
    {static_cast<CrestElementParam::TYPE>(1), 39},
    {static_cast<CrestElementParam::TYPE>(1), 40},
    {static_cast<CrestElementParam::TYPE>(1), 41},
    {static_cast<CrestElementParam::TYPE>(1), 42},
    {static_cast<CrestElementParam::TYPE>(1), 43},
    {static_cast<CrestElementParam::TYPE>(1), 44},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(0), 4294967295},
    {static_cast<CrestElementParam::TYPE>(3), 4294967295},
    {static_cast<CrestElementParam::TYPE>(1), 215},
};

static const nGUIExt::JobParam JobParams[10] = {
    {static_cast<nHuman::JOB_ENUM>(1), 1, 1, 1, 2},
    {static_cast<nHuman::JOB_ENUM>(3), 3, 3, 7, 0},
    {static_cast<nHuman::JOB_ENUM>(4), 4, 4, 11, 0},
    {static_cast<nHuman::JOB_ENUM>(5), 5, 5, 4, 5},
    {static_cast<nHuman::JOB_ENUM>(2), 2, 2, 6, 0},
    {static_cast<nHuman::JOB_ENUM>(6), 6, 6, 12, 0},
    {static_cast<nHuman::JOB_ENUM>(8), 8, 8, 9, 0},
    {static_cast<nHuman::JOB_ENUM>(7), 7, 7, 3, 0},
    {static_cast<nHuman::JOB_ENUM>(9), 9, 9, 8, 0},
    {static_cast<nHuman::JOB_ENUM>(10), 10, 10, 13, 0},
};

namespace nGUIExt {
static const nKeyCustom::KB_CUSTOM KEY_CUSTOM_SKILL[4] = {
    static_cast<const nKeyCustom::KB_CUSTOM>(16),
    static_cast<const nKeyCustom::KB_CUSTOM>(17),
    static_cast<const nKeyCustom::KB_CUSTOM>(14),
    static_cast<const nKeyCustom::KB_CUSTOM>(15),
};
}

static const nGUIExt::HeadUiInfo HeadUiInfos[15] = {
    {1, 0, 0, 0, MtColor(0x00000000), MtColor(0x00000000)},
    {1, 100, 100, 30, MtColor(0xffe6e6e6), MtColor(0x009d6e32)},
    {0, 30, 4, 30, MtColor(0xffe6e6e6), MtColor(0x00559b37)},
    {256, 22, 20, 10, MtColor(0xffe6e6e6), MtColor(0x00282828)},
    {0, 30, 4, 30, MtColor(0xffe6e6e6), MtColor(0x00282828)},
    {1, 100, 100, 30, MtColor(0xffe6e6e6), MtColor(0x003282a0)},
    {0, 30, 4, 30, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {1, 15, 4, 30, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {256, 10, 4, 0, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {1, 20, 4, 30, MtColor(0xffe6e6e6), MtColor(0x000049ab)},
    {1, 10, 4, 0, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {1, 5, 4, 0, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {1, 15, 4, 30, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {0, 5, 4, 0, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
    {0, 43, 4, 10, MtColor(0xffe6e6e6), MtColor(0x003232a0)},
};

using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using f32 = float;
using u32 = unsigned int;
static f32 GetFitStringWidth(MT_CTSTR str, const rGUIFont* font, f32 fontScale, f32 maxWidth, u32* extraOffset);

void cGUIUtility::makeDateString(u64 time, MtString& rStr) {
    t64 t1 = static_cast<t64>(time);
    // workaround
    MtTime& t2 = reinterpret_cast<MtTime&>(t1);
    if (MtTime::mTmTime != t2.mTime) {
        t2.updateDate(t2.mTime);
    }
    s32 t3 = *reinterpret_cast<s32*>(
        reinterpret_cast<char*>(&MtTime::mTm) + 0x14) + 1900;
    if (MtTime::mTmTime != t2.mTime) {
        t2.updateDate(t2.mTime);
    }
    s32 t4 = *reinterpret_cast<s32*>(
        reinterpret_cast<char*>(&MtTime::mTm) + 0x10) + 1;
    if (MtTime::mTmTime != t2.mTime) {
        t2.updateDate(t2.mTime);
    }
    rStr.format("%04d/%02d/%02d", t3, t4,
        *reinterpret_cast<s32*>(reinterpret_cast<char*>(&MtTime::mTm) + 0xc));
}

void cGUIUtility::makeDateString(MtTime& rTime, MtString& rStr) {
    if (rTime.mTime == (MtTime::mTmTime)) {
        rStr.format("%04d/%02d/%02d", (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 20)) + 1900u, (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16)) + 1u, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 12));
    } else {
        rTime.updateDate(rTime.mTime);
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 20);
        if (rTime.mTime == (MtTime::mTmTime)) {
            rStr.format("%04d/%02d/%02d", t1 + 1900u, (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16)) + 1u, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 12));
        } else {
            rTime.updateDate(rTime.mTime);
            unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16);
            if (rTime.mTime != (MtTime::mTmTime)) {
                rTime.updateDate(rTime.mTime);
            }
            rStr.format("%04d/%02d/%02d", t1 + 1900u, t3 + 1u, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 12));
        }
    }
}

void cGUIUtility::makeDateTimeString(u64 time, MtString& rStr, u8 uType) {
    t64 t1 = static_cast<t64>(time);
    // workaround
    makeDateTimeString(reinterpret_cast<MtTime&>(t1), rStr, uType);
}

void cGUIUtility::makeDateTimeString(MtTime& rTime, MtString& rStr, u8 uType) {
    rStr = "";
    MtString str;
    if (uType & 0x20) {
        str.format("%04d", rTime.getYear());
        rStr += str;
    }
    if (uType & 0x10) {
        if (uType & 0x20) {
            str.format("/%02d", rTime.getMonth());
        } else {
            str.format("%02d", rTime.getMonth());
        }
        rStr += str;
    }
    if (uType & 0x08) {
        if (uType & 0x10) {
            str.format("/%02d", rTime.getDay());
        } else {
            str.format("%02d", rTime.getDay());
        }
        rStr += str;
    }
    if (uType & 0x04) {
        if (uType & 0x38) {
            str.format(" %02d", rTime.getHour());
        } else {
            str.format("%02d", rTime.getHour());
        }
        rStr += str;
    }
    if (uType & 0x02) {
        if (uType & 0x04) {
            str.format(":%02d", rTime.getMinute());
        } else {
            str.format("%02d", rTime.getMinute());
        }
        rStr += str;
    }
    if (uType & 0x01) {
        if (uType & 0x02) {
            str.format(":%02d", rTime.getSecond());
        } else {
            str.format("%02d", rTime.getSecond());
        }
        rStr += str;
    }
}

void cGUIUtility::makeTimeUnitString(MtStringEx<32>& rStr, u64 seconds, bool isRoundUp) {
    if (isRoundUp) {
        if (seconds > 0x14370ul) {
            rStr.format("%llu%s", (seconds + 0x1517Ful) / 0x15180ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 61u));
        } else {
            if (seconds > 3540ul) {
                rStr.format("%llu%s", (seconds + 3599ul) / 3600ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 60u));
            } else {
                rStr.format("%llu%s", (seconds + 59ul) / 60ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 73u));
            }
        }
    } else {
        if (seconds > 3599ul) {
            if (seconds > 0x1517Ful) {
                rStr.format("%llu%s", seconds / 0x15180ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 61u));
            } else {
                rStr.format("%llu%s", seconds / 3600ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 60u));
            }
        } else {
            rStr.format("%llu%s", seconds / 60ul, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 73u));
        }
    }
}

void cGUIUtility::makePastTime(u64 time, MtString& rStr) {
    const u64 t1 = static_cast<u64>(reinterpret_cast<const MtTime*>(
        reinterpret_cast<const char*>(static_cast<const sNetworkExt*>(sNetwork::getInstance())) + 0x1120)->getTime());
    u64 pastTime = t1 > time ? t1 - time : 0;
    MtStringEx<32> time_str;
    makeTimeUnitString(time_str, pastTime, false);
    sGUIExt* const t2 = static_cast<sGUIExt*>(sGUI::getInstance());
    rStr.format("%s%s",
        reinterpret_cast<const char*>(&time_str) + 4,
        t2->getMsgFromIdxInfo(t2->getMsgCommonMessage(), 0x4c));
}

u64 cGUIUtility::getPastTime(u64 time) {
    MtTime currentTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    return time < static_cast<u64>(currentTime.mTime) ? static_cast<u64>(currentTime.mTime) - time : static_cast<u64>(0);
}

u64 cGUIUtility::getFutureTime(u64 time) {
    MtTime currentTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    u64 futureTime = static_cast<u64>(currentTime.mTime) < time ? time - static_cast<u64>(currentTime.mTime) : static_cast<u64>(0);
    return futureTime;
}

void cGUIUtility::makeFutureTimeLimit(u64 time, MtString& rStr) {
    const u64 t1 = static_cast<u64>(reinterpret_cast<const MtTime*>(
        reinterpret_cast<const char*>(static_cast<const sNetworkExt*>(sNetwork::getInstance())) + 0x1120)->getTime());
    u64 futureTime = time > t1 ? time - t1 : 0;
    MtStringEx<32> time_str;
    makeTimeUnitString(time_str, futureTime, false);
    sGUIExt* const t2 = static_cast<sGUIExt*>(sGUI::getInstance());
    rStr.format("%s%s", t2->getMsgFromIdxInfo(t2->getMsgCommonMessage(), 0x4a),
        reinterpret_cast<const char*>(&time_str) + 4);
}

void cGUIUtility::makeNumberString(MtString& rStr, s32 num, bool bSigned) {
    char buffer[32];
    u32 number_count = 0;
    u32 char_count = 0;
    char result[32];
    s32 num_abs = abs(num);
    for (u32 i = 0; i < 31; i++) {
        buffer[char_count] = '0' + num_abs % 10;
        num_abs /= 10;
        char_count++;
        number_count++;
        if (num_abs == 0) {
            break;
        }
        if (number_count % 3 == 0) {
            buffer[char_count] = ',';
            char_count++;
        }
    }
    if (bSigned) {
        buffer[char_count] = num < 0 ? '-' : '+';
        char_count++;
    }
    for (u32 i = 0; i < char_count; i++) {
        const u32 buffer_index = char_count - (i + 1);
        result[i] = buffer[buffer_index];
    }
    result[char_count] = '\0';
    rStr = result;
}

void cGUIUtility::makeExpString(s32 sExp, MtString& rStr, bool bSigned) {
    s32 sExpAbs = sExp < 0 ? -sExp : sExp;
    if (bSigned) {
        if (sExp >= 0) {
            rStr.format("+%d %s", sExpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14));
        } else {
            rStr.format("-%d %s", sExpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14));
        }
    } else {
        rStr.format("%d %s", sExpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14));
    }
}

void cGUIUtility::makeMoneyString(s32 sMoney, MtString& rStr, bool bSigned) {
    makeNumberString(rStr, sMoney, bSigned);
    if (bSigned) {
        if (sMoney >= 0) {
            rStr.format("+%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10));
        } else {
            rStr.format("-%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10));
        }
    } else {
        rStr.format("%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10));
    }
}

void cGUIUtility::makeRimString(s32 sRim, MtString& rStr, bool bSigned) {
    makeNumberString(rStr, sRim, bSigned);
    if (bSigned) {
        if (sRim >= 0) {
            rStr.format("+%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 11));
        } else {
            rStr.format("-%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 11));
        }
    } else {
        rStr.format("%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 11));
    }
}

void cGUIUtility::makeJpString(s32 sJp, MtString& rStr, bool bSigned) {
    s32 sJpAbs = sJp < 0 ? -sJp : sJp;
    if (bSigned) {
        if (sJp >= 0) {
            rStr.format("+%d %s", sJpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 15));
        } else {
            rStr.format("-%d %s", sJpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 15));
        }
    } else {
        rStr.format("%d %s", sJp, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 15));
    }
}

void cGUIUtility::makeGpString(s32 sGp, MtString& rStr, bool bSigned) {
    s32 sGpAbs = sGp < 0 ? -sGp : sGp;
    if (bSigned) {
        if (sGp >= 0) {
            rStr.format("+%d %s", sGpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 13));
        } else {
            rStr.format("-%d %s", sGpAbs, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 13));
        }
    } else {
        rStr.format("%d %s", sGp, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 13));
    }
}

void cGUIUtility::makeDogmaString(s32 sDogma, MtString& rStr, bool bSigned) {
    makeNumberString(rStr, sDogma, bSigned);
    if (bSigned) {
        if (sDogma >= 0) {
            rStr.format("+%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 12));
        } else {
            rStr.format("-%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 12));
        }
    } else {
        rStr.format("%s %s", rStr.ptr(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 12));
    }
}

void cGUIUtility::makePointString(s32 num, u32 type, MtString& rStr, bool bSigned) {
    switch (type - 1u) {
        case 0:
        {
            cGUIUtility::makeMoneyString(num, rStr, bSigned);
            break;
        }
        case 1:
        {
            cGUIUtility::makeRimString(num, rStr, bSigned);
            break;
        }
        case 2:
        {
            cGUIUtility::makeDogmaString(num, rStr, bSigned);
            break;
        }
        case 4:
        {
            cGUIUtility::makeGpString(num, rStr, bSigned);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cGUIUtility::makeItemName(MtString& rStr, cItemParam* pParam) {
    if (pParam != nullptr) {
        cGUIUtility::makeItemName(rStr, pParam->getItemName(), pParam->mCraftParam.mCraftPlusParam);
    } else {
        if (rStr.value != nullptr) {
            if ("" != rStr.ptr()) {
                if (sceAtomicAdd32Relaxed(&rStr.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(rStr.value));
                }
                rStr.value = nullptr;
            }
        }
    }
}

void cGUIUtility::makeItemName(MtString& rStr, MT_CTSTR name, u32 plus_value) {
    if (name == nullptr) {
        rStr = "";
    } else if (plus_value != 0) {
        rStr.format("%s%s%d", name, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 42), plus_value);
    } else {
        rStr = name;
    }
}

void cGUIUtility::makeItemName(MtString& rStr, u32 item_id, u32 plus_value) {
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pParam == nullptr) {
        rStr = "";
    } else if (pParam->mCategory == rItemList::CATEGORY_ARMS) {
        makeItemName(rStr, pParam->getItemName(), plus_value);
    } else {
        rStr = pParam->getItemName();
    }
}

MT_CTSTR cGUIUtility::getItemName(u32 item_id) {
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pParam != nullptr) {
        return pParam->getItemName();
    } else {
        return "";
    }
}

void cGUIUtility::makeItemNameWithGrade(MtString& Str, u32 ItemId) {
    MT_CTSTR pItemName;
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(ItemId);
    if (pParam == nullptr) {
        Str = "";
        return;
    }
    pItemName = pParam->getItemName();
    if (pParam->mCategory == rItemList::CATEGORY_ARMS && pParam->mGrade != 0 &&
        pParam->getEquipCategory() != nCharacterData::EQUIP_CATEGORY_JEWELRY &&
        pParam->getEquipCategory() != nCharacterData::EQUIP_CATEGORY_LANTERN) {
        Str.format("%s%s%s%d%s", pItemName,
                   static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 34),
                   static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 36),
                   pParam->mGrade,
                   static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 35));
    } else {
        Str.format(pItemName);
    }
}

void cGUIUtility::makeItemParamAbilityName(MtStringEx<128>& rStr, rItemList::rParam* param) {
    if (param == nullptr) {
        return;
    }
    if (param->mKindType != 87) {
        return;
    }
    unsigned short t0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(param) + 12);
    const MT_CTSTR ability_name = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(param) + 10));
    const MT_CTSTR level_prefix = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21u);
    rStr.format("%s %s%u", ability_name, level_prefix, t0);
}

MT_CTSTR cGUIUtility::toUpperString(MT_CHAR* pSrc) {
    if (pSrc == nullptr) {
        return "";
    }
    for (MT_CHAR* pStr = pSrc; *pStr != '\0'; ++pStr) {
        *pStr = static_cast<MT_CHAR>(toupper(*pStr));
    }
    return pSrc;
}

u32 cGUIUtility::getCharNum(MT_CTSTR pSrc) {
    if (pSrc != nullptr) {
        u32 uLenSrc = strlen(pSrc);
        if (uLenSrc != 0) {
            MtCharset::eEncodingType type = MtCharset::estimateCharEncoding(static_cast<const void*>(pSrc), static_cast<s32>(uLenSrc));
            if (static_cast<unsigned int>(type - 3) > 1) {
                if (type == MtCharset::ET_SJIS) {
                    MT_STR msgAlloc = static_cast<MT_STR>(MtMemory::mpAllocatorType[7]->memAlloc((uLenSrc * 4u) + 1u, 16u));
                    if (msgAlloc != nullptr) {
                        *msgAlloc = 0;
                        MtCharset::convertSJIStoUTF8(pSrc, static_cast<s32>(uLenSrc), msgAlloc, static_cast<s32>(uLenSrc * 4u));
                        u32 uLenRet = MtCharset::lengthUTF8(msgAlloc, -1);
                        MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(msgAlloc));
                        return uLenRet;
                    } else {
                        return 0;
                    }
                } else {
                    if (type == MtCharset::ET_ASCII) {
                        return MtCharset::lengthUTF8(pSrc, -1);
                    } else {
                        return 0;
                    }
                }
            } else {
                return MtCharset::lengthUTF8(pSrc, -1);
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void cGUIUtility::getStrFromCharNum(MT_STR pDst, MT_CTSTR pSrc, u32 uCharNum, u32 uLenMax) {
    if (pDst == nullptr || pSrc == nullptr) {
        return;
    }
    u32 uLenSrc = strlen(pSrc);
    if (uLenSrc == 0) {
        pDst[0] = '\0';
        return;
    }
    MT_STR msgAlloc = static_cast<MT_STR>(MtMemory::getAllocator(7)->memAlloc(uLenSrc * 4 + 1, 16u));
    if (msgAlloc == nullptr) {
        return;
    }
    msgAlloc[0] = '\0';
    MtCharset::eEncodingType type = MtCharset::estimateCharEncoding(pSrc, uLenSrc);
    switch (type) {
    case MtCharset::ET_ASCII:
    case MtCharset::ET_UTF8:
    case MtCharset::ET_UTF8N:
        snprintf(msgAlloc, uLenSrc + 1, "%s", pSrc);
        break;
    case MtCharset::ET_SJIS:
        MtCharset::convertSJIStoUTF8(pSrc, uLenSrc, msgAlloc, uLenSrc * 4);
        break;
    default:
        MtMemory::getAllocator(7)->memFree(msgAlloc);
        return;
    }
    u32 uLenUtf8 = strlen(msgAlloc);
    u32 uCnt = 0;
    u32 uPos = 0;
    const u8* ptr;
    while (uPos < uLenUtf8 && uPos < uLenMax && uCnt < uCharNum) {
        u32 uCopyByte = 0;
        ptr = reinterpret_cast<const u8*>(&msgAlloc[uPos]);
        if ((*ptr & 0x80) == 0) {
            uCopyByte = 1;
        } else if ((*ptr & 0xe0) == 0xc0) {
            uCopyByte = 2;
        } else if ((*ptr & 0xf0) == 0xe0) {
            uCopyByte = 3;
        } else if ((*ptr & 0xf8) == 0xf0) {
            uCopyByte = 4;
        } else if ((*ptr & 0xfc) == 0xf8) {
            uCopyByte = 5;
        } else if ((*ptr & 0xfe) == 0xfc) {
            uCopyByte = 6;
        } else {
            pDst[uPos] = '\0';
            break;
        }
        if (uPos + uCopyByte >= uLenMax) {
            break;
        }
        strncpy(&pDst[uPos], reinterpret_cast<MT_CTSTR>(ptr), uCopyByte);
        uPos += uCopyByte;
        ++uCnt;
    }
    pDst[uPos] = '\0';
    MtMemory::getAllocator(7)->memFree(msgAlloc);
}

void cGUIUtility::TruncateStr(MtString& rStr, MT_CTSTR pSrc, u32 num, u32 truncateNum, MT_CHAR truncateChar) {
    const u32 char_num = getCharNum(pSrc);
    if (char_num > num) {
        bool sJisFlag = false;
        u32 len = static_cast<u32>(strlen(pSrc));
        MtCharset::eEncodingType type = MtCharset::estimateCharEncoding(pSrc, len);
        switch (type) {
        case MtCharset::ET_SJIS:
            sJisFlag = true;
            break;
        case MtCharset::ET_ASCII:
        case MtCharset::ET_UTF8:
        case MtCharset::ET_UTF8N:
            break;
        default:
            return;
        }
        if (truncateNum > num) {
            truncateNum = num;
        }
        u32 size = 0;
        for (u32 i = 0; i < num - truncateNum; i++) {
            if (sJisFlag) {
                size += MtCharset::getCharLengthSJIS(pSrc[size], pSrc[size + 1], nullptr);
            } else {
                size += MtCharset::getCharLengthUTF8(pSrc[size]);
            }
        }
        if (size < len) {
            MT_STR msgAlloc = static_cast<MT_STR>(MtMemory::getAllocator(7)->memAlloc(size + 1, 16u));
            snprintf(msgAlloc, size + 1, "%s", pSrc);
            rStr = msgAlloc;
            MtMemory::getAllocator(7)->memFree(msgAlloc);
            for (u32 i = 0; i < truncateNum; i++) {
                rStr.concat(truncateChar);
            }
        }
    } else {
        rStr = pSrc;
    }
}

void cGUIUtility::convSJIStoUTF8(const MT_CHAR* pSrcSjis, MT_CHAR* pDstUtf8, u32 bufSizeUtf8) {
    if (pSrcSjis != nullptr && pDstUtf8 != nullptr) {
        const u32 length = strlen(pSrcSjis);
        if (MtCharset::estimateCharEncoding(pSrcSjis, length) == MtCharset::ET_SJIS) {
            MtCharset::convertSJIStoUTF8(pSrcSjis, length, pDstUtf8, bufSizeUtf8);
        } else {
            snprintf(pDstUtf8, bufSizeUtf8, "%s", pSrcSjis);
        }
    } else if (pDstUtf8 != nullptr) {
        snprintf(pDstUtf8, bufSizeUtf8, "");
    }
}

void cGUIUtility::convUTF8toSJIS(MT_CTSTR pSrcUtf8, MT_CHAR* pDstSjis, u32 bufSizeSjis) {
    if (pSrcUtf8 != nullptr && pDstSjis != nullptr) {
        const u32 length = strlen(pSrcUtf8);
        switch (MtCharset::estimateCharEncoding(pSrcUtf8, length)) {
        case MtCharset::ET_UTF8:
        case MtCharset::ET_UTF8N:
            MtCharset::convertUTF8toSJIS(pSrcUtf8, length, pDstSjis, bufSizeSjis);
            break;
        default:
            snprintf(pDstSjis, bufSizeSjis, "%s", pSrcUtf8);
            break;
        }
    } else if (pDstSjis != nullptr) {
        snprintf(pDstSjis, bufSizeSjis, "");
    }
}

bool cGUIUtility::isSalon(nGUIExt::CHARA_EDIT edit) {
    return static_cast<unsigned int>(edit - 3) <= 1;
}

s32 cGUIUtility::getOnBitIndex(u32 bit, u32 index) {
    u32 hit = 0;
    bool isOn = false;
    for (s32 i = 0; i < 32; ++i) {
        isOn = (bit & (1 << i)) != 0;
        if (isOn && hit == index) {
            return i;
        }
        if (isOn) {
            ++hit;
        }
    }
    return -1;
}

s32 cGUIUtility::getKetaNum(s32 val) {
    s32 keta_num = 0;
    s32 t0 = val < 0 ? -val : val;
    s32 t1;
    do {
        t1 = t0;
        t0 /= 10;
        keta_num++;
    } while (t1 > 9);
    return keta_num;
}

void cGUIUtility::AdjustMouseCollisionSize(cGUIObjPolygon* objMouseCollision, f32 height) {
    if (objMouseCollision != nullptr) {
        const MtFloat2 polygon_size = objMouseCollision->getSize();
        if (polygon_size.y < height) {
            const f32 delta_height = height - polygon_size.y;
            f32 x = objMouseCollision->getPositionX();
            f32 y = objMouseCollision->getPositionY();
            MtFloat2 size(polygon_size.x + delta_height, polygon_size.y + delta_height);
            const u32 control_point_h = objMouseCollision->getControlPointH();
            switch (control_point_h) {
            case cGUIObj2D::CTRLPNT_LEFT:
                x -= delta_height * 0.5f;
                break;
            case cGUIObj2D::CTRLPNT_RIGHT:
                x += delta_height * 0.5f;
                break;
            }
            const u32 control_point_v = objMouseCollision->getControlPointV();
            switch (control_point_v) {
            case cGUIObj2D::CTRLPNT_TOP:
                y -= delta_height * 0.5f;
                break;
            case cGUIObj2D::CTRLPNT_BOTTOM:
                y += delta_height * 0.5f;
                break;
            }
            objMouseCollision->setPositionX(x);
            objMouseCollision->setPositionY(y);
            objMouseCollision->setSize(size);
        }
    }
}

cItemParam* cGUIUtility::getItemParamFromUID(MT_CTSTR uid, sItemManager::STORAGE_FILLTER_TYPE filter_type) {
    cItemParam* result = nullptr;
    if (uid != nullptr && uid[0] != '\0') {
        sItemManager::cItemBag* pBag;
        u32 index;
        CommonU32Vec storageList;
        storageList.setAutoDelete(true);
        sItemManager::getInstance()->getFillterStorageList(filter_type, storageList);
        for (u32 i = 0; i < storageList.length(); i++) {
            nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(i)->m_unvalue);
            if (sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_OUT)) {
                pBag = sItemManager::getInstance()->setLinkItem(storageType);
                if (pBag != nullptr) {
                    if (pBag->searchItemUID(uid, &index)) {
                        result = pBag->getItemParam(index);
                        break;
                    }
                }
            }
        }
    }
    return result;
}

u32 cGUIUtility::getCrestItemId(cItemParam* pParam, u32 index) {
    if (pParam != nullptr) {
        if (index <= 3u) {
            if (index < pParam->getElementSlot()) {
                return pParam->mCraftParam.getElementItemNo(index);
            }
        }
    }
    return 0;
}

f32 cGUIUtility::getCrestIconFrame(rItemList::rItemParam* pItemParam) {
    if (pItemParam == nullptr) {
        return 0.0f;
    }
    if (pItemParam->mCategory == rItemList::CATEGORY_MATERIAL_ITEM) {
        if (pItemParam->getMaterialCategory() == rItemList::MATERIAL_CATEGORY_ELEMENT_WEP) {
            return 1.0f;
        }
        if (pItemParam->getMaterialCategory() == rItemList::MATERIAL_CATEGORY_ELEMENT_ARMOR) {
            return 2.0f;
        }
    }
    return 3.0f;
}

f32 cGUIUtility::getCrestIconFrame(u32 item_id) {
    if (item_id == 0) {
        return 0.0f;
    }
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
    return getCrestIconFrame(pItemParam);
}

const MtColor& cGUIUtility::getColorFromCraftColorNo(u32 color_no) {
    switch (color_no) {
    case 1:
        return MtColor::White;
    case 2:
        return sGUIExt::CRAFT_COLOR_DEFAULT;
    case 3:
        return sGUIExt::CRAFT_COLOR_RED;
    case 4:
        return sGUIExt::CRAFT_COLOR_GREEN;
    case 5:
        return sGUIExt::CRAFT_COLOR_BLUE;
    case 6:
        return sGUIExt::CRAFT_COLOR_YELLOW;
    case 7:
        return sGUIExt::CRAFT_COLOR_PINK;
    case 8:
        return sGUIExt::CRAFT_COLOR_BLACK;
    default:
        return sGUIExt::CRAFT_COLOR_DEFAULT;
    }
}

f32 cGUIUtility::getQuestFrame(nQuest::QUEST_TYPE quest_type) {
    switch (quest_type) {
        case nQuest::QUEST_TYPE_MAIN:
        {
            return 0.0f;
        }
        case nQuest::QUEST_TYPE_SET:
        {
            return 1.0f;
        }
        case nQuest::QUEST_TYPE_LIGHT:
        {
            return 2.0f;
        }
        case nQuest::QUEST_TYPE_TUTORIAL:
        {
            return 2.0f;
        }
        case nQuest::QUEST_TYPE_TIME_LIMITED:
        {
            return 3.0f;
        }
        case nQuest::QUEST_TYPE_CYCLE_01:
        {
            return 4.0f;
        }
        case nQuest::QUEST_TYPE_CYCLE_04:
        {
            return 4.0f;
        }
        case nQuest::QUEST_TYPE_END_CONTENTS:
        {
            return 5.0f;
        }
        case nQuest::QUEST_TYPE_PAWN:
        {
            return 2.0f;
        }
        default:
        {
            return 0.0f;
        }
    }
}

void cGUIUtility::makeCharName(MtString& rStr, nGUIExt::NAME_TYPE type, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanShortName) {
    rStr = "";
    if (firstName != nullptr && firstName[0] != '\0') {
        switch (type & nGUIExt::NAME_TYPE_FIRST_MASK) {
        case nGUIExt::NAME_TYPE_FIRST_FULL:
            rStr.concat(firstName);
            break;
        case nGUIExt::NAME_TYPE_FIRST_INITIAL:
            rStr.concat(firstName[0]);
            rStr.concat('.');
            break;
        }
    }
    if (lastName != nullptr && lastName[0] != '\0') {
        switch (type & nGUIExt::NAME_TYPE_LAST_MASK) {
        case nGUIExt::NAME_TYPE_LAST_FULL:
            if (rStr.length() != 0) {
                rStr.concat(' ');
            }
            rStr.concat(lastName);
            break;
        case nGUIExt::NAME_TYPE_LAST_INITIAL:
            if (rStr.length() != 0) {
                if ((type & nGUIExt::NAME_TYPE_FIRST_MASK) == nGUIExt::NAME_TYPE_FIRST_FULL) {
                    rStr.concat(". ");
                } else {
                    rStr.concat(' ');
                }
            }
            rStr.concat(lastName[0]);
            break;
        }
    }
    if ((type & nGUIExt::NAME_TYPE_CLAN) != 0 && clanShortName != nullptr && clanShortName[0] != '\0') {
        rStr.concat(" [");
        rStr.concat(clanShortName);
        rStr.concat("]");
    }
}

void cGUIUtility::makeCharName(MtString& rStr, const cContextInstHm* pContext, nGUIExt::NAME_TYPE type) {
    MT_CTSTR t0 = cContextInterface::getFirstName(pContext);
    MT_CTSTR t1 = cContextInterface::getLastName(pContext);
    cGUIUtility::makeCharName(rStr, type, t0, t1, cContextInterface::getClanNickName(pContext));
}

nGUIExt::NAME_TYPE cGUIUtility::ConvertNameDispToNameType(u8 nameDispType, bool isClanName) {
    u8 t0 = cCharacterData::stOptionData::stNameDisp::GetNameType(nameDispType);
    if (static_cast<unsigned int>(t0 - 1) <= 3) {
        return static_cast<nGUIExt::NAME_TYPE>(!isClanName ? [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 18; case 1u: return 16; case 2u: return 33; case 3u: return 1; default: return 18; } }(static_cast<unsigned int>(t0 - 1)) : ([](unsigned int x) -> unsigned int { switch (x) { case 0u: return 18; case 1u: return 16; case 2u: return 33; case 3u: return 1; default: return 18; } }(static_cast<unsigned int>(t0 - 1)) | 256u));
    } else {
        return !isClanName ? nGUIExt::NAME_TYPE_FULL_FULL : nGUIExt::NAME_TYPE_FULL_FULL_CLAN;
    }
}

void cGUIUtility::TruncateCharName(MtString& rStr, nGUIExt::NAME_TYPE type, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanShortName) {
    MtString fullname;
    makeCharName(fullname, type, firstName, lastName, clanShortName);
    const u32 name_char_num_max = 10;
    const u32 char_num = getCharNum(fullname.ptr());
    if (char_num > name_char_num_max) {
        char buffer[128];
        getStrFromCharNum(buffer, fullname.ptr(), name_char_num_max, sizeof(buffer) - 1);
        rStr.format("%s...", buffer);
    } else {
        rStr = fullname;
    }
}

void cGUIUtility::convertEditNameString(MtString& str, MT_CTSTR name) {
    if (name != nullptr) {
        str = "";
        for (u32 i = 0; i < strlen(name); i++) {
            if (i == 0) {
                str += static_cast<MT_CHAR>(toupper(name[i]));
            } else {
                str += static_cast<MT_CHAR>(tolower(name[i]));
            }
        }
    }
}

void cGUIUtility::makeColorTag(MtString& rStr, const MtColor& col) {
    rStr.format("<COL %08X>", ((((col.rgba & 255u) * 0x1000000u) | (((col.rgba >> 8) & 255u) * 0x10000u)) | (((col.rgba >> 16) & 255u) * 256u)) | ((col.rgba >> 24) & 255u));
}

bool cGUIUtility::SetFitString(MT_STR buffer, u32 bufferSize, MT_CTSTR str, const cGUIObjMessage* targetObjMessage, MT_CTSTR ellipsis) {
    bool is_output = false;
    if (buffer != nullptr && bufferSize != 0 && str != nullptr && targetObjMessage != nullptr) {
        const rGUIFont* const font = targetObjMessage->getFont(0);
        if (font != nullptr) {
            u32 offset = 0;
            const u32 font_size = font->getFontSize();
            const u32 obj_font_height = targetObjMessage->getFontSize().h;
            const f32 font_scale = font_size != 0 ? static_cast<f32>(obj_font_height) / static_cast<f32>(font_size) : 1.0f;
            f32 max_width = targetObjMessage->getSize().x;
            GetFitStringWidth(str, font, font_scale, max_width, &offset);
            if (str[offset] != 0) {
                if (offset != 0) {
                    memcpy(buffer, str, offset);
                }
                if (ellipsis != nullptr) {
                    const f32 ellipsis_width = GetFitStringWidth(ellipsis, font, font_scale, 0.0f, nullptr);
                    if (ellipsis_width > 0.0f && max_width > ellipsis_width) {
                        max_width -= GetFitStringWidth(ellipsis, font, font_scale, max_width, nullptr);
                        GetFitStringWidth(str, font, font_scale, max_width, &offset);
                        snprintf(buffer + offset, bufferSize - offset, "%s", ellipsis);
                    } else {
                        buffer[0] = 0;
                    }
                } else {
                    buffer[offset] = 0;
                }
                is_output = true;
            }
        }
    }
    return is_output;
}

static __attribute__((used)) f32 GetFitStringWidth(MT_CTSTR str, const rGUIFont* font, f32 fontScale, f32 maxWidth, u32* extraOffset) {
    f32 width = 0.0f;
    u32 offset = 0;
    if (str != nullptr && font != nullptr && fontScale > 0.0f) {
        for (;;) {
            const MT_CTSTR tmp_str = str + offset;
            const MT_CHAR c = *tmp_str;
            if (c == 0) {
                break;
            }
            const u32 code = MtCharset::getUnicodeUTF8(tmp_str);
            const rGUIFont::CHAR* const font_char = font->getChar(code);
            if (font_char != nullptr) {
                const f32 tmp_width = width + font_char->w * fontScale;
                if (maxWidth > 0.0f && tmp_width > maxWidth) {
                    break;
                }
                width = tmp_width;
            }
            offset += MtCharset::getCharLengthUTF8(c);
        }
    }
    if (extraOffset != nullptr) {
        *extraOffset = offset;
    }
    return width;
}

f32 cGUIUtility::GetStringWidth(MT_CTSTR str, const cGUIObjMessage* targetObjMessage) {
    f32 string_width = 0.0f;
    if (str != nullptr && targetObjMessage != nullptr) {
        const rGUIFont* const font = targetObjMessage->getFont(0);
        if (font != nullptr) {
            const u32 font_size = font->getFontSize();
            const u32 obj_font_height = targetObjMessage->getFontSize().h;
            const f32 font_scale = (font_size != 0) ? static_cast<f32>(obj_font_height) / static_cast<f32>(font_size) : 1.0f;
            string_width = GetFitStringWidth(str, font, font_scale, 0.0f, nullptr);
        }
    }
    return string_width;
}

void cGUIUtility::GetItemEquipCategoryName(nGUIExt::StringItemCategoryName& itemCategoryName, const rItemList::rItemParam* itemParam, const rGUIMessage* resGmdParameter, const rGUIMessage* resGmdJewelryCategory) {
    if (itemParam == nullptr) {
        return;
    }
    u32 parameter_msg_id;
    u32 jewelry_category_msg_id = 0xffffffff;
    const u32 equip_category = itemParam->getEquipCategory();
    switch (equip_category) {
    case nCharacterData::EQUIP_CATEGORY_WEP_MAIN:
        parameter_msg_id = 142;
        break;
    case nCharacterData::EQUIP_CATEGORY_WEP_SUB:
        parameter_msg_id = 143;
        break;
    case nCharacterData::EQUIP_CATEGORY_ARMOR_HELM:
        parameter_msg_id = 144;
        break;
    case nCharacterData::EQUIP_CATEGORY_ARMOR_BODY:
        parameter_msg_id = itemParam->isCostume() ? 152 : 145;
        break;
    case nCharacterData::EQUIP_CATEGORY_WEAR_BODY:
        parameter_msg_id = 146;
        break;
    case nCharacterData::EQUIP_CATEGORY_ARMOR_ARM:
        parameter_msg_id = 147;
        break;
    case nCharacterData::EQUIP_CATEGORY_ARMOR_LEG:
        parameter_msg_id = 148;
        break;
    case nCharacterData::EQUIP_CATEGORY_WEAR_LEG:
        parameter_msg_id = 149;
        break;
    case nCharacterData::EQUIP_CATEGORY_ACCESSORY:
        parameter_msg_id = 150;
        break;
    case nCharacterData::EQUIP_CATEGORY_JEWELRY: {
        parameter_msg_id = 151;
        const rItemList::rItemParam::EQUIP_SUB_CATEGORY equip_sub_category = itemParam->getEquipSubCategory();
        switch (equip_sub_category) {
        case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_RING:
            jewelry_category_msg_id = 1;
            break;
        case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_BRACELET:
            jewelry_category_msg_id = 2;
            break;
        case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_PIERCE:
            jewelry_category_msg_id = 3;
            break;
        default:
            break;
        }
        break;
    }
    case nCharacterData::EQUIP_CATEGORY_LANTERN:
        parameter_msg_id = 213;
        break;
    default:
        return;
    }
    itemCategoryName = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(resGmdParameter, parameter_msg_id);
    if (jewelry_category_msg_id != 0xffffffff) {
        itemCategoryName += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 116);
        itemCategoryName += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(resGmdJewelryCategory, jewelry_category_msg_id);
    }
}

bool cGUIUtility::getCrestElementParamMsg(rItemList::rItemParam* pItemParam, u32 element_index, const rGUIMessage* pMsgParam, MtStringEx<128>& ret_str) {
    if (pItemParam == nullptr || pMsgParam == nullptr) {
        return false;
    }
    rItemList::rParam* const element_param = pItemParam->getItemParam(element_index);
    if (element_param == nullptr) {
        return false;
    }
    const s32 element_param_kind = element_param->getKindType();
    if (element_param_kind < 0 || element_param_kind >= rItemList::rParam::ELEMENT_PARAM_KIND_NUM) {
        return false;
    }
    const CrestElementParam& crest_element_param = CrestElementParams[element_param_kind];
    if (crest_element_param.mType == CrestElementParam::TYPE_HIDE) {
        return false;
    }
    const MT_CTSTR element_name = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pMsgParam, crest_element_param.mMsgId);
    const s32 value = element_param->mParam.mParam1;
    switch (crest_element_param.mType) {
    case CrestElementParam::TYPE_MINUS_PERCENT: {
        const MT_CTSTR minus_str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41);
        const MT_CTSTR percent_str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 104);
        ret_str.format("%s %s%d%s", element_name, minus_str, value, percent_str);
        break;
    }
    case CrestElementParam::TYPE_ABILITY:
        makeItemParamAbilityName(ret_str, element_param);
        break;
    default:
        ret_str.format("%s %d", element_name, value);
        break;
    }
    return true;
}

void cGUIUtility::setExecuteTree(cGUIInstance* p, bool b) {
    if (p != nullptr) {
        p->setExecute(b);
        for (cGUIInstance* v0_3 = p->mpChild;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                cGUIUtility::setExecuteTree(v0_3, b);
                v0_3 = v0_3->mpNext;
            }
        }
    }
}

void cGUIUtility::copyParameter(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag) {
    if (pOrg == nullptr) {
        return;
    }
    if (pDest == nullptr) {
        return;
    }
    cGUIUtility::copyParameterlValueSet(pDest, pOrg, flag);
    cGUIUtility::copyParameterLoop(pDest->getChild(), pOrg->getChild(), flag);
}

bool cGUIUtility::copyParameterlValueSet(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag) {
    if (pOrg != nullptr) {
        if (pDest != nullptr) {
            if (pDest->getDuplicateId() == pOrg->mId) {
                pDest->setExecute(static_cast<bool>((pOrg->mAttr & 8u) >> 3));
                const MtDTI& t0 = pDest->getDTI();
                if (t0.getID() == cGUIInstAnimation::DTI.mID) {
                    if ((flag & 1) != 0) {
                        static_cast<cGUIInstAnimation*>(pDest)->setSequenceId(static_cast<cGUIInstAnimation*>(pOrg)->getSequenceId());
                    }
                    if ((flag & 2) != 0) {
                        cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                        static_cast<cGUIInstNull*>(pDest)->setPositionX(pDestAnim->mPosition.x);
                        if ((flag & 4) != 0) {
                            static_cast<cGUIInstNull*>(pDest)->setPositionY(pDestAnim->mPosition.y);
                        }
                        if ((flag & 8) != 0) {
                            static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                        }
                    } else {
                        if ((flag & 4) != 0) {
                            cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                            static_cast<cGUIInstNull*>(pDest)->setPositionY(pDestAnim->mPosition.y);
                            if ((flag & 8) != 0) {
                                static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                            }
                        } else {
                            if ((flag & 8) != 0) {
                                cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                                static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                            }
                        }
                    }
                } else {
                    const MtDTI& t1 = pDest->getDTI();
                    if (t1.getID() == cGUIInstNull::DTI.mID) {
                        if ((flag & 2) != 0) {
                            cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                            static_cast<cGUIInstNull*>(pDest)->setPositionX(pDestAnim->mPosition.x);
                            if ((flag & 4) != 0) {
                                static_cast<cGUIInstNull*>(pDest)->setPositionY(pDestAnim->mPosition.y);
                            }
                            if ((flag & 8) != 0) {
                                static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                            }
                        } else {
                            if ((flag & 4) != 0) {
                                cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                                static_cast<cGUIInstNull*>(pDest)->setPositionY(pDestAnim->mPosition.y);
                                if ((flag & 8) != 0) {
                                    static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                                }
                            } else {
                                if ((flag & 8) != 0) {
                                    cGUIInstNull* pDestAnim = static_cast<cGUIInstNull*>(pOrg);
                                    static_cast<cGUIInstNull*>(pDest)->setPosition(pDestAnim->mPosition);
                                }
                            }
                        }
                    }
                }
                return true;
            }
        }
    }
    return false;
}

bool cGUIUtility::copyParameterLoop(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag) {
    bool b0_0;
    if (pOrg != nullptr) {
        b0_0 = false;
        for (cGUIInstance* v0_3 = pDest;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                cGUIUtility::copyParameterCheck(v0_3, pOrg, flag);
                cGUIUtility::copyParameterLoop(v0_3->getChild(), pOrg, flag);
                b0_0 = true;
                v0_3 = v0_3->getNext();
            }
        }
    } else {
        b0_0 = false;
    }
    return b0_0;
}

bool cGUIUtility::isEquipLantern() {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        return cContextInterface::getContextEquip(sPlayerManager::getInstance()->getMyPlayer()->mContextInterface.mpContextInstance).getEquip(static_cast<u8>(15), static_cast<u8>(0), true) != 0;
    } else {
        return false;
    }
}

bool cGUIUtility::copyParameterCheck(cGUIInstance* pDest, cGUIInstance* pOrg, s32 flag) {
    while (pOrg != nullptr && pDest != nullptr) {
        bool ret = copyParameterlValueSet(pDest, pOrg, flag);
        if (ret) {
            return true;
        }
        ret = copyParameterCheck(pDest, pOrg->getChild(), flag);
        if (ret) {
            return true;
        }
        pOrg = pOrg->getNext();
    }
    return false;
}

void cGUIUtility::setGUIUnitEnable(uGUIBase* pBase, bool b) {
    if (pBase == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pBase) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pBase) + 16) = !b ? ((!b ? (t0 & 0xFFFFFBFFu) : (t0 | 1024u)) & 0xFFFFBFFFu) : ((!b ? (t0 & 0xFFFFFBFFu) : (t0 | 1024u)) | 16384u);
    if (((!b ? (t0 & 0xFFFFFBFFu) : (t0 | 1024u)) & 18439u) != 18434) {
        return;
    }
    if (((!b ? ((!b ? (t0 & 0xFFFFFBFFu) : (t0 | 1024u)) & 0xFFFFBFFFu) : ((!b ? (t0 & 0xFFFFFBFFu) : (t0 | 1024u)) | 16384u)) & 18439u) == 18434) {
        return;
    }
    pBase->callbackChangeVisibleTrueToFalse();
}

void cGUIUtility::setCurrentFrameTree(cGUIObject* pObj, f32 frame, bool fix) {
    if (pObj != nullptr) {
        pObj->setCurrentFrame(frame, fix);
        for (cGUIObject* v0_3 = pObj->mpChild;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                cGUIUtility::setCurrentFrameTree(v0_3, frame, fix);
                v0_3 = v0_3->mpNext;
            }
        }
    }
}

void cGUIUtility::setCurrentFrameTree(cGUIInstAnimation* pInstAnim, f32 frame, bool fix) {
    if (pInstAnim != nullptr) {
        if (pInstAnim->getRootObject() != nullptr) {
            for (cGUIObject* child = pInstAnim->getRootObject();;) {
                cGUIUtility::setCurrentFrameTree(child, frame, fix);
                if (child->getNext() != nullptr) {
                    child = child->getNext();
                } else {
                    break;
                }
            }
        }
    }
}

void cGUIUtility::addChildUnit(uGUIBase* pParent, uGUIBase* pChild) {
    if (pParent == nullptr) {
        return;
    }
    if (pChild == nullptr) {
        return;
    }
    pChild->mBasePointerPrio = pParent->mBasePointerPrio - pParent->mPointerPrioRange;
    sUnit* t0 = sUnit::getInstance();
    t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(pParent->mMoveLine)), static_cast<cUnit*>(pChild), pParent->getUnitGroup());
}

MT_CTSTR cGUIUtility::GetStageName(s32 stageNo) {
    if (sArea::getInstance() != nullptr) {
        const u32 stage_msg_id = static_cast<sAreaExt*>(sArea::getInstance())->getStageMsgId(stageNo);
        return static_cast<sGUIExt*>(sGUI::getInstance())->getStageName(stage_msg_id);
    } else {
        return "";
    }
}

MT_CTSTR cGUIUtility::GetSpotName(s32 spotId) {
    rGUIMessage* t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSpotName();
    if (t0 != nullptr) {
        MtStringEx<256> spot_msg_name;
        spot_msg_name.format("SPOT_NAME_%d", spotId);
        const rGUIMessage::INDEX* const r_msg_index = t0->getIndex(&spot_msg_name.mStr[0]);
        if (r_msg_index != nullptr) {
            return t0->getMessage(r_msg_index->index);
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR cGUIUtility::GetMsgFromIndexName(const rGUIMessage* pGmd, MT_CTSTR index_seed, u32 id) {
    if (index_seed == nullptr) {
        return nullptr;
    }
    
    MtString index_name;
    index_name.format(index_seed, id);
    
    MT_CTSTR t1 = index_name.ptr();
    if (pGmd == nullptr) {
        return nullptr;
    }
    const rGUIMessage::INDEX* t2 = pGmd->getIndex(t1);
    return t2 != nullptr ? pGmd->getMessage(t2->index) : nullptr;
}

MT_CTSTR cGUIUtility::GetOmMapIconName(u32 omMapIcon) {
    u32 func_class_id = 0;
    switch (omMapIcon) {
    case 9:
        func_class_id = 25;
        break;
    case 10:
    case 11:
        func_class_id = 26;
        break;
    case 12:
        func_class_id = 27;
        break;
    case 13:
    case 14:
    case 16:
        func_class_id = 28;
        break;
    case 15:
        func_class_id = 29;
        break;
    case 17:
        func_class_id = 31;
        break;
    case 18:
        func_class_id = 32;
        break;
    case 19:
        func_class_id = 33;
        break;
    case 20:
        func_class_id = 34;
        break;
    case 35:
        func_class_id = 41;
        break;
    default:
        break;
    }
    return GetFuncClassName(func_class_id);
}

MT_CTSTR cGUIUtility::GetOmFuncClassName(u32 omId) {
    u32 func_class_id = 0;
    if (omId == 522122u) {
        func_class_id = 52;
    }
    return GetFuncClassName(func_class_id);
}

MT_CTSTR cGUIUtility::GetOcdName(u32 ocdId) {
    static const u32 GoodStatusStringMsgIds[26] = {
        26,
        27,
        28,
        29,
        30,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        4294967295,
        4294967295,
        4294967295,
        4294967295,
        4294967295,
        43,
        44,
        4294967295,
        4294967295,
        4294967295,
        4294967295,
        4294967295,
        4294967295,
        49,
    };
    static const u32 BadStatusStringMsgIds[31] = {
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        9,
        10,
        11,
        12,
        13,
        14,
        15,
        16,
        17,
        18,
        19,
        20,
        21,
        22,
        23,
        24,
        4294967295,
        46,
        47,
        48,
        4294967295,
        50,
    };
    static const u32 HumanStatusStringMsgIds[2] = {
        25,
        45,
    };
    rGUIMessage* v0_2;
    sGUI* v0_3;
    u32 v4_0;
    const unsigned int* v4_1;
    if (uGUIBase::cReferenceUIIconStatus::GetIconFrameFromOcdId(ocdId) > 0.0f) {
        v0_3 = sGUI::getInstance();
        v0_2 = static_cast<sGUIExt*>(v0_3)->getMsgConditionName();
        if (v0_2 == nullptr) {
            return nullptr;
        } else {
            if (ocdId != 0) {
                if (ocdId <= 27u) {
                    if ((ocdId - 1u) > 25u) {
                        return nullptr;
                    } else {
                        v4_0 = ocdId - 1u;
                        v4_1 = GoodStatusStringMsgIds;
                        goto region_204b2e;
                    }
                }
            }
        }
    } else {
        return nullptr;
    }
    if ((ocdId - 4097u) <= 30u) {
        v4_0 = ocdId - 4097u;
        v4_1 = BadStatusStringMsgIds;
    } else {
        if ((ocdId & 0xFFFFFFFEu) != 12294) {
            return nullptr;
        } else {
            if ((ocdId - 12294u) > 1u) {
                return nullptr;
            }
            v4_0 = ocdId - 12294u;
            v4_1 = HumanStatusStringMsgIds;
        }
    }
    region_204b2e:;
    if (v4_1[v4_0] != 0xFFFFFFFFu) {
        return static_cast<sGUIExt*>(v0_3)->getMsgFromIdxInfo(v0_2, v4_1[v4_0]);
    } else {
        return nullptr;
    }
    return nullptr;
}

bool cGUIUtility::IsValidOcdId(u32 ocdId) {
    return uGUIBase::cReferenceUIIconStatus::GetIconFrameFromOcdId(ocdId) > 0.0f;
}

MT_CTSTR cGUIUtility::getPawnStatusStr(uGUIBase* pGUI, u32 status) {
    static const u32 pawn_status_msg_ids[7] = {
        1,
        2,
        3,
        4,
        4,
        0,
        1,
    };
    if (pGUI != nullptr) {
        if (status <= 6u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPawnStatus(), pawn_status_msg_ids[status]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getPawnShareRangeStr(uGUIBase* pGUI, u32 shareRange) {
    static const u32 pawn_share_range_msg_ids[6] = {
        0,
        0,
        1,
        2,
        3,
        4,
    };
    if (pGUI != nullptr) {
        if (shareRange != 0) {
            if (shareRange <= 5u) {
                return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPawnShareRange(), pawn_share_range_msg_ids[shareRange]);
            }
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getWeightRankMsg(rGUIMessage* pMsgData, u32 rank) {
    static const u32 weight_msg[6] = {
        3,
        4,
        5,
        6,
        7,
        8,
    };
    if (rank <= 5u) {
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pMsgData, weight_msg[rank]);
    } else {
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pMsgData, 8u);
    }
}

MT_CTSTR cGUIUtility::GetPawnPersonalityStr(uGUIBase* pGUI, u32 pawnPersonality) {
    static const u32 pawn_personality_msg_ids[9] = {
        0,
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
    };
    if (pGUI != nullptr) {
        if (pawnPersonality != 0) {
            if (pawnPersonality <= 8u) {
                return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPawnPersonality(), pawn_personality_msg_ids[pawnPersonality]);
            }
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getPlayPurposeMainStr(uGUIBase* pGUI, u32 index) {
    static const u32 mPlayPurposeMainName[7] = {
        0,
        1,
        2,
        3,
        4,
        5,
        0,
    };
    if (pGUI != nullptr && index != 0 && index <= 6) {
        const u32 msg_id = mPlayPurposeMainName[index - 1];
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPlayStyleItem(), msg_id);
    }
    return "";
}

MT_CTSTR cGUIUtility::getPlayPurposeSubStr(uGUIBase* pGUI, u32 index) {
    static const u32 mPlayPurposeSubName[13] = {
        11,
        12,
        13,
        14,
        15,
        16,
        17,
        18,
        19,
        20,
        21,
        22,
        0,
    };
    if (index != 0) {
        if (index <= 12u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPlayStyleItem(), mPlayPurposeSubName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getPlayStyleStr(uGUIBase* pGUI, u32 index) {
    static const u32 mPlayStyleName[29] = {
        23,
        24,
        25,
        26,
        27,
        28,
        29,
        30,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        38,
        39,
        40,
        41,
        42,
        43,
        44,
        45,
        46,
        47,
        48,
        49,
        50,
        0,
    };
    if (index != 0) {
        if (index <= 28u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPlayStyleItem(), mPlayStyleName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getClanMottoStr(uGUIBase* pGUI, u32 index) {
    static const u32 mClanMottoName[7] = {
        0,
        1,
        2,
        3,
        4,
        5,
        0,
    };
    if (index != 0) {
        if (index <= 6u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgClanProfileItem(), mClanMottoName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getClanDayStr(uGUIBase* pGUI, u32 index) {
    static const u32 mClanDayName[5] = {
        10,
        11,
        12,
        13,
        0,
    };
    if (index != 0) {
        if (index <= 4u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgClanProfileItem(), mClanDayName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getClanHourStr(uGUIBase* pGUI, u32 index) {
    static const u32 mClanHourName[5] = {
        14,
        15,
        16,
        17,
        0,
    };
    if (index != 0) {
        if (index <= 4u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgClanProfileItem(), mClanHourName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::getClanFeatureStr(uGUIBase* pGUI, u32 index) {
    static const u32 mClanFeatureName[23] = {
        18,
        19,
        20,
        21,
        22,
        23,
        24,
        25,
        26,
        27,
        28,
        29,
        30,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        38,
        39,
        0,
    };
    if (index != 0) {
        if (index <= 22u) {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgClanProfileItem(), mClanFeatureName[index - 1u]);
        }
    }
    return "";
}

MT_CTSTR cGUIUtility::GetChargeCourseName(u32 courseId) {
    const GPCourseInfoVec& infos = sGame::getInstance()->getGPCourseInfoVec();
    for (u32 i = 0; i < infos.length(); i++) {
        if (infos[i]->m_unCourseID == courseId) {
            return infos[i]->m_wstrCourseName.ptr();
        }
    }
    return "";
}

__attribute__((weak)) void cGUIUtility::GetChargeEffectMessage(MtString& ret_str, u32 effect, bool isAdd) {
    DDON_STUB("cGUIUtility::GetChargeEffectMessage")
    /* stub */
}

bool cGUIUtility::IsChargeAttributeEnable(u32 attr) {
    if (!sGame::getInstance()->mCharData.mCharData.mOption.mIsDispCharges || attr == 0) {
        return false;
    }
    for (u32 i = 0; i < nGpCourse::GP_COURSE_EFFECT_MAX; i++) {
        const nGpCourse::E_GP_COURSE_EFFECT effect = static_cast<nGpCourse::E_GP_COURSE_EFFECT>(i);
        if (sGame::getInstance()->isChargeEffectAttr(effect, attr) && sGame::getInstance()->isChargeEffect(effect)) {
            return true;
        }
    }
    return false;
}

void cGUIUtility::GetChargeEffectFromAttribute(MtString& ret_str, u32 attr) {
    if (attr != 0) {
        bool isAdd = false;
        for (u32 i = 0; i < nGpCourse::GP_COURSE_EFFECT_MAX; i++) {
            nGpCourse::E_GP_COURSE_EFFECT effect = static_cast<nGpCourse::E_GP_COURSE_EFFECT>(i);
            if (sGame::getInstance()->isChargeEffectAttr(effect, attr) && sGame::getInstance()->isChargeEffect(effect)) {
                GetChargeEffectMessage(ret_str, effect, isAdd);
                isAdd = true;
            }
        }
    }
}

s32 cGUIUtility::GetJobParamNum() {
    return 10;
}

const nGUIExt::JobParam* cGUIUtility::GetJobParam(s32 dispIndex) {
    if (dispIndex > -1) {
        if (static_cast<unsigned int>(dispIndex) <= 9) {
            return &JobParams[dispIndex];
        }
    }
    return nullptr;
}

const nGUIExt::JobParam* cGUIUtility::GetJobParamFromJobId(u32 jobId) {
    const nGUIExt::JobParam* job_param = nullptr;
    for (s32 i = 0; static_cast<u32>(i) < 10u; i++) {
        const nGUIExt::JobParam& param = JobParams[i];
        if (static_cast<u32>(param.mJobId) == jobId) {
            job_param = &param;
            break;
        }
    }
    return job_param;
}

s32 cGUIUtility::GetValidJobNum() {
    return 10;
}

nHuman::JOB_ENUM cGUIUtility::GetValidJobId(s32 dispIndex) {
    if (dispIndex > -1) {
        if (static_cast<unsigned int>(dispIndex) <= 9) {
            return JobParams[dispIndex].mJobId;
        }
    }
    return nHuman::JOB_ID_NONE;
}

s32 cGUIUtility::GetValidJobIndex(nHuman::JOB_ENUM jobId) {
    unsigned int i1 = 0;
    const nGUIExt::JobParam* p2 = JobParams;
    do {
        if (p2->mJobId == jobId) {
            return static_cast<s32>(i1);
        }
        i1 += 1u;
        p2 += static_cast<int>(1);
    } while (i1 <= 9u);
    return -1;
}

MT_CTSTR cGUIUtility::GetJobInfoMsg(rGUIMessage* pGMDRes, u32 jobId) {
    const nGUIExt::JobParam* pParam = GetJobParamFromJobId(jobId);
    if (pParam != nullptr) {
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, pParam->mJobInfoMsgId);
    }
    return "";
}

const CJobChangeInfo* cGUIUtility::GetJobChangeInfo(const JobChangeInfoVec& jobChangeList, s32 dispIndex) {
    const CJobChangeInfo* v3_0;
    if (dispIndex <= -1) {
        v3_0 = nullptr;
    } else {
        if (static_cast<unsigned int>(dispIndex) > 9) {
            v3_0 = nullptr;
        } else {
            const u32 list_size = jobChangeList.size();
            if (list_size == 0) {
                v3_0 = nullptr;
            } else {
                const u32 job_id = JobParams[dispIndex].mJobId;
                MtObject* * v0_2 = jobChangeList.mpArray;
                for (u32 i = 0;;) {
                    const CJobChangeInfo* const info = static_cast<const CJobChangeInfo*>(v0_2[i]);
                    if (info != nullptr) {
                        if (info->m_ucJobID == job_id) {
                            v3_0 = info;
                            return v3_0;
                        }
                    }
                    if ((i + 1u) < list_size) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
                v3_0 = nullptr;
            }
        }
    }
    return v3_0;
}

void cGUIUtility::setupGradeIcon(cGUIInstAnimation* (&grade_icon)[4], rItemList::rItemParam* pItemParam) {
    bool isSetup = false;
    if (pItemParam != nullptr) {
        if (pItemParam->mCategory == rItemList::CATEGORY_ARMS) {
            switch (pItemParam->getEquipCategory()) {
            case nCharacterData::EQUIP_CATEGORY_WEP_MAIN:
            case nCharacterData::EQUIP_CATEGORY_WEP_SUB:
            case nCharacterData::EQUIP_CATEGORY_ARMOR_HELM:
            case nCharacterData::EQUIP_CATEGORY_ARMOR_BODY:
            case nCharacterData::EQUIP_CATEGORY_WEAR_BODY:
            case nCharacterData::EQUIP_CATEGORY_ARMOR_ARM:
            case nCharacterData::EQUIP_CATEGORY_ARMOR_LEG:
            case nCharacterData::EQUIP_CATEGORY_WEAR_LEG:
            case nCharacterData::EQUIP_CATEGORY_ACCESSORY:
                isSetup = true;
                break;
            }
        }
    }
    if (isSetup) {
        const u32 grade = pItemParam->getGrade();
        for (u32 i = 0; i < 4; ++i) {
            const bool isVisible = i < grade;
            setVisible(grade_icon[i], isVisible);
            setCurrentFrame(grade_icon[i], 1.0f, true);
        }
    } else {
        for (u32 i = 0; i < 4; ++i) {
            setVisible(grade_icon[i], false);
        }
    }
}

bool cGUIUtility::IsDirectChat() {
    bool is_direct_chat = false;
    if (sSavedata::getInstance() != nullptr) {
        const cStorageData::stOptionDataSystem& option_system = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys;
        if (option_system.mActPltType == 0) {
            if (option_system.mIsDirectChat) {
                is_direct_chat = true;
            }
        }
    }
    return is_direct_chat;
}

s32 cGUIUtility::CalcPageNum(s32 itemNum, s32 itemNumPerPage) {
    if (itemNum > 0) {
        if (itemNumPerPage > 0) {
            if (itemNumPerPage == 1) {
                return itemNum;
            } else {
                return ((itemNum + itemNumPerPage) - 1) / itemNumPerPage;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

s32 cGUIUtility::CalcDispNum(s32 itemNum, s32 itemNumPerPage, s32 pageIndex) {
    if (pageIndex > -1) {
        if (itemNum > 0) {
            if (itemNumPerPage > 0) {
                if ((itemNumPerPage * pageIndex) < itemNum) {
                    return static_cast<s32>((itemNumPerPage < (itemNum + (-(itemNumPerPage * pageIndex)))) ? static_cast<unsigned int>(itemNumPerPage) : static_cast<unsigned int>(itemNum + (-(itemNumPerPage * pageIndex))));
                }
            }
        }
    }
    return 0;
}

void cGUIUtility::GetHeadUiInfo(nGUIExt::HeadUiInfo& headUiInfo, nGUIExt::HEAD_UI_TYPE headUiType) {
    const nGUIExt::HeadUiInfo* const head_ui_info = GetHeadUiInfoPtr(headUiType);
    if (head_ui_info != nullptr) {
        headUiInfo = *head_ui_info;
    } else {
        headUiInfo.mFlags = 0;
        headUiInfo.mDistanceH = 30;
        headUiInfo.mDistanceV = 2;
        headUiInfo.mTranslucentPercent = 30;
        headUiInfo.mNameColor = MtColor(230, 230, 230);
        headUiInfo.mNameAmbientColor = MtColor(40, 40, 40, 0);
    }
}

f32 cGUIUtility::CalcHeadUiAlpha(const nGUIExt::HeadUiInfo& headUiInfo, const MtVector3& targetPos, const MtVector3& uiPos, uPlayer* player, f32 sizeRate) {
    f32 alpha = 1.0f;
    if (player != nullptr) {
        f32 h_distance_limit = static_cast<f32>(headUiInfo.mDistanceH) * sizeRate * 100.0f;
        f32 v_distance_limit = static_cast<f32>(headUiInfo.mDistanceV) * sizeRate * 100.0f;
        if (headUiInfo.mFlags & nGUIExt::HeadUiInfo::FLAG_DISTANCE_DARK_ADJUST) {
            bool is_dark = false;
            if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                const u32 time = sWeatherManager::getInstance()->getWeatherTime();
                u32 ret = time / 1000;
                ret %= 86400;
                const u32 hour = ret / 3600;
                ret %= 3600;
                const u32 minute = ret / 60;
                const u32 m = hour * 60 + minute;
                if (m < 270 || m >= 1170) {
                    is_dark = true;
                }
            } else {
                aStage* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2));
                if (!pStage->isLobby() && pStage->getStageInfo()->isDark()) {
                    is_dark = true;
                }
            }
            if (is_dark) {
                const bool is_lantern = player->isAbnormalConditionActive(0x3003);
                const s32 distance_dark_adjust_percent = is_lantern ? 50 : 25;
                h_distance_limit = h_distance_limit * distance_dark_adjust_percent / 100.0f;
                v_distance_limit = v_distance_limit * distance_dark_adjust_percent / 100.0f;
            }
        }
        const MtVector3& player_pos = player->getWorldPos();
        const f32 h_distance = MtVector2(targetPos.x - player_pos.x, targetPos.z - player_pos.z).length();
        f32 v_distance = 0.0f;
        const f32 y_min = targetPos.y < uiPos.y ? targetPos.y : uiPos.y;
        const f32 y_max = targetPos.y > uiPos.y ? targetPos.y : uiPos.y;
        const f32 player_pos_y = player_pos.y;
        if (player_pos_y < y_min) {
            v_distance = y_min - player_pos_y;
        } else if (player_pos_y > y_max) {
            v_distance = player_pos_y - y_max;
        }
        if (h_distance > h_distance_limit || v_distance > v_distance_limit) {
            alpha = 0.0f;
        } else {
            s32 translucent_percent = headUiInfo.mTranslucentPercent;
            if (translucent_percent > 0) {
                f32 h_alpha = 1.0f;
                f32 v_alpha = 1.0f;
                if (translucent_percent > 100) {
                    translucent_percent = 100;
                }
                const f32 h_translucent_range = h_distance_limit * translucent_percent / 100.0f;
                const f32 h_translucent_start = h_distance_limit - h_translucent_range;
                if (h_distance > h_translucent_start) {
                    h_alpha = 1.0f - (h_distance - h_translucent_start) / h_translucent_range;
                }
                const f32 v_translucent_range = v_distance_limit * translucent_percent / 100.0f;
                const f32 v_translucent_start = v_distance_limit - v_translucent_range;
                if (v_distance > v_translucent_start) {
                    v_alpha = 1.0f - (v_distance - v_translucent_start) / v_translucent_range;
                }
                alpha = h_alpha * v_alpha;
            }
        }
    }
    return alpha;
}

bool cGUIUtility::IsPartyEntry(const cContextInstHm* contextInstHm) {
    bool is_party_entry = false;
    if (sGame::getInstance()->isParty(cContextInterface::getMemberIndex(contextInstHm))) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(cContextInterface::getMemberIndex(contextInstHm))) {
            is_party_entry = !sQuestManagerExt::getInstance()->isCycleContentsPlayNow();
        }
    }
    return is_party_entry;
}

f32 cGUIUtility::GetCurseHpRate(const uCharacter* character) {
    f32 hp_max_rate = 1.0f;
    if (character != nullptr && character->isAbnormalConditionActive(0x1008)) {
        cpOcdCtrl* const pOcdCtrl = character->getOcdCtrl();
        if (pOcdCtrl != nullptr) {
            const cOcdStatusParam* const pStatusParam = pOcdCtrl->getStatusParam(0x1008);
            if (pStatusParam != nullptr) {
                const f32 curse_param = pStatusParam->getFreeParam0();
                if (curse_param > 0.0f) {
                    hp_max_rate = curse_param;
                }
            }
        }
    }
    return hp_max_rate;
}

void cGUIUtility::SetCurseGaugeObj(cGUIObject* curseGaugeObj, f32 hpRate) {
    if (curseGaugeObj == nullptr) {
        return;
    }
    curseGaugeObj->setVisible(1.0f > hpRate);
}

bool cGUIUtility::IsValidAccumulationOcdId(u32 ocdId) {
    const u64 valid_accumulation_bad_ocd_id_bitmap =
        (1ul << (nObjCondition::OCD_BAD_POISON - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_SLOW - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_SLEEP - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_WET - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_OIL - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_SEAL - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_CURSE - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_SOFT_BODY - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_STONE - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_GOLD - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_FIRE_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_ICE_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_ELECTRIC_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_HOLY_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_DARK_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_PHYS_ATK - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_PHYS_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_MGC_ATK - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_MGC_DEF - nObjCondition::OCD_BAD_TYPE_INIT)) |
        (1ul << (nObjCondition::OCD_BAD_EROSION_LV1 - nObjCondition::OCD_BAD_TYPE_INIT));
    bool is_valid = false;
    if (ocdId >= nObjCondition::OCD_BAD_TYPE_INIT && ocdId < nObjCondition::OCD_BAD_TYPE_END) {
        const u64 mask = 1ul << (ocdId - nObjCondition::OCD_BAD_TYPE_INIT);
        is_valid = (valid_accumulation_bad_ocd_id_bitmap & mask) != 0;
    }
    return is_valid;
}

u32 cGUIUtility::GetDispOcdId(u32 ocdId) {
    if (ocdId == 27) {
        return 19;
    } else {
        if (ocdId == 13) {
            return 18;
        } else {
            return ocdId;
        }
    }
}

__attribute__((weak)) u32 cGUIUtility::UpdateOcdIcon(nGUIExt::OcdIconInterface& ocdIconInterface, f32 deltaTime) {
    DDON_STUB("cGUIUtility::UpdateOcdIcon")
    return {};
}

nGUIExt::DAMAGE_UI_MODEL_TYPE cGUIUtility::GetDamageUiModelType(uDDOModel* model) {
    if (model != nullptr) {
        if (model->mIsPlayer) {
            return static_cast<nGUIExt::DAMAGE_UI_MODEL_TYPE>(!model->isMaster());
        } else {
            if (!model->mIsPawn) {
                if (model->isCtrlEnemy() && ((model->mUnitId & 1026u) != 0)) {
                    return nGUIExt::DAMAGE_UI_MODEL_ENEMY;
                }
                uControlNpc* const ctrl_npc = model->getCtrlNpc();
                if (ctrl_npc != nullptr) {
                    if (!ctrl_npc->isAttend()) {
                        return nGUIExt::DAMAGE_UI_MODEL_OTHER;
                    } else {
                        return nGUIExt::DAMAGE_UI_MODEL_PARTY;
                    }
                } else {
                    return nGUIExt::DAMAGE_UI_MODEL_OTHER;
                }
            } else {
                return nGUIExt::DAMAGE_UI_MODEL_PARTY;
            }
        }
    } else {
        return nGUIExt::DAMAGE_UI_MODEL_OTHER;
    }
}

uDDOModel* cGUIUtility::GetDamageUiAttackerModel(cHitInfoAfter& hitInfo) {
    uDDOModel* model = hitInfo.mCommonInfo.getAttckerPtr();
    if (!hitInfo.isReceiveInfo()) {
        uShlBase* pShl = hitInfo.mLocalInfo.getShlAtkPtr();
        if (pShl != nullptr) {
            nShlBase::SHL_ID shlID = pShl->getShlId();
            if (shlID == nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_SAINT) {
                uDDOModel* const shell_owner_model = pShl->getOwner();
                uDDOModel* const shell_target_model = pShl->getTarget();
                if (shell_owner_model != shell_target_model) {
                    const nGUIExt::DAMAGE_UI_MODEL_TYPE shell_owner_model_type = GetDamageUiModelType(shell_owner_model);
                    if (shell_owner_model_type != nGUIExt::DAMAGE_UI_MODEL_ME) {
                        model = shell_target_model;
                    }
                }
            }
        }
    }
    return model;
}

bool cGUIUtility::GetJobItemEquipInfo(cGUIUtility::stJobItemEquipInfo& jobItemEquipInfo, uHuman* human, nCharacterData::ARROW_EQUIP arrowEquip) {
    bool result = false;
    if (arrowEquip == nCharacterData::ARROW_EQUIP_1 || arrowEquip == nCharacterData::ARROW_EQUIP_2) {
        nCharacterData::EQUIP_SLOT_TYPE equip_slot = arrowEquip == nCharacterData::ARROW_EQUIP_2 ? nCharacterData::EQUIP_SLOT_JOB_ITEM_B : nCharacterData::EQUIP_SLOT_JOB_ITEM_A;
        result = GetJobItemEquipInfo(jobItemEquipInfo, human, equip_slot);
    }
    return result;
}

bool cGUIUtility::IsItemEnableSeal(const rItemList::rItemParam* itemParam) {
    if (itemParam != nullptr) {
        if (itemParam->mCategory == 1) {
            return static_cast<unsigned int>(itemParam->getUseType() - 1) <= 1;
        }
    }
    return false;
}

MT_CTSTR cGUIUtility::GetPawnFeedbackComment(uGUIBase* pGUI, u8 feedbackType, u8 starNum, u8 commentNo) {
    // workaround
    extern const PawnFeedbackComment PawnFeedbackComments[3] __asm__("_ZL20PawnFeedbackComments");
    MT_CTSTR comment = nullptr;
    if (starNum == 0 || feedbackType > 2 || starNum > 5 || commentNo > 4) {
        return comment;
    }
    const u8 star_index = starNum - 1;
    const PawnFeedbackComment& pawn_feedback_comment = PawnFeedbackComments[feedbackType];
    const u8 comment_index = pawn_feedback_comment.commentIds[star_index][commentNo];
    if (pGUI != nullptr && comment_index < pawn_feedback_comment.commentNum) {
        const u32 comment_msg_id = pawn_feedback_comment.commentMsgIds[comment_index];
        comment = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGUI->getMsgPawnFeedbackComment(), comment_msg_id);
    }
    return comment;
}

uGUISystemMsg* cGUIUtility::reqDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4, bool isChatSubMenu) {
    uGUISystemMsg* pGUI = new (16u) uGUISystemMsg(0, 0, isChatSubMenu);
    if (pGUI == nullptr) {
        return nullptr;
    }
    pGUI->setText(mainMsg, -1);
    s32 num = 0;
    if (dialogType != nGUIExt::DIALOG_TYPE_NO_BUTTON) {
        if (choice1 != nullptr) {
            pGUI->addChoiceInfo(choice1, 0, nHuman::JOB_ID_NONE, -1, true);
            num++;
            if (choice2 != nullptr) {
                pGUI->addChoiceInfo(choice2, 0, nHuman::JOB_ID_NONE, -1, true);
                num++;
                if (choice3 != nullptr) {
                    pGUI->addChoiceInfo(choice3, 0, nHuman::JOB_ID_NONE, -1, true);
                    num++;
                    if (choice4 != nullptr) {
                        pGUI->addChoiceInfo(choice4, 0, nHuman::JOB_ID_NONE, -1, true);
                        num++;
                    }
                }
            }
        }
    }
    if (dialogType == nGUIExt::DIALOG_TYPE_NO_BUTTON) {
        pGUI->setMode(uGUISystemMsg::MODE_DEFAULT);
        pGUI->setSkipType(uGUISystemMsg::SKIPTYPE_COUNT);
    } else {
        if (choice1 != nullptr && choice2 != nullptr) {
            pGUI->setMode(uGUISystemMsg::MODE_YON);
        }
        if (num > 2 || dialogType == nGUIExt::DIALOG_TYPE_ROW_BUTTON) {
            pGUI->setMode(uGUISystemMsg::MODE_LIST);
        }
        if (num > 0) {
            pGUI->setCancelChoicePos(num - 1, -1);
        }
        pGUI->setDefaultChoicePos(defPos, -1);
    }
    pGUI->setMsgAnalyzerAutoClear(false);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), pGUI, sUnitExt::GPT_UI_SUB);
    return pGUI;
}

uGUISystemMsg* cGUIUtility::reqDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, bool isCancelOff, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4, bool isChatSubMenu) {
    uGUISystemMsg* pGUI = cGUIUtility::reqDialog(dialogType, mainMsg, defPos, choice1, choice2, choice3, choice4, isChatSubMenu);
    if (pGUI != nullptr) {
        pGUI->mIsCancelChoiseOff = isCancelOff;
    }
    return pGUI;
}

uGUISystemMsg* cGUIUtility::createPawnSelectDialog(MT_CTSTR title, u32 select_pawn_id) {
    s32 select = 0;
    uGUISystemMsg* pGUI = new (16u) uGUISystemMsg(0, 0, false);
    pGUI->setMode(1);
    pGUI->setText(title, -1);
    {
        MtString name;
        makeCharName(name, sContextManager::getInstance()->getContextMyPlayer(), nGUIExt::NAME_TYPE_FULL_FULL);
        pGUI->addChoiceInfo(name.ptr(), 0, nHuman::JOB_ID_NONE, -1, true);
    }
    const cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    for (u32 i = 0; i < list.length(); i++) {
        const cPawnListParam* pParam = list[i];
        if (pParam && pParam->m_nPawnId) {
            pGUI->addChoiceInfo(pParam->m_wstrName.ptr(), 0, nHuman::JOB_ID_NONE, -1, true);
            if (pParam->m_nPawnId == select_pawn_id) {
                select = i + 1;
            }
        }
    }
    pGUI->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), 0, nHuman::JOB_ID_NONE, -1, true);
    pGUI->setDefaultChoicePos(select, -1);
    pGUI->setCancelChoicePos(-1, -1);
    return pGUI;
}

uGUIPopCmd01* cGUIUtility::createPopCmd01(MOVE_LINE moveLine, u32 pointerPriority, u64 unitGroup, bool isChatSubMenu, bool isSingleton) {
    uGUIPopCmd01* pGUI = new (16u) uGUIPopCmd01(isChatSubMenu);
    if (pGUI) {
        if (isSingleton) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(pGUI);
        } else {
            sUnit::getInstance()->addBottom(moveLine, pGUI, unitGroup);
        }
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(pGUI) + 0x69c) = pointerPriority;
        static_cast<sGUIExt*>(sGUI::getInstance())->setPopReqSetting(pGUI);
    }
    return pGUI;
}

__attribute__((weak)) void cGUIUtility::convertNormalSkillList(const cContextPlayerInfo* pPlinfo, nHuman::JOB_ENUM JobId, nGUIExt::stNormalSkill(&OutBuff)[20]) {
    DDON_STUB("cGUIUtility::convertNormalSkillList")
    /* stub */
}

void cGUIUtility::convertNormalSkillLearnList(const NormalSkillParamVec& LearnedList, nHuman::JOB_ENUM JobId, nGUIExt::stLearnNormalSkill(&OutBuff)[20]) {
    if (JobId == nHuman::JOB_ID_ERROR) {
        return;
    }
    for (u32 idx = 0; idx < 20; idx++) {
        OutBuff[idx].clear();
    }
    cAcquirement::cNormalSkillData* pskilldata = static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(JobId);
    if (pskilldata == nullptr) {
        return;
    }
    for (u32 skillidx = 0; skillidx < pskilldata->length(); skillidx++) {
        const rAcquirement::cNormalSkillData* p1data = pskilldata->getData(skillidx);
        if (p1data->mSlotNo >= 20) {
            continue;
        }
        if (p1data->mSkillNo != 0) {
            nHuman::HM_SKILL_LV lv = getNormalSkillLevel(JobId, p1data->mIndex, p1data->mSlotNo);
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isLearnedNormalSkill(LearnedList, JobId, p1data->mIndex)) {
                OutBuff[p1data->mSlotNo].mSkillLv = lv;
                OutBuff[p1data->mSlotNo].mSkillNo = skillidx;
                OutBuff[p1data->mSlotNo].mType = nGUIExt::LNSKILL_TYPE_LVMAX;
            } else if (OutBuff[p1data->mSlotNo].mSkillNo == 0xffffffff) {
                OutBuff[p1data->mSlotNo].mSkillNo = skillidx;
                OutBuff[p1data->mSlotNo].mNextSkillNo = skillidx;
                OutBuff[p1data->mSlotNo].mType = nGUIExt::LNSKILL_TYPE_GET;
            } else if (OutBuff[p1data->mSlotNo].mSkillLv == nHuman::HM_SKILL_LV_NONE || static_cast<sGUIExt*>(sGUI::getInstance())->isLearnedNormalSkill(LearnedList, JobId, p1data->mPreSkillIndex)) {
                OutBuff[p1data->mSlotNo].mNextSkillNo = skillidx;
                OutBuff[p1data->mSlotNo].mType = nGUIExt::LNSKILL_TYPE_LVUP;
            }
        } else {
            OutBuff[p1data->mSlotNo].mSkillNo = skillidx;
            OutBuff[p1data->mSlotNo].mType = nGUIExt::LNSKILL_TYPE_DEFAULT;
        }
    }
}

const rAcquirement::cNormalSkillData* cGUIUtility::getNormalSkillData(nHuman::JOB_ENUM JobId, u32 SkillNo) {
    cAcquirement::cNormalSkillData* pskill = static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(static_cast<u32>(JobId));
    if (pskill != nullptr) {
        return pskill->getData(SkillNo);
    } else {
        return nullptr;
    }
}

bool cGUIUtility::isEnableEquipIcon(u32 SlotNo, u32 JobId, u32 EquipJewelryNum) {
    switch (SlotNo) {
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
        if (JobId != nHuman::JOB_ID_03 && JobId != nHuman::JOB_ID_09) {
            return false;
        }
        break;
    case nCharacterData::EQUIP_SLOT_JEWELRY1:
    case nCharacterData::EQUIP_SLOT_JEWELRY2:
    case nCharacterData::EQUIP_SLOT_JEWELRY3:
    case nCharacterData::EQUIP_SLOT_JEWELRY4:
    case nCharacterData::EQUIP_SLOT_JEWELRY5:
    {
        const u32 jewelry_no = SlotNo - nCharacterData::EQUIP_SLOT_JEWELRY1;
        if (jewelry_no != 0 && jewelry_no >= EquipJewelryNum) {
            return false;
        }
        break;
    }
    }
    return true;
}

s32 cGUIUtility::getPhysicalTypeFixFrame(const cEquipData& equipData, bool isMain) {
    const u32 item_param_physical_type = isMain ? equipData.getMainWepPhysical() : equipData.getSubWepPhysical();
    return getItemParamPhysicalTypeFixFrame(item_param_physical_type);
}

s32 cGUIUtility::getElementTypeFixFrame(const cEquipData& equipData, bool isMain) {
    const u32 game_element_type = isMain ? equipData.getMainWepElement() : equipData.getSubWepElement();
    return getGameElementTypeFixFrame(game_element_type);
}

MT_CTSTR cGUIUtility::getEquipPartsName(rGUIMessage* pGMDRes, u32 Slot) {
    static const u32 equip_slot_gmdid_tbl[17] = {
        142,
        144,
        145,
        147,
        148,
        146,
        149,
        150,
        213,
        143,
        108,
        108,
        151,
        151,
        151,
        151,
        151,
    };
    if (Slot > 16u) {
        return "";
    } else {
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, equip_slot_gmdid_tbl[Slot]);
    }
}

MT_CTSTR cGUIUtility::getEquipPartsNameFromCategory(rGUIMessage* pGMDRes, u32 category) {
    switch (category - 1u) {
        case 0:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 142u);
        }
        case 1:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 143u);
        }
        case 2:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 144u);
        }
        case 3:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 145u);
        }
        case 4:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 146u);
        }
        case 5:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 147u);
        }
        case 6:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 148u);
        }
        case 7:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 149u);
        }
        case 8:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 150u);
        }
        case 9:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 151u);
        }
        case 10:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 213u);
        }
        case 11:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMDRes, 152u);
        }
        default:
        {
            return "";
        }
    }
}

void cGUIUtility::setURL(MtString& Str, u32 Type, MT_CTSTR pAddStr) {
    const CLoginSetting& setting = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getGetGameSettingPacket()->LoginSetting();
    const MtTypedArray<CDataURLInfo>& vec = setting.m_UrlInfoList;
    for (u32 idx = 0; idx < vec.length(); ++idx) {
        if (vec[idx]->m_unType == Type) {
            if (pAddStr == nullptr) {
                Str.format("%s", vec[idx]->m_wstrUrl.ptr());
            } else {
                Str.format("%s%s", vec[idx]->m_wstrUrl.ptr(), pAddStr);
            }
            return;
        }
    }
    Str.format("");
}

void cGUIUtility::setItemAddURL(MtString& Str, u32 Type, u32 LineupID, u32 ItemID) {
    if (LineupID != 0) {
        Str.format("lineupid=%d", LineupID);
    } else {
        if (Type <= 9u) {
            if (((910u >> (Type & 31u)) & 1u) != 0) {
                Str.format("category=%d&id=%d", Type, ItemID);
            } else {
                Str.format("");
            }
        } else {
            Str.format("");
        }
    }
}

bool cGUIUtility::replaceNGWord(MtString& DestStr, MT_CTSTR pSrcStr, u32 Length) {
    bool ret = false;
    if (Length == 0) {
        Length = strlen(pSrcStr);
    }
    MT_STR pstr = static_cast<MT_STR>(MtMemory::getAllocator(7)->memAlloc((Length + 1) * 4, 16u));
    if (pstr != nullptr) {
        ret = static_cast<sGUIExt*>(sGUI::getInstance())->replaceNGWord(nGUIExt::NG_WORD_CHAT, pstr, pSrcStr, Length);
        DestStr = pstr;
    } else {
        DestStr = "";
    }
    MtMemory::getAllocator(7)->memFree(pstr);
    return ret;
}

bool cGUIUtility::replaceNGWord(MtString& DestStr, const MtString& SrcStr) {
    if (SrcStr.value != nullptr) {
        return cGUIUtility::replaceNGWord(DestStr, SrcStr.ptr(), SrcStr.value->length);
    } else {
        return cGUIUtility::replaceNGWord(DestStr, SrcStr.ptr(), 0u);
    }
}

u32 cGUIUtility::getCaplinkFriendAttrMsgIndex(u32 attr) {
    static const u32 msg_index[4] = {
        79,
        76,
        77,
        78,
    };
    if (attr <= 3u) {
        return msg_index[attr];
    } else {
        return 76;
    }
}

void cGUIUtility::getCustomSkillIconTagForTrgBtn(nGUIExt::StringKeyCustomIconTag& outIconTag, nGUIExt::CUSTOM_SKILL_PALLET PalletId) {
    const nKeyCustom::KB_CUSTOM key_custom = nGUIExt::KEY_CUSTOM_SKILL[PalletId];
    getIconTag(outIconTag, key_custom, ICON_TAG_OUT_TYPE_MODIFIER, ICON_TAG_JOINT_TYPE_NONE, ICON_TAG_FLAG_BLANK_OFF);
}

void cGUIUtility::getIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE outType, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, u32 flags) {
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 1) {
        cGUIUtility::getKeyIconTag(outIconTag, keyCustom, outType, jointType, flags);
    } else {
        cGUIUtility::getPadIconTag(outIconTag, keyCustom, outType, jointType, flags);
    }
}

void cGUIUtility::getCustomSkillIconTagForBtn(nGUIExt::StringKeyCustomIconTag& outIconTag, nGUIExt::CUSTOM_SKILL_PALLET PalletId) {
    const nKeyCustom::KB_CUSTOM key_custom = nGUIExt::KEY_CUSTOM_SKILL[PalletId];
    getIconTag(outIconTag, key_custom, ICON_TAG_OUT_TYPE_BASE, ICON_TAG_JOINT_TYPE_PLUS, ICON_TAG_FLAG_NONE);
}

MT_CTSTR cGUIUtility::getIconRCFromBtn(sPadExt::PAD_BTN_TYPE btn, bool bKeyAll) {
    MT_CTSTR icon = "";
    if (btn < sPadExt::PAD_BTN_TYPE_MAX) {
        u32 uPad = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getPadSetting(btn);
        switch (static_cast<s32>(uPad)) {
        case 1: icon = "N"; break;
        case 2: icon = "K"; break;
        case 4: icon = "L"; break;
        case 8: icon = "M"; break;
        case 0x10: case 0x40: icon = bKeyAll ? "e" : "f"; break;
        case 0x20: case 0x80: icon = bKeyAll ? "e" : "g"; break;
        case 0x100: icon = "G"; break;
        case 0x200: icon = "H"; break;
        case 0x400: icon = "I"; break;
        case 0x800: icon = "J"; break;
        case 0x1000: icon = "F"; break;
        case 0x2000: icon = "C"; break;
        case 0x4000: icon = "E"; break;
        case 0x8000: icon = "D"; break;
        case 0x10000: case 0x40000: icon = "h"; break;
        case 0x20000: case 0x80000: icon = "h"; break;
        case 0x100000: case 0x400000: icon = "i"; break;
        case 0x200000: case 0x800000: icon = "i"; break;
        }
    }
    return icon;
}

MT_CTSTR cGUIUtility::getIconRCFromKB(sKeyboard::KB_TYPE key) {
    if (key == sKeyboard::KB_PRIOR) {
        return "w";
    } else {
        if (key == sKeyboard::KB_NEXT) {
            return "z";
        } else {
            return "";
        }
    }
}

MT_CTSTR cGUIUtility::getRawPadIconTag(u32 pad) {
    switch (pad) {
    case 0x1000000: return "<ICON PAD_BACK>";
    case 2: return "<ICON PAD_L3>";
    case 4: return "<ICON PAD_R3>";
    case 8: return "<ICON PAD_START>";
    case 0x10: return "<ICON PAD_K_UP>";
    case 0x20: return "<ICON PAD_RIGHT>";
    case 0x40: return "<ICON PAD_K_DOWN>";
    case 0x50: return "<ICON PAD_K_UPDOWN>";
    case 0x80: return "<ICON PAD_LEFT>";
    case 0xa0: return "<ICON PAD_K_SIDE>";
    case 0xf0: return "<ICON PAD_KEY>";
    case 0x100: return "<ICON PAD_L1>";
    case 0x200: return "<ICON PAD_R1>";
    case 0x400: return "<ICON PAD_L2>";
    case 0x800: return "<ICON PAD_R2>";
    case 0x1000: return "<ICON PAD_RU>";
    case 0x2000: return "<ICON PAD_RR>";
    case 0x4000: return "<ICON PAD_RD>";
    case 0x8000: return "<ICON PAD_RL>";
    case 0x80000: return "<ICON PAD_L>";
    case 0x20000: return "<ICON PAD_L>";
    case 0x40000: return "<ICON PAD_L>";
    case 0x10000: return "<ICON PAD_L>";
    case 0x800000: return "<ICON PAD_R>";
    case 0x200000: return "<ICON PAD_R>";
    case 0x400000: return "<ICON PAD_R>";
    case 0x100000: return "<ICON PAD_R>";
    case 1: return "<ICON PAD_BACK>";
    default: break;
    }
    return "";
}

MT_CTSTR cGUIUtility::getRawKeyIconTag(u32 key) {
    if ((key - 1u) <= 221u) {
        return [](unsigned int x) -> const char* { switch (x) { case 0u: return "<ICON MOUSE_CL_L>"; case 1u: return "<ICON MOUSE_CL_R>"; case 2u: return ""; case 3u: return "<ICON MOUSE_WHL_1>"; case 4u: return "<ICON MOUSE_SIDE>"; case 5u: return "<ICON MOUSE_SIDE>"; case 6u: return ""; case 7u: return "<ICON KB_BK>"; case 8u: return "<ICON KB_TAB>"; case 9u: return ""; case 10u: return ""; case 11u: return ""; case 12u: return "<ICON KB_ENTER>"; case 13u: return ""; case 14u: return ""; case 15u: return "<ICON KB_SHIFT>"; case 16u: return "<ICON KB_CTRL>"; case 17u: return "<ICON KB_ALT>"; case 18u: return ""; case 19u: return ""; case 20u: return ""; case 21u: return ""; case 22u: return ""; case 23u: return ""; case 24u: return ""; case 25u: return ""; case 26u: return "<ICON KB_ESC>"; case 27u: return ""; case 28u: return ""; case 29u: return ""; case 30u: return ""; case 31u: return "<ICON KB_SPACE>"; case 32u: return "<ICON KB_PGUP>"; case 33u: return "<ICON KB_PGDOWN>"; case 34u: return "<ICON KB_END>"; case 35u: return "<ICON KB_HOME>"; case 36u: return "<ICON KB_ARW_L>"; case 37u: return "<ICON KB_ARW_T>"; case 38u: return "<ICON KB_ARW_R>"; case 39u: return "<ICON KB_ARW_B>"; case 40u: return ""; case 41u: return ""; case 42u: return ""; case 43u: return ""; case 44u: return "<ICON KB_INSERT>"; case 45u: return "<ICON KB_DEL>"; case 46u: return ""; case 47u: return "<ICON KB_0>"; case 48u: return "<ICON KB_1>"; case 49u: return "<ICON KB_2>"; case 50u: return "<ICON KB_3>"; case 51u: return "<ICON KB_4>"; case 52u: return "<ICON KB_5>"; case 53u: return "<ICON KB_6>"; case 54u: return "<ICON KB_7>"; case 55u: return "<ICON KB_8>"; case 56u: return "<ICON KB_9>"; case 57u: return ""; case 58u: return ""; case 59u: return ""; case 60u: return ""; case 61u: return ""; case 62u: return ""; case 63u: return ""; case 64u: return "<ICON KB_A>"; case 65u: return "<ICON KB_B>"; case 66u: return "<ICON KB_C>"; case 67u: return "<ICON KB_D>"; case 68u: return "<ICON KB_E>"; case 69u: return "<ICON KB_F>"; case 70u: return "<ICON KB_G>"; case 71u: return "<ICON KB_H>"; case 72u: return "<ICON KB_I>"; case 73u: return "<ICON KB_J>"; case 74u: return "<ICON KB_K>"; case 75u: return "<ICON KB_L>"; case 76u: return "<ICON KB_M>"; case 77u: return "<ICON KB_N>"; case 78u: return "<ICON KB_O>"; case 79u: return "<ICON KB_P>"; case 80u: return "<ICON KB_Q>"; case 81u: return "<ICON KB_R>"; case 82u: return "<ICON KB_S>"; case 83u: return "<ICON KB_T>"; case 84u: return "<ICON KB_U>"; case 85u: return "<ICON KB_V>"; case 86u: return "<ICON KB_W>"; case 87u: return "<ICON KB_X>"; case 88u: return "<ICON KB_Y>"; case 89u: return "<ICON KB_Z>"; case 90u: return ""; case 91u: return ""; case 92u: return ""; case 93u: return ""; case 94u: return ""; case 95u: return "<ICON KB_Num0>"; case 96u: return "<ICON KB_Num1>"; case 97u: return "<ICON KB_Num2>"; case 98u: return "<ICON KB_Num3>"; case 99u: return "<ICON KB_Num4>"; case 100u: return "<ICON KB_Num5>"; case 101u: return "<ICON KB_Num6>"; case 102u: return "<ICON KB_Num7>"; case 103u: return "<ICON KB_Num8>"; case 104u: return "<ICON KB_Num9>"; case 105u: return ""; case 106u: return ""; case 107u: return ""; case 108u: return ""; case 109u: return ""; case 110u: return ""; case 111u: return "<ICON KB_F1>"; case 112u: return "<ICON KB_F2>"; case 113u: return "<ICON KB_F3>"; case 114u: return "<ICON KB_F4>"; case 115u: return "<ICON KB_F5>"; case 116u: return "<ICON KB_F6>"; case 117u: return "<ICON KB_F7>"; case 118u: return "<ICON KB_F8>"; case 119u: return "<ICON KB_F9>"; case 120u: return "<ICON KB_F10>"; case 121u: return "<ICON KB_F11>"; case 122u: return "<ICON KB_F12>"; case 123u: return ""; case 124u: return ""; case 125u: return ""; case 126u: return ""; case 127u: return ""; case 128u: return ""; case 129u: return ""; case 130u: return ""; case 131u: return ""; case 132u: return ""; case 133u: return ""; case 134u: return ""; case 135u: return ""; case 136u: return ""; case 137u: return ""; case 138u: return ""; case 139u: return ""; case 140u: return ""; case 141u: return ""; case 142u: return ""; case 143u: return ""; case 144u: return ""; case 145u: return ""; case 146u: return ""; case 147u: return ""; case 148u: return ""; case 149u: return ""; case 150u: return ""; case 151u: return ""; case 152u: return ""; case 153u: return ""; case 154u: return ""; case 155u: return ""; case 156u: return ""; case 157u: return ""; case 158u: return ""; case 159u: return ""; case 160u: return ""; case 161u: return ""; case 162u: return ""; case 163u: return ""; case 164u: return ""; case 165u: return ""; case 166u: return ""; case 167u: return ""; case 168u: return ""; case 169u: return ""; case 170u: return ""; case 171u: return ""; case 172u: return ""; case 173u: return ""; case 174u: return ""; case 175u: return ""; case 176u: return ""; case 177u: return ""; case 178u: return ""; case 179u: return ""; case 180u: return ""; case 181u: return ""; case 182u: return ""; case 183u: return ""; case 184u: return ""; case 185u: return "<ICON KB_COLON>"; case 186u: return "<ICON KB_SEMI_COLON>"; case 187u: return "<ICON KB_COMMA>"; case 188u: return "<ICON KB_HYPHEN>"; case 189u: return "<ICON KB_PERIOD>"; case 190u: return "<ICON KB_SLASH>"; case 191u: return "<ICON KB_AT>"; case 192u: return ""; case 193u: return ""; case 194u: return ""; case 195u: return ""; case 196u: return ""; case 197u: return ""; case 198u: return ""; case 199u: return ""; case 200u: return ""; case 201u: return ""; case 202u: return ""; case 203u: return ""; case 204u: return ""; case 205u: return ""; case 206u: return ""; case 207u: return ""; case 208u: return ""; case 209u: return ""; case 210u: return ""; case 211u: return ""; case 212u: return ""; case 213u: return ""; case 214u: return ""; case 215u: return ""; case 216u: return ""; case 217u: return ""; case 218u: return "<ICON KB_KAGI_L>"; case 219u: return ""; case 220u: return "<ICON KB_KAGI_R>"; case 221u: return "<ICON KB_CULLET>"; default: return "<ICON MOUSE_CL_L>"; } }(key - 1u);
    } else {
        return "";
    }
}

MT_CTSTR cGUIUtility::getRawMouseIconTag(u32 mouse) {
    switch (mouse) {
    case 0x1:
        return "<ICON MOUSE_CL_L>";
    case 0x2:
        return "<ICON MOUSE_CL_R>";
    case 0x4:
        return "<ICON MOUSE_WHL_1>";
    case 0x1000:
        return "<ICON MOUSE_WHL_2>";
    case 0x2000:
        return "<ICON MOUSE_WHL_3>";
    case 0x3000:
        return "<ICON MOUSE_WHL_4>";
    default:
        return "";
    }
}

__attribute__((weak)) void cGUIUtility::getPadIconTag(nGUIExt::StringKeyCustomIconTag* outBaseIconTag, nGUIExt::StringKeyCustomIconTag* outModifierIconTag, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlankTag, bool isModifierBlankTag) {
    DDON_STUB("cGUIUtility::getPadIconTag")
    /* stub */
}

void cGUIUtility::getKeyIconTag(nGUIExt::StringKeyCustomIconTag* outBaseIconTag, nGUIExt::StringKeyCustomIconTag* outModifierIconTag, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlankTag, bool isModifierBlankTag) {
    u32 key_base = 0;
    u32 key_modifier = 0;
    const bool is_mouse = sInputManager::getInstance()->getCustomKeySetting(keyCustom, key_base, key_modifier);
    if (outBaseIconTag != nullptr) {
        MT_CTSTR base_icon_tag = nullptr;
        if (key_base != 0) {
            base_icon_tag = is_mouse ? getRawMouseIconTag(key_base) : getRawKeyIconTag(key_base);
        }
        if ((base_icon_tag == nullptr || base_icon_tag[0] == '\0') && isBaseBlankTag) {
            base_icon_tag = "<ICON KB_BLANK>";
        }
        *outBaseIconTag = base_icon_tag;
    }
    if (outModifierIconTag != nullptr) {
        MT_CTSTR modifier_icon_tag = nullptr;
        if (key_modifier != 0) {
            modifier_icon_tag = getRawKeyIconTag(key_modifier);
        }
        if ((modifier_icon_tag == nullptr || modifier_icon_tag[0] == '\0') && isModifierBlankTag) {
            modifier_icon_tag = "<ICON KB_BLANK>";
        }
        *outModifierIconTag = modifier_icon_tag;
    }
}

void cGUIUtility::joinIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, MT_CTSTR baseIconTag, MT_CTSTR modifierIconTag, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, bool isInvert) {
    if (baseIconTag != nullptr && baseIconTag[0] != '\0') {
        if (modifierIconTag != nullptr && modifierIconTag[0] != '\0') {
            outIconTag = isInvert ? baseIconTag : modifierIconTag;
            if (jointType == ICON_TAG_JOINT_TYPE_PLUS) {
                outIconTag += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 42);
            }
            outIconTag += isInvert ? modifierIconTag : baseIconTag;
        } else {
            outIconTag = baseIconTag;
        }
    } else {
        outIconTag = nullptr;
    }
}

void cGUIUtility::getPadIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE outType, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, u32 flags) {
    nGUIExt::StringKeyCustomIconTag base_icon_tag;
    nGUIExt::StringKeyCustomIconTag modifier_icon_tag;
    const bool is_blank_on = (flags & 2) == 0;
    if (outType == 2) {
        getPadIconTag(nullptr, &base_icon_tag, keyCustom, false, is_blank_on);
    } else if (outType == 1) {
        getPadIconTag(&base_icon_tag, nullptr, keyCustom, is_blank_on, false);
    } else {
        getPadIconTag(&base_icon_tag, &modifier_icon_tag, keyCustom, is_blank_on, false);
    }
    joinIconTag(outIconTag, base_icon_tag.mStr, modifier_icon_tag.mStr, jointType, (flags & 1) != 0);
}

void cGUIUtility::getKeyIconTag(nGUIExt::StringKeyCustomIconTag& outIconTag, nKeyCustom::KB_CUSTOM keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE outType, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, u32 flags) {
    nGUIExt::StringKeyCustomIconTag base_icon_tag;
    nGUIExt::StringKeyCustomIconTag modifier_icon_tag;
    const bool is_blank_on = (flags & 2) == 0;
    switch (outType) {
    case ICON_TAG_OUT_TYPE_BASE:
        getKeyIconTag(&base_icon_tag, nullptr, keyCustom, is_blank_on, false);
        break;
    case ICON_TAG_OUT_TYPE_MODIFIER:
        getKeyIconTag(nullptr, &base_icon_tag, keyCustom, false, is_blank_on);
        break;
    default:
        getKeyIconTag(&base_icon_tag, &modifier_icon_tag, keyCustom, is_blank_on, false);
        break;
    }
    joinIconTag(outIconTag, base_icon_tag.mStr, modifier_icon_tag.mStr, jointType, (flags & 1) != 0);
}

__attribute__((weak)) void cGUIUtility::getRawPadText(nGUIExt::StringKeyName& keyName, u32 pad) {
    u32 msg_id = -1;
    switch (static_cast<s32>(pad)) {
    case 1: msg_id = 1; break;
    case 2: msg_id = 6; break;
    case 4: msg_id = 7; break;
    case 8: msg_id = 0; break;
    case 16: msg_id = 16; break;
    case 32: msg_id = 19; break;
    case 64: msg_id = 17; break;
    case 80: msg_id = 14; break;
    case 128: msg_id = 18; break;
    case 160: msg_id = 15; break;
    case 240: msg_id = 13; break;
    case 256: msg_id = 3; break;
    case 512: msg_id = 2; break;
    case 1024: msg_id = 5; break;
    case 2048: msg_id = 4; break;
    case 4096: msg_id = 8; break;
    case 8192: msg_id = 11; break;
    case 16384: msg_id = 9; break;
    case 32768: msg_id = 10; break;
    case 65536:
    case 262144:
    case 131072:
    case 524288: msg_id = 20; break;
    case 1048576:
    case 4194304:
    case 2097152:
    case 8388608: msg_id = 21; break;
    }
    keyName = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgKeyName(), msg_id);
}

__attribute__((weak)) void cGUIUtility::getRawKeyText(nGUIExt::StringKeyName& keyName, u32 key) {
    DDON_STUB("cGUIUtility::getRawKeyText")
    /* stub */
}

void cGUIUtility::getPadText(nGUIExt::StringKeyName* outBaseText, nGUIExt::StringKeyName* outModifierText, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlank, bool isModifierBlank) {
    u32 pad_base = 0;
    u32 pad_modifier = 0;
    sInputManager::getInstance()->getCustomPadSetting(keyCustom, pad_base, pad_modifier);
    if (outBaseText != nullptr) {
        nGUIExt::StringKeyName base_text;
        if (pad_base != 0) {
            getRawPadText(base_text, pad_base);
        }
        if (base_text.length() == 0 && isBaseBlank) {
            base_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgKeyName(), 23u);
        }
        *outBaseText = base_text;
    }
    if (outModifierText != nullptr) {
        nGUIExt::StringKeyName modifier_text;
        if (pad_modifier != 0) {
            getRawPadText(modifier_text, pad_modifier);
        }
        if (modifier_text.length() == 0 && isModifierBlank) {
            modifier_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgKeyName(), 23u);
        }
        *outModifierText = modifier_text;
    }
}

void cGUIUtility::getKeyText(nGUIExt::StringKeyName* outBaseText, nGUIExt::StringKeyName* outModifierText, nKeyCustom::KB_CUSTOM keyCustom, bool isBaseBlank, bool isModifierBlank) {
    u32 key_base = 0;
    u32 key_modifier = 0;
    sInputManager::getInstance()->getCustomKeySetting(keyCustom, key_base, key_modifier);
    if (outBaseText != nullptr) {
        nGUIExt::StringKeyName base_text;
        if (key_base != 0) {
            getRawKeyText(base_text, key_base);
        }
        if (base_text.length() == 0 && isBaseBlank) {
            base_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgKeyName(), 23u);
        }
        *outBaseText = base_text;
    }
    if (outModifierText != nullptr) {
        nGUIExt::StringKeyName modifier_text;
        if (key_modifier != 0) {
            getRawKeyText(modifier_text, key_modifier);
        }
        if (modifier_text.length() == 0 && isModifierBlank) {
            modifier_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgKeyName(), 23u);
        }
        *outModifierText = modifier_text;
    }
}

void cGUIUtility::joinKeyCustomText(nGUIExt::StringKeyName& outText, MT_CTSTR baseText, MT_CTSTR modifierText, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, bool isInvert) {
    if (baseText != nullptr && *baseText != '\0') {
        if (modifierText != nullptr && *modifierText != '\0') {
            outText = isInvert ? baseText : modifierText;
            if (jointType == ICON_TAG_JOINT_TYPE_PLUS) {
                outText += " ";
                outText += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 42);
                outText += " ";
            }
            outText += isInvert ? modifierText : baseText;
        } else {
            outText = baseText;
        }
    } else {
        outText = nullptr;
    }
}

void cGUIUtility::getPadText(nGUIExt::StringKeyName& outText, nKeyCustom::KB_CUSTOM keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE outType, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, u32 flags) {
    nGUIExt::StringKeyName base_name;
    nGUIExt::StringKeyName modifier_name;
    const bool is_blank_on = (flags & ICON_TAG_FLAG_BLANK_OFF) == 0;
    switch (outType) {
        case ICON_TAG_OUT_TYPE_BASE:
            getPadText(&base_name, nullptr, keyCustom, is_blank_on, false);
            break;
        case ICON_TAG_OUT_TYPE_MODIFIER:
            getPadText(nullptr, &base_name, keyCustom, false, is_blank_on);
            break;
        case ICON_TAG_OUT_TYPE_ALL:
        default:
            getPadText(&base_name, &modifier_name, keyCustom, is_blank_on, false);
            break;
    }
    joinKeyCustomText(outText, reinterpret_cast<const char*>(&base_name) + 4, reinterpret_cast<const char*>(&modifier_name) + 4, jointType, (flags & ICON_TAG_FLAG_INVERT) != 0);
}

void cGUIUtility::getKeyText(nGUIExt::StringKeyName& outText, nKeyCustom::KB_CUSTOM keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE outType, cGUIUtility::ICON_TAG_JOINT_TYPE jointType, u32 flags) {
    nGUIExt::StringKeyName base_name;
    nGUIExt::StringKeyName modifier_name;
    const bool is_blank_on = (flags & ICON_TAG_FLAG_BLANK_OFF) == 0;
    switch (outType) {
        case ICON_TAG_OUT_TYPE_BASE:
            getKeyText(&base_name, nullptr, keyCustom, is_blank_on, false);
            break;
        case ICON_TAG_OUT_TYPE_MODIFIER:
            getKeyText(nullptr, &base_name, keyCustom, false, is_blank_on);
            break;
        case ICON_TAG_OUT_TYPE_ALL:
        default:
            getKeyText(&base_name, &modifier_name, keyCustom, is_blank_on, false);
            break;
    }
    joinKeyCustomText(outText, reinterpret_cast<const char*>(&base_name) + 4, reinterpret_cast<const char*>(&modifier_name) + 4, jointType, (flags & ICON_TAG_FLAG_INVERT) != 0);
}

__attribute__((weak)) f32 cGUIUtility::getScaleForDefaultResolution(f32 fScaleRate) {
    DDON_STUB("cGUIUtility::getScaleForDefaultResolution")
    return {};
}

f32 cGUIUtility::getClanRankAnimFrame(u32 Rank) {
    static const f32 rank_frames[5] = {
        0x0p+0f,
        0x1p+0f,
        0x1p+1f,
        0x0p+0f,
        0x0p+0f,
    };
    if (Rank <= 4u) {
        return rank_frames[Rank];
    } else {
        return 0.0f;
    }
}

u32 cGUIUtility::getPlayerTotalJobLevel() {
    return getTotalJobLevel(sContextManager::getInstance()->getContextMyPlayer());
}

u32 cGUIUtility::getMyPawnTotalJobLevel(u32 PawnId) {
    return getTotalJobLevel(sContextManager::getInstance()->getMyPawnContext(PawnId, 0));
}

template const char* MtStringEx<32>::format(const char*, ...);

template const char* MtStringEx<256>::format(const char*, ...);

