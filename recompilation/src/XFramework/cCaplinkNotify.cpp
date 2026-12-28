// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkNotify.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::NotifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::NotifyReqCtx::MyDTI nCaplink::NotifyReqCtx::DTI("NotifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 264ul, 0u, 0u);

MtObject* nCaplink::NotifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::NotifyReqCtx;
}

void* nCaplink::NotifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::NotifyReqCtx::DTI.mID);
}

nCaplink::NotifyReqCtx::NotifyReqCtx() : nCaplink::HttpRequestContext(0x47) {
    mFriendFromDatetime = "2014-03-05 20:20:00";
    mFriendTagContentFromDatetime = "2014-03-05 20:20:00";
    mFriendTagFreeFromDatetime = "2014-03-05 20:20:00";
    mFriendRequestReceiveFromDatetime = "2014-03-05 20:20:00";
    mTagFromDatetime = "2014-03-05 20:20:00";
    mContentInviteFromDatetime = "2014-03-05 20:20:00";
    mStampFromDatetime = "2014-03-05 20:20:00";
    mContentFromDatetime = "2014-03-05 20:20:00";
    mResourcePresetFromDatetime = "2014-03-05 20:20:00";
    mProfileFromDatetime = "2014-03-05 20:20:00";
}

nCaplink::NotifyReqCtx::NotifyReqCtx(MT_CTSTR friend_from_datetime, MT_CTSTR friend_tag_content_from_datetime, MT_CTSTR friend_tag_free_from_datetime, MT_CTSTR friend_request_receive_from_datetime, MT_CTSTR tag_from_datetime, MT_CTSTR content_invite_from_datetime, MT_CTSTR stamp_from_datetime, MT_CTSTR content_from_datetime, MT_CTSTR resource_preset_from_datetime, MT_CTSTR profile_from_datetime) : nCaplink::HttpRequestContext(71) {
    mFriendFromDatetime = friend_from_datetime;
    mFriendTagContentFromDatetime = friend_tag_content_from_datetime;
    mFriendTagFreeFromDatetime = friend_tag_free_from_datetime;
    mFriendRequestReceiveFromDatetime = friend_request_receive_from_datetime;
    mTagFromDatetime = tag_from_datetime;
    mContentInviteFromDatetime = content_invite_from_datetime;
    mStampFromDatetime = stamp_from_datetime;
    mContentFromDatetime = content_from_datetime;
    mResourcePresetFromDatetime = resource_preset_from_datetime;
    mProfileFromDatetime = profile_from_datetime;
}

void nCaplink::NotifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::NotifyAns* pListener = static_cast<nCaplink::NotifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::NotifyAns* pListener = static_cast<nCaplink::NotifyAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setFriendTotal(mFriendTotal);
                    pListener->setFriendTagContentTotal(mFriendTagContentTotal);
                    pListener->setFriendTagFreeTotal(mFriendTagFreeTotal);
                    pListener->setFriendRequestReceiveTotal(mFriendRequestReceiveTotal);
                    pListener->setTagTotal(mTagTotal);
                    pListener->setContentInviteTotal(mContentInviteTotal);
                    pListener->setLastPostId(mLastPostId);
                    pListener->setAppNotifyTotal(mAppNotifyTotal);
                    pListener->setStampTotal(mStampTotal);
                    pListener->setStampUpdate(mStampUpdate);
                    pListener->setContentTotal(mContentTotal);
                    pListener->setContentUpdate(mContentUpdate);
                    pListener->setResourcePresetTotal(mResourcePresetTotal);
                    pListener->setResourcePresetUpdate(mResourcePresetUpdate);
                    pListener->setProfileUpdate(mProfileUpdate);
                    pListener->setNextDatetime(mNextDatetime.ptr());
                    pListener->setInterval(mInterval);
                    pListener->setMantenanceFromDatetime(mMantenanceFromDatetime.ptr());
                } else {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                    pListener->setError(2, mCode, mDetailMessage.ptr());
                }
            }
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_ERROR: {
        nCaplink::NotifyAns* pListener = static_cast<nCaplink::NotifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::NotifyAns* pListener = static_cast<nCaplink::NotifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::NotifyReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mFriendFromDatetime.length() != 0) {
            data += tmp.format("friend_from_datetime=%s", mFriendFromDatetime.ptr());
            index_num++;
        }
        if (mFriendTagContentFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("friend_tag_content_from_datetime=%s", mFriendTagContentFromDatetime.ptr());
            index_num++;
        }
        if (mFriendTagFreeFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("friend_tag_free_from_datetime=%s", mFriendTagFreeFromDatetime.ptr());
            index_num++;
        }
        if (mFriendRequestReceiveFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("friend_request_receive_from_datetime=%s", mFriendRequestReceiveFromDatetime.ptr());
            index_num++;
        }
        if (mTagFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("tag_from_datetime=%s", mTagFromDatetime.ptr());
            index_num++;
        }
        if (mContentInviteFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("content_invite_from_datetime=%s", mContentInviteFromDatetime.ptr());
            index_num++;
        }
        if (mStampFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("stamp_from_datetime=%s", mStampFromDatetime.ptr());
            index_num++;
        }
        if (mContentFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("content_from_datetime=%s", mContentFromDatetime.ptr());
            index_num++;
        }
        if (mResourcePresetFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("resource_preset_from_datetime=%s", mResourcePresetFromDatetime.ptr());
            index_num++;
        }
        if (mProfileFromDatetime.length() != 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("profile_from_datetime=%s", mProfileFromDatetime.ptr());
            index_num++;
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/notify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::NotifyAns* pListener = static_cast<nCaplink::NotifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::NotifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (strcmp(chars, "friend_total") == 0) {
        mbFriendTotal = true;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "friend_tag_content_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = true;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "friend_tag_free_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = true;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "friend_request_receive_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = true;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "tag_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = true;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "content_invite_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = true;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "last_post_id") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = true;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "app_notify_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = true;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "stamp_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = true;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "stamp_update") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = true;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "content_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = true;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "content_update") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = true;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "resource_preset_total") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = true;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "resource_preset_update") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = true;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "profile_update") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = true;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "next_datetime") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = true;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "interval") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = true;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "mantenance_from_datetime") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = true;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "code") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = true;
        mbDetailMessage = false;
    } else if (strcmp(chars, "detail_message") == 0) {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = true;
    } else {
        mbFriendTotal = false;
        mbFriendTagContentTotal = false;
        mbFriendTagFreeTotal = false;
        mbFriendRequestReceiveTotal = false;
        mbTagTotal = false;
        mbContentInviteTotal = false;
        mbLastPostId = false;
        mbAppNotifyTotal = false;
        mbStampTotal = false;
        mbStampUpdate = false;
        mbContentTotal = false;
        mbContentUpdate = false;
        mbResourcePresetTotal = false;
        mbResourcePresetUpdate = false;
        mbProfileUpdate = false;
        mbNextDatetime = false;
        mbInterval = false;
        mbMantenanceFromDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::NotifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mpParent != nullptr) {
        if (mbNextDatetime) {
            mpParent->setNextDatetime(chars);
        } else if (mbMantenanceFromDatetime) {
            mpParent->setMantenanceFromDatetime(chars);
        } else if (mbDetailMessage) {
            mpParent->setDetailMessage(chars);
        }
    }
}

void nCaplink::NotifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::NotifyReqCtx::JsonParser::number(s64 value) {
    if (mpParent != nullptr) {
        if (mbFriendTotal) {
            mpParent->setFriendTotal(value);
        } else if (mbFriendTagContentTotal) {
            mpParent->setFriendTagContentTotal(value);
        } else if (mbFriendTagFreeTotal) {
            mpParent->setFriendTagFreeTotal(value);
        } else if (mbFriendRequestReceiveTotal) {
            mpParent->setFriendRequestReceiveTotal(value);
        } else if (mbTagTotal) {
            mpParent->setTagTotal(value);
        } else if (mbContentInviteTotal) {
            mpParent->setContentInviteTotal(value);
        } else if (mbLastPostId) {
            mpParent->setLastPostId(value);
        } else if (mbAppNotifyTotal) {
            mpParent->setAppNotifyTotal(value);
        } else if (mbStampTotal) {
            mpParent->setStampTotal(value);
        } else if (mbStampUpdate) {
            mpParent->setStampUpdate(value);
        } else if (mbContentTotal) {
            mpParent->setContentTotal(value);
        } else if (mbContentUpdate) {
            mpParent->setContentUpdate(value);
        } else if (mbResourcePresetTotal) {
            mpParent->setResourcePresetTotal(value);
        } else if (mbResourcePresetUpdate) {
            mpParent->setResourcePresetUpdate(value);
        } else if (mbProfileUpdate) {
            mpParent->setProfileUpdate(value);
        } else if (mbInterval) {
            mpParent->setInterval(value);
        } else if (mbCode) {
            mpParent->mCode = value;
        }
    }
}

void nCaplink::NotifyReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::NotifyReqCtx::getDTI() const {
    return nCaplink::NotifyReqCtx::DTI;
}

void nCaplink::NotifyAns::init() {
    this->::nCaplink::ContextListener::init();
    mContentTotal = 0;
    mContentUpdate = 0;
    mResourcePresetTotal = 0;
    mResourcePresetUpdate = 0;
    mProfileUpdate = 0;
    mStampUpdate = 0;
    mStampTotal = 0;
    mLastPostId = 0;
    mAppNotifyTotal = 0;
    mTagTotal = 0;
    mContentInviteTotal = 0;
    mFriendTagFreeTotal = 0;
    mFriendRequestReceiveTotal = 0;
    mFriendTotal = 0;
    mFriendTagContentTotal = 0;
}

