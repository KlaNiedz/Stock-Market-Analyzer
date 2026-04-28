#include "DataService.h"

DataService::DataService(DatabaseManagerInterface* db,
                         FinnhubClientInterface* client, QObject* parent)
    : db_manager(db), finnhub_client(client), QObject(parent) {
  connect(finnhub_client, &FinnhubClientInterface::quoteReceived, this,
          &DataService::onQuoteReceived);

  connect(finnhub_client, &FinnhubClientInterface::error, this,
          &DataService::fetchError);
}

void DataService::fetchAndSaveQuote(const QString& symbol) {
  finnhub_client->fetchQuote(symbol);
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

// void DataService::onNewsReceived(const QString& symbol, const QJsonObject&
// json){
//     Quote quote = Quote::fromJson(symbol, json);
//     db_manager->saveNews(quote);
// }