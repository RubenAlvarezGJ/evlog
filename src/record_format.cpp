#include "record_format.hpp"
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

std::vector<std::byte>
construct_record(const std::array<std::byte, constants::header_size> &header,
                 std::span<const std::byte> data) {
	std::vector<std::byte> record{};

	// append header bytes to record
	for (std::size_t i{}; i < header.size(); ++i) {
		record.push_back(header.at(i));
	}

	// append data bytes to record
	for (std::size_t i{}; i < data.size_bytes(); ++i) {
		record.push_back(data[i]);
	}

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
