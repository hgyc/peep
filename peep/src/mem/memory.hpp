#pragma once

#include <windows.h>
#include <optional>
#include <vector>
#include <cstdint>

void walk_memory(HANDLE proc);
uintptr_t find_image_base(HANDLE proc);

template <typename T>
[[nodiscard]] std::optional<T> read_remote(HANDLE proc, const void* addr) {
    T out{};
    SIZE_T n = 0;
    if (!ReadProcessMemory(proc, addr, &out, sizeof(T), &n))
        return std::nullopt;
    if (n != sizeof(T))
        return std::nullopt;
    return out;
}

//атрибут с++17 в обертке для возможного нулевого значения динамического буфер байта
[[nodiscard]] std::optional<std::vector<uint8_t>>
read_bytes(HANDLE proc, const void* addr, size_t size);