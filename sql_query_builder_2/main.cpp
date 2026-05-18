#include <iostream>
#include <cassert>
#include <map>
#include <vector>
#include "sql_query_builder.h"

int main() {
    // Тест 1: Базовый запрос (из задания 1)
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name").AddColumn("phone");
        query_builder.AddFrom("students");
        query_builder.AddWhere("id", "42").AddWhere("name", "John");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name, phone FROM students WHERE id=42 AND name=John;";

        std::cout << "Тест 1: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 1 пройден!" << std::endl;
    }

    // Тест 2: AddColumns — несколько столбцов сразу
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumns({"name", "phone", "email"});
        query_builder.AddFrom("students");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name, phone, email FROM students;";

        std::cout << "Тест 2: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 2 пройден!" << std::endl;
    }

    // Тест 3: AddWhere с map — несколько условий сразу
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name");
        query_builder.AddFrom("students");

        std::map<std::string, std::string> conditions = {
            {"id", "42"},
            {"name", "John"}
        };
        query_builder.AddWhere(conditions);

        std::string result = query_builder.BuildQuery();
        // map сортирует по ключу: id < name
        std::string expected = "SELECT name FROM students WHERE id=42 AND name=John;";

        std::cout << "Тест 3: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 3 пройден!" << std::endl;
    }

    // Тест 4: Комбинация AddColumn и AddColumns
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("id");
        query_builder.AddColumns({"name", "phone"});
        query_builder.AddColumn("email");
        query_builder.AddFrom("employees");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT id, name, phone, email FROM employees;";

        std::cout << "Тест 4: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 4 пройден!" << std::endl;
    }

    // Тест 5: Комбинация AddWhere(key,val) и AddWhere(map)
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumns({"name", "salary"});
        query_builder.AddFrom("employees");
        query_builder.AddWhere("dept", "IT");

        std::map<std::string, std::string> extra_conditions = {
            {"age", "30"},
            {"city", "Moscow"}
        };
        query_builder.AddWhere(extra_conditions);

        std::string result = query_builder.BuildQuery();
        // map сортирует: age < city
        std::string expected = "SELECT name, salary FROM employees WHERE dept=IT AND age=30 AND city=Moscow;";

        std::cout << "Тест 5: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 5 пройден!" << std::endl;
    }

    // Тест 6: Без колонок → SELECT *
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddFrom("students");

        std::map<std::string, std::string> conditions = {
            {"active", "true"}
        };
        query_builder.AddWhere(conditions);

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT * FROM students WHERE active=true;";

        std::cout << "Тест 6: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 6 пройден!" << std::endl;
    }

    // Тест 7: AddFrom перезаписывает таблицу
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddFrom("teachers");
        query_builder.AddFrom("students");
        query_builder.AddColumns({"name", "grade"});

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name, grade FROM students;";

        std::cout << "Тест 7: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 7 пройден!" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Все тесты пройдены!" << std::endl;

    return 0;
}
