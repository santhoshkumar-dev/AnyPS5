#include "prx/libSceIcu/BytesDictionaryMatcherObject.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <stdexcept>
#include <cstring>

namespace {

void Require(bool value, std::source_location location = std::source_location::current()) {
    if (value) return;
    std::fprintf(stderr, "ICU BytesDictionaryMatcher check failed at line %u\n", location.line());
    std::abort();
}

template<class TCall>
void RequireRejected(TCall call, std::source_location location = std::source_location::current()) {
    errno = 77;
    try {
        call();
    } catch (const std::invalid_argument&) {
        Require(errno == 77, location);
        return;
    }
    Require(false, location);
}

template<class TValue>
TValue* Unmapped() {
    return reinterpret_cast<TValue*>(std::uintptr_t{0x1000});
}

struct Matcher {
    alignas(8) unsigned char raw[32]{};

    explicit Matcher(std::int32_t constant) {
        std::memcpy(raw + 16, &constant, sizeof(constant));
    }
};

void Offsets() {
    const Matcher thai(0x1000e00);
    const struct {
        std::int32_t codePoint;
        std::int32_t unit;
    } cases[] = {{0xe00, 0}, {0xe01, 1}, {0xefd, 0xfd}, {0xefe, -1}, {0xdff, -1}, {0x200d, 0xff}, {0x200c, 0xfe}, {0x10ffff, -1}, {-1, -1}};
    for (const auto& value : cases) Require(_ZNK6icu_6822BytesDictionaryMatcher9transformEi_nid_postfix(thai.raw, value.codePoint) == value.unit);
}

void Plain() {
    for (const std::int32_t constant : {0, 0xe00, 0x2000e00}) {
        const Matcher matcher(constant);
        for (const std::int32_t codePoint : {0, 0xe01, 0x200d, 0x10ffff}) Require(_ZNK6icu_6822BytesDictionaryMatcher9transformEi_nid_postfix(matcher.raw, codePoint) == codePoint);
        Require(_ZNK6icu_6822BytesDictionaryMatcher7getTypeEv_nid_postfix(matcher.raw) == 0);
    }
}

}

int main() {
    Offsets();
    Plain();
    RequireRejected([] { _ZNK6icu_6822BytesDictionaryMatcher9transformEi_nid_postfix(Unmapped<void>(), 0); });
}
