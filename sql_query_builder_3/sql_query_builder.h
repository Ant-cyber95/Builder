#pragma once

#include <string>
#include <vector>
#include <map>
#include <utility>


// Базовый класс (из заданий 1 и 2)

class SqlSelectQueryBuilder {
public:
    SqlSelectQueryBuilder() = default;
    virtual ~SqlSelectQueryBuilder() = default;

    SqlSelectQueryBuilder& AddColumn(const std::string& column);
    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;
    SqlSelectQueryBuilder& AddFrom(const std::string& table);
    SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value);
    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept;

    virtual std::string BuildQuery() const;

protected:

    // Структура для хранения условия WHERE

    struct WhereCondition {
        std::string column;
        std::string op;      
        std::string value;
    };

    std::vector<std::string> columns_;
    std::string table_;
    std::vector<WhereCondition> where_conditions_;
};


// Расширенный класс с поддержкой операторов

class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder {
public:
    AdvancedSqlSelectQueryBuilder() = default;

    
    AdvancedSqlSelectQueryBuilder& AddWhere(
        const std::string& column,
        const std::string& op,
        const std::string& value
    );


    AdvancedSqlSelectQueryBuilder& AddColumn(const std::string& column);
    AdvancedSqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;
    AdvancedSqlSelectQueryBuilder& AddFrom(const std::string& table);
    AdvancedSqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value);
    AdvancedSqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept;
};
