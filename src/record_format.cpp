#include "record_format.hpp"
#include "checksum.hpp"
#include "constants.hpp"

namespace record_format {

std::array<std::byte, constants::header_size>
construct_header(std::uint64_t offset, std::uint32_t checksum,
                 std::uint16_t length, std::uint8_t type) {
	std::array<std::byte, constants::header_size> header{};
	std::byte *pos = header.data();

	// Write the fields into the header (little-endian)
	pos = write_LE(offset, pos);
	pos = write_LE(checksum, pos);
	pos = write_LE(length, pos);
	pos = write_LE(type, pos);

	return header;
}

std::vector<std::byte> construct_record(std::uint64_t offset, std::uint8_t type,
                                        std::span<const std::byte> data) {
	// Compute checksum and length from the data
	std::uint32_t checksum = checksum::crc32c(data);
	std::uint16_t length = static_cast<std::uint16_t>(data.size());

	// Construct 15-byte header (little-endian)
	std::array<std::byte, constants::header_size> header =
	    construct_header(offset, checksum, length, type);

	// Construct the record
	std::vector<std::byte> record;
	record.reserve(header.size() + data.size());
	record.append_range(header);
	record.append_range(data);

	return record;
}

template <FixedWidthUnsigned T>
std::byte *write_LE(const T value, std::byte *position) {
	// Assign bytes from value (beginning from the most significant byte) to
	// position.
	for (std::size_t i{}; i < sizeof(value); ++i) {
		*position = static_cast<std::byte>(value >> (8 * i));
		++position;
	}

	return position;
}

template std::byte *write_LE(std::uint8_t, std::byte *position);
template std::byte *write_LE(std::uint16_t, std::byte *position);
template std::byte *write_LE(std::uint32_t, std::byte *position);
template std::byte *write_LE(std::uint64_t, std::byte *position);

template <FixedWidthUnsigned T>
const std::byte *read_LE(T &value, const std::byte *position) {
	// Assign byte/s to value beginning from *position
	for (std::size_t i{}; i < sizeof(value); ++i) {
		value |= (static_cast<T>(*position) << (8 * i));
		++position;
	}

	return position;
}

template const std::byte *read_LE(std::uint8_t &, const std::byte *position);
template const std::byte *read_LE(std::uint16_t &, const std::byte *position);
template const std::byte *read_LE(std::uint32_t &, const std::byte *position);
template const std::byte *read_LE(std::uint64_t &, const std::byte *position);

} // namespace record_format
