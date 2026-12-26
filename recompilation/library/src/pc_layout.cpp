// The formats of the PC client that the library translates, one function each:
// a file in the client's 32-bit layout becomes the one that the class's PS4
// code reads, and the other way round (`pc_to_ps4` and `ps4_to_pc` in
// `resource.h`). A record has a struct where a pointer or an offset makes it
// differ between the two sides, or where its counts say how the file goes on;
// the names are the game's. A file that breaks a rule is refused and never
// guessed at.
#include "pc_layout.h"

#include <array>
#include <cstring>
#include <utility>

#include "resource.h"

namespace ddon {
namespace pc_layout {
namespace {

using std::uint16_t;
using std::uint32_t;
using std::uint64_t;

// rTexture (.tex): the header, a cube map's light factors, the offset of each
// level of each image, then the pixels, which are the same on both sides. The
// offsets count from the start of the file, so they move with their table.
struct TextureHeader {
    static constexpr uint32_t kMagic = 0x00584554;  // "TEX"
    static constexpr uint32_t kCube = 6;

    uint32_t magic;
    uint32_t version : 16, attr : 8, prebias : 4, type : 4;
    uint32_t level_count : 6, width : 13, height : 13;
    uint32_t array_count : 8, format : 8, depth : 16;
};
static_assert(sizeof(TextureHeader) == 0x10);

using LightFactors = std::array<float, 27>;

template <class From, class To>
void texture(Walk& walk) {
    const auto header = walk.peek<TextureHeader>(0);
    walk.holds(header.magic == TextureHeader::kMagic, "no TEX magic");
    const auto levels = std::size_t{header.level_count} * header.array_count;
    const std::size_t table =
        sizeof header + (header.type == TextureHeader::kCube ? sizeof(LightFactors) : 0);
    const uint64_t pixels = table + sizeof(From) * levels;
    const uint64_t moved_pixels = table + sizeof(To) * levels;
    walk.copy(table);
    uint64_t last = pixels;
    for (std::size_t i = 0; i < levels && walk.good(); ++i) {
        const uint64_t offset = walk.read<From>();
        walk.holds(i != 0 || offset == pixels, "the first offset is not the end of the table");
        walk.holds(offset >= last && offset <= walk.size(), "an offset outside the pixels");
        last = offset;
        walk.write(walk.fitted<To>(offset - pixels + moved_pixels));
    }
    walk.copy_rest();
}

// rModel (.mod): the header with the offsets of seven blocks, the count of the
// boundaries, then the blocks. Only the block of the primitives differs, and
// each block's offset moves by what has grown before it.
struct ModelCounts {
    static constexpr uint32_t kMagic = 0x00444f4d;  // "MOD"
    static constexpr uint16_t kVersion = 210;

    uint32_t magic;
    uint16_t version, joint_num, primitive_num, material_num;
    uint32_t vertex_num, index_num, polygon_num, vertexbuf_size, texture_num, parts_num;
};

template <class Pointer>
struct ModelHeader {
    // Joints, parts, materials, primitives, vertices, indices and the records
    // for new normals. An offset of 0 is a block that is not there.
    static constexpr std::size_t kBlocks = 7;
    static constexpr std::size_t kPrimitives = 3;

    ModelCounts counts;
    std::array<Pointer, kBlocks> blocks;
    std::array<float, 12> bounds;
    std::array<uint32_t, 4> modelinfo;
};
static_assert(sizeof(ModelHeader<Pc>) == 0x80 && sizeof(ModelHeader<Ps4>) == 0xa0);

template <class Pointer>
struct Primitive {
    std::array<uint32_t, 11> draw;  // what to draw, and with which material
    Pointer boundary;               // the load sets it
};
static_assert(sizeof(Primitive<Pc>) == 0x30 && sizeof(Primitive<Ps4>) == 0x38);

template <class From, class To>
void model(Walk& walk) {
    using Header = ModelHeader<From>;
    using BoundaryNum = uint32_t;
    const auto header = walk.read<Header>();
    walk.holds(header.counts.magic == ModelCounts::kMagic &&
                   header.counts.version == ModelCounts::kVersion,
               "no MOD magic of version 210");

    // The blocks stand in the order of their offsets, from the header's end on.
    const uint64_t first = sizeof header + sizeof(BoundaryNum);
    uint64_t last = 0;
    for (const uint64_t block : header.blocks) {
        if (block != 0) {
            walk.holds(last != 0 || block == first, "the first block is not after the header");
            walk.holds(block >= last && block <= walk.size(), "the blocks are out of order");
            last = block;
        }
    }
    walk.holds(last != 0, "no block");
    const std::size_t primitives = header.counts.primitive_num;
    const uint64_t start = header.blocks[Header::kPrimitives];
    const uint64_t end = start + sizeof(Primitive<From>) * primitives;
    walk.holds(primitives == 0 || start != 0, "primitives without a block");
    walk.holds(end <= walk.size(), "the file is cut short");

    Blank<ModelHeader<To>> moved;
    const uint64_t moved_start = start - sizeof header + sizeof moved;
    const uint64_t moved_end = moved_start + sizeof(Primitive<To>) * primitives;
    moved.counts = header.counts;
    moved.bounds = header.bounds;
    moved.modelinfo = header.modelinfo;
    for (std::size_t i = 0; i < Header::kBlocks; ++i) {
        const uint64_t block = header.blocks[i];
        if (block == 0) {
            continue;
        }
        const bool after = i > Header::kPrimitives;
        walk.holds(after ? block >= end : primitives == 0 || block <= start,
                   "a block inside the primitives");
        moved.blocks[i] =
            walk.fitted<To>(after ? block - end + moved_end : block - start + moved_start);
    }
    walk.write(moved);

    walk.copy(sizeof(BoundaryNum));
    if (primitives != 0 && walk.good()) {
        walk.copy(start - walk.at());
        for (std::size_t i = 0; i < primitives && walk.good(); ++i) {
            const auto primitive = walk.read<Primitive<From>>();
            Blank<Primitive<To>> to;
            to.draw = primitive.draw;
            to.boundary = walk.fitted<To>(primitive.boundary);
            walk.write(to);
        }
    }
    walk.copy_rest();
}

// rCollision (.sbc): the header, the size of the bounding volumes, the parts,
// then the volumes, triangles, vertices, materials and leaves, which are the
// same on both sides.
struct CollisionHeader {
    static constexpr uint32_t kMagic = 0x00434253;  // "SBC" and a byte that is free
    static constexpr uint32_t kMagicMask = 0x00ffffff;
    static constexpr uint32_t kVersion = 2011120600;

    uint32_t id, version;
    std::array<uint32_t, 2> space_division;
    uint16_t parts_num, material_num;
    std::array<uint32_t, 7> totals;
    std::array<float, 8> bounds;
    uint32_t volumes_size;
};
static_assert(sizeof(CollisionHeader) == 0x54);

template <class Pointer>
struct CollisionPart {
    std::array<float, 8> bounds;
    std::array<Pointer, 3> tables;     // the load sets them
    std::array<uint32_t, 7> geometry;  // its leaves, triangles and vertices, and its id
    std::array<uint32_t, sizeof(Pointer) / 4 + 1> padding;  // to the next 16 bytes
};
static_assert(sizeof(CollisionPart<Pc>) == 0x50 && sizeof(CollisionPart<Ps4>) == 0x60);

template <class From, class To>
void collision(Walk& walk) {
    const auto header = walk.peek<CollisionHeader>(0);
    walk.holds((header.id & CollisionHeader::kMagicMask) == CollisionHeader::kMagic &&
                   header.version == CollisionHeader::kVersion,
               "no SBC magic of version 2011120600");
    walk.copy(sizeof header);
    for (std::size_t i = 0; i < header.parts_num && walk.good(); ++i) {
        const auto part = walk.read<CollisionPart<From>>();
        Blank<CollisionPart<To>> moved;
        moved.bounds = part.bounds;
        for (std::size_t table = 0; table < part.tables.size(); ++table) {
            moved.tables[table] = walk.fitted<To>(part.tables[table]);
        }
        moved.geometry = part.geometry;
        // A save writes there what its memory held, so it is dropped unread.
        if constexpr (sizeof(From) == sizeof(Pc)) {
            walk.holds(part.padding == decltype(part.padding){}, "a byte of the padding is not 0");
        }
        walk.write(moved);
    }
    walk.copy_rest();
}

// rSoundBank (.sbkr): the header, the programs, then the elements and the
// buses, which are the same on both sides.
struct SoundBankHeader {
    static constexpr uint32_t kMagic = 0x524b4253;  // "SBKR"
    static constexpr uint32_t kVersion = 4;

    uint32_t magic, version, program_num, element_num, bus_num;
};
static_assert(sizeof(SoundBankHeader) == 0x14);

template <class Pointer>
struct SoundProgram {
    uint32_t number_and_elements;
    Pointer elements;  // an index in the file, which the load makes a pointer
    uint32_t random_and_bus;
};
static_assert(sizeof(SoundProgram<Pc>) == 0xc && sizeof(SoundProgram<Ps4>) == 0x18);

template <class From, class To>
void sound_bank(Walk& walk) {
    // An element is the path of its sound, ended by a zero, and its values.
    constexpr std::size_t kPathSize = 0x40, kElementValues = 0x50, kBus = 8;
    const auto header = walk.peek<SoundBankHeader>(0);
    walk.holds(
        header.magic == SoundBankHeader::kMagic && header.version == SoundBankHeader::kVersion,
        "no SBKR magic of version 4");
    walk.copy(sizeof header);
    for (uint32_t i = 0; i < header.program_num && walk.good(); ++i) {
        const auto program = walk.read<SoundProgram<From>>();
        Blank<SoundProgram<To>> moved;
        moved.number_and_elements = program.number_and_elements;
        moved.elements = walk.fitted<To>(program.elements);
        moved.random_and_bus = program.random_and_bus;
        walk.write(moved);
    }
    std::size_t end = walk.at();
    for (uint32_t i = 0; i < header.element_num && walk.good(); ++i) {
        std::size_t length = 0;
        while (length < kPathSize && walk.peek<char>(end + length) != 0) {
            ++length;
        }
        walk.holds(length < kPathSize, "an element's path of 64 bytes or more");
        end += length + 1 + kElementValues;
    }
    walk.holds(end + kBus * header.bus_num == walk.size(), "the buses do not end the file");
    walk.copy_rest();
}

// A class's format, in both directions.
struct Format {
    const char* class_name;
    void (*to_ps4)(Walk&);
    void (*to_pc)(Walk&);
};
constexpr Format kFormats[] = {
    {"rCollision", collision<Pc, Ps4>, collision<Ps4, Pc>},
    {"rModel", model<Pc, Ps4>, model<Ps4, Pc>},
    {"rSoundBank", sound_bank<Pc, Ps4>, sound_bank<Ps4, Pc>},
    {"rTexture", texture<Pc, Ps4>, texture<Ps4, Pc>},
};

Translation translate(const char* class_name, const void* bytes, std::size_t size,
                      void (*Format::*way)(Walk&)) {
    Translation result;
    for (const Format& format : kFormats) {
        if (class_name != nullptr && std::strcmp(format.class_name, class_name) == 0) {
            Walk walk(bytes, size);
            (format.*way)(walk);
            result.status = walk.good() ? Status::ok : Status::format_differs;
            if (walk.good()) {
                result.bytes = std::move(walk.out);
            } else {
                result.why = walk.refused;
            }
        }
    }
    return result;
}

}  // namespace
}  // namespace pc_layout

Translation pc_to_ps4(const char* class_name, const void* bytes, std::size_t size) {
    return pc_layout::translate(class_name, bytes, size, &pc_layout::Format::to_ps4);
}

Translation ps4_to_pc(const char* class_name, const void* bytes, std::size_t size) {
    return pc_layout::translate(class_name, bytes, size, &pc_layout::Format::to_pc);
}

}  // namespace ddon
