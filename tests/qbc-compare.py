#!/usr/bin/env python3
"""Compare level-matched mm2 captures. Requires NumPy, SciPy and ffmpeg.

Supply files containing a complete loop plus at least 8 seconds of its repeat.
The loop search covers 90 to 103 seconds. No audio files are written.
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


def load(path):
    raw = subprocess.check_output(["ffmpeg", "-v", "error", "-i", path, "-t", "150",
                                   "-ac", "1", "-ar", str(FS), "-f", "f32le", "-"])
    a = np.frombuffer(raw, np.float32)
    envelope = db(power(a, FS//1000))
    if len(envelope) < 111000 or envelope.max() < -100:
        raise ValueError(f"{path}: need a complete, audible loop and repeat")
    onset = int(np.argmax(envelope > envelope.max()-15))
    a = a[onset*(FS//1000):]
    # Fixed template length and local energy normalization make candidate
    # lags comparable even with different recording lengths and levels.
    band = signal.sosfilt(signal.butter(4, 70, fs=FS, btype="high", output="sos"), a)
    trace = db(power(band, FS//1000))
    n = min(len(trace)-103000, 85000)
    if n < 8000:
        raise ValueError(f"{path}: insufficient repeat after leading silence")
    template = trace[:n]-trace[:n].mean()
    target = trace[90000:103000+n]
    def sums(x):
        c = np.r_[0., np.cumsum(x)]
        return c[n:]-c[:-n]
    energies = sums(target**2) - sums(target)**2/n
    scores = signal.correlate(target, template, mode="valid", method="fft")
    scores /= np.sqrt(np.maximum(energies, 1e-9)*np.sum(template**2))
    loop = int(90000 + np.argmax(scores))
    a = a[:loop*(FS//1000)]
    a = a/np.sqrt(np.mean(a*a))
    print(f"{path}: start {onset/1000:.3f} s, loop {loop/1000:.3f} s, "
          f"repeat correlation {scores.max():.3f}")
    print(f"  5 ms windows more than 20 dB below loop RMS: "
          f"{np.mean(db(power(a, FS//200)) < -20)*100:.2f}%")
    return a


def peaks(x, positions):
    # Strong local spectral peaks, using parabolic interpolation in log power.
    w = 2560
    ix = np.rint(positions*(len(x)-w)).astype(int)
    frames = np.lib.stride_tricks.sliding_window_view(x, w)[ix]
    spec = np.abs(fft.rfft(frames*np.hanning(w).astype('f'), 8192))
    i, j = np.where((spec[:, 1:-1] > spec[:, 2:]) &
                    (spec[:, 1:-1] > spec[:, :-2]) &
                    (spec[:, 1:-1] > spec.max(1)[:, None]*.34))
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
    if not len(cluster):
        raise ValueError("No matching strong peaks")
    print(f"Loop difference: {(len(test)-len(ref))/FS:+.3f} s")
    print(f"Dominant pitch offset (test minus reference): {np.median(cluster):+.1f} cents "
          f"({len(cluster)} pairs within 30 cents of the peak)")
    print("Band power as dB relative to each recording's own loop power:")
    limits = [0, 80, 150, 300, 600, 1200, 2400, 4800, 9600, 12000]
    print("       Hz        test       ref")
    spectra = [signal.welch(x, FS, nperseg=12000) for x in (test, ref)]
    for low, high in zip(limits, limits[1:]):
        levels = [db(p[(f>=low) & (f<high)].sum()/p.sum()) for f, p in spectra]
        print(f"{low:5}-{high:<5} {levels[0]:8.2f}  {levels[1]:8.2f}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("test")
    parser.add_argument("reference")
    args = parser.parse_args()
    compare(load(args.test), load(args.reference))
