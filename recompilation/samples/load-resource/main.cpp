// load-resource: loads one resource file of the game with the reconstructed
// library, the way the engine does, through the load/save library's API
// (library/include/ddon/resource.h).
//
//   load-resource <root class> <file> [options]
//   load-resource <root class> --list <file of paths> [options]
//
// The library opens the file as an MtStream, creates the resource class
// through its MtDTI (the class registry's descriptor), and calls the
// resource's own virtual `load`. Every byte it interprets is interpreted by
// the reconstructed `load`, never by code here.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "ddon/resource.h"

namespace {

// The command line's options, each a value as given.
struct Options {
    const char* save = nullptr;
    const char* list = nullptr;
    const char* data = nullptr;
    const char* game_path = nullptr;
    const char* inner = nullptr;
};

// Each option's flag.
struct Flag {
    const char* name;
    const char* Options::*value;
};
constexpr Flag kFlags[] = {
    {"--save", &Options::save},           {"--list", &Options::list},   {"--data", &Options::data},
    {"--game-path", &Options::game_path}, {"--inner", &Options::inner},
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

// The file a trap names: the one loading when it happened.
const char* g_current = nullptr;

int usage(const char* program) {
    std::fprintf(stderr,
                 "usage: %s <root class> <file> [--data <rom>] [--game-path <path>]\n"
                 "       [--inner in-place|placeholder|isolate] [--save <out>]\n"
                 "   or: %s <root class> --list <file of paths> [--data <rom>] [--inner ...]\n"
                 "roots:",
                 program, program);
    for (const char* const* root = ddon::roots(); *root != nullptr; ++root) {
        std::fprintf(stderr, " %s", *root);
    }
    std::fprintf(stderr, "\n");
    return 2;
}

// A function the reconstruction lacks was reached (cmake/traps.cmake writes
// one for each): nothing can unwind, so the program ends here, naming it.
[[noreturn]] void on_trap(const char* name) {
    std::fflush(stdout);
    std::fprintf(stderr, "load-resource: %s: the load reached %s, which the reconstruction lacks\n",
                 g_current != nullptr ? g_current : "(no file)", name);
    std::_Exit(3);
}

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

// The save's bytes against the file's.
std::string compare(const std::vector<unsigned char>& file,
                    const std::vector<unsigned char>& saved) {
    std::size_t n = file.size() < saved.size() ? file.size() : saved.size();
    for (std::size_t at = 0; at < n; ++at) {
        if (file[at] != saved[at]) {
            char text[64];
            std::snprintf(text, sizeof text, "first difference at 0x%zx", at);
            return text;
        }
    }
    if (file.size() != saved.size()) {
        char text[96];
        std::snprintf(text, sizeof text, "%zu bytes, the file %zu", saved.size(), file.size());
        return text;
    }
    return "round trip ok";
}

const char* route_name(ddon::SaveRoute route) {
    return route == ddon::SaveRoute::own ? "own" : "derived";
}

// One file loaded, with what it reached; with `--save`, saved and compared.
// Returns 0 for a whole load (and a round trip, when saving), else 1.
int run_one(const char* root, const char* path, const ddon::LoadOptions& load,
            const char* save_path) {
    g_current = path;
    ddon::LoadResult result = ddon::load_file(root, path, load);
    std::printf("%s %s: %s, read %u of %u bytes\n", root, path, ddon::status_name(result.status),
                static_cast<unsigned>(result.consumed), static_cast<unsigned>(result.size));
    for (const std::string& stub : result.stubs) {
        std::printf("  stub reached: %s\n", stub.c_str());
    }
    for (const ddon::InnerRequest& inner : result.inner) {
        std::printf("  inner %s %s (%s, mode %u): %s\n", inner.class_name.c_str(),
                    inner.path.c_str(), inner.via.c_str(), inner.mode, inner.outcome.c_str());
    }
    if (result.status != ddon::Status::ok) {
        return 1;
    }
    int code = 0;
    if (save_path != nullptr) {
        ddon::SaveResult saved = ddon::save(result.resource);
        std::printf("save (%s): %s, %zu bytes", route_name(saved.route),
                    ddon::status_name(saved.status), saved.bytes.size());
        for (const std::string& stub : saved.stubs) {
            std::printf("\n  stub reached: %s", stub.c_str());
        }
        if (saved.status == ddon::Status::ok) {
            std::vector<unsigned char> file;
            std::string verdict =
                read_file(path, file) ? compare(file, saved.bytes) : "the file is unreadable";
            bool written = write_file(save_path, saved.bytes);
            std::printf(" to %s: %s%s\n", save_path, verdict.c_str(),
                        written ? "" : " (could not write it)");
            code = verdict == "round trip ok" && written ? 0 : 1;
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

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        return usage(argv[0]);
    }
    ddon::set_trap_handler(on_trap);
    const char* root = argv[1];
    std::vector<std::string> files;
    Options options;
    for (int i = 2; i < argc; ++i) {
        const char* arg = argv[i];
        if (i == 2 && arg[0] != '-') {
            files.push_back(arg);
            continue;
        }
        const Flag* flag = nullptr;
        for (const Flag& known : kFlags) {
            flag = std::strcmp(known.name, arg) == 0 ? &known : flag;
        }
        if (flag == nullptr || i + 1 == argc) {
            return usage(argv[0]);
        }
        options.*flag->value = argv[++i];
    }
    ddon::LoadOptions load;
    load.data_root = options.data;
    load.game_path = options.game_path;
    // This program's default: the library's own, `isolate`, where the host
    // can fork; `in_place` on Windows, which cannot.
#if defined(_WIN32)
    load.inner = ddon::InnerLoads::in_place;
#else
    load.inner = ddon::InnerLoads::isolate;
#endif
    bool inner_known = options.inner == nullptr;
    for (const InnerMode& inner : kInnerModes) {
        if (options.inner != nullptr && std::strcmp(inner.name, options.inner) == 0) {
            load.inner = inner.mode;
            inner_known = true;
        }
    }
    bool known = false;
    for (const char* const* name = ddon::roots(); *name != nullptr; ++name) {
        known |= std::strcmp(*name, root) == 0;
    }
    if (!known) {
        std::fprintf(stderr, "load-resource: no root named %s\n", root);
        return usage(argv[0]);
    }
    // One file, or a list's files without `--save`, which names one output.
    bool one = options.list == nullptr && files.size() == 1;
    bool listed = options.list != nullptr && files.empty() && options.save == nullptr;
    if (!inner_known || !(one || listed)) {
        return usage(argv[0]);
    }
    if (listed && !read_list(options.list, files)) {
        std::fprintf(stderr, "load-resource: cannot read %s\n", options.list);
        return 2;
    }
    for (const std::string& stub : ddon::setup_stubs()) {
        std::printf("set-up reached: %s\n", stub.c_str());
    }
    // The exit code is the worst; a trap still ends the program, naming the
    // file.
    int worst = 0;
    for (const std::string& file : files) {
        int code = run_one(root, file.c_str(), load, options.save);
        worst = code > worst ? code : worst;
    }
    return worst;
}
