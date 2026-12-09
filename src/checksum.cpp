#include "checksum.hpp"
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace checksum {

std::uint32_t crc32c(std::span<const std::byte> record) {
	std::uint32_t crc = 0xFFFFFFFFu;
	std::size_t num_bytes = record.size();
	const std::byte *pos = record.data();

	// process 8 bytes at a time
	while (num_bytes >= 8) {
		std::uint64_t value{};
		std::memcpy(&value, pos, 8);

		crc = static_cast<std::uint32_t>(_mm_crc32_u64(crc, value));

		num_bytes -= 8;
		pos += 8;
	}

	// process remaining bytes
	while (num_bytes > 0) {
		std::uint8_t value{};
		std::memcpy(&value, pos, 1);

		crc = _mm_crc32_u8(crc, value);

		--num_bytes;
		++pos;
	}

	return ~crc; // standard final XOR
}

} // namespace checksum
