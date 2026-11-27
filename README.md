# ECG R-Peak Detector and Heart Rate Estimator

A small C++17 program that generates a synthetic ECG, finds the R peaks with a
simplified Pan-Tompkins style pipeline, and reports the heart rate with a
bradycardia / normal / tachycardia label.

Because the signal is synthetic, the true heart rate is known, so the error of
the detector can be measured exactly instead of being estimated.

Author: Daniel Dehghan Ortekand

## Build and run

Needs only `g++` (C++17) and `make`. No external libraries, no datasets.

```
make            # builds build/ecg
make test       # builds and runs the tests
./build/ecg --bpm 72 --sec 30
```

Options:

| flag      | meaning                          | default      |
|-----------|----------------------------------|--------------|
| `--bpm`   | true heart rate (20-250)         | 72           |
| `--sec`   | recording length in seconds (>=5)| 30           |
| `--noise` | std dev of the added noise       | 0.02         |
| `--seed`  | random seed                      | 1            |
| `--out`   | CSV output file                  | `ecg_out.csv`|

Example output:

```
true rate   : 72.0 bpm
estimated   : 72.0 bpm (abs. error 0.00)
R peaks     : 35 detected, 35 in the signal
mean RR     : 0.833 s
class       : normal
written     : ecg_out.csv
```

The CSV has three columns (`t`, `ecg`, `r_peak`) and can be plotted in
Excel, MATLAB, Python or anything else.

## How it works

1. **Synthetic ECG** (`src/signal.cpp`): every beat is a sum of five Gaussians
   (P, Q, R, S, T). Gaussian noise and a slow baseline wander (0.3 Hz) are added.
   Sampling rate is 250 Hz.
2. **Derivative** (`src/filters.cpp`): five point derivative, emphasises the steep
   QRS slopes.
3. **Squaring**: makes everything positive and boosts large slopes.
4. **Moving window integration**: centered 150 ms average, so each QRS becomes
   one smooth bump.
5. **Thresholding** (`src/detector.cpp`): threshold at 40 % of the maximum of the
   integrated signal, one candidate per region above it, 250 ms refractory period.
   Each candidate is moved to the maximum of the raw ECG within +-100 ms.
6. **Heart rate**: mean RR interval -> `60 / meanRR`. Below 60 bpm is labelled
   bradycardia, above 100 bpm tachycardia, otherwise normal.

## Project layout

```
src/signal.*     synthetic ECG generator
src/filters.*    derivative, squaring, moving window
src/detector.*   peak detection, heart rate, classification
src/main.cpp     command line program and CSV output
tests/test_ecg.cpp
Makefile
```

## Requirements, code and tests

| Requirement                                     | Code                          | Test                                  |
|-------------------------------------------------|-------------------------------|---------------------------------------|
| Generate ECG with adjustable heart rate         | `synthesize()`                | `testRates`, `testPeakCount`          |
| Derivative, squaring, window integration        | `src/filters.cpp`             | `testFilters`                         |
| Detect R peaks                                  | `findRPeaks()`                | `testPeakPosition`, `testPeakCount`   |
| Heart rate within +-2 bpm of the true value     | `analyze()`                   | `testRates`, `testNoiseSeeds`         |
| Bradycardia / normal / tachycardia label        | `classify()`                  | `testLabels`                          |
| Handle recordings that are too short            | `findRPeaks()`, `analyze()`   | `testTooShort`                        |
| CSV output                                      | `writeCsv()` in `main.cpp`    | checked by hand                       |

## Results

Default settings (30 s, noise 0.02, seed 1):

| true bpm | estimated | peaks found / real |
|----------|-----------|--------------------|
| 40       | 40.0      | 20 / 20            |
| 72       | 72.0      | 35 / 35            |
| 150      | 150.0     | 73 / 73            |

Effect of noise at 72 bpm:

| noise std dev | estimated | peaks found / real |
|---------------|-----------|--------------------|
| 0.02          | 72.0      | 35 / 35            |
| 0.05          | 72.0      | 35 / 35            |
| 0.10          | 72.0      | 35 / 35            |
| 0.20          | 87.2      | 44 / 35            |

## Limitations

- Heartbeats are perfectly regular, so there is no HRV and no arrhythmia.
- The threshold is fixed at 40 % of the global maximum, not adaptive. At a noise
  level of 0.2 (20 % of the R amplitude) false peaks appear and the estimate
  breaks down, as the table shows.
- Only synthetic data was tested. Real recordings (for example MIT-BIH) would
  need a band-pass filter and an adaptive threshold.

## License

MIT, see `LICENSE`.
