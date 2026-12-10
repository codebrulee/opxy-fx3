# FX III

A third send effect on the OP-XY, on Aux 5 (the audio input track), which works
as FX I and II do. It is an [Open-XY](https://github.com/etcetc000/open-xy)
extension: the SDK's third send runs the audio, the effect and its pages; this
extension decides what Aux 5's controls do on it.

## Requires

An Open-XY SDK with the third send (`opxy/third_send.hpp`, `"third_send"` in
`extension.json`). It is not in `staging` yet; until it is, plain `staging`
refuses this extension's `third_send` field.

## Using it

1. On Aux 5, turn the Input encoder all the way up, past main out, to **send**.
   Aux 5 now takes every track's aux send (each track's send level) and returns
   it through an effect. Aux 5's Level and Mix set the return.
2. **Shift + M1** or **Shift + Aux 5** opens the effect list, titled "fx III":
   stock's send effects, then every send effect in your build.
3. **M1** shows the effect's page: its own page if it has one (all eight
   controls, the shift row on Shift), otherwise stock's FX page with Level on
   the fourth encoder, badged **FX III**.
4. **M1 again**, or **Aux 5** again, swaps to the Input page and back. There, **encoder 1's press**
   turns the send off and on; turning encoder 1 down leaves send.

While Aux 5 is on send, the keyboard and the octave keys play the last
instrument track, as on FX I and II.

The choice, its controls and the bypass are saved with the project.

## Limits

- Effects run at the FX buses' level; level-dependent ones (dist, lofi) behave
  as on FX I and II.
- After about six seconds of silence in and out the effect stops running, until
  the sends carry sound again.
- The Input page shows send's own icon only with artwork that has a sixth input
  icon; stock's artwork shows main out's.
- Projects keep an SDK effect's choice by its number, so build with the same
  `--layout` to keep it.
- OS 1.2.1 only.

## Checks

```sh
python ../open-xy/sdk.py test --extension .
```

Build it into your firmware with `--extension <this folder>` beside your
`--machine` arguments on `sdk.py build`.

## Licence

MIT, see [LICENSE](LICENSE).
