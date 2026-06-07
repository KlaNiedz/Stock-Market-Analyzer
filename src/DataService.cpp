#include "DataService.h"

#include <QJsonArray>

DataService::DataService(DatabaseManagerInterface* db,
                         FinnhubClientInterface* finnhub_cl,
                         YahooFinanceClientInterface* yahoo_finance_cl,
                         FinnhubWebSocketClientInterface* finnhub_websocket_cl,
                         QObject* parent)
    : QObject(parent),
      db_manager(db),
      finnhub_client(finnhub_cl),
      yahoo_finance_client(yahoo_finance_cl),
      finnhub_websocket_client(finnhub_websocket_cl),
      currentInterval("1d"),
      currentCandleTimestamp(0) {
  connect(finnhub_client, &FinnhubClientInterface::quoteReceived, this,
          &DataService::onQuoteReceived);
  connect(finnhub_client, &FinnhubClientInterface::comapanyNewsReceived, this,
          &DataService::onComapnyNewsReceived);
  connect(yahoo_finance_client,
          &YahooFinanceClientInterface::historicalDataReceived, this,
          &DataService::onHistoricalDataReceived);
  connect(finnhub_websocket_client,
          &FinnhubWebSocketClientInterface::messageReceived, this,
          &DataService::onMessageReceived);

  connect(finnhub_client, &FinnhubClientInterface::error, this,
          &DataService::fetchError);
  connect(yahoo_finance_client, &YahooFinanceClientInterface::error, this,
          &DataService::fetchError);
  connect(finnhub_websocket_client,
          &FinnhubWebSocketClientInterface::errorOccurred, this,
          &DataService::fetchError);

  finnhub_websocket_client->connectToServer();
}

void DataService::fetchAndSaveQuote(const QString& symbol) {
  QString finnhubSymbol = getFinnhubSymbol(symbol);
  finnhub_client->fetchQuote(finnhubSymbol);
}

void DataService::onQuoteReceived(const QString& symbol,
                                  const QJsonObject& json) {
  qDebug() << "onQuoteReceived";
  Quote quote = Quote::fromJson(symbol, json);

  if (!db_manager->saveQuote(quote)) {
    qWarning() << "Failed to save quote for: " << symbol;
    emit fetchError("Failed to save quote for: " + symbol);
    return;
  }
  emit quoteReady(quote);
}

void DataService::onError(const QString& error) {
  qWarning() << "DataService error:" << error;
  emit fetchError(error);
}

void DataService::fetchAndSaveCompanyNews(const QString& symbol) {
  auto stripped = symbol.split('-').first();
  finnhub_client->fetchCompanyNews(stripped);
}

void DataService::onComapnyNewsReceived(const QString& symbol,
                                        const QJsonArray& json) {
  qDebug() << "onNewsReceived";
  int count = std::min(10, static_cast<int>(json.size()));
  for (int i = 0; i < count; ++i) {
    CompanyNews companyNews = CompanyNews::fromJson(json[i].toObject());
    if (!db_manager->saveCompanyNews(companyNews)) {
      qWarning() << "Failed to save stock news for: " << symbol;
      emit fetchError("Failed to save stock news for: " + symbol);
      return;
    }
    emit companyNewsReady(companyNews);
  }
}

void DataService::fetchAndSaveHistoricalData(const QString& ticker,
                                             const QDateTime& start,
                                             const QDateTime& end,
                                             const QString& interval) {
  currentInterval = interval;

  qint64 fromMs = start.toMSecsSinceEpoch();
  qint64 toMs = end.toMSecsSinceEpoch();

  QList<Candlestick> cached =
      db_manager->getCandlesticks(ticker, interval, fromMs, toMs);
  qDebug() << "cached candles:" << cached.size();

  if (!cached.isEmpty()) {
    qint64 rangeMs = toMs - fromMs;
    qint64 intervalMs;
    if (interval == "1wk")
      intervalMs = 7 * 86400000LL;
    else if (interval == "1mo")
      intervalMs = 30 * 86400000LL;
    else if (interval == "1d")
      intervalMs = 86400000LL;
    else if (interval == "1h")
      intervalMs = 3600000LL;
    else if (interval == "5m")
      intervalMs = 300000LL;
    else
      intervalMs = 60000LL;

    int expectedCandles = rangeMs / intervalMs;
    int minRequired = expectedCandles * 0.8;

    qDebug() << "expected:" << expectedCandles << "minRequired:" << minRequired
             << "cached:" << cached.size();

    if (cached.size() >= minRequired) {
      HistoricalData hdata;
      hdata.symbol = ticker;
      hdata.interval = interval;
      hdata.candles = cached;
      emit historicalDataReady(hdata);
      return;
    }
  }

  yahoo_finance_client->fetchHistoricalData(ticker, start, end, interval);
}

void DataService::onHistoricalDataReceived(const QString& symbol,
                                           const QJsonObject& json) {
  qDebug() << "onHistoricalDataReceived";
  HistoricalData hdata = HistoricalData::fromJson(symbol, json);
  hdata.interval = currentInterval;

  if (!db_manager->saveHistoricalData(hdata)) {
    qWarning() << "Failed to save historical data for: " << symbol;
    emit fetchError("Failed to save historical data for: " + symbol);
    return;
  }

  allClosePrices.clear();
  allClosePrices.reserve(hdata.candles.size());

  for (const auto& candle : hdata.candles) {
    allClosePrices.append(candle.close);
  }
  if (!hdata.candles.isEmpty()) {
    currentLiveCandle = hdata.candles.last();
    currentIntervalVolume = currentLiveCandle.volume;
    currentCandleTimestamp = currentLiveCandle.timestamp;
  }

  emit historicalDataReady(hdata);
}

void DataService::onMessageReceived(const QString& symbol, double price,
                                    long long timestamp, double volume) {
  // qDebug() << "onMessageReceived";
  CurrentPrice current_price =
      CurrentPrice::fromJson(symbol, price, timestamp, volume);

  if (!db_manager->saveCurrentPrice(current_price)) {
    qWarning() << "Failed to save current price for: " << symbol;
    emit fetchError("Failed to save current price for: " + symbol);
    return;
  }
  long long intervalMs = 24 * 60 * 60000;  // domyślnie 1d
  if (currentInterval == "1d")
    intervalMs = 24 * 60 * 60000;
  else if (currentInterval == "1wk")
    intervalMs = 7 * 24 * 60 * 60000;

  long long start_interval = (timestamp / intervalMs) * intervalMs;

  if (start_interval == currentCandleTimestamp || currentCandleTimestamp == 0) {
    if (currentCandleTimestamp == 0) {
      currentCandleTimestamp = start_interval;
    }

    currentIntervalVolume += volume;
    currentLiveCandle.close = price;
    if (price > currentLiveCandle.high) currentLiveCandle.high = price;
    if (price < currentLiveCandle.low) currentLiveCandle.low = price;
    if (!allClosePrices.isEmpty()) {
      allClosePrices.last() = price;
    } else {
      allClosePrices.append(price);
    }
  } else {
    currentCandleTimestamp = start_interval;

    allClosePrices.append(price);
    currentLiveCandle.open = price;
    currentLiveCandle.close = price;
    currentLiveCandle.low = price;
    currentLiveCandle.high = price;
    currentIntervalVolume = volume;
  }

  emit currentPriceReady(current_price);
}

void DataService::fetchAndSaveCurrentPrice(const QString& symbol) {
  if (!currentActiveSymbol.isEmpty() && currentActiveSymbol != symbol) {
    finnhub_websocket_client->unsubscribeSymbol(currentActiveSymbol);
  }

  currentActiveSymbol = symbol;

  finnhub_websocket_client->subscribeSymbol(symbol);
}

void DataService::stopLiveStreaming() {
  if (!currentActiveSymbol.isEmpty()) {
    finnhub_websocket_client->unsubscribeSymbol(currentActiveSymbol);
    currentActiveSymbol.clear();
  }
}

void DataService::setActiveTrackedSymbol(const QString& symbol,
                                         const QDateTime& start,
                                         const QDateTime& end,
                                         const QString& interval) {
  if (symbol.isEmpty()) return;

  qDebug() << "DataService: Switching active tracked symbol to:" << symbol
           << "Range:" << start.toString(Qt::ISODate) << "to"
           << end.toString(Qt::ISODate) << "Interval:" << interval;

  fetchAndSaveHistoricalData(symbol, start, end, interval);
  auto stripped_symbol = symbol.split('-').first();
   if (stripped_symbol != symbol) {
    stripped_symbol = QStringLiteral("BINANCE:%1USDT").arg(stripped_symbol);
  }
  fetchAndSaveCurrentPrice(stripped_symbol);
}

QString DataService::getFinnhubSymbol(const QString& symbol) {
    if (symbol == "BTC-USD") return "BINANCE:BTCUSDT";
    if (symbol == "ETH-USD") return "BINANCE:ETHUSDT";
    if (symbol == "SOL-USD") return "BINANCE:SOLUSDT";
    if (symbol == "XRP-USD") return "BINANCE:XRPUSDT";
    if (symbol == "BNB-USD") return "BINANCE:BNBUSDT";
    return symbol; // Dla akcji i nierozpoznanych zwraca oryginał
}