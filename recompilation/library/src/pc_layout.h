// What the formats of `pc_layout.cpp` share. The PC client is a 32-bit program
// and the PS4's a 64-bit one, and many of the game's formats hold pointers or
// offsets in the width of the program that wrote them. A format is one walk
// over the file from its start to its end, which reads the layout of one side
// and writes the other's, so the same rules serve both directions.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace ddon {
namespace pc_layout {

// A pointer as each side writes it. A record that holds one is a template over
// the pointer's type: `sizeof` and the gaps before the pointer follow from it.
using Pc = std::uint32_t;
using Ps4 = std::uint64_t;

// A record to write: a gap in it is zero, as the client's files have it.
template <class Record>
struct Blank : Record {
    Blank() { std::memset(static_cast<void*>(this), 0, sizeof(Record)); }
};

// The file that is read, in order, and the one that is written. The first rule
// that does not hold is kept in `refused`; every read after it gives zeros, so
// a format states its rules without a way out after each. A loop asks `good`.
class Walk {
public:
    Walk(const void* bytes, std::size_t size)
        : mBytes(static_cast<const unsigned char*>(bytes)), mSize(size) {
        out.reserve(size + size / 8 + 256);
    }

    std::vector<unsigned char> out;
    const char* refused = nullptr;

    bool good() const { return refused == nullptr; }
    std::size_t size() const { return mSize; }
    std::size_t at() const { return mAt; }
    void holds(bool rule, const char* why) {
        if (!rule && good()) {
            refused = why;
        }
    }

    // The record at `offset`, which stays unread.
    template <class Record>
    Record peek(std::size_t offset) {
        Record record;
        std::memset(static_cast<void*>(&record), 0, sizeof record);
        if (has(offset, sizeof record)) {
            std::memcpy(static_cast<void*>(&record), mBytes + offset, sizeof record);
        }
        return record;
    }
    template <class Record>
    Record read() {
        const Record record = peek<Record>(mAt);
        mAt += sizeof record;
        return record;
    }
    template <class Record>
    void write(const Record& record) {
        const auto* first = reinterpret_cast<const unsigned char*>(&record);
        out.insert(out.end(), first, first + sizeof record);
    }

    // The next `count` bytes, and all that are left: the same on both sides.
    void copy(std::size_t count) {
        if (has(mAt, count)) {
            out.insert(out.end(), mBytes + mAt, mBytes + mAt + count);
            mAt += count;
        }
    }
    void copy_rest() { copy(mAt <= mSize ? mSize - mAt : 0); }

    // A pointer or an offset in the width of the side that is written.
    template <class To>
    To fitted(std::uint64_t value) {
        holds(value <= static_cast<To>(-1), "an offset does not fit in 32 bits");
        return static_cast<To>(value);
    }

private:
    bool has(std::size_t offset, std::size_t count) {
        holds(offset <= mSize && count <= mSize - offset, "the file is cut short");
        return good();
    }

    const unsigned char* mBytes;
    std::size_t mSize;
    std::size_t mAt = 0;
};

}  // namespace pc_layout
}  // namespace ddon
