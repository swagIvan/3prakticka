#ifndef DATABASELIB_H
#define DATABASELIB_H

#include <string>
#include <vector>

struct Student {
    int id;
    std::string name;
    int age;
    std::string group;
    double grade;

    void print() const;
};

namespace JSONDB {
    bool saveToFile(const std::vector<Student>& students, const std::string& filename);
    bool loadFromFile(std::vector<Student>& students, const std::string& filename);
    void addStudent(std::vector<Student>& students, const Student& s);
    bool removeById(std::vector<Student>& students, int id);
    Student* findById(std::vector<Student>& students, int id);
    std::vector<Student> findByName(const std::vector<Student>& students, const std::string& name);
}

namespace XMLDB {
    bool saveToFile(const std::vector<Student>& students, const std::string& filename);
    bool loadFromFile(std::vector<Student>& students, const std::string& filename);
    void addStudent(std::vector<Student>& students, const Student& s);
    bool removeById(std::vector<Student>& students, int id);
    Student* findById(std::vector<Student>& students, int id);
    std::vector<Student> findByName(const std::vector<Student>& students, const std::string& name);
}

#endif