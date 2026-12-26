#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtNetObject.h"
#include "MtTime.h"

// Forward declarations
class MtNetContext;
class MtNetUniqueId;
class MtProperty;
class MtPropertyList;
class MtTime;
class MtUI;

// Declarations
class MtNetStorage;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using s32 = int;

class MtNetStorage : public MtNetObject
{
public:
    struct FileList;
    struct File;
    struct Result;
public:
    struct File
    {
    public:
        MT_CHAR mName[256];  // offset: 0x0
        MtTime mLastModified;  // offset: 0x100
    };
public:
    struct Result
    {
    public:
        s32 mPoll;  // offset: 0x0
        s32 mProgress;  // offset: 0x4
        s32 mValue;  // offset: 0x8
    };
public:
    struct FileList
    {
    public:
        s32 mNum;  // offset: 0x0
        MtNetStorage::File mFile[64];  // offset: 0x8
    };
public:
    MtNetStorage(MtNetContext* context, s32 type, s32 access_to, MT_CTSTR filename, MtNetUniqueId* uniq_id);
    virtual ~MtNetStorage();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void abortEach();
    s32 startRead(void* buf_ptr, s32 buf_size);
    s32 startWrite(void* buf_ptr, s32 buf_size);
    s32 startEnumerate(FileList* file_list);
    s32 startUnlink();
    s32 pollEach(Result* result);
private:
    void nativeConstructor(s32 type, s32 access_to, MT_CTSTR filename, MtNetUniqueId* uniq_id);
    void nativeDestructor();
    void nativeCreateProperty(MtPropertyList& s);
    MtUI* nativeCreateUI(MtProperty& prop);
private:
    MtNetContext* mpContext;  // offset: 0x28
    bool mIsDestructor;  // offset: 0x30
    bool mIsAbort;  // offset: 0x31
public:
    static const s32 MAX_NUM_FILE = 64;
    static const s32 MAX_SIZE_BUF_FILENAME = 256;
};
