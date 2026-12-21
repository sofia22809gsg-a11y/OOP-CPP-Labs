#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
T findMin(const T* arr, std::size_t size) {
    if (arr == nullptr || size == 0) {
        throw std::invalid_argument("Array is null or empty.");
    }
    T minVal = arr[0];
    for (std::size_t i = 1; i < size; ++i) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
    }
    return minVal;
}

template <typename T>
void printArray(const T* arr, std::size_t size) {
    std::cout << "[";
    for (std::size_t i = 0; i < size; ++i) {
        std::cout << arr[i] << (i + 1 < size ? ", " : "");
    }
    std::cout << "]";
}

template <typename CharT = char>
class TextFileRemover {
public:
    using StringType = std::basic_string<CharT>;

private:
    std::string filePath_;
    static std::size_t totalRemoved_;

    std::vector<StringType> readLines() const {
        std::basic_ifstream<CharT> in(filePath_);
        if (!in.is_open()) {
            throw std::runtime_error("Cannot open file for reading: " + filePath_);
        }
        std::vector<StringType> lines;
        StringType line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == static_cast<CharT>('\r')) {
                line.pop_back();
            }
            lines.push_back(line);
        }
        return lines;
    }

    void writeLines(const std::vector<StringType>& lines) const {
        std::basic_ofstream<CharT> out(filePath_, std::ios::trunc);
        if (!out.is_open()) {
            throw std::runtime_error("Cannot open file for writing: " + filePath_);
        }
        for (std::size_t i = 0; i < lines.size(); ++i) {
            out << lines[i] << static_cast<CharT>('\n');
        }
    }

public:
    explicit TextFileRemover(const std::string& filePath) : filePath_(filePath) {
        if (filePath_.empty()) {
            throw std::invalid_argument("File path cannot be empty.");
        }
    }

    bool removeLineAt(std::size_t linePos, const StringType& target) {
        if (linePos == 0) return false;
        std::vector<StringType> lines = readLines();
        const std::size_t idx = linePos - 1;
        if (idx >= lines.size() || lines[idx] != target) return false;

        lines.erase(lines.begin() + static_cast<std::ptrdiff_t>(idx));
        writeLines(lines);
        ++totalRemoved_;
        return true;
    }

    bool removeSubstringAt(std::size_t linePos, std::size_t charPos, const StringType& target) {
        if (linePos == 0 || target.empty()) return false;
        std::vector<StringType> lines = readLines();
        const std::size_t idx = linePos - 1;
        if (idx >= lines.size()) return false;

        StringType& line = lines[idx];
        if (charPos > line.size() || target.size() > line.size() - charPos) return false;
        if (line.compare(charPos, target.size(), target) != 0) return false;

        line.erase(charPos, target.size());
        writeLines(lines);
        ++totalRemoved_;
        return true;
    }

    void printContent() const {
        std::vector<StringType> lines = readLines();
        for (std::size_t i = 0; i < lines.size(); ++i) {
            std::cout << (i + 1) << ": ";
            for (std::size_t j = 0; j < lines[i].size(); ++j) {
                std::cout << static_cast<char>(lines[i][j]);
            }
            std::cout << '\n';
        }
    }

    static std::size_t getTotalRemoved() {
        return totalRemoved_;
    }
};

template <typename CharT>
std::size_t TextFileRemover<CharT>::totalRemoved_ = 0;

template <typename CharT>
void createTestFile(const std::string& path, const std::vector<std::basic_string<CharT>>& lines) {
    std::basic_ofstream<CharT> out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot create file: " + path);
    }
    for (std::size_t i = 0; i < lines.size(); ++i) {
        out << lines[i] << static_cast<CharT>('\n');
    }
}

int main() {
    try {
    
        std::cout << "=== Завдання 1: findMin ===\n";

        int a1[] = { 42, -7, 15, 0, -23, 9 };
        double d1[] = { 3.14, -2.5, 0.001, -2.51, 7.8 };
        char c1[] = { 'm', 'a', 'z', 'c', 'k' };

        printArray(a1, 6); std::cout << " -> min = " << findMin(a1, 6) << '\n';
        printArray(d1, 5); std::cout << " -> min = " << findMin(d1, 5) << '\n';
        printArray(c1, 5); std::cout << " -> min = '" << findMin(c1, 5) << "'\n";

        int a2[] = { 100 };
        double d2[] = { 5.5, 5.5, 5.5 };
        std::string s2[] = { "orange", "apple", "banana", "grape" };

        printArray(a2, 1); std::cout << " -> min = " << findMin(a2, 1) << '\n';
        printArray(d2, 3); std::cout << " -> min = " << findMin(d2, 3) << '\n';
        printArray(s2, 4); std::cout << " -> min = \"" << findMin(s2, 4) << "\"\n\n";

        std::cout << "=== Завдання 2: TextFileRemover ===\n";

        createTestFile<char>("sample_char.txt", {
            "Header line",
            "Remove this line",
            "Hello, temporary world!",
            "Footer line"
            });
        TextFileRemover<char> charRem("sample_char.txt");
        std::cout << "\n[char] До:\n";
        charRem.printContent();

        std::cout << "removeLineAt(2): " << (charRem.removeLineAt(2, "Remove this line") ? "OK" : "NO") << '\n';
        std::cout << "removeSubstringAt(2, 7): " << (charRem.removeSubstringAt(2, 7, "temporary ") ? "OK" : "NO") << '\n';
        std::cout << "removeLineAt(1, wrong): " << (charRem.removeLineAt(1, "Wrong") ? "OK" : "NO") << '\n';

        std::cout << "[char] Після:\n";
        charRem.printContent();
        std::cout << "Видалень (char): " << TextFileRemover<char>::getTotalRemoved() << '\n';

        createTestFile<wchar_t>("sample_wchar.txt", {
            L"Alpha record",
            L"Beta [OLD] record",
            L"Gamma record"
            });
        TextFileRemover<wchar_t> wideRem("sample_wchar.txt");
        std::cout << "\n[wchar_t] До:\n";
        wideRem.printContent();

        std::cout << "removeSubstringAt(2, 5): " << (wideRem.removeSubstringAt(2, 5, L"[OLD] ") ? "OK" : "NO") << '\n';
        std::cout << "removeLineAt(3): " << (wideRem.removeLineAt(3, L"Gamma record") ? "OK" : "NO") << '\n';

        std::cout << "[wchar_t] Після:\n";
        wideRem.printContent();
        std::cout << "Видалень (wchar_t): " << TextFileRemover<wchar_t>::getTotalRemoved() << '\n';

        try {
            (void)findMin<int>(nullptr, 0);
        }
        catch (const std::invalid_argument& e) {
            std::cout << "\nПеревірка винятку findMin(nullptr, 0): " << e.what() << '\n';
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Помилка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
