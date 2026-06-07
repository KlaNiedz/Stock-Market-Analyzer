// IndicatorsCalculator.h
#pragma once

#include <QList>

/**
 * @struct MacdResult
 * @brief Contains the results of MACD (Moving Average Convergence Divergence)
 * calculation.
 *
 * Stores the MACD line and signal line values used for identifying momentum
 * and trend changes in technical analysis.
 */
struct MacdResult {
    QList<double> macdLine;    ///< MACD line values (EMA12 - EMA26)
    QList<double> signalLine;  ///< Signal line values (EMA9 of MACD line) used
                               ///< for crossover identification
};

/**
 * @class IndicatorsCalculator
 * @brief Calculates technical analysis indicators.
 *
 * Provides static methods for calculating various technical indicators
 * including SMA, EMA, and MACD used in financial analysis and charting.
 */
class IndicatorsCalculator {
   public:
    /**
     * @brief Calculates the Simple Moving Average (SMA).
     *
     * Computes an arithmetic mean of prices over a specified period.
     * Returns 0.0 for the first (period - 1) elements.
     *
     * @param prices List of input prices.
     * @param period The averaging period (number of data points).
     * @return QList<double> A list of SMA values with same length as input.
     */
    static QList<double> calculateSMA(const QList<double>& prices, int period);

    /**
     * @brief Calculates the Exponential Moving Average (EMA).
     *
     * Computes a weighted moving average that gives more weight to recent prices.
     * Uses the standard EMA formula with multiplier = 2 / (period + 1).
     *
     * @param prices List of input prices.
     * @param period The averaging period.
     * @return QList<double> A list of EMA values with same length as input.
     */
    static QList<double> calculateEMA(const QList<double>& prices, int period);

    /**
     * @brief Calculates the Moving Average Convergence Divergence (MACD)
     * indicator.
     *
     * Computes MACD line (difference of two EMAs) and its signal line (EMA of
     * MACD). Commonly used for identifying trend changes and momentum.
     *
     * @param prices List of input prices.
     * @param short_period The period for the short-term EMA. Defaults to 12.
     * @param long_period The period for the long-term EMA. Defaults to 26.
     * @param signal_period The period for the signal line EMA. Defaults to 9.
     * @return MacdResult A structure containing the calculated macdLine and
     * signalLine.
     */
    static MacdResult calculateMACD(const QList<double>& prices, int short_period = 12,
                                    int long_period = 26, int signal_period = 9);
};