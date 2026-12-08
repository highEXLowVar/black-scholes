# Black–Scholes option pricer

I wrote this pricer to refresh my basic C++ skills. It prices European calls and puts, with an optional continuous dividend yield. The [browser demo](https://hugoparkhouse.com/black-scholes/) uses the same pricing calculations translated into TypeScript. Drag the spot marker through the strike to see how the option’s value and delta change.

## Build and test

The pricer uses C++17 and the standard library. From the repository root, run:

```sh
make
make test
```

The self-tests check reference call and put prices, put–call parity, an implied volatility round trip and a lower bound for a deep in-the-money call.

To build without Make, use CMake with a C++17 compiler:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Command line

After `make`, run `./option_pricing` for interactive prompts. To price both options directly, supply spot, strike, time to expiry in years, the annual risk-free rate and annual volatility. Rates, volatility and dividend yield are decimals. Omit the yield for a share that pays no dividends.

```console
$ ./option_pricing price 100 105 0.5 0.04 0.25
  call        5.7799
  put         8.7008
```

| Command | Output |
| --- | --- |
| `price S K T r sigma [q]` | Call and put prices |
| `greeks S K T r sigma [q]` | Delta, gamma, vega, theta and rho for each option |
| `curve S K T r sigma [q]` | CSV of `spot,call,put`, with spot ranging from 40% to 160% of the strike |
| `iv <call\|put> price S K T r [q]` | Volatility implied by a quoted price |
| `selftest` | Test results; a non-zero exit code if a check fails |

The command line reports theta per calendar day, vega per percentage point of volatility and rho per percentage point of interest rate. The C++ functions return the unscaled derivatives.

## Implied volatility

The C++ solver holds the contract and other inputs fixed and varies volatility until the model price matches the quote. For the call above, a quote of `5.80` gives:

```console
$ ./option_pricing iv call 5.80 100 105 0.5 0.04
implied vol = 0.2507  (25.0713%)
```

The solver checks the no-arbitrage bounds before applying Newton–Raphson with vega as its slope. If vega is too small or Newton–Raphson does not converge, it falls back to bisection.

## Source

[`black_scholes.hpp`](black_scholes.hpp) defines the C++ interface and [`black_scholes.cpp`](black_scholes.cpp) implements the calculations. The command-line driver and self-tests are in [`main.cpp`](main.cpp).
