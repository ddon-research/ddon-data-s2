// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkService.h"
#include "../MT/MtDTI.h"
#include "../MT/MtNetContext.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nNetworkRanking.h"
#include "nNetworkSession.h"
#include "nNetworkSessionDriver.h"
#include "nNetworkStorage.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Context::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Context::MyDTI nNetwork::Context::DTI("nNetwork::Context", &::MtObject::DTI, 632ul, 0u, 0u);

MtObject* nNetwork::Context::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Context;
}

nNetwork::Context::Context() {
    mpContext = nullptr;
    mState = STATE_NULL;
    mService = 0;
    mOption = 0;
    mReqLevel = 2;
    mUserIndex = 0;
    memset(&mInviteSessionInfo, 0, sizeof(mInviteSessionInfo) + sizeof(mInviteError));
    mServiceError.mNative = 0;
    mServiceError.mNo = 0;
    mServiceError.mCause = 0;
    mpFriendList = nullptr;
    mStart = false;
    mFinal = false;
    mIsFriendListChange = false;
    mIsSignInChange = false;
    mInviteState = INVITE_NOT_ACCEPT;
    mReqStart = 0;
    mReqFinal = 0;
}

void nNetwork::Context::reset() {
    if (mpContext != nullptr) {
        delete mpContext;
        mpContext = nullptr;
    }
    mpFriendList = nullptr;
    memset(&mServiceError, 0, sizeof(mServiceError));
    mReqStart = 0;
    mReqFinal = 0;
    mStart = false;
    mFinal = false;
    mIsFriendListChange = false;
    mIsSignInChange = false;
    mInviteState = INVITE_NOT_ACCEPT;
    memset(&mInviteSessionInfo, 0, sizeof(mInviteSessionInfo) + sizeof(mInviteError));
    if (mState != STATE_NULL) {
        sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, mState = STATE_NULL, nullptr);
    }
}

nNetwork::Context::~Context() {
}

void nNetwork::Context::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Bootup", static_cast<MT_MFUNC>(&::nNetwork::Context::bootup), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Shutdown", static_cast<MT_MFUNC>(&::nNetwork::Context::shutdown), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mService", &mService, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOption", &mOption, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUserIndex", &mUserIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mReqLevel", &mReqLevel, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mServiceError.mNo", &mServiceError.mNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mServiceError.mCause", &mServiceError.mCause, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mServiceError.mNative", &mServiceError.mNative, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsFriendListChange", &mIsFriendListChange, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsSignInChange", &mIsSignInChange, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInviteState", &mInviteState, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpContext", reinterpret_cast<MtObject* *>(&mpContext), 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpFriendList", reinterpret_cast<MtObject* *>(&mpFriendList), 3u, 0u);
}

void nNetwork::Context::bootup() {
    if (mState == STATE_SHUTDOWN || mState == STATE_ERROR) {
        return;
    }
    if (mpContext == nullptr) {
        init();
        if (mpContext == nullptr) {
            return;
        }
    }
    if (mReqLevel == 0) {
        if (mState == STATE_NONE || mState == STATE_SHUTDOWN || mState == STATE_ERROR) {
            return;
        }
        if (mpContext != nullptr && mpContext->isFatal()) {
            return;
        }
        mState = STATE_NONE;
        sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, STATE_NONE, nullptr);
    } else {
        mServiceError.mNative = 0;
        mServiceError.mNo = 0;
        mServiceError.mCause = 0;
        if (mState == STATE_SHUTDOWN || mState == STATE_ERROR) {
            return;
        }
        if (mpContext != nullptr && mpContext->isFatal()) {
            return;
        }
        mState = STATE_BOOTUP;
        sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, STATE_BOOTUP, nullptr);
    }
}

void nNetwork::Context::shutdown() {
    if (mState == 0) {
        return;
    }
    if (mState != 5) {
        if (mpContext != nullptr) {
            mpContext->isFatal();
        }
        mState = 5;
        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 5, static_cast<const MtNetError*>(nullptr));
    }
}

MtUI* nNetwork::Context::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::Context::move() {
    mIsFriendListChange = false;
    mIsSignInChange = false;
    if (mpContext != nullptr) {
        mpContext->move();
        if (mpContext->isFatal()) {
            mStart = false;
            if (mState != STATE_ERROR) {
                MtNetError err;
                mpContext->getFatal(&err);
                if (static_cast<u32>(mState - STATE_SHUTDOWN) >= 2) {
                    if (mpContext != nullptr) {
                        mpContext->isFatal();
                    }
                    mServiceError = err;
                    mState = STATE_ERROR;
                    sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, STATE_ERROR, &err);
                }
            }
            if (static_cast<u32>(mInviteState - INVITE_IN_PROGRESS) <= 1) {
                MtNetError err;
                mpContext->getFatal(&err);
                mInviteState = INVITE_FAILURE;
                mInviteError = err;
            }
        }
        if (mIsSignInChange) {
            if (static_cast<u32>(mInviteState - INVITE_IN_PROGRESS) <= 1) {
                if (mpContext->getSignInLevel() == 1) {
                    mInviteState = INVITE_FAILURE;
                    mInviteError = mSignInError;
                }
                if (mpContext->getSignInLevel() == 0) {
                    mInviteState = INVITE_NOT_ACCEPT;
                    memset(&mInviteSessionInfo, 0, sizeof(mInviteSessionInfo) + sizeof(mInviteError));
                }
            }
        }
    }
    switch (mState) {
    case STATE_BOOTUP:
        if (mReqStart == 0) {
            mpContext->reqStart(&mReqStart, mReqLevel);
            mFinal = true;
        }
        break;
    case STATE_ERROR:
        tryFinal();
        break;
    case STATE_SHUTDOWN:
        tryFinal();
        if (!mFinal) {
            if (mpContext != nullptr) {
                delete mpContext;
                mpContext = nullptr;
            }
            memset(&mInviteSessionInfo, 0, sizeof(mInviteSessionInfo) + sizeof(mInviteError));
            mServiceError.mNative = 0;
            mServiceError.mNo = 0;
            mServiceError.mCause = 0;
            mpFriendList = nullptr;
            mStart = false;
            mFinal = false;
            mIsFriendListChange = false;
            mIsSignInChange = false;
            mInviteState = INVITE_NOT_ACCEPT;
            mReqStart = 0;
            mReqFinal = 0;
            if (mState != STATE_NULL) {
                sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, mState = STATE_NULL, nullptr);
            }
        }
        break;
    }
}

void nNetwork::Context::tryFinal() {
    if (mpContext == nullptr) {
        return;
    }
    bool ready = true;
    Session* t0 = sNetwork::getInstance()->getSession();
    if (t0 != nullptr && t0->mDriver.mState != Session::STATE_DEAD && t0->mUserIndex == mUserIndex) {
        if (t0->mDriver.mState != Session::STATE_FINAL) {
            t0->mDriver.tryFinal();
        }
        ready = false;
    }
    if (sNetwork::getInstance()->getRanking() != nullptr) {
        if (sNetwork::getInstance()->getRanking()->mpDriver != nullptr) {
            if (sNetwork::getInstance()->getRanking()->mUserIndex == mUserIndex) {
                if (sNetwork::getInstance()->getRanking()->mState == nRanking::Object::STATE_WAIT) {
                    sNetwork::getInstance()->getRanking()->kill();
                } else {
                    ready = false;
                }
            }
        }
    }
    if (sNetwork::getInstance()->getStorage() != nullptr) {
        if (!sNetwork::getInstance()->getStorage()->autoFinal(mpContext)) {
            ready = false;
        }
    }
    if (ready && mFinal && mReqFinal == 0) {
        mpContext->reqFinalize(&mReqFinal);
    }
}

void nNetwork::Context::updateServiceState(s32 level, MtNetError* net_err) {
    if (mStart) {
        if (level < mpContext->getSignInLevel()) {
            if (level >= mReqLevel) {
                if (mReqLevel != 2) {
                    if (mReqLevel == 1) {
                        if (static_cast<unsigned int>(mState) <= 6) {
                            if (((104u >> (mState & 31)) & 1u) == 0) {
                                if (mpContext != nullptr) {
                                    if (!mpContext->isFatal()) {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 3;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                    }
                                } else {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 3;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                }
                            }
                        } else {
                            if (mpContext != nullptr) {
                                if (!mpContext->isFatal()) {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 3;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                }
                            } else {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 3;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                            }
                        }
                    } else {
                        if (mReqLevel == 0) {
                            if (static_cast<unsigned int>(mState) <= 6) {
                                if (((100u >> (mState & 31)) & 1u) == 0) {
                                    if (mpContext != nullptr) {
                                        if (!mpContext->isFatal()) {
                                            if (net_err != nullptr) {
                                                mServiceError = *net_err;
                                            }
                                            mState = 2;
                                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                        }
                                    } else {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 2;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                    }
                                }
                            } else {
                                if (mpContext != nullptr) {
                                    if (!mpContext->isFatal()) {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 2;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                    }
                                } else {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 2;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                }
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned int>(mState - 4) > 2) {
                        if (mpContext != nullptr) {
                            if (!mpContext->isFatal()) {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 4;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                            }
                        } else {
                            if (net_err != nullptr) {
                                mServiceError = *net_err;
                            }
                            mState = 4;
                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                        }
                    }
                }
            } else {
                mReqLevel = level;
                if (level != 2) {
                    if (level == 1) {
                        if (static_cast<unsigned int>(mState) <= 6) {
                            if (((104u >> (mState & 31)) & 1u) == 0) {
                                if (mpContext != nullptr) {
                                    if (!mpContext->isFatal()) {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 3;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                    }
                                } else {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 3;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                }
                            }
                        } else {
                            if (mpContext != nullptr) {
                                if (!mpContext->isFatal()) {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 3;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                }
                            } else {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 3;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                            }
                        }
                    } else {
                        if (level == 0) {
                            if (static_cast<unsigned int>(mState) <= 6) {
                                if (((100u >> (mState & 31)) & 1u) == 0) {
                                    if (mpContext != nullptr) {
                                        if (!mpContext->isFatal()) {
                                            if (net_err != nullptr) {
                                                mServiceError = *net_err;
                                            }
                                            mState = 2;
                                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                        }
                                    } else {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 2;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                    }
                                }
                            } else {
                                if (mpContext != nullptr) {
                                    if (!mpContext->isFatal()) {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 2;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                    }
                                } else {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 2;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                }
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned int>(mState - 4) > 2) {
                        if (mpContext != nullptr) {
                            if (!mpContext->isFatal()) {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 4;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                            }
                        } else {
                            if (net_err != nullptr) {
                                mServiceError = *net_err;
                            }
                            mState = 4;
                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                        }
                    }
                }
            }
        } else {
            s32 t0 = mpContext->getSignInLevel();
            if (t0 < mReqLevel) {
                mReqLevel = t0;
            }
            if (mReqLevel != 2) {
                if (mReqLevel == 1) {
                    if (static_cast<unsigned int>(mState) <= 6) {
                        if (((104u >> (mState & 31)) & 1u) == 0) {
                            if (mpContext != nullptr) {
                                if (!mpContext->isFatal()) {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 3;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                                }
                            } else {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 3;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                            }
                        }
                    } else {
                        if (mpContext != nullptr) {
                            if (!mpContext->isFatal()) {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 3;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                            }
                        } else {
                            if (net_err != nullptr) {
                                mServiceError = *net_err;
                            }
                            mState = 3;
                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 3, net_err);
                        }
                    }
                } else {
                    if (mReqLevel == 0) {
                        if (static_cast<unsigned int>(mState) <= 6) {
                            if (((100u >> (mState & 31)) & 1u) == 0) {
                                if (mpContext != nullptr) {
                                    if (!mpContext->isFatal()) {
                                        if (net_err != nullptr) {
                                            mServiceError = *net_err;
                                        }
                                        mState = 2;
                                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                    }
                                } else {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 2;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                }
                            }
                        } else {
                            if (mpContext != nullptr) {
                                if (!mpContext->isFatal()) {
                                    if (net_err != nullptr) {
                                        mServiceError = *net_err;
                                    }
                                    mState = 2;
                                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                                }
                            } else {
                                if (net_err != nullptr) {
                                    mServiceError = *net_err;
                                }
                                mState = 2;
                                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                            }
                        }
                    }
                }
            } else {
                if (static_cast<unsigned int>(mState - 4) > 2) {
                    if (mpContext != nullptr) {
                        if (!mpContext->isFatal()) {
                            if (net_err != nullptr) {
                                mServiceError = *net_err;
                            }
                            mState = 4;
                            (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                        }
                    } else {
                        if (net_err != nullptr) {
                            mServiceError = *net_err;
                        }
                        mState = 4;
                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 4, net_err);
                    }
                }
            }
        }
    } else {
        if (static_cast<unsigned int>(mState) <= 6) {
            if (((100u >> (mState & 31)) & 1u) == 0) {
                if (mpContext != nullptr) {
                    if (!mpContext->isFatal()) {
                        if (net_err != nullptr) {
                            mServiceError = *net_err;
                        }
                        mState = 2;
                        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                    }
                } else {
                    if (net_err != nullptr) {
                        mServiceError = *net_err;
                    }
                    mState = 2;
                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                }
            }
        } else {
            if (mpContext != nullptr) {
                if (!mpContext->isFatal()) {
                    if (net_err != nullptr) {
                        mServiceError = *net_err;
                    }
                    mState = 2;
                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
                }
            } else {
                if (net_err != nullptr) {
                    mServiceError = *net_err;
                }
                mState = 2;
                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 2, net_err);
            }
        }
    }
}

void nNetwork::Context::onNtcDestruct() {
}

void nNetwork::Context::onNtcFriendListChange(MtNetFriendList* friend_list) {
    mIsFriendListChange = true;
    mpFriendList = friend_list;
}

void nNetwork::Context::onNtcInviteAccept() {
    mInviteState = 1;
}

void nNetwork::Context::onNtcInviteAcceptSucceed(MtNetSessionInfo* info) {
    mInviteState = 2;
    ::memcpy(static_cast<void*>(&mInviteSessionInfo), static_cast<const void*>(info), 520ul);
}

void nNetwork::Context::onNtcInviteAcceptFail(MtNetError* net_err) {
    mInviteState = 3;
    mInviteError = *net_err;
}

void nNetwork::Context::onNtcSignInChange(s32 sign_in_level, MtNetError* net_err) {
    mIsSignInChange = true;
    (::sNetwork::mpInstance)->::sNetwork::procError(net_err);
    if (net_err != nullptr) {
        mSignInError = *net_err;
        if (mState == 1) {
            if (mpContext != nullptr) {
                if (!mpContext->isFatal()) {
                    mServiceError = *net_err;
                    mState = 1;
                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 1, net_err);
                }
            } else {
                mServiceError = *net_err;
                mState = 1;
                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 1, net_err);
            }
        } else {
            updateServiceState(sign_in_level, net_err);
        }
    } else {
        if (mState == 1) {
            if (mpContext != nullptr) {
                if (!mpContext->isFatal()) {
                    mState = 1;
                    (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 1, net_err);
                }
            } else {
                mState = 1;
                (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 1, net_err);
            }
        } else {
            updateServiceState(sign_in_level, net_err);
        }
    }
}

void nNetwork::Context::onAnsStartSucceed(u32 req_seq, s32 sign_in_level) {
    mReqStart = 0;
    mStart = true;
    updateServiceState(sign_in_level, static_cast<MtNetError*>(nullptr));
}

void nNetwork::Context::onAnsStartFail(u32 req_seq, MtNetError* net_err) {
    (::sNetwork::mpInstance)->::sNetwork::procError(net_err);
    mReqStart = 0;
    if (static_cast<unsigned int>(mState - 5) > 1) {
        if (mpContext != nullptr) {
            mpContext->isFatal();
        }
        if (net_err != nullptr) {
            mServiceError = *net_err;
        }
        mState = 6;
        (::sNetwork::mpInstance)->::sNetwork::notifyServiceStateChange(mUserIndex, 6, net_err);
    }
}

void nNetwork::Context::onAnsFinalize(u32 req_seq) {
    mFinal = false;
}

const MtDTI& nNetwork::Context::getDTI() const {
    return nNetwork::Context::DTI;
}

inline void nNetwork::Context::init() {
    mpContext = MtNetCore::getInstance()->newContext(mUserIndex, mService, mOption);
    if (mpContext != nullptr) {
        mpFriendList = mpContext->getFriendList();
        mpContext->addListener(this);
        mIsSignInChange = true;
    } else {
        MtNetError err;
        err.mNo = 0x80000013;
        err.mCause = 0;
        err.mNative = 0x80000000;
        if (mState != STATE_ERROR && mState != STATE_SHUTDOWN) {
            mServiceError = err;
            mState = STATE_ERROR;
            sNetwork::getInstance()->notifyServiceStateChange(mUserIndex, STATE_ERROR, &err);
        }
    }
}

