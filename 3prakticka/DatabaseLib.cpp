#include "DatabaseLib.h"
#include "json.hpp"
#include "tinyxml2.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <windows.h>

using json = nlohmann::json;
// НЕ пишем using namespace tinyxml2; - это вызывает конфликт!

// Определяем константы, если они не определены
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ РУССКОГО ТЕКСТА ==========
std::string utf8_to_cp1251(const std::string& utf8_str) {
    if (utf8_str.empty()) return "";

    int wchars_num = MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, NULL, 0);
    if (wchars_num <= 0) return utf8_str;

    wchar_t* wstr = new wchar_t[wchars_num];
    MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, wstr, wchars_num);

    int chars_num = WideCharToMultiByte(1251, 0, wstr, -1, NULL, 0, NULL, NULL);
    if (chars_num <= 0) {
        delete[] wstr;
        return utf8_str;
    }

    char* str = new char[chars_num];
    WideCharToMultiByte(1251, 0, wstr, -1, str, chars_num, NULL, NULL);

    std::string result(str);
    delete[] wstr;
    delete[] str;
    return result;
}

std::string cp1251_to_utf8(const std::string& cp1251_str) {
    if (cp1251_str.empty()) return "";

    int wchars_num = MultiByteToWideChar(1251, 0, cp1251_str.c_str(), -1, NULL, 0);
    if (wchars_num <= 0) return cp1251_str;

    wchar_t* wstr = new wchar_t[wchars_num];
    MultiByteToWideChar(1251, 0, cp1251_str.c_str(), -1, wstr, wchars_num);

    int chars_num = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
    if (chars_num <= 0) {
        delete[] wstr;
        return cp1251_str;
    }

    char* str = new char[chars_num];
    WideCharToMultiByte(CP_UTF8, 0, wstr, -1, str, chars_num, NULL, NULL);

    std::string result(str);
    delete[] wstr;
    delete[] str;
    return result;
}

// ========== JSON РЕАЛИЗАЦИЯ ==========
namespace JSONDB {

    json studentToJson(const Student& s) {
        return json{
            {"id", s.id},
            {"name", cp1251_to_utf8(s.name)},
            {"age", s.age},
            {"group", cp1251_to_utf8(s.group)},
            {"grade", s.grade}
        };
    }

    Student jsonToStudent(const json& j) {
        Student s;
        s.id = j["id"];
        s.name = utf8_to_cp1251(j["name"].get<std::string>());
        s.age = j["age"];
        s.group = utf8_to_cp1251(j["group"].get<std::string>());
        s.grade = j["grade"];
        return s;
    }

    bool saveToFile(const std::vector<Student>& students, const std::string& filename) {
        try {
            json j = json::array();
            for (const auto& s : students) {
                j.push_back(studentToJson(s));
            }

            std::ofstream file(filename);
            if (!file.is_open()) {
                std::cout << "Не удалось открыть файл для записи: " << filename << std::endl;
                return false;
            }

            file << j.dump(4);
            file.close();
            std::cout << "JSON сохранён успешно" << std::endl;
            return true;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка JSON сохранения: " << e.what() << std::endl;
            return false;
        }
    }

    bool loadFromFile(std::vector<Student>& students, const std::string& filename) {
        try {
            std::ifstream file(filename);
            if (!file.is_open()) {
                std::cout << "Не удалось открыть файл для чтения: " << filename << std::endl;
                return false;
            }

            json j;
            file >> j;
            file.close();

            students.clear();
            for (const auto& item : j) {
                students.push_back(jsonToStudent(item));
            }

            std::cout << "Загружено " << students.size() << " записей из JSON" << std::endl;
            return true;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка JSON загрузки: " << e.what() << std::endl;
            return false;
        }
    }

    void addStudent(std::vector<Student>& students, const Student& s) {
        students.push_back(s);
    }

    bool removeById(std::vector<Student>& students, int id) {
        auto it = std::remove_if(students.begin(), students.end(),
            [id](const Student& s) { return s.id == id; });
        if (it != students.end()) {
            students.erase(it, students.end());
            return true;
        }
        return false;
    }

    Student* findById(std::vector<Student>& students, int id) {
        auto it = std::find_if(students.begin(), students.end(),
            [id](const Student& s) { return s.id == id; });
        if (it != students.end()) return &(*it);
        return nullptr;
    }

    std::vector<Student> findByName(const std::vector<Student>& students, const std::string& name) {
        std::vector<Student> result;
        for (const auto& s : students) {
            if (s.name == name) result.push_back(s);
        }
        return result;
    }
}

// ========== XML РЕАЛИЗАЦИЯ (с явным указанием tinyxml2::) ==========
namespace XMLDB {

    bool saveToFile(const std::vector<Student>& students, const std::string& filename) {
        tinyxml2::XMLDocument doc;  // Явно указываем tinyxml2::
        tinyxml2::XMLElement* root = doc.NewElement("students");
        doc.InsertFirstChild(root);

        for (const auto& s : students) {
            tinyxml2::XMLElement* studentElem = doc.NewElement("student");
            studentElem->SetAttribute("id", s.id);

            tinyxml2::XMLElement* nameElem = doc.NewElement("name");
            std::string nameUtf8 = cp1251_to_utf8(s.name);
            nameElem->SetText(nameUtf8.c_str());
            studentElem->InsertEndChild(nameElem);

            tinyxml2::XMLElement* ageElem = doc.NewElement("age");
            ageElem->SetText(s.age);
            studentElem->InsertEndChild(ageElem);

            tinyxml2::XMLElement* groupElem = doc.NewElement("group");
            std::string groupUtf8 = cp1251_to_utf8(s.group);
            groupElem->SetText(groupUtf8.c_str());
            studentElem->InsertEndChild(groupElem);

            tinyxml2::XMLElement* gradeElem = doc.NewElement("grade");
            gradeElem->SetText(s.grade);
            studentElem->InsertEndChild(gradeElem);

            root->InsertEndChild(studentElem);
        }

        tinyxml2::XMLError err = doc.SaveFile(filename.c_str());
        if (err == tinyxml2::XML_SUCCESS) {
            std::cout << "XML сохранён успешно" << std::endl;
            return true;
        }
        else {
            std::cout << "Ошибка сохранения XML" << std::endl;
            return false;
        }
    }

    bool loadFromFile(std::vector<Student>& students, const std::string& filename) {
        tinyxml2::XMLDocument doc;  // Явно указываем tinyxml2::
        tinyxml2::XMLError err = doc.LoadFile(filename.c_str());
        if (err != tinyxml2::XML_SUCCESS) {
            std::cout << "Ошибка загрузки XML" << std::endl;
            return false;
        }

        tinyxml2::XMLElement* root = doc.FirstChildElement("students");
        if (!root) return false;

        students.clear();
        for (tinyxml2::XMLElement* elem = root->FirstChildElement("student");
            elem != nullptr;
            elem = elem->NextSiblingElement("student")) {
            Student s;
            s.id = elem->IntAttribute("id");

            tinyxml2::XMLElement* nameElem = elem->FirstChildElement("name");
            if (nameElem && nameElem->GetText()) {
                s.name = utf8_to_cp1251(nameElem->GetText());
            }

            tinyxml2::XMLElement* ageElem = elem->FirstChildElement("age");
            if (ageElem) s.age = ageElem->IntText();

            tinyxml2::XMLElement* groupElem = elem->FirstChildElement("group");
            if (groupElem && groupElem->GetText()) {
                s.group = utf8_to_cp1251(groupElem->GetText());
            }

            tinyxml2::XMLElement* gradeElem = elem->FirstChildElement("grade");
            if (gradeElem) s.grade = gradeElem->DoubleText();

            students.push_back(s);
        }

        std::cout << "Загружено " << students.size() << " записей из XML" << std::endl;
        return true;
    }

    void addStudent(std::vector<Student>& students, const Student& s) {
        students.push_back(s);
    }

    bool removeById(std::vector<Student>& students, int id) {
        auto it = std::remove_if(students.begin(), students.end(),
            [id](const Student& s) { return s.id == id; });
        if (it != students.end()) {
            students.erase(it, students.end());
            return true;
        }
        return false;
    }

    Student* findById(std::vector<Student>& students, int id) {
        auto it = std::find_if(students.begin(), students.end(),
            [id](const Student& s) { return s.id == id; });
        if (it != students.end()) return &(*it);
        return nullptr;
    }

    std::vector<Student> findByName(const std::vector<Student>& students, const std::string& name) {
        std::vector<Student> result;
        for (const auto& s : students) {
            if (s.name == name) result.push_back(s);
        }
        return result;
    }
}