#include "sql_query_builder.h"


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
    where_conditions_.emplace_back(key, value);
    return *this;
}


SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& kv) noexcept {
    for (const auto& [key, value] : kv) {
        where_conditions_.emplace_back(key, value);
    }
    return *this;
}


std::string SqlSelectQueryBuilder::BuildQuery() const {
    std::string query = "SELECT ";

    // Если столбцы не указаны — SELECT *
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

    // FROM
    query += " FROM ";
    query += table_;

    // WHERE (если есть условия)
    if (!where_conditions_.empty()) {
        query += " WHERE ";
        for (size_t i = 0; i < where_conditions_.size(); ++i) {
            if (i > 0) {
                query += " AND ";
            }
            query += where_conditions_[i].first;
            query += "=";
            query += where_conditions_[i].second;
        }
    }

    query += ";";
    return query;
}
