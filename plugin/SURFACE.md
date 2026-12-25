# Surface · 0.3.0
Select scenes 15–20 or open Vinyl + Textures. The original 18 parameter IDs are unchanged. Vinyl and texture default to off. Lab and Surface stay active when switching panels.

Textures are original procedural sources. No recorded music or third-party samples are embedded. The isolated texture audio may be used, modified and redistributed commercially or privately without attribution. This permission covers the texture sounds only, not the software or dependencies.

- Runout — one recurring scuff per turn plus loose particles. Density changes their rate.
- Capstan — drifting motor harmonics, brush contact and rolling air.
- Porcelain Rain — irregular resonant droplets with stereo motion.
- Vent Shaft — low mechanical pressure and narrow fan tones.

Level, Wet and Response control the texture. Free runs without input. The three meters measure the original layers upstream of Surface. Vinyl acts on the combined dry and wet output, so use Vinyl = 0 for a transparent bypass of the pickup. Leave the Texture selector Off for distortion alone. Dry and Wet add together, so leave headroom.

## Playback
Vinyl blends pickup errors into the bus. Inner moves from 146 mm to 60 mm radius. Tip sets 5–18 micrometres effective scanning radius. Drive increases velocity scaling and high-frequency emphasis. Pinch scales the differential residual on stereo outputs. RPM selects 33 1/3 or 45. Compare 15 Outer edge and 16 Last groove as two extremes. For a controlled test, hold Tip and Drive constant and move Inner alone.

Inspired by W. D. Lewis and F. V. Hunt, A Theory of Tracing Distortion in Sound Reproduction from Phonograph Records (1941), as summarized by V. Jovanovic, [Tracing Distortion on Vinyl LPs](https://doi.org/10.17743/jaes.2022.0101) (2023), equations 9–11. The dimensionless stress proxy scales with the derivative of emphasized velocity times stylus radius divided by tangential speed squared. The two walls have opposing quadratic errors and shared cubic compression. Four interpolated substeps average the residual, with a separate wavelength-loss approximation. This is a bounded, creative small-slope approximation, not a calibrated cartridge, full RIAA chain or bandlimited 4x resampler. The mixer is not a limiter.

[Live 12 reference](https://www.ableton.com/en/manual/live-audio-effect-reference/) describes Tracing, Pinch and Crackle. No comparative listening trial with Live has been performed.
