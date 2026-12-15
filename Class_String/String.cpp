#include "String.h"
#include <iostream>
#include <algorithm>


size_t String::counter = 0;

size_t String::my_strlen(const char* str) noexcept
{
    if (str == nullptr) {
        return 0;
    }
    size_t len = 0;
    while (str[len] != '\0') {
        ++len;
    }
    return len;
}

void String::my_strcpy(char* dest, const char* src) noexcept
{
    if (dest == nullptr || src == nullptr) {
        return;
    }
    while (*src != '\0') {
        *dest = *src;
        ++dest;
        ++src;
    }
    *dest = '\0';
}

void String::my_strncpy(char* dest, const char* src, size_t n) noexcept
{
    if (dest == nullptr || src == nullptr) {
        return;
    }
    size_t i;
    for (i = 0; i < n && src[i] != '\0'; ++i) {
        dest[i] = src[i];
    }
    for (; i < n; ++i) {
        dest[i] = '\0';
    }
}

int String::my_strcmp(const char* s1, const char* s2) noexcept
{
    if (s1 == nullptr && s2 == nullptr) {
        return 0;
    }
    if (s1 == nullptr) {
        return -1;
    }
    if (s2 == nullptr) {
        return 1;
    }
    while (*s1 && (*s1 == *s2)) {
        ++s1;
        ++s2;
    }
    return static_cast<unsigned char>(*s1) - static_cast<unsigned char>(*s2);
}

const char* String::my_strchr(const char* str, char c) noexcept
{
    if (str == nullptr) {
        return nullptr;
    }
    while (*str != '\0') {
        if (*str == c) {
            return str;
        }
        ++str;
    }
    return nullptr;
}

void String::reallocate(size_t new_capacity)
{
    if (capacity >= new_capacity) {
        return;
    }
    char* temp = new char[new_capacity + 1];
    if (data != nullptr) {
        for (size_t i = 0; i < size; ++i) {
            temp[i] = data[i];
        }
        temp[size] = '\0';
        delete[] data;
    }
    else {
        temp[0] = '\0';
    }
    data = temp;
    capacity = new_capacity;
}

void String::grow(size_t need_capacity)
{
    if (need_capacity <= capacity && data != nullptr) {
        return;
    }
    size_t new_capacity = capacity * 2 + 1;
    if (new_capacity < need_capacity) {
        new_capacity = need_capacity;
    }
    reallocate(new_capacity);
}

String::String(const char* str)
{
    ++counter;
    if (str == nullptr) {
        data = nullptr;
        size = 0;
        capacity = 0;
        return;
    }
    size = my_strlen(str);
    capacity = size;
    data = new char[capacity + 1];
    my_strcpy(data, str);
}

String::String(const char* str, size_t n)
{
    ++counter;
    if (str == nullptr || n == 0) {
        data = nullptr;
        size = 0;
        capacity = 0;
        return;
    }
    size = my_strlen(str);
    if (size > n) {
        size = n;
    }
    capacity = size;
    data = new char[capacity + 1];
    my_strncpy(data, str, size);
    data[size] = '\0';
}

String::String(const String& other)
{
    ++counter;
    if (other.data != nullptr) {
        size = other.size;
        capacity = other.size;
        data = new char[capacity + 1];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
        data[size] = '\0';
    }
    else {
        data = nullptr;
        size = 0;
        capacity = 0;
    }
}

String::String(String&& other) noexcept
{
    ++counter;
    data = other.data;
    size = other.size;
    capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

String::~String() noexcept
{
    --counter;
    delete[] data;
}

String& String::operator=(const String& other)
{
    if (this == &other) {
        return *this;
    }
    char* temp = new char[other.size + 1];
    if (other.data != nullptr) {
        for (size_t i = 0; i < other.size; ++i) {
            temp[i] = other.data[i];
        }
        temp[other.size] = '\0';
    }
    else {
        temp[0] = '\0';
    }
    delete[] data;
    data = temp;
    size = other.size;
    capacity = other.size;
    return *this;
}

String& String::operator=(String&& other) noexcept
{
    if (this == &other) {
        return *this;
    }
    delete[] data;
    data = other.data;
    size = other.size;
    capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
    return *this;
}

String& String::assign(const String& other)
{
    return *this = other;
}

String& String::assign(const char* str)
{
    return *this = String(str);
}

String& String::assign(const char* str, size_t n)
{
    return *this = String(str, n);
}

String& String::assign(String&& other) noexcept
{
    return *this = static_cast<String&&>(other);
}

size_t String::get_size() const noexcept
{
    return size;
}

size_t String::get_length() const noexcept
{
    return size;
}

size_t String::get_capacity() const noexcept
{
    return capacity;
}

size_t String::get_counter() noexcept
{
    return counter;
}

bool String::empty() const noexcept
{
    return size == 0;
}

void String::clear() noexcept
{
    size = 0;
    if (data != nullptr) {
        data[0] = '\0';
    }
}

void String::resize(size_t new_size, char fill_char)
{
    if (new_size == size) {
        return;
    }
    if (new_size < size) {
        size = new_size;
        if (data != nullptr) {
            data[size] = '\0';
        }
    }
    else {
        grow(new_size);
        for (size_t i = size; i < new_size; ++i) {
            data[i] = fill_char;
        }
        size = new_size;
        if (data != nullptr) {
            data[size] = '\0';
        }
    }
}

void String::reserve(size_t new_capacity)
{
    if (new_capacity > capacity) {
        reallocate(new_capacity);
    }
}

void String::shrink_to_fit()
{
    if (data == nullptr || capacity <= size) {
        return;
    }
    char* temp = new char[size + 1];
    if (data != nullptr) {
        for (size_t i = 0; i <= size; ++i) {
            temp[i] = data[i];
        }
        delete[] data;
    }
    data = temp;
    capacity = size;
}

String String::clone() const
{
    return String(*this);
}

void String::fill(char c) noexcept
{
    if (data == nullptr) {
        return;
    }
    for (size_t i = 0; i < size; ++i) {
        data[i] = c;
    }
}

void String::reverse() noexcept
{
    if (data == nullptr || size <= 1) return;
    size_t left = 0;
    size_t right = size - 1;
    while (left < right) {
        char temp = data[left];
        data[left] = data[right];
        data[right] = temp;
        ++left;
        --right;
    }
}

void String::swap(String& other) noexcept
{
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}

char& String::at(size_t pos)
{
    if (pos >= size) {
        throw "Index out of range";
    }
    return data[pos];
}

const char& String::at(size_t pos) const
{
    if (pos >= size) {
        throw "Index out of range";
    }
    return data[pos];
}

char& String::operator[](size_t index) noexcept
{
    return data[index];
}

const char& String::operator[](size_t index) const noexcept
{
    return data[index];
}

char& String::front()
{
    if (size == 0) {
        throw "Empty string";
    }
    return data[0];
}

const char& String::front() const
{
    if (size == 0) {
        throw "Empty string";
    }
    return data[0];
}

char& String::back()
{
    if (size == 0) {
        throw "Empty string";
    }
    return data[size - 1];
}

const char& String::back() const
{
    if (size == 0) {
        throw "Empty string";
    }
    return data[size - 1];
}

void String::push_back(char c)
{
    grow(size + 1);
    data[size] = c;
    data[size + 1] = '\0';
    ++size;
}

void String::pop_back() noexcept
{
    if (size > 0 && data != nullptr) {
        data[--size] = '\0';
    }
}

String& String::insert(size_t pos, char value)
{
    if (pos > size) {
        throw "Index out of range";
    }
    grow(size + 1);
    for (size_t i = size; i > pos; --i) {
        data[i] = data[i - 1];
    }
    data[pos] = value;
    ++size;
    data[size] = '\0';
    return *this;
}

String& String::insert(size_t pos, const char* str)
{
    if (str == nullptr) {
        return *this;
    }
    size_t len = my_strlen(str);
    if (len == 0) {
        return *this;
    }
    if (pos > size) {
        throw "Index out of range";
    }
    if (data != nullptr && str >= data && str <= data + size) {
        String copy(str);
        return insert(pos, copy.data);
    }
    grow(size + len);
    for (size_t i = size; i > pos; --i) {
        data[i + len - 1] = data[i - 1];
    }
    for (size_t i = 0; i < len; ++i) {
        data[pos + i] = str[i];
    }
    size += len;
    data[size] = '\0';
    return *this;
}

String& String::insert(size_t pos, const String& str)
{
    if (str.data == nullptr) {
        return *this;
    }
    return insert(pos, str.data);
}

String& String::erase(size_t pos, size_t len)
{
    if (pos > size) {
        throw "Index out of range";
    }
    if (len > size - pos) {
        len = size - pos;
    }
    if (len == 0) {
        return *this;
    }
    for (size_t i = pos + len; i <= size; ++i) {
        data[i - len] = data[i];
    }
    size -= len;
    return *this;
}

String& String::replace(size_t pos, size_t len, const char* str)
{
    if (str == nullptr) {
        return *this;
    }
    erase(pos, len);
    insert(pos, str);
    return *this;
}

String String::substr(size_t pos, size_t len) const
{
    if (pos > size) {
        throw "Index out of range";
    }
    if (len > size - pos) {
        len = size - pos;
    }
    return String(data + pos, len);
}

void String::append(const char* str)
{
    if (str == nullptr) {
        return;
    }
    size_t n = my_strlen(str);
    if (n == 0) {
        return;
    }
    size_t offset = npos;
    if (data != nullptr && str >= data && str <= data + size) {
        offset = static_cast<size_t>(str - data);
    }
    grow(size + n);
    if (offset != npos) {
        str = data + offset;
    }
    for (size_t i = n; i > 0; --i) {
        data[size + i - 1] = str[i - 1];
    }
    size += n;
    data[size] = '\0';
}

void String::append(const String& other)
{
    if (other.data != nullptr) {
        append(other.data);
    }
}

size_t String::find(const char* substr, size_t pos) const noexcept
{
    if (substr == nullptr || data == nullptr) {
        return npos;
    }
    size_t sub_len = my_strlen(substr);
    if (sub_len == 0) {
        return pos;
    }
    if (pos > size || sub_len > size - pos) {
        return npos;
    }
    for (size_t i = pos; i <= size - sub_len; ++i) {
        bool match = true;
        for (size_t j = 0; j < sub_len; ++j) {
            if (data[i + j] != substr[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return i;
        }
    }
    return npos;
}

size_t String::rfind(const char* substr, size_t pos) const noexcept
{
    if (substr == nullptr || data == nullptr) {
        return npos;
    }
    size_t sub_len = my_strlen(substr);
    if (sub_len == 0) {
        if (pos < size) {
            return pos;
        }
        else {
            return size;
        }
    }
    if (sub_len > size) {
        return npos;
    }
    size_t start = size - sub_len;
    if (pos < start) {
        start = pos;
    }
    for (size_t i = start; ; --i) {
        bool match = true;
        for (size_t j = 0; j < sub_len; ++j) {
            if (data[i + j] != substr[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return i;
        }
        if (i == 0) {
            break;
        }
    }
    return npos;
}

size_t String::find_first_of(const char* chars, size_t pos) const noexcept
{
    if (chars == nullptr || data == nullptr) {
        return npos;
    }
    for (size_t i = pos; i < size; ++i) {
        if (my_strchr(chars, data[i])) {
            return i;
        }
    }
    return npos;
}

size_t String::find_first_not_of(const char* chars, size_t pos) const noexcept
{
    if (data == nullptr) {
        return npos;
    }
    for (size_t i = pos; i < size; ++i) {
        if (!my_strchr(chars, data[i])) {
            return i;
        }
    }
    return npos;
}

size_t String::find_last_of(const char* chars, size_t pos) const noexcept
{
    if (chars == nullptr || data == nullptr || size == 0) {
        return npos;
    }
    size_t start;
    if (pos >= size) {
        start = size - 1;
    }
    else {
        start = pos;
    }
    for (size_t i = start; ; --i) {
        if (my_strchr(chars, data[i])) {
            return i;
        }
        if (i == 0) {
            break;
        }
    }
    return npos;
}

size_t String::find_last_not_of(const char* chars, size_t pos) const noexcept
{
    if (data == nullptr || size == 0) {
        return npos;
    }
    size_t start;
    if (pos >= size) {
        start = size - 1;
    }
    else {
        start = pos;
    }
    for (size_t i = start; ; --i) {
        if (!my_strchr(chars, data[i])) {
            return i;
        }
        if (i == 0) {
            break;
        }
    }
    return npos;
}

int String::compare(const String& other) const noexcept
{
    return my_strcmp(c_str(), other.c_str());
}

int String::compare(const char* str) const noexcept
{
    if (str == nullptr) {
        return my_strcmp(c_str(), "");
    }
    return my_strcmp(c_str(), str);
}

bool String::operator==(const String& other) const noexcept
{
    return compare(other) == 0;
}

bool String::operator!=(const String& other) const noexcept
{
    return compare(other) != 0;
}

bool String::operator<(const String& other) const noexcept
{
    return compare(other) < 0;
}

bool String::operator>(const String& other) const noexcept
{
    return compare(other) > 0;
}

bool String::operator<=(const String& other) const noexcept
{
    return compare(other) <= 0;
}

bool String::operator>=(const String& other) const noexcept
{
    return compare(other) >= 0;
}

String String::operator*(size_t n) const
{
    String res;
    if (n == 0 || size == 0) {
        return res;
    }
    res.reserve(size * n);
    for (size_t i = 0; i < n; ++i) {
        res.append(*this);
    }
    return res;
}

String& String::operator+=(const String& other)
{
    append(other);
    return *this;
}

String& String::operator+=(const char* str)
{
    append(str);
    return *this;
}

String& String::operator*=(size_t n)
{
    if (n == 0) {
        clear();
        return *this;
    }
    if (n == 1) {
        return *this;
    }
    String temp(*this);
    clear();
    for (size_t i = 0; i < n; ++i) {
        append(temp);
    }
    return *this;
}

const char* String::c_str() const noexcept
{
    if (data != nullptr) {
        return data;
    }
    return "";
}

String operator+(const String& lhs, const String& rhs)
{
    String res(lhs);
    res.append(rhs);
    return res;
}

String operator+(const String& lhs, const char* rhs)
{
    String res(lhs);
    res.append(rhs);
    return res;
}

String operator+(const char* lhs, const String& rhs)
{
    String res(lhs);
    res.append(rhs);
    return res;
}

String operator*(size_t n, const String& str)
{
    return str * n;
}

std::ostream& operator<<(std::ostream& os, const String& str)
{
    if (str.data != nullptr) {
        os << str.data;
    }
    return os;
}

std::istream& operator>>(std::istream& is, String& str)
{
    std::string temp;
    is >> temp;
    str = temp.c_str();
    return is;
}