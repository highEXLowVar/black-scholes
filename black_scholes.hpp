#ifndef BLACK_SCHOLES_HPP
#define BLACK_SCHOLES_HPP

namespace bs {

enum class OptionType { Call, Put };

struct Inputs {
    double S;
    double K;
    double T;
    double r;
    double sigma;
    double q = 0.0;
};

struct Greeks {
    double delta;
    double gamma;
    double vega;
    double theta;
    double rho;
};

double normalCDF(double x);
double normalPDF(double x);

double d1(const Inputs& in);
double d2(const Inputs& in);

double price(const Inputs& in, OptionType type);

double callPrice(const Inputs& in);
double putPrice(const Inputs& in);

Greeks greeks(const Inputs& in, OptionType type);

double impliedVol(double marketPrice, const Inputs& in, OptionType type);

double parityGap(const Inputs& in);

}

#endif
