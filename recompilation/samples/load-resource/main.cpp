// load-resource: loads resource files of the game with the reconstructed
// library, the way the engine does, through the load/save library's API
// (library/include/ddon/resource.h).
//
//   load-resource <file> [options]
//   load-resource --list <file of paths> [options]
//   load-resource --classes
//
// A file's extension names its class (`--classes` lists them). The library
// opens the file as an MtStream, creates the class through its MtDTI (the
// class registry's descriptor), and calls the class's own virtual `load`.
// Every byte it interprets is interpreted by the reconstructed `load`, never
// by code here.

#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "ddon/resource.h"

namespace {

// The command line's options: each value as given, each switch as set.
struct Options {
    const char* class_name = nullptr;
    const char* save = nullptr;
    const char* list = nullptr;
    const char* data = nullptr;
    const char* game_path = nullptr;
    const char* inner = nullptr;
    bool classes = false;
    bool results = false;
    bool verbose = false;
};

struct ValueFlag {
    const char* name;
    const char* Options::*value;
};
constexpr ValueFlag kValueFlags[] = {
    {"--class", &Options::class_name},    {"--save", &Options::save},   {"--list", &Options::list},
    {"--game-path", &Options::game_path}, {"--inner", &Options::inner}, {"--data", &Options::data},
};

struct Switch {
    const char* name;
    bool Options::*set;
};
constexpr Switch kSwitches[] = {
    {"--classes", &Options::classes},
    {"--results", &Options::results},
    {"--verbose", &Options::verbose},
};

// `--inner`'s values.
struct InnerMode {
    const char* name;
    ddon::InnerLoads mode;
};
constexpr InnerMode kInnerModes[] = {
    {"in-place", ddon::InnerLoads::in_place},
    {"placeholder", ddon::InnerLoads::placeholder},
    {"isolate", ddon::InnerLoads::isolate},
};

// What a missing function ends: the file at work, whether it had loaded by
// then, and how to say so.
struct Current {
    const char* file = nullptr;
    bool loaded = false;
    bool results = false;
};
Current g_current;

int usage() {
    std::fputs(
        "usage: load-resource <file> [--class <class>] [--save <out>] [--data <rom>]\n"
        "                     [--game-path <path>] [--inner in-place|placeholder|isolate]\n"
        "                     [--verbose]\n"
        "   or: load-resource --list <file of paths> [--results] [--data <rom>] [--inner ...]\n"
        "   or: load-resource --classes\n"
        "The file's extension names its class; --classes lists each class with its extension.\n",
        stderr);
    return 2;
}

// One line of `--results`: what became of a file, why, and the file. Written
// at once, since the next file may end the program.
void result_line(const char* result, const std::string& why, const char* file) {
    std::printf("%s\t%s\t%s\n", result, why.c_str(), file);
    std::fflush(stdout);
}

// A function the reconstruction lacks was reached (cmake/traps.cmake writes
// one for each): nothing can unwind, so the program ends here, naming it.
[[noreturn]] void on_trap(const ddon::Trap& trap) {
    if (g_current.results) {
        result_line(g_current.loaded ? "loads" : "gap",
                    std::string(g_current.loaded ? "its save reaches " : "reaches ") + trap.name,
                    g_current.file);
    } else {
        std::fflush(stdout);
        std::fprintf(stderr, "load-resource: %s: %s\n",
                     g_current.file != nullptr ? g_current.file : "(no file)",
                     ddon::trap_text(trap).c_str());
    }
    std::_Exit(3);
}

// The game's own load trusts its file: one that is damaged or cut short can
// send it outside its memory.
[[noreturn]] void on_crash() {
    if (g_current.results) {
        result_line(g_current.loaded ? "loads" : "gap",
                    g_current.loaded ? "its save crashes" : "crashes", g_current.file);
    } else {
        std::fflush(stdout);
        const std::string inner = ddon::inner_at_work();
        std::fprintf(stderr,
                     "load-resource: %s: the %s crashed%s%s: the file is damaged or cut short, or "
                     "the reconstruction is wrong there\n",
                     g_current.file != nullptr ? g_current.file : "(no file)",
                     g_current.loaded ? "save" : "load", inner.empty() ? "" : " in the inner file ",
                     inner.c_str());
    }
    std::_Exit(4);
}

#ifdef _WIN32
// Windows calls this before it unwinds the stack, over which such a load may
// have written. The declarations stand here because the project's `long` has
// 64 bits on Windows too, which the system's headers do not allow for.
struct Fault {
    const std::uint32_t* code;
    void* registers;
};
extern "C" __declspec(dllimport) void* AddVectoredExceptionHandler(
    std::uint32_t first, std::int32_t (*handler)(const Fault*));

std::int32_t on_fault(const Fault* fault) {
    switch (*fault->code) {
        case 0xC0000005u:  // access violation
        case 0xC000001Du:  // illegal instruction
        case 0xC0000094u:  // division by zero
        case 0xC00000FDu:  // stack overflow
            on_crash();
        default:
            return 0;  // the next handler's
    }
}

void watch_for_crashes() { AddVectoredExceptionHandler(1, on_fault); }
#else
void watch_for_crashes() {
    for (int fault : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) {
        std::signal(fault, [](int) { on_crash(); });
    }
}
#endif

bool read_file(const char* path, std::vector<unsigned char>& bytes) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return false;
    }
    bytes.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}

bool write_file(const char* path, const std::vector<unsigned char>& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()),
              static_cast<std::streamsize>(bytes.size()));
    return static_cast<bool>(out);
}

// How the saved bytes differ from the file's; empty when they are the same.
std::string difference(const std::vector<unsigned char>& file,
                       const std::vector<unsigned char>& saved) {
    std::size_t n = file.size() < saved.size() ? file.size() : saved.size();
    char text[96];
    for (std::size_t at = 0; at < n; ++at) {
        if (file[at] != saved[at]) {
            std::snprintf(text, sizeof text, "first difference at 0x%zx", at);
            return text;
        }
    }
    if (file.size() != saved.size()) {
        std::snprintf(text, sizeof text, "%zu bytes, the file %zu", saved.size(), file.size());
        return text;
    }
    return {};
}

// Why a load that is not `ok` is not, in a few words.
std::string why_not(const ddon::LoadResult& result) {
    switch (result.status) {
        case ddon::Status::stub_reached:
            return "reaches " + (result.stubs.empty() ? std::string("?") : result.stubs.front());
        case ddon::Status::not_whole:
            return result.consumed == result.size ? "reads past the end"
                   : result.inner.empty()
                       ? "bytes are left"
                       : "archives are not opened with their inner resources here";
        case ddon::Status::format_differs:
            return result.why;
        default:
            return ddon::status_name(result.status);
    }
}

// One file loaded and, where its class has a save, saved: one line.
int run_for_results(const char* class_name, const char* path, const ddon::LoadOptions& load) {
    ddon::LoadResult result = ddon::load_file(class_name, path, load);
    if (result.status != ddon::Status::ok) {
        bool unopened = result.status == ddon::Status::not_whole &&
                        result.consumed != result.size && !result.inner.empty() &&
                        load.inner == ddon::InnerLoads::placeholder;
        const char* word = result.status == ddon::Status::format_differs        ? "pc-format"
                           : result.status == ddon::Status::load_returned_false ? "refused"
                           : unopened                                           ? "not-opened"
                                                                                : "gap";
        result_line(word, why_not(result), path);
        return 1;
    }
    g_current.loaded = true;
    ddon::SaveResult saved = ddon::save(result.resource);
    std::vector<unsigned char> file;
    if (saved.status == ddon::Status::no_save) {
        result_line("loads", "", path);
    } else if (saved.status != ddon::Status::ok) {
        result_line("loads",
                    !saved.stubs.empty() ? "its save reaches " + saved.stubs.front()
                    : !saved.why.empty() ? "its save breaks the file's format: " + saved.why
                                         : ddon::status_name(saved.status),
                    path);
    } else if (!read_file(path, file)) {
        result_line("gap", "the file cannot be read", path);
    } else {
        std::string differs = difference(file, saved.bytes);
        result_line(differs.empty() ? "round-trip" : "saves-other-bytes", differs, path);
    }
    ddon::destroy(std::move(result.resource));
    return 0;
}

// One file loaded, with what it reached; with `--save`, saved and compared.
// Returns 0 for a whole load (and a round trip, when saving), else 1.
int run_one(const char* class_name, const char* path, const ddon::LoadOptions& load,
            const char* save_path) {
    ddon::LoadResult result = ddon::load_file(class_name, path, load);
    if (result.status == ddon::Status::format_differs) {
        std::printf("%s %s: %s\n", class_name, path, ddon::pc_format_text(result.why).c_str());
        return 1;
    }
    if (result.status == ddon::Status::io_error) {
        std::printf("%s %s: %s\n", class_name, path, ddon::status_name(result.status));
        return 1;
    }
    bool asked_for_more =
        result.status == ddon::Status::not_whole && result.consumed == result.size;
    std::printf("%s %s: %s, read %u of %u bytes%s\n", class_name, path,
                ddon::status_name(result.status), static_cast<unsigned>(result.consumed),
                static_cast<unsigned>(result.size),
                asked_for_more ? " and asked for more: the file is cut short, or its load reads it "
                                 "wrongly"
                               : "");
    for (const std::string& stub : result.stubs) {
        std::printf("  stub reached: %s\n", stub.c_str());
    }
    for (const ddon::InnerRequest& inner : result.inner) {
        std::printf("  inner %s %s: %s\n", inner.class_name.c_str(), inner.path.c_str(),
                    inner.outcome.c_str());
    }
    if (result.status != ddon::Status::ok) {
        return 1;
    }
    g_current.loaded = true;
    int code = 0;
    if (save_path != nullptr) {
        ddon::SaveResult saved = ddon::save(result.resource);
        if (saved.status == ddon::Status::no_save) {
            std::printf("save: this class has no save");
        } else {
            std::printf("save: %s, %zu bytes", ddon::status_name(saved.status), saved.bytes.size());
        }
        if (!saved.why.empty()) {
            std::printf(" (%s)", saved.why.c_str());
        }
        for (const std::string& stub : saved.stubs) {
            std::printf("\n  stub reached: %s", stub.c_str());
        }
        if (saved.status == ddon::Status::ok) {
            std::vector<unsigned char> file;
            std::string differs =
                read_file(path, file) ? difference(file, saved.bytes) : "the file is unreadable";
            bool written = write_file(save_path, saved.bytes);
            std::printf(" to %s: %s%s\n", save_path,
                        differs.empty() ? "round trip ok" : differs.c_str(),
                        written ? "" : " (could not write it)");
            code = differs.empty() && written ? 0 : 1;
        } else {
            std::printf("\n");
            code = 1;
        }
    }
    unsigned left = ddon::destroy(std::move(result.resource));
    if (left != 0) {
        std::printf("  %u inner resources left after destroy\n", left);
    }
    std::fflush(stdout);
    return code;
}

// `--list`'s files, one per line (a CRLF line and an empty one allowed); false
// when the list cannot be read.
bool read_list(const char* list, std::vector<std::string>& files) {
    std::ifstream in(list);
    if (!in) {
        return false;
    }
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            files.push_back(line);
        }
    }
    return true;
}

// The arguments' options and files; false for one that is unknown or lacks
// its value.
bool parse(int argc, char** argv, Options& options, std::vector<std::string>& files) {
    for (int i = 1; i < argc; ++i) {
        const char* arg = argv[i];
        if (arg[0] != '-') {
            files.push_back(arg);
            continue;
        }
        bool known = false;
        for (const Switch& one : kSwitches) {
            if (std::strcmp(one.name, arg) == 0) {
                options.*one.set = true;
                known = true;
            }
        }
        for (const ValueFlag& one : kValueFlags) {
            if (std::strcmp(one.name, arg) == 0 && i + 1 < argc) {
                options.*one.value = argv[++i];
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

// The class of `file`: the one asked for, else its extension's; null, with
// the reason said, for neither.
const char* class_of(const Options& options, const char* file) {
    if (options.class_name == nullptr) {
        const char* name = ddon::class_of(file);
        if (name == nullptr) {
            std::fprintf(stderr, "load-resource: %s: no class has this extension (--classes)\n",
                         file);
        }
        return name;
    }
    for (const char* const* name = ddon::classes(); *name != nullptr; ++name) {
        if (std::strcmp(*name, options.class_name) == 0) {
            return *name;
        }
    }
    std::fprintf(stderr, "load-resource: no class named %s (--classes)\n", options.class_name);
    return nullptr;
}

}  // namespace

int main(int argc, char** argv) {
    Options options;
    std::vector<std::string> files;
    if (!parse(argc, argv, options, files)) {
        return usage();
    }
    if (options.classes) {
        for (const char* const* name = ddon::classes(); *name != nullptr; ++name) {
            std::printf("%s\t%s\n", *name, ddon::extension_of(*name));
        }
        return 0;
    }
    ddon::LoadOptions load;
    load.data_root = options.data;
    load.game_path = options.game_path;
    bool inner_known = options.inner == nullptr;
    for (const InnerMode& inner : kInnerModes) {
        if (options.inner != nullptr && std::strcmp(inner.name, options.inner) == 0) {
            load.inner = inner.mode;
            inner_known = true;
        }
    }
    // One file, or a list's files without `--save`, which names one output.
    bool one = options.list == nullptr && files.size() == 1;
    bool listed = options.list != nullptr && files.empty() && options.save == nullptr;
    if (!inner_known || !(one || listed)) {
        return usage();
    }
#ifdef _WIN32
    if (load.inner == ddon::InnerLoads::isolate) {
        std::fputs("load-resource: --inner isolate works only on Linux\n", stderr);
        return 2;
    }
#endif
    if (listed && !read_list(options.list, files)) {
        std::fprintf(stderr, "load-resource: cannot read %s\n", options.list);
        return 2;
    }
    ddon::set_trap_handler(on_trap);
    watch_for_crashes();
    g_current.results = options.results;
    if (options.verbose) {
        for (const std::string& stub : ddon::setup_stubs()) {
            std::printf("set-up reached: %s\n", stub.c_str());
        }
    }
    // The exit code is the worst; a missing function still ends the program,
    // naming the file.
    int worst = 0;
    for (const std::string& file : files) {
        g_current.file = file.c_str();
        g_current.loaded = false;
        const char* class_name = class_of(options, file.c_str());
        if (class_name == nullptr) {
            return 2;
        }
        int code = options.results ? run_for_results(class_name, file.c_str(), load)
                                   : run_one(class_name, file.c_str(), load, options.save);
        worst = code > worst ? code : worst;
    }
    return worst;
}
