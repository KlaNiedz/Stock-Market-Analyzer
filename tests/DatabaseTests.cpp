#include <QCoreApplication>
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
TEST_CASE("Basic close connection", "[debug]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.closeConnection();
    CHECK(db.isOpen() == false);
}

TEST_CASE("DatabaseManager saves Quote", "[database]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.initTables();

    Quote q;
    q.symbol = "AAPL";
    q.currentPrice = 271.06;
    q.change = -2.37;
    q.percentChange = -0.8668;
    q.highPrice = 273.06;
    q.lowPrice = 269.65;
    q.openPrice = 272.755;
    q.previousClose = 273.43;

    bool result = db.saveQuote(q);

    REQUIRE(result == true);
}

TEST_CASE("DatabaseManager saves HistoricalData", "[database]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.initTables();

    HistoricalData hdata;
    hdata.symbol = "BTC-USD";
    hdata.interval = "1d";

    Candlestick c;
    c.symbol = "BTC-USD";
    c.timestamp = 1717545600000LL;
    c.open = 70000.0;
    c.high = 71000.0;
    c.low = 69000.0;
    c.close = 70500.0;
    c.volume = 1000.0;
    hdata.candles.append(c);

    REQUIRE(db.saveHistoricalData(hdata) == true);
}

TEST_CASE("DatabaseManager getCandlesticks", "[database]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.initTables();

    HistoricalData hdata;
    hdata.symbol = "BTC-USD";
    hdata.interval = "1d";

    Candlestick c;
    c.symbol = "BTC-USD";
    c.timestamp = 1717545600000LL;
    c.open = 70000.0;
    c.high = 71000.0;
    c.low = 69000.0;
    c.close = 70500.0;
    c.volume = 1000.0;
    hdata.candles.append(c);

    db.saveHistoricalData(hdata);

    auto result = db.getCandlesticks("BTC-USD", "1d", 0, 9999999999999LL);
    REQUIRE(result.size() == 1);
    REQUIRE(result.first().close == 70500.0);
}

TEST_CASE("DatabaseManager saves CurrentPrice", "[database]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.initTables();

    CurrentPrice cp;
    cp.symbol = "BTC-USD";
    cp.price = 70000.0;
    cp.timestamp = 1717545600000LL;
    cp.volume = 100.0;

    REQUIRE(db.saveCurrentPrice(cp) == true);
}

TEST_CASE("DatabaseManager saves CompanyNews", "[database]") {
    DatabaseManager db;
    db.openConnection(":memory:");
    db.initTables();

    CompanyNews news;
    news.category = "company news";
    news.headline = "Test headline";
    news.url = "https://example.com";
    news.related = "AAPL";
    news.source = "Reuters";
    news.summary = "Test summary";
    news.datetime = 1717545600LL;

    REQUIRE(db.saveCompanyNews(news) == true);
}
