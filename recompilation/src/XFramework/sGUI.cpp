// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sGUI.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cDraw.h"
#include "cGUIMessageAnalyzer.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rGUI.h"
#include "rGUIFont.h"
#include "rGUIIconInfo.h"
#include "sRender.h"
#include "uGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sGUI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUI::MyDTI sGUI::DTI("sGUI", &::cSystem::DTI, 400ul, 0u, 0u);

sGUI* sGUI::mpInstance;

MtObject* sGUI::MyDTI::newInstance() const {
    return new (16u) sGUI(4096u, 1024u, 16384u);
}

sGUI::~sGUI() {
    {
        nGUI::CLASS_INFO* pWork = mpObjectClassInfo;
        while (pWork->dtiId != 0) {
            memFree(const_cast<nGUI::PROP_SETTER*>(pWork->pPropSetter));
            pWork++;
        }
        memFree(mpObjectClassInfo);
        mpObjectClassInfo = nullptr;
    }
    {
        nGUI::CLASS_INFO* pWork = mpInstanceClassInfo;
        while (pWork->dtiId != 0) {
            memFree(const_cast<nGUI::PROP_SETTER*>(pWork->pPropSetter));
            pWork++;
        }
        memFree(mpInstanceClassInfo);
        mpInstanceClassInfo = nullptr;
    }
    if (mpAlphaMap != nullptr) {
        mpAlphaMap->release();
        mpAlphaMap = nullptr;
    }
    for (u32 i = 0; i < FONT_NUM; i++) {
        if (mpFontArray[i] != nullptr) {
            mpFontArray[i]->release();
            mpFontArray[i] = nullptr;
        }
    }
    if (mpRubyFont != nullptr) {
        mpRubyFont->release();
        mpRubyFont = nullptr;
    }
    if (mpIconFont != nullptr) {
        mpIconFont->release();
        mpIconFont = nullptr;
    }
    if (mpFontFilterResource != nullptr) {
        mpFontFilterResource->release();
        mpFontFilterResource = nullptr;
    }
    for (u32 i = 0; i < 3; i++) {
        if (mpVertexBuffer[i] != nullptr) {
            mpVertexBuffer[i]->release();
            mpVertexBuffer[i] = nullptr;
        }
        if (mpIndexBuffer[i] != nullptr) {
            mpIndexBuffer[i]->release();
            mpIndexBuffer[i] = nullptr;
        }
    }
    if (mpTempMTagBuffer != nullptr) {
        memFree(mpTempMTagBuffer);
        mpTempMTagBuffer = nullptr;
    }
    if (mpEmptyTempMTagBuffer != nullptr) {
        memFree(mpEmptyTempMTagBuffer);
        mpEmptyTempMTagBuffer = nullptr;
    }
    if (mpIconInfo != nullptr) {
        memFree(mpIconInfo);
        mpIconInfo = nullptr;
    }
    if (mpIconNameBuffer != nullptr) {
        memFree(mpIconNameBuffer);
        mpIconNameBuffer = nullptr;
    }
    mpInstance = nullptr;
}

void sGUI::reset() {
}

void sGUI::setup() {
}

void sGUI::begin() {
    mBufferIndex = (mBufferIndex + 1) % 3;
    mBufferIndexBit = 1 << mBufferIndex;
    mpVertexBufferTop = mpVertexBuffer[mBufferIndex]->map(nDraw::MAP_WRITE);
    mpIndexBufferTop = mpIndexBuffer[mBufferIndex]->map(nDraw::MAP_WRITE);
    if (sRender::getInstance()->mIsDeviceReset) {
        nGUI::BufferObject* pObj = &mVertexBufferObject;
        while (pObj != nullptr) {
            pObj->update = mBufferBit;
            pObj = pObj->pNext;
        }
        mpVertexBuffer[mBufferIndex]->mDirty = false;
        pObj = &mIndexBufferObject;
        while (pObj != nullptr) {
            pObj->update = mBufferBit;
            pObj = pObj->pNext;
        }
        mpIndexBuffer[mBufferIndex]->mDirty = false;
    }
    if (mAttr & ATTR_BUFFER_COMPACTION) {
        {
            nGUI::BufferObject* pObj = &mVertexBufferObject;
            nGUI::BufferObject* pNext = pObj->pNext;
            while (pNext != nullptr) {
                nGUI::BufferObject* pPrev = pObj;
                pObj = pNext;
                if (pPrev->blank && !pObj->commandCache) {
                    pPrev->blank = 0;
                    pObj->blank = 1;
                    pObj->pos = pPrev->pos + pPrev->size;
                    pObj->update = mBufferBit;
                }
                pNext = pObj->pNext;
            }
        }
        {
            nGUI::BufferObject* pObj = &mIndexBufferObject;
            nGUI::BufferObject* pNext = pObj->pNext;
            while (pNext != nullptr) {
                nGUI::BufferObject* pPrev = pObj;
                pObj = pNext;
                if (pPrev->blank && !pObj->commandCache) {
                    pPrev->blank = 0;
                    pObj->blank = 1;
                    pObj->pos = pPrev->pos + pPrev->size;
                    pObj->update = mBufferBit;
                }
                pNext = pObj->pNext;
            }
        }
        mAttr &= ~ATTR_BUFFER_COMPACTION;
    }
}

void sGUI::move() {
}

void sGUI::end() {
    mpVertexBuffer[mBufferIndex]->nDraw::VertexBuffer::unmap();
    mpIndexBuffer[mBufferIndex]->nDraw::IndexBuffer::unmap();
}

MtUI* sGUI::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sGUI::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnableGUIPlacementNew", &mIsEnableGUIPlacementNew, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Language", reinterpret_cast<MT_MFUNC>(&::sGUI::getLanguageId), reinterpret_cast<MT_MFUNC>(&::sGUI::setLanguageIdForProperty), 160u, reinterpret_cast<MT_MFUNC>(&::sGUI::getLanguageSettingNum), reinterpret_cast<MT_MFUNC>(&::sGUI::setLanguageSettingNum));
    s << MtProperty(static_cast<MtObject*>(this), "mWrapPointList", static_cast<MtObject*>(&mWrapPointList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "FontSlot", "resource", reinterpret_cast<MT_MFUNC>(&::sGUI::getFont), reinterpret_cast<MT_MFUNC>(&::sGUI::setFont), 32u, reinterpret_cast<MT_MFUNC>(&::sGUI::getFontCount), reinterpret_cast<MT_MFUNC>(&::sGUI::setFontCount));
    s << MtProperty(static_cast<MtObject*>(this), "IconFont", "resource", reinterpret_cast<MT_MFUNC>(&::sGUI::getIconFont), reinterpret_cast<MT_MFUNC>(&::sGUI::setIconFont), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseSystemFont", reinterpret_cast<MT_MFUNC>(&::sGUI::isUseSystemFont), reinterpret_cast<MT_MFUNC>(&::sGUI::setUseSystemFont), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "RubyFont", "resource", reinterpret_cast<MT_MFUNC>(&::sGUI::getRubyFont), reinterpret_cast<MT_MFUNC>(&::sGUI::setRubyFont), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "RubyLineSpace", reinterpret_cast<MT_MFUNC>(&::sGUI::getRubyLineSpace), reinterpret_cast<MT_MFUNC>(&::sGUI::setRubyLineSpace), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RubyRatio", reinterpret_cast<MT_MFUNC>(&::sGUI::getRubyRatio), reinterpret_cast<MT_MFUNC>(&::sGUI::setRubyRatio), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "EnableRubySpace", &mEnableRubySpace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFontFilterResource", "resource", static_cast<void*>(&mpFontFilterResource), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseIconFontFilter", reinterpret_cast<MT_MFUNC>(&::sGUI::isUseIconFontFilter), reinterpret_cast<MT_MFUNC>(&::sGUI::setUseIconFontFilter), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "TempMTagOffset", reinterpret_cast<MT_MFUNC>(&::sGUI::getTempMTagOffset), reinterpret_cast<MT_MFUNC>(&::sGUI::setTempMTagOffset), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "TempMTagBufferCount", reinterpret_cast<MT_MFUNC>(&::sGUI::getTempMTagBufferCount), reinterpret_cast<MT_MFUNC>(&::sGUI::setTempMTagBufferCount), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "UseTempMTagCount", reinterpret_cast<MT_MFUNC>(&::sGUI::getUseTempMTagCount), reinterpret_cast<MT_MFUNC>(&::sGUI::setUseTempMTagCount), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Compaction", static_cast<MT_MFUNC>(&::sGUI::requestBufferCompaction), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VBSize", &mVertexBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VBBlankSize", &mVertexBufferBlankSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IBSize", &mIndexBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IBBlankSize", &mIndexBufferBlankSize, 3u, 0u);
}

static auto ddon_emit_0x01b9fc40 __attribute__((used)) = &sGUI::getLanguageId;

static auto ddon_emit_0x01b9fc50 __attribute__((used)) = &sGUI::setLanguageIdForProperty;

static auto ddon_emit_0x01b9fc60 __attribute__((used)) = &sGUI::getLanguageSettingNum;

void sGUI::setLanguageSettingNum(u32 v) {
}

rGUIFont* sGUI::getFont(u32 slot) {
    if (slot <= 7u) {
        return mpFontArray[slot];
    } else {
        return nullptr;
    }
}

void sGUI::setFont(rGUIFont* pFont, u32 slot) {
    if (slot <= 7u) {
        if (mpFontArray[slot] != nullptr) {
            mpFontArray[slot]->cResource::release();
            mpFontArray[slot] = nullptr;
        }
        mpFontArray[slot] = pFont;
        if (pFont != nullptr) {
            pFont->addRef();
        }
    }
}

static auto ddon_emit_0x01b9fc80 __attribute__((used)) = &sGUI::getFontCount;

void sGUI::setFontCount(s32 slot) {
}

static auto ddon_emit_0x01b9fca0 __attribute__((used)) = &sGUI::getIconFont;

void sGUI::setIconFont(rGUIFont* pResource) {
    if (mpIconFont != nullptr) {
        mpIconFont->release();
        mpIconFont = nullptr;
    }
    mpIconFont = pResource;
    if (pResource == nullptr) {
        return;
    }
    pResource->addRef();
}

bool sGUI::isUseSystemFont() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 32)) & 2) >> 1);
}

void sGUI::setUseSystemFont(bool v) {
    if (((mAttr & ATTR_USE_SYSTEMFONT) != 0) != v) {
        if (v) {
            mAttr |= ATTR_USE_SYSTEMFONT;
        } else {
            mAttr &= ~ATTR_USE_SYSTEMFONT;
        }
    }
}

static auto ddon_emit_0x01b9fcc0 __attribute__((used)) = &sGUI::getRubyFont;

void sGUI::setRubyFont(rGUIFont* pResource) {
    if (mpRubyFont != nullptr) {
        mpRubyFont->release();
        mpRubyFont = nullptr;
    }
    mpRubyFont = pResource;
    if (pResource == nullptr) {
        return;
    }
    pResource->addRef();
}

static auto ddon_emit_0x01b9fcd0 __attribute__((used)) = &sGUI::getRubyLineSpace;

static auto ddon_emit_0x01b9fce0 __attribute__((used)) = &sGUI::setRubyLineSpace;

static auto ddon_emit_0x01b9fcf0 __attribute__((used)) = &sGUI::getRubyRatio;

static auto ddon_emit_0x01b9fd00 __attribute__((used)) = &sGUI::setRubyRatio;

static auto ddon_emit_0x01b9fd20 __attribute__((used)) = &sGUI::setUseIconFontFilter;

static auto ddon_emit_0x01b9fd40 __attribute__((used)) = &sGUI::getTempMTagOffset;

void sGUI::setTempMTagOffset(u32 v) {
}

static auto ddon_emit_0x01b9fd60 __attribute__((used)) = &sGUI::getTempMTagBufferCount;

void sGUI::setTempMTagBufferCount(u32 count) {
}

u32 sGUI::getUseTempMTagCount() {
    return mTempMTagBufferCount - mTempMTagOffset;
}

void sGUI::setUseTempMTagCount(u32 count) {
}

static auto ddon_emit_0x01b9fd90 __attribute__((used)) = &sGUI::requestBufferCompaction;

void sGUI::createMenu(MtPropertyList& s) {
}

void sGUI::draw(cDraw* pDraw) {
}

u32 sGUI::getPlatform() const {
    return 6;
}

void sGUI::getPlatformFilePath(MT_STR outPath, MT_CTSTR inPath) {
    static MT_CTSTR platformName[7] = { "", "win", "ps3", "360", "wii", "one", "ps4" };
    MT_CHAR cmd[1024];
    strcpy(cmd, inPath);
    if (outPath != inPath) {
        strcpy(outPath, inPath);
    }
    MT_CHAR tokenChar[5] = "\\_-.";
    MT_STR token = strtok(cmd, tokenChar);
    while (token != nullptr) {
        if (static_cast<u32>(strlen(token)) == 3) {
            for (u32 i = 1; i < 7; ++i) {
                if (strcmp(token, platformName[i]) == 0) {
                    uintptr pos = token - cmd;
                    MT_CTSTR name = platformName[6];
                    for (u32 j = 0; j < 3; ++j) {
                        outPath[pos + j] = name[j];
                    }
                    break;
                }
            }
        }
        token = strtok(nullptr, tokenChar);
    }
}

const nGUI::PROP_SETTER* sGUI::getPropSetter(const nGUI::CLASS_INFO* pInfo, MT_CTSTR name) const {
    const nGUI::PROP_SETTER* pSetter = pInfo->pPropSetter;
    for (u32 i = 0; i < pInfo->setterNum; i++, pSetter++) {
        if (strcmp(pSetter->name, name) == 0) {
            return pSetter;
        }
    }
    return nullptr;
}

void sGUI::createAlphaMap() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpAlphaMap != nullptr) {
        mpAlphaMap->addRef();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        u64 t0 = (sRender::mpInstance)->mScreenSize.wh;
        mpAlphaMap = new (16u) nDraw::Texture(static_cast<unsigned int>(t0), static_cast<u32>(t0 >> 32), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sGUI::releaseAlphaMap() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpAlphaMap != nullptr) {
        s32 t0 = mpAlphaMap->mRefCount;
        mpAlphaMap->release();
        if (t0 <= 1) {
            mpAlphaMap = nullptr;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sGUI::getLanguageFilePath(MT_STR outPath, MT_CTSTR inPath, nGUI::LANGUAGE_SETTING setting) {
    MT_CHAR cmd[1024];
    strcpy(cmd, inPath);
    if (outPath != inPath) {
        strcpy(outPath, inPath);
    }
    MT_CHAR tokenChar[15] = "\\_-.0123456789";
    MT_STR token = strtok(cmd, tokenChar);
    while (token != nullptr) {
        if (static_cast<u32>(strlen(token)) == 3) {
            for (u32 i = 0; i < nGUI::LANGUAGE_NUM; ++i) {
                if (strcmp(token, nGUI::Language::getLanguageShortName(static_cast<nGUI::LANGUAGE>(i))) == 0) {
                    MT_CTSTR lan = nGUI::Language::getLanguageShortName(mLanguageId[setting]);
                    if (lan != nullptr) {
                        uintptr pos = token - cmd;
                        for (u32 j = 0; j < 3; ++j) {
                            outPath[pos + j] = lan[j];
                        }
                        break;
                    }
                }
            }
        }
        token = strtok(nullptr, tokenChar);
    }
}

void sGUI::updateDynamicFont() {
    if (mpLayoutingFont == nullptr) {
        return;
    }
    if (!mpLayoutingFont->executeLayoutChar()) {
        return;
    }
    rGUIFont* pNext = mpLayoutingFont->mpLayoutNext;
    mpLayoutingFont->mpLayoutNext = nullptr;
    mpLayoutingFont = pNext;
}

cGUIFontFilter* sGUI::getFontFilter(u32 id) {
    if (mpFontFilterResource != nullptr) {
        return mpFontFilterResource->getFontFilterFromId(id);
    } else {
        return nullptr;
    }
}

nGUI::MTAG* sGUI::allocTempMTag(u32 type) {
    nGUI::MTAG* pMTag = nullptr;
    lock();
    if (mTempMTagOffset > 0) {
        pMTag = mpEmptyTempMTagBuffer[--mTempMTagOffset];
    }
    unlock();
    if (pMTag != nullptr) {
        memset(pMTag, 0, sizeof(nGUI::MTAG));
        pMTag->type = type;
    } else {
        callbackAllocMTagError();
    }
    return pMTag;
}

nGUI::MTAG* sGUI::allocTempMTagArray(u32 count) {
    lock();
    if (mTempMTagOffset < count) {
        unlock();
        callbackAllocMTagError();
        return nullptr;
    }
    nGUI::MTAG* pMTag = nullptr;
    nGUI::MTAG* pMTagTemp = nullptr;
    for (u32 i = 0; i < count; i++) {
        if (i == 0) {
            pMTagTemp = mpEmptyTempMTagBuffer[--mTempMTagOffset];
            pMTag = pMTagTemp;
        } else {
            pMTagTemp->pNext = mpEmptyTempMTagBuffer[--mTempMTagOffset];
            pMTagTemp = pMTagTemp->pNext;
        }
        memset(pMTagTemp, 0, sizeof(nGUI::MTAG));
    }
    unlock();
    return pMTag;
}

void sGUI::freeTempMTag(nGUI::MTAG* pMTag) {
    if (pMTag == nullptr) {
        return;
    }
    if (pMTag->type == 22) {
        freeMTagExtendData(pMTag->extend.pData);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        bool t0 = mThreadSafe;
        u32 t1 = mTempMTagOffset;
        mTempMTagOffset = t1 + 1u;
        mpEmptyTempMTagBuffer[t1] = pMTag;
        if (t0 || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        u32 t1 = mTempMTagOffset;
        mTempMTagOffset = t1 + 1u;
        mpEmptyTempMTagBuffer[t1] = pMTag;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sGUI::freeMTagExtendData(void* pt) {
    memFree(pt);
}

void sGUI::freeMTAGList(nGUI::MTAG* & pMTag) {
    if ((pMTag) != nullptr) {
        for (nGUI::MTAG* v0_4 = pMTag;;) {
            nGUI::MTAG* t0 = v0_4->pNext;
            freeTempMTag(v0_4);
            pMTag = t0;
            if ((pMTag) != nullptr) {
                v0_4 = t0;
            } else {
                break;
            }
        }
    }
    pMTag = nullptr;
}

bool sGUI::callbackInvalidCharacter(cGUIMessageAnalyzer* pAnalyzer, rGUIFont* pFont, u32 code) {
    return false;
}

void sGUI::analyzeTagExtend(cGUIMessageAnalyzer* pAnalyzer, u32 tag, MT_CTSTR pParam, bool end, uGUI* pUnit) {
}

u32 sGUI::analyzeTagIcon(MT_CTSTR pParam, nGUI::ICON_INFO* pIconInfo) {
    if (pIconInfo != nullptr) {
        while (pIconInfo->iconName != nullptr) {
            if (strcmp(pIconInfo->iconName, pParam) == 0) {
                return pIconInfo->code;
            }
            pIconInfo++;
        }
    }
    return 0xFFFFFFFF;
}

void sGUI::setIconInfo(rGUIIconInfo* pResource) {
    if (mpIconInfo != nullptr) {
        memFree(static_cast<void*>(mpIconInfo));
        mpIconInfo = nullptr;
    }
    if (mpIconNameBuffer != nullptr) {
        memFree(static_cast<void*>(mpIconNameBuffer));
        mpIconNameBuffer = nullptr;
    }
    if (pResource == nullptr) {
        return;
    }
    pResource->createIconInfo(&mpIconInfo, &mpIconNameBuffer, MtMemoryAllocator::getAllocator(sGUI::DTI));
}

bool sGUI::allocVertexBuffer(nGUI::BufferObject& bufferObject, u32 size) {
    lock();
    if (bufferObject.valid) {
        if (bufferObject.size == size) {
            bufferObject.update = mBufferBit;
            unlock();
            return true;
        }
        freeVertexBuffer(bufferObject);
    }
    if (size == 0) {
        unlock();
        return false;
    }
    if (size >= 0xffffff) {
        unlock();
        return false;
    }
    if (mVertexBufferBlankSize < size) {
        bufferObject.valid = 0;
        unlock();
        return false;
    }
    {
        nGUI::BufferObject* pObject = &mVertexBufferObject;
        nGUI::BufferObject* pPrev;
        nGUI::BufferObject* pNext;
        u32 pos = 0;
        bool find = false;
        do {
            pPrev = pObject;
            pNext = pObject->pNext;
            if (pObject->blank) {
                pos = pObject->pos + pObject->size;
                if (pNext != nullptr) {
                    if (pNext->pos - pos >= size) {
                        find = true;
                        break;
                    }
                } else {
                    if (mVertexBufferSize - pos >= size) {
                        find = true;
                        break;
                    }
                }
            }
            pObject = pNext;
        } while (pObject != nullptr);
        if (!find) {
            bufferObject.valid = 0;
            unlock();
            return false;
        }
        bufferObject.pos = pos;
        bufferObject.size = size;
        bufferObject.update = mBufferBit;
        bufferObject.commandCache = 0;
        bufferObject.valid = 1;
        pos += size;
        if (pNext != nullptr ? pNext->pos == pos : mVertexBufferSize == pos) {
            bufferObject.blank = 0;
        } else {
            bufferObject.blank = 1;
        }
        pPrev->blank = 0;
        bufferObject.pBack = pPrev;
        bufferObject.pNext = pPrev->pNext;
        pPrev->pNext = &bufferObject;
        if (bufferObject.pNext != nullptr) {
            bufferObject.pNext->pBack = &bufferObject;
        }
        mVertexBufferBlankSize -= size;
        unlock();
        return true;
    }
}

void sGUI::freeVertexBuffer(nGUI::BufferObject& bufferObject) {
    if ((bufferObject.valid & 1u) == 0) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    bufferObject.valid = 0;
    bufferObject.pBack->blank = 1;
    bufferObject.pBack->pNext = bufferObject.pNext;
    if (bufferObject.pNext != nullptr) {
        bufferObject.pNext->pBack = bufferObject.pBack;
    }
    mVertexBufferBlankSize = mVertexBufferBlankSize + bufferObject.size;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUI::allocIndexBuffer(nGUI::BufferObject& bufferObject, u32 size) {
    lock();
    if (bufferObject.valid) {
        if (bufferObject.size == size) {
            bufferObject.update = mBufferBit;
            unlock();
            return true;
        }
        freeIndexBuffer(bufferObject);
    }
    if (size == 0) {
        unlock();
        return false;
    }
    if (size >= 0xffffff) {
        unlock();
        return false;
    }
    if (mIndexBufferBlankSize < size) {
        bufferObject.valid = 0;
        unlock();
        return false;
    }
    {
        nGUI::BufferObject* pObject = &mIndexBufferObject;
        nGUI::BufferObject* pPrev;
        nGUI::BufferObject* pNext;
        u32 pos = 0;
        bool find = false;
        do {
            pPrev = pObject;
            pNext = pObject->pNext;
            if (pObject->blank) {
                pos = pObject->pos + pObject->size;
                if (pNext != nullptr) {
                    if (pNext->pos - pos >= size) {
                        find = true;
                        break;
                    }
                } else {
                    if (mIndexBufferSize - pos >= size) {
                        find = true;
                        break;
                    }
                }
            }
            pObject = pNext;
        } while (pObject != nullptr);
        if (!find) {
            bufferObject.valid = 0;
            unlock();
            return false;
        }
        bufferObject.pos = pos;
        bufferObject.size = size;
        bufferObject.update = mBufferBit;
        bufferObject.commandCache = 0;
        bufferObject.valid = 1;
        pos += size;
        if (pNext != nullptr ? pNext->pos == pos : mIndexBufferSize == pos) {
            bufferObject.blank = 0;
        } else {
            bufferObject.blank = 1;
        }
        pPrev->blank = 0;
        bufferObject.pBack = pPrev;
        bufferObject.pNext = pPrev->pNext;
        pPrev->pNext = &bufferObject;
        if (bufferObject.pNext != nullptr) {
            bufferObject.pNext->pBack = &bufferObject;
        }
        mIndexBufferBlankSize -= size;
        unlock();
        return true;
    }
}

void sGUI::freeIndexBuffer(nGUI::BufferObject& bufferObject) {
    if ((bufferObject.valid & 1u) == 0) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    bufferObject.valid = 0;
    bufferObject.pBack->blank = 1;
    bufferObject.pBack->pNext = bufferObject.pNext;
    if (bufferObject.pNext != nullptr) {
        bufferObject.pNext->pBack = bufferObject.pBack;
    }
    mIndexBufferBlankSize = mIndexBufferBlankSize + bufferObject.size;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sGUI::getClassNum(const MtDTI* pDti) {
    u32 num = 0;
    for (const MtDTI* pChild = pDti->mpChild; pChild != nullptr; pChild = pChild->mpNext) {
        if ((pChild->mAttr & MtDTI::ATTR_ABSTRACT) == 0) {
            num++;
        }
        num += getClassNum(pChild);
    }
    return num;
}

void sGUI::buildClassInfo(const MtDTI* pDti, nGUI::CLASS_INFO* pInfo, u32& index) {
    for (MtDTI* v0_3 = pDti->mpChild;;) {
        if (v0_3 == nullptr) {
            break;
        } else {
            if ((v0_3->mAttr & 1u) == 0) {
                u32 t0 = index;
                index = t0 + 1u;
                createClassInfo(v0_3, pInfo[t0]);
            }
        }
        buildClassInfo(v0_3, pInfo, index);
        v0_3 = v0_3->mpNext;
    }
}

void sGUI::createClassInfo(const MtDTI* pDti, nGUI::CLASS_INFO& info) {
    info.dtiId = pDti->getID();
    info.setterNum = 0;
    info.pPropSetter = nullptr;
    MtObject* pObject = pDti->newInstance();
    if (pObject == nullptr) {
        return;
    }
    MtPropertyList s;
    pObject->createProperty(s);
    MtProperty* pTop = s[0];
    for (MtProperty* pProperty = pTop; pProperty != nullptr; pProperty = pProperty->mpNext) {
        switch (pProperty->getType()) {
        case MtProperty::TYPE_GROUP:
        case MtProperty::TYPE_PAGE_BEGIN:
        case MtProperty::TYPE_PAGE_END:
        case MtProperty::TYPE_GROUP_END:
            continue;
        default:
            break;
        }
        if ((pProperty->getAttr() & (MtProperty::ATTR_READONLY | MtProperty::ATTR_DEVELOP)) != 0) {
            continue;
        }
        info.setterNum++;
    }
    if (info.setterNum != 0) {
        nGUI::PROP_SETTER* pSetter = static_cast<nGUI::PROP_SETTER*>(memAlloc(sizeof(nGUI::PROP_SETTER) * info.setterNum));
        info.pPropSetter = pSetter;
        if (pSetter == nullptr) {
            info.setterNum = 0;
        } else {
            for (MtProperty* pProperty = pTop; pProperty != nullptr; pProperty = pProperty->mpNext) {
                switch (pProperty->getType()) {
                case MtProperty::TYPE_GROUP:
                case MtProperty::TYPE_PAGE_BEGIN:
                case MtProperty::TYPE_PAGE_END:
                case MtProperty::TYPE_GROUP_END:
                    continue;
                default:
                    break;
                }
                if ((pProperty->getAttr() & (MtProperty::ATTR_READONLY | MtProperty::ATTR_DEVELOP)) != 0) {
                    continue;
                }
                pSetter->type = pProperty->getType();
                pSetter->name = pProperty->mName;
                pSetter->func = nullptr;
                if (pProperty->getType() == MtProperty::TYPE_EVENT || pProperty->getType() == MtProperty::TYPE_EVENT32) {
                    pSetter->func = pProperty->mpGetter;
                    pSetter->callNo = pProperty->getCount();
                } else {
                    pSetter->func = pProperty->mpSetter;
                }
                ++pSetter;
            }
        }
    }
    delete pObject;
}

const nGUI::CLASS_INFO* sGUI::getClassInfo(const nGUI::CLASS_INFO* pInfo, const u32 dtiId) const {
    while (pInfo->dtiId != 0) {
        if (pInfo->dtiId == dtiId) {
            return pInfo;
        }
        pInfo++;
    }
    return nullptr;
}

nGUI::WrapPoint* sGUI::getWrapPointByUnicode(u32 unicode) const {
    s32 index = getWrapPointIndexByUnicode(unicode);
    if (0 <= index && index < mWrapPointList.length()) {
        return static_cast<nGUI::WrapPoint*>(mWrapPointList[index]);
    }
    return nullptr;
}

const MtDTI& sGUI::getDTI() const {
    return sGUI::DTI;
}

void* sGUI::memAlloc(u32 size) {
    return sGUI::getAllocator()->memAlloc(size, 16u);
}

void sGUI::memFree(void* p_addr) {
    sGUI::getAllocator()->memFree(p_addr);
}

inline s32 sGUI::getWrapPointIndexByUnicode(u32 unicode) const {
    for (u32 i = 0; i < mWrapPointList.length(); i++) {
        if (static_cast<nGUI::WrapPoint*>(mWrapPointList[i])->mUnicode == unicode) {
            return i;
        }
    }
    return -1;
}

