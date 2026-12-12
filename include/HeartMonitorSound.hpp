#pragma once

#include <SDL.h>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

class HeartMonitorSound {
public:
    enum Mode { SILENT = 0, BEEP = 1, FLATLINE = 2 };
    enum OneShot { ONESHOT_NONE = 0, ONESHOT_CHARGE = 1, ONESHOT_SHOCK = 2 };

    static HeartMonitorSound& instance() {
        static HeartMonitorSound s;
        return s;
    }

    bool init() {
        if (device != 0) return true;

        SDL_AudioSpec want;
        SDL_zero(want);
        want.freq = 44100;
        want.format = AUDIO_S16SYS;
        want.channels = 1;
        want.samples = 1024;
        want.callback = &HeartMonitorSound::audioCallback;
        want.userdata = this;

        SDL_AudioSpec have;
        device = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
        if (device == 0) return false;
        if (have.format != AUDIO_S16SYS || have.channels != 1) {
            SDL_CloseAudioDevice(device);
            device = 0;
            return false;
        }
        sampleRate = have.freq > 0 ? have.freq : 44100;
        SDL_PauseAudioDevice(device, 0);
        return true;
    }

    void shutdown() {
        if (device != 0) {
            SDL_CloseAudioDevice(device);
            device = 0;
        }
    }

    void setMode(Mode m) { mode.store((int)m); }
    void setEnabled(bool on) { enabled.store(on); }
    void setBeepBpm(int b) {
        if (b < 20) b = 20;
        if (b > 140) b = 140;
        beepBpm.store(b);
    }
    void playCharge() { oneShotRequest.store(ONESHOT_CHARGE, std::memory_order_relaxed); }
    void playShock() { oneShotRequest.store(ONESHOT_SHOCK, std::memory_order_relaxed); }
    bool available() const { return device != 0; }

private:
    HeartMonitorSound() = default;
    ~HeartMonitorSound() { shutdown(); }
    HeartMonitorSound(const HeartMonitorSound&) = delete;
    HeartMonitorSound& operator=(const HeartMonitorSound&) = delete;

    static void SDLCALL audioCallback(void* userdata, Uint8* stream, int len) {
        static_cast<HeartMonitorSound*>(userdata)->fill(stream, len);
    }

    static double envelope(double t, double start, double duration) {
        if (t < start || t >= start + duration) return 0.0;
        const double u = t - start;
        const double fade = 0.006;
        if (u < fade) return u / fade;
        if (u > duration - fade) return (duration - u) / fade;
        return 1.0;
    }

    void fill(Uint8* stream, int len) {
        Sint16* out = reinterpret_cast<Sint16*>(stream);
        const int frames = len / (int)sizeof(Sint16);
        const int m = mode.load(std::memory_order_relaxed);
        const bool sounding = enabled.load(std::memory_order_relaxed) && m != SILENT;

        const double twoPi = 6.283185307179586;
        const double dt = 1.0 / (double)sampleRate;
        const int tempo = beepBpm.load(std::memory_order_relaxed);
        const double cycleLen = (m == BEEP) ? 60.0 / (double)tempo : 1.1;
        const double amp = 0.20;
        const double smooth = 1.0 - std::exp(-1.0 / (0.008 * (double)sampleRate));

        const int request = oneShotRequest.exchange(ONESHOT_NONE, std::memory_order_relaxed);
        if (request != ONESHOT_NONE) {
            oneShotKind = request;
            oneShotT = 0.0;
            oneShotPhase = 0.0;
        }

        for (int i = 0; i < frames; ++i) {
            gain += ((sounding ? 1.0 : 0.0) - gain) * smooth;

            if (!sounding && gain < 0.0005) {
                gain = 0.0; phase = 0.0; cycle = 0.0;
                oneShotKind = ONESHOT_NONE; oneShotT = 0.0;
                out[i] = 0;
                continue;
            }

            double env = 0.0;
            double freq = 880.0;
            if (m == BEEP) {
                env = envelope(cycle, 0.00, 0.10) + envelope(cycle, 0.22, 0.10);
                freq = 880.0;
            } else if (m == FLATLINE) {
                env = 1.0;
                freq = 990.0;
            }

            double oneShot = 0.0;
            if (oneShotKind == ONESHOT_CHARGE) {
                const double dur = 0.16;
                if (oneShotT >= dur) {
                    oneShotKind = ONESHOT_NONE;
                } else {
                    const double u = oneShotT / dur;
                    const double e = std::sin(3.141592653589793 * u);
                    oneShotPhase += twoPi * (620.0 + 980.0 * u) * dt;
                    if (oneShotPhase >= twoPi) oneShotPhase -= twoPi;
                    oneShot = std::sin(oneShotPhase) * e * 0.30;
                    oneShotT += dt;
                }
            } else if (oneShotKind == ONESHOT_SHOCK) {
                const double dur = 0.90;
                if (oneShotT >= dur) {
                    oneShotKind = ONESHOT_NONE;
                } else {
                    const double u = oneShotT;
                    if (u < 0.07) {
                        noiseState = noiseState * 1664525u + 1013904223u;
                        const double n = (double)((noiseState >> 9) & 0x7fff) / 16384.0 - 1.0;
                        oneShot += n * (1.0 - u / 0.07) * 0.38;
                    }
                    if (u < 0.30) {
                        const double e = std::exp(-u * 11.0);
                        double f = 1500.0 - 4200.0 * u;
                        if (f < 180.0) f = 180.0;
                        oneShotPhase += twoPi * f * dt;
                        if (oneShotPhase >= twoPi) oneShotPhase -= twoPi;
                        oneShot += std::sin(oneShotPhase) * e * 0.26;
                    }
                    if (u < 0.55) {
                        const double e = std::exp(-u * 6.5);
                        oneShot += std::sin(u * twoPi * 55.0) * e * 0.50;
                        oneShot += std::sin(u * twoPi * 110.0) * e * 0.16;
                    }
                    oneShotT += dt;
                }
            }

            double sample;
            if (oneShotKind != ONESHOT_NONE) {
                sample = oneShot * gain;
            } else {
                sample = env > 0.0 ? std::sin(phase) * env * gain * amp : 0.0;
            }
            if (sample > 0.95) sample = 0.95;
            if (sample < -0.95) sample = -0.95;
            out[i] = (Sint16)(sample * 32767.0);

            phase += twoPi * freq * dt;
            if (phase >= twoPi) phase -= twoPi;
            cycle += dt;
            if (cycle >= cycleLen) cycle -= cycleLen;
        }
    }

    SDL_AudioDeviceID device = 0;
    int sampleRate = 44100;
    std::atomic<int> mode{SILENT};
    std::atomic<bool> enabled{true};
    std::atomic<int> beepBpm{55};
    std::atomic<int> oneShotRequest{ONESHOT_NONE};
    int oneShotKind = ONESHOT_NONE;
    double oneShotT = 0.0;
    double oneShotPhase = 0.0;
    uint32_t noiseState = 0x9e3779b9u;
    double phase = 0.0;
    double cycle = 0.0;
    double gain = 0.0;
};
