// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSoundSequenceSe.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundRequest.h"
#include "rSoundSequenceSe.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSoundSequenceSe::getDTI() const {
    return uSoundSequenceSe::DTI;
}

void* uSoundSequenceSe::operator new(size_t sz, u32 align) {
    return uSoundSequenceSe::getAllocator()->memAlloc(sz, align, uSoundSequenceSe::DTI.getID());
}

uSoundSequenceSe::uSoundSequenceSe() {
    mSeqState = 0;
    mSeqStateOld = 0;
    mJointNo = 0;
    mVolume = 0.0f;
    mRequestMode = 0;
    mpTgtModel = nullptr;
    mpSeqSeWork = nullptr;
    mpSequenceSe = nullptr;
    mCallPos = MtVector3::Zero;
    mIsSetCallPos = false;
    mIsAutoDelete = false;
}

uSoundSequenceSe::~uSoundSequenceSe() {
    if (mpSequenceSe != nullptr) {
        mpSequenceSe->release();
        mpSequenceSe = nullptr;
    }
    if (mpSeqSeWork == nullptr) {
        return;
    }
    ::operator delete[](static_cast<void*>(mpSeqSeWork));
}

__attribute__((weak)) void uSoundSequenceSe::move() {
    DDON_STUB("uSoundSequenceSe::move")
    /* stub */
}

void uSoundSequenceSe::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSeqState", &mSeqState, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRequestMode", &mRequestMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVolume", &mVolume, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCallPos", &mCallPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTgtModel", reinterpret_cast<MtObject* *>(&mpTgtModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SequenceSe", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundSequenceSe::getSequenceSe), reinterpret_cast<MT_MFUNC>(&::uSoundSequenceSe::setSequenceSe), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uSoundSequenceSe::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uSoundSequenceSe::setSequenceSe(rSoundSequenceSe* pRes) {
    DDON_STUB("uSoundSequenceSe::setSequenceSe")
    /* stub */
}

static auto ddon_emit_0x01b257e0 __attribute__((used)) = &uSoundSequenceSe::getSequenceSe;

MOVE_LINE uSoundSequenceSe::getSeqSeUnitMoveLine() {
    return LINE_0;
}

void uSoundSequenceSe::requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSrq, reqNo, thisId, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundSequenceSe::requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId, const MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSrq, reqNo, thisId, pos, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundSequenceSe::requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jntNo) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSrq, reqNo, thisId, pCoord, jntNo, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundSequenceSe::keyOffSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(pSrq, reqNo, thisId, sSoundExt::SE_SEARCH_KEY_ALL);
}

void uSoundSequenceSe::setSeVolumeRatio(rSoundRequest* pSrq, u32 reqNo, u32 thisId, f32 volume) {
    if (sSound::getInstance() != nullptr) {
        f32 rate = 0.0f;
        if (static_cast<sSoundExt*>(sSound::getInstance())->calcOptionVolumeRate(pSrq, reqNo, &rate)) {
            volume *= rate;
        }
        static_cast<sSoundExt*>(sSound::getInstance())->setSeVolumeOfAllRatio(pSrq, reqNo, thisId, volume, false);
    }
}

void uSoundSequenceSe::setSePosition(rSoundRequest* pSrq, u32 reqNo, u32 thisId, const MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    sSound::getInstance()->setSePosition(pSrq, reqNo, thisId, pos, false);
}

bool uSoundSequenceSe::isPause() {
    return false;
}

void uSoundSequenceSe::playSequenceSe(rSoundSequenceSe* pRes) {
    if (pRes == nullptr || pRes->getSoundRequest() == nullptr) {
        return;
    }
    rSoundSequenceSe::SequenceSe* pSeqSe;
    rSoundSequenceSe::SequenceSe::Command* pCommand;
    SoundSeqWork* p;
    s32 index;
    u32 commandNum;
    u32 endCnt = 0;
    u32 seqSeNum = pRes->getDataNum();
    bool infLoop[4];
    for (u32 i = 0; i < seqSeNum; i++) {
        if (mpSeqSeWork == nullptr) {
            continue;
        }
        p = &mpSeqSeWork[i];
        if (p->IsEnd) {
            endCnt++;
            continue;
        }
        pSeqSe = pRes->getSequenceSe(i);
        if (pSeqSe == nullptr) {
            continue;
        }
        commandNum = pSeqSe->getDataNum();
        if (commandNum == 0) {
            p->IsEnd = true;
            continue;
        }
        for (u32 j = 0; j < 4; j++) {
            infLoop[j] = false;
        }
        while (true) {
            pCommand = pSeqSe->getCommand(p->CommandIndexNow);
            if (pCommand == nullptr) {
                p->CommandIndexNow++;
                continue;
            }
            if (p->Timer > 0.0f) {
                p->Timer -= 1000.0f / sMain::getInstance()->getFps() * sMain::getInstance()->getDeltaTime();
                if (p->Timer <= 0.0f) {
                    p->Timer = 0.0f;
                }
                break;
            }
            switch (pCommand->mCommand) {
            case rSoundSequenceSe::COMMOND_NULL:
            case rSoundSequenceSe::COMMOND_TUNE:
                p->CommandIndexNow++;
                break;
            case rSoundSequenceSe::COMMOND_REQUEST:
                requestSe(pRes->getSoundRequest(), pSeqSe);
                p->Timer = pCommand->mValue[0];
                p->CommandIndexNow++;
                break;
            case rSoundSequenceSe::COMMOND_REQUEST_RANDOM: {
                requestSe(pRes->getSoundRequest(), pSeqSe);
                s32 diff = pCommand->mValue[1] - pCommand->mValue[0];
                if (diff > 0) {
                    s32 rand = MtRandom::getInstance().randomU32() % (diff + 1) + static_cast<s32>(pCommand->mValue[0]);
                    p->Timer = rand;
                } else {
                    p->Timer = 0.0f;
                }
                p->CommandIndexNow++;
                break;
            }
            case rSoundSequenceSe::COMMOND_VOLUME:
                p->NowVolume = pCommand->mValue[0];
                p->CommandIndexNow++;
                break;
            case rSoundSequenceSe::COMMOND_REST:
                p->Timer = pCommand->mValue[0];
                p->CommandIndexNow++;
                break;
            case rSoundSequenceSe::COMMOND_LOOP_START:
                                if (p->LoopIndex >= 4) {
                    p->IsEnd = true;
                    p->CommandIndexNow++;
                    break;
                }
                p->LoopCount[p->LoopIndex] = static_cast<s32>(pCommand->mValue[0]);
                p->LoopStartIndex[p->LoopIndex] = p->CommandIndexNow;
                p->LoopIndex++;
                if (p->LoopIndex > 4) {
                    p->IsEnd = true;
                }
                p->CommandIndexNow++;
                break;
            case rSoundSequenceSe::COMMOND_LOOP_END:
                index = p->LoopIndex - 1;
                if (index >= 4) {
                    p->IsEnd = true;
                    p->CommandIndexNow++;
                    break;
                }
                if (index < 0) {
                    p->IsEnd = true;
                    p->CommandIndexNow++;
                    break;
                }
                if (p->LoopCount[index] < 0) {
                    if (infLoop[index]) {
                        p->IsEnd = true;
                        p->CommandIndexNow++;
                        break;
                    }
                    p->CommandIndexNow = p->LoopStartIndex[index];
                    p->CommandIndexNow++;
                    infLoop[index] = true;
                    break;
                }
                                                p->LoopCount[index]--;
                if (p->LoopCount[index] <= 0) {
                    p->LoopCount[index] = 0;
                    p->LoopIndex--;
                    p->CommandIndexNow++;
                    break;
                }
                p->CommandIndexNow = p->LoopStartIndex[index];
                p->CommandIndexNow++;
                break;
            default:
                break;
            }
            if (p->CommandIndexNow >= commandNum) {
                p->IsEnd = true;
                break;
            }
        }
    }
    if (mIsAutoDelete && endCnt >= seqSeNum) {
        kill();
    }
}

__attribute__((weak)) void uSoundSequenceSe::requestSe(rSoundRequest* pSrq, rSoundSequenceSe::SequenceSe* pSeqSe) {
    DDON_STUB("uSoundSequenceSe::requestSe")
    /* stub */
}

inline uSoundSequenceSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSequenceSe::MyDTI uSoundSequenceSe::DTI("uSoundSequenceSe", &::cUnit::DTI, 128ul, 0u, 0u);

MtObject* uSoundSequenceSe::MyDTI::newInstance() const {
    return new (16u) uSoundSequenceSe;
}

