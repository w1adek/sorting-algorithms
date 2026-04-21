#include "io/csv_loader.hpp"

#include <fstream>
#include <string>
#include <cstddef>
#include <chrono>
#include <iostream>

bool parse_csv_line(const std::string& line, Record& out) {
    if (line.empty()) {
        return false;
    }

    std::size_t pos = line.find(',');
    if (pos == std::string::npos) {
        return false;
    }
    ++pos;

    std::string title;
    if (pos < line.size() && line[pos] == '"') {
        ++pos;
        std::size_t close = line.find('"', pos);

        if (close == std::string::npos) {
            return false;
        }

        title = line.substr(pos, close - pos);
        pos = close + 1;

        if (pos >= line.size() || line[pos] != ',') {
            return false;
        }
        ++pos;
    } else {
        std::size_t last_comma = line.rfind(',');

        if (last_comma == std::string::npos || last_comma < pos) {
            return false;
        }

        title = line.substr(pos, last_comma - pos);
        pos = last_comma + 1;
    }

    std::string rating_str = line.substr(pos);
    if (rating_str.empty()) {
        return false;
    }

    bool only_whitespace = true;

    for (char c : rating_str) {
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            only_whitespace = false;
            break;
        }
    }

    if (only_whitespace) {
        return false;
    }

    double rating = std::stod(rating_str);

    out.title = title;
    out.rating = rating;
    return true;
}

DynamicArray<Record> load_csv(const std::string& filename, std::size_t max_records) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku: " << filename << "\n";
        return {};
    }

    DynamicArray<Record> result;
    std::string line;
    std::size_t loaded = 0;
    std::size_t skipped = 0;

    std::getline(file, line);

    auto start = std::chrono::high_resolution_clock::now();

    while (std::getline(file, line)) {
        Record rec;

        if (parse_csv_line(line, rec)) {
            result.push_back(rec);
            ++loaded;
        } else {
            ++skipped;
        }

        if (max_records > 0 && loaded >= max_records) {
            break;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Wczytano: " << loaded << " rekordow\n";
    std::cout << "Odrzucono: " << skipped << " rekordow\n";
    std::cout << "Czas filtrowania: " << duration.count() << " ms\n\n";

    return result;
}