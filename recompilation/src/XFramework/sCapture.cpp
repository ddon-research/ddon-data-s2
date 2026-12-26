// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "sCapture.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cSystem.h"
#include "nDrawBuffer.h"
#include "nDrawTexture.h"
#include "sCamera.h"
#include "sMain.h"
#include "sRender.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCapture::getDTI() const {
    return sCapture::DTI;
}

void* sCapture::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCapture::DTI)->memAlloc(sz, align, sCapture::DTI.mID);
}

sCapture::sCapture() {
    sCapture::mpInstance = this;
    mCaptureFrame = 1;
    mCurrentFrame = 0;
    mMipLODBias = 0.0f;
    mFilePath = sResource::getInstance()->getResourcePath();
    mFileName = "capture";
    mCapture = false;
    mScaling = SCALE_DEFAULT;
    mAntiAliasing = ANTIALIASING_NONE;
    mMotionBlur = MOTIONBLUR_NONE;
    mTarget = TARGET_DEFAULT;
    mAlpha = ALPHA_NONE;
    mFps = sMain::getInstance()->getFps();
    mpAccBuf = nullptr;
    mpTempBuf = nullptr;
    mIndex = 0;
    mSubIndex = 0;
    mSubFrameNum = 1;
    mViewBlurPower = 0.0f;
    mWorldBlurPower = 0.5f;
    mpScanLine = nullptr;
    mpAccStream = nullptr;
    mpFile = nullptr;
    mFramePause = false;
    mFormat = FMT_BMP;
    mBGColor = MtColor(0, 0, 0, 0);
    mDesktopNo = 0;
    mFileOverWrite = false;
    mUseTempFile = false;
    mKeepStartSetting = false;
}

sCapture::~sCapture() {
    if (mpFile != nullptr) {
        delete mpFile;
        mpFile = nullptr;
    }
    if (mpAccStream != nullptr) {
        delete mpAccStream;
        mpAccStream = nullptr;
    }
    if (mpScanLine != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(mpScanLine);
    }
    if (mpTempBuf != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(mpTempBuf);
    }
    if (mpAccBuf != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(mpAccBuf);
    }
    mpScanLine = nullptr;
    mpTempBuf = nullptr;
    mpAccBuf = nullptr;
    mpInstance = nullptr;
}

__attribute__((weak)) void sCapture::move() {
    DDON_STUB("sCapture::move")
    /* stub */
}

MtUI* sCapture::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sCapture::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "mFilePath", reinterpret_cast<MT_MFUNC>(&::sCapture::getFilePath), reinterpret_cast<MT_MFUNC>(&::sCapture::setFilePath), 384u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFileName", &mFileName, 256u, 0u);
    createPropertyDesc(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBGColor", &mBGColor, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCurrentFrame", reinterpret_cast<MT_MFUNC>(&::sCapture::getCurrentFrame), reinterpret_cast<MT_MFUNC>(&::sCapture::setCurrentFrame), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCaptureFrame", &mCaptureFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Start Capture", static_cast<MT_MFUNC>(&::sCapture::startCap), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mFileOverWrite", &mFileOverWrite, 0u, 0u);
}

void sCapture::createPropertyDesc(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTarget", &mTarget, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFormat", &mFormat, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaling", &mScaling, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAntiAliasing", &mAntiAliasing, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAlpha", reinterpret_cast<MT_MFUNC>(&::sCapture::getAlphaType), reinterpret_cast<MT_MFUNC>(&::sCapture::setAlphaType), 384u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMotionBlur", &mMotionBlur, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mViewBlurPower", &mViewBlurPower, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldBlurPower", &mWorldBlurPower, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFps", &mFps, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseTempFile", &mUseTempFile, 256u, 0u);
}

void sCapture::setFolderPath(MT_CTSTR dir) {
    MT_CHAR szDir[1024] = { 0 };
    strncpy(szDir, dir, sizeof(szDir) - 1);
    const size_t slen = strlen(szDir);
    if (szDir[slen - 1] == '/' || szDir[slen - 1] == '\\') {
        szDir[slen - 1] = '\0';
    }
    MtString path = szDir;
    path.concat("\\d.tmp");
    MtFile::createDirectoryEx(path.ptr());
    mFilePath = szDir;
}

static auto ddon_emit_0x01b9e9f0 __attribute__((used)) = &sCapture::setCurrentFrame;

void sCapture::setFilePath(const MtString& path) {
    setFolderPath(path.ptr());
}

MT_CTSTR sCapture::getFilePath() const {
    return mFilePath.ptr();
}

static auto ddon_emit_0x01b9e9e0 __attribute__((used)) = &sCapture::getCurrentFrame;

void sCapture::setAlphaType(u32 type) {
    mAlpha = type;
    if (type != 0) {
        if (((sRender::mpInstance)->mSceneAttribute & 2048u) == 0) {
            (sRender::mpInstance)->sRender::setSceneAttribute((sRender::mpInstance)->mSceneAttribute | 2048u);
        }
    } else {
        if (((sRender::mpInstance)->mSceneAttribute & 2048u) != 0) {
            (sRender::mpInstance)->sRender::setSceneAttribute((sRender::mpInstance)->mSceneAttribute & 0xFFFFF7FFu);
        }
    }
}

void sCapture::startCap() {
    if (!begin()) {
        end();
    }
}

void sCapture::getOutputPath(MT_STR path) {
    MT_CHAR FileDirectory[1024];
    snprintf(FileDirectory, sizeof(FileDirectory), "%s", mFilePath.ptr());
    const u32 FileDirectoryLen = strlen(FileDirectory);
    if (FileDirectory[FileDirectoryLen - 1] == '\\') {
        FileDirectory[FileDirectoryLen - 1] = '\0';
    }
    MT_CTSTR ext = "";
    switch (mFormat) {
    case FMT_AVI:
        ext = "avi";
        break;
    case FMT_WMV:
        ext = "wmv";
        break;
    case FMT_BMP:
        ext = "bmp";
        break;
    case FMT_TGA:
        ext = "tga";
        break;
    case FMT_JPG:
        ext = "jpg";
        break;
    }
    switch (mFormat) {
    case FMT_AVI:
    case FMT_WMV:
        sprintf(path, "%s\\%s%04d.%s", FileDirectory, mFileName.ptr(), mIndex, ext);
        break;
    case FMT_BMP:
    case FMT_TGA:
    case FMT_JPG:
        if (mFileOverWrite) {
            if (mCaptureFrame == 1) {
                sprintf(path, "%s\\%s.%s", FileDirectory, mFileName.ptr(), ext);
            } else {
                sprintf(path, "%s\\%s-%05d.%s", FileDirectory, mFileName.ptr(), mSubIndex, ext);
            }
        } else {
            sprintf(path, "%s\\%s%04d-%05d.%s", FileDirectory, mFileName.ptr(), mIndex, mSubIndex, ext);
        }
        break;
    default:
        path[0] = '\0';
        break;
    }
}

void sCapture::outputBMP(MtStream& in, s32 w, s32 h, s32 ct) {
    MT_CHAR path[1024];
    getOutputPath(path);
    MtFile file(path, MtFile::MODE_WRITE);
    MtFileStream out(file);
    MtDataWriter o(out, 0x1000, 0x1000);
    const u32 pitch = ((w + 3) & ~3) * 3;
    o.writeU16(0x4d42);
    o.writeU32(pitch * h + 54);
    o.writeU16(0);
    o.writeU16(0);
    o.writeU32(54);
    o.writeU32(40);
    o.writeS32(w);
    o.writeS32(h);
    o.writeU16(1);
    o.writeU16(24);
    o.writeU32(0);
    o.writeU32(0);
    o.writeU32(0);
    o.writeU32(0);
    o.writeU32(0);
    o.writeU32(0);
    u8* pbuf = static_cast<u8*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(pitch, 16));
    for (s32 y = 0; y < h; ++y) {
        in.seek((h - 1 - y) * (w * 8), MtStream::ORG_BEGIN);
        in.read(mpTempBuf, w * 8);
        const u16* psrc = mpTempBuf;
        u8* pdst = pbuf;
        for (s32 x = 0; x < w; ++x) {
            pdst[0] = psrc[x * 4 + 2] / ct;
            pdst[1] = psrc[x * 4 + 1] / ct;
            pdst[2] = psrc[x * 4 + 0] / ct;
            pdst += 3;
        }
        o.write(pbuf, pitch);
    }
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pbuf);
}

__attribute__((weak)) void sCapture::outputTGA(MtStream& in, s32 w, s32 h, s32 ct) {
    DDON_STUB("sCapture::outputTGA")
    /* stub */
}

__attribute__((weak)) void sCapture::accumulation(void* pbuf, u32 pitch, u32 format) {
    DDON_STUB("sCapture::accumulation")
    /* stub */
}

bool sCapture::begin() {
        if (mFormat == FMT_JPG) {
            return false;
        }
        nDraw::Texture* pscene = sRender::getInstance()->getPrimaryScene()->getTexture(nDraw::PASS_END);
        if (pscene == nullptr) {
            return false;
        }
        mSrcSize.w = pscene->getWidth();
        mSrcSize.h = pscene->getHeight();
        mSubFrameNum = mAntiAliasing * mMotionBlur;
        switch (mScaling) {
            case SCALE_REDUCTION2:
                mDstSize.w = mSrcSize.w / 2;
                mDstSize.h = mSrcSize.h / 2;
                break;
            case SCALE_REDUCTION4:
                mDstSize.w = mSrcSize.w / 4;
                mDstSize.h = mSrcSize.h / 4;
                break;
            case SCALE_EXPANSION2:
                mDstSize.w = mSrcSize.w * 2;
                mDstSize.h = mSrcSize.h * 2;
                mSubFrameNum *= 4;
                break;
            case SCALE_EXPANSION4:
                mDstSize.w = mSrcSize.w * 4;
                mDstSize.h = mSrcSize.h * 4;
                mSubFrameNum *= 16;
                break;
            case SCALE_EXPANSION8:
                mDstSize.w = mSrcSize.w * 8;
                mDstSize.h = mSrcSize.h * 8;
                mSubFrameNum *= 64;
                break;
            case SCALE_EXPANSION16:
                mDstSize.w = mSrcSize.w * 16;
                mDstSize.h = mSrcSize.h * 16;
                mSubFrameNum *= 256;
                break;
            default:
                mDstSize.w = mSrcSize.w;
                mDstSize.h = mSrcSize.h;
                break;
        }
        mMemBGColor = sCamera::getInstance()->getBGColor();
        mBGColor.a = 255;
        sCamera::getInstance()->setSubPixelOffset(0.0f, 0.0f);
        sCamera::getInstance()->setViewSubFrame(0.0f);
        sCamera::getInstance()->setWorldSubFrame(0.0f);
        sCamera::getInstance()->setBGColor(mBGColor);
        mCurrentFrame = -2;
        mCapture = true;
        mFramePause = sMain::getInstance()->isPause();
        mFrameWait = sMain::getInstance()->isFrameWait();
        MT_CHAR path[1024];
        mIndex = 0;
        mSubIndex = 0;
        while (true) {
            switch (mFormat) {
                case FMT_AVI:
                    sprintf(path, "%s\\%s%04d.avi", static_cast<MT_CTSTR>(mFilePath), static_cast<MT_CTSTR>(mFileName), mIndex);
                    break;
                case FMT_WMV:
                    sprintf(path, "%s\\%s%04d.wmv", static_cast<MT_CTSTR>(mFilePath), static_cast<MT_CTSTR>(mFileName), mIndex);
                    break;
                case FMT_BMP:
                    sprintf(path, "%s\\%s%04d-00000.bmp", static_cast<MT_CTSTR>(mFilePath), static_cast<MT_CTSTR>(mFileName), mIndex);
                    break;
                case FMT_TGA:
                    sprintf(path, "%s\\%s%04d-00000.tga", static_cast<MT_CTSTR>(mFilePath), static_cast<MT_CTSTR>(mFileName), mIndex);
                    break;
                case FMT_JPG:
                    sprintf(path, "%s\\%s%04d-00000.jpg", static_cast<MT_CTSTR>(mFilePath), static_cast<MT_CTSTR>(mFileName), mIndex);
                    break;
            }
            if (!MtFile::isExist(path)) {
                break;
            }
            mIndex++;
        }
        sMain::getInstance()->setFrameWait(true);
        sMain::getInstance()->setPause(true);
        mpTempBuf = static_cast<u16*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(mDstSize.w * 8, 16));
        mpScanLine = static_cast<u32*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(mDstSize.h, 16));
        if (mpTempBuf == nullptr || mpScanLine == nullptr) {
            return false;
        }
        memset(mpScanLine, 0, mDstSize.h / 4);
        if (mUseTempFile) {
            MT_CHAR path[1024];
            sprintf(path, "%s\\acctemp.bin", sResource::getInstance()->getResourcePath());
            mpFile = new (16u) MtFile(path, MtFile::MODE_READ_WRITE);
            mpAccBuf = nullptr;
            mpAccStream = new (16u) MtFileStream(*mpFile);
        } else {
            mpAccBuf = static_cast<u16*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(mDstSize.w * mDstSize.h * 8, 16));
            if (mpAccBuf != nullptr) {
                mpAccStream = new (16u) MtMemoryStream(mpAccBuf, mDstSize.w * mDstSize.h * 8, 3);
            } else {
                mpAccStream = nullptr;
            }
        }
        switch (mFormat) {
            case FMT_AVI:
            case FMT_WMV:
            case FMT_JPG:
                return false;
        }
        mMipLODBias = sRender::getInstance()->getMipLODBias();
        f32 mbias = 0.0f;
        switch (mScaling) {
            case SCALE_DEFAULT:
                if (mAntiAliasing != 0) {
                    mbias = -1.0f;
                }
                break;
            case SCALE_EXPANSION2:
                if (mAntiAliasing != 0) {
                    mbias = -2.0f;
                } else {
                    mbias = -1.0f;
                }
                break;
            case SCALE_EXPANSION4:
                if (mAntiAliasing != 0) {
                    mbias = -3.0f;
                } else {
                    mbias = -2.0f;
                }
                break;
            case SCALE_EXPANSION8:
                if (mAntiAliasing != 0) {
                    mbias = -4.0f;
                } else {
                    mbias = -3.0f;
                }
                break;
            case SCALE_EXPANSION16:
                if (mAntiAliasing != 0) {
                    mbias = -5.0f;
                } else {
                    mbias = -4.0f;
                }
                break;
        }
        sRender::getInstance()->setMipLODBias(mbias);
        return true;
}

bool sCapture::end() {
    mCapture = false;
    sMain::getInstance()->setFrameWait(mFrameWait);
    
    MT_CHAR* t1 = reinterpret_cast<MT_CHAR*>(sCamera::getInstance());
    // workaround
    *reinterpret_cast<f32*>(t1 + 0x1c) = 0.0f;
    *reinterpret_cast<f32*>(t1 + 0x20) = 0.0f;
    *reinterpret_cast<f32*>(t1 + 0x14) = 0.0f;
    *reinterpret_cast<f32*>(t1 + 0x18) = 0.0f;
    *reinterpret_cast<MtColor*>(t1 + 0xd54) = mMemBGColor;
    
    sMain* t2 = sMain::getInstance();
    // workaround
    *reinterpret_cast<bool*>(reinterpret_cast<MT_CHAR*>(t2) + 0x5c) = mFramePause;
    sRender* t3 = sRender::getInstance();
    t3->mMipLODBias = mMipLODBias;
    
    if (mpAccBuf)
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mpAccBuf);
    if (mpTempBuf)
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mpTempBuf);
    if (mpScanLine)
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mpScanLine);
    mpScanLine = nullptr;
    mpAccBuf = nullptr;
    mpTempBuf = nullptr;
    
    if (mpAccStream) {
        delete mpAccStream;
        mpAccStream = nullptr;
    }
    if (mpFile) {
        MT_CHAR path[1024];
        // workaround
        strcpy(path, reinterpret_cast<const MT_CHAR*>(mpFile) + 0x18);
        delete mpFile;
        MtFile::remove(path);
        mpFile = nullptr;
    }
    return true;
}

u32 sCapture::getAlphaType() {
    return mAlpha;
}

inline sCapture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCapture::MyDTI sCapture::DTI("sCapture", &::cSystem::DTI, 216ul, 0u, 0u);

sCapture* sCapture::mpInstance;

MtObject* sCapture::MyDTI::newInstance() const {
    return new (16u) sCapture;
}

