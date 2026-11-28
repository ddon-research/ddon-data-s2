// Reconstructed from the game's DWARF debug information.
#include <new>
#include "httpPatchEntry.h"
#include "HttpPatchManager.h"
#include "../../../../../MT/MtNetObject.h"
#include "../network/networkHttpDownloadManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) via::module::ModuleError_Type via::HttpPatchModule::initialize() {
    if (::via::module::http_patch::HttpPatchManager::mpInstance == nullptr) {
        ::via::module::http_patch::HttpPatchManager* t0 = new (16u) ::via::module::http_patch::HttpPatchManager;
        ::via::module::http_patch::HttpPatchManager::mpInstance = t0;
        if (t0 == nullptr) {
            return ::via::module::ModuleError_CreateFailed;
        }
    }
    ::via::module::network::utility::HttpDownloadManager* t1 = ::via::module::network::utility::HttpDownloadManager::mpInstance;
    if (t1 == nullptr) {
        t1 = new ::via::module::network::utility::HttpDownloadManager;
        ::via::module::network::utility::HttpDownloadManager::mpInstance = t1;
    }
    if (t1 == nullptr) {
        return ::via::module::ModuleError_CreateFailed;
    }
    return ::via::module::ModuleError_None;
}

via::module::ModuleError_Type via::HttpPatchModule::terminate() {
    if ((::via::module::network::utility::HttpDownloadManager::mpInstance) != nullptr) {
        delete (::via::module::network::utility::HttpDownloadManager::mpInstance);
        ::via::module::network::utility::HttpDownloadManager::mpInstance = nullptr;
    }
    if ((::via::module::http_patch::HttpPatchManager::mpInstance) != nullptr) {
        (::via::module::http_patch::HttpPatchManager::mpInstance)->::via::module::http_patch::HttpPatchManager::finalize();
        if ((::via::module::http_patch::HttpPatchManager::mpInstance) != nullptr) {
            delete (::via::module::http_patch::HttpPatchManager::mpInstance);
            ::via::module::http_patch::HttpPatchManager::mpInstance = nullptr;
        }
    }
    return ::via::module::ModuleError_None;
}

void via::HttpPatchModule::update() {
    ::via::module::http_patch::HttpPatchManager::instance()->update();
    ::via::module::network::utility::HttpDownloadManager::instance()->update();
}

