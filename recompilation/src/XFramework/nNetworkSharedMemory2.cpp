// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "nNetworkSharedMemory2.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStlAllocator.h"
#include "../MT/MtStlCustom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "nNetworkCoder.h"
#include "nNetworkSession.h"
#include "nNetworkSessionListener.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetwork::nSharedMemory2::CNode::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::nSharedMemory2::CNode;
}

MtObject* nNetwork::nSharedMemory2::CConsistentHash::MyDTI::newInstance() const {
    return new (16u) nNetwork::nSharedMemory2::CConsistentHash;
}

MtObject* nNetwork::nSharedMemory2::CProtocol::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::nSharedMemory2::CProtocol;
}

MtObject* nNetwork::nSharedMemory2::Object::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::nSharedMemory2::Object;
}

void* nNetwork::nSharedMemory2::Object::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::nSharedMemory2::Object::DTI)->memAlloc(sz, align, ::nNetwork::nSharedMemory2::Object::DTI.mID);
}

MtObject* nNetwork::nSharedMemory2::CRecord::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::nSharedMemory2::CRecord;
}

void nNetwork::nSharedMemory2::CSessionListener::onLeaveMember(s32 index, MtNetSession::Member* member) {
    if (mpParent->mRecordMap.mListNum != 0) {
        unsigned int i0_3 = 0;
        nNetwork::nSharedMemory2::Object* v0_5 = mpParent;
        const MtDTI* v1_0;
        for (;;) {
            MtObject* v1_9 = v0_5->mRecordMap.at(i0_3);
            const MtDTI& t0 = v1_9->getDTI();
            MT_CTSTR v1_1 = ::nNetwork::nSharedMemory2::CRecord::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v1_9 != nullptr) {
                        nNetwork::nSharedMemory2::CRecord* pRecord = static_cast<nNetwork::nSharedMemory2::CRecord*>(v1_9);
                        if (pRecord->mLock == index) {
                            pRecord->mLock = -1;
                            mpParent->checkReqLockList();
                        }
                    }
                    break;
                }
            }
            if ((i0_3 + 1u) < mpParent->mRecordMap.mListNum) {
                i0_3 += 1u;
                v0_5 = mpParent;
            } else {
                break;
            }
        }
    }
}

void nNetwork::nSharedMemory2::Object::checkReqLockList() {
    MtStlList<ReqLock, MtStlAllocator<ReqLock> >::iterator itr_end = mLockReqList.end();
    for (MtStlList<ReqLock, MtStlAllocator<ReqLock> >::iterator itr = mLockReqList.begin(); itr != itr_end; ++itr) {
        CRecord* pRecord = static_cast<CRecord*>(mRecordMap.pop(itr->mKey)->cast(CRecord::DTI));
        if (pRecord != nullptr && pRecord->getLock() == -1) {
            pRecord->setLock(itr->mSrc);
            MtMemoryStream stream(0x1000, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr);
            convert(stream, itr->mKey, itr->mReqSeq, MSG_KIND_REQ_SUCCESS);
            mpProtocol->put(reinterpret_cast<char*>(stream.mBuffer), stream.getPosition(), itr->mSrc, pRecord->getReliable());
            mLockReqList.erase(itr);
        }
    }
}

void nNetwork::nSharedMemory2::CSessionListener::onHostMemberChange(s32 index, MtNetSession::Member* member) {
    if (sNetwork::getInstance()->getSessionDatabase()->getSelfIndex() != index) {
        return;
    }
    for (u32 i = 0; i < mpParent->mRecordMap.size(); i++) {
        MtObject* pobj = mpParent->mRecordMap.at(i);
        if (!pobj->isKindOf(CRecord::DTI)) {
            continue;
        }
        CRecord* pRecord = static_cast<CRecord*>(pobj);
        if (pRecord != nullptr) {
            mpParent->mirror(index, pRecord->getName(), pRecord);
        }
    }
}

void nNetwork::nSharedMemory2::Object::mirror(s32 dst_index, MtString key, nNetwork::nSharedMemory2::CRecord* record) {
    if (record->getNode()->getMemberId() != sNetwork::getInstance()->getSessionDatabase()->getSelfIndex()) {
        return;
    }
    MtMemoryStream stream(0x1000, 6, nullptr);
    convert(stream, key, 0, MSG_KIND_REQ_MIRROR);
    record->serialize(stream);
    mpProtocol->put(reinterpret_cast<char*>(stream.mBuffer), stream.getPosition(), dst_index, record->getReliable());
}

nNetwork::nSharedMemory2::Object::~Object() {
    if (mInit) {
        if (mCHash.mInit) {
            mCHash.clear();
            mCHash.mInit = false;
        }
        CProtocol* t1 = mpProtocol;
        if (t1->mInit) {
            sNetwork::getInstance()->clearReceiveCallback(t1->mCallbackIndex);
            t1->mInit = false;
        }
        if (mpProtocol != nullptr) {
            delete mpProtocol;
            mpProtocol = nullptr;
        }
        mInit = false;
    }
    sNetwork::getInstance()->getSession()->removeListener(&mSessionListener);
}

void nNetwork::nSharedMemory2::Object::final() {
    if (mInit) {
        if (mCHash.mInit) {
            mCHash.clear();
            mCHash.mInit = false;
        }
        CProtocol* t1 = mpProtocol;
        if (t1->mInit) {
            sNetwork::getInstance()->clearReceiveCallback(t1->mCallbackIndex);
            t1->mInit = false;
        }
        if (mpProtocol != nullptr) {
            delete mpProtocol;
            mpProtocol = nullptr;
        }
        mInit = false;
    }
}

void nNetwork::nSharedMemory2::Object::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mInit", &mInit, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mType", &mType, 1u, 0u);
}

MtUI* nNetwork::nSharedMemory2::Object::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

bool nNetwork::nSharedMemory2::Object::init(s32 type) {
    if (mInit) {
        return false;
    }
    mCHash.init(50);
    mLockReqList.clear();
    mpProtocol = new (16u) CProtocol(this);
    mpProtocol->init();
    mType = type;
    mRequestSeq = 0;
    mInit = true;
    return true;
}

void nNetwork::nSharedMemory2::Object::convert(MtMemoryStream& stream, MtString key, u32 req_seq, s32 msg_kind) {
    Coder coder(stream);
    coder.writeU32(req_seq);
    
    // workaround
    auto* const t1 = reinterpret_cast<u8*>(&coder);
    auto& t2 = *reinterpret_cast<MtStream* const*>(t1 + 0x8);
    auto& t3 = *reinterpret_cast<bool*>(t1 + 0x3d);
    
    u8 t4[1] = {static_cast<u8>(msg_kind)};
    if (!t3 && t2->getLength() < t2->getPosition() + 1u) {
        t3 = true;
    } else {
        t2->write(t4, sizeof(t4));
    }
    
    t4[0] = static_cast<u8>(key.length());
    if (!t3 && t2->getLength() < t2->getPosition() + 1u) {
        t3 = true;
    } else {
        t2->write(t4, sizeof(t4));
    }
    
    const auto t5 = key.ptr();
    const u32 t6 = key.length();
    if (!t3 && t2->getLength() < t2->getPosition() + t6) {
        t3 = true;
    } else {
        t2->write(t5, t6);
    }
}

__attribute__((weak)) void nNetwork::nSharedMemory2::Object::receive(s32 src_index, const void* data, u32 data_size) {
    DDON_STUB("nNetwork::nSharedMemory2::Object::receive")
    /* stub */
}

void nNetwork::nSharedMemory2::CProtocol::get(s32 src_index, const void* data, u32 data_size) {
    if (!mInit) {
        return;
    }
    if (mpParent == nullptr) {
        return;
    }
    mpParent->receive(src_index, data, data_size);
}

const MtDTI& nNetwork::nSharedMemory2::Object::getDTI() const {
    return nNetwork::nSharedMemory2::Object::DTI;
}

void nNetwork::nSharedMemory2::CConsistentHash::clear() {
    for (u32 i = 0; i < mCircle.size(); i++) {
        nNetwork::nSharedMemory2::CNode* node = static_cast<nNetwork::nSharedMemory2::CNode*>(mCircle.at(i));
        char str[256];
        sprintf(str, "shm_node_no_%d\n", node->getMemberId());
        for (u32 j = 0; j < mNumberOfReplicas; j++) {
            MtString name;
            name.format("%s%d", str, j);
            mCircle.erase(name);
        }
        delete node;
    }
    mCircle.clear();
}

const MtDTI& nNetwork::nSharedMemory2::CProtocol::getDTI() const {
    return nNetwork::nSharedMemory2::CProtocol::DTI;
}

const MtDTI& nNetwork::nSharedMemory2::CConsistentHash::getDTI() const {
    return nNetwork::nSharedMemory2::CConsistentHash::DTI;
}

const MtDTI& nNetwork::nSharedMemory2::CRecord::getDTI() const {
    return nNetwork::nSharedMemory2::CRecord::DTI;
}

const MtDTI& nNetwork::nSharedMemory2::CNode::getDTI() const {
    return nNetwork::nSharedMemory2::CNode::DTI;
}

inline nNetwork::nSharedMemory2::CNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nSharedMemory2::CNode::MyDTI nNetwork::nSharedMemory2::CNode::DTI("nNetwork::nSharedMemory2::CNode", &::MtObject::DTI, 16ul, 0u, 0u);

inline nNetwork::nSharedMemory2::CConsistentHash::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nSharedMemory2::CConsistentHash::MyDTI nNetwork::nSharedMemory2::CConsistentHash::DTI("nNetwork::nSharedMemory2::CConsistentHash", &::MtObject::DTI, 18472ul, 0u, 0u);

inline nNetwork::nSharedMemory2::CProtocol::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nSharedMemory2::CProtocol::MyDTI nNetwork::nSharedMemory2::CProtocol::DTI("nNetwork::nSharedMemory2::CProtocol", &::MtObject::DTI, 24ul, 0u, 0u);

inline nNetwork::nSharedMemory2::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nSharedMemory2::Object::MyDTI nNetwork::nSharedMemory2::Object::DTI("nNetwork::nSharedMemory2::Object", &::MtObject::DTI, 37048ul, 0u, 0u);

inline nNetwork::nSharedMemory2::CRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nSharedMemory2::CRecord::MyDTI nNetwork::nSharedMemory2::CRecord::DTI("nNetwork::nSharedMemory2::CRecord", &::MtObject::DTI, 32ul, 0u, 0u);

inline void* nNetwork::nSharedMemory2::CConsistentHash::operator new(size_t sz, u32 align) {
    // unproven
    return ::nNetwork::nSharedMemory2::CConsistentHash::getAllocator()->memAlloc(sz, align, ::nNetwork::nSharedMemory2::CConsistentHash::DTI.getID());
}

inline bool nNetwork::nSharedMemory2::CProtocol::init() {
    // unproven
    if (mpParent->mType == Object::TYPE_STAR) {
        mCallbackIndex = 5;
    } else {
        mCallbackIndex = 6;
    }
    sNetwork::getInstance()->setReceiveCallback(mCallbackIndex, this, static_cast<sNetwork::RECEIVE_CALLBACK>(&CProtocol::get));
    mInit = true;
    return true;
}

inline void nNetwork::nSharedMemory2::CProtocol::put(char* buff, s32 size, s32 dst_index, bool reliable) {
    if (mInit) {
        if (reliable) {
            sNetwork::getInstance()->getSession()->put(buff, size, dst_index, sNetwork::RELIABLE, mCallbackIndex);
        } else {
            sNetwork::getInstance()->getSession()->put(buff, size, dst_index, sNetwork::UNRELIABLE, mCallbackIndex);
        }
    }
}

