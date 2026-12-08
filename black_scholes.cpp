#define _USE_MATH_DEFINES
#include <cmath>
#include <algorithm>
#include "black_scholes.hpp"

namespace bs {

static const double INV_SQRT_2PI = 0.39894228040143267794;

double normalCDF(double x) {
    return 0.5 * std::erfc(-x * M_SQRT1_2);
}

double normalPDF(double x) {
    return INV_SQRT_2PI * std::exp(-0.5 * x * x);
}

static double sigmaRootT(const Inputs& in) {
    return in.sigma * std::sqrt(in.T);
}

double d1(const Inputs& in) {
    return (std::log(in.S / in.K) + (in.r - in.q + 0.5 * in.sigma * in.sigma) * in.T)
           / sigmaRootT(in);
}

double d2(const Inputs& in) {
    return d1(in) - sigmaRootT(in);
}

double price(const Inputs& in, OptionType type) {
    if (in.T <= 0.0 || in.sigma <= 0.0) {
        double sDisc = in.S * std::exp(-in.q * in.T);
        double kDisc = in.K * std::exp(-in.r * in.T);
        if (type == OptionType::Call) return std::max(sDisc - kDisc, 0.0);
        return std::max(kDisc - sDisc, 0.0);
    }

    double D1 = d1(in);
    double D2 = D1 - sigmaRootT(in);
    double sDisc = in.S * std::exp(-in.q * in.T);
    double kDisc = in.K * std::exp(-in.r * in.T);

    if (type == OptionType::Call)
        return sDisc * normalCDF(D1) - kDisc * normalCDF(D2);
    return kDisc * normalCDF(-D2) - sDisc * normalCDF(-D1);
}

double callPrice(const Inputs& in) { return price(in, OptionType::Call); }
double putPrice(const Inputs& in)  { return price(in, OptionType::Put); }

Greeks greeks(const Inputs& in, OptionType type) {
    Greeks g{};

    if (in.T <= 0.0 || in.sigma <= 0.0) {
        if (type == OptionType::Call) g.delta = (in.S > in.K) ? 1.0 : 0.0;
        else                          g.delta = (in.S < in.K) ? -1.0 : 0.0;
        return g;
    }

    double D1 = d1(in);
    double D2 = D1 - sigmaRootT(in);
    double sqrtT = std::sqrt(in.T);
    double eqt = std::exp(-in.q * in.T);
    double ert = std::exp(-in.r * in.T);
    double pdf = normalPDF(D1);

    g.gamma = eqt * pdf / (in.S * in.sigma * sqrtT);
    g.vega  = in.S * eqt * pdf * sqrtT;

    if (type == OptionType::Call) {
        g.delta = eqt * normalCDF(D1);
        g.theta = -(in.S * eqt * pdf * in.sigma) / (2.0 * sqrtT)
                  - in.r * in.K * ert * normalCDF(D2)
                  + in.q * in.S * eqt * normalCDF(D1);
        g.rho   = in.K * in.T * ert * normalCDF(D2);
    } else {
        g.delta = -eqt * normalCDF(-D1);
        g.theta = -(in.S * eqt * pdf * in.sigma) / (2.0 * sqrtT)
                  + in.r * in.K * ert * normalCDF(-D2)
                  - in.q * in.S * eqt * normalCDF(-D1);
        g.rho   = -in.K * in.T * ert * normalCDF(-D2);
    }
    return g;
}

double impliedVol(double marketPrice, const Inputs& in, OptionType type) {
    double sDisc = in.S * std::exp(-in.q * in.T);
    double kDisc = in.K * std::exp(-in.r * in.T);
    double lowBound  = (type == OptionType::Call) ? std::max(sDisc - kDisc, 0.0)
                                                  : std::max(kDisc - sDisc, 0.0);
    double highBound = (type == OptionType::Call) ? sDisc : kDisc;
    if (marketPrice < lowBound - 1e-9 || marketPrice > highBound + 1e-9)
        return -1.0;

    Inputs guess = in;
    guess.sigma = 0.2;

    for (int i = 0; i < 100; ++i) {
        double diff = price(guess, type) - marketPrice;
        if (std::fabs(diff) < 1e-8) return guess.sigma;
        double v = greeks(guess, type).vega;
        if (v < 1e-12) break;
        guess.sigma -= diff / v;
        if (guess.sigma <= 0.0) guess.sigma = 1e-4;
    }

    double lo = 1e-6, hi = 5.0;
    for (int i = 0; i < 200; ++i) {
        double mid = 0.5 * (lo + hi);
        guess.sigma = mid;
        double diff = price(guess, type) - marketPrice;
        if (std::fabs(diff) < 1e-8) return mid;
        if (diff > 0.0) hi = mid; else lo = mid;
    }
    return 0.5 * (lo + hi);
}

double parityGap(const Inputs& in) {
    double c = price(in, OptionType::Call);
    double p = price(in, OptionType::Put);
    double rhs = in.S * std::exp(-in.q * in.T) - in.K * std::exp(-in.r * in.T);
    return (c - p) - rhs;
}

}
