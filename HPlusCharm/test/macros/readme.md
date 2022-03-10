Step-1:
```
./macros/hPlusCharm_HToGG_analysis.py -h
./macros/hPlusCharm_HToGG_analysis.py -j macros/hPlusCharm_HToGG_analysis_211221.json -o tmp_output -m 10 -p AnalysisDriverHggPlusCharmGENLevel
```

 - `xsecPrint.py` is a very simple script to print the values of cross-sections with scale and PDF uncertainties; it requires a directory with the outputs of step-1.
   ```
   ./xsecPrint.py -i tmp_output
   ```

 - `xsecPlot.py` is a very simple script to cross-section values of function of muR/F (values are presently hard-coded).
   ```
   ./xsec.py
   ```
