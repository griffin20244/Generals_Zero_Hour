#ifndef SUPPORTER_TEST_FFACTORY_H
#define SUPPORTER_TEST_FFACTORY_H
#include <stdio.h>
#include <string>
#include <string.h>
#ifndef stricmp
#define stricmp _stricmp
#endif
class FileClass {
public:
    explicit FileClass(const char* filename) : m_filename(filename ? filename : ""), m_file(NULL) {}
    ~FileClass() { Close(); }
    bool Is_Available() {
        FILE* file = NULL;
        if (fopen_s(&file, m_filename.c_str(), "rb") != 0 || !file) return false;
        fclose(file);
        return true;
    }
    int Open() { Close(); return fopen_s(&m_file, m_filename.c_str(), "rb"); }
    bool Is_Open() const { return m_file != NULL; }
    int Size() {
        if (!m_file) return -1;
        const long current = ftell(m_file);
        if (current < 0 || fseek(m_file, 0, SEEK_END) != 0) return -1;
        const long size = ftell(m_file);
        if (fseek(m_file, current, SEEK_SET) != 0) return -1;
        return size < 0 ? -1 : (int)size;
    }
    int Read(void* buffer, int size) {
        if (!m_file || !buffer || size < 0) return -1;
        return (int)fread(buffer, 1, (size_t)size, m_file);
    }
    void Close() { if (m_file) { fclose(m_file); m_file = NULL; } }
private:
    std::string m_filename;
    FILE* m_file;
};
class FileFactoryClass {
public:
    FileClass* Get_File(const char* filename) { return new FileClass(filename); }
    void Return_File(FileClass* file) { delete file; }
};
extern FileFactoryClass* _TheFileFactory;
class file_auto_ptr {
public:
    file_auto_ptr(FileFactoryClass* factory, const char* filename)
        : m_factory(factory), m_file(factory ? factory->Get_File(filename) : NULL) {}
    ~file_auto_ptr() { if (m_factory && m_file) m_factory->Return_File(m_file); }
    FileClass* operator->() const { return m_file; }
private:
    FileFactoryClass* m_factory;
    FileClass* m_file;
    file_auto_ptr(const file_auto_ptr&);
    file_auto_ptr& operator=(const file_auto_ptr&);
};
#endif
