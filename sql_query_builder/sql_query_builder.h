#pragma once

#include <string>
#include <vector>
#include <utility>

class SqlSelectQueryBuilder {
public:
    SqlSelectQueryBuilder() = default;

    
    SqlSelectQueryBuilder& AddColumn(const std::string& column);

    
    SqlSelectQueryBuilder& AddFrom(const std::string& table);

    
    SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value);

    
    std::string BuildQuery() const;

private:
    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::pair<std::string, std::string>> where_conditions_;
};
