#pragma once
#include <fstream>
#include <string>

class EventLog {
  public:
	explicit EventLog(std::string file_name)
	    : file_(file_name, std::ios::in | std::ios::out | std::ios::app) {};

  private:
	std::fstream file_;
};
