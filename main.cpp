#include <cstring>
#include <iostream>
#include <cctype>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>


// Converts a boolean value to "True" or "False" string.
const char* bool_to_str(const bool x) {
    return x ? "True" : "False";
}


class String {
    char* str;
    size_t size_;
    size_t capacity_;

public:
    // Default constructor: creates an empty string.
    String() : str(nullptr), size_(0), capacity_(0) {}


    // Constructs a String from a C-style string (copies the data).
    explicit String(const char* new_str) {
        if (new_str) {
            str = strdup(new_str);
            size_ = strlen(new_str);
            capacity_ = size_;
        } else {
            str = nullptr;
            size_ = 0;
            capacity_ = 0;
        }
    }


    // Constructs a String from a std::string.
    explicit String(const std::string& std_str) {
        if (!std_str.empty()) {
            str = strdup(std_str.c_str());
            size_ = std_str.size();
            capacity_ = size_;
        } else {
            str = nullptr;
            size_ = 0;
            capacity_ = 0;
        }
    }


    // Copy constructor.
    String(const String& other) {
        if (other.str) {
            str = strdup(other.str);
            size_ = other.size_;
            capacity_ = other.capacity_;
        } else {
            str = nullptr;
            size_ = 0;
            capacity_ = 0;
        }
    }


    // Copy assignment operator.
    String& operator=(const String& other) {
        if (this == &other) return *this;

        free(str);

        if (other.str) {
            str = strdup(other.str);
            size_ = other.size_;
            capacity_ = other.capacity_;
        } else {
            str = nullptr;
            size_ = 0;
            capacity_ = 0;
        }

        return *this;
    }


    // Move constructor.
    String(String&& other) noexcept
        : str(other.str)
        , size_(other.size_)
        , capacity_(other.capacity_)
    {
        other.str = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }


    // Move assignment operator.
    String& operator=(String&& other) noexcept {
        if (this == &other) return *this;

        free(str);

        str = other.str;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.str = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;

        return *this;
    }


    // Destructor: frees the internal buffer.
    ~String() {
        free(str);
    }


    // Converts this String to a std::string.
    [[nodiscard]] std::string to_std_string() const {
        return str ? std::string(str, size_) : std::string();
    }


    // Returns the length of the string.
    [[nodiscard]] size_t length() const {
        return size_;
    }


    // Returns the length of the string (same as length()).
    [[nodiscard]] size_t size() const {
        return size_;
    }


    // Returns the current capacity of the internal buffer.
    [[nodiscard]] size_t capacity() const {
        return capacity_;
    }


    // Checks if the string is empty.
    [[nodiscard]] bool empty() const {
        return size_ == 0;
    }


    // Clears the string (makes it empty).
    void clear() {
        if (str) {
            str[0] = '\0';
        }
        size_ = 0;
    }


    // Reserves memory for at least new_cap characters.
    void reserve(size_t new_cap) {
        if (new_cap <= capacity_) return;

        char* new_buf = static_cast<char*>(malloc(new_cap + 1));

        if (str) {
            memcpy(new_buf, str, size_ + 1);
        } else {
            new_buf[0] = '\0';
        }

        free(str);

        str = new_buf;
        capacity_ = new_cap;
    }


    // Reduces capacity to fit the current size.
    void shrink_to_fit() {
        if (capacity_ == size_) return;

        char* new_buf = static_cast<char*>(malloc(size_ + 1));

        if (str) {
            memcpy(new_buf, str, size_ + 1);
        } else {
            new_buf[0] = '\0';
        }

        free(str);

        str = new_buf;
        capacity_ = size_;
    }


    // Returns a reference to the character at index (with bounds checking).
    char& at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return str[index];
    }


    // Const version of at().
    const char& at(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return str[index];
    }


    // Subscript operator (no bounds checking).
    char& operator[](size_t index) {
        return str[index];
    }


    // Const subscript operator.
    const char& operator[](size_t index) const {
        return str[index];
    }


    // Returns a reference to the first character.
    char& front() {
        return str[0];
    }


    // Const version of front().
    const char& front() const {
        return str[0];
    }


    // Returns a reference to the last character.
    char& back() {
        return str[size_ - 1];
    }


    // Const version of back().
    const char& back() const {
        return str[size_ - 1];
    }


    // Appends a character to the end.
    void push_back(char ch) {
        if (size_ + 1 > capacity_) {
            reserve((capacity_ == 0) ? 1 : capacity_ * 2);
        }

        str[size_] = ch;
        ++size_;
        str[size_] = '\0';
    }


    // Removes the last character.
    void pop_back() {
        if (size_ > 0) {
            --size_;
            str[size_] = '\0';
        }
    }


    // Appends a character (operator+=).
    String& operator+=(char ch) {
        push_back(ch);
        return *this;
    }


    // Appends a C-string.
    String& operator+=(const char* c_str) {
        append(c_str);
        return *this;
    }


    // Appends another String.
    String& operator+=(const String& other) {
        append(other.str);
        return *this;
    }


    // Appends a std::string.
    String& operator+=(const std::string& other) {
        append(other.c_str());
        return *this;
    }


    // Concatenation operators (friend functions).
    friend String operator+(const String& lhs, const String& rhs) {
        return lhs.concat(rhs);
    }


    friend String operator+(const String& lhs, const char* rhs) {
        return lhs.concat(rhs);
    }


    friend String operator+(const char* lhs, const String& rhs) {
        return String(lhs).concat(rhs);
    }


    friend String operator+(const String& lhs, const std::string& rhs) {
        return lhs.concat(rhs.c_str());
    }


    friend String operator+(const std::string& lhs, const String& rhs) {
        return String(lhs.c_str()).concat(rhs);
    }


    // Finds a substring (String version).
    size_t find(const String& substr, size_t pos = 0) const {
        return find(substr.str, pos);
    }


    // Finds a C-string substring.
    size_t find(const char* substr, size_t pos = 0) const {
        if (pos > size_) return npos;
        if (!substr || !*substr) return pos;

        const char* found = strstr(str + pos, substr);
        if (!found) return npos;

        return found - str;
    }


    // Finds a std::string substring.
    size_t find(const std::string& substr, size_t pos = 0) const {
        return find(substr.c_str(), pos);
    }


    // Finds a single character.
    size_t find(char ch, size_t pos = 0) const {
        if (pos >= size_) return npos;

        const char* found = strchr(str + pos, ch);
        if (!found) return npos;

        return found - str;
    }


    // Reverse find (String version).
    size_t rfind(const String& substr, size_t pos = npos) const {
        return rfind(substr.str, pos);
    }


    // Reverse find (C-string version).
    size_t rfind(const char* substr, size_t pos = npos) const {
        if (!substr || !*substr) return (pos <= size_) ? pos : size_;

        size_t len = strlen(substr);
        if (len > size_) return npos;

        size_t start = (pos > size_ - len) ? size_ - len : pos;

        for (size_t i = start; i != npos; --i) {
            if (strncmp(str + i, substr, len) == 0) {
                return i;
            }
        }

        return npos;
    }


    // Reverse find (std::string version).
    size_t rfind(const std::string& substr, size_t pos = npos) const {
        return rfind(substr.c_str(), pos);
    }


    // Reverse find for a single character.
    size_t rfind(char ch, size_t pos = npos) const {
        if (size_ == 0) return npos;

        size_t start = (pos >= size_) ? size_ - 1 : pos;

        for (size_t i = start; i != npos; --i) {
            if (str[i] == ch) return i;
        }

        return npos;
    }


    // Checks if the string contains a substring (String version).
    bool contains(const String& substr) const {
        return find(substr) != npos;
    }


    // Checks if the string contains a C-string.
    bool contains(const char* substr) const {
        return find(substr) != npos;
    }


    // Checks if the string contains a std::string.
    bool contains(const std::string& substr) const {
        return find(substr) != npos;
    }


    // Checks if the string contains a character.
    bool contains(char ch) const {
        return find(ch) != npos;
    }


    // Counts occurrences of a substring (String version).
    size_t count(const String& substr) const {
        return count(substr.str);
    }


    // Counts occurrences of a C-string.
    size_t count(const char* substr) const {
        if (!substr || !*substr || size_ == 0) return 0;

        size_t len = strlen(substr);
        size_t cnt = 0;
        size_t pos = 0;

        while ((pos = find(substr, pos)) != npos) {
            ++cnt;
            pos += len;
        }

        return cnt;
    }


    // Counts occurrences of a std::string.
    size_t count(const std::string& substr) const {
        return count(substr.c_str());
    }


    // Counts occurrences of a character.
    size_t count(char ch) const {
        size_t cnt = 0;
        for (size_t i = 0; i < size_; ++i) {
            if (str[i] == ch) ++cnt;
        }
        return cnt;
    }


    // Finds the first index of any character from the given set (C-string).
    size_t index_of_any(const char* chars, size_t pos = 0) const {
        if (pos >= size_ || !chars) return npos;

        for (size_t i = pos; i < size_; ++i) {
            if (strchr(chars, str[i])) return i;
        }
        return npos;
    }


    // Finds the first index of any character from the given set (String).
    size_t index_of_any(const String& chars, size_t pos = 0) const {
        return index_of_any(chars.str, pos);
    }


    // Finds the first index of any character from the given set (std::string).
    size_t index_of_any(const std::string& chars, size_t pos = 0) const {
        return index_of_any(chars.c_str(), pos);
    }


    // Finds the last index of any character from the given set (C-string).
    size_t last_index_of_any(const char* chars, size_t pos = npos) const {
        if (size_ == 0 || !chars) return npos;

        size_t start = (pos >= size_) ? size_ - 1 : pos;

        for (size_t i = start; i != npos; --i) {
            if (strchr(chars, str[i])) return i;
        }
        return npos;
    }


    // Last index of any (String version).
    size_t last_index_of_any(const String& chars, size_t pos = npos) const {
        return last_index_of_any(chars.str, pos);
    }


    // Last index of any (std::string version).
    size_t last_index_of_any(const std::string& chars, size_t pos = npos) const {
        return last_index_of_any(chars.c_str(), pos);
    }


    // Returns a substring starting at pos with at most count characters.
    String substr(size_t pos = 0, size_t count = npos) const {
        if (pos > size_) throw std::out_of_range("pos out of range");

        size_t len = count;
        if (count == npos || pos + count > size_) {
            len = size_ - pos;
        }

        char* buf = static_cast<char*>(malloc(len + 1));

        memcpy(buf, str + pos, len);
        buf[len] = '\0';

        return String(buf, len, len);
    }


    // Compares this string with another String.
    int compare(const String& other) const {
        return strcmp(str ? str : "", other.str ? other.str : "");
    }


    // Compares this string with a C-string.
    int compare(const char* c_str) const {
        return strcmp(str ? str : "", c_str ? c_str : "");
    }


    // Compares this string with a std::string.
    int compare(const std::string& other) const {
        return strcmp(str ? str : "", other.c_str());
    }


    // Less-than operator.
    bool operator<(const String& other) const {
        return compare(other) < 0;
    }


    // Less-or-equal operator.
    bool operator<=(const String& other) const {
        return compare(other) <= 0;
    }


    // Greater-than operator.
    bool operator>(const String& other) const {
        return compare(other) > 0;
    }


    // Greater-or-equal operator.
    bool operator>=(const String& other) const {
        return compare(other) >= 0;
    }


    // Equality operator (String vs String).
    bool operator==(const String& other) const {
        if (this == &other) return true;
        if (size_ != other.size_) return false;
        if (str == nullptr && other.str == nullptr) return true;
        if (str == nullptr || other.str == nullptr) return false;
        return strcmp(str, other.str) == 0;
    }


    // Inequality operator (String vs String).
    bool operator!=(const String& other) const {
        return !(*this == other);
    }


    // Equality operator (String vs C-string).
    bool operator==(const char* c_str) const {
        if (str == nullptr && c_str == nullptr) return true;
        if (str == nullptr || c_str == nullptr) return false;
        return strcmp(str, c_str) == 0;
    }


    // Inequality operator (String vs C-string).
    bool operator!=(const char* c_str) const {
        return !(*this == c_str);
    }


    // Equality operator (String vs std::string).
    bool operator==(const std::string& other) const {
        return *this == other.c_str();
    }


    // Inequality operator (String vs std::string).
    bool operator!=(const std::string& other) const {
        return !(*this == other);
    }


    // Converts the string to uppercase.
    String to_upper() const {
        String result(*this);

        for (size_t i = 0; i < result.size_; ++i) {
            result.str[i] = std::toupper(result.str[i]);
        }

        return result;
    }


    // Converts the string to lowercase.
    String to_lower() const {
        String result(*this);

        for (size_t i = 0; i < result.size_; ++i) {
            result.str[i] = std::tolower(result.str[i]);
        }

        return result;
    }


    // Checks if the string starts with the given prefix (String).
    bool starts_with(const String& prefix) const {
        return starts_with(prefix.str);
    }


    // Checks if the string starts with the given prefix (C-string).
    bool starts_with(const char* prefix) const {
        if (!prefix) return true;
        size_t len = strlen(prefix);
        if (len > size_) return false;
        return strncmp(str, prefix, len) == 0;
    }


    // Checks if the string starts with the given prefix (std::string).
    bool starts_with(const std::string& prefix) const {
        return starts_with(prefix.c_str());
    }


    // Checks if the string ends with the given suffix (String).
    bool ends_with(const String& suffix) const {
        return ends_with(suffix.str);
    }


    // Checks if the string ends with the given suffix (C-string).
    bool ends_with(const char* suffix) const {
        if (!suffix) return true;
        size_t len = strlen(suffix);
        if (len > size_) return false;
        return strcmp(str + size_ - len, suffix) == 0;
    }


    // Checks if the string ends with the given suffix (std::string).
    bool ends_with(const std::string& suffix) const {
        return ends_with(suffix.c_str());
    }


    // Replaces a substring at [pos, pos+count) with a new String.
    String replace(size_t pos, size_t count, const String& new_str) const {
        return replace(pos, count, new_str.str);
    }


    // Replaces a substring at [pos, pos+count) with a C-string.
    String replace(size_t pos, size_t count, const char* new_str) const {
        if (pos > size_) throw std::out_of_range("pos out of range");

        size_t len = (count == npos || pos + count > size_) ? size_ - pos : count;
        size_t new_len = strlen(new_str);
        size_t new_size = size_ - len + new_len;

        char* buf = static_cast<char*>(malloc(new_size + 1));

        memcpy(buf, str, pos);
        memcpy(buf + pos, new_str, new_len);
        memcpy(buf + pos + new_len, str + pos + len, size_ - pos - len);

        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Replaces a substring with a std::string.
    String replace(size_t pos, size_t count, const std::string& new_str) const {
        return replace(pos, count, new_str.c_str());
    }


    // Replaces all occurrences of "from" with "to" (String version).
    String replace_all(const String& from, const String& to) const {
        return replace_all(from.str, to.str);
    }


    // Replaces all occurrences of "from" with "to" (C-string version).
    String replace_all(const char* from, const char* to) const {
        if (!from || !*from) return *this;

        size_t from_len = strlen(from);
        size_t to_len = strlen(to);

        size_t cnt = count(from);
        if (cnt == 0) return *this;

        size_t new_size = size_ + cnt * (to_len - from_len);
        char* buf = static_cast<char*>(malloc(new_size + 1));

        size_t src_pos = 0;
        size_t dst_pos = 0;

        while (src_pos < size_) {
            if (strncmp(str + src_pos, from, from_len) == 0) {
                memcpy(buf + dst_pos, to, to_len);
                dst_pos += to_len;
                src_pos += from_len;
            } else {
                buf[dst_pos++] = str[src_pos++];
            }
        }

        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Replaces all occurrences of "from" with "to" (std::string version).
    String replace_all(const std::string& from, const std::string& to) const {
        return replace_all(from.c_str(), to.c_str());
    }


    // Inserts a String at position pos.
    String insert(size_t pos, const String& other) const {
        return insert(pos, other.str);
    }


    // Inserts a C-string at position pos.
    String insert(size_t pos, const char* other) const {
        if (pos > size_) throw std::out_of_range("pos out of range");

        size_t other_len = strlen(other);
        size_t new_size = size_ + other_len;

        char* buf = static_cast<char*>(malloc(new_size + 1));

        memcpy(buf, str, pos);
        memcpy(buf + pos, other, other_len);
        memcpy(buf + pos + other_len, str + pos, size_ - pos);

        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Inserts a std::string at position pos.
    String insert(size_t pos, const std::string& other) const {
        return insert(pos, other.c_str());
    }


    // Erases a substring [pos, pos+count) and returns the new string.
    String erase(size_t pos = 0, size_t count = npos) const {
        if (pos > size_) throw std::out_of_range("pos out of range");

        size_t len = (count == npos || pos + count > size_) ? size_ - pos : count;
        size_t new_size = size_ - len;

        char* buf = static_cast<char*>(malloc(new_size + 1));

        memcpy(buf, str, pos);
        memcpy(buf + pos, str + pos + len, size_ - pos - len);

        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Removes the first len characters from the string (in-place).
    void remove_prefix(size_t len) {
        if (len >= size_) {
            clear();
            return;
        }

        memmove(str, str + len, size_ - len + 1);
        size_ -= len;
    }


    // Removes the last len characters from the string (in-place).
    void remove_suffix(size_t len) {
        if (len >= size_) {
            clear();
            return;
        }

        size_ -= len;
        str[size_] = '\0';
    }


    // Pads the string on the left to reach width with fill character.
    String pad_left(size_t width, char fill = ' ') const {
        if (size_ >= width) return *this;

        size_t pad_len = width - size_;
        char* buf = static_cast<char*>(malloc(width + 1));

        memset(buf, fill, pad_len);
        memcpy(buf + pad_len, str, size_);
        buf[width] = '\0';

        return String(buf, width, width);
    }


    // Pads the string on the right to reach width with fill character.
    String pad_right(size_t width, char fill = ' ') const {
        if (size_ >= width) return *this;

        size_t pad_len = width - size_;
        char* buf = static_cast<char*>(malloc(width + 1));

        memcpy(buf, str, size_);
        memset(buf + size_, fill, pad_len);
        buf[width] = '\0';

        return String(buf, width, width);
    }


    // Splits the string by delimiter into an array of Strings (includes empty tokens).
    // The caller must free the returned array and call destructors on each element.
    String* split(char delimiter, size_t& out_count) const {
        if (size_ == 0) {
            out_count = 0;
            return nullptr;
        }

        size_t chunks = 1;
        for (size_t i = 0; i < size_; ++i) {
            if (str[i] == delimiter) ++chunks;
        }

        String* result = static_cast<String*>(malloc(chunks * sizeof(String)));

        size_t start = 0;
        size_t idx = 0;

        for (size_t i = 0; i <= size_; ++i) {
            if (i == size_ || str[i] == delimiter) {
                size_t len = i - start;
                char* buf = static_cast<char*>(malloc(len + 1));

                memcpy(buf, str + start, len);
                buf[len] = '\0';

                new (&result[idx]) String(buf, len, len);

                ++idx;
                start = i + 1;
            }
        }

        out_count = chunks;
        return result;
    }


    // Joins an array of Strings using a separator (C-string).
    static String join(const String* strings, size_t count, const char* separator) {
        if (count == 0) return String();

        String result(strings[0]);

        for (size_t i = 1; i < count; ++i) {
            result.append(separator);
            result.append(strings[i]);
        }

        return result;
    }


    // Joins an array of Strings using a String separator.
    static String join(const String* strings, size_t count, const String& separator) {
        return join(strings, count, separator.str);
    }


    // Joins an array of Strings using a std::string separator.
    static String join(const String* strings, size_t count, const std::string& separator) {
        return join(strings, count, separator.c_str());
    }


    // Repeats the string 'times' times.
    String repeat(size_t times) const {
        if (times == 0) return String();

        size_t new_size = size_ * times;
        char* buf = static_cast<char*>(malloc(new_size + 1));

        for (size_t i = 0; i < times; ++i) {
            memcpy(buf + i * size_, str, size_);
        }

        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Returns a reversed copy of the string.
    String reverse() const {
        if (size_ <= 1) return *this;

        char* buf = static_cast<char*>(malloc(size_ + 1));

        for (size_t i = 0; i < size_; ++i) {
            buf[i] = str[size_ - 1 - i];
        }

        buf[size_] = '\0';

        return String(buf, size_, size_);
    }


    // Removes leading and trailing whitespace characters.
    String trim() const {
        if (size_ == 0) return *this;

        size_t start = 0;
        while (start < size_ && std::isspace(str[start])) ++start;

        size_t end = size_;
        while (end > start && std::isspace(str[end - 1])) --end;

        size_t new_size = end - start;
        char* buf = static_cast<char*>(malloc(new_size + 1));

        memcpy(buf, str + start, new_size);
        buf[new_size] = '\0';

        return String(buf, new_size, new_size);
    }


    // Converts the string to an integer (supports base 2-36).
    int to_int(int base = 10) const {
        if (!str) return 0;
        return strtol(str, nullptr, base);
    }


    // Converts the string to a double.
    double to_double() const {
        if (!str) return 0.0;
        return strtod(str, nullptr);
    }


    // Checks if the string represents a numeric value (integer or decimal).
    bool is_numeric() const {
        if (size_ == 0) return false;

        size_t i = 0;
        if (str[0] == '-' || str[0] == '+') i = 1;

        bool has_digit = false;
        for (; i < size_; ++i) {
            if (std::isdigit(str[i])) {
                has_digit = true;
            } else if (str[i] == '.' && i + 1 < size_) {
                i++;
                while (i < size_ && std::isdigit(str[i])) ++i;
                return i == size_ && has_digit;
            } else {
                return false;
            }
        }
        return has_digit;
    }


    // Checks if the string contains only alphabetic characters.
    bool is_alpha() const {
        if (size_ == 0) return false;
        for (size_t i = 0; i < size_; ++i) {
            if (!std::isalpha(str[i])) return false;
        }
        return true;
    }


    // Checks if the string contains only alphanumeric characters.
    bool is_alnum() const {
        if (size_ == 0) return false;
        for (size_t i = 0; i < size_; ++i) {
            if (!std::isalnum(str[i])) return false;
        }
        return true;
    }


    // Checks if the string contains only whitespace characters.
    bool is_space() const {
        if (size_ == 0) return false;
        for (size_t i = 0; i < size_; ++i) {
            if (!std::isspace(str[i])) return false;
        }
        return true;
    }


    // Creates a String from an integer (with optional base).
    static String from_int(int value, int base = 10) {
        char buf[64];
        if (base == 10) {
            snprintf(buf, sizeof(buf), "%d", value);
        } else {
            char* ptr = buf;
            if (value == 0) {
                return String("0");
            }
            bool neg = false;
            if (value < 0) {
                neg = true;
                value = -value;
            }
            char temp[64];
            int idx = 0;
            while (value) {
                int rem = value % base;
                temp[idx++] = (rem < 10) ? ('0' + rem) : ('A' + rem - 10);
                value /= base;
            }
            if (neg) temp[idx++] = '-';
            for (int i = 0; i < idx; ++i) {
                buf[i] = temp[idx - 1 - i];
            }
            buf[idx] = '\0';
        }
        return String(buf);
    }


    // Creates a String from a double with given precision.
    static String from_double(double value, int precision = 6) {
        char buf[128];
        snprintf(buf, sizeof(buf), "%.*f", precision, value);
        return String(buf);
    }


    // Reads the entire content of a file into a String (C-string filename).
    static String read_file(const char* filename) {
        std::ifstream file(filename, std::ios::binary | std::ios::ate);
        if (!file.is_open()) return String();

        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        char* buf = static_cast<char*>(malloc(size + 1));
        if (file.read(buf, size)) {
            buf[size] = '\0';
            return String(buf, size, size);
        } else {
            free(buf);
            return String();
        }
    }


    // Reads the entire content of a file into a String (std::string filename).
    static String read_file(const std::string& filename) {
        return read_file(filename.c_str());
    }


    // Writes the string to a file (C-string filename).
    bool write_file(const char* filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) return false;
        file.write(str, size_);
        return file.good();
    }


    // Writes the string to a file (std::string filename).
    bool write_file(const std::string& filename) const {
        return write_file(filename.c_str());
    }


    // Iterator: returns pointer to beginning (mutable).
    char* begin() {
        return str;
    }


    // Iterator: const version.
    const char* begin() const {
        return str;
    }


    // Iterator: pointer to end (mutable).
    char* end() {
        return str + size_;
    }


    // Iterator: const version.
    const char* end() const {
        return str + size_;
    }


    // Stream extraction operator (friend).
    friend std::istream& operator>>(std::istream& is, String& str) {
        std::string tmp;
        is >> tmp;
        str = String(tmp);
        return is;
    }


    // Concatenates this string with another String (returns new String).
    [[nodiscard]] String concat(const String& other) const {
        return concat(other.str);
    }


    // Concatenates this string with a C-string (returns new String).
    String concat(const char* c_str) const {
        if (!c_str) return *this;

        size_t other_len = strlen(c_str);
        size_t new_size = size_ + other_len;

        char* new_buf = static_cast<char*>(malloc(new_size + 1));

        if (str)
            memcpy(new_buf, str, size_);

        memcpy(new_buf + size_, c_str, other_len);
        new_buf[new_size] = '\0';

        return String(new_buf, new_size, new_size);
    }


    // Concatenates this string with a std::string (returns new String).
    String concat(const std::string& other) const {
        return concat(other.c_str());
    }


    // Appends another String to this string (in-place).
    void append(const String& other) {
        append(other.str);
    }


    // Appends a C-string to this string (in-place).
    void append(const char* c_str) {
        if (!c_str) return;

        size_t other_len = strlen(c_str);
        size_t new_size = size_ + other_len;

        char* new_buf = static_cast<char*>(malloc(new_size + 1));

        if (str)
            memcpy(new_buf, str, size_);

        memcpy(new_buf + size_, c_str, other_len);
        new_buf[new_size] = '\0';

        free(str);

        str = new_buf;
        size_ = new_size;
        capacity_ = new_size;
    }


    // Appends a std::string to this string (in-place).
    void append(const std::string& other) {
        append(other.c_str());
    }


    // Returns a raw C-string pointer (never null, empty string if null).
    [[nodiscard]] const char* c_str() const {
        return str ? str : "";
    }


    // Special value meaning "not found" or "until the end".
    static const size_t npos = static_cast<size_t>(-1);

private:
    // Private constructor: takes ownership of an already allocated buffer.
    String(char* buf, size_t sz, size_t cap)
        : str(buf)
        , size_(sz)
        , capacity_(cap)
    {}
};


// Stream output operator for String.
std::ostream& operator<<(std::ostream& os, const String& str) {
    os << str.c_str();
    return os;
}


int main() {
    String str("Hello");
    std::cout << str.concat(" world!\n");

    String test("   Hello, world!   ");
    std::cout << "Trimmed: '" << test.trim() << "'\n";

    String upper = test.to_upper();
    std::cout << "Upper: " << upper << '\n';

    std::cout << "Find 'world': " << test.find("world") << '\n';

    String sub = test.substr(6, 5);
    std::cout << "Substr: " << sub << '\n';

    String repeated = String("Ha").repeat(3);
    std::cout << "Repeat: " << repeated << '\n';

    String reversed = test.reverse();
    std::cout << "Reversed: " << reversed << '\n';

    size_t count = 0;
    String* parts = test.split(' ', count);
    for (size_t i = 0; i < count; ++i) {
        std::cout << "Part " << i << ": '" << parts[i] << "'\n";
        parts[i].~String();
    }
    free(parts);

    std::string std_str = "C++ string";
    String our_str = String(std_str);
    std::cout << "From std::string: " << our_str << '\n';

    our_str += std_str;
    std::cout << "After += std::string: " << our_str << '\n';

    bool eq = (our_str == std_str);
    std::cout << "our_str == std_str? " << bool_to_str(eq) << '\n';

    std::string back = our_str.to_std_string();
    std::cout << "Back to std::string: " << back << '\n';

    String num = String::from_int(12345);
    std::cout << "from_int: 12345, to_int: " << num.to_int() << '\n';

    String pi = String::from_double(3.14159, 3);
    std::cout << "from_double: 3.142, to_double: " << pi.to_double() << '\n';

    String hw("Hello world!");

    return 0;
}