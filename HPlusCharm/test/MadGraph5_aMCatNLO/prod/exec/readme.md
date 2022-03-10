Description of private MC production campaigns

* `prod_220310.sh`:
  - `HPlusCharm` and `HPlusBottom` configs corresponding to the samples shared with HIG MC contacts
    - both FSs, with and without FXFX merging for massless FS

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_220310
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_220130.sh`:

  - `HPlusCharmGENVal` samples: 4FS NLO samples with FXFX-merging in GEN-only format,
    to study NLO+FXFX predictions for different renormalisation=factorisation=parton-shower scales.
    Note: gridpacks for mu=H/2*0.125 and mu=H/2*0.25 failed (crash from MG5).

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_220130
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_211221.sh`:

  - `HPlusBottomGENVal` samples: 4FS and 5FS H+b NLO samples in GEN-only format to be used to study FS uncertainties,
    and choice of renormalisation/factorisation/parton-shower scales (similarly to the samples of `prod_211130` for H+c).

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211221
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_211130.sh`:

  - `HPlusCharmGENVal` samples: 3FS and 4FS H+c NLO samples in GEN-only format to be used to study FS uncertainties,
    and find the best choice of renormalisation/factorisation/parton-shower scales in the H+c simulation.
    For 4FS, the default PDF set is changed to `NNPDF31_nnlo_pch_as_0118_nf_4` to be consistent
    with the PDF set used in the 3FS samples, i.e. `NNPDF31_nnlo_pch_as_0118_nf_3`.

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211130
    - missirol/genproductions@f4cac7a51 (for gridpacks)

* `prod_211105.sh`:

  - H+c MC samples for 3FS and 4FS-FXFX with fixed mu_R/F (=(mh+2mc)/4) and PS-ref scale fixed manually to (mh+2mc)/4

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211105
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_211103.sh`:

  - H+c MC samples for 3FS and 4FS-FXFX using `shower_scale_factor = 0.5` and mu_R/F=H_T/4 (-1 = dynamical_scale_choice; 0.5 = mur_over_ref)
    (same as `hc_prod_211102`, but with `shower_scale_factor = 0.5`)

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211103
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_211102.sh`:

  - H+c MC samples for 3FS and 4FS-FXFX using `shower_scale_factor = 0.25` and mu_R/F=H_T/4 (-1 = dynamical_scale_choice; 0.5 = mur_over_ref)

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211102
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_211028.sh`:

  - additional H+c NLO sample in 4FS, with FXFX-merging and dynamic scale (-1 = dynamical_scale_choice; 0.5 = mur_over_ref)

    - other settings otherwise similar to previous production

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_211028
    - missirol/genproductions@efe9f6da3 (for gridpacks)

* `prod_210924.sh`:

  - H+c NLO samples with `MG5_aMCatNLO` in both flavour schemes (3FS and 4FS for H+c):

    - muR/F scales fixed to (mh+2mq)/4 (q=c) following previous studies in the literature in 3FS and 4FS_NoGenCuts samples,
      muR/F scales dynamical setting (-1 = dynamical_scale_choice; 0.5 = mur_over_ref) in 3FS_DynScaleEtOver4_NoGenCuts and 4FS_DynScaleEtOver4_NoGenCuts samples, as referece -> arXiv:1409.5301v2

    - makes use of `EvtGen` in the GEN step for the decay chains of heavy-flavour hadrons

    - Detector conditions: UltraLegacy-2018

    - PDF-varied weights now also saved in the NANOGEN step

  - Source code:
    - missirol/HPlusCharmAnalysis@hc_prod_210924
    - missirol/HPlusCharmAnalysis@commit d140e95a0c7b566eb1c156650fbbafa7b44c502b (for prod dir)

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
