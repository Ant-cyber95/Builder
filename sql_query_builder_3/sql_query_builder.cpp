#include "sql_query_builder.h"


// Базовый класс


SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumn(const std::string& column) {
    columns_.push_back(column);
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumns(const std::vector<std::string>& columns) noexcept {
    for (const auto& col : columns) {
        columns_.push_back(col);
    }
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddFrom(const std::string& table) {
    table_ = table;
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::string& key, const std::string& value) {
    where_conditions_.push_back({key, "=", value});
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& kv) noexcept {
    for (const auto& [key, value] : kv) {
        where_conditions_.push_back({key, "=", value});
    }
    return *this;
}

std::string SqlSelectQueryBuilder::BuildQuery() const {
    std::string query = "SELECT ";

    
    if (columns_.empty()) {
        query += "*";
    } else {
        for (size_t i = 0; i < columns_.size(); ++i) {
            if (i > 0) {
                query += ", ";
            }
            query += columns_[i];
        }
    }

  
    query += " FROM ";
    query += table_;

   
    if (!where_conditions_.empty()) {
        query += " WHERE ";
        for (size_t i = 0; i < where_conditions_.size(); ++i) {
            if (i > 0) {
                query += " AND ";
            }
            query += where_conditions_[i].column;
            query += where_conditions_[i].op;
            query += where_conditions_[i].value;
        }
    }

    query += ";";
    return query;
}


// Расширенный класс


AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddWhere(
    const std::string& column,
    const std::string& op,
    const std::string& value
) {
    where_conditions_.push_back({column, op, value});
    return *this;
}

AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddColumn(const std::string& column) {
    SqlSelectQueryBuilder::AddColumn(column);
    return *this;
}

AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddColumns(const std::vector<std::string>& columns) noexcept {
    SqlSelectQueryBuilder::AddColumns(columns);
    return *this;
}

AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddFrom(const std::string& table) {
    SqlSelectQueryBuilder::AddFrom(table);
    return *this;
}

AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddWhere(const std::string& key, const std::string& value) {
    SqlSelectQueryBuilder::AddWhere(key, value);
    return *this;
}

AdvancedSqlSelectQueryBuilder& AdvancedSqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& kv) noexcept {
    SqlSelectQueryBuilder::AddWhere(kv);
    return *this;
}
