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
#include "cGUIFontFilter.h"
#include "cGUIInstance.h"
#include "cGUIMessageAnalyzer.h"
#include "cGUIObject.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "rGUIFont.h"
#include "rGUIIconInfo.h"
#include "sRender.h"
#include "uGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sGUI::getDTI() const {
    return sGUI::DTI;
}

sGUI::sGUI(u32 tempMTagCount, u32 polygonCount, u32 indexBuffer) {
    DDON_STUB("sGUI::sGUI")
    /* stub */
}

__attribute__((noinline)) sGUI::~sGUI() {
    DDON_STUB("sGUI::~sGUI")
    /* stub */
}

__attribute__((weak)) void sGUI::reset() {
}

__attribute__((weak)) void sGUI::setup() {
}

__attribute__((weak)) void sGUI::begin() {
    DDON_STUB("sGUI::begin")
    /* stub */
}

__attribute__((weak)) void sGUI::move() {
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
    s << MtProperty(static_cast<MtObject*>(this), "Compaction", static_cast<MT_MFUNC>(&::sGUI::requestBufferCompaction), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "VBSize", &mVertexBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VBBlankSize", &mVertexBufferBlankSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IBSize", &mIndexBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IBBlankSize", &mIndexBufferBlankSize, 3u, 0u);
}

__attribute__((weak)) void sGUI::createMenu(MtPropertyList& s) {
}

__attribute__((weak)) void sGUI::draw(cDraw* pDraw) {
}

u32 sGUI::getPlatform() const {
    return 6;
}

__attribute__((weak)) void sGUI::getPlatformFilePath(MT_STR outPath, MT_CTSTR inPath) {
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

__attribute__((weak)) const nGUI::PROP_SETTER* sGUI::getPropSetter(const nGUI::CLASS_INFO* pInfo, MT_CTSTR name) const {
        const nGUI::PROP_SETTER* pSetter = pInfo->pPropSetter;
        for (u32 i = 0; i < pInfo->setterNum; i++, pSetter++) {
            if (strcmp(pSetter->name, name) == 0) {
                return pSetter;
            }
        }
        return nullptr;
}

__attribute__((weak)) void sGUI::setUseSystemFont(bool v) {
    if (((mAttr & ATTR_USE_SYSTEMFONT) != 0) != v) {
        if (v) {
            mAttr |= ATTR_USE_SYSTEMFONT;
        } else {
            mAttr &= ~ATTR_USE_SYSTEMFONT;
        }
    }
}

bool sGUI::isUseSystemFont() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 32)) & 2) >> 1);
}

void sGUI::createAlphaMap() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sGUI::setLanguageSettingNum(u32 v) {
}

static auto ddon_emit_0x01b9fc60 __attribute__((used)) = &sGUI::getLanguageSettingNum;

static auto ddon_emit_0x01b9fc40 __attribute__((used)) = &sGUI::getLanguageId;

static auto ddon_emit_0x01b9fc50 __attribute__((used)) = &sGUI::setLanguageIdForProperty;

__attribute__((weak)) void sGUI::getLanguageFilePath(MT_STR outPath, MT_CTSTR inPath, nGUI::LANGUAGE_SETTING setting) {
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

__attribute__((weak)) void sGUI::setFontCount(s32 slot) {
}

static auto ddon_emit_0x01b9fc80 __attribute__((used)) = &sGUI::getFontCount;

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

rGUIFont* sGUI::getFont(u32 slot) {
    if (slot <= 7u) {
        return mpFontArray[slot];
    } else {
        return nullptr;
    }
}

static auto ddon_emit_0x01b9fce0 __attribute__((used)) = &sGUI::setRubyLineSpace;

static auto ddon_emit_0x01b9fcd0 __attribute__((used)) = &sGUI::getRubyLineSpace;

static auto ddon_emit_0x01b9fd00 __attribute__((used)) = &sGUI::setRubyRatio;

static auto ddon_emit_0x01b9fcf0 __attribute__((used)) = &sGUI::getRubyRatio;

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

static auto ddon_emit_0x01b9fcc0 __attribute__((used)) = &sGUI::getRubyFont;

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

__attribute__((weak)) nGUI::MTAG* sGUI::allocTempMTag(u32 type) {
    DDON_STUB("sGUI::allocTempMTag")
    return nullptr;
}

__attribute__((weak)) nGUI::MTAG* sGUI::allocTempMTagArray(u32 count) {
    DDON_STUB("sGUI::allocTempMTagArray")
    return nullptr;
}

__attribute__((weak)) void sGUI::freeTempMTag(nGUI::MTAG* pMTag) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sGUI::setTempMTagOffset(u32 v) {
}

static auto ddon_emit_0x01b9fd40 __attribute__((used)) = &sGUI::getTempMTagOffset;

__attribute__((weak)) void sGUI::setTempMTagBufferCount(u32 count) {
}

static auto ddon_emit_0x01b9fd60 __attribute__((used)) = &sGUI::getTempMTagBufferCount;

__attribute__((weak)) void sGUI::setUseTempMTagCount(u32 count) {
}

u32 sGUI::getUseTempMTagCount() {
    return mTempMTagBufferCount - mTempMTagOffset;
}

bool sGUI::callbackInvalidCharacter(cGUIMessageAnalyzer* pAnalyzer, rGUIFont* pFont, u32 code) {
    return false;
}

__attribute__((weak)) void sGUI::analyzeTagExtend(cGUIMessageAnalyzer* pAnalyzer, u32 tag, MT_CTSTR pParam, bool end, uGUI* pUnit) {
}

u32 sGUI::analyzeTagIcon(MT_CTSTR pParam, nGUI::ICON_INFO* pIconInfo) {
    // Approximate from the ELF
    u32 v1_8;
    if (pIconInfo == nullptr) {
        v1_8 = 0xFFFFFFFF;
    } else {
        nGUI::ICON_INFO* p0_3 = pIconInfo;
        for (MT_CTSTR v0_5 = pIconInfo->iconName;;) {
            if (v0_5 == nullptr) {
                v1_8 = 0xFFFFFFFF;
                break;
            } else {
                if (strcmp(v0_5, pParam) == 0) {
                    v1_8 = p0_3->code;
                    break;
                } else {
                    p0_3 += 1;
                    v0_5 = reinterpret_cast<MT_CTSTR>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p0_3) + 16));
                }
            }
        }
    }
    return v1_8;
}

static auto ddon_emit_0x01b9fd20 __attribute__((used)) = &sGUI::setUseIconFontFilter;

bool sGUI::isUseIconFontFilter() const {
    // Approximate from the ELF
    return static_cast<bool>(mAttr & 1u);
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

static auto ddon_emit_0x01b9fca0 __attribute__((used)) = &sGUI::getIconFont;

static auto ddon_emit_0x01b9fd90 __attribute__((used)) = &sGUI::requestBufferCompaction;

__attribute__((weak)) bool sGUI::allocVertexBuffer(nGUI::BufferObject& bufferObject, u32 size) {
    DDON_STUB("sGUI::allocVertexBuffer")
    return {};
}

void sGUI::freeVertexBuffer(nGUI::BufferObject& bufferObject) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sGUI::allocIndexBuffer(nGUI::BufferObject& bufferObject, u32 size) {
    DDON_STUB("sGUI::allocIndexBuffer")
    return {};
}

void sGUI::freeIndexBuffer(nGUI::BufferObject& bufferObject) {
    // Approximate from the ELF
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

void* sGUI::memAlloc(u32 size) {
    return sGUI::getAllocator()->memAlloc(size, 16u);
}

void sGUI::memFree(void* p_addr) {
    sGUI::getAllocator()->memFree(p_addr);
}

void sGUI::buildClassInfo(const MtDTI* pDti, nGUI::CLASS_INFO* pInfo, u32& index) {
    // Approximate from the ELF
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

__attribute__((weak)) u32 sGUI::getClassNum(const MtDTI* pDti) {
        u32 num = 0;
        for (const MtDTI* pChild = pDti->mpChild; pChild != nullptr; pChild = pChild->mpNext) {
            if ((pChild->mAttr & MtDTI::ATTR_ABSTRACT) == 0) {
                num++;
            }
            num += getClassNum(pChild);
        }
        return num;
}

__attribute__((weak)) void sGUI::createClassInfo(const MtDTI* pDti, nGUI::CLASS_INFO& info) {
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

__attribute__((weak)) const nGUI::CLASS_INFO* sGUI::getClassInfo(const nGUI::CLASS_INFO* pInfo, const u32 dtiId) const {
        while (pInfo->dtiId != 0) {
            if (pInfo->dtiId == dtiId) {
                return pInfo;
            }
            pInfo++;
        }
        return nullptr;
}

__attribute__((weak)) nGUI::WrapPoint* sGUI::getWrapPointByUnicode(u32 unicode) const {
    DDON_STUB("sGUI::getWrapPointByUnicode")
    return nullptr;
}

inline sGUI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUI::MyDTI sGUI::DTI("sGUI", &::cSystem::DTI, 400ul, 0u, 0u);

sGUI* sGUI::mpInstance;

__attribute__((weak)) MtObject* sGUI::MyDTI::newInstance() const {
    DDON_STUB("sGUI::MyDTI::newInstance")
    return nullptr;
}

