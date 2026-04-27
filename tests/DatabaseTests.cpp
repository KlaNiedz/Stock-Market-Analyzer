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
        db.initTables();
        CHECK(db.initTables() == true);
    }
}

TEST_CASE("Instrument operations", "[db]") {
    DatabaseManager db;

    REQUIRE(db.openConnection(":memory:") == true);
    REQUIRE(db.initTables() == true);

    SECTION("Adding a valid instrument") {
        CHECK(db.addInstrument("Bitcoin", "BTC") == true);
    }

    SECTION("Handling duplicates (Unique constraint)") {
        REQUIRE(db.addInstrument("Bitcoin", "BTC") == true);
        CHECK(db.addInstrument("Ethereum", "BTC") == false);
        CHECK(db.addInstrument("Bitcoin", "BTC_2") == false);
    }

    SECTION("Case sensitivity") {
        REQUIRE(db.addInstrument("Bitcoin", "BTC") == true);
        bool addedLowercase = db.addInstrument("Bitcoin Low", "btc");
        CHECK(addedLowercase == false);
    }

    SECTION("Empty strings") {
        CHECK(db.addInstrument("", "") == false);
        CHECK(db.addInstrument("OnlyName", "") == false);
    }
}