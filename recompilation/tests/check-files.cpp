// check-files: loads files of the game with the load-resource sample and holds
// what becomes of each against a recorded table, so a change that breaks a
// class's load or save is seen. No file of the game comes with the project:
// DDON_ROM, or --rom, names the client's `rom` folder with its archives
// unpacked.
//
//   check-files --program <load-resource> --tables <folder> [options]
//     --rom <folder>     in place of DDON_ROM
//     --all              every file of the folder, against classes.tsv
//     --write            record what the folder gives as the new tables
//     --report <file>    the last line, in a file too
//
// files.tsv names a few files of each class, classes.tsv counts every class's
// files. A file's result is one of:
//   round-trip         the load takes the whole file, and the class's own save
//                      gives its bytes back
//   loads              the load takes the whole file; the class has no save
//                      that this project can run
//   saves-other-bytes  it loads, and its save writes other bytes
//   refused            the game's own load refuses the file
//   not-opened         an archive with resources that its load loads too, which
//                      this check does not do: the load stops there
//   pc-format          the PC client's own format, which the game's PS4 code
//                      does not read and the library cannot load
//   gap                the load does not end: it reaches a function that the
//                      project lacks, reads the file wrongly, or crashes
// The first four must stay as recorded; the last three may get better. Exit
// code 0: as recorded; 1: something changed; 77: not
// run.

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#define popen _popen
#define pclose _pclose
#else
#include <sys/wait.h>
#endif

namespace fs = std::filesystem;

namespace {

constexpr std::array<const char*, 7> kResults = {
    "round-trip", "loads", "saves-other-bytes", "refused", "not-opened", "pc-format", "gap"};
// How many of kResults a change must keep, and how many of those load.
constexpr std::size_t kKept = 4;
constexpr std::size_t kLoading = 3;
constexpr std::size_t kGap = 6;
constexpr int kNotRun = 77;
// Files for one run of the program, so a class's crash costs little.
constexpr std::size_t kFilesARun = 200;
// The exit code of a program that reached a missing function, which it has
// said of its file.
constexpr int kTrapped = 3;

struct Options {
    std::string program, tables, rom, report;
    bool all = false;
    bool write = false;
};

struct File {
    std::string class_name, extension;
    std::string path;  // below the folder, with `/`
    std::uintmax_t bytes = 0;
};

struct Result {
    std::size_t kind = kGap;
    std::string why;
};

std::size_t kind_of(const std::string& name) {
    std::size_t at = 0;
    while (at < kResults.size() && name != kResults[at]) {
        ++at;
    }
    return at < kResults.size() ? at : kGap;
}

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> parts(1);
    for (char c : line) {
        if (c == '\t') {
            parts.emplace_back();
        } else if (c != '\r' && c != '\n') {
            parts.back() += c;
        }
    }
    return parts;
}

// A table's rows without its heading, each with `columns` cells; none when it
// is absent.
std::vector<std::vector<std::string>> read_table(const fs::path& path, std::size_t columns) {
    std::vector<std::vector<std::string>> rows;
    std::ifstream in(path);
    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        std::vector<std::string> row = split(line);
        row.resize(columns);
        rows.push_back(std::move(row));
    }
    return rows;
}

// `text` as one word of the shell that `popen` uses.
std::string quoted(const std::string& text) {
#if defined(_WIN32)
    return "\"" + text + "\"";
#else
    std::string out = "'";
    for (char c : text) {
        out += c == '\'' ? std::string("'\\''") : std::string(1, c);
    }
    return out + "'";
#endif
}

// Runs the program with `arguments`: its lines, and its exit code, or -1 for
// one that crashed.
std::pair<std::vector<std::string>, int> run(const std::string& program,
                                             const std::string& arguments) {
    std::string command = quoted(program) + " " + arguments;
#if defined(_WIN32)
    // cmd.exe takes one pair of quotes off the whole line.
    command = "\"" + command + "\"";
#endif
    std::vector<std::string> lines;
    std::FILE* pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) {
        return {lines, -1};
    }
    std::string line;
    for (int c = std::fgetc(pipe); c != EOF; c = std::fgetc(pipe)) {
        if (c == '\n') {
            lines.push_back(std::move(line));
            line.clear();
        } else {
            line += static_cast<char>(c);
        }
    }
    int status = pclose(pipe);
#if !defined(_WIN32)
    status = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
#endif
    return {lines, status};
}

// What becomes of `files`, in order. The program ends at a missing function
// or a crash, so the files after that one get another run.
void load(const Options& options, const fs::path& list, const std::vector<File>& files,
          std::size_t first, std::size_t last, std::vector<Result>& results) {
    while (first < last) {
        {
            std::ofstream out(list, std::ios::binary);
            for (std::size_t at = first; at < last; ++at) {
                out << options.rom << '/' << files[at].path << '\n';
            }
        }
        auto [lines, code] =
            run(options.program, "--results --inner placeholder --data " + quoted(options.rom) +
                                     " --list " + quoted(list.string()));
        for (const std::string& line : lines) {
            std::vector<std::string> cells = split(line);
            if (cells.size() == 3 && first < last) {
                results[first++] = {kind_of(cells[0]), cells[1]};
            }
        }
        if (first < last && code != kTrapped) {
            results[first++] = {kGap, "crashes"};
        }
    }
}

// What becomes of every one of `files`, on every thread of the machine.
std::vector<Result> load_all(const Options& options, const std::vector<File>& files) {
    std::vector<Result> results(files.size());
    std::vector<std::pair<std::size_t, std::size_t>> runs;
    for (std::size_t at = 0; at < files.size();) {
        std::size_t end = at + 1;
        while (end < files.size() && end - at < kFilesARun &&
               files[end].class_name == files[at].class_name) {
            ++end;
        }
        runs.emplace_back(at, end);
        at = end;
    }
    fs::path scratch =
        fs::temp_directory_path() /
        ("ddon-check-files-" + std::to_string(static_cast<unsigned long long>(
                                   fs::file_time_type::clock::now().time_since_epoch().count())));
    fs::create_directories(scratch);
    std::atomic<std::size_t> next{0};
    auto work = [&](std::size_t worker) {
        fs::path list = scratch / (std::to_string(worker) + ".txt");
        for (std::size_t at = next++; at < runs.size(); at = next++) {
            load(options, list, files, runs[at].first, runs[at].second, results);
        }
    };
    std::vector<std::thread> workers;
    std::size_t count = std::clamp<std::size_t>(std::thread::hardware_concurrency(), 1, 16);
    for (std::size_t worker = 0; worker < count; ++worker) {
        workers.emplace_back(work, worker);
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
    std::error_code ignored;
    fs::remove_all(scratch, ignored);
    return results;
}

// Each file of the folder that a class of the program reads, by class, then
// path.
std::vector<File> walk(const Options& options) {
    std::map<std::string, std::string> classes;
    for (const std::string& line : run(options.program, "--classes").first) {
        std::vector<std::string> cells = split(line);
        if (cells.size() == 2) {
            classes[cells[1]] = cells[0];
        }
    }
    std::vector<File> files;
    std::error_code error;
    fs::path root(options.rom);
    for (const fs::directory_entry& entry : fs::recursive_directory_iterator(
             root, fs::directory_options::skip_permission_denied, error)) {
        std::string extension = entry.path().extension().string();
        auto found = classes.find(extension.empty() ? extension : extension.substr(1));
        if (found != classes.end() && entry.is_regular_file(error)) {
            files.push_back({found->second, found->first,
                             entry.path().lexically_relative(root).generic_string(),
                             entry.file_size(error)});
        }
    }
    std::sort(files.begin(), files.end(), [](const File& a, const File& b) {
        return a.class_name != b.class_name ? a.class_name < b.class_name : a.path < b.path;
    });
    return files;
}

// One class's files by result.
struct Counts {
    std::string extension;
    std::array<std::size_t, kResults.size()> of{};
    // Why its files do not load, each reason with its files.
    std::map<std::string, std::size_t> why;
    std::size_t files() const {
        std::size_t sum = 0;
        for (std::size_t one : of) {
            sum += one;
        }
        return sum;
    }
};

std::map<std::string, Counts> counted(const std::vector<File>& files,
                                      const std::vector<Result>& results) {
    std::map<std::string, Counts> classes;
    for (std::size_t at = 0; at < files.size(); ++at) {
        Counts& counts = classes[files[at].class_name];
        counts.extension = files[at].extension;
        ++counts.of[results[at].kind];
        if (results[at].kind >= kLoading) {
            ++counts.why[results[at].why];
        }
    }
    return classes;
}

// The tables that `files` and their `results` make: every class's counts, and
// of each class up to three files a result, from small to large.
bool write_tables(const Options& options, const std::vector<File>& files,
                  const std::vector<Result>& results) {
    std::ofstream classes(fs::path(options.tables) / "classes.tsv", std::ios::binary);
    classes << "class\textension\tfiles";
    for (const char* name : kResults) {
        classes << '\t' << name;
    }
    classes << "\twhy files do not load\n";
    for (const auto& [name, counts] : counted(files, results)) {
        classes << name << '\t' << counts.extension << '\t' << counts.files();
        for (std::size_t one : counts.of) {
            classes << '\t' << one;
        }
        auto most = std::max_element(counts.why.begin(), counts.why.end(),
                                     [](auto& a, auto& b) { return a.second < b.second; });
        classes << '\t' << (most != counts.why.end() ? most->first : "") << '\n';
    }
    std::map<std::pair<std::string, std::size_t>, std::vector<std::size_t>> groups;
    for (std::size_t at = 0; at < files.size(); ++at) {
        groups[{files[at].class_name, results[at].kind}].push_back(at);
    }
    std::vector<std::size_t> chosen;
    for (auto& [key, group] : groups) {
        std::stable_sort(group.begin(), group.end(), [&](std::size_t a, std::size_t b) {
            return files[a].bytes < files[b].bytes;
        });
        std::size_t wanted = std::min<std::size_t>(key.second < kLoading ? 3 : 1, group.size());
        for (std::size_t n = 1; n <= wanted; ++n) {
            chosen.push_back(group[group.size() * n / (wanted + 1)]);
        }
    }
    std::sort(chosen.begin(), chosen.end());
    std::ofstream few(fs::path(options.tables) / "files.tsv", std::ios::binary);
    few << "class\textension\tfile\tbytes\tresult\twhy\n";
    for (std::size_t at : chosen) {
        few << files[at].class_name << '\t' << files[at].extension << '\t' << files[at].path << '\t'
            << files[at].bytes << '\t' << kResults[results[at].kind] << '\t' << results[at].why
            << '\n';
    }
    std::printf("check-files: %zu files of %zu classes recorded, %zu of them in files.tsv\n",
                files.size(), counted(files, results).size(), chosen.size());
    return static_cast<bool>(classes) && static_cast<bool>(few);
}

// The last line, on the screen and in the report.
int say(const Options& options, int code, const std::string& line) {
    std::printf("%s\n", line.c_str());
    if (!options.report.empty()) {
        std::ofstream(options.report, std::ios::binary) << line << '\n';
    }
    return code;
}

int say_result(const Options& options, std::size_t checked, const char* what, std::size_t changed,
               std::size_t better, std::size_t absent) {
    std::string line = "Game files: ";
    line += changed == 0 ? std::to_string(checked) + " " + what + " as recorded"
                         : std::to_string(changed) + " of " + std::to_string(checked) + " " + what +
                               " CHANGED";
    if (better != 0) {
        line += ", " + std::to_string(better) + " better";
    }
    if (absent != 0) {
        line += ", " + std::to_string(absent) + " not in this folder as they were recorded";
    }
    return say(options, changed == 0 ? 0 : 1, line);
}

std::string told(std::size_t kind, const std::string& why) {
    return why.empty() ? kResults[kind] : std::string(kResults[kind]) + " (" + why + ")";
}

// The few files of files.tsv.
int check_few(const Options& options) {
    std::vector<File> files;
    std::vector<Result> expected;
    std::size_t absent = 0;
    for (std::vector<std::string>& row : read_table(fs::path(options.tables) / "files.tsv", 6)) {
        std::error_code error;
        std::uintmax_t bytes = fs::file_size(options.rom + "/" + row[2], error);
        if (error || std::to_string(bytes) != row[3]) {
            ++absent;
            continue;
        }
        files.push_back({row[0], row[1], row[2], bytes});
        expected.push_back({kind_of(row[4]), row[5]});
    }
    if (files.empty()) {
        return say(options, kNotRun,
                   absent == 0 ? "Game files: NOT RUN, the project has no table of results"
                               : "Game files: NOT RUN, " + options.rom +
                                     " holds none of the recorded files");
    }
    std::vector<Result> results = load_all(options, files);
    std::size_t changed = 0;
    std::size_t better = 0;
    for (std::size_t at = 0; at < files.size(); ++at) {
        std::size_t was = expected[at].kind;
        std::size_t now = results[at].kind;
        if (was == now) {
            continue;
        }
        bool improved = was >= kKept && now < kLoading;
        ++(improved ? better : changed);
        std::printf("  %s %s %s: was %s, now %s\n", improved ? "better" : "CHANGED",
                    files[at].class_name.c_str(), files[at].path.c_str(), kResults[was],
                    told(now, results[at].why).c_str());
    }
    return say_result(options, files.size(), "files", changed, better, absent);
}

// How many files of a class load.
std::size_t loading(const Counts& counts) {
    std::size_t sum = 0;
    for (std::size_t kind = 0; kind < kLoading; ++kind) {
        sum += counts.of[kind];
    }
    return sum;
}

// The results that files of a class must keep and `now` has fewer of, or null.
const char* lost(const Counts& was, const Counts& now) {
    return now.of[0] < was.of[0]         ? "round trips"
           : loading(now) < loading(was) ? "loads"
           : now.of[3] < was.of[3]       ? "refusals"
           : now.of[kGap] > was.of[kGap] ? "files told apart"
                                         : nullptr;
}

// Every file of the folder, each class against its row of classes.tsv.
int check_all(const Options& options, const std::vector<File>& files,
              const std::vector<Result>& results) {
    std::map<std::string, Counts> now = counted(files, results);
    std::size_t changed = 0;
    std::size_t better = 0;
    std::size_t absent = 0;
    std::size_t checked = 0;
    for (std::vector<std::string>& row :
         read_table(fs::path(options.tables) / "classes.tsv", 4 + kResults.size())) {
        Counts was;
        for (std::size_t kind = 0; kind < kResults.size(); ++kind) {
            was.of[kind] = std::strtoul(row[3 + kind].c_str(), nullptr, 10);
        }
        const Counts& here = now[row[0]];
        if (here.files() != was.files()) {
            ++absent;
            std::printf("  %s: %zu files, recorded %zu: not compared\n", row[0].c_str(),
                        here.files(), was.files());
            continue;
        }
        ++checked;
        const char* fewer = lost(was, here);
        if (fewer == nullptr) {
            better += loading(was) < loading(here) ? 1 : 0;
            continue;
        }
        ++changed;
        std::printf("  CHANGED %s: fewer %s\n", row[0].c_str(), fewer);
        for (std::size_t kind = 0; kind < kResults.size(); ++kind) {
            if (was.of[kind] != here.of[kind]) {
                std::printf("    %s: was %zu, now %zu\n", kResults[kind], was.of[kind],
                            here.of[kind]);
            }
        }
        std::size_t shown = 0;
        for (std::size_t at = 0; at < files.size() && shown < 3; ++at) {
            std::size_t kind = results[at].kind;
            if (files[at].class_name == row[0] && here.of[kind] > was.of[kind]) {
                std::printf("    %s: %s\n", files[at].path.c_str(),
                            told(kind, results[at].why).c_str());
                ++shown;
            }
        }
    }
    if (checked == 0) {
        return say(options, kNotRun,
                   "Game files: NOT RUN, no class has the files that were recorded");
    }
    return say_result(options, checked, "classes", changed, better, absent);
}

int usage() {
    std::fputs(
        "usage: check-files --program <load-resource> --tables <folder> [--rom <folder>]\n"
        "                   [--all] [--write] [--report <file>]\n",
        stderr);
    return 2;
}

}  // namespace

int main(int argc, char** argv) {
    Options options;
    const char* rom = std::getenv("DDON_ROM");
    options.rom = rom != nullptr ? rom : "";
    const std::pair<const char*, std::string*> values[] = {{"--program", &options.program},
                                                           {"--tables", &options.tables},
                                                           {"--rom", &options.rom},
                                                           {"--report", &options.report}};
    for (int i = 1; i < argc; ++i) {
        bool known = std::strcmp(argv[i], "--all") == 0 || std::strcmp(argv[i], "--write") == 0;
        options.all |= std::strcmp(argv[i], "--all") == 0;
        options.write |= std::strcmp(argv[i], "--write") == 0;
        for (const auto& [name, value] : values) {
            if (!known && std::strcmp(argv[i], name) == 0 && i + 1 < argc) {
                *value = argv[++i];
                known = true;
            }
        }
        if (!known) {
            return usage();
        }
    }
    if (options.program.empty() || options.tables.empty()) {
        return usage();
    }
#if defined(_WIN32)
    // A program that crashes ends without a window that waits for a click;
    // the ones started here inherit it.
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
    std::replace(options.rom.begin(), options.rom.end(), '\\', '/');
    while (options.rom.size() > 1 && options.rom.back() == '/') {
        options.rom.pop_back();
    }
    std::error_code error;
    if (options.rom.empty() || !fs::is_directory(options.rom, error)) {
        return say(options, kNotRun,
                   options.rom.empty()
                       ? "Game files: NOT RUN, DDON_ROM does not name the client's rom folder"
                       : "Game files: NOT RUN, there is no folder " + options.rom);
    }
    options.program = fs::absolute(options.program).make_preferred().string();
    if (!options.all && !options.write) {
        return check_few(options);
    }
    std::vector<File> files = walk(options);
    if (files.empty()) {
        return say(options, kNotRun,
                   "Game files: NOT RUN, " + options.rom + " holds no file of a class");
    }
    std::printf("check-files: %zu files\n", files.size());
    std::fflush(stdout);
    std::vector<Result> results = load_all(options, files);
    if (options.write) {
        return write_tables(options, files, results) ? 0 : 1;
    }
    return check_all(options, files, results);
}
