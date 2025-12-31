#pragma once

#define ENUM(name, type, ...) enum class name : type { __VA_ARGS__ };

namespace nltools {
    inline void throwException(...) {}
}
