// The roots the library offers, in the null-terminated table `session.h`
// declares: each root's hooks (`root.h`) and the setter of its file's game
// path. `roots.h` includes the roots' headers and defines their records'
// field lists; `roots.inc` lists the roots, one line each, and `files.inc`
// each one's files. The three are generated
// from the load report the library was made from. A root's field dump reads
// its records' private members, as a debugger would: the unit is compiled
// without access control.
#include <new>

#include "dump.h"
#include "host.h"
#include "session.h"

#include "roots.h"

#include "root.h"

namespace {

// One root's files: its key, their extension, and the PC client's own format
// of them with its test (`DdonRootFiles`).
#define DDON_ROOT_FILES(key, ...) constexpr DdonRootFiles ddon_root_files_##key{__VA_ARGS__};
#include "files.inc"
#undef DDON_ROOT_FILES

// One root: its key (an identifier), its name, how it is created
// (`DdonConstruct`), whether its own `save` runs (`DdonSave`), its class, and
// its field dump or `nullptr`.
#define DDON_ROOT(key, name, how, save, Class, ...)                                               \
    constexpr char ddon_no_instance_##key[] = #Class "::MyDTI::newInstance() returned null";      \
    constexpr DdonRoot ddon_root_##key =                                                          \
        ddon_root<::Class, DdonConstruct::how, DdonSave::save, ddon_no_instance_##key>(           \
            name, __VA_ARGS__);                                                                   \
    constexpr DdonLibraryRoot ddon_library_root_##key{&ddon_root_##key, ddon_place_path<::Class>, \
                                                      &ddon_root_files_##key};
#include "roots.inc"
#undef DDON_ROOT

}  // namespace

extern const DdonLibraryRoot* const ddon_library_roots[];
const DdonLibraryRoot* const ddon_library_roots[] = {
#define DDON_ROOT(key, ...) &ddon_library_root_##key,
#include "roots.inc"
#undef DDON_ROOT
    nullptr,
};
