#include "prx/libSceIcu/CharacterIteratorBounds.hpp"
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
    std::fprintf(stderr, "ICU CharacterIterator bounds check failed at line %u\n", location.line());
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

void Bounds() {
    alignas(8) unsigned char iterator[24]{};
    const std::int32_t fields[] = {40, 7, 5, 30};
    std::memcpy(iterator + 8, fields, sizeof(fields));
    Require(_ZNK6icu_6817CharacterIterator10startIndexEv_nid_postfix(iterator) == 5 && _ZNK6icu_6817CharacterIterator8endIndexEv_nid_postfix(iterator) == 30);
}

void Assignment() {
    alignas(8) unsigned char target[8];
    alignas(8) unsigned char source[8];
    std::memset(target, 1, sizeof(target));
    std::memset(source, 2, sizeof(source));
    Require(_ZN6icu_6824ForwardCharacterIteratoraSERKS0__nid_postfix(target, source) == target && target[0] == 1 && source[0] == 2);
}

}

int main() {
    Bounds();
    Assignment();
    RequireRejected([] { _ZNK6icu_6817CharacterIterator10startIndexEv_nid_postfix(Unmapped<void>()); });
}
