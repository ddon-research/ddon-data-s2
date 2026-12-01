// The field dump: a generated driver walks the loaded
// table through its own accessors (`getDataNum`, `getData(i)`) and writes
// each record's fields as JSON, with the offset each field has on the host,
// so the report can check the host layout against DWARF's before it
// compares a value. Included by a driver before the bundle's headers. It
// never interprets file bytes: it prints what the root's `load` stored.
#pragma once

#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <string>
#include <type_traits>
#include <utility>

#include "runtime.h"

// Whether `T` has the table accessors the dump walks.
template <class T, class = void>
struct ddon_is_table : std::false_type {};
template <class T>
struct ddon_is_table<T, std::void_t<decltype(std::declval<T&>().getDataNum()),
                                    decltype(std::declval<T&>().getData(0u))>> : std::true_type {};

// One field as JSON: its name, its offset on the host, and its value.
// Integers and enums are decimal text (64 bits stay exact), floats their
// bits and text, a bool `true`/`false`; any other type is `unprinted`.
template <class T>
void ddon_dump_field(std::string& out, const char* name, const void* record, const T& value) {
    long offset =
        static_cast<long>(reinterpret_cast<const char*>(&value) - static_cast<const char*>(record));
    out += "{\"name\":\"";
    out += name;
    out += "\",\"offset\":";
    out += std::to_string(offset);
    out += ",\"size\":";
    out += std::to_string(sizeof(T));
    if constexpr (std::is_same_v<T, bool>) {
        out += ",\"kind\":\"bool\",\"value\":";
        out += value ? "true" : "false";
    } else if constexpr (std::is_enum_v<T> || std::is_integral_v<T>) {
        using Integer =
            std::conditional_t<std::is_enum_v<T>, std::underlying_type<T>, std::common_type<T>>;
        using U = typename Integer::type;
        out += std::is_enum_v<T> ? ",\"kind\":\"enum\"" : "";
        if constexpr (std::is_signed_v<U>) {
            out += std::is_enum_v<T> ? "" : ",\"kind\":\"signed\"";
            out += ",\"value\":\"" + std::to_string(static_cast<std::int64_t>(value)) + "\"";
        } else {
            out += std::is_enum_v<T> ? "" : ",\"kind\":\"unsigned\"";
            out += ",\"value\":\"" + std::to_string(static_cast<std::uint64_t>(value)) + "\"";
        }
    } else if constexpr (std::is_floating_point_v<T>) {
        std::uint64_t bits = 0;
        std::memcpy(&bits, &value, sizeof(T) < sizeof bits ? sizeof(T) : sizeof bits);
        // The longest text is 24 + 16 hex digits + 11 + a 24-character
        // `%.17g` (`-1.2345678901234567e-300`) + the quote: 76 bytes. 64 cut
        // the closing quote off `-0.80000001192092896`.
        char text[128];
        std::snprintf(text, sizeof text,
                      ",\"kind\":\"float\",\"bits\":\"%" PRIx64 "\",\"value\":\"%.17g\"", bits,
                      static_cast<double>(value));
        out += text;
    } else {
        out += ",\"kind\":\"unprinted\"";
    }
    out += "}";
}

// A record class's dumped fields, specialized per record by the generated
// unit: its `name`, and `each(p, field)`, which calls `field(name, p->member)`
// for each named, non-bitfield member in DWARF member order.
template <class Record>
struct ddon_fields;

// A table root's field dump: the loaded table's records through its own
// accessors, each field with its host offset. `Records` are the candidate
// record classes; one is dumped only when it is the type `getData` returns,
// and a table of any other record writes `{"record":null}`.
template <class Root, class... Records>
void ddon_dump_table(void* root) {
    Root& table = *static_cast<Root*>(root);
    if constexpr (ddon_is_table<Root>::value) {
        using Record = std::remove_cv_t<std::remove_pointer_t<decltype(table.getData(0u))>>;
        if constexpr ((std::is_same_v<Record, Records> || ...)) {
            using Fields = ddon_fields<Record>;
            std::string out = "{\"record\":\"" + std::string(Fields::name) +
                              "\",\"size\":" + std::to_string(sizeof(Record));
            auto count = table.getDataNum();
            out += ",\"count\":" + std::to_string(count) + ",\"records\":[";
            for (decltype(count) i = 0; i < count; ++i) {
                const Record* p = table.getData(i);
                out += i ? ",[" : "[";
                if (p) {
                    bool first = true;
                    Fields::each(p, [&](const char* name, const auto& value) {
                        if (!first) {
                            out += ',';
                        }
                        first = false;
                        ddon_dump_field(out, name, p, value);
                    });
                }
                out += ']';
            }
            out += "]}";
            ddon_dump_append(out.data(), out.size());
        } else {
            const char none[] = "{\"record\":null}";
            ddon_dump_append(none, sizeof none - 1);
        }
    }
}
