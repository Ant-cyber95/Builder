#pragma once

#include <string>
#include <vector>
#include <map>
#include <utility>

class SqlSelectQueryBuilder {
public:
    SqlSelectQueryBuilder() = default;

    // Добавляю один столбец
    SqlSelectQueryBuilder& AddColumn(const std::string& column);

    // Добавляю несколько столбцов сразу
    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;

    // Указываю таблицу (перезапись предыдущей)
    SqlSelectQueryBuilder& AddFrom(const std::string& table);

    // Добавляю одно условие WHERE
    SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value);

    // Добавляю несколько условий WHERE сразу
    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept;

    // Строю SQL-запрос
    std::string BuildQuery() const;

private:
    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::pair<std::string, std::string>> where_conditions_;
};
