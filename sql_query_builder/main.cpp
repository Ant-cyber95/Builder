#include <iostream>
#include <cassert>
#include "sql_query_builder.h"

int main() {
    // Тест 1: Полный запрос с колонками и условиями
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

    // Тест 2: Без колонок → SELECT *
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddFrom("students");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT * FROM students;";

        std::cout << "Тест 2: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 2 пройден!" << std::endl;
    }

    // Тест 3: Без условий WHERE
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name");
        query_builder.AddFrom("students");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name FROM students;";

        std::cout << "Тест 3: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 3 пройден!" << std::endl;
    }

    // Тест 4: AddFrom перезаписывает таблицу
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddFrom("teachers");
        query_builder.AddFrom("students");  // перезаписывает
        query_builder.AddColumn("name");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name FROM students;";

        std::cout << "Тест 4: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 4 пройден!" << std::endl;
    }

    // Тест 5: Вызовы в произвольном порядке
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddWhere("age", "25");
        query_builder.AddColumn("name");
        query_builder.AddFrom("employees");
        query_builder.AddColumn("salary");
        query_builder.AddWhere("dept", "IT");

        std::string result = query_builder.BuildQuery();
        std::string expected = "SELECT name, salary FROM employees WHERE age=25 AND dept=IT;";

        std::cout << "Тест 5: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 5 пройден!" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Все тесты пройдены!" << std::endl;

    return 0;
}
