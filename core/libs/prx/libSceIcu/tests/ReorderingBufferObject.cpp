#include "prx/libSceIcu/ReorderingBufferObject.hpp"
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
    std::fprintf(stderr, "ICU ReorderingBuffer check failed at line %u\n", location.line());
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

void Construction() {
    const int impl = 0;
    int destination = 0;
    for (const auto construct : {_ZN6icu_6816ReorderingBufferC1ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix,
                                 _ZN6icu_6816ReorderingBufferC2ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix}) {
        Icu::ReorderingBufferObject buffer;
        std::memset(&buffer, 0x5a, sizeof(buffer));
        char16_t* const untouched = buffer.codePointStart;
        construct(&buffer, &impl, &destination);
        Require(buffer.impl == &impl && buffer.destination == &destination && !buffer.start && !buffer.reorderStart && !buffer.limit);
        Require(buffer.remainingCapacity == 0 && buffer.lastCC == 0 && buffer.codePointStart == untouched);
        Require(_ZNK6icu_6816ReorderingBuffer7isEmptyEv_nid_postfix(&buffer) == 1 && _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(&buffer) == 0);
    }
}

void Limits() {
    char16_t text[16]{};
    Icu::ReorderingBufferObject buffer{nullptr, nullptr, text, text + 4, text + 9, 7, 230, nullptr, nullptr};
    Require(_ZNK6icu_6816ReorderingBuffer7isEmptyEv_nid_postfix(&buffer) == 0 && _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(&buffer) == 9);
    Require(_ZNK6icu_6816ReorderingBuffer9getLastCCEv_nid_postfix(&buffer) == 230);
    _ZN6icu_6816ReorderingBuffer11setIteratorEv_nid_postfix(&buffer);
    Require(buffer.codePointStart == text + 9 && !buffer.codePointLimit);
    _ZN6icu_6816ReorderingBuffer18setReorderingLimitEPDs_nid_postfix(&buffer, text + 2);
    Require(buffer.start == text && buffer.reorderStart == text + 2 && buffer.limit == text + 2);
    Require(buffer.remainingCapacity == 14 && buffer.lastCC == 0 && _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(&buffer) == 2);
}

void Unreadable() {
    RequireRejected([] { _ZNK6icu_6816ReorderingBuffer6lengthEv_nid_postfix(Unmapped<Icu::ReorderingBufferObject>()); });
    RequireRejected([] { _ZN6icu_6816ReorderingBufferC1ERKNS_15Normalizer2ImplERNS_13UnicodeStringE_nid_postfix(Unmapped<Icu::ReorderingBufferObject>(), nullptr, nullptr); });
    RequireRejected([] { _ZN6icu_6816ReorderingBuffer18setReorderingLimitEPDs_nid_postfix(Unmapped<Icu::ReorderingBufferObject>(), nullptr); });
}

}

int main() {
    Construction();
    Limits();
    Unreadable();
}
