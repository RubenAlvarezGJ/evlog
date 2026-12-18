#include "constants.hpp"
#include "record_format.hpp"
#include "gmock/gmock.h"
#include <cstdint>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <vector>

using ::testing::ElementsAre;

TEST(RecordFormatTest, ConstructsHeaderLittleEndian) {
	std::uint64_t offset{0x0807060504030201ull};
	std::uint32_t checksum{0x0C0B0A09u};
	std::uint16_t length{0x0E0Du};
	std::uint8_t type{0x0Fu};

	std::array<std::byte, constants::header_size> header =
	    record_format::construct_header(offset, checksum, length, type);

	EXPECT_THAT(header, ElementsAre(
	                        // offset (u64, little-endian)
	                        std::byte{0x01}, std::byte{0x02}, std::byte{0x03},
	                        std::byte{0x04}, std::byte{0x05}, std::byte{0x06},
	                        std::byte{0x07}, std::byte{0x08},
	                        // checksum (u32, little-endian)
	                        std::byte{0x09}, std::byte{0x0A}, std::byte{0x0B},
	                        std::byte{0x0C},
	                        // length (u16, little-endian)
	                        std::byte{0x0D}, std::byte{0x0E},
	                        // type (u8)
	                        std::byte{0x0F}));
}

TEST(RecordFormatTest, ConstructsRecord) {
	std::uint64_t offset = 1;
	std::uint8_t type = 2;
	std::vector<std::byte> data = {std::byte(0xDE), std::byte(0xAD),
	                               std::byte(0xBE), std::byte(0xEF)};

	std::vector<std::byte> record =
	    record_format::construct_record(offset, type, data);

	// The CRC32c value of the data above is 0xF1DC778E, which is 0x8E77DCF1 in
	// litte-endian as expected below.
	EXPECT_THAT(record, ElementsAre(
	                        // offset (u64, little-endian)
	                        std::byte(0x01), std::byte(0x00), std::byte(0x00),
	                        std::byte(0x00), std::byte(0x00), std::byte(0x00),
	                        std::byte(0x00), std::byte(0x00),
	                        // checksum (u32, little-endian)
	                        std::byte(0x8E), std::byte(0x77), std::byte(0xDC),
	                        std::byte(0xF1),
	                        // length (u16, little-endian)
	                        std::byte(0x04), std::byte(0x00),
	                        // type (u8)
	                        std::byte(0x02),
	                        // data
	                        std::byte(0xDE), std::byte(0xAD), std::byte(0xBE),
	                        std::byte(0xEF)));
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

	const std::vector<std::byte> stream_64bit = {                            // 0x0123456789ABCDEF
	    std::byte(0xEF), std::byte(0xCD), std::byte(0xAB), std::byte(0x89),
	    std::byte(0x67), std::byte(0x45), std::byte(0x23), std::byte(0x01)};
	// clang-format on	

	std::uint8_t num_8bit{};
	std::uint16_t num_16bit{};
	std::uint32_t num_32bit{};
	std::uint64_t num_64bit{};

	record_format::read_LE(num_8bit, stream_8bit.data());
	record_format::read_LE(num_16bit, stream_16bit.data());
	record_format::read_LE(num_32bit, stream_32bit.data());
	record_format::read_LE(num_64bit, stream_64bit.data());

	EXPECT_EQ(num_8bit, 0xAB);
	EXPECT_EQ(num_16bit, 0x1234);
	EXPECT_EQ(num_32bit, 0x12345678);
	EXPECT_EQ(num_64bit, 0x0123456789ABCDEFull);
}
