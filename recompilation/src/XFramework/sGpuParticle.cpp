// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sGpuParticle.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cBlendState.h"
#include "cDraw.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawVertexBuffer.h"
#include "nPrim.h"
#include "rTexture.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sGpuParticle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGpuParticle::MyDTI sGpuParticle::DTI("sGpuParticle", &::cSystem::DTI, 288ul, 0u, 0u);

sGpuParticle* sGpuParticle::mpInstance;

MtObject* sGpuParticle::MyDTI::newInstance() const {
    return new (16u) sGpuParticle;
}

void* sGpuParticle::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memAlloc(sz, align, sGpuParticle::DTI.mID);
}

sGpuParticle::sGpuParticle(u32 vb_size, u32 ib_size) : mNearStart(0.0f), mNearEnd(0.0f), mFarStart(0.0f), mFarEnd(0.0f), mAlphaClip(0.01f), mReductionDist(100), mAutoReduction(false), mpContextList(nullptr), mpContextTail(nullptr), mpPacketBuffer(nullptr), mNewVBSize(0), mNewIBSize(0), mNewTempVBSize(0), mNewTempIBSize(0), mVBSize(0), mIBSize(0), mTotalVBSize(0), mTotalIBSize(0), mTempVBSize(0), mTempIBSize(0), mUsedTempVBSize(0), mUsedTempIBSize(0), mContextCount(0), mContextDrawNum(0), mDrawParticle(true) {
    setDepthBlendDistance(256.0f, 512.0f, 1024.0f, 2048.0f);
    u32 total_vb = vb_size / 4;
    u32 total_ib = ib_size / 4;
    u32 cvb_size = total_vb * 3;
    u32 cib_size = total_ib * 3;
    initialize(cvb_size, cib_size, total_vb, total_ib);
}

sGpuParticle::~sGpuParticle() {
    Context* p_ctx;
    while ((p_ctx = mpContextList) != nullptr) {
        destroyContext(p_ctx);
    }
    if (mpPacketBuffer != nullptr) {
        delete mpPacketBuffer;
        mpPacketBuffer = nullptr;
    }
}

void sGpuParticle::destroyContext(sGpuParticle::Context* p_context) {
    lock();
    if (mContextCount != 0) {
        if (mpContextTail == p_context) {
            mpContextTail = p_context->mpPrev;
        }
        if (mpContextList == p_context) {
            mpContextList = p_context->mpNext;
        }
        delete p_context;
        mContextCount--;
    }
    unlock();
}

void sGpuParticle::begin() {
    PacketBuffer* v0_1 = mpPacketBuffer;
    if (v0_1 == nullptr) {
        return;
    }
    PacketBuffer* v2_3;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        v2_3 = v0_1;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            v2_3 = mpPacketBuffer;
        } else {
            abort();
            return;
        }
    }
    nDraw::IndexBuffer* v3_8 = v2_3->mpIB[v2_3->mCurrentIIdx];
    if (v2_3->mpVB[v2_3->mCurrentIdx] != nullptr) {
        v2_3->mpCurrentVB = v2_3->mpVB[v2_3->mCurrentIdx]->nDraw::VertexBuffer::map(nDraw::MAP_WRITE_DISCARD);
        v2_3->mVBMapStatus[v2_3->mCurrentIdx] = true;
    }
    v2_3->mVBOffset = 0;
    if (v3_8 != nullptr) {
        v2_3->mpCurrentIB = static_cast<u16*>(v3_8->map(nDraw::MAP_WRITE_DISCARD));
        v2_3->mIBMapStatus[v2_3->mCurrentIIdx] = true;
    }
    v2_3->mIBOffset = 0;
    v2_3->mUsedVBSize = 0;
    v2_3->mUsedIBSize = 0;
    v2_3->mUsedTempVBSize = 0;
    v2_3->mUsedTempIBSize = 0;
    v2_3->mpCurrTempVB = v2_3->mpTempVB;
    v2_3->mpCurrTempIB = static_cast<u16*>(v2_3->mpTempIB);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sGpuParticle::end() {
    if (!mpPacketBuffer) {
        return;
    }
    
    lock();
    
    if (mNewVBSize && mNewIBSize && mNewTempVBSize && mNewTempIBSize) {
        if (mpPacketBuffer) {
            delete mpPacketBuffer;
            mpPacketBuffer = nullptr;
        }
        mpPacketBuffer = new PacketBuffer(mNewVBSize, mNewIBSize, mNewTempVBSize, mNewTempIBSize);
    
        mVBSize = mpPacketBuffer->getVBSize();
        mIBSize = mpPacketBuffer->getIBSize();
        mTempVBSize = mpPacketBuffer->getTempVBSize();
        mTempIBSize = mpPacketBuffer->getTempIBSize();
        mTotalVBSize = mVBSize * 3;
        mTotalIBSize = mIBSize * 3;
        mNewVBSize = mNewIBSize = 0;
    } else {
        mUsedVBSize = mpPacketBuffer->getUsedVBSize();
        mUsedIBSize = mpPacketBuffer->getUsedIBSize();
        mUsedTempVBSize = mpPacketBuffer->getUsedTempVBSize();
        mUsedTempIBSize = mpPacketBuffer->getUsedTempIBSize();
    
        mpPacketBuffer->swap();
    }
    
    Context* p_ctx = mpContextList;
    mContextDrawNum = 0;
    while (p_ctx) {
        u32 num = 0;
        for (u32 i = 0; i < MAX_JOBTHREAD; ++i) {
            num += p_ctx->mDrawCtx[i].drawn;
        }
        mContextDrawNum += num;
        p_ctx->update();
        p_ctx = p_ctx->mpNext;
    }
    
    unlock();
}

void sGpuParticle::reset() {
}

void sGpuParticle::move() {
}

MtUI* sGpuParticle::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sGpuParticle::createProperty(MtPropertyList& prop_list) {
    prop_list << MtProperty(static_cast<MtObject*>(this), "mContextCount", &mContextCount, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mContextDrawNum", &mContextDrawNum, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVBSize", &mVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTotalVBSize", &mTotalVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedVBSize", &mUsedVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTempVBSize", &mTempVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedTempVBSize", &mUsedTempVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mIBSize", &mIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTotalIBSize", &mTotalIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedIBSize", &mUsedIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTempIBSize", &mTempIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedTempIBSize", &mUsedTempIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mReductionDist", &mReductionDist, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAutoReduction", &mAutoReduction, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearStart", &mNearStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearEnd", &mNearEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarStart", &mFarStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarEnd", &mFarEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAlphaClip", &mAlphaClip, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDrawParticle", &mDrawParticle, 0u, 0u);
}

sGpuParticle::Context* sGpuParticle::createContextParticle(u32 max_num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        sGpuParticle::ContextParticle* t0 = new sGpuParticle::ContextParticle(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    } else {
        sGpuParticle::ContextParticle* t0 = new sGpuParticle::ContextParticle(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    }
}

sGpuParticle::Context* sGpuParticle::createContextPoint(u32 max_num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        sGpuParticle::ContextPoint* t0 = new sGpuParticle::ContextPoint(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    } else {
        sGpuParticle::ContextPoint* t0 = new sGpuParticle::ContextPoint(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    }
}

sGpuParticle::Context* sGpuParticle::createContextLine(u32 max_num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        sGpuParticle::ContextLine* t0 = new sGpuParticle::ContextLine(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    } else {
        sGpuParticle::ContextLine* t0 = new sGpuParticle::ContextLine(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    }
}

sGpuParticle::Context* sGpuParticle::createContextPolyline(u32 max_num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        sGpuParticle::ContextPolyline* t0 = new sGpuParticle::ContextPolyline(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    } else {
        sGpuParticle::ContextPolyline* t0 = new sGpuParticle::ContextPolyline(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    }
}

sGpuParticle::Context* sGpuParticle::createContextInfParticle(u32 max_num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        sGpuParticle::ContextInfParticle* t0 = new sGpuParticle::ContextInfParticle(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    } else {
        sGpuParticle::ContextInfParticle* t0 = new sGpuParticle::ContextInfParticle(max_num);
        if (t0 != nullptr) {
            if (mpContextList != nullptr) {
                Context* t1 = mpContextTail;
                t0->mpPrev = t1;
                t1->mpNext = static_cast<Context*>(t0);
                mpContextTail = static_cast<Context*>(t0);
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            } else {
                mpContextList = static_cast<Context*>(t0);
                mpContextTail = mpContextList;
                mContextCount = mContextCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    return t0;
                } else {
                    return mpContextTail;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return t0;
        }
    }
}

void* sGpuParticle::allocVertexBuffer(u32 size, u32* offset) {
    PacketBuffer* v0_0 = mpPacketBuffer;
    if (v0_0 == nullptr) {
        return nullptr;
    }
    PacketBuffer* v2_0;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        v2_0 = v0_0;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            v2_0 = mpPacketBuffer;
        } else {
            abort();
        }
    }
    void* v3_7;
    if (v2_0->mVBSize < (size + v2_0->mVBOffset)) {
        *offset = 0;
        v3_7 = nullptr;
    } else {
        void* t0 = v2_0->mpCurrentVB;
        *offset = v2_0->mVBOffset;
        v2_0->mpCurrentVB = static_cast<void*>(static_cast<char*>(t0) + size);
        v2_0->mVBOffset = size + v2_0->mVBOffset;
        v2_0->mUsedVBSize = size + v2_0->mUsedVBSize;
        v3_7 = t0;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return v3_7;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return v3_7;
    }
    abort();
}

s32 sGpuParticle::allocBuffer(void* * p_vb, u32 vb_size, u32* vb_offset, u16* * p_ib, u32 ib_size, u32* ib_offset) {
    if (mpPacketBuffer == nullptr) {
        return nPrim::PRIM_ERR_CRITICAL;
    }
    lock();
    *p_vb = mpPacketBuffer->allocVertexBuffer(vb_size, vb_offset);
    if (*p_vb != nullptr) {
        u32 ib_size16 = ib_size;
        *p_ib = mpPacketBuffer->allocIndexBuffer(ib_size16, ib_offset);
    }
    unlock();
    if (*p_vb != nullptr) {
        if (*p_ib != nullptr) {
            return nPrim::PRIM_ERR_NONE;
        }
    }
    return nPrim::PRIM_ERR_CRITICAL;
}

s32 sGpuParticle::allocTempBuffer(void* * p_vb, u32 vb_size, u16* * p_ib, u32 ib_size) {
    if (mpPacketBuffer == nullptr) {
        return nPrim::PRIM_ERR_CRITICAL;
    }
    lock();
    *p_vb = mpPacketBuffer->allocTempVertexBuffer(vb_size);
    if (*p_vb != nullptr) {
        *p_ib = mpPacketBuffer->allocTempIndexBuffer(ib_size);
    }
    unlock();
    if (*p_vb != nullptr) {
        if (*p_ib != nullptr) {
            return nPrim::PRIM_ERR_NONE;
        }
    }
    return nPrim::PRIM_ERR_CRITICAL;
}

sGpuParticle::Context::~Context() {
    if (mpNext != nullptr) {
        mpNext->mpPrev = mpPrev;
    }
    if (mpPrev == nullptr) {
        return;
    }
    mpPrev->mpNext = mpNext;
}

void sGpuParticle::Context::update(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = nullptr;
    mDrawCtx[t0].used = 0;
    mDrawCtx[t0].p_idx_buffer = nullptr;
    mDrawCtx[t0].p_vtx_buffer = nullptr;
    mDrawCtx[t0].buffer_state = UNALLOCATED;
    mDrawCtx[t0].p_temp_ib = nullptr;
    mDrawCtx[t0].p_temp_vb = nullptr;
    mDrawCtx[t0].temp_ib_size = 0;
    mDrawCtx[t0].temp_vb_size = 0;
    mDrawCtx[t0].drawn = 0;
}

void sGpuParticle::Context::update() {
    if (mNewMaxCapacity != 0) {
        mMaxCapacity = mNewMaxCapacity;
        mNewMaxCapacity = 0;
    }
    mDrawCtx[0].p_texture = nullptr;
    mDrawCtx[0].used = 0;
    mDrawCtx[0].p_idx_buffer = nullptr;
    mDrawCtx[0].p_vtx_buffer = nullptr;
    mDrawCtx[0].buffer_state = UNALLOCATED;
    mDrawCtx[0].p_temp_ib = nullptr;
    mDrawCtx[0].p_temp_vb = nullptr;
    mDrawCtx[0].temp_ib_size = 0;
    mDrawCtx[0].temp_vb_size = 0;
    mDrawCtx[0].drawn = 0;
    mDrawCtx[1].p_texture = nullptr;
    mDrawCtx[1].used = 0;
    mDrawCtx[1].p_idx_buffer = nullptr;
    mDrawCtx[1].p_vtx_buffer = nullptr;
    mDrawCtx[1].buffer_state = UNALLOCATED;
    mDrawCtx[1].p_temp_ib = nullptr;
    mDrawCtx[1].p_temp_vb = nullptr;
    mDrawCtx[1].temp_ib_size = 0;
    mDrawCtx[1].temp_vb_size = 0;
    mDrawCtx[1].drawn = 0;
    mDrawCtx[2].p_texture = nullptr;
    mDrawCtx[2].used = 0;
    mDrawCtx[2].p_idx_buffer = nullptr;
    mDrawCtx[2].p_vtx_buffer = nullptr;
    mDrawCtx[2].buffer_state = UNALLOCATED;
    mDrawCtx[2].p_temp_ib = nullptr;
    mDrawCtx[2].p_temp_vb = nullptr;
    mDrawCtx[2].temp_ib_size = 0;
    mDrawCtx[2].temp_vb_size = 0;
    mDrawCtx[2].drawn = 0;
    mDrawCtx[3].p_texture = nullptr;
    mDrawCtx[3].used = 0;
    mDrawCtx[3].p_idx_buffer = nullptr;
    mDrawCtx[3].p_vtx_buffer = nullptr;
    mDrawCtx[3].buffer_state = UNALLOCATED;
    mDrawCtx[3].p_temp_ib = nullptr;
    mDrawCtx[3].p_temp_vb = nullptr;
    mDrawCtx[3].temp_ib_size = 0;
    mDrawCtx[3].temp_vb_size = 0;
    mDrawCtx[3].drawn = 0;
    mDrawCtx[4].p_texture = nullptr;
    mDrawCtx[4].used = 0;
    mDrawCtx[4].p_idx_buffer = nullptr;
    mDrawCtx[4].p_vtx_buffer = nullptr;
    mDrawCtx[4].buffer_state = UNALLOCATED;
    mDrawCtx[4].p_temp_ib = nullptr;
    mDrawCtx[4].p_temp_vb = nullptr;
    mDrawCtx[4].temp_ib_size = 0;
    mDrawCtx[4].temp_vb_size = 0;
    mDrawCtx[4].drawn = 0;
    mDrawCtx[5].p_texture = nullptr;
    mDrawCtx[5].used = 0;
    mDrawCtx[5].p_idx_buffer = nullptr;
    mDrawCtx[5].p_vtx_buffer = nullptr;
    mDrawCtx[5].buffer_state = UNALLOCATED;
    mDrawCtx[5].p_temp_ib = nullptr;
    mDrawCtx[5].p_temp_vb = nullptr;
    mDrawCtx[5].temp_ib_size = 0;
    mDrawCtx[5].temp_vb_size = 0;
    mDrawCtx[5].drawn = 0;
}

__attribute__((weak)) void sGpuParticle::Context::setFogFunc(cDraw* p_draw, bool fog_enable, u32 bs_idx) {
    DDON_STUB("sGpuParticle::Context::setFogFunc")
    /* stub */
}

sGpuParticle::ContextParticle::ContextParticle(u32 max_num) : sGpuParticle::Context(MODE_BATCH, max_num) {
}

sGpuParticle::ContextParticle::~ContextParticle() {
}

__attribute__((weak)) s32 sGpuParticle::ContextParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextParticle::drawParticleArray")
    return {};
}

sGpuParticle::ContextPoint::ContextPoint(u32 max_num) : sGpuParticle::Context(MODE_BATCH, max_num) {
}

sGpuParticle::ContextPoint::~ContextPoint() {
}

__attribute__((weak)) s32 sGpuParticle::ContextPoint::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextPoint::drawParticleArray")
    return {};
}

sGpuParticle::ContextLine::ContextLine(u32 max_num) : sGpuParticle::Context(MODE_BATCH, max_num) {
}

sGpuParticle::ContextLine::~ContextLine() {
}

__attribute__((weak)) s32 sGpuParticle::ContextLine::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextLine::drawParticleArray")
    return {};
}

sGpuParticle::ContextPolyline::~ContextPolyline() {
}

__attribute__((weak)) s32 sGpuParticle::ContextPolyline::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextPolyline::drawParticleArray")
    return {};
}

sGpuParticle::PacketBuffer::PacketBuffer(u32 vb_size, u32 ib_size, u32 tvb_size, u32 tib_size) {
    mCurrentIdx = 0;
    mCurrentIIdx = 0;
    mVBSize = vb_size;
    mUsedVBSize = 0;
    mVBOffset = 0;
    mpCurrentVB = nullptr;
    mIBSize = ib_size;
    mUsedIBSize = 0;
    mIBOffset = 0;
    mpCurrTempVB = nullptr;
    mpTempVB = nullptr;
    mpCurrentIB = nullptr;
    mTempVBSize = tvb_size;
    mUsedTempVBSize = 0;
    mpTempIB = nullptr;
    mpCurrTempIB = nullptr;
    mTempIBSize = tib_size;
    mUsedTempIBSize = 0;
    mpVB[0] = new (16u) nDraw::VertexBuffer(vb_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mVBMapStatus[0] = false;
    mpVB[1] = new (16u) nDraw::VertexBuffer(vb_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mVBMapStatus[1] = false;
    mpVB[2] = new (16u) nDraw::VertexBuffer(vb_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mVBMapStatus[2] = false;
    mpIB[0] = new (16u) nDraw::IndexBuffer(ib_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mIBMapStatus[0] = false;
    mpIB[1] = new (16u) nDraw::IndexBuffer(ib_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mIBMapStatus[1] = false;
    mpIB[2] = new (16u) nDraw::IndexBuffer(ib_size, nDraw::USAGE_DYNAMIC, static_cast<const void*>(nullptr));
    mIBMapStatus[2] = false;
    mpTempVB = MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memAlloc(tvb_size, 16u, sGpuParticle::DTI.mID);
    mpTempIB = MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memAlloc(tib_size, 16u, sGpuParticle::DTI.mID);
}

sGpuParticle::PacketBuffer::~PacketBuffer() {
    for (u32 ui = 0; ui < 3; ui++) {
        if (mVBMapStatus[ui] && mpVB[ui] != nullptr) {
            mpVB[ui]->unmap();
        }
        if (mpVB[ui] != nullptr) {
            mpVB[ui]->release();
            mpVB[ui] = nullptr;
        }
    }
    for (u32 ui = 0; ui < 3; ui++) {
        if (mIBMapStatus[ui] && mpIB[ui] != nullptr) {
            mpIB[ui]->unmap();
        }
        if (mpIB[ui] != nullptr) {
            mpIB[ui]->release();
            mpIB[ui] = nullptr;
        }
    }
    if (mpTempVB != nullptr) {
        MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memFree(mpTempVB);
    }
    if (mpTempIB != nullptr) {
        MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memFree(mpTempIB);
    }
}

sGpuParticle::ContextInfParticle::ContextInfParticle(u32 max_num) : sGpuParticle::Context(MODE_BURST, max_num <= 65535 / 6 ? max_num : 65535 / 6), mpBuffer(nullptr), mVertexNum(0), mIndexNum(0), mCurrentVertexNum(0), mCurrentIndexNum(0), mCurrentIndex(0), mLoopLength(180.0f), mCurrentLoop(0.0f), mIntensityScale(1.0f), mRandomizePos(false), mpTexture(nullptr), mTextureRowNum(0), mTextureColNum(0), mTexturePaternNum(0), mPathType(PATH_SPLINE), mColorType(VERTEX_COLOR), mPatternType(PATTERN_CONSTANT), mPatternConst(0), mPatternRect(0.0f, 0.0f, 1.0f, 1.0f) {
    const MtColorF clr[4] = { MtColorF::Red, MtColorF::Green, MtColorF::Blue, MtColorF::Yellow };
    const MtFloat3 sp[4] = {
        MtFloat3(0.0f, 0.0f, 0.0f),
        MtFloat3(0.0f, 100.0f, 0.0f),
        MtFloat3(0.0f, 200.0f, 0.0f),
        MtFloat3(0.0f, 300.0f, 0.0f),
    };
    mVertexNum = mMaxCapacity * 4;
    mIndexNum = mMaxCapacity * 6 - 1;
    mpBuffer = new StaticBuffer(mVertexNum * sizeof(Vertex), mIndexNum * sizeof(u16));
    for (u32 ui = 0; ui < 4; ui++) {
        mBoundingBox[ui][0] = 25.0f;
        mBoundingBox[ui][1] = 25.0f;
        mBoundingBox[ui][2] = 25.0f;
        mBoundingBox[ui][3] = 0.0f;
        mParticlePath[ui][0] = sp[ui].x;
        mParticlePath[ui][1] = sp[ui].y;
        mParticlePath[ui][2] = sp[ui].z;
        mParticlePath[ui][3] = 0.0f;
        mNodeColor[ui][0] = clr[ui].r;
        mNodeColor[ui][1] = clr[ui].g;
        mNodeColor[ui][2] = clr[ui].b;
        mNodeColor[ui][3] = clr[ui].a;
    }
    mWorldMatrix[0][0] = 1.0f;
    mWorldMatrix[0][1] = 0.0f;
    mWorldMatrix[0][2] = 0.0f;
    mWorldMatrix[0][3] = 0.0f;
    mWorldMatrix[1][0] = 0.0f;
    mWorldMatrix[1][1] = 1.0f;
    mWorldMatrix[1][2] = 0.0f;
    mWorldMatrix[1][3] = 0.0f;
    mWorldMatrix[2][0] = 0.0f;
    mWorldMatrix[2][1] = 0.0f;
    mWorldMatrix[2][2] = 1.0f;
    mWorldMatrix[2][3] = 0.0f;
    mWorldMatrix[3][0] = 0.0f;
    mWorldMatrix[3][1] = 0.0f;
    mWorldMatrix[3][2] = 0.0f;
    mWorldMatrix[3][3] = 1.0f;
}

sGpuParticle::ContextInfParticle::~ContextInfParticle() {
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    if (mpBuffer != nullptr) {
        delete mpBuffer;
    }
}

__attribute__((weak)) s32 sGpuParticle::ContextInfParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 start, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextInfParticle::drawParticleArray")
    return {};
}

s32 sGpuParticle::ContextInfParticle::setParticle(const sGpuParticle::ContextInfParticle::Particle& particle) {
    if (particle.size == 0) {
        return 1;
    }
    if (mVertexNum == 0) {
        return 4;
    }
    sGpuParticle::Context::DrawCtx* p_ctx = &mDrawCtx[0];
    u32 i_add = p_ctx->used == 0 ? 5 : 6;
    if (p_ctx->used + i_add > mIndexNum) {
        return 4;
    }
    if (p_ctx->buffer_state == UNALLOCATED || p_ctx->buffer_state == NO_MEMORY) {
        void* p_vb = mpBuffer->mapVertexBuffer();
        u16* p_ib = static_cast<u16*>(mpBuffer->mapIndexBuffer());
        if (p_vb == nullptr || p_ib == nullptr) {
            p_ctx->used = 0;
            p_ctx->buffer_state = NO_MEMORY;
            return 1;
        }
        p_ctx->p_current_ptr = p_ctx->p_vtx_buffer = p_vb;
        p_ctx->vtx_buffer_ofs = 0;
        p_ctx->temp_vb_size = mpBuffer->getVertexBufferSize();
        p_ctx->p_current_idx = p_ctx->p_idx_buffer = p_ib;
        p_ctx->idx_buffer_ofs = 0;
        p_ctx->temp_ib_size = mpBuffer->getIndexBufferSize();
        p_ctx->buffer_state = READY;
        p_ctx->used = 0;
        mCurrentIndex = 0;
        mCurrentVertexNum = 0;
        mCurrentIndexNum = 0;
    }
    if (p_ctx->buffer_state != READY) {
        return 4;
    }
    sGpuParticle::ContextInfParticle::Vertex* p_vtx = static_cast<sGpuParticle::ContextInfParticle::Vertex*>(p_ctx->p_current_ptr);
    u16* p_idx = p_ctx->p_current_idx;
    s16 sz = particle.size / 2;
    f32 fpos_x = particle.pos.x;
    f32 fpos_y = particle.pos.y;
    f32 fpos_z = particle.pos.z;
    s16 pos_x = fpos_x > 1.0f ? 0x7fff : fpos_x < -1.0f ? -0x7fff : static_cast<s16>(fpos_x * 32767.5f);
    s16 pos_y = fpos_y > 1.0f ? 0x7fff : fpos_y < -1.0f ? -0x7fff : static_cast<s16>(fpos_y * 32767.5f);
    s16 pos_z = fpos_z > 1.0f ? 0x7fff : fpos_z < -1.0f ? -0x7fff : static_cast<s16>(fpos_z * 32767.5f);
    p_vtx[0].position[0] = p_vtx[1].position[0] = p_vtx[2].position[0] = p_vtx[3].position[0] = pos_x;
    p_vtx[0].position[1] = p_vtx[1].position[1] = p_vtx[2].position[1] = p_vtx[3].position[1] = pos_y;
    p_vtx[0].position[2] = p_vtx[1].position[2] = p_vtx[2].position[2] = p_vtx[3].position[2] = pos_z;
    p_vtx[0].position[3] = p_vtx[1].position[3] = p_vtx[2].position[3] = p_vtx[3].position[3] = 0;
    p_vtx[0].color = p_vtx[1].color = p_vtx[2].color = p_vtx[3].color = particle.color.rgba;
    p_vtx[0].scale[0] = -sz;
    p_vtx[0].scale[1] = sz;
    p_vtx[1].scale[0] = -sz;
    p_vtx[1].scale[1] = -sz;
    p_vtx[2].scale[0] = sz;
    p_vtx[2].scale[1] = sz;
    p_vtx[3].scale[0] = sz;
    p_vtx[3].scale[1] = -sz;
    p_vtx[0].life[0] = p_vtx[1].life[0] = p_vtx[2].life[0] = p_vtx[3].life[0] = particle.birth;
    p_vtx[0].life[1] = p_vtx[1].life[1] = p_vtx[2].life[1] = p_vtx[3].life[1] = particle.life;
    p_vtx[0].tex_coord = p_vtx[1].tex_coord = p_vtx[2].tex_coord = p_vtx[3].tex_coord = particle.tex_coord;
    p_vtx[0].pat_num = p_vtx[1].pat_num = p_vtx[2].pat_num = p_vtx[3].pat_num = particle.pattern_num;
    const f32 pi_2 = 6.2831855f;
    f32 pi_rt = particle.rotation / pi_2;
    p_vtx[0].rotation = p_vtx[1].rotation = p_vtx[2].rotation = p_vtx[3].rotation = static_cast<u8>((pi_rt + 1.0f) * 127.5f);
    p_vtx[0].time_shift = p_vtx[1].time_shift = p_vtx[2].time_shift = p_vtx[3].time_shift = particle.time_shift;
    p_vtx[0].intensity = p_vtx[1].intensity = p_vtx[2].intensity = p_vtx[3].intensity = particle.intensity;
    p_vtx += 4;
    if (i_add == 5) {
        p_idx[0] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[1] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[2] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[3] = mCurrentIndex;
        p_idx[4] = mCurrentIndex;
        mCurrentIndex++;
    } else {
        p_idx[0] = mCurrentIndex;
        p_idx[1] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[2] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[3] = mCurrentIndex;
        mCurrentIndex++;
        p_idx[4] = mCurrentIndex;
        p_idx[5] = mCurrentIndex;
        mCurrentIndex++;
    }
    p_idx += i_add;
    p_ctx->p_current_ptr = p_vtx;
    p_ctx->p_current_idx = p_idx;
    p_ctx->used += i_add;
    mCurrentVertexNum += 4;
    mCurrentIndexNum += i_add;
    return 0;
}

const MtDTI& sGpuParticle::getDTI() const {
    return sGpuParticle::DTI;
}

s32 sGpuParticle::Context::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = p_tex;
    mDrawCtx[t0].tex_basepos.x = base_pos.x;
    mDrawCtx[t0].tex_basepos.y = base_pos.y;
    mDrawCtx[t0].tex_size = size;
    mDrawCtx[t0].tex_row = row_num;
    mDrawCtx[t0].tex_total = total_num;
    return 0;
}

s32 sGpuParticle::ContextPolyline::allocateParticle(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    if (mPolyLineCtx[t0].p_ctx->buffer_state == UNALLOCATED) {
        u32 t1 = mMaxCapacity;
        s32 t2 = (sGpuParticle::mpInstance)->sGpuParticle::allocBuffer(&mPolyLineCtx[t0].p_ctx->p_vtx_buffer, t1 * 64u, &mPolyLineCtx[t0].p_ctx->vtx_buffer_ofs, &mPolyLineCtx[t0].p_ctx->p_idx_buffer, (t1 * 4u) + 1024u, &mPolyLineCtx[t0].p_ctx->idx_buffer_ofs);
        DrawCtx* t3 = mPolyLineCtx[t0].p_ctx;
        if (t2 == 0) {
            if (t3->p_temp_vb != nullptr) {
                if (t3->p_temp_ib != nullptr) {
                    if (t3->temp_vb_size >= (t1 * 64u)) {
                        if (t3->temp_ib_size < ((t1 * 4u) + 1024u)) {
                            s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                            DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                            t5->temp_vb_size = t1 * 64u;
                            t5->temp_ib_size = (t1 * 4u) + 1024u;
                            if (t4 != 0) {
                                t5->buffer_state = NO_MEMORY;
                                return t4;
                            } else {
                                void* t6 = t5->p_temp_vb;
                                u16* t7 = t5->p_temp_ib;
                                u32 t8 = mMaxCapacity;
                                mPolyLineCtx[t0].max_vtx = t8 * 2u;
                                mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                                t5->p_current_ptr = t6;
                                t5->p_current_idx = t7;
                                t5->buffer_state = READY;
                                t5->used = 0;
                                return 0;
                            }
                        } else {
                            u32 t8 = mMaxCapacity;
                            mPolyLineCtx[t0].max_vtx = t8 * 2u;
                            mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                            t3->p_current_ptr = t3->p_temp_vb;
                            t3->p_current_idx = t3->p_temp_ib;
                            t3->buffer_state = READY;
                            t3->used = 0;
                            return 0;
                        }
                    } else {
                        s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                        DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                        t5->temp_vb_size = t1 * 64u;
                        t5->temp_ib_size = (t1 * 4u) + 1024u;
                        if (t4 != 0) {
                            t5->buffer_state = NO_MEMORY;
                            return t4;
                        } else {
                            void* t6 = t5->p_temp_vb;
                            u16* t7 = t5->p_temp_ib;
                            u32 t8 = mMaxCapacity;
                            mPolyLineCtx[t0].max_vtx = t8 * 2u;
                            mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                            t5->p_current_ptr = t6;
                            t5->p_current_idx = t7;
                            t5->buffer_state = READY;
                            t5->used = 0;
                            return 0;
                        }
                    }
                } else {
                    s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                    DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                    t5->temp_vb_size = t1 * 64u;
                    t5->temp_ib_size = (t1 * 4u) + 1024u;
                    if (t4 != 0) {
                        t5->buffer_state = NO_MEMORY;
                        return t4;
                    } else {
                        void* t6 = t5->p_temp_vb;
                        u16* t7 = t5->p_temp_ib;
                        u32 t8 = mMaxCapacity;
                        mPolyLineCtx[t0].max_vtx = t8 * 2u;
                        mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                        t5->p_current_ptr = t6;
                        t5->p_current_idx = t7;
                        t5->buffer_state = READY;
                        t5->used = 0;
                        return 0;
                    }
                }
            } else {
                s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                t5->temp_vb_size = t1 * 64u;
                t5->temp_ib_size = (t1 * 4u) + 1024u;
                if (t4 != 0) {
                    t5->buffer_state = NO_MEMORY;
                    return t4;
                } else {
                    void* t6 = t5->p_temp_vb;
                    u16* t7 = t5->p_temp_ib;
                    u32 t8 = mMaxCapacity;
                    mPolyLineCtx[t0].max_vtx = t8 * 2u;
                    mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                    t5->p_current_ptr = t6;
                    t5->p_current_idx = t7;
                    t5->buffer_state = READY;
                    t5->used = 0;
                    return 0;
                }
            }
        } else {
            t3->buffer_state = NO_MEMORY;
            return t2;
        }
    } else {
        return 1;
    }
}

s32 sGpuParticle::ContextPolyline::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

void sGpuParticle::ContextPolyline::update(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = nullptr;
    mDrawCtx[t0].used = 0;
    mDrawCtx[t0].p_idx_buffer = nullptr;
    mDrawCtx[t0].p_vtx_buffer = nullptr;
    mDrawCtx[t0].buffer_state = UNALLOCATED;
    mDrawCtx[t0].p_temp_ib = nullptr;
    mDrawCtx[t0].p_temp_vb = nullptr;
    mDrawCtx[t0].temp_ib_size = 0;
    mDrawCtx[t0].temp_vb_size = 0;
    mDrawCtx[t0].drawn = 0;
    DrawCtx* t1 = mPolyLineCtx[t0].p_ctx;
    t1->used = 0;
    t1->p_idx_buffer = nullptr;
    t1->p_vtx_buffer = nullptr;
    t1->buffer_state = UNALLOCATED;
    t1->p_temp_ib = nullptr;
    t1->p_temp_vb = nullptr;
    t1->temp_ib_size = 0;
    t1->temp_vb_size = 0;
    mPolyLineCtx[t0].current_idx = 0;
    mPolyLineCtx[t0].num_vtx = 0;
    mPolyLineCtx[t0].max_vtx = 0;
    mPolyLineCtx[t0].num_idx = 0;
    mPolyLineCtx[t0].max_idx = 0;
}

void sGpuParticle::ContextPolyline::update() {
    this->sGpuParticle::Context::update();
    DrawCtx* t0 = mPolyLineCtx[0].p_ctx;
    t0->used = 0;
    t0->p_idx_buffer = nullptr;
    t0->p_vtx_buffer = nullptr;
    t0->buffer_state = UNALLOCATED;
    t0->p_temp_ib = nullptr;
    t0->p_temp_vb = nullptr;
    t0->temp_ib_size = 0;
    t0->temp_vb_size = 0;
    mPolyLineCtx[0].current_idx = 0;
    mPolyLineCtx[0].num_vtx = 0;
    mPolyLineCtx[0].max_vtx = 0;
    mPolyLineCtx[0].num_idx = 0;
    mPolyLineCtx[0].max_idx = 0;
    DrawCtx* t1 = mPolyLineCtx[1].p_ctx;
    t1->used = 0;
    t1->p_idx_buffer = nullptr;
    t1->p_vtx_buffer = nullptr;
    t1->buffer_state = UNALLOCATED;
    t1->p_temp_ib = nullptr;
    t1->p_temp_vb = nullptr;
    t1->temp_ib_size = 0;
    t1->temp_vb_size = 0;
    mPolyLineCtx[1].current_idx = 0;
    mPolyLineCtx[1].num_vtx = 0;
    mPolyLineCtx[1].max_vtx = 0;
    mPolyLineCtx[1].num_idx = 0;
    mPolyLineCtx[1].max_idx = 0;
    DrawCtx* t2 = mPolyLineCtx[2].p_ctx;
    t2->used = 0;
    t2->p_idx_buffer = nullptr;
    t2->p_vtx_buffer = nullptr;
    t2->buffer_state = UNALLOCATED;
    t2->p_temp_ib = nullptr;
    t2->p_temp_vb = nullptr;
    t2->temp_ib_size = 0;
    t2->temp_vb_size = 0;
    mPolyLineCtx[2].current_idx = 0;
    mPolyLineCtx[2].num_vtx = 0;
    mPolyLineCtx[2].max_vtx = 0;
    mPolyLineCtx[2].num_idx = 0;
    mPolyLineCtx[2].max_idx = 0;
    DrawCtx* t3 = mPolyLineCtx[3].p_ctx;
    t3->used = 0;
    t3->p_idx_buffer = nullptr;
    t3->p_vtx_buffer = nullptr;
    t3->buffer_state = UNALLOCATED;
    t3->p_temp_ib = nullptr;
    t3->p_temp_vb = nullptr;
    t3->temp_ib_size = 0;
    t3->temp_vb_size = 0;
    mPolyLineCtx[3].current_idx = 0;
    mPolyLineCtx[3].num_vtx = 0;
    mPolyLineCtx[3].max_vtx = 0;
    mPolyLineCtx[3].num_idx = 0;
    mPolyLineCtx[3].max_idx = 0;
    DrawCtx* t4 = mPolyLineCtx[4].p_ctx;
    t4->used = 0;
    t4->p_idx_buffer = nullptr;
    t4->p_vtx_buffer = nullptr;
    t4->buffer_state = UNALLOCATED;
    t4->p_temp_ib = nullptr;
    t4->p_temp_vb = nullptr;
    t4->temp_ib_size = 0;
    t4->temp_vb_size = 0;
    mPolyLineCtx[4].current_idx = 0;
    mPolyLineCtx[4].num_vtx = 0;
    mPolyLineCtx[4].max_vtx = 0;
    mPolyLineCtx[4].num_idx = 0;
    mPolyLineCtx[4].max_idx = 0;
    DrawCtx* t5 = mPolyLineCtx[5].p_ctx;
    t5->used = 0;
    t5->p_idx_buffer = nullptr;
    t5->p_vtx_buffer = nullptr;
    t5->buffer_state = UNALLOCATED;
    t5->p_temp_ib = nullptr;
    t5->p_temp_vb = nullptr;
    t5->temp_ib_size = 0;
    t5->temp_vb_size = 0;
    mPolyLineCtx[5].current_idx = 0;
    mPolyLineCtx[5].num_vtx = 0;
    mPolyLineCtx[5].max_vtx = 0;
    mPolyLineCtx[5].num_idx = 0;
    mPolyLineCtx[5].max_idx = 0;
}

s32 sGpuParticle::ContextParticle::allocateParticle(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    if (mDrawCtx[t0].buffer_state == UNALLOCATED) {
        u32 t1 = mMaxCapacity;
        s32 t2 = (sGpuParticle::mpInstance)->sGpuParticle::allocBuffer(&mDrawCtx[t0].p_vtx_buffer, t1 * 128u, &mDrawCtx[t0].vtx_buffer_ofs, &mDrawCtx[t0].p_idx_buffer, t1 * 10u, &mDrawCtx[t0].idx_buffer_ofs);
        if (t2 == 0) {
            if (mDrawCtx[t0].p_temp_vb != nullptr) {
                if (mDrawCtx[t0].p_temp_ib != nullptr) {
                    if (mDrawCtx[t0].temp_vb_size >= (t1 * 128u)) {
                        if (mDrawCtx[t0].temp_ib_size < (t1 * 10u)) {
                            s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                            mDrawCtx[t0].temp_vb_size = t1 * 128u;
                            mDrawCtx[t0].temp_ib_size = t1 * 10u;
                            if (t3 != 0) {
                                mDrawCtx[t0].buffer_state = NO_MEMORY;
                                return t3;
                            } else {
                                mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                                mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                                mDrawCtx[t0].buffer_state = READY;
                                mDrawCtx[t0].used = 0;
                                return 0;
                            }
                        } else {
                            mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                            mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                            mDrawCtx[t0].buffer_state = READY;
                            mDrawCtx[t0].used = 0;
                            return 0;
                        }
                    } else {
                        s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                        mDrawCtx[t0].temp_vb_size = t1 * 128u;
                        mDrawCtx[t0].temp_ib_size = t1 * 10u;
                        if (t3 != 0) {
                            mDrawCtx[t0].buffer_state = NO_MEMORY;
                            return t3;
                        } else {
                            mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                            mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                            mDrawCtx[t0].buffer_state = READY;
                            mDrawCtx[t0].used = 0;
                            return 0;
                        }
                    }
                } else {
                    s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                    mDrawCtx[t0].temp_vb_size = t1 * 128u;
                    mDrawCtx[t0].temp_ib_size = t1 * 10u;
                    if (t3 != 0) {
                        mDrawCtx[t0].buffer_state = NO_MEMORY;
                        return t3;
                    } else {
                        mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                        mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                        mDrawCtx[t0].buffer_state = READY;
                        mDrawCtx[t0].used = 0;
                        return 0;
                    }
                }
            } else {
                s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                mDrawCtx[t0].temp_vb_size = t1 * 128u;
                mDrawCtx[t0].temp_ib_size = t1 * 10u;
                if (t3 != 0) {
                    mDrawCtx[t0].buffer_state = NO_MEMORY;
                    return t3;
                } else {
                    mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                    mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                    mDrawCtx[t0].buffer_state = READY;
                    mDrawCtx[t0].used = 0;
                    return 0;
                }
            }
        } else {
            mDrawCtx[t0].buffer_state = NO_MEMORY;
            return t2;
        }
    } else {
        return 1;
    }
}

s32 sGpuParticle::ContextParticle::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    DrawCtx* p_ctx = &mDrawCtx[p_draw->mJobThreadIndex];
    if (p_ctx->used >= mMaxCapacity) {
        return 1;
    }
    
    Particle* t_particle = static_cast<Particle*>(p_ctx->p_current_ptr);
    t_particle[0] = particle;
    t_particle[0].texcoord_scale[0] = -32767;
    t_particle[0].texcoord_scale[1] = -32767;
    t_particle[1] = particle;
    t_particle[1].texcoord_scale[0] = 32767;
    t_particle[1].texcoord_scale[1] = -32767;
    t_particle[2] = particle;
    t_particle[2].texcoord_scale[0] = -32767;
    t_particle[2].texcoord_scale[1] = 32767;
    t_particle[3] = particle;
    t_particle[3].texcoord_scale[0] = 32767;
    t_particle[3].texcoord_scale[1] = 32767;
    
    t_particle += 4;
    ++p_ctx->used;
    p_ctx->p_current_ptr = t_particle;
    return 0;
}

s32 sGpuParticle::ContextPoint::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 0;
}

s32 sGpuParticle::ContextPoint::allocateParticle(cDraw* p_draw) {
    DrawCtx* p_ctx = &mDrawCtx[p_draw->getJobThreadIndex()];
    u32 max_v = mMaxCapacity * sizeof(sGpuParticle::Particle);
    if (p_ctx->buffer_state != UNALLOCATED) {
        return nPrim::PRIM_ERR_CRITICAL;
    }
    p_ctx->p_vtx_buffer = sGpuParticle::getInstance()->allocVertexBuffer(max_v, &p_ctx->vtx_buffer_ofs);
    if (p_ctx->p_vtx_buffer != nullptr) {
        bool recreate_temp = false;
        if (p_ctx->p_temp_vb == nullptr) {
            recreate_temp = true;
        }
        if (recreate_temp || p_ctx->temp_vb_size < max_v) {
            p_ctx->p_temp_vb = sGpuParticle::getInstance()->allocTemporaryVertexBuffer(max_v);
            p_ctx->temp_vb_size = max_v;
        }
        if (p_ctx->p_temp_vb == nullptr) {
            p_ctx->buffer_state = NO_MEMORY;
            return nPrim::PRIM_ERR_VB_MAX;
        }
    } else {
        p_ctx->buffer_state = NO_MEMORY;
        return nPrim::PRIM_ERR_VB_MAX;
    }
    p_ctx->p_current_ptr = p_ctx->p_temp_vb;
    p_ctx->buffer_state = READY;
    p_ctx->used = 0;
    return nPrim::PRIM_ERR_NONE;
}

s32 sGpuParticle::ContextPoint::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    DrawCtx* p_ctx = &mDrawCtx[p_draw->getJobThreadIndex()];
    if (p_ctx->used < mMaxCapacity) {
        sGpuParticle::Particle* t_particle = static_cast<sGpuParticle::Particle*>(p_ctx->p_current_ptr);
        *t_particle = particle;
        t_particle++;
        p_ctx->used++;
        p_ctx->p_current_ptr = t_particle;
        return nPrim::PRIM_ERR_NONE;
    }
    return nPrim::PRIM_ERR_CRITICAL;
}

s32 sGpuParticle::ContextLine::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 0;
}

s32 sGpuParticle::ContextLine::allocateParticle(cDraw* p_draw) {
    DrawCtx* p_ctx = &mDrawCtx[p_draw->getJobThreadIndex()];
    if (p_ctx->buffer_state != UNALLOCATED) {
        return nPrim::PRIM_ERR_CRITICAL;
    }
    u32 max_v = mMaxCapacity * 2 * sizeof(sGpuParticle::Particle);
    p_ctx->p_vtx_buffer = sGpuParticle::getInstance()->allocVertexBuffer(max_v, &p_ctx->vtx_buffer_ofs);
    if (p_ctx->p_vtx_buffer != nullptr) {
        bool recreate_temp = false;
        if (p_ctx->p_temp_vb == nullptr) {
            recreate_temp = true;
        }
        if (recreate_temp || p_ctx->temp_vb_size < max_v) {
            p_ctx->p_temp_vb = sGpuParticle::getInstance()->allocTemporaryVertexBuffer(max_v);
            p_ctx->temp_vb_size = max_v;
        }
        if (p_ctx->p_temp_vb == nullptr) {
            p_ctx->buffer_state = NO_MEMORY;
            return nPrim::PRIM_ERR_VB_MAX;
        }
    } else {
        p_ctx->buffer_state = NO_MEMORY;
        return nPrim::PRIM_ERR_VB_MAX;
    }
    p_ctx->p_current_ptr = p_ctx->p_temp_vb;
    p_ctx->buffer_state = READY;
    p_ctx->used = 0;
    return nPrim::PRIM_ERR_NONE;
}

s32 sGpuParticle::ContextLine::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::allocateParticle(cDraw* p_draw) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    return this->sGpuParticle::ContextInfParticle::drawParticleArray(p_draw, pass, 0u, num, material, depth);
}

s32 sGpuParticle::ContextPolyline::setParticle(cDraw* p_draw, const sGpuParticle::Particle* particle, u32 num, const nPrim::Rect& rect) {
    PolylineCtx* p_polyctx = &mPolyLineCtx[p_draw->getJobThreadIndex()];
    u32 pl_num = num * 2;
    u32 used_v = p_polyctx->num_vtx + pl_num;
    u32 used_i = p_polyctx->num_idx + pl_num + 1;
    if (used_v > p_polyctx->max_vtx) {
        return 4;
    }
    if (used_i > p_polyctx->max_idx) {
        return 7;
    }
    sGpuParticle::Particle* t_particle = static_cast<sGpuParticle::Particle*>(p_polyctx->p_ctx->p_current_ptr);
    MtVector4 tc1;
    MtVector4 tc2;
    MtVector4 dv;
    calcTexCoord(&tc1, &tc2, rect);
    dv = (tc2 - tc1) * (1.0f / (num - 1));
    for (u32 ui = 0; ui < num; ui++) {
        t_particle[0] = t_particle[1] = particle[ui];
        t_particle[0].pl_width = static_cast<s32>(t_particle[0].pl_scale);
        t_particle[1].pl_width = static_cast<s32>(t_particle[1].pl_scale);
        t_particle[0].pl_scale = -16.0f;
        t_particle[1].pl_scale = 16.0f;
        t_particle[0].setPolylineTexCoord(static_cast<s32>(tc1.x), static_cast<s32>(tc1.y));
        t_particle[1].setPolylineTexCoord(static_cast<s32>(tc1.z), static_cast<s32>(tc1.w));
        MtVector3 tangent;
        if (ui == 0) {
            tangent = MtVector3(particle[ui + 1].pos) - MtVector3(particle[ui].pos);
        } else if (ui == num - 1) {
            tangent = MtVector3(particle[ui].pos) - MtVector3(particle[ui - 1].pos);
        } else {
            MtVector3 up = particle[ui - 1].pos;
            MtVector3 u0 = particle[ui].pos;
            MtVector3 un = particle[ui + 1].pos;
            MtVector3 v1 = un - u0;
            MtVector3 v2 = u0 - up;
            tangent = v1 + v2;
        }
        tangent = tangent.normalize();
        t_particle[0].setPolylineTangent(tangent);
        t_particle[1].pl_tangent_x = t_particle[0].pl_tangent_x;
        t_particle[1].pl_tangent_y = t_particle[0].pl_tangent_y;
        t_particle[1].pl_tangent_z = t_particle[0].pl_tangent_z;
        *p_polyctx->p_ctx->p_current_idx = p_polyctx->current_idx;
        p_polyctx->p_ctx->p_current_idx++;
        p_polyctx->num_idx++;
        p_polyctx->current_idx++;
        *p_polyctx->p_ctx->p_current_idx = p_polyctx->current_idx;
        p_polyctx->p_ctx->p_current_idx++;
        p_polyctx->num_idx++;
        p_polyctx->current_idx++;
        tc1 += dv;
        t_particle += 2;
    }
    p_polyctx->num_vtx += pl_num;
    *p_polyctx->p_ctx->p_current_idx = 0xffff;
    p_polyctx->p_ctx->p_current_idx++;
    p_polyctx->num_idx++;
    p_polyctx->p_ctx->p_current_ptr = t_particle;
    p_polyctx->p_ctx->used++;
    return 0;
}

inline void* sGpuParticle::allocTemporaryVertexBuffer(u32 size) {
    void* ret = nullptr;
    if (mpPacketBuffer != nullptr) {
        lock();
        ret = mpPacketBuffer->allocTempVertexBuffer(size);
        unlock();
    }
    return ret;
}

inline void sGpuParticle::initialize(u32 vb_size, u32 ib_size, u32 tvb_size, u32 tib_size) {
    mpPacketBuffer = new PacketBuffer(vb_size, ib_size, tvb_size, tib_size);
    mVBSize = mpPacketBuffer->getVBSize();
    mIBSize = mpPacketBuffer->getIBSize();
    mTempVBSize = mpPacketBuffer->getTempVBSize();
    mTempIBSize = mpPacketBuffer->getTempIBSize();
    mTotalVBSize = mVBSize * 3;
    mTotalIBSize = mIBSize * 3;
}

inline sGpuParticle::Context::Context(sGpuParticle::Context::MODE mode, u32 max_num) : mpNext(nullptr), mpPrev(nullptr), mMode(mode), mMaxCapacity(max_num), mNewMaxCapacity(0) {
    // unproven
    for (u32 t1 = 0; t1 < 6; t1++) {
        DrawCtx* t2 = &mDrawCtx[t1];
        t2->p_texture = nullptr;
        t2->used = 0;
        t2->p_idx_buffer = nullptr;
        t2->p_vtx_buffer = nullptr;
        t2->buffer_state = UNALLOCATED;
        t2->p_temp_ib = nullptr;
        t2->p_temp_vb = nullptr;
        t2->temp_ib_size = 0;
        t2->temp_vb_size = 0;
        t2->drawn = 0;
    }
}

inline void sGpuParticle::Context::reset(sGpuParticle::Context::DrawCtx* p_ctx, bool release_temp) {
    // unproven
    p_ctx->used = 0;
    p_ctx->p_idx_buffer = nullptr;
    p_ctx->p_vtx_buffer = nullptr;
    p_ctx->buffer_state = UNALLOCATED;
    if (release_temp) {
        p_ctx->p_temp_ib = nullptr;
        p_ctx->p_temp_vb = nullptr;
        p_ctx->temp_ib_size = 0;
        p_ctx->temp_vb_size = 0;
    }
}

inline sGpuParticle::StaticBuffer::StaticBuffer(u32 vb_size, u32 ib_size) : mpVertexBuffer(nullptr), mpIndexBuffer(nullptr), mpTempVertexBuffer(nullptr), mTempVertexBufferSize(vb_size), mpTempIndexBuffer(nullptr), mTempIndexBufferSize(ib_size) {
    // unproven
    mpVertexBuffer = new (16u) nDraw::VertexBuffer(mTempVertexBufferSize, nDraw::USAGE_DEFAULT, nullptr);
    mpIndexBuffer = new (16u) nDraw::IndexBuffer(mTempIndexBufferSize, nDraw::USAGE_DEFAULT, nullptr);
}

inline void* sGpuParticle::StaticBuffer::mapIndexBuffer() {
    if (mpTempIndexBuffer == nullptr) {
        mpTempIndexBuffer = MtMemory::getAllocator(7)->memAlloc(mTempIndexBufferSize, 16u);
        memset(mpTempIndexBuffer, 0, mTempIndexBufferSize);
    }
    return mpTempIndexBuffer;
}

inline void* sGpuParticle::StaticBuffer::mapVertexBuffer() {
    if (mpTempVertexBuffer == nullptr) {
        mpTempVertexBuffer = MtMemory::getAllocator(7)->memAlloc(mTempVertexBufferSize, 16u);
        memset(mpTempVertexBuffer, 0, mTempVertexBufferSize);
    }
    return mpTempVertexBuffer;
}

inline sGpuParticle::StaticBuffer::~StaticBuffer() {
    // unproven
    if (mpVertexBuffer != nullptr) {
        mpVertexBuffer->release();
        mpVertexBuffer = nullptr;
    }
    if (mpIndexBuffer != nullptr) {
        mpIndexBuffer->release();
        mpIndexBuffer = nullptr;
    }
    if (mpTempVertexBuffer != nullptr) {
        MtMemory::getAllocator(7)->memFree(mpTempVertexBuffer);
        mpTempVertexBuffer = nullptr;
    }
    if (mpTempIndexBuffer != nullptr) {
        MtMemory::getAllocator(7)->memFree(mpTempIndexBuffer);
        mpTempIndexBuffer = nullptr;
    }
}

