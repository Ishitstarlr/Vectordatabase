#include "vectorforge/change_log.hpp"

#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace vectorforge {
namespace {

std::string encodeId(const std::string& id) {
    static const char digits[] = "0123456789abcdef";
    std::string encoded;
    encoded.reserve(id.size() * 2);
    for (unsigned char byte : id) {
        encoded.push_back(digits[byte >> 4]);
        encoded.push_back(digits[byte & 0x0f]);
    }
    return encoded;
}

int hexValue(char digit) {
    if (digit >= '0' && digit <= '9') return digit - '0';
    if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
    if (digit >= 'A' && digit <= 'F') return digit - 'A' + 10;
    return -1;
}

std::string decodeId(const std::string& encoded) {
    if (encoded.size() % 2 != 0) {
        throw std::runtime_error("malformed ID in change log");
    }
    std::string decoded;
    decoded.reserve(encoded.size() / 2);
    for (std::size_t i = 0; i < encoded.size(); i += 2) {
        const int high = hexValue(encoded[i]);
        const int low = hexValue(encoded[i + 1]);
        if (high < 0 || low < 0) {
            throw std::runtime_error("malformed ID in change log");
        }
        decoded.push_back(static_cast<char>((high << 4) | low));
    }
    return decoded;
}

void requireNoExtraFields(std::istringstream& line) {
    line >> std::ws;
    if (!line.eof()) {
        throw std::runtime_error("unexpected data in change log record");
    }
}

}
ChangeLog::ChangeLog(const std::string& path) : path_(path) {
    output_.imbue(std::locale::classic());
    output_.open(path_, std::ios::out | std::ios::app | std::ios::binary);
    if (!output_.is_open()) {
        throw std::runtime_error("could not open change log: " + path_);
    }
}

void ChangeLog::replay(VectorStore& store) {
    if (replayed_) {
        throw std::logic_error("change log can only be replayed once");
    }

    std::ifstream input(path_, std::ios::in | std::ios::binary);
    input.imbue(std::locale::classic());
    if (!input.is_open()) {
        throw std::runtime_error("could not read change log: " + path_);
    }

    std::string text;
    while (std::getline(input, text)) {
        if (input.eof()) {
            throw std::runtime_error("change log ends with an incomplete record");
        }
        std::istringstream line(text);
        line.imbue(std::locale::classic());

        std::uint64_t sequence = 0;
        char operation = '\0';
        std::string encodedId;
        if (!(line >> sequence >> operation >> encodedId) || sequence != nextSequence_) {
            throw std::runtime_error("invalid sequence or record in change log");
        }
        const std::string id = decodeId(encodedId);

        if (operation == 'I') {
            std::size_t count = 0;
            if (!(line >> count) || count != store.dimension()) {
                throw std::runtime_error("invalid vector dimension in change log");
            }
            VectorRecord record{id, std::vector<float>(count)};
            for (float& value : record.values) {
                if (!(line >> value) || !std::isfinite(value)) {
                    throw std::runtime_error("invalid vector value in change log");
                }
            }
            requireNoExtraFields(line);
            if (!store.insert(std::move(record))) {
                throw std::runtime_error("invalid insert record in change log");
            }
        } else if (operation == 'D') {
            requireNoExtraFields(line);
            store.erase(id);
        } else {
            throw std::runtime_error("unknown operation in change log");
        }

        if (nextSequence_ == std::numeric_limits<std::uint64_t>::max()) {
            throw std::runtime_error("change log sequence number overflow");
        }
        ++nextSequence_;
    }
    if (input.bad()) {
        throw std::runtime_error("error while reading change log: " + path_);
    }
    replayed_ = true;
}

void ChangeLog::appendInsert(const VectorRecord& record) {
    if (!replayed_) {
        throw std::logic_error("replay the change log before appending");
    }

    std::ostringstream line;
    line.imbue(std::locale::classic());
    line << nextSequence_ << " I " << encodeId(record.id) << ' ' << record.values.size();
    line << std::setprecision(std::numeric_limits<float>::max_digits10);
    for (float value : record.values) {
        line << ' ' << value;
    }
    line << '\n';
    appendLine(line.str());
}

void ChangeLog::appendDelete(const std::string& id) {
    if (id.empty()) {
        throw std::invalid_argument("ID must not be empty");
    }
    if (!replayed_) {
        throw std::logic_error("replay the change log before appending");
    }
    std::ostringstream line;
    line.imbue(std::locale::classic());
    line << nextSequence_ << " D " << encodeId(id) << '\n';
    appendLine(line.str());
}

void ChangeLog::appendLine(const std::string& line) {
    if (nextSequence_ == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("change log sequence number overflow");
    }
    output_ << line;
    output_.flush();
    if (!output_) {
        throw std::runtime_error("could not write to change log: " + path_);
    }
    ++nextSequence_;
}

}