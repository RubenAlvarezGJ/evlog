#include "event_log.hpp"
#include <array>
#include <cstdint>
#include <fstream>

void EventLog::append_record(std::uint32_t checksum, std::uint16_t length,
                             std::uint8_t type,
                             std::span<const std::byte> data) {
	std::array<std::byte, 7> header = construct_header(checksum, length, type);
	file_.write(reinterpret_cast<const char *>(header.data()), header.size());
	file_.write(reinterpret_cast<const char *>(data.data()), data.size());
}

std::array<std::byte, 7> EventLog::construct_header(std::uint32_t checksum,
                                                    std::uint16_t length,
                                                    std::uint8_t type) {
	std::array<std::byte, 7> header{};
	std::byte *pos = header.data();

	// Write the fields into the header (little-endian)
	pos = write_LE(checksum, pos);
	pos = write_LE(length, pos);
	pos = write_LE(type, pos);

	return header;
}

template <FixedWidthUnsigned T>
std::byte *EventLog::write_LE(const T value, std::byte *&position) {
	std::size_t size = sizeof(value);

	// Assign bytes from value (beginning from the most significant byte) to
	// position.
	for (std::size_t i = 0; i < size; i++) {
		*position = static_cast<std::byte>(value >> (8 * i));
		position++;
	}

	return position;
}
