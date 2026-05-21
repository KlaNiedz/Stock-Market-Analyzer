// IndicatorsCalculator.h
#pragma once

#include <QList>

struct MacdResult {
    QList<double> macdLine;    // Main MACD line (EMA12 - EMA26)
    QList<double> signalLine;  // Signal Line (crossovers between the macd line
                               // and the signal line (EMA9))
};

class IndicatorsCalculator {
   public:
    static QList<double> calculateSMA(const QList<double>& prices, int period);
    static QList<double> calculateEMA(const QList<double>& prices, int period);
    static MacdResult calculateMACD(const QList<double>& prices, int short_period = 12,
                                    int long_period = 26, int signal_period = 9);
};