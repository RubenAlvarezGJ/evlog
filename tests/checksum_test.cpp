#include "checksum.hpp"
#include <gtest/gtest.h>

TEST(CRC32CChecksumTest, ComputesCorrectChecksum) {
	std::vector<std::byte> record = {
	    std::byte('1'), std::byte('2'), std::byte('3'),
	    std::byte('4'), std::byte('5'), std::byte('6'),
	    std::byte('7'), std::byte('8'), std::byte('9')};

	std::uint32_t expected{0xE3069283u};

	EXPECT_EQ(expected, checksum::crc32c(record));
}
