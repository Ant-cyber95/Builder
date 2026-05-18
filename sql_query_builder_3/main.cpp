#include <iostream>
#include <cassert>
#include <map>
#include <vector>
#include "sql_query_builder.h"

int main() {
  
    // Тесты базового класса (задания 1-2)
  

    // Тест 1: Базовый запрос
    {
        SqlSelectQueryBuilder qb;
        qb.AddColumn("name").AddColumn("phone");
        qb.AddFrom("students");
        qb.AddWhere("id", "42").AddWhere("name", "John");

        assert(qb.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
        std::cout << "Тест 1 пройден: базовый запрос" << std::endl;
    }

    // Тест 2: SELECT *
    {
        SqlSelectQueryBuilder qb;
        qb.AddFrom("students");

        assert(qb.BuildQuery() == "SELECT * FROM students;");
        std::cout << "Тест 2 пройден: SELECT *" << std::endl;
    }

   
    // Тесты расширенного класса (задание 3)
   

    // Тест 3: Оператор >
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({"name", "phone"});
        qb.AddFrom("students");
        qb.AddWhere("id", ">", "42");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name, phone FROM students WHERE id>42;";

        std::cout << "Тест 3: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 3 пройден: оператор >" << std::endl;
    }

    // Тест 4: Оператор <
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumn("name");
        qb.AddFrom("students");
        qb.AddWhere("age", "<", "18");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name FROM students WHERE age<18;";

        std::cout << "Тест 4: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 4 пройден: оператор <" << std::endl;
    }

    // Тест 5: Оператор >=
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumn("name");
        qb.AddFrom("employees");
        qb.AddWhere("salary", ">=", "50000");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name FROM employees WHERE salary>=50000;";

        std::cout << "Тест 5: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 5 пройден: оператор >=" << std::endl;
    }

    // Тест 6: Оператор <=
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumn("name");
        qb.AddFrom("employees");
        qb.AddWhere("age", "<=", "65");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name FROM employees WHERE age<=65;";

        std::cout << "Тест 6: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 6 пройден: оператор <=" << std::endl;
    }

    // Тест 7: Оператор !=
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({"name", "dept"});
        qb.AddFrom("employees");
        qb.AddWhere("status", "!=", "fired");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name, dept FROM employees WHERE status!=fired;";

        std::cout << "Тест 7: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 7 пройден: оператор !=" << std::endl;
    }

    // Тест 8: Комбинация разных операторов
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({"name", "salary"});
        qb.AddFrom("employees");
        qb.AddWhere("age", ">", "25");
        qb.AddWhere("salary", "<=", "100000");
        qb.AddWhere("dept", "=", "IT");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name, salary FROM employees WHERE age>25 AND salary<=100000 AND dept=IT;";

        std::cout << "Тест 8: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 8 пройден: комбинация операторов" << std::endl;
    }

    // Тест 9: Совместимость — AddWhere(key, val) + AddWhere(key, op, val)
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumn("name");
        qb.AddFrom("students");
        qb.AddWhere("name", "John");
        qb.AddWhere("id", ">", "42");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name FROM students WHERE name=John AND id>42;";

        std::cout << "Тест 9: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 9 пройден: совместимость методов" << std::endl;
    }

    // Тест 10: Совместимость — AddWhere(map) + AddWhere(key, op, val)
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({"name", "phone"});
        qb.AddFrom("students");

        std::map<std::string, std::string> conditions = {
            {"active", "true"}
        };
        qb.AddWhere(conditions);
        qb.AddWhere("age", ">", "18");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT name, phone FROM students WHERE active=true AND age>18;";

        std::cout << "Тест 10: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 10 пройден: map + оператор" << std::endl;
    }

    // Тест 11: SELECT * с оператором
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddFrom("products");
        qb.AddWhere("price", "<", "1000");

        std::string result = qb.BuildQuery();
        std::string expected = "SELECT * FROM products WHERE price<1000;";

        std::cout << "Тест 11: " << result << std::endl;
        assert(result == expected);
        std::cout << "Тест 11 пройден: SELECT * с оператором" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "=========================" << std::endl;
    std::cout << "Все тесты пройдены!" << std::endl;
    std::cout << "=========================" << std::endl;

    return 0;
}
