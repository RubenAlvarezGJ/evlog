#include "record_format.hpp"
#include "gmock/gmock.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <vector>

using ::testing::ElementsAre;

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

TEST(RecordFormatTest, ConstructsRecord) {

	std::array<std::byte, 7> header = {
	    std::byte(0x12), std::byte(0x34), std::byte(0x56), std::byte(0x78),
	    std::byte(0x9A), std::byte(0xBC), std::byte(0xDE)};

	std::vector<std::byte> data = {std::byte(0xDE), std::byte(0xAD),
	                               std::byte(0xBE), std::byte(0xEF)};

	std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	EXPECT_THAT(record,
	            ElementsAre(std::byte(0x12), std::byte(0x34), std::byte(0x56),
	                        std::byte(0x78), std::byte(0x9A), std::byte(0xBC),
	                        std::byte(0xDE), std::byte(0xDE), std::byte(0xAD),
	                        std::byte(0xBE), std::byte(0xEF)));
}

TEST(RecordFormatTest, WritesLittleEndian) {
	std::array<std::byte, 4> buf{};
	std::byte *pointer = buf.data();

	record_format::write_LE(0xEFBEADDEu, pointer);

	EXPECT_THAT(buf, ElementsAre(std::byte{0xDE}, std::byte{0xAD},
	                             std::byte{0xBE}, std::byte{0xEF}));
}

TEST(RecordFormatTest, ReadsLittleEndian) {
	// clang-format off
	const std::vector<std::byte> stream_8bit = {std::byte(0xAB)};            // 0xAB
	const std::vector<std::byte> stream_16bit = {std::byte(0x34),            // 0x1234
	                                             std::byte(0x12)};        
	const std::vector<std::byte> stream_32bit = {                            // 0x12345678
	    std::byte(0x78), std::byte(0x56), std::byte(0x34), std::byte(0x12)};
	// clang-format on	

	std::uint8_t num_8bit{};
	std::uint16_t num_16bit{};
	std::uint32_t num_32bit{};

	record_format::read_LE(num_8bit, stream_8bit.data());
	record_format::read_LE(num_16bit, stream_16bit.data());
	record_format::read_LE(num_32bit, stream_32bit.data());

	EXPECT_EQ(num_8bit, 0xAB);
	EXPECT_EQ(num_16bit, 0x1234);
	EXPECT_EQ(num_32bit, 0x12345678);
}
