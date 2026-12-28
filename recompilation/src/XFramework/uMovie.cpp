// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <string.h>
#include "uMovie.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "../generated/shared/nSound.constants.h"
#include "rMovie.h"
#include "rRenderTargetTexture.h"
#include "sRender.h"
#include "sResource.h"
#include "sSound.h"
#include "../generated/shared/sceavplayer.h"
#include "../generated/shared/sceavplayer_ex.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using SceAvPlayerHandle = void*;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAvPlayerClose(SceAvPlayerHandle);
using SceAvPlayerHandle = void*;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAvPlayerPause(SceAvPlayerHandle);
using SceAvPlayerHandle = void*;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAvPlayerResume(SceAvPlayerHandle);

inline uMovie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMovie::MyDTI uMovie::DTI("uMovie", &::cUnit::DTI, 712ul, 0u, 0u);

MtObject* uMovie::MyDTI::newInstance() const {
    return new (16u) uMovie;
}

void uMovie::usage() {
}

uMovie::uMovie() {
    mDrawMode = 1;
    mStatus = EMPTY;
    mSoundThread = nullptr;
    mpMovieTexture = nullptr;
    mpNextMovie = nullptr;
    mpMovie = nullptr;
    mPlayer = nullptr;
    mDrawFrame = 0xFFFFFFFF;
    mMovieSize.w = static_cast<s32>(static_cast<unsigned int>(MtSize::Zero.wh));
    mMovieSize.h = static_cast<s32>(MtSize::Zero.wh >> 32);
    mIsPlayable = false;
    mIsLoop = false;
    mIsVideoBufferingOver = false;
    mMovieDuration = 0;
    mClear = true;
    mAudioChannels = 0;
    mAudioSampleRate = 0;
    memset(static_cast<void*>(&mDrawIndex), 0, 338ul);
    mVolume = 127;
    mCategory = 1;
    mAudioRestricted = false;
    mPresentMode = 0;
    memset(static_cast<void*>(&mMoviePlayTime), 0, 193ul);
}

static auto ddon_emit_0x01b638c0 __attribute__((used)) = &uMovie::setStatus;

uMovie::~uMovie() {
    terminating();
    mStatus = EMPTY;
    releaseDecodeTexture();
    freeDecodeTextureMemory();
    if (mpNextMovie != nullptr) {
        mpNextMovie->release();
        mpNextMovie = nullptr;
    }
    if (mpMovieTexture != nullptr) {
        mpMovieTexture->release();
        mpMovieTexture = nullptr;
    }
}

void uMovie::terminating() {
    if (mSoundThread != nullptr) {
        mSoundThread->setState(soundDecode::END);
        mSoundThread->joinThread();
        sSound::getInstance()->stopExternalVoice(reinterpret_cast<uintptr>(this));
        sSound::getInstance()->destroyExternalVoice(reinterpret_cast<uintptr>(this));
        mIsHaveAudioStream = false;
        mSoundThread = nullptr;
    }
    if (mPlayer != nullptr) {
        int ret = ::sceAvPlayerClose(mPlayer);
        mPlayer = nullptr;
        mpMovie = nullptr;
    }
    releaseDecodeTexture();
    mStatus = TERMINATED;
}

void uMovie::move() {
    switch (mStatus) {
    case INITIALIZING: {
        initialize();
        break;
    }
    case BUFFERING: {
        if (mIsVideoBufferingOver) {
            mIsPlayable = true;
            mStatus = IDLE;
        } else {
            videoBuffering();
        }
        break;
    }
    case PLAYING: {
        playing();
        break;
    }
    case RESUME: {
        ::sceAvPlayerResume(mPlayer);
        if (mSoundThread != nullptr) {
            mSoundThread->setState(soundDecode::PLAYING);
            sSound::getInstance()->resumeExternalVoice(reinterpret_cast<uintptr>(this));
        }
        mMoviePausedTime = getCurrentMsTime() - mMoviePausedTime;
        mMovieStartTime += mMoviePausedTime;
        mStatus = PLAYING;
        break;
    }
    case STOPPED:
    case TERMINATING: {
        terminating();
        break;
    }
    case TERMINATED: {
        mIsPlayable = false;
        freeDecodeTextureMemory();
        mDrawFrame = 0;
        mMovieSize.w = static_cast<s32>(static_cast<unsigned int>(MtSize::Zero.wh));
        mMovieSize.h = static_cast<s32>(MtSize::Zero.wh >> 32);
        mMovieDuration = 0;
        mIsVideoBufferingOver = false;
        mIsHaveAudioStream = false;
        mAudioChannels = 0;
        mAudioSampleRate = 0;
        mStatus = EMPTY;
        memset(static_cast<void*>(&mMoviePlayTime), 0, 192ul);
        break;
    }
    default: {
        break;
    }
    }
}

__attribute__((weak)) void uMovie::initialize() {
    DDON_STUB("uMovie::initialize")
    /* stub */
}

void uMovie::playing() {
    extern bool avPlayerIsActive(void*) __asm__("sceAvPlayerIsActive");
        if (mAudioEnable) {
            sSound::getInstance()->setExternalVoiceVolume(reinterpret_cast<uintptr>(this), mVolume / 127.0f, 0);
        }
        if (avPlayerIsActive(mPlayer)) {
            getAvPlayerVideoData();
        } else {
            bool isDrawOver = getNextIndex(mDrawIndex) == mDecodeIndex;
            if (isDrawOver) {
                setStatus(TERMINATING);
            }
        }
}

void uMovie::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawIndex", &mDrawIndex, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecodeIndex", &mDecodeIndex, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresentMode", &mPresentMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLoop", &mIsLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAudioEnable", &mAudioEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAudioRestricted", &mAudioRestricted, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsHaveAudioStream", &mIsHaveAudioStream, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClear", &mClear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Movie", "resource", reinterpret_cast<MT_MFUNC>(&::uMovie::getMovie), reinterpret_cast<MT_MFUNC>(&::uMovie::setMovie), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpRenderTarget", "resource", reinterpret_cast<MT_MFUNC>(&::uMovie::getRenderTarget), reinterpret_cast<MT_MFUNC>(&::uMovie::setRenderTarget), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMovieSize.w", &mMovieSize.w, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMovieSize.h", &mMovieSize.h, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAudioChannels", &mAudioChannels, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAudioSampleRate", &mAudioSampleRate, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawFrame", &mDrawFrame, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMovieDuration", &mMovieDuration, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Play", static_cast<MT_MFUNC>(&::uMovie::play), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Pause", static_cast<MT_MFUNC>(&::uMovie::pause), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stop", static_cast<MT_MFUNC>(&::uMovie::stop), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShutDown", static_cast<MT_MFUNC>(&::uMovie::shutdown), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Volume", reinterpret_cast<MT_MFUNC>(&::uMovie::getVolume), reinterpret_cast<MT_MFUNC>(&::uMovie::setVolume), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Category", reinterpret_cast<MT_MFUNC>(&::uMovie::getCategory), reinterpret_cast<MT_MFUNC>(&::uMovie::setCategory), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mStatus", reinterpret_cast<MT_MFUNC>(&::uMovie::getStatus), reinterpret_cast<MT_MFUNC>(&::uMovie::setStatus), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mIsDebug", &mIsDebug, 0u, 0u);
}

static auto ddon_emit_0x01b638d0 __attribute__((used)) = &uMovie::getMovie;

void uMovie::setMovie(rMovie* pmovie) {
    if (mStatus != EMPTY) {
        return;
    }
    if (mpNextMovie != nullptr) {
        mpNextMovie->release();
        mpNextMovie = nullptr;
    }
    if (pmovie != nullptr) {
        mpNextMovie = pmovie;
        pmovie->addRef();
    }
    mStatus = INITIALIZING;
}

static auto ddon_emit_0x01b638e0 __attribute__((used)) = &uMovie::getRenderTarget;

void uMovie::setRenderTarget(rRenderTargetTexture* prt) {
    if (mpMovieTexture != nullptr) {
        mpMovieTexture->release();
        mpMovieTexture = nullptr;
    }
    if (prt == nullptr) {
        return;
    }
    mpMovieTexture = prt;
    prt->addRef();
}

void uMovie::play() {
    switch (mStatus) {
    case IDLE: {
        int ret = ::sceAvPlayerResume(mPlayer);
        mStatus = PLAYING;
        mMovieStartTime = getCurrentMsTime();
        if (mSoundThread != nullptr) {
            sSound::getInstance()->playExternalVoice(reinterpret_cast<uintptr>(this));
            mSoundThread->setState(soundDecode::PLAYING);
        }
        break;
    }
    case PAUSED:
        mStatus = RESUME;
        break;
    }
}

void uMovie::pause() {
    if (mStatus == PLAYING) {
        int ret = ::sceAvPlayerPause(mPlayer);
        if (mSoundThread != nullptr) {
            mSoundThread->setState(soundDecode::PLAYABLE);
            sSound::getInstance()->pauseExternalVoice(reinterpret_cast<uintptr>(this));
        }
        mMoviePausedTime = getCurrentMsTime();
        mStatus = PAUSED;
    }
}

void uMovie::stop() {
    mStatus = STOPPED;
}

void uMovie::shutdown() {
    mStatus = TERMINATING;
}

static auto ddon_emit_0x01b638f0 __attribute__((used)) = &uMovie::getVolume;

static auto ddon_emit_0x01b63900 __attribute__((used)) = &uMovie::setVolume;

static auto ddon_emit_0x01b63910 __attribute__((used)) = &uMovie::getCategory;

static auto ddon_emit_0x01b63920 __attribute__((used)) = &uMovie::setCategory;

static auto ddon_emit_0x01b63930 __attribute__((used)) = &uMovie::getStatus;

MtUI* uMovie::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uMovie::draw(cDraw* pdraw) {
    DDON_STUB("uMovie::draw")
    /* stub */
}

void uMovie::soundDecode::createTread() {
    if (mThread == nullptr) {
        ScePthreadAttr attr;
        scePthreadAttrInit(&attr);
        scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_JOINABLE);
        scePthreadAttrSetinheritsched(&attr, SCE_PTHREAD_EXPLICIT_SCHED);
        SceKernelCpumask set_mask = 16;
        scePthreadAttrSetaffinity(&attr, set_mask);
        scePthreadAttrSetstacksize(&attr, 0x10000);
        SceKernelSchedParam param;
        param.sched_priority = 600;
        scePthreadAttrSetschedparam(&attr, &param);
        s32 ret = scePthreadCreate(&mThread, &attr, threadEntry, this, "uMovie soundDecodeThread");
        scePthreadAttrDestroy(&attr);
    }
}

void uMovie::createDecodeTexture() {
    mDrawIndex = 0;
    mDecodeIndex = 0;
    for (u32 i = 0; i < MAXNUM_BUFFER_TEXTURE; i++) {
        mDecodeTextureLuma[i] = new (16u) nDraw::Texture;
        mDecodeTextureChroma[i] = new (16u) nDraw::Texture;
        const sce::Gnm::DataFormat t0 = {{{sce::Gnm::kSurfaceFormat8, sce::Gnm::kTextureChannelTypeUNorm, sce::Gnm::kTextureChannelX, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant1}}};
        const sce::Gnm::DataFormat t1 = {{{sce::Gnm::kSurfaceFormat8_8, sce::Gnm::kTextureChannelTypeUNorm, sce::Gnm::kTextureChannelX, sce::Gnm::kTextureChannelY, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant1}}};
        mDecodeTextureLuma[i]->setTextureData(0, 0, t0, nullptr);
        mDecodeTextureChroma[i]->setTextureData(0, 0, t1, nullptr);
    }
}

void* uMovie::allocate(void* parg, u32 alignment, u32 size) {
    return MtMemoryAllocator::getAllocator(cResource::DTI)->memAlloc(size, alignment);
}

void uMovie::deallocate(void* parg, void* memPtr) {
    MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(memPtr);
}

void* uMovie::allocateTexture(void* parg, u32 alignment, u32 size) {
    return MtMemory::mpAllocatorType[5]->memAlloc(size, alignment);
}

void uMovie::deallocateTexture(void* parg, void* memPtr) {
    MtMemory::mpAllocatorType[5]->memFree(memPtr);
}

int uMovie::openFile(void* parg, const char* argFilename) {
    return 1;
}

int uMovie::closeFile(void* parg) {
    return 1;
}

int uMovie::readOffsetFile(void* parg, u8* argBuffer, u64 argPosition, u32 argLength) {
    uMovie* pthis = static_cast<uMovie*>(parg);
    if (pthis->mpMovie != nullptr) {
        memcpy(static_cast<void*>(argBuffer), static_cast<char*>(pthis->mpMovie->getBuffer()) + argPosition, argLength);
        return static_cast<int>(argLength);
    } else {
        return 0;
    }
}

u64 uMovie::sizeFile(void* parg) {
    uMovie* pthis = static_cast<uMovie*>(parg);
    if (pthis->mpMovie != nullptr) {
        return pthis->mpMovie->getBufferSize();
    } else {
        return 0;
    }
}

__attribute__((weak)) void uMovie::eventCallback(void* parg, int32_t argEventId, int32_t argSourceId, void* argEventData) {
    DDON_STUB("uMovie::eventCallback")
    /* stub */
}

void uMovie::videoBuffering() {
    extern bool avPlayerIsActive(void*) __asm__("sceAvPlayerIsActive");
    extern bool avPlayerGetVideoDataEx(void*, SceAvPlayerFrameInfoEx*) __asm__("sceAvPlayerGetVideoDataEx");
        if (!avPlayerIsActive(mPlayer)) {
            setStatus(TERMINATING);
            return;
        }
        SceAvPlayerFrameInfoEx videoFrame = {};
        if (isCanDecode()) {
            if (avPlayerGetVideoDataEx(mPlayer, &videoFrame)) {
                setDecodeTexture(mDecodeIndex, videoFrame);
                mDecodeIndex = getNextIndex(mDecodeIndex);
                if (mSoundThread != nullptr) {
                    mSoundThread->setVideoFrameTime(videoFrame.timeStamp);
                }
                if (!isCanDecode()) {
                    mIsVideoBufferingOver = true;
                    int ret = ::sceAvPlayerPause(mPlayer);
                    if (mSoundThread != nullptr) {
                        mSoundThread->setState(soundDecode::PLAYABLE);
                    }
                }
            }
        }
}

void uMovie::setDecodeTexture(const int index, SceAvPlayerFrameInfoEx& sceAvplayerData) {
    const u32 movieFrameSize = mMovieSize.w * mMovieSize.h;
    uint8_t* dataAddr = mDecodeVideoMemoryPtr + index * movieFrameSize * 2;
    memcpy(dataAddr, sceAvplayerData.pData, movieFrameSize * 2);
    void* lumaAddress = dataAddr;
    void* chromaAddress = dataAddr + movieFrameSize;
    const sce::Gnm::DataFormat t0 = {{{sce::Gnm::kSurfaceFormat8, sce::Gnm::kTextureChannelTypeUNorm, sce::Gnm::kTextureChannelX, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant1}}};
    const sce::Gnm::DataFormat t1 = {{{sce::Gnm::kSurfaceFormat8_8, sce::Gnm::kTextureChannelTypeUNorm, sce::Gnm::kTextureChannelX, sce::Gnm::kTextureChannelY, sce::Gnm::kTextureChannelConstant0, sce::Gnm::kTextureChannelConstant1}}};
    mDecodeTextureLuma[index]->setTextureData(mMovieSize.w, (mMovieSize.h == 1088) ? 1080 : mMovieSize.h, t0, lumaAddress);
    mDecodeTextureChroma[index]->setTextureData(mMovieSize.w / 2, (mMovieSize.h == 1088) ? 540 : mMovieSize.h / 2, t1, chromaAddress);
    mMovieTimeStamp[mDecodeIndex] = sceAvplayerData.timeStamp;
}

void* uMovie::soundDecode::threadEntry(void* pArg) {
    uMovie::soundDecode* pThread = static_cast<uMovie::soundDecode*>(pArg);
    pThread->threadExecute();
    scePthreadExit(nullptr);
}

void uMovie::soundDecode::threadExecute() {
    mSoundLatestFrameTimeStamp = 0;
    mVideoLatestFrameTimeStamp = 0;
    STATE v1_0;
    for (;;) {
        v1_0 = mState;
        for (;;) {
            switch (static_cast<unsigned int>(v1_0 - 1)) {
                case 0:
                {
                    if ((sSound::mpInstance)->sSound::isAvailableWriteExternalVoice(mSoundID, 8u)) {
                        getAvPlayerSoundData();
                        goto loop_f5754a_next;
                    } else {
                        mState = PLAYABLE;
                        v1_0 = PLAYABLE;
                    }
                    break;
                }
                case 1:
                {
                    sceKernelUsleep(16000u);
                    goto loop_f5754a_next;
                }
                case 2:
                {
                    goto loop_f57560_end;
                }
                case 3:
                {
                    return;
                }
                default:
                {
                    break;
                }
            }
        }
        loop_f57560_end:;
        if ((sSound::mpInstance)->sSound::isAvailableWriteExternalVoice(mSoundID, 8u)) {
            getAvPlayerSoundData();
        } else {
            sceKernelUsleep(16000u);
        }
        loop_f5754a_next:;
    }
}

void uMovie::soundDecode::getAvPlayerSoundData() {
    extern bool avPlayerIsActive(void*) __asm__("sceAvPlayerIsActive");
    extern bool avPlayerGetAudioData(void*, SceAvPlayerFrameInfo*) __asm__("sceAvPlayerGetAudioData");
    while (mSoundLatestFrameTimeStamp > mVideoLatestFrameTimeStamp + DECODE_SYNC_BUFFERTIME) {
        ::sceKernelUsleep(1000);
    }
    SceAvPlayerFrameInfo audioFrame;
    memset(&audioFrame, 0, sizeof(audioFrame));
    if (avPlayerIsActive(mPlayer) && avPlayerGetAudioData(mPlayer, &audioFrame)) {
        mSoundLatestFrameTimeStamp = audioFrame.timeStamp;
        sSound::getInstance()->writeExternalVoice(mSoundID, audioFrame.pData, audioFrame.details.audio.size);
    } else {
        ::sceKernelUsleep(SLEEP_TIME * 1000);
    }
}

const MtDTI& uMovie::getDTI() const {
    return uMovie::DTI;
}

uMovie::soundDecode::~soundDecode() {
}

inline void uMovie::freeDecodeTextureMemory() {
    if (mDecodeVideoMemoryPtr != nullptr) {
        MtMemory::mpAllocatorType[5]->memFree(mDecodeVideoMemoryPtr);
        mDecodeVideoMemoryPtr = nullptr;
    }
}

inline void uMovie::getAvPlayerVideoData() {
    extern bool avPlayerGetVideoDataEx(void*, SceAvPlayerFrameInfoEx*) __asm__("sceAvPlayerGetVideoDataEx");
    SceAvPlayerFrameInfoEx videoFrame = {};
    if (isCanDecode()) {
        if (avPlayerGetVideoDataEx(mPlayer, &videoFrame)) {
            setDecodeTexture(mDecodeIndex, videoFrame);
            mDecodeIndex = getNextIndex(mDecodeIndex);
            if (mSoundThread != nullptr) {
                mSoundThread->setVideoFrameTime(videoFrame.timeStamp);
            }
            mKeepPreviousFrameTime = videoFrame.timeStamp;
        } else if (mIsLoop) {
            if (mSoundThread != nullptr) {
                mSoundThread->resetSoundFrameTime();
            }
        }
    }
}

inline t64 uMovie::getCurrentMsTime() {
    SceKernelTimespec tp;
    ::sceKernelClockGettime(4, &tp);
    return tp.tv_sec * 1000 + tp.tv_nsec / u64(1000000);
}

inline u32 uMovie::getNextIndex(const int nowIndex) {
    return (nowIndex + 1) % MAXNUM_BUFFER_TEXTURE;
}

inline bool uMovie::isCanDecode() {
    return (mDecodeIndex + 3) % MAXNUM_BUFFER_TEXTURE != mDrawIndex;
}

inline void uMovie::releaseDecodeTexture() {
    mDrawIndex = 0;
    mDecodeIndex = 0;
    for (u32 i = 0; i < 20; i++) {
        if (mDecodeTextureLuma[i] != nullptr) {
            mDecodeTextureLuma[i]->release();
            mDecodeTextureLuma[i] = nullptr;
        }
        if (mDecodeTextureChroma[i] != nullptr) {
            mDecodeTextureChroma[i]->release();
            mDecodeTextureChroma[i] = nullptr;
        }
    }
}

inline bool uMovie::soundDecode::joinThread() {
    return ::scePthreadJoin(mThread, nullptr) == 0;
}

