Description of private MC production campaigns

* `prod_210910.sh`:

  - H+c and H+b NLO samples with `MG5_aMCatNLO` in both flavour schemes (3FS and 4FS for H+c, 4FS and 5FS for H+b):

    - includes H+c 4FS sample without any GEN-level cuts

    - includes updates described in https://github.com/missirol/XPlusCharmAnalysis/pull/39:
      - fixed starting value of scale-dependent charm Yukawa in H+c configs
      - lifted GEN-level cut on ptj for massive-flavour-scheme samples (3FS for H+c, 4FS for H+b)

    - Detector conditions: UltraLegacy-2018

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_210910
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_210828.sh`:

  - H+c and H+b NLO samples with `MG5_aMCatNLO` in both flavour schemes (3FS and 4FS for H+c, 4FS and 5FS for H+b):

    - loop-sm model modified to have bottom and charm Yukawa couplings in the MSbar scheme

    - MG5 patched to include muR-scale dependence into bottom/charm Yukawa coupling

    - muR/F scales both fixed to (mh+2mq)/4 (q=c,b) following previous studies in the literature

    - first version with correct weights for muR/F-scale and PDF variations
      (required manual modification of gridpack workflow to force usage of `reweight_scale=True` and `reweight_pdf=True`)

    - makes use of `EvtGen` in the GEN step for the decay chains of heavy-flavour hadrons

    - Detector conditions: UltraLegacy-2018

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_210828
    - missirol/genproductions@efe9f6da3 (for gridpacks)
