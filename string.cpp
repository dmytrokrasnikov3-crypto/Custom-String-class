#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;

#define uint unsigned int

class String {
private:
    char* text;
    uint length;
    uint capacity;

    void ensure_capacity(uint required_len) {
        if (required_len + 1 <= capacity) return;

        capacity = (uint)(capacity * 1.5) + 1;
        if (capacity <= required_len) {
            capacity = required_len + 1;
        }

        char* new_buffer = new char[capacity];
        
        if (text) {
            strcpy(new_buffer, text);
            delete[] text;
        } else {
            new_buffer[0] = '\0';
        }
        text = new_buffer;
    }

public:
    ~String() {
        if (text != nullptr) {
            delete[] text;
        }
    }

    String() : String("", 80) {}
    String(const char* str) : String(str, 80) {}
    String(uint cap) : String("", cap) {}

    String(const String& other) {
        length = other.length;
        capacity = other.capacity;
        text = new char[capacity];
        strcpy(text, other.text);
    }

    String(const char* str, uint cap) {
        text = nullptr;
        set_string(str, cap);
    }

    void set_string(const char* str, uint cap = 80) {
        if (!str) str = "";
        length = strlen(str);

        if (cap <= length) {
            cap = length + 1;
        }
        capacity = cap;

        delete[] text;
        text = new char[capacity];
        strcpy(text, str);
    }

    String& operator=(const String& other) {
        if (this != &other) {
            delete[] text;
            length = other.length;
            capacity = other.capacity;
            text = new char[capacity];
            strcpy(text, other.text);
        }
        return *this;
    }

    void erase_at(uint index) {
        if (index >= length) return;
        
        for (uint i = index; i < length; i++) {
            text[i] = text[i + 1];
        }
        length--;
    }

    void remove_at(uint index) { 
        erase_at(index); 
    }

    void append(char c) {
        ensure_capacity(length + 1);
        text[length] = c;
        text[length + 1] = '\0';
        length++;
    }

    void append(const char* str) {
        if (!str) return;
        uint str_len = strlen(str);
        ensure_capacity(length + str_len);
        strcat(text, str);
        length += str_len;
    }

    void push_back(char c) { 
        append(c); 
    }

    int get_length() const { return length; }
    int get_capacity() const { return capacity; }

    void clear() {
        if (text) text[0] = '\0';
        length = 0;
    }

    int index_of(char c) const {
        uint i = 0;
        while (i < length) {
            if (text[i] == c) return i;
            i++;
        }
        return -1;
    }

    int index_of(const char* str) const {
        if (!str || strlen(str) == 0) return -1;
        char* pos = strstr(text, str);
        if (!pos) return -1;
        return pos - text;
    }

    void trim_to_size() {
        capacity = length + 1;
        char* temp = new char[capacity];
        if (text) {
            strcpy(temp, text);
            delete[] text;
        } else {
            temp[0] = '\0';
        }
        text = temp;
    }

    void prepend(char c) { insert(0, c); }
    void prepend(const char* str) { insert(0, str); }
    void push_front(char c) { insert(0, c); }

    void insert(uint index, char c) {
        if (index > length) return;
        ensure_capacity(length + 1);
        
        for (int i = length; i >= (int)index; i--) {
            text[i + 1] = text[i];
        }
        text[index] = c;
        length++;
    }

    void insert(uint index, const char* str) {
        if (!str || index > length) return;
        
        uint str_len = strlen(str);
        ensure_capacity(length + str_len);

        for (int i = length; i >= (int)index; i--) {
            text[i + str_len] = text[i];
        }
        for (uint i = 0; i < str_len; i++) {
            text[index + i] = str[i];
        }
        length += str_len;
    }

    void remove(char c) {
        for (uint i = 0; i < length; i++) {
            if (text[i] == c) {
                erase_at(i);
                i--;
            }
        }
    }

    void pop_front() {
        if (length > 0) erase_at(0);
    }

    void pop_back() {
        if (length > 0) {
            text[length - 1] = '\0';
            length--;
        }
    }

    bool is_empty() const { return length == 0; }

    int last_index_of(char c) const {
        for (int i = length - 1; i >= 0; i--) {
            if (text[i] == c) return i;
        }
        return -1;
    }

    int last_index_of(const char* str) const {
        if (!str) return -1;
        uint str_len = strlen(str);
        if (str_len > length) return -1;

        for (int i = length - str_len; i >= 0; i--) {
            bool match = true;
            for (uint j = 0; j < str_len; j++) {
                if (text[i + j] != str[j]) {
                    match = false;
                    break;
                }
            }
            if (match) return i;
        }
        return -1;
    }

    char get_at(uint index) const {
        if (index >= length) {
            cout << "ERR: out of bounds!" << endl;
            return '\0';
        }
        return text[index];
    }

    void reverse() {
        if (length <= 1) return;
        for (uint i = 0; i < length / 2; i++) {
            char temp = text[i];
            text[i] = text[length - 1 - i];
            text[length - 1 - i] = temp;
        }
    }

    void sort_asc() {
        if (length <= 1) return;
        for (uint i = 0; i < length - 1; i++) {
            for (uint j = 0; j < length - i - 1; j++) {
                if (text[j] > text[j + 1]) {
                    char temp = text[j];
                    text[j] = text[j + 1];
                    text[j + 1] = temp;
                }
            }
        }
    }

    void sort_desc() {
        if (length <= 1) return;
        for (uint i = 0; i < length - 1; i++) {
            for (uint j = 0; j < length - i - 1; j++) {
                if (text[j] < text[j + 1]) {
                    char temp = text[j];
                    text[j] = text[j + 1];
                    text[j + 1] = temp;
                }
            }
        }
    }

    void shuffle() {
        if (length <= 1) return;
        for (uint i = length - 1; i > 0; i--) {
            uint j = rand() % (i + 1);
            char temp = text[i];
            text[i] = text[j];
            text[j] = temp;
        }
    }

    void random_fill(uint count, char min_char = 'a', char max_char = 'z') {
        clear();
        ensure_capacity(count);
        for (uint i = 0; i < count; i++) {
            text[i] = min_char + (rand() % (max_char - min_char + 1));
        }
        text[count] = '\0';
        length = count;
    }

    bool equals(const String& other) const {
        if (length != other.length) return false;
        return strcmp(text, other.text) == 0;
    }

    String clone() const {
        return String(*this);
    }

    String get_string() const {
        return String(*this); 
    }

    void print() const {
        cout << "STR: \"" << (text ? text : "") << "\" | len: " << length << " | cap: " << capacity << endl;
    }
};

int main() {
    setlocale(LC_ALL, "C");
    srand((unsigned int)time(0));

    cout << "--- Starting String Tests ---" << endl;
    String s1("Start");
    s1.print();

    String s2 = s1;
    cout << "Checking copy: ";
    s2.print();

    s1.trim_to_size();
    cout << "Trimmed capacity: ";
    s1.print();

    s1.append(" end");
    s1.prepend("Hey! ");
    s1.print();

    s1.insert(5, " TEXT ");
    s1.print();

    s1.erase_at(0); 
    s1.print();

    s1.pop_front();
    s1.pop_back();
    s1.print();

    String test_rem("testcccc");
    test_rem.remove('c');
    cout << "After removing character 'c': ";
    test_rem.print();

    String search("hello standard string");
    cout << "Searching for 'standard': " << search.index_of("standard") << endl;
    cout << "Searching for last 'string': " << search.last_index_of("string") << endl;

    String sort_test("zyxwv");
    sort_test.sort_asc();
    cout << "Sorting: ";
    sort_test.print();

    sort_test.shuffle();
    cout << "Shuffle: ";
    sort_test.print();

    String r_str;
    r_str.random_fill(8, '0', '9');
    cout << "Random digits: ";
    r_str.print();

    String emp;
    cout << "Is empty? " << (emp.is_empty() ? "yes" : "no") << endl;
    emp.get_at(99); // testing out of bounds error

    return 0;
}