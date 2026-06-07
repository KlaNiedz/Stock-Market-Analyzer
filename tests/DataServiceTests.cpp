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
    REQUIRE(db.countSaved("AAPL", db.savedQuotes) == 1);
    REQUIRE(db.lastSavedData("AAPL", db.savedQuotes)->currentPrice == 271.06);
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
    REQUIRE(db.countSaved("AAPL", db.savedQuotes) == 2);
    REQUIRE(db.lastSavedData("AAPL", db.savedQuotes)->currentPrice == 281.06);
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
    REQUIRE(db.countSaved("AAPL", db.savedQuotes) == 1);
    REQUIRE(db.countSaved("BTC", db.savedQuotes) == 1);
    REQUIRE(db.lastSavedData("AAPL", db.savedQuotes)->currentPrice == 271.06);
    REQUIRE(db.lastSavedData("BTC", db.savedQuotes)->currentPrice == 381.06);
}

TEST_CASE("fetchAndSaveCompanyNews() DataService - add one company news", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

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

    QJsonDocument document = QJsonDocument::fromJson(mockComapnyNewsJson.toUtf8());

    QJsonArray array;
    array.append(document.object());

    finnhub_client.simulateComapanyNewsReceived("AAPL", array);

    REQUIRE(finnhub_client.fetchNewsSymbols.size() == 1);
    REQUIRE(finnhub_client.wasNewsFetched("AAPL") == true);

    REQUIRE(db.countSaved("AAPL", db.savedCompanyNews) == 1);
    REQUIRE(db.lastSavedData("AAPL", db.savedCompanyNews)->source == "The Economic Times India");
}

TEST_CASE("onComapnyNewsReceived() DataService - api error", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    db.shouldFailSave = true;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy errorSpy(&dataService, &DataService::fetchError);
    QSignalSpy spy(&dataService, &DataService::quoteReady);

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

    QJsonDocument document = QJsonDocument::fromJson(mockComapnyNewsJson.toUtf8());

    QJsonArray array;
    array.append(document.object());

    finnhub_client.simulateError("API ERROR");

    REQUIRE(spy.count() == 0);
    REQUIRE(errorSpy.count() == 1);
    REQUIRE(errorSpy.at(0).at(0).toString() == "API ERROR");
    REQUIRE(db.isEmpty() == true);
}

TEST_CASE("fetchAndSaveCurrentPrice() DataService - subscribe to one stock symbol",
          "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    dataService.fetchAndSaveCurrentPrice("AAPL");

    const QString& obj =
        R"({"data":[{"p":7296.89,"s":"AAPL","t":1575526691134,"v":0.011467}],"type":"trade"})";

    finnhub_websocket_client.simulateMessageReceived(obj);

    REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);

    REQUIRE(db.countSaved("AAPL", db.savedCurrentPrices) == 1);
    REQUIRE(db.lastSavedData("AAPL", db.savedCurrentPrices)->price == 7296.89);
}

TEST_CASE(
    "fetchAndSaveCurrentPrice() DataService - subscribe to one stock symbol, "
    "received data from different intervals",
    "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    dataService.fetchAndSaveCurrentPrice("AAPL");

    const QString& obj =
        R"({"data":[{"p":7296.89,"s":"AAPL","t":1575526691134,"v":0.011467}],"type":"trade"})";

    finnhub_websocket_client.simulateMessageReceived(obj);

    const QString& obj2 =
        R"({"data":[{"p":7299.89,"s":"AAPL","t":1775526691134,"v":0.011467}],"type":"trade"})";

    finnhub_websocket_client.simulateMessageReceived(obj2);

    REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);

    REQUIRE(db.countSaved("AAPL", db.savedCurrentPrices) == 2);
    REQUIRE(db.lastSavedData("AAPL", db.savedCurrentPrices)->price == 7299.89);
}

TEST_CASE("stopLiveStreaming() DataService - unsubscribe symbol", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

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
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy errorSpy(&dataService, &DataService::fetchError);
    QSignalSpy spy(&dataService, &DataService::quoteReady);

    dataService.fetchAndSaveCurrentPrice("AAPL");

    finnhub_websocket_client.simulateErrorOccurred("API ERROR");

    REQUIRE(spy.count() == 0);
    REQUIRE(errorSpy.count() == 1);
    REQUIRE(errorSpy.at(0).at(0).toString() == "API ERROR");
    REQUIRE(db.isEmpty() == true);
}

TEST_CASE("fetchAndSaveHistoricalData() DataService - subscribe to one stock symbol",
          "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);
    dataService.fetchAndSaveHistoricalData("BTC-USD",
                                           QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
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
    REQUIRE(yahoo_client.historicalRequests.size() == 1);

    REQUIRE(db.countSaved("BTC-USD", db.savedHistoricalData) == 1);
    REQUIRE(db.lastSavedData("BTC-USD", db.savedHistoricalData)->symbol == "BTC-USD");
}

TEST_CASE("historicalDataReady not called - api error", "[dataservice]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    db.shouldFailSave = true;

    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QSignalSpy errorSpy(&dataService, &DataService::fetchError);
    QSignalSpy spy(&dataService, &DataService::quoteReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD",
                                           QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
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
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);
    dataService.setActiveTrackedSymbol("BTC-USD", QDateTime(QDate(2026, 6, 5), QTime(10, 00, 0)),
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
        R"({"data":[{"p":7296.89,"s":"BINANCE:BTCUSDT","t":1575526691134,"v":0.011467}],"type":"trade"})";

    finnhub_websocket_client.simulateMessageReceived(obj);

    REQUIRE(finnhub_websocket_client.subscribedSymbols.size() == 1);
    REQUIRE(finnhub_websocket_client.subscribedSymbols.contains("BINANCE:BTCUSDT") == true);

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 1);
    REQUIRE(yahoo_client.wasHistoricalDataFetched("BTC-USD") == true);

    REQUIRE(db.countSaved("BTC-USD", db.savedHistoricalData) == 1);
    REQUIRE(db.lastSavedData("BTC-USD", db.savedHistoricalData)->symbol == "BTC-USD");
    REQUIRE(db.countSaved("BINANCE:BTCUSDT", db.savedCurrentPrices) == 1);
    REQUIRE(db.lastSavedData("BINANCE:BTCUSDT", db.savedCurrentPrices)->price == 7296.89);
}

static HistoricalData makeHistoricalData(const QString& symbol, const QString& interval,
                                         const QList<qint64>& timestamps) {
    HistoricalData hd;
    hd.symbol = symbol;
    hd.interval = interval;
    for (qint64 ts : timestamps) {
        Candlestick c;
        c.symbol = symbol;
        c.timestamp = ts;
        c.open = 100.0;
        c.close = 101.0;
        c.high = 102.0;
        c.low = 99.0;
        c.volume = 1000.0;
        hd.candles.append(c);
    }
    return hd;
}

TEST_CASE("fetchAndSaveHistoricalData() cache hit - 1d interval - serves from cache",
          "[dataservice][cache]") {
    // Interval: 2026-06-01 00:00 UTC – 2026-06-05 23:59:59 UTC
    // intervalMs = 86 400 000  →  expected = 4  →  minRequired = 3

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(0, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 5), QTime(23, 59, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1780315200000LL,  // 2026-06-01 12:00 UTC
        1780401600000LL,  // 2026-06-02 12:00 UTC
        1780488000000LL,  // 2026-06-03 12:00 UTC
        1780574400000LL,  // 2026-06-04 12:00 UTC
    };
    db.saveHistoricalData(makeHistoricalData("BTC-USD", "1d", timestamps));

    QSignalSpy spy(&dataService, &DataService::historicalDataReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "1d");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 0);

    REQUIRE(spy.count() == 1);
    HistoricalData emitted = spy.at(0).at(0).value<HistoricalData>();
    REQUIRE(emitted.symbol == "BTC-USD");
    REQUIRE(emitted.interval == "1d");
    REQUIRE(emitted.candles.size() == 4);
}

TEST_CASE("fetchAndSaveHistoricalData() cache miss - 1d interval - too few candles",
          "[dataservice][cache]") {
    // Range: 2026-06-01 – 2026-06-07, interval 1d
    // intervalMs = 86 400 000  →  expected = 6  →  minRequired = 4

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(0, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 7), QTime(23, 59, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1780315200000LL,  // 2026-06-01 12:00 UTC
        1780401600000LL,  // 2026-06-02 12:00 UTC
        1780488000000LL,  // 2026-06-03 12:00 UTC
    };
    db.saveHistoricalData(makeHistoricalData("BTC-USD", "1d", timestamps));

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "1d");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 1);
    REQUIRE(yahoo_client.wasHistoricalDataFetched("BTC-USD") == true);
}

TEST_CASE("fetchAndSaveHistoricalData() cache hit - 1h interval - serves from cache",
          "[dataservice][cache]") {
    // Range: 2026-06-01 10:00 – 14:59:59 UTC (5 h)
    // intervalMs = 3 600 000  →  expected = 4  →  minRequired = 3

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(10, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 1), QTime(14, 59, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1780309800000LL,  // 10:30 UTC
        1780313400000LL,  // 11:30 UTC
        1780317000000LL,  // 12:30 UTC
        1780320600000LL,  // 13:30 UTC
    };
    db.saveHistoricalData(makeHistoricalData("BTC-USD", "1h", timestamps));

    QSignalSpy spy(&dataService, &DataService::historicalDataReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "1h");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 0);
    REQUIRE(spy.count() == 1);
    HistoricalData emitted = spy.at(0).at(0).value<HistoricalData>();
    REQUIRE(emitted.interval == "1h");
    REQUIRE(emitted.candles.size() == 4);
}

TEST_CASE("fetchAndSaveHistoricalData() cache hit - 1wk interval - serves from cache",
          "[dataservice][cache]") {
    // Range: 2026-05-01 – 2026-05-28, interval 1wk
    // intervalMs = 7 * 86 400 000  →  expected = 3  →  minRequired = 2

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 5, 1), QTime(0, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 5, 28), QTime(23, 59, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1777636800000LL,  // 2026-05-01 12:00 UTC
        1778241600000LL,  // 2026-05-08 12:00 UTC
        1778846400000LL,  // 2026-05-15 12:00 UTC
    };
    db.saveHistoricalData(makeHistoricalData("BTC-USD", "1wk", timestamps));

    QSignalSpy spy(&dataService, &DataService::historicalDataReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "1wk");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 0);
    REQUIRE(spy.count() == 1);
    HistoricalData emitted = spy.at(0).at(0).value<HistoricalData>();
    REQUIRE(emitted.interval == "1wk");
    REQUIRE(emitted.candles.size() == 3);
}

TEST_CASE("fetchAndSaveHistoricalData() cache hit - 5m interval - serves from cache",
          "[dataservice][cache]") {
    // Range: 2026-06-01 10:00 – 10:24:59 UTC (25 minutes)
    // intervalMs = 300 000  →  expected = 4  →  minRequired = 3

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(10, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 1), QTime(10, 24, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1780308150000LL,  // 10:02:30 UTC
        1780308450000LL,  // 10:07:30 UTC
        1780308750000LL,  // 10:12:30 UTC
        1780309050000LL,  // 10:17:30 UTC
        1780309350000LL,  // 10:22:30 UTC
    };
    db.saveHistoricalData(makeHistoricalData("BTC-USD", "5m", timestamps));

    QSignalSpy spy(&dataService, &DataService::historicalDataReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "5m");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 0);
    REQUIRE(spy.count() == 1);
    HistoricalData emitted = spy.at(0).at(0).value<HistoricalData>();
    REQUIRE(emitted.interval == "5m");
    REQUIRE(emitted.candles.size() == 5);
}

TEST_CASE("fetchAndSaveHistoricalData() cache hit - unknown interval - else branch",
          "[dataservice][cache]") {
    // Range = "15m" branch else: intervalMs = 60 000
    // Interval: 2026-06-01 10:00 – 10:04:59 UTC (5 minutes = 300 000 ms)
    // expected = 300000 / 60000 = 5  →  minRequired = 4

    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(10, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 1), QTime(10, 4, 59), Qt::UTC);

    QList<qint64> timestamps;
    qint64 baseMs = QDateTime(QDate(2026, 6, 1), QTime(10, 0, 30), Qt::UTC).toMSecsSinceEpoch();
    for (int i = 0; i < 5; ++i) timestamps.append(baseMs + i * 60000LL);

    db.saveHistoricalData(makeHistoricalData("BTC-USD", "15m", timestamps));

    QSignalSpy spy(&dataService, &DataService::historicalDataReady);

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "15m");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 0);
    REQUIRE(spy.count() == 1);
    HistoricalData emitted = spy.at(0).at(0).value<HistoricalData>();
    REQUIRE(emitted.interval == "15m");
}

TEST_CASE("fetchAndSaveHistoricalData() cache miss - different symbol in cache",
          "[dataservice][cache]") {
    FinnhubClientMock finnhub_client;
    DatabaseManagerMock db;
    FinnhubWebSocketClientMock finnhub_websocket_client;
    YahooFinanceClientMock yahoo_client;
    DataService dataService(&db, &finnhub_client, &yahoo_client, &finnhub_websocket_client);

    QDateTime start = QDateTime(QDate(2026, 6, 1), QTime(0, 0, 0), Qt::UTC);
    QDateTime end = QDateTime(QDate(2026, 6, 5), QTime(23, 59, 59), Qt::UTC);

    QList<qint64> timestamps = {
        1780315200000LL,
        1780401600000LL,
        1780488000000LL,
        1780574400000LL,
    };
    db.saveHistoricalData(makeHistoricalData("ETH-USD", "1d", timestamps));

    dataService.fetchAndSaveHistoricalData("BTC-USD", start, end, "1d");

    REQUIRE(yahoo_client.fetchHistoricalDataSymbols.size() == 1);
    REQUIRE(yahoo_client.wasHistoricalDataFetched("BTC-USD") == true);
}
