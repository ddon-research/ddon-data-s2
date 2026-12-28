// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "httpPatchClient.h"
#include "../../../../../MT/MtString.h"
#include "httpPatch.h"
#include "httpPatchListener.h"
#include "httpPatchTypes.h"
#include "../network/networkHttpDownloadManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
MtString stl_substr_after(MtString& str, MT_CTSTR p);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
MtString stl_substr_before(MtString& str, MT_CTSTR p);

via::module::http_patch::RequestParam::RequestParam() {
    setParamDownloadFileListNameStr("filelist");
    setParamDownloadVersionListNameStr("versionlist");
    setParamExeVersionFileNameStr("exe_version");
    setParamSaveDirectoryNameStr("dlinfo");
    setParamFileIORequestQueueSize(128u);
    setParamFileIOBlockSize(0x20000u);
    setParamAllowInsecure(false);
    setParamSecurityFlags(0u);
    mParam.mExecThreadNum = 4u;
    setParamRedirectPolicy(RedirectPolicy_Never);
    setParamRetryCount(4u);
}

via::module::http_patch::RequestParam::~RequestParam() {
}

void via::module::http_patch::RequestParam::setUriAuthorityStr(MT_CTSTR str_ptr) {
    MT_CTSTR find_str = "://";
    MtString url_str(str_ptr);
    MT_CTSTR address = strstr(url_str.ptr(), find_str);
    if (address != nullptr) {
        MT_CTSTR directory = nullptr;
        for (MT_CTSTR i = address + 8; i < url_str.ptr() + url_str.length(); ++i) {
            if (*i == '/') {
                directory = i;
                break;
            }
        }
        if (directory != nullptr) {
            setParamUriAuthorityStr(::stl_substr_before(url_str, directory));
            setParamURLDirectoryStr(::stl_substr_after(url_str, directory));
        }
    }
}

via::module::http_patch::ClientManager::ClientManager() {
    if (reinterpret_cast<char*>(&mAuthorityURL) + 0x4 != "") {
        *reinterpret_cast<u32*>(&mAuthorityURL) = 0;
        *(reinterpret_cast<char*>(&mAuthorityURL) + 0x4 + 0) = 0;
    }
    if (reinterpret_cast<char*>(&mURLDirectory) + 0x4 != "") {
        *reinterpret_cast<u32*>(&mURLDirectory) = 0;
        *(reinterpret_cast<char*>(&mURLDirectory) + 0x4 + 0) = 0;
    }
    if (reinterpret_cast<char*>(&mUserAgent) + 0x4 != "") {
        *reinterpret_cast<u32*>(&mUserAgent) = 0;
        *(reinterpret_cast<char*>(&mUserAgent) + 0x4 + 0) = 0;
    }
    if (reinterpret_cast<char*>(&mProxyServer) + 0x4 != "") {
        *reinterpret_cast<u32*>(&mProxyServer) = 0;
        *(reinterpret_cast<char*>(&mProxyServer) + 0x4 + 0) = 0;
    }
    if (reinterpret_cast<char*>(&mVersionListName) + 0x4 != "versionlist") {
        *reinterpret_cast<u32*>(&mVersionListName) = 11;
        memcpy(reinterpret_cast<char*>(&mVersionListName) + 0x4, "versionlist", 11);
        *(reinterpret_cast<char*>(&mVersionListName) + 0x4 + 11) = 0;
    }
    if (reinterpret_cast<char*>(&mFileListName) + 0x4 != "filelist") {
        *reinterpret_cast<u32*>(&mFileListName) = 8;
        memcpy(reinterpret_cast<char*>(&mFileListName) + 0x4, "filelist", 8);
        *(reinterpret_cast<char*>(&mFileListName) + 0x4 + 8) = 0;
    }
    if (reinterpret_cast<char*>(&mExeVersionFileName) + 0x4 != "exe_version") {
        *reinterpret_cast<u32*>(&mExeVersionFileName) = 11;
        memcpy(reinterpret_cast<char*>(&mExeVersionFileName) + 0x4, "exe_version", 11);
        *(reinterpret_cast<char*>(&mExeVersionFileName) + 0x4 + 11) = 0;
    }
    if (reinterpret_cast<char*>(&mSaveDirectoryName) + 0x4 != "dlinfo") {
        *reinterpret_cast<u32*>(&mSaveDirectoryName) = 6;
        memcpy(reinterpret_cast<char*>(&mSaveDirectoryName) + 0x4, "dlinfo", 6);
        *(reinterpret_cast<char*>(&mSaveDirectoryName) + 0x4 + 6) = 0;
    }
    mRedirectPolicy = RedirectPolicy_Never;
    mExecThreadNum = 1;
    mSecurityFlags = 1;
    mAllowInsecure = false;
}

via::module::http_patch::ClientManager::~ClientManager() {
}

void via::module::http_patch::ClientManager::setParam(const via::module::http_patch::RequestParamCore& param) {
    mAuthorityURL = param.mAuthorityURL;
    mURLDirectory = param.mURLDirectory;
    mUserAgent = param.mUserAgent;
    mProxyServer = param.mProxyServer;
    mVersionListName = param.mVersionListName;
    mFileListName = param.mFileListName;
    mExeVersionFileName = param.mExeVersionFileName;
    mRedirectPolicy = static_cast<via::module::http_patch::RedirectPolicy>(param.mRedirectPolicy);
    mExecThreadNum = param.mExecThreadNum;
    mSaveDirectoryName = param.mSaveDirectoryName;
    mSecurityFlags = param.mSecurityFlags;
    mAllowInsecure = param.mAllowInsecure;
}

void via::module::http_patch::ClientManager::setupCommon() {
    via::module::network::utility::HttpDownloadManager& httpClientMng = *via::module::network::utility::HttpDownloadManager::instance();
    MT_CTSTR authority_str_ptr = mAuthorityURL.ptr();
    MT_CTSTR useragent_str_ptr = mUserAgent.ptr();
    const MtStringEx<128>& proxyserver_str = mProxyServer.ptr();
    const u32 securityflag = mSecurityFlags;
    const u32 redirectpolicy = mRedirectPolicy;
    const bool allowInsecure = mAllowInsecure;
    httpClientMng.setUserAgent(useragent_str_ptr);
    httpClientMng.setAllowInsecure(allowInsecure);
    if (proxyserver_str.length() != 0) {
        httpClientMng.setProxyServer(proxyserver_str.ptr());
    }
    if (securityflag != 0) {
        httpClientMng.setSecurityFlags(securityflag);
    }
    httpClientMng.setRedirectPolicy(static_cast<HttpClient::RedirectPolicy>(redirectpolicy));
}

via::module::http_patch::Result via::module::http_patch::ClientManager::request(via::module::http_patch::ParallelsListenerManager* listener_ptr, MT_CTSTR uri_path_str_ptr) {
    if (listener_ptr != nullptr) {
        setupCommon();
        via::module::network::utility::HttpDownloadManager& DownloadMng = *::via::module::network::utility::HttpDownloadManager::instance();
        listener_ptr->mPhase = ::via::module::http_patch::FileListener::Phase_Request;
        HttpClient::Error err = DownloadMng.request(*listener_ptr, &mAuthorityURL.mStr[0], uri_path_str_ptr, -1);
        return static_cast<via::module::http_patch::Result>((err != ::HttpClient::Error_None) * 5);
    } else {
        return ::via::module::http_patch::Result_ErrorRequest;
    }
}

