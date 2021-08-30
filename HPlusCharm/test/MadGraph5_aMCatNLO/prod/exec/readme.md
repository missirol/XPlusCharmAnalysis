Description of private MC production campaigns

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
    - missirol/HPlusCharmAnalysis@e918b81
    - missirol/genproductions@efe9f6da3 (for gridpacks)
