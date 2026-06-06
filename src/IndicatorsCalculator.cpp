#include "IndicatorsCalculator.h"

#include <QList>
#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics/rolling_mean.hpp>
#include <boost/accumulators/statistics/stats.hpp>

QList<double> IndicatorsCalculator::calculateSMA(const QList<double>& prices,
                                                 int period) {
  using namespace boost::accumulators;

  QList<double> smaValues;
  if (prices.isEmpty()) return smaValues;

  accumulator_set<double, stats<tag::rolling_mean>> acc(
      tag::rolling_window::window_size = period);

  for (int i = 0; i < prices.size(); ++i) {
    acc(prices[i]);

    if (i < period - 1) {
      smaValues.append(0.0);
    } else {
      smaValues.append(rolling_mean(acc));
    }
  }

  return smaValues;
}

QList<double> IndicatorsCalculator::calculateEMA(const QList<double>& prices,
                                                 int period) {
  QList<double> emaValues;
  double currentEMA = prices.first();
  emaValues.append(currentEMA);

  for (int i = 1; i < prices.size(); ++i) {
    auto alfa = 2.0 / (period + 1.0);
    currentEMA = (prices[i] - currentEMA) * alfa + currentEMA;
    emaValues.append(currentEMA);
  }
  return emaValues;
}

MacdResult IndicatorsCalculator::calculateMACD(const QList<double>& prices,
                                               int short_period,
                                               int long_period,
                                               int signal_period) {
  MacdResult result;
  if (prices.length() < short_period) return result;

  QList<double> emaShort = calculateEMA(prices, short_period);
  QList<double> emaLong = calculateEMA(prices, long_period);

  result.macdLine.reserve(prices.size());
  for (int i = 0; i < prices.size(); ++i) {
    result.macdLine.append(emaLong[i] - emaShort[i]);
  }
  result.signalLine = calculateEMA(result.macdLine, signal_period);
  return result;
}
