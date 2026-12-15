#pragma once
#include <cstddef>
#include <iosfwd>

class String {
private:
    char* data;
    size_t size;
    size_t capacity;
    static size_t counter;

    void reallocate(size_t new_capacity);
    void grow(size_t need_capacity);

public:
    static const size_t npos = static_cast<size_t>(-1);

    static size_t my_strlen(const char* str) noexcept;
    static void my_strcpy(char* dest, const char* src) noexcept;
    static void my_strncpy(char* dest, const char* src, size_t n) noexcept;
    static int my_strcmp(const char* s1, const char* s2) noexcept;
    static const char* my_strchr(const char* str, char c) noexcept;

    String(const char* str = "");
    String(const char* str, size_t n);
    String(const String& other);
    String(String&& other) noexcept;
    ~String() noexcept;

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;

    String& assign(const String& other);
    String& assign(const char* str);
    String& assign(const char* str, size_t n);
    String& assign(String&& other) noexcept;

    size_t get_size() const noexcept;
    size_t get_length() const noexcept;
    size_t get_capacity() const noexcept;
    static size_t get_counter() noexcept;

    bool empty() const noexcept;
    void clear() noexcept;
    void resize(size_t new_size, char fill_char = '\0');
    void reserve(size_t new_capacity);
    void shrink_to_fit();

    String clone() const;
    void fill(char c) noexcept;
    void reverse() noexcept;
    void swap(String& other) noexcept;

    char& at(size_t pos);
    const char& at(size_t pos) const;
    char& operator[](size_t index) noexcept;
    const char& operator[](size_t index) const noexcept;
    char& front();
    const char& front() const;
    char& back();
    const char& back() const;

    void push_back(char c);
    void pop_back() noexcept;

    String& insert(size_t pos, char value);
    String& insert(size_t pos, const char* str);
    String& insert(size_t pos, const String& str);

    String& erase(size_t pos = 0, size_t len = npos);
    String& replace(size_t pos, size_t len, const char* str);

    String substr(size_t pos = 0, size_t len = npos) const;

    void append(const char* str);
    void append(const String& other);

    size_t find(const char* substr, size_t pos = 0) const noexcept;
    size_t rfind(const char* substr, size_t pos = npos) const noexcept;
    size_t find_first_of(const char* chars, size_t pos = 0) const noexcept;
    size_t find_first_not_of(const char* chars, size_t pos = 0) const noexcept;
    size_t find_last_of(const char* chars, size_t pos = npos) const noexcept;
    size_t find_last_not_of(const char* chars, size_t pos = npos) const noexcept;

    int compare(const String& other) const noexcept;
    int compare(const char* str) const noexcept;

    bool operator==(const String& other) const noexcept;
    bool operator!=(const String& other) const noexcept;
    bool operator<(const String& other) const noexcept;
    bool operator>(const String& other) const noexcept;
    bool operator<=(const String& other) const noexcept;
    bool operator>=(const String& other) const noexcept;

    String operator*(size_t n) const;

    String& operator+=(const String& other);
    String& operator+=(const char* str);
    String& operator*=(size_t n);

    const char* c_str() const noexcept;

    friend String operator+(const String& lhs, const String& rhs);
    friend String operator+(const String& lhs, const char* rhs);
    friend String operator+(const char* lhs, const String& rhs);
    friend String operator*(size_t n, const String& str);

    friend std::ostream& operator<<(std::ostream& os, const String& str);
    friend std::istream& operator>>(std::istream& is, String& str);
};