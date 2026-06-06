#include <QJsonArray>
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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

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

TEST_CASE("fetchAndSaveCompanyNews() DataService - add one company news",
          "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  dataService.fetchAndSaveCompanyNews("AAPL");

  QString mockComapnyNewsJson = R"({
    "category": "company news",
    "datetime": 1569550360,
    "headline": "More sops needed to boost electronic manufacturing: Top govt official More sops needed to boost electronic manufacturing: Top govt official.  More sops needed to boost electronic manufacturing: Top govt official More sops needed to boost electronic manufacturing: Top govt official",
    "id": 25286,
    "image": "https://img.etimg.com/thumb/msid-71321314,width-1070,height-580,imgsize-481831,overlay-economictimes/photo.jpg",
    "related": "AAPL",
    "source": "The Economic Times India",
    "summary": "NEW DELHI | CHENNAI: India may have to offer electronic manufacturers....",
    "url": "https://economictimes.indiatimes.com/industry/cons-products/electronics/more-sops-needed-to-boost-electronic-manufacturing-top-govt-official/articleshow/71321308.cms"})";

  QJsonDocument document =
      QJsonDocument::fromJson(mockComapnyNewsJson.toUtf8());

  QJsonArray array;
  array.append(document.object());

  finnhub_client.simulateComapanyNewsReceived("AAPL", array);

  REQUIRE(finnhub_client.fetchNewsSymbols.size() == 1);
  REQUIRE(finnhub_client.wasNewsFetched("AAPL") == true);
  // TO DO
  // REQUIRE(db.countSaved("AAPL") == 1);
  // REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 271.06);
}

TEST_CASE(
    "fetchAndSaveCurrentPrice() DataService - subscribe to one stock symbol",
    "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  dataService.fetchAndSaveCurrentPrice("AAPL");

  const QString& obj =
      R"({"data":[{"p":7296.89,"s":"AAPL","t":1575526691134,"v":0.011467}],"type":"trade"})";

  finnhub_websocket_client.simulateMessageReceived(obj);

  REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);
  // TO DO - dodać integrację z bazą
  //   REQUIRE(db.countSaved("AAPL") == 1);
  //   REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 7296.89);
}

TEST_CASE(
    "fetchAndSaveCurrentPrice() DataService - subscribe to one stock symbol, "
    "received data from different intervals",
    "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  dataService.fetchAndSaveCurrentPrice("AAPL");

  const QString& obj =
      R"({"data":[{"p":7296.89,"s":"AAPL","t":1575526691134,"v":0.011467}],"type":"trade"})";

  finnhub_websocket_client.simulateMessageReceived(obj);

  const QString& obj2 =
      R"({"data":[{"p":7299.89,"s":"AAPL","t":1775526691134,"v":0.011467}],"type":"trade"})";

  finnhub_websocket_client.simulateMessageReceived(obj2);

  REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);
  // TO DO - dodać integrację z bazą
  //   REQUIRE(db.countSaved("AAPL") == 1);
  //   REQUIRE(db.lastSavedQuote("AAPL")->currentPrice == 7296.89);
}

TEST_CASE("stopLiveStreaming() DataService - unsubscribe symbol",
          "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  dataService.fetchAndSaveCurrentPrice("AAPL");

  const QString& obj =
      R"({"data":[{"p":7296.89,"s":"AAPL","t":1575526691134,"v":0.011467}],"type":"trade"})";

  finnhub_websocket_client.simulateMessageReceived(obj);

  REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);

  dataService.stopLiveStreaming();

  REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 0);
}

TEST_CASE("currentPriceReady not called - api error", "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  db.shouldFailSave = true;

  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  QSignalSpy errorSpy(&dataService, &DataService::fetchError);
  QSignalSpy spy(&dataService, &DataService::quoteReady);

  dataService.fetchAndSaveCurrentPrice("AAPL");

  finnhub_websocket_client.simulateErrorOccurred("API ERROR");

  REQUIRE(spy.count() == 0);
  REQUIRE(errorSpy.count() == 1);
  REQUIRE(errorSpy.at(0).at(0).toString() == "API ERROR");
  REQUIRE(db.isEmpty() == true);
}

TEST_CASE(
    "fetchAndSaveHistoricalData() DataService - subscribe to one stock symbol",
    "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);
  dataService.fetchAndSaveHistoricalData(
      "BTC-USD", QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
      QDateTime(QDate(2026, 6, 5), QTime(12, 46, 0)), "1mo");

  QString mockYahooJson =
      R"({"chart":
      {"result":
      [{"meta":
      {"currency":"USD","symbol":"BTC-USD"}},
      "timestamp":[1717545600],
      "indicators":
      {"quote":[{"high":[71735.4140625],"open":[70568.3515625],"volume":[32810771409],"close":[71082.8203125],"low":[70390.7109375]}],"adjclose":[{"adjclose":[71082.8203125]}]}}],"error":null}})";

  QJsonDocument document = QJsonDocument::fromJson(mockYahooJson.toUtf8());

  yahoo_client.simulateHistoricalDataResponse("BTC-USD", document.object());

  REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 1);
  REQUIRE(yahoo_client.wasHistoricalDataFetched("BTC-USD") == true);

  //   REQUIRE(db.countSaved("BTC-USD") == 1);
  //   REQUIRE(db.lastSavedQuote("BTC-USD")->currentPrice == 7296.89);
}

TEST_CASE("historicalDataReady not called - api error", "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  db.shouldFailSave = true;

  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);

  QSignalSpy errorSpy(&dataService, &DataService::fetchError);
  QSignalSpy spy(&dataService, &DataService::quoteReady);

  dataService.fetchAndSaveHistoricalData(
      "BTC-USD", QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
      QDateTime(QDate(2026, 6, 5), QTime(12, 46, 0)), "1mo");

  yahoo_client.simulateError("API ERROR");

  REQUIRE(spy.count() == 0);
  REQUIRE(errorSpy.count() == 1);
  REQUIRE(errorSpy.at(0).at(0).toString() == "API ERROR");
  REQUIRE(db.isEmpty() == true);
}

TEST_CASE(
    "setActiveTrackedSymbol() DataService - subscribe to one stock symbol and "
    "historical data",
    "[dataservice]") {
  FinnhubClientMock finnhub_client;
  DatabaseManagerMock db;
  FinnhubWebSocketClientMock finnhub_websocket_client;
  YahooFinanceClientMock yahoo_client;
  DataService dataService(&db, &finnhub_client, &yahoo_client,
                          &finnhub_websocket_client);
  dataService.setActiveTrackedSymbol(
      "BTC-USD", QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
      QDateTime::currentDateTime(), "1mo");

  QString mockYahooJson =
      R"({"chart":
      {"result":
      [{"meta":
      {"currency":"USD","symbol":"BTC-USD"}},
      "timestamp":[1717545600],
      "indicators":
      {"quote":[{"high":[71735.4140625],"open":[70568.3515625],"volume":[32810771409],"close":[71082.8203125],"low":[70390.7109375]}],"adjclose":[{"adjclose":[71082.8203125]}]}}],"error":null}})";

  QJsonDocument document = QJsonDocument::fromJson(mockYahooJson.toUtf8());

  yahoo_client.simulateHistoricalDataResponse("BTC-USD", document.object());

  const QString& obj =
      R"({"data":[{"p":7296.89,"s":"BTC","t":1575526691134,"v":0.011467}],"type":"trade"})";

  finnhub_websocket_client.simulateMessageReceived(obj);

  REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);
  REQUIRE(finnhub_websocket_client.subscribedSymbols.contains("BTC") == true);

  REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 1);
  REQUIRE(yahoo_client.wasHistoricalDataFetched("BTC-USD") == true);

  // TO DO - dodać integrację z bazą
  //   REQUIRE(db.countSaved("BTC-USD") == 1);
  //   REQUIRE(db.lastSavedQuote("BTC-USD")->currentPrice == 7296.89);
}