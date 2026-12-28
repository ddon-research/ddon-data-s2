// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "httpPatchFileCtrl.h"
#include "HttpPatchManager.h"
#include "../../../../../MT/MtAllocator.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtDTI.h"
#include "../../../../../MT/MtFile.h"
#include "../../../../../MT/MtMemory.h"
#include "../../../../../MT/MtMemoryAllocator.h"
#include "../../../../../MT/MtObject.h"
#include "../../../../../MT/MtStream.h"
#include "../../../../../MT/MtString.h"
#include "../../../../../MT/MtSynchronize.h"
#include "../../../../../MT/MtThread.h"
#include "utility/SlideDic.h"
#include "../../xvia/atomic.h"
#include "../../../../../generated/shared/directory.h"
#include "../../../../../generated/shared/file.h"
#include "utility/hash.h"
#include "httpPatch.h"
#include "httpPatchTypes.h"
#include "../../xvia/path.h"
#include "utility/requestQueue.h"
#include "../../../../../generated/shared/thread.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline via::module::http_patch::FileController::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

via::module::http_patch::FileController::MyDTI via::module::http_patch::FileController::DTI("FileController", &::MtObject::DTI, 336ul, 0u, 0u);

MtObject* via::module::http_patch::FileController::MyDTI::newInstance() const {
    return new (16u) ::via::module::http_patch::FileController(1u, 2048u, 0x40000u, "FileController");
}

void via::module::http_patch::FileController::executeCommand(void* param) {
    bool force_linkend = false;
    const controller_t& link_top = getExecuteLink();
    const controller_t* link_ptr = &link_top;
    do {
        const Controller& ctrl = link_ptr->value;
        switch (ctrl.cmd) {
        case Command_Open:
            if (!fileOpen(ctrl.open)) {
                force_linkend = true;
                if (ctrl.failed.data_ptr != nullptr) {
                    const ParallelsFileData& data = *ctrl.failed.data_ptr;
                    HttpPatchManager::instance()->addFailedFileInfo(data);
                }
            }
            break;
        case Command_Write:
            fileWrite(ctrl.write);
            break;
        case Command_Close:
            fileClose(ctrl.close);
            break;
        case Command_Copy:
            if (!fileCopy(ctrl.copy)) {
                force_linkend = true;
                if (ctrl.failed.function != nullptr) {
                    ctrl.failed.function(ctrl.failed.this_ptr, -ctrl.failed.size);
                }
                if (ctrl.failed.data_ptr != nullptr) {
                    HttpPatchManager::instance()->addFailedFileInfo(*ctrl.failed.data_ptr);
                }
            }
            break;
        case Command_Rename:
            if (!fileRename(ctrl.rename)) {
                force_linkend = true;
                if (ctrl.failed.function != nullptr) {
                    ctrl.failed.function(ctrl.failed.this_ptr, -ctrl.failed.size);
                }
                if (ctrl.failed.data_ptr != nullptr) {
                    HttpPatchManager::instance()->addFailedFileInfo(*ctrl.failed.data_ptr);
                }
            }
            break;
        case Command_Remove:
            fileRemove(ctrl.remove);
            break;
        case Command_UserCmdPtr:
        case Command_UserCmdStr:
        case Command_UserCmdValue:
        case Command_User:
            fileUser(ctrl.cmd, ctrl.user);
            break;
        case Command_Hash:
            if (!fileHash(ctrl.hash)) {
                force_linkend = true;
                if (ctrl.failed.function != nullptr) {
                    ctrl.failed.function(ctrl.failed.this_ptr, -ctrl.failed.size);
                }
                if (ctrl.failed.data_ptr != nullptr) {
                    HttpPatchManager::instance()->addFailedFileInfo(*ctrl.failed.data_ptr);
                }
            }
            break;
        case Command_Extract:
            if (!fileExtract(ctrl.extract)) {
                force_linkend = true;
            }
            break;
        }
        link_ptr = ctrl.link_ptr;
    } while (link_ptr != nullptr && !force_linkend);
    setRequestLink(link_top);
}

via::module::http_patch::FileController::~FileController() {
    mRequestCtrl.exit();
    if (mThreadIDS != nullptr) {
        delete[] mThreadIDS;
        mThreadIDS = nullptr;
    }
    if (mhFileStreamPtr != nullptr) {
        delete[] mhFileStreamPtr;
        mhFileStreamPtr = nullptr;
    }
    if (mhFilePtr != nullptr) {
        delete[] mhFilePtr;
        mhFilePtr = nullptr;
    }
    getAllocator()->memFree(mQueuePtr);
    getAllocator()->memFree(mPathBufferPtr);
    getAllocator()->memFree(mBufferPtr);
}

via::module::http_patch::FileController::controller_t& via::module::http_patch::FileController::getRequestLink() {
    mGetRequestMutex.lock();
    const s32 ThresholdValue = static_cast<s32>(FileIORequestQueueSize) / 4;
    controller_t* req_ptr;
    for (;;) {
        mRequestMutex.lock();
        req_ptr = mReqestLinkListTop;
        if (req_ptr != nullptr) {
            break;
        }
        mBlockFileIOQueue = true;
        mRequestMutex.unlock();
        while (mRequestCount < ThresholdValue) {
            via::Thread::secSleep(3);
        }
    }
    mReqestLinkListTop = req_ptr->next_ptr;
    if (mReqestLinkListTop == nullptr) {
        mReqestLinkListBottom = nullptr;
    }
    --mRequestCount;
    mBlockFileIOQueue = false;
    mRequestMutex.unlock();
    req_ptr->value.failed.data_ptr = nullptr;
    req_ptr->value.failed.this_ptr = nullptr;
    req_ptr->value.failed.size = 0;
    req_ptr->value.failed.function = nullptr;
    mGetRequestMutex.unlock();
    return *req_ptr;
}

void via::module::http_patch::FileController::setRequestLinkNext(const via::module::http_patch::FileController::controller_t& controller_ptr) {
    controller_t* link_ptr = const_cast<controller_t*>(&controller_ptr);
    do {
        if (mReqestLinkListBottom == nullptr) {
            mReqestLinkListBottom = link_ptr;
            mReqestLinkListTop = link_ptr;
        } else {
            mReqestLinkListBottom->next_ptr = link_ptr;
            mReqestLinkListBottom = link_ptr;
        }
        mRequestCount++;
        link_ptr->next_ptr = nullptr;
        switch (link_ptr->value.cmd) {
        case Command_Open:
            returnPathBlockBuffer(link_ptr->value.open.path);
            break;
        case Command_Copy:
        case Command_Rename:
            returnPathBlockBuffer(link_ptr->value.rename.src_path);
            returnPathBlockBuffer(link_ptr->value.rename.dest_path);
            break;
        case Command_Remove:
            returnPathBlockBuffer(link_ptr->value.remove.src_path);
            break;
        case Command_UserCmdStr:
            break;
        case Command_Hash:
            returnPathBlockBuffer(link_ptr->value.hash.src_path);
            break;
        case Command_Extract:
            returnPathBlockBuffer(link_ptr->value.extract.src_path);
            break;
        default:
            break;
        }
        link_ptr = const_cast<controller_t*>(link_ptr->value.link_ptr);
    } while (link_ptr != nullptr);
}

void via::module::http_patch::FileController::returnPathBlockBuffer(MT_CTSTR ptr) {
    if (ptr != nullptr) {
        MtAutoCriticalSection am(&mPathBlockBufferMutex);
        mPathBlockBufferList.add(const_cast<MT_STR>(ptr));
    }
}

void via::module::http_patch::FileController::reauestCommand() {
    const controller_t& link = *createCommand(nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

via::module::http_patch::FileController::controller_t* via::module::http_patch::FileController::createCommand(const via::module::http_patch::FileController::controller_t* link_ptr) {
    controller_t& link = getRequestLink();
    Controller& ctrl = link.value;
    ctrl.cmd = Command_Close;
    ctrl.link_ptr = nullptr;
    if (link_ptr != nullptr) {
        const_cast<controller_t*>(link_ptr)->value.link_ptr = &link;
    }
    ctrl.close.hfile_ptr = getFileHandle();
    ctrl.close.hfilestream_ptr = getFileStreamHandle();
    return &link;
}

void via::module::http_patch::FileController::reauestCommand(MT_CTSTR path, size_t max_filesize, const u32 fileoptionalattr) {
    const controller_t& link = *createCommand(path, max_filesize, fileoptionalattr, nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

via::module::http_patch::FileController::controller_t* via::module::http_patch::FileController::createCommand(MT_CTSTR path, size_t max_filesize, const u32 fileoptionalattr, const via::module::http_patch::FileController::controller_t* link_ptr) {
    controller_t& link = getRequestLink();
    Controller& ctrl = link.value;
    ctrl.cmd = Command_Open;
    ctrl.link_ptr = nullptr;
    if (link_ptr != nullptr) {
        const_cast<controller_t*>(link_ptr)->value.link_ptr = &link;
    }
    getPathBlockBuffer(ctrl.open.path);
    strcpy(ctrl.open.path, path);
    ctrl.open.file_size = max_filesize;
    ctrl.open.hfile_ptr = getFileHandle();
    ctrl.open.hfilestream_ptr = getFileStreamHandle();
    ctrl.open.fileoptionalattr = fileoptionalattr;
    return &link;
}

void via::module::http_patch::FileController::getPathBlockBuffer(MT_STR& ptr) {
    for (;;) {
        mPathBlockBufferMutex.lock();
        if (mPathBlockBufferList.length() != 0) {
            break;
        }
        mPathBlockBufferMutex.unlock();
        via::Thread::secSleep(1);
    }
    ptr = mPathBlockBufferList.at(0);
    mPathBlockBufferList.erase(0);
    mPathBlockBufferMutex.unlock();
}

void via::module::http_patch::FileController::reauestCommand(MT_CTSTR src_path, MT_CTSTR dest_path, const size_t copy_size, bool append, bool gdata) {
    const controller_t& link = *createCommand(src_path, dest_path, copy_size, append, true, nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

void via::module::http_patch::FileController::reauestCommand(const void* src_buffer, size_t src_size) {
    const controller_t& link = *createCommand(src_buffer, src_size, nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

via::module::http_patch::FileController::controller_t* via::module::http_patch::FileController::createCommand(const void* src_buffer, size_t src_size, const via::module::http_patch::FileController::controller_t* link_ptr) {
    controller_t& link = getRequestLink();
    Controller& ctrl = link.value;
    ctrl.cmd = Command_Write;
    ctrl.link_ptr = nullptr;
    if (link_ptr != nullptr) {
        const_cast<controller_t*>(link_ptr)->value.link_ptr = &link;
    }
    ctrl.write.hfile_ptr = getFileHandle();
    ctrl.write.hfilestream_ptr = getFileStreamHandle();
    ctrl.write.buffer_ptr = src_buffer;
    ctrl.write.write_size = src_size;
    return &link;
}

void via::module::http_patch::FileController::reauestCommand(MT_CTSTR remove_name) {
    const controller_t& link = *createCommand(remove_name, nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

void via::module::http_patch::FileController::reauestCommand(via::module::http_patch::FileController::UserCommandValueCallback function, void* this_ptr, const s64 value) {
    const controller_t& link = *createCommand(function, this_ptr, value, nullptr);
    setExecuteLink(link);
    mRequestCtrl.request();
}

bool via::module::http_patch::FileController::fileOpen(const via::module::http_patch::FileController::CmdOpen& cmd) {
    MT_CTSTR streampath_str = cmd.path;
    bool result = true;
    MtString directory = via::path::getDirectoryName(streampath_str);
    directory += "/";
    if (!io::directory::exist(directory.ptr()) && !io::directory::create(directory.ptr())) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_MkDir, 0);
        result = false;
    } else {
        cmd.hfile_ptr->open(streampath_str, MtFile::MODE_WRITE, false);
        cmd.hfilestream_ptr->open(*cmd.hfile_ptr);
        result = io::file::isOpened(cmd.hfile_ptr);
        if (!result) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FOpen, 0);
        }
    }
    returnPathBlockBuffer(cmd.path);
    const_cast<CmdOpen&>(cmd).path = nullptr;
    return result;
}

void via::module::http_patch::FileController::fileWrite(const via::module::http_patch::FileController::CmdWrite& cmd) {
    if (::io::file::isOpened(cmd.hfile_ptr)) {
        s64 w_size = cmd.hfilestream_ptr->write(cmd.buffer_ptr, *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&cmd) + 24));
        if (cmd.write_size != static_cast<unsigned int>(w_size)) {
            ::via::module::http_patch::HttpPatchManager::instance()->abort();
            ::via::module::http_patch::HttpPatchManager::instance()->setResultDetail(::HPDE_FWrite, 0);
        }
        returnTempBlockBuffer(cmd.buffer_ptr);
        if (!::io::file::isOpened(cmd.hfile_ptr)) {
            returnTempBlockBuffer(cmd.buffer_ptr);
        }
    } else {
        if (!::io::file::isOpened(cmd.hfile_ptr)) {
            returnTempBlockBuffer(cmd.buffer_ptr);
        }
    }
}

bool via::module::http_patch::FileController::fileCopy(const via::module::http_patch::FileController::CmdCopy& cmd) {
    if (cmd.append) {
        fileAppend(cmd.src_path, cmd.dest_path, cmd.copy_size);
    } else {
        fileCopy(cmd.src_path, cmd.dest_path, cmd.copy_size, cmd.gdata);
    }
    MtString path(HttpPatchManager::getDownloadDirectory());
    path += cmd.dest_path;
    returnPathBlockBuffer(cmd.src_path);
    const_cast<CmdCopy&>(cmd).src_path = nullptr;
    returnPathBlockBuffer(cmd.dest_path);
    const_cast<CmdCopy&>(cmd).dest_path = nullptr;
    if (!::io::file::exist(path)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(static_cast<HPDErrCategory>(12), 0);
        return false;
    }
    return true;
}

bool via::module::http_patch::FileController::fileRename(const via::module::http_patch::FileController::CmdRename& cmd) {
    if (io::file::exist(cmd.src_path)) {
        io::file::rename(cmd.src_path, cmd.dest_path);
    } else {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FCopy, 0);
        return false;
    }
    MtString dest_path(cmd.dest_path);
    returnPathBlockBuffer(cmd.src_path);
    const_cast<CmdRename&>(cmd).src_path = nullptr;
    returnPathBlockBuffer(cmd.dest_path);
    const_cast<CmdRename&>(cmd).dest_path = nullptr;
    if (!io::file::exist(dest_path.ptr())) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FCopy, 0);
        return false;
    }
    return true;
}

bool via::module::http_patch::FileController::fileHash(const via::module::http_patch::FileController::CmdHash& cmd) {
    bool result = true;
    {
        MtString calc_path(cmd.src_path);
        via::sha256hash_t hash;
        extern bool calcSha256(MT_CTSTR, via::sha256hash_t&, bool) __asm__("_ZN3via10calcSha256EPKcRA32_hb");
        memset(hash, 0, sizeof(hash));
        if (cmd.direct) {
            memcpy(hash, cmd.directhash, sizeof(hash));
        } else {
            calcSha256(calc_path.ptr(), hash, true);
        }
        if (memcmp(cmd.serverhash, hash, sizeof(hash)) != 0) {
            size_t file_size = io::file::size(calc_path.ptr());
            io::file::remove(calc_path.ptr());
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FHash, 0);
            HttpPatchManager::instance()->setErrFilePath(cmd.src_path);
            result = false;
        }
    }
    returnPathBlockBuffer(cmd.src_path);
    const_cast<CmdHash&>(cmd).src_path = nullptr;
    return result;
}

__attribute__((weak)) bool via::module::http_patch::FileController::fileExtract(const via::module::http_patch::FileController::CmdExtract& cmd) {
    DDON_STUB("via::module::http_patch::FileController::fileExtract")
    return {};
}

void via::module::http_patch::FileController::returnTempBlockBuffer(const void* ptr) {
    if (ptr == nullptr) {
        return;
    }
    MtAutoCriticalSection am(&mTempBlockBufferMutex);
    for (u32 i = 0; i < mTempBlockBufferList.length(); i++) {
        if (mTempBlockBufferList.at(i) == ptr) {
            return;
        }
    }
    mTempBlockBufferList.add(const_cast<void*>(ptr));
}

void via::module::http_patch::FileController::fileCopy(MT_CTSTR src_path, MT_CTSTR file_name, const size_t file_size, bool gdata) {
    via::AutoPerfCounter pc("copy file[temp -> downloadN]");
    MtString mount_path(HttpPatchManager::getDownloadDirectory());
    mount_path += file_name;
    MT_CTSTR src_str = src_path;
    MT_CTSTR dst_str = mount_path.ptr();
    {
        MtString directory = via::path::getDirectoryName(dst_str);
        directory += "/";
        if (!io::directory::exist(directory.ptr()) && !io::directory::create(directory.ptr())) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_MkDir, 0);
            return;
        }
        const u64 free_size = via::path::getMountPointAvailableSpace(via::path::DriveType_Download, 0);
        if (free_size < file_size) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_Empty, file_size - free_size);
            return;
        }
    }
    if (!io::file::copy(src_str, dst_str, gdata)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FCopy, 0);
    }
    if (!io::file::remove(src_str)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FWrite, 0);
    }
}

void via::module::http_patch::FileController::fileAppend(MT_CTSTR src_path, MT_CTSTR file_name, const size_t append_size) {
    MtString mount_path(HttpPatchManager::getDownloadDirectory());
    mount_path += file_name;
    MT_CTSTR src_str = src_path;
    MT_CTSTR dst_str = mount_path.ptr();
    if (!io::file::exist(dst_str)) {
        fileCopy(src_path, file_name, append_size, true);
    } else {
        size_t file_size = io::file::size(dst_str);
        const size_t free_size = via::path::getMountPointAvailableSpace(via::path::DriveType_Download, 0);
        if (file_size + append_size > free_size) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_Empty, file_size + append_size - free_size);
        } else {
            io::file::append(src_str, dst_str);
            io::file::remove(src_str);
        }
    }
}

bool via::module::http_patch::FileController::_fileExtract_addnew(MtFileStream& rfs, via::module::http_patch::FileController::FILE_ARCHIVE* pfa, MtString src_file, MtString dst_folder) {
    MtString extra_file;
    extra_file = dst_folder + pfa->path;
    MtString extra_folder = via::path::getDirectoryName(extra_file.ptr());
    if (!io::directory::exist(extra_folder)) {
        if (!io::directory::create(extra_folder)) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_MkDir, 0);
            return false;
        }
    }
    MtFile wf(nullptr, MtFile::MODE_UNDEFINED);
    if (!wf.open(extra_file.ptr(), MtFile::MODE_WRITE, false)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FOpen, 0);
        return false;
    }
    MtFileStream wfs;
    wfs.open(wf);
    u8* buffer = static_cast<u8*>(getAllocator()->memAlloc(0x400000, 16));
    if (buffer == nullptr) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_NoMem, 0);
        return false;
    }
    size_t total_size;
    size_t write_size = 0;
    size_t block_size = 0x400000;
    rfs.seek(pfa->offset, MtStream::ORG_BEGIN);
    while (write_size != (total_size = pfa->datasize)) {
        if (HttpPatchManager::instance()->isAbortFlag()) {
            break;
        }
        size_t r_size = block_size;
        if (write_size + block_size > total_size) {
            r_size = total_size - write_size;
        }
        r_size = rfs.read(buffer, r_size);
        if (r_size == 0) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
            break;
        }
        size_t w_size = wfs.write(buffer, r_size);
        if (r_size != w_size) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FWrite, 0);
            break;
        }
        write_size += w_size;
    }
    wfs.close();
    getAllocator()->memFree(buffer);
    return !HttpPatchManager::instance()->isAbortFlag();
}

bool via::module::http_patch::FileController::_fileExtract_patch_type_00(MtFileStream& rfs, via::module::http_patch::FileController::FILE_ARCHIVE* pfa, MtString src_file, MtString dst_folder) {
    rfs.seek(pfa->offset, MtStream::ORG_BEGIN);
    PATCH_ARCHIVE_HDR pah;
    if (rfs.read(&pah, sizeof(pah)) != sizeof(pah)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FOpen, 0);
        return false;
    }
    if (pah.magic != 0x464944) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FSignature, 0);
        return false;
    }
    if (pah.version != 1) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FVersion, 0);
        return false;
    }
    PATCH_ARCHIVE_PATH pap_bf;
    PATCH_ARCHIVE_PATH pap;
    if (rfs.read(&pap_bf, sizeof(pap_bf)) != sizeof(pap_bf)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
        return false;
    }
    pap = pap_bf;
    MtString extra_file;
    extra_file = dst_folder + pap.path;
    MtString extra_folder = via::path::getDirectoryName(extra_file.ptr());
    MtFile sf(nullptr, MtFile::MODE_UNDEFINED);
    MtFileStream ss;
    if (!sf.open(extra_file.ptr(), MtFile::MODE_READ_WRITE_APPEND, false)) {
        HttpPatchManager::instance()->abort();
        HttpPatchManager::instance()->setResultDetail(HPDE_FOpen, 0);
        return false;
    }
    ss.open(sf);
    u8* buffer = static_cast<u8*>(getAllocator()->memAlloc(0x400000, 16));
    for (int i = 0; i < pah.command_num; i++) {
        if (HttpPatchManager::instance()->isAbortFlag()) {
            break;
        }
        PATCH_COMMAND pc;
        if (!rfs.read(&pc, sizeof(pc))) {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
            break;
        }
        if (pc.cmd == PatchCommand_Size) {
        } else if (pc.cmd == PatchCommand_Data_s2s) {
            u32 calc_size;
            u32 total_size = pc.data.size;
            u32 read_size = 0;
            do {
                if (HttpPatchManager::instance()->isAbortFlag()) { break; }
                calc_size = total_size - read_size;
                if (calc_size > 0x400000) { calc_size = 0x400000; }
                ss.seek(pc.data.offset_src + read_size, MtStream::ORG_BEGIN);
                if (!ss.read(buffer, calc_size)) {
                    HttpPatchManager::instance()->abort();
                    HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
                    break;
                }
                ss.seek(pc.data.offset_dst + read_size, MtStream::ORG_BEGIN);
                if (!ss.write(buffer, calc_size)) {
                    HttpPatchManager::instance()->abort();
                    HttpPatchManager::instance()->setResultDetail(HPDE_FWrite, 0);
                    break;
                }
                read_size += calc_size;
            } while (total_size != read_size);
        } else if (pc.cmd == PatchCommand_Data_p2s) {
            ss.seek(pc.data.offset_dst, MtStream::ORG_BEGIN);
            u32 calc_size;
            u32 total_size = pc.data.size;
            u32 read_size = 0;
            do {
                if (HttpPatchManager::instance()->isAbortFlag()) { break; }
                calc_size = total_size - read_size;
                if (calc_size > 0x400000) { calc_size = 0x400000; }
                if (!rfs.read(buffer, calc_size)) {
                    HttpPatchManager::instance()->abort();
                    HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
                    break;
                }
                if (!ss.write(buffer, calc_size)) {
                    HttpPatchManager::instance()->abort();
                    HttpPatchManager::instance()->setResultDetail(HPDE_FWrite, 0);
                    break;
                }
                read_size += calc_size;
            } while (total_size != read_size);
        } else {
            HttpPatchManager::instance()->abort();
            HttpPatchManager::instance()->setResultDetail(HPDE_FContent, 0);
        }
    }
    getAllocator()->memFree(buffer);
    return !HttpPatchManager::instance()->isAbortFlag();
}

bool via::module::http_patch::FileController::_fileExtract_patch_type_SLDIC(MtFileStream& rfs, via::module::http_patch::FileController::FILE_ARCHIVE* pfa, MtString src_file, MtString dst_folder) {
    bool resRRMS = true;
    u32 reqSize;
    u8* buffer;
    Patch_SlideDic::cPSlideDicDecode* sldic = new Patch_SlideDic::cPSlideDicDecode();
    Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_TYPE errType;
    Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_TYPE patType;
    switch (pfa->type) {
    case 6:
        patType = Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_SLDIC;
        break;
    case 7:
        patType = Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_ALONE;
        break;
    case 8:
        patType = Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_SLTXT;
        break;
    default:
        patType = Patch_SlideDic::cPSlideDicDecode::SLDIC_PATCH_KNOWN;
        break;
    }
    sldic->setItems(&rfs, src_file, reinterpret_cast<u8*>(pfa->path), patType, pfa->datasize, pfa->offset, dst_folder);
    errType = sldic->initDecode(0x1400000);
    if (errType == Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_NONE) {
        reqSize = sldic->getRequiredMemSize();
        for (;;) {
            if (reqSize == 0) {
                do {
                    resRRMS = sldic->reduceRequiredMemSize();
                    reqSize = sldic->getRequiredMemSize();
                } while (resRRMS && reqSize == 0);
                if (reqSize == 0) {
                    errType = Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_FMM;
                    break;
                }
            }
            if (reqSize > 0x4000000) {
                buffer = nullptr;
            } else {
                buffer = static_cast<u8*>(getAllocator()->memAlloc(reqSize, 16));
            }
            if (buffer == nullptr) {
                if (resRRMS) {
                    reqSize = 0;
                    continue;
                }
                errType = Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_FMM;
                break;
            }
            errType = sldic->assignDecodeMemory(buffer);
            if (errType == Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_NONE) {
                errType = sldic->decode();
            }
            getAllocator()->memFree(buffer);
            break;
        }
    }
    delete sldic;
    resRRMS = true;
    if (errType != Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_NONE && errType != Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_ABORT) {
        HttpPatchManager::instance()->abort();
        switch (errType) {
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_OPEN:
            HttpPatchManager::instance()->setResultDetail(HPDE_FOpen, 0);
            break;
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_READ:
            HttpPatchManager::instance()->setResultDetail(HPDE_FRead, 0);
            break;
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_WRITE:
            HttpPatchManager::instance()->setResultDetail(HPDE_FWrite, 0);
            break;
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_MAGIC:
            HttpPatchManager::instance()->setResultDetail(HPDE_FSignature, 0);
            break;
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_VERSION:
            HttpPatchManager::instance()->setResultDetail(HPDE_FVersion, 0);
            break;
        default:
            HttpPatchManager::instance()->setResultDetail(HPDE_FContent, 0);
            break;
        case Patch_SlideDic::cPSlideDicDecode::SLDIC_ERR_FMM:
            HttpPatchManager::instance()->setResultDetail(HPDE_NoMem, 0);
            break;
        }
        resRRMS = false;
    }
    return resRRMS;
}

void via::module::http_patch::FileController::getTempBlockBuffer(void* & ptr, size_t& size) {
    for (;;) {
        mTempBlockBufferMutex.lock();
        if (mTempBlockBufferList.length() != 0) {
            break;
        }
        mTempBlockBufferMutex.unlock();
        via::Thread::secSleep(1);
    }
    ptr = mTempBlockBufferList.at(0);
    mTempBlockBufferList.erase(0);
    mTempBlockBufferMutex.unlock();
    size = FileIOBlockSize;
}

via::module::http_patch::FileControlManager::FileControlManager(u32 access_thread_count, u32 controller_num, u32 requestqueue_size, u32 block_size) : MaxAccessThreadCount(access_thread_count), MaxFileController(controller_num), FileIORequestQueueSize(requestqueue_size), FileIOBlockSize(block_size) {
    mFileControlPtr = new FileController*[controller_num];
    for (u32 i = 0; i < MaxFileController; i++) {
        MtString sema_name;
        sema_name.format("FileController%d", i);
        mFileControlPtr[i] = new (16u) FileController(MaxAccessThreadCount, FileIORequestQueueSize, FileIOBlockSize, sema_name.ptr());
    }
}

via::module::http_patch::FileControlManager::~FileControlManager() {
    for (u32 i = 0; i < MaxFileController; i++) {
        if (mFileControlPtr[i] != nullptr) {
            delete mFileControlPtr[i];
            mFileControlPtr[i] = nullptr;
        }
    }
    if (mFileControlPtr != nullptr) {
        delete[] mFileControlPtr;
        mFileControlPtr = nullptr;
    }
}

via::module::http_patch::FileController* via::module::http_patch::FileControlManager::getFileControlPtr(size_t task_index) {
    if (task_index < MaxFileController) {
        return mFileControlPtr[task_index];
    } else {
        return *mFileControlPtr;
    }
}

const MtDTI& via::module::http_patch::FileController::getDTI() const {
    return via::module::http_patch::FileController::DTI;
}

template void MtCollisionUtil::MtArrayTemplate<char*, false, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<void*, false, 1>::clear();

template MtCollisionUtil::MtArrayTemplate<char*, false, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<void*, false, 1>::~MtArrayTemplate();

template void MtCollisionUtil::MtArrayTemplate<via::module::http_patch::ParallelsFileData, true, 1>::extendBuffer(unsigned int);

template MtCollisionUtil::MtArrayTemplateEx<char*, false, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<void*, false, 1>::~MtArrayTemplateEx();

