#include <catch2/catch_test_macros.hpp>

#include "DatabaseManager.h"

TEST_CASE("Basic open connection", "[debug]") {
  DatabaseManager db;
  db.openConnection(":memory:");
  CHECK(db.isOpen() == true);
  db.closeConnection();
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
