// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sResource.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtFilePath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "cSystem.h"
#include "rArchive.h"
#include "../ZLIB/1.2.8/zlib.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void ZLibFree(void* opaque, void* ptr);
using u32 = unsigned int;
void* ZLibAlloc(void* opaque, u32 items, u32 size);

const MtDTI& rIniLocal::getDTI() const {
    return rIniLocal::DTI;
}

__attribute__((noinline)) rIniLocal::~rIniLocal() {
    DDON_STUB("rIniLocal::~rIniLocal")
    /* stub */
}

MT_CTSTR rIniLocal::getExt() const {
    return "ini";
}

__attribute__((weak)) bool rIniLocal::load(MtStream& in) {
    DDON_STUB("rIniLocal::load")
    return {};
}

__attribute__((weak)) void rIniLocal::freeWork() {
    DDON_STUB("rIniLocal::freeWork")
    /* stub */
}

__attribute__((weak)) void rIniLocal::addItem(MT_CHAR* pGroupStr, s32 nGroup, MT_CHAR* pKeyStr, s32 nKey, MT_CHAR* pValueStr, s32 nValue) {
    DDON_STUB("rIniLocal::addItem")
    /* stub */
}

__attribute__((weak)) MT_CHAR* rIniLocal::createKey(MT_CHAR* pGroupStr, s32 nGroup, MT_CHAR* pKeyStr, s32 nKey) {
    DDON_STUB("rIniLocal::createKey")
    return nullptr;
}

__attribute__((weak)) MtObject* rIniLocal::MyDTI::newInstance() const {
    DDON_STUB("rIniLocal::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sResource::getDTI() const {
    return sResource::DTI;
}

__attribute__((noinline)) sResource::~sResource() {
    DDON_STUB("sResource::~sResource")
    /* stub */
}

void sResource::reset() {
    // Approximate from the ELF
    unsigned int i3 = 64;
    do {
        setup();
        i3 += 0xFFFFFFFFu;
    } while (i3 != 0);
}

void sResource::setup() {
}

void sResource::move() {
}

void sResource::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAutoUpdate", &mAutoUpdate, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOptimizeEnable", &mOptimizeEnable, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForceHDDCache", &mForceHDDCache, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForceBackGround", &mForceBackGround, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Build Archive", static_cast<MT_MFUNC>(&::sResource::buildArchive), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mBuildComplete", &mBuildComplete, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRootDirectory", &mRootDirectory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceFolder", &mResourceFolder, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNativeFolder", &mNativeFolder, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourcePath", &mResourcePath, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNativePath", &mNativePath, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRemoteConvert", &mRemoteConvert, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTypeInfo", static_cast<MtObject*>(&mTypeInfo[0]), 35u, mTypeInfoNum);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceNum", &mResourceNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRModelDataReaderBufferSizeKB", &mRModelDataReaderBufferSizeKB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRTextureDataReaderBufferSizeKB", &mRTextureDataReaderBufferSizeKB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRGrassDataReaderBufferSizeKB", &mRGrassDataReaderBufferSizeKB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollisionDataReaderBufferSizeKB", &mRCollisionDataReaderBufferSizeKB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRNavigationMeshDataReaderBufferSizeKB", &mRNavigationMeshDataReaderBufferSizeKB, 0u, 0u);
}

__attribute__((weak)) void sResource::buildArchive() {
    DDON_STUB("sResource::buildArchive")
    /* stub */
}

__attribute__((weak)) void sResource::terminateAsync() {
    DDON_STUB("sResource::terminateAsync")
    /* stub */
}

cResource* sResource::create(MT_CTSTR fullpath, const MtDTI* pbase, u32 mode) {
    if (pbase == nullptr) {
        pbase = &::cResource::DTI;
    }
    ResourceInfo* pinfo = createResourceInfo(fullpath);
    if (pinfo == nullptr) {
        return nullptr;
    }
    const MtDTI* pdti = getResourceDTI(pinfo->ext, pinfo->type == ResourceInfo::FT_NATIVE, pbase);
    cResource* pr = nullptr;
    if (pdti != nullptr) {
        pr = getInstance()->create(*pdti, pinfo->path, mode);
    }
    ::MtMemoryAllocator::getAllocator(sResource::DTI)->memFree(pinfo);
    return pr;
}

cResource* sResource::create(const MtDTI& dti, MT_CTSTR path, u32 mode) {
    u64 id = makeID(dti, path);
    lock();
    cResource* pr = findTable(id, 0);
    if (pr != nullptr) {
        if (pr->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr, 0);
        } else {
            pr->mRefCount++;
            unlock();
            return pr;
        }
    }
    unlock();
    if (mode & MODE_NOLOAD) {
        return nullptr;
    }
    if (mForceHDDCache) {
        mode |= MODE_USECACHE;
    }
    if (mode & MODE_PRELOAD) {
        return precreate(dti, path, 0, cResource::QUALITY_NORMAL);
    }
    if (mForceBackGround) {
        mode |= MODE_BACKGROUND;
    }
    if (mode & MODE_BLOCKING) {
        pr = loadBlocking(dti, path, id, mode);
    }
    if (mode & MODE_ASYNC) {
        pr = loadAsync(dti, path, id, mode);
    }
    if (pr == nullptr) {
        return nullptr;
    }
    if (mode & MODE_STREAM) {
        pr->mAttr |= cResource::ATTR_STREAM;
    }
    return pr;
}

cResource* sResource::create(MtStream& in, const MtDTI& dti, MT_CTSTR path, cResource::QUALITY quality) {
    u64 id = makeID(dti, path);
    lock();
    cResource* pr = findTable(id, 0);
    if (pr != nullptr) {
        if (pr->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr, 0);
        } else {
            pr->mRefCount++;
            unlock();
            return pr;
        }
    }
    unlock();
    pr = static_cast<cResource*>(dti.newInstance());
    pr->mID = id;
    pr->mSize = in.getLength();
    pr->mAttr |= cResource::ATTR_ARCHIVE;
    pr->mQuality = quality;
    strncpy(pr->mPath, path, sizeof(pr->mPath));
    lock();
    cResource* pr2 = findTable(id, 0);
    if (pr2 != nullptr) {
        if (pr2->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr2, 0);
        } else {
            pr2->mRefCount++;
            unlock();
            delete pr;
            return pr2;
        }
    }
    registTable(pr, 0);
    unlock();
    if (!load(in, pr)) {
        if (pr != nullptr) {
            pr->release();
        }
        return nullptr;
    }
    pr->mState |= cResource::STATE_USAGE;
    pr->mTag = ::sceAtomicIncrement32(&mTagCount) + 1;
    return pr;
}

cResource* sResource::create(u64 id) {
    lock();
    cResource* pr = findTable(id, 0);
    if (pr != nullptr) {
        if (pr->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr, 0);
        } else {
            pr->mRefCount++;
            unlock();
            return pr;
        }
    }
    unlock();
    return nullptr;
}

cResource* sResource::createNative(cResource* psrc, u32 mode) {
    if (psrc == nullptr || !(psrc->mAttr & 8)) {
        return nullptr;
    }
    const MtDTI* pdti = &psrc->getDTI();
    do {
        pdti = pdti->mpParent;
    } while (pdti != nullptr && (pdti->mAttr & 1));
    if (pdti != nullptr) {
        TypeInfo* pi = nullptr;
        for (u32 i = 0; i < mTypeInfoNum; i++) {
            if (mTypeInfo[i].mpDTI == pdti) {
                pi = &mTypeInfo[i];
                break;
            }
        }
        if (pi != nullptr && (pi->mAttr & 16)) {
            cResource* pdst = create(*pdti, psrc->mPath, mode);
            if (pdst != nullptr) {
                return pdst;
            }
        }
    }
    return nullptr;
}

u64 sResource::makeID(const MtDTI& dti, MT_CTSTR path) {
    return makeID(dti.mID, path);
}

void sResource::setupDecode(MtStream& in) {
    mDecodeWork.pin = &in;
    mDecodeWork.parc = nullptr;
    memset(mDecodeWork.rwork, 0, sizeof(mDecodeWork.rwork));
    mDecodeWork.rcomplete = 0;
    mDecodeWork.cancel = 0;
    mDecodeWork.rnum = 0;
    mDecodeWork.rrequest = 0;
    mDecodeWork.readpt = 0;
    mDecodeWork.writept = 0;
}

cResource* sResource::entryDecode(MT_CTSTR path, const MtDTI& dti, u32 offset, u32 datasize, u32 orgsize, cResource::QUALITY quality) {
    u32 t0 = mDecodeWork.rnum;
    mDecodeWork.rnum = t0 + 1u;
    cResource* t1 = precreate(dti, path, orgsize, quality);
    mDecodeWork.rwork[t0].presource = t1;
    mDecodeWork.rwork[t0].datasize = datasize;
    mDecodeWork.rwork[t0].offset = offset;
    mDecodeWork.rwork[t0].readsize = 0;
    mDecodeWork.rwork[t0].complete = 0;
    mDecodeWork.rwork[t0].loaded = 0;
    mDecodeWork.rwork[t0].orgsize = orgsize;
    return t1;
}

bool sResource::executeDecode(rArchive* parc) {
    bool result = true;
    mDecodeWork.parc = parc;
    mDecodeWork.datasize = parc->getSize();
    // workaround
    mDecodeWork.orgsize = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(parc) + 0x84);
    for (u32 i = 0; i < mDecodeThreadNum; ++i) {
        nWin32Detour::setEvent(mDecodeEvent[i]);
    }
    
    DECODEWORK* pwk = &mpInstance->mDecodeWork;
    u32 readsize = rArchive::DecompressStream::MAX_INBUF;
    pwk->pin->read(pwk->pbuf + pwk->writept % pwk->bufsize, readsize);
    u32 readmax = pwk->pin->getLength();
    for (;;) {
        pwk->pin->readWait();
        sceKernelUsleep(1000u);
    
        pwk->cs.lock();
        pwk->cancel = (parc->mState & cResource::STATE_CANCEL) != 0;
        pwk->writept += readsize;
        u32 start = pwk->rcomplete != 0 ? pwk->rcomplete - 1 : 0;
        for (u32 i = start; i < pwk->rnum; ++i) {
            pwk->readpt = pwk->rwork[i].offset + pwk->rwork[i].readsize;
            if (!pwk->rwork[i].complete) {
                break;
            }
            pwk->rcomplete = i + 1;
            if (pwk->rwork[i].presource->mState & cResource::STATE_FAILED) {
                result = false;
            }
        }
        u32 emptysize = pwk->writept > pwk->readpt ? pwk->writept - pwk->readpt : 0;
        if (pwk->cancel && pwk->rrequest == pwk->rcomplete) {
            result = false;
        }
        bool complete = pwk->rnum == pwk->rcomplete;
        pwk->cs.unlock();
    
        if (!result || complete) {
            break;
        }
        if (pwk->writept >= readmax || emptysize >= pwk->bufsize - 2u * rArchive::DecompressStream::MAX_INBUF) {
            sceKernelUsleep(1000u);
            readsize = 0;
        } else {
            if (pwk->readpt > pwk->writept) {
                u32 skip = (pwk->readpt - pwk->writept) & ~(rArchive::DecompressStream::MAX_INBUF - 1u);
                if (skip != 0) {
                    pwk->pin->seek(skip, MtStream::ORG_CURRENT);
                    pwk->writept += skip;
                }
            }
            readsize = rArchive::DecompressStream::MAX_INBUF;
            pwk->pin->read(pwk->pbuf + pwk->writept % pwk->bufsize, readsize);
        }
    }
    
    for (u32 i = 0; i < mDecodeThreadNum; ++i) {
        nWin32Detour::waitForSingleObject(mDecodeSync[i]);
    }
    if (result) {
        for (u32 i = 0; i < mDecodeWork.rnum; ++i) {
            RESOURCEWORK* prwk = &mDecodeWork.rwork[i];
            cResource* pr = prwk->presource;
            if (pr != nullptr && prwk->loaded) {
                if (!pr->loadEnd()) {
                    result = false;
                    break;
                }
                pr->mState |= cResource::STATE_USAGE;
            }
        }
    }
    return result;
}

void sResource::getFullPath(MT_STR dst, cResource* pr) {
    if (dst != nullptr) {
        if (pr != nullptr) {
            sprintf(dst, "%s\\%s.%s", (pr->mAttr & cResource::ATTR_NATIVE) ? static_cast<MT_CTSTR>(mNativePath) : static_cast<MT_CTSTR>(mResourcePath), pr->mPath, pr->getExt());
            if (mpPathFilter != nullptr) {
                mpPathFilter(dst, mpPathFilterAdr);
            }
        } else {
            *dst = 0;
        }
    }
}

void sResource::getFullPath(MT_STR dst, const MtDTI& dti, MT_CTSTR path) {
    if (dst != nullptr && !(dti.mAttr & 1)) {
        TypeInfo* pi = nullptr;
        for (u32 i = 0; i < mTypeInfoNum; i++) {
            if (mTypeInfo[i].mpDTI == &dti) {
                pi = &mTypeInfo[i];
                break;
            }
        }
        if (pi != nullptr) {
            MT_CTSTR root;
            if (pi->mAttr & cResource::ATTR_NATIVE) {
                root = mNativePath.value != nullptr ? reinterpret_cast<MT_CTSTR>(mNativePath.value->str) : "";
            } else {
                root = mResourcePath.value != nullptr ? reinterpret_cast<MT_CTSTR>(mResourcePath.value->str) : "";
            }
            sprintf(dst, "%s\\%s.%s", root, path, pi->mExt);
            if (mpPathFilter != nullptr) {
                mpPathFilter(dst, mpPathFilterAdr);
            }
        }
    }
}

void sResource::setRootDirectory(MT_CTSTR root_directory) {
    MT_CHAR root[1025];
    memset(root, 0, sizeof(root));
    strncpy(root, root_directory, 1024);
    u32 n = strlen(root);
    if (n != 0 && root[n - 1] == '\\') {
        root[n - 1] = 0;
    }
    mRootDirectory = root;
    mResourcePath.format("%s\\%s", mRootDirectory.ptr(), mResourceFolder.ptr());
    mNativePath.format("%s\\%s", mRootDirectory.ptr(), mNativeFolder.ptr());
}

bool sResource::isLoading() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        int t0 = scePthreadMutexLock(&mCS.mCSection);
        if (t0 != 0) {
            abort();
        }
        if (!mLoadingInfo.active) {
            u32 t1 = mLoadNum;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t2 != 0) {
                    abort();
                }
                return t1 != 0;
            } else {
                return t1 != 0;
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t2 != 0) {
                    abort();
                }
                return true;
            } else {
                return true;
            }
        }
    } else {
        if (!mLoadingInfo.active) {
            u32 t1 = mLoadNum;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t2 != 0) {
                    abort();
                }
                return t1 != 0;
            } else {
                return t1 != 0;
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t2 != 0) {
                    abort();
                }
                return true;
            } else {
                return true;
            }
        }
    }
}

MtUI* sResource::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) cResource* sResource::loadBlocking(const MtDTI& dti, MT_CTSTR path, u64 id, u32 mode) {
    DDON_STUB("sResource::loadBlocking")
    return nullptr;
}

__attribute__((weak)) cResource* sResource::loadAsync(const MtDTI& dti, MT_CTSTR path, u64 id, u32 mode) {
    DDON_STUB("sResource::loadAsync")
    return nullptr;
}

cResource* sResource::findTable(u64 id, u32 shift) {
    cResource** ptbl = &mpTable[((id >> shift) & (MAX_TABLE - 1)) * MAX_WAY];
    for (s32 i = 0; i < MAX_WAY; i++) {
        cResource* pr = ptbl[i];
        if (pr != nullptr && pr->mID == id) {
            return pr;
        }
    }
    if (shift < MAX_REHASH) {
        return findTable(id, shift + 1);
    }
    return nullptr;
}

void sResource::createTypeInfo(const MtDTI& dti) {
    for (const MtDTI* pdti = dti.getChild(); pdti != nullptr; pdti = pdti->getNext()) {
        if (!pdti->isAbstract()) {
            TypeInfo& info = mTypeInfo[mTypeInfoNum++];
            info.mpDTI = pdti;
            const MtDTI* pSuper = pdti;
            cResource* pr = static_cast<cResource*>(pSuper->newInstance());
            while (pr == nullptr) {
                pSuper = pSuper->getSuper();
                if (pSuper == nullptr) {
                    break;
                }
                pr = static_cast<cResource*>(pSuper->newInstance());
            }
            if (pr != nullptr) {
                info.mExt = pr->getExt();
                info.mAttr = pr->getAttr();
                pr->release();
            }
        }
        createTypeInfo(*pdti);
    }
}

__attribute__((weak)) void* sResource::loaderHandler(void* pArg) {
    DDON_STUB("sResource::loaderHandler")
    return nullptr;
}

void sResource::addRef(cResource* pr) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    pr->mRefCount = pr->mRefCount + 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sResource::release(cResource* pr) {
    bool released = false;
    {
        cAutoCriticalSection cs(this);
        if (--pr->mRefCount == 0) {
            releaseTable(pr, 0);
            released = true;
        }
    }
    if (released) {
        delete pr;
    }
}

cResource* sResource::precreate(const MtDTI& dti, MT_CTSTR path, u32 size, cResource::QUALITY quality) {
    u64 id = makeID(dti, path);
    lock();
    cResource* pr = findTable(id, 0);
    if (pr != nullptr) {
        if (pr->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr, 0);
        } else {
            pr->mRefCount++;
            unlock();
            return pr;
        }
    }
    unlock();
    pr = static_cast<cResource*>(dti.newInstance());
    pr->mID = id;
    pr->mSize = size;
    pr->mAttr |= cResource::ATTR_ARCHIVE;
    pr->mQuality = quality;
    strncpy(pr->mPath, path, sizeof(pr->mPath));
    lock();
    cResource* pr2 = findTable(id, 0);
    if (pr2 != nullptr) {
        if (pr2->mState & (cResource::STATE_FAILED | cResource::STATE_CANCEL)) {
            releaseTable(pr2, 0);
        } else {
            pr2->mRefCount++;
            unlock();
            delete pr;
            return pr2;
        }
    }
    registTable(pr, 0);
    unlock();
    return pr;
}

__attribute__((weak)) sResource::ResourceInfo* sResource::createResourceInfo(MT_CTSTR fullpath) {
    DDON_STUB("sResource::createResourceInfo")
    return nullptr;
}

const MtDTI* sResource::getResourceDTI(MT_CTSTR ext, bool isNative, const MtDTI* pbase) {
    // Approximate from the ELF
    u32 v0_9 = mTypeInfoNum;
    const MtDTI* v9_2;
    if (v0_9 == 0) {
        v9_2 = nullptr;
    } else {
        const MtDTI* pdti;
        if (!isNative) {
            const MtDTI* v5_4 = nullptr;
            unsigned int i5_8 = 0;
            const MtDTI* v6_0;
            const MtDTI* v8_4;
            for (;;) {
                u32 v6_3 = mTypeInfo[i5_8].mAttr;
                if ((mTypeInfo[i5_8].mAttr & 16u) != 0) {
                    v8_4 = v5_4;
                } else {
                    MT_CTSTR v6_2 = pbase->mName;
                    if (v6_2 == mTypeInfo[i5_8].mpDTI->mName) {
                        pdti = mTypeInfo[i5_8].mpDTI;
                    } else {
                        v6_0 = mTypeInfo[i5_8].mpDTI;
                        pdti = mTypeInfo[i5_8].mpDTI;
                        for (;;) {
                            if (v6_0->mpParent == nullptr) {
                                v8_4 = v5_4;
                                goto region_126d430;
                            } else {
                                if (v6_2 != v6_0->mpParent->mName) {
                                    v6_0 = v6_0->mpParent;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (mTypeInfo[i5_8].mExt != nullptr) {
                        if (strcasecmp(mTypeInfo[i5_8].mExt, ext) != 0) {
                            v8_4 = v5_4;
                        } else {
                            if ((v6_3 & 32u) != 0) {
                                v8_4 = pdti;
                            } else {
                                v9_2 = pdti;
                                break;
                            }
                        }
                    } else {
                        v8_4 = v5_4;
                    }
                }
                region_126d430:;
                if ((i5_8 + 1u) < v0_9) {
                    v5_4 = v8_4;
                    i5_8 += 1u;
                } else {
                    v9_2 = v8_4;
                    break;
                }
            }
        } else {
            const MtDTI* v0_4 = nullptr;
            unsigned int i0_8 = 0;
            const MtDTI* v1_0;
            const MtDTI* v3_4;
            for (;;) {
                u32 v1_3 = mTypeInfo[i0_8].mAttr;
                if ((mTypeInfo[i0_8].mAttr & 16u) == 0) {
                    v3_4 = v0_4;
                } else {
                    pdti = mTypeInfo[i0_8].mpDTI;
                    MT_CTSTR v1_2 = pbase->mName;
                    if (v1_2 != pdti->mName) {
                        v1_0 = pdti;
                        for (;;) {
                            if (v1_0->mpParent == nullptr) {
                                v3_4 = v0_4;
                                goto region_126d390;
                            } else {
                                if (v1_2 != v1_0->mpParent->mName) {
                                    v1_0 = v1_0->mpParent;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (mTypeInfo[i0_8].mExt != nullptr) {
                        if (strcasecmp(mTypeInfo[i0_8].mExt, ext) != 0) {
                            v3_4 = v0_4;
                        } else {
                            if ((v1_3 & 32u) != 0) {
                                v3_4 = pdti;
                            } else {
                                v9_2 = pdti;
                                return v9_2;
                            }
                        }
                    } else {
                        v3_4 = v0_4;
                    }
                }
                region_126d390:;
                if ((i0_8 + 1u) < v0_9) {
                    v0_4 = v3_4;
                    i0_8 += 1u;
                } else {
                    break;
                }
            }
            v9_2 = v3_4;
        }
    }
    return v9_2;
}

__attribute__((weak)) void sResource::buildFolder(MtString path, MtString* folder_list, s32& folder_num, MtString* archive_list, s32& archive_num) {
    DDON_STUB("sResource::buildFolder")
    /* stub */
}

__attribute__((weak)) void* sResource::decodeProc(void* context) {
    DDON_STUB("sResource::decodeProc")
    return nullptr;
}

sResource* sResource::mpInstance;

MtObject* sResource::MyDTI::newInstance() const {
    return new (16u) sResource(0x200000u);
}

const MtDTI& sResource::TypeInfo::getDTI() const {
    return sResource::TypeInfo::DTI;
}

sResource::TypeInfo::~TypeInfo() {
}

MT_CTSTR sResource::TypeInfo::getName() const {
    return mpDTI->mName;
}

MT_CTSTR sResource::TypeInfo::getSuper() const {
    return mpDTI->mpParent->mName;
}

u32 sResource::TypeInfo::getSize() const {
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(mpDTI) + 48)) * 4u) & 0x1FFFFFCu;
}

MtUI* sResource::TypeInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sResource::TypeInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mExt", &mExt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "mName", reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::getName), reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::setName), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "mSuper", reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::getSuper), reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::setSuper), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSize", reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::getSize), reinterpret_cast<MT_MFUNC>(&::sResource::TypeInfo::setSize), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void sResource::TypeInfo::setSize(u32) {
}

void sResource::TypeInfo::setName(MT_CTSTR) {
}

void sResource::TypeInfo::setSuper(MT_CTSTR) {
}

MtObject* sResource::TypeInfo::MyDTI::newInstance() const {
    return new (16u) sResource::TypeInfo;
}

MT_CTSTR sResource::Property::getName() {
    return "resource";
}

u32 sResource::Property::getParam(MtProperty* pp, MtProperty::Custom::PARAM* params) {
    cResource* pr = static_cast<cResource*>(pp->getClass());
    params[0].name = "rtype";
    params[1].name = "path";
    if (pr != nullptr) {
        params[0].value = pr->getDTI().mName;
        params[1].value = pr->mPath;
    } else {
        params[0].value = "null";
        params[1].value = "";
    }
    return 2u;
}

void sResource::Property::setParam(MtProperty* pp, const MtProperty::Custom::PARAM* params, u32 num) {
    const MtDTI* pdti = MtDTI::from(params[0].value, cResource::DTI);
    cResource* pr = nullptr;
    if (pdti != nullptr) {
        u32 t1 = sResource::MODE_BLOCKING | ((pp->getAttr() & MtProperty::ATTR_AUTO_CREATE) ? sResource::MODE_CREATE : 0);
        pr = sResource::getInstance()->create(*pdti, params[1].value, t1);
    }
    if (pp->isDynamic()) {
        pp->setClass(pr);
        if (pr != nullptr) {
            pr->release();
        }
    } else {
        cResource* ppr = static_cast<cResource*>(pp->getClass());
        if (ppr != nullptr) {
            ppr->release();
        }
        pp->setClass(pr);
    }
}

const MtDTI& sResource::RemoteInfo::getDTI() const {
    return sResource::RemoteInfo::DTI;
}

inline sResource::RemoteInfo::RemoteInfo() {
    mEnable = false;
    mConfigName[0] = 'r';
    mConfigName[1] = 'e';
    mConfigName[2] = 'm';
    mConfigName[3] = 'o';
    mConfigName[4] = 't';
    mConfigName[5] = 'e';
    mConfigName[6] = '.';
    mConfigName[7] = 'x';
    mConfigName[10] = '\0';
    mConfigName[8] = 'm';
    mConfigName[9] = 'l';
    mPCName[0] = 0;
    mFolderName[0] = 0;
    mConfigNameLen = static_cast<unsigned int>(strlen(&mConfigName[0]));
    mPCNameLen = 0;
    mFolderNameLen = 0;
}

void sResource::RemoteInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "mPCName", reinterpret_cast<MT_MFUNC>(&::sResource::RemoteInfo::getPCName), reinterpret_cast<MT_MFUNC>(&::sResource::RemoteInfo::setPCName), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "mFolderName", reinterpret_cast<MT_MFUNC>(&::sResource::RemoteInfo::getFolderName), reinterpret_cast<MT_MFUNC>(&::sResource::RemoteInfo::setFolderName), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01ba6c20 __attribute__((used)) = &sResource::RemoteInfo::getPCName;

void sResource::RemoteInfo::setPCName(MT_CTSTR pc_name) {
    snprintf(&mPCName[0], 64ul, "%s", pc_name);
    mPCName[63] = '\0';
    mPCNameLen = static_cast<unsigned int>(strlen(&mPCName[0]));
}

static auto ddon_emit_0x01ba6c80 __attribute__((used)) = &sResource::RemoteInfo::getFolderName;

void sResource::RemoteInfo::setFolderName(MT_CTSTR folder_name) {
    snprintf(&mFolderName[0], 64ul, "%s", folder_name);
    mFolderName[63] = '\0';
    mFolderNameLen = static_cast<unsigned int>(strlen(&mFolderName[0]));
}

MtObject* sResource::RemoteInfo::MyDTI::newInstance() const {
    return new (16u) sResource::RemoteInfo;
}

const MtDTI& sResource::DecompressStream::getDTI() const {
    return sResource::DecompressStream::DTI;
}

sResource::DecompressStream::~DecompressStream() {
    z_stream& z = mZStream;
    inflateEnd(&z);
}

bool sResource::DecompressStream::isReadable() {
    return true;
}

u32 sResource::DecompressStream::read(void* pbuf, u32 bufsize) {
    if (bufsize == 0) {
        return 0;
    }
    z_stream& z = mZStream;
    z.next_out = static_cast<Bytef*>(pbuf);
    z.avail_out = bufsize;
    if (mCurOut >= mOrgSize) {
        return 0;
    }
    mCurOut += bufsize;
    if (mCurOut > mOrgSize) {
        bufsize -= mCurOut - mOrgSize;
        mCurOut = mOrgSize;
    }
    bool isBailedOut = false;
    u32 readsize = 0;
    do {
        if (z.avail_in == 0) {
            bool wait;
            mpDecodeWork->cs.lock();
            mpResourceWork->readsize += readsize;
            readsize = MAX_READSIZE;
            if (mpResourceWork->readsize + readsize > mpResourceWork->datasize) {
                readsize -= mpResourceWork->readsize + readsize - mpResourceWork->datasize;
            }
            u32 ofs = (mpResourceWork->offset + mpResourceWork->readsize) % mpDecodeWork->bufsize + readsize;
            if (ofs > mpDecodeWork->bufsize) {
                readsize -= ofs - mpDecodeWork->bufsize;
            }
            wait = mpResourceWork->offset + mpResourceWork->readsize + readsize >= mpDecodeWork->writept;
            mpDecodeWork->cs.unlock();
            while (wait) {
                sceKernelUsleep(1000);
                mpDecodeWork->cs.lock();
                if (mpResourceWork->offset + mpResourceWork->readsize + readsize <= mpDecodeWork->writept) {
                    wait = false;
                }
                mpDecodeWork->cs.unlock();
            }
            z.next_in = &mpDecodeWork->pbuf[(mpResourceWork->offset + mpResourceWork->readsize) % mpDecodeWork->bufsize];
            z.avail_in = readsize;
        }
        s32 status = ::inflate(&z, 0);
        if (status == 1) {
            break;
        }
        if (status != 0) {
            bufsize = 0;
            break;
        }
    } while (z.avail_out != 0);
    mpDecodeWork->cs.lock();
    mpResourceWork->readsize += readsize;
    mpDecodeWork->cs.unlock();
    return bufsize;
}

u32 sResource::DecompressStream::getPosition() {
    return mCurOut;
}

u32 sResource::DecompressStream::getLength() {
    return mpResourceWork->orgsize;
}

MtObject* sResource::DecompressStream::MyDTI::newInstance() const {
    return new (16u) sResource::DecompressStream(nullptr, nullptr);
}

__attribute__((weak)) void* ZLibAlloc(void* opaque, u32 items, u32 size) {
    DDON_STUB("ZLibAlloc")
    return nullptr;
}

__attribute__((weak)) void ZLibFree(void* opaque, void* ptr) {
    DDON_STUB("ZLibFree")
    /* stub */
}

inline rIniLocal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rIniLocal::MyDTI rIniLocal::DTI("rIniLocal", &::cResource::DTI, 256ul, 0u, 0u);

inline sResource::RemoteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sResource::RemoteInfo::MyDTI sResource::RemoteInfo::DTI("sResource::RemoteInfo", &::MtObject::DTI, 216ul, 0u, 0u);

inline sResource::DecompressStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sResource::DecompressStream::MyDTI sResource::DecompressStream::DTI("sResource::DecompressStream", &::MtStream::DTI, 144ul, 0u, 0u);

inline sResource::TypeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sResource::TypeInfo::MyDTI sResource::TypeInfo::DTI("sResource::TypeInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline sResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sResource::MyDTI sResource::DTI("sResource", &::cSystem::DTI, 0x4A1D0ul, 0u, 0u);

inline bool sResource::load(MtStream& in, cResource* pr) {
    // unproven
    if (pr != nullptr && pr->mSize != 0 && pr->load(in) && pr->loadEnd()) {
        return true;
    }
    return false;
}

inline u64 sResource::makeID(u32 dtiID, MT_CTSTR path) {
    MT_CHAR npath[cResource::MAX_RPATH];
    normalizePath(path, npath, sizeof(npath));
    return (static_cast<u64>(dtiID) << 32) | MtCRC::getCRC(npath, 0xFFFFFFFF);
}

inline void sResource::normalizePath(MT_CTSTR spath, MT_STR dpath, u32 length) {
    // unproven
    if (*spath == '\\') {
        spath++;
    }
    size_t len = strlen(spath);
    MT_CHAR prev = 0;
    for (size_t i = 0; i < len; i++, spath++) {
        MT_CHAR c = *spath;
        if (c != '\\' || prev != '\\') {
            *dpath++ = c;
            prev = c;
        }
    }
    *dpath = 0;
}

inline void sResource::registTable(cResource* pr, u32 shift) {
    cResource** ptbl = &mpTable[((pr->getID() >> shift) & (MAX_TABLE - 1)) * MAX_WAY];
    for (s32 i = 0; i < MAX_WAY; i++) {
        if (ptbl[i] == nullptr) {
            ptbl[i] = pr;
            mResourceNum++;
            return;
        }
    }
    if (shift < MAX_REHASH) {
        registTable(pr, shift + 1);
    }
}

inline void sResource::releaseTable(cResource* pr, u32 shift) {
    cResource** ptbl = &mpTable[((pr->getID() >> shift) & (MAX_TABLE - 1)) * MAX_WAY];
    for (s32 i = 0; i < MAX_WAY; i++) {
        if (ptbl[i] == pr) {
            ptbl[i] = nullptr;
            mResourceNum--;
            return;
        }
    }
    if (shift < MAX_REHASH) {
        releaseTable(pr, shift + 1);
    }
}

inline sResource::DecompressStream::DecompressStream(sResource::DECODEWORK* pwk, sResource::RESOURCEWORK* prwk) {
    mpDecodeWork = pwk;
    mpResourceWork = prwk;
    mCurOut = 0;
    void* ZLibAlloc(void* opaque, unsigned int items, unsigned int size);
    void ZLibFree(void* opaque, void* address);
    mOrgSize = prwk->orgsize;
    z_stream& z = mZStream;
    z.zalloc = ZLibAlloc;
    z.zfree = ZLibFree;
    z.opaque = nullptr;
    z.next_in = nullptr;
    z.avail_in = 0;
    inflateInit_(&z, "1.2.8", static_cast<int>(sizeof(z_stream)));
}

inline void* sResource::DecompressStream::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::sResource::DecompressStream::DTI.::MtDTI::getID());
}

