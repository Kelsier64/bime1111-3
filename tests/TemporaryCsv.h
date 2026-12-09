#ifndef FOODPANDA_TESTS_TEMPORARYCSV_H
#define FOODPANDA_TESTS_TEMPORARYCSV_H

#include <filesystem>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>

class TemporaryCsv {
public:
    TemporaryCsv() : directory_(createDirectory()), path_(directory_ / "data.csv") {}
    TemporaryCsv(const TemporaryCsv&) = delete;
    TemporaryCsv& operator=(const TemporaryCsv&) = delete;

    ~TemporaryCsv() {
        std::error_code ignored;
        std::filesystem::remove(path_, ignored);
        std::filesystem::remove(directory_, ignored);
    }

    std::string path() const { return path_.string(); }

    void write(const std::string& contents) const {
        std::ofstream file(path_, std::ios::binary);
        file << contents;
        file.close();
        if (!file) {
            throw std::runtime_error("Cannot write temporary CSV: " + path());
        }
    }

private:
    static std::filesystem::path createDirectory() {
        const auto base = std::filesystem::temp_directory_path();
        std::random_device random;
        for (int attempt = 0; attempt < 16; ++attempt) {
            const auto directory = base / ("foodpanda-test-" + std::to_string(random()));
            if (std::filesystem::create_directory(directory)) {
                return directory;
            }
        }
        throw std::runtime_error("Cannot create a unique directory for a temporary CSV");
    }

    const std::filesystem::path directory_;
    const std::filesystem::path path_;
};

#endif
