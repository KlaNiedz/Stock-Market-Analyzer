#include <catch2/catch_test_macros.hpp>
#include "DatabaseManager.h"

TEST_CASE("Basic open connection", "[debug]"){
    DatabaseManager db;
    db.openConnection(":memory:");
    CHECK(db.isOpen() == true);
    db.closeConnection();
}

TEST_CASE("Basic close connection", "[debug]"){
    DatabaseManager db;
    db.openConnection(":memory:");
    db.closeConnection();
    CHECK(db.isOpen() == false);
}
