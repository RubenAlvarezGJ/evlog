#include "record_format.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::ElementsAre;

TEST(RecordFormatTest, WritesLittleEndian) {
	std::array<std::byte, 4> buf{};
	std::byte *pointer = buf.data();

	record_format::write_LE(0xEFBEADDEu, pointer);

	EXPECT_THAT(buf, ElementsAre(std::byte{0xDE}, std::byte{0xAD},
	                             std::byte{0xBE}, std::byte{0xEF}));
}

TEST(RecordFormatTest, ConstructsHeaderLittleEndian) {
	std::uint32_t checksum{0x04030201u};
	std::uint16_t length{0x0605u};
	std::uint8_t type{0x07u};

	std::array<std::byte, 7> header =
	    record_format::construct_header(checksum, length, type);

	EXPECT_THAT(header,
	            ElementsAre(std::byte{0x01}, std::byte{0x02}, std::byte{0x03},
	                        std::byte{0x04}, std::byte{0x05}, std::byte{0x06},
	                        std::byte{0x07}));
}
