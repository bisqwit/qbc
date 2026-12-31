#!/usr/bin/env python3
"""Compare level-matched mm2 captures. Requires NumPy, SciPy and ffmpeg.

Supply files containing a complete loop plus at least 8 seconds of its repeat.
The loop search covers 90 to 103 seconds. For a shorter repeat, supply
--test-loop or --reference-loop in seconds from onset. No audio is written.
"""
import argparse
import subprocess
import numpy as np
from scipy import fft, signal

FS = 24000


def power(a, frames):
    return np.mean(a[:len(a)//frames*frames].reshape(-1, frames)**2, axis=1)


def db(p):
    return 10*np.log10(np.maximum(1e-14, p))


def find_loop(trace):
    """Return duration in ms and correlation of the overlapping envelopes."""
    # The repeat must fit after the candidate lag, not after the largest
    # lag we might search. Use all available pairs for each lag, up to 85 s.
    lags = np.arange(90000, min(103000, len(trace)-8000)+1)
    if not len(lags):
        raise ValueError("need a 90–103 s loop and at least 8 s of repeat after onset")
    n = np.minimum(len(trace)-lags, 85000)
    # The positive lags of this cross-correlation give the dot products
    # even where only a prefix of the template overlaps the recording.
    x = np.asarray(trace, dtype=np.float64)
    x = x - x.mean()
    template = x[:n[0]]
    dot = signal.correlate(x, template, mode="full", method="fft")[lags+len(template)-1]
    sums = np.r_[0., np.cumsum(x)]
    squares = np.r_[0., np.cumsum(x*x)]
    tail = sums[lags+n]-sums[lags]
    cov = dot - sums[n]*tail/n
    v1 = squares[n] - sums[n]**2/n
    v2 = squares[lags+n] - squares[lags] - tail**2/n
    valid = (v1 > 1e-8*n) & (v2 > 1e-8*n)
    if not valid.any():
        raise ValueError("no varying audio envelope in the repeat")
    scores = np.full(len(lags), -np.inf)
    scores[valid] = cov[valid]/np.sqrt(v1[valid]*v2[valid])
    best = np.argmax(scores)
    return int(lags[best]), float(scores[best])


def local_repeat(trace, coarse, start, width=1400, radius=240):
    """Match one short envelope near a candidate repeat, in milliseconds."""
    lo = max(90000, coarse-radius)
    hi = min(103000, coarse+radius, len(trace)-start-width)
    if hi < lo:
        return coarse, 0.
    prefix = trace[start:start+width]
    target = trace[start+lo:start+hi+width]
    prefix = prefix-prefix.mean()
    dots = signal.correlate(target, prefix, mode="valid")
    sums = np.r_[0., np.cumsum(target)]
    squares = np.r_[0., np.cumsum(target*target)]
    var = squares[width:]-squares[:-width]-(sums[width:]-sums[:-width])**2/width
    scale = var*np.dot(prefix, prefix)
    good = scale > 1e-10
    scores = np.full(len(var), -np.inf)
    if not good.any():
        return coarse, 0.
    scores[good] = dots[good]/np.sqrt(scale[good])
    i = np.argmax(scores)
    return lo+int(i), float(scores[i])


def estimate_repeat(trace):
    # The repeat can run at a slightly different speed. Use the complete
    # overlap for coarse location, then compare the start to the start.
    # Limit the influence of digital silence and MP3 padding on the score.
    x = np.asarray(trace, dtype=np.float64)
    # A long silent tail can outweigh a short repeat. Exclude it from
    # the coarse search but leave it in the recording for local checks.
    peak = x.max()
    end = np.flatnonzero(x > peak-60)[-1]+1
    x = np.maximum(x, peak-35)
    coarse, score = find_loop(x[:end])
    checks = [local_repeat(x, coarse, t) for t in (0, 1800, 3500, 5300, 6600)]
    first, confidence = checks[0]
    reliable = [lag for lag, r in checks if r >= .3]
    if len(reliable) < 3 and score < .3:
        raise ValueError("weak repeat, provide an explicit loop duration in seconds")
    loop = first if confidence >= .3 and len(reliable) >= 3 else coarse
    detail = f"overlap r={score:.3f}, opening r={confidence:.3f}"
    if len(reliable) >= 3:
        detail += f", local lag range {max(reliable)-min(reliable)} ms"
    return loop, detail


def quiet_windows(a, sections=56):
    # Estimate boundaries on a uniform grid. Neither an intentional rest
    # nor a low-level passage is proof that the device ran out of samples.
    quiet = db(power(a, FS//200)) < -20
    section = len(a)/FS/sections
    centers = (np.arange(len(quiet))+.5)/200
    near = np.abs(centers-np.rint(centers/section)*section) <= .040
    return quiet.mean(), (quiet & near).sum()/200, (quiet & ~near).sum()/200


def load(path, seconds=None, timing=False):
    raw = subprocess.check_output(["ffmpeg", "-v", "error", "-i", path, "-t", "150",
                                   "-ac", "1", "-ar", str(FS), "-f", "f32le", "-"])
    a = np.frombuffer(raw, np.float32)
    envelope = db(power(a, FS//1000))
    if not len(envelope) or envelope.max() < -100:
        raise ValueError(f"{path}: no audible signal")
    onset = int(np.argmax(envelope > envelope.max()-15))
    a = a[onset*(FS//1000):]
    if seconds is None:
        band = signal.sosfilt(signal.butter(4, 70, fs=FS, btype="high", output="sos"), a)
        try:
            loop, detail = estimate_repeat(db(power(band, FS//1000)))
        except ValueError as exc:
            raise ValueError(f"{path}: {exc}") from exc
    else:
        if not 1 <= seconds <= len(a)/FS:
            raise ValueError(f"{path}: loop duration must be between 1 s and the available audio after onset")
        loop = round(seconds*1000)
        detail = "manual duration"
    a = a[:loop*(FS//1000)]
    a = a/np.sqrt(np.mean(a*a))
    print(f"{path}: start {onset/1000:.3f} s, loop {loop/1000:.3f} s, {detail}")
    fraction, near, inside = quiet_windows(a)
    print(f"  5 ms windows more than 20 dB below loop RMS: {fraction*100:.2f}%")
    if timing:
        print(f"  DC fraction of mean square: {100*float(a.mean())**2:.2f}%")
        print(f"  Quiet time within 40 ms of estimated section boundaries: {near:.3f} s,"
              f" elsewhere: {inside:.3f} s")
        print(f"  Difference from 56 sections at T138: {len(a)/FS-56*240/138:+.3f} s")
    return a


def peaks(x, positions):
    # Strong local spectral peaks, using parabolic interpolation in log power.
    w = 2560
    ix = np.rint(positions*(len(x)-w)).astype(int)
    frames = np.lib.stride_tricks.sliding_window_view(x, w)[ix]
    spec = np.abs(fft.rfft(frames*np.hanning(w).astype('f'), 8192))
    # DOSBox Tandy captures can be unipolar. A DC peak must not set
    # the detection threshold for the pitch-bearing part of a frame.
    threshold = spec[:, int(np.ceil(80*8192/FS)):].max(1)[:, None]*.34
    i, j = np.where((spec[:, 1:-1] > spec[:, 2:]) &
                    (spec[:, 1:-1] > spec[:, :-2]) &
                    (spec[:, 1:-1] > threshold))
    j += 1
    l, m, r = [np.log(spec[i, j+k]+1e-15) for k in (-1, 0, 1)]
    f = (j+.5*(l-r)/(l-2*m+r))*FS/8192
    keep = (f >= 180) & (f < 1800)
    cuts = np.searchsorted(i[keep], np.arange(1, len(ix)))
    return np.split(f[keep], cuts)


def compare(test, ref):
    positions = np.arange(0, .998, .055*FS/len(ref))
    offsets = []
    for a, b in zip(peaks(test, positions), peaks(ref, positions)):
        if a.size and b.size:
            offsets.extend((1200*np.log2(a[:, None]/b[None, :])).ravel())
    offsets = np.asarray(offsets)
    # A range of +/- 2 semitones covers the discrepancy in the original captures.
    counts, edges = np.histogram(offsets, np.arange(-200, 202, 2))
    center = edges[np.argmax(signal.convolve(counts, [1,2,3,2,1], mode='same'))]+1
    cluster = offsets[np.abs(offsets-center) < 30]
    if not counts.any() or not len(cluster):
        raise ValueError("No matching strong peaks")
    print(f"Loop difference: {(len(test)-len(ref))/FS:+.3f} s")
    print(f"Dominant pitch offset (test minus reference): {np.median(cluster):+.1f} cents "
          f"({len(cluster)} pairs within 30 cents of the peak)")
    print("Welch band power in dB relative to each detrended spectrum:")
    print("Right columns normalize to 80 Hz and above to isolate the effect of low frequencies.")
    limits = [0, 80, 150, 300, 600, 1200, 2400, 4800, 9600, 12000]
    print("       Hz        test       ref    test 80+   ref 80+")
    spectra = [signal.welch(x, FS, nperseg=12000) for x in (test, ref)]
    for low, high in zip(limits, limits[1:]):
        levels = [db(p[(f>=low) & (f<high)].sum()/p.sum()) for f, p in spectra]
        row = f"{low:5}-{high:<5} {levels[0]:8.2f}  {levels[1]:8.2f}"
        if low >= 80:
            adjusted = [db(p[(f>=low) & (f<high)].sum()/p[f>=80].sum()) for f, p in spectra]
            row += f"  {adjusted[0]:9.2f} {adjusted[1]:9.2f}"
        print(row)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("test")
    parser.add_argument("reference")
    for which in ("test", "reference"):
        parser.add_argument(f"--{which}-loop", type=float, metavar="SECONDS",
                            help=f"override {which} loop duration measured from onset")
    parser.add_argument("--mm2-timing", action="store_true",
                        help="compare against T138 and estimate quiet time near 56 section boundaries")
    args = parser.parse_args()
    try:
        compare(load(args.test, args.test_loop, args.mm2_timing),
                load(args.reference, args.reference_loop, args.mm2_timing))
    except (ValueError, OSError, subprocess.CalledProcessError) as exc:
        parser.error(str(exc))
