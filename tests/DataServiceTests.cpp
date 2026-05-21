#include <QSignalSpy>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "../src/DataService.h"
#include "../src/api/FinnhubClientMock.h"
#include "../src/api/FinnhubWebSocketClientMock.h"
#include "../src/api/YahooFinanceClientMock.h"
#include "../src/db/DatabaseManagerMock.h"

TEST_CASE("FetchAndSaveQuote() DataService - add one quote", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj;
    obj["c"] = 271.06;    // current price
    obj["d"] = -2.37;     // change
    obj["dp"] = -0.8668;  // percent change
    obj["h"] = 273.06;    // high
    obj["l"] = 269.65;    // low
    obj["o"] = 272.755;   // open
    obj["pc"] = 273.43;   // previous close

    finnhub_client.simulateQuoteResponse("AAPL", obj);

    REQUIRE(finnhub_client.fetchQuoteSymbols.size() == 1);
    REQUIRE(finnhub_client.wasQuoteFetched("AAPL") == true);
    REQUIRE(db.countSaved("AAPL") == 1);
    REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 271.06);
}

TEST_CASE("quoteReady called once", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy spy(&dataService, &DataService::quoteReady);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj;
    obj["c"] = 271.06;    // current price
    obj["d"] = -2.37;     // change
    obj["dp"] = -0.8668;  // percent change
    obj["h"] = 273.06;    // high
    obj["l"] = 269.65;    // low
    obj["o"] = 272.755;   // open
    obj["pc"] = 273.43;   // previous close

    finnhub_client.simulateQuoteResponse("AAPL", obj);

    REQUIRE(spy.count() == 1);

    Quote emitted = spy.at(0).at(0).value<Quote>();
    REQUIRE(emitted.symbol == "AAPL");
    REQUIRE_THAT(emitted.currentPrice, Catch::Matchers::WithinAbs(271.06, 0.001));
}

TEST_CASE("quoteReady not called - database failed", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    db.shouldFailSave = true;

    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy spy(&dataService, &DataService::quoteReady);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj;
    obj["c"] = 271.06;    // current price
    obj["d"] = -2.37;     // change
    obj["dp"] = -0.8668;  // percent change
    obj["h"] = 273.06;    // high
    obj["l"] = 269.65;    // low
    obj["o"] = 272.755;   // open
    obj["pc"] = 273.43;   // previous close

    finnhub_client.simulateQuoteResponse("AAPL", obj);

    REQUIRE(spy.count() == 0);
    REQUIRE(db.isEmpty() == true);
}

TEST_CASE("quoteReady not called - api error", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    db.shouldFailSave = true;

    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy errorSpy(&dataService, &DataService::fetchError);
    QSignalSpy spy(&dataService, &DataService::quoteReady);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj;
    obj["c"] = 271.06;    // current price
    obj["d"] = -2.37;     // change
    obj["dp"] = -0.8668;  // percent change
    obj["h"] = 273.06;    // high
    obj["l"] = 269.65;    // low
    obj["o"] = 272.755;   // open
    obj["pc"] = 273.43;   // previous close

    finnhub_client.simulateError("API ERROR");

    REQUIRE(spy.count() == 0);
    REQUIRE(errorSpy.count() == 1);
    REQUIRE(errorSpy.at(0).at(0).toString() == "API ERROR");
    REQUIRE(db.isEmpty() == true);
}

TEST_CASE("quoteReady called twice", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj1;
    obj1["c"] = 271.06;    // current price
    obj1["d"] = -2.37;     // change
    obj1["dp"] = -0.8668;  // percent change
    obj1["h"] = 273.06;    // high
    obj1["l"] = 269.65;    // low
    obj1["o"] = 272.755;   // open
    obj1["pc"] = 273.43;   // previous close

    dataService.fetchAndSaveQuote("AAPL");
    QJsonObject obj2;
    obj2["c"] = 281.06;    // current price
    obj2["d"] = -2.37;     // change
    obj2["dp"] = -0.8668;  // percent change
    obj2["h"] = 273.06;    // high
    obj2["l"] = 269.65;    // low
    obj2["o"] = 272.755;   // open
    obj2["pc"] = 273.43;   // previous close

    finnhub_client.simulateQuoteResponse("AAPL", obj1);
    finnhub_client.simulateQuoteResponse("AAPL", obj2);

    REQUIRE(finnhub_client.fetchQuoteSymbols.size() == 2);
    REQUIRE(finnhub_client.wasQuoteFetched("AAPL") == true);
    REQUIRE(db.countSaved("AAPL") == 2);
    REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 281.06);
}

TEST_CASE("quoteReady called twice - different symbols", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    dataService.fetchAndSaveQuote("AAPL");

    QJsonObject obj1;
    obj1["c"] = 271.06;    // current price
    obj1["d"] = -2.37;     // change
    obj1["dp"] = -0.8668;  // percent change
    obj1["h"] = 273.06;    // high
    obj1["l"] = 269.65;    // low
    obj1["o"] = 272.755;   // open
    obj1["pc"] = 273.43;   // previous close

    dataService.fetchAndSaveQuote("BTC");

    QJsonObject obj2;
    obj2["c"] = 381.06;    // current price
    obj2["d"] = -2.37;     // change
    obj2["dp"] = -0.8668;  // percent change
    obj2["h"] = 273.06;    // high
    obj2["l"] = 269.65;    // low
    obj2["o"] = 272.755;   // open
    obj2["pc"] = 273.43;   // previous close

    finnhub_client.simulateQuoteResponse("AAPL", obj1);
    finnhub_client.simulateQuoteResponse("BTC", obj2);

    REQUIRE(finnhub_client.fetchQuoteSymbols.size() == 2);
    REQUIRE(finnhub_client.wasQuoteFetched("AAPL") == true);
    REQUIRE(finnhub_client.wasQuoteFetched("BTC") == true);
    REQUIRE(db.countSaved("AAPL") == 1);
    REQUIRE(db.countSaved("BTC") == 1);
    REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 271.06);
    REQUIRE(db.lastSavedQuote("BTC")->currentPrice == 381.06);
}