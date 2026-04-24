#include <catch2/catch_test_macros.hpp>
#include "DatabaseManager.h"

TEST_CASE("DatabaseManager connection and setup", "[db]") {
    DatabaseManager db;
    SECTION("Opening and closing memory connection") {
        CHECK(db.openConnection(":memory:") == true);
        CHECK(db.isOpen() == true);

        db.closeConnection();
        CHECK(db.isOpen() == false);
    }

    SECTION("Handling non-existent file path") {
        CHECK(db.openConnection("/invalid/path/to/db.db") == false);
        CHECK(db.isOpen() == false);
    }

    SECTION("Table initialization logic") {
        db.openConnection(":memory:");
        CHECK(db.initTables() == true);
        CHECK(db.initTables() == true);
    }
}
