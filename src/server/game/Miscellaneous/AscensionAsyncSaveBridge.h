#ifndef ASCENSION_ASYNC_SAVE_BRIDGE_H
#define ASCENSION_ASYNC_SAVE_BRIDGE_H

#include <cstdint>

namespace AscensionAsyncSaveBridge
{
inline bool (*HasAnyPending)(std::uint32_t) = nullptr;
}

#endif
