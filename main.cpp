#include "checksum.hpp"
#include "event_log.hpp"
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <print>
#include <vector>

int main() {
	std::print("Beginning Program...\n");

	// Sample Data
	std::vector<std::byte> sample_data = {std::byte(0xDE), std::byte(0xAD),
	                                      std::byte(0xBE), std::byte(0xEF)};

	std::uint32_t checksum = checksum::crc32c(sample_data);
	std::uint16_t length = static_cast<std::uint16_t>(sample_data.size());
	std::uint8_t type{0xABu};

	EventLog el{"testLog.log"};

	el.append_record(checksum, length, type, sample_data);

	auto record = el.read_record(0);

	if (record) {
		std::cout << "------ RECORD CONTENTS ------" << std::endl;

		for (std::byte b : *record) {
			std::cout << std::hex << std::setw(2) << std::setfill('0')
			          << std::to_integer<int>(b) << ' ';
		}
	}

	return 0;
}
