#pragma once

#include <string>
#include <cstddef>

#include "container/dynamic_array.hpp"
#include "model/record.hpp"

bool parse_csv_line(const std::string& line, Record& out);

DynamicArray<Record> load_csv(const std::string& filename, std::size_t max_records = 0);