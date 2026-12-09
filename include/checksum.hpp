#pragma once
#include <cstdint>
#include <span>

namespace checksum {

/**
 * Computes the CRC32C checksum over an entire record (header + data). The
 * implementation relies on the CRC32 hardware instruction, so the machine
 * running this must support SSE4.2.
 *
 * @param record
 * @return The checksum value.
 */
std::uint32_t crc32c(std::span<const std::byte> record);

} // namespace checksum
