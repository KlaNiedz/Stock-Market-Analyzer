#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "../src/db/DatabaseManager.h"
#include "../src/db/Models.h"

TEST_CASE("Quote::fromJson parses correctly JSON", "[quote]") {
    // Arrange — przykładowa odpowiedź z FinnHub
    QJsonObject obj;
    obj["c"] = 271.06;    // current price
    obj["d"] = -2.37;     // change
    obj["dp"] = -0.8668;  // percent change
    obj["h"] = 273.06;    // high
    obj["l"] = 269.65;    // low
    obj["o"] = 272.755;   // open
    obj["pc"] = 273.43;   // previous close

    Quote q = Quote::fromJson("AAPL", obj);

    REQUIRE(q.symbol == "AAPL");

    REQUIRE_THAT(q.currentPrice, Catch::Matchers::WithinAbs(271.06, 0.001));
    REQUIRE_THAT(q.change, Catch::Matchers::WithinAbs(-2.37, 0.001));
    REQUIRE_THAT(q.percentChange, Catch::Matchers::WithinAbs(-0.8668, 0.001));
    REQUIRE_THAT(q.highPrice, Catch::Matchers::WithinAbs(273.06, 0.001));
    REQUIRE_THAT(q.lowPrice, Catch::Matchers::WithinAbs(269.65, 0.001));
    REQUIRE_THAT(q.openPrice, Catch::Matchers::WithinAbs(272.755, 0.001));
    REQUIRE_THAT(q.previousClose, Catch::Matchers::WithinAbs(273.43, 0.001));
}

TEST_CASE("Quote::fromJson deals with empty fields", "[quote]") {
    QJsonObject obj;

    Quote q = Quote::fromJson("MSFT", obj);

    REQUIRE(q.symbol == "MSFT");
    REQUIRE_THAT(q.currentPrice, Catch::Matchers::WithinAbs(0.0, 0.001));
    REQUIRE_THAT(q.change, Catch::Matchers::WithinAbs(0.0, 0.001));
}

TEST_CASE("Quote::fromJson doesn't change symbol", "[quote]") {
    QJsonObject obj;
    obj["c"] = 100.0;

    REQUIRE(Quote::fromJson("BTC", obj).symbol == "BTC");
    REQUIRE(Quote::fromJson("BINANCE:BTCUSDT", obj).symbol == "BINANCE:BTCUSDT");
    REQUIRE(Quote::fromJson("", obj).symbol == "");
}

TEST_CASE("CompanyNews::fromJson parses correctly JSON", "[news]") {
    QJsonObject obj;
    obj["category"] = "company";
    obj["headline"] =
        "Apple internally weighs bid for ChatGPT rival Perplexity, Bloomberg "
        "says";
    obj["url"] =
        "https://finnhub.io/api/"
        "news?id="
        "3b36b6bb7cf5745314b9b70336ea9216685f6531fea2c2487e600571b035b1fe";
    obj["source"] = "Yahoo";
    obj["summary"] = "Apple stock reached...";
    obj["datetime"] = 1750457213;

    CompanyNews n = CompanyNews::fromJson(obj);

    REQUIRE(n.category == "company");
    REQUIRE(n.headline ==
            "Apple internally weighs bid for ChatGPT rival Perplexity, Bloomberg "
            "says");
    REQUIRE(n.url ==
            "https://finnhub.io/api/"
            "news?id="
            "3b36b6bb7cf5745314b9b70336ea9216685f6531fea2c2487e600571b035b1fe");
    REQUIRE(n.source == "Yahoo");
    REQUIRE(n.datetime == 1750457213);
}

TEST_CASE("CompanyNews::fromJson deals with empty fields", "[news]") {
    QJsonObject obj;  // empty

    CompanyNews n = CompanyNews::fromJson(obj);

    REQUIRE(n.category == "");
    REQUIRE(n.headline == "");
    REQUIRE(n.url == "");
    REQUIRE(n.datetime == 0);
}
