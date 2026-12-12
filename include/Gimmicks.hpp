#pragma once

#include <cmath>
#include <cstdio>
#include <string>
#include <algorithm>
#include "EasterEgg.hpp"
#include "HeartMonitorSound.hpp"

class ECGEgg : public EasterEgg {
public:
    enum Mode { NORMAL, FLATLINE, IRREGULAR, STROKE_ALERT };
private:
    Mode mode;
    const char* caption = nullptr;
    ImVec4 captionColor = ImVec4(0.0f, 0.65f, 0.45f, 1.0f);
    double scroll = 0.0;
    double lastTime = -1.0;
    float rateScale = 1.0f;
    bool failing = false;
    double failBeginScroll = 0.0;
    double failStartBeat = 0.0;
    float failBeats = 3.5f;
    bool recovering = false;
    double recoverBeginScroll = 0.0;
    double recoverStartBeat = 0.0;
    float recoverBeats = 3.5f;
    float lastWidth = 0.0f;

    static float gauss(float t, float center, float width) {
        const float d = (t - center) / width;
        return std::exp(-0.5f * d * d);
    }
    static float hash01(double n) {
        const double s = std::sin(n * 127.1) * 43758.5453;
        return (float)(s - std::floor(s));
    }

    static float beatShape(float t) {
        float v = 0.0f;
        v -=  7.0f * gauss(t, 0.160f, 0.030f);
        v +=  5.0f * gauss(t, 0.285f, 0.009f);
        v -= 52.0f * gauss(t, 0.315f, 0.011f);
        v += 19.0f * gauss(t, 0.350f, 0.012f);
        v -= 15.0f * gauss(t, 0.520f, 0.050f);
        return v;
    }
public:
    explicit ECGEgg(Mode m = NORMAL) : mode(m) {}

    void setCaption(const char* text, ImVec4 color) {
        caption = text;
        captionColor = color;
    }

    void setRateScale(float s) { rateScale = (s > 0.1f && s < 5.0f) ? s : 1.0f; }

    void beginFailure() {
        if (!failing) {
            failing = true;
            recovering = false;
            failBeginScroll = scroll;
            const float w = lastWidth > 50.0f ? lastWidth : 600.0f;
            failStartBeat = scroll + (double)(w / 150.0f);
        }
    }
    void endFailure() { failing = false; }

    void beginRecovery() {
        if (!recovering) {
            recovering = true;
            failing = false;
            recoverBeginScroll = scroll;
            const float w = lastWidth > 50.0f ? lastWidth : 600.0f;
            recoverStartBeat = scroll + (double)(w / 150.0f);
        }
    }
    void endRecovery() { recovering = false; }
    bool isRecoveryDone() const {
        return recovering && scroll >= recoverStartBeat + (double)recoverBeats;
    }
    bool isRecovering() const { return recovering && !isRecoveryDone(); }
    double recoveryProgress() const {
        if (!recovering) return 1.0;
        const double total = (recoverStartBeat - recoverBeginScroll) + (double)recoverBeats;
        if (total <= 0.0) return 1.0;
        const double p = (scroll - recoverBeginScroll) / total;
        if (p <= 0.0) return 0.0;
        return p > 1.0 ? 1.0 : p;
    }
    bool isFlatlineDone() const {
        return failing && scroll >= failStartBeat + (double)failBeats;
    }
    double failureProgress() const {
        if (!failing) return 0.0;
        const double total = (failStartBeat - failBeginScroll) + (double)failBeats;
        if (total <= 0.0) return 1.0;
        const double p = (scroll - failBeginScroll) / total;
        if (p <= 0.0) return 0.0;
        return p > 1.0 ? 1.0 : p;
    }

    int soundMode() const override {
        if (mode == FLATLINE) return SOUND_FLATLINE;
        if (mode == IRREGULAR || mode == STROKE_ALERT) return SOUND_BEEP;
        return SOUND_SILENT;
    }

    void renderUI(SDL_Renderer*) override {
        ImGui::TextColored(ImVec4(0.05f, 0.65f, 0.72f, 1), "MONITOR EKG - SIMULASI EDUKASI");
        ImVec2 p = ImGui::GetCursorScreenPos();
        ImVec2 avail = ImGui::GetContentRegionAvail();
        float w = avail.x > 100 ? avail.x : 500.0f;
        const float h = 115.0f;
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), IM_COL32(8, 28, 38, 255), 6.0f);
        for (int x = 0; x < (int)w; x += 20)
            dl->AddLine(ImVec2(p.x + x, p.y), ImVec2(p.x + x, p.y + h), IM_COL32(24, 65, 72, 150));
        for (int y = 0; y < (int)h; y += 20)
            dl->AddLine(ImVec2(p.x, p.y + y), ImVec2(p.x + w, p.y + y), IM_COL32(24, 65, 72, 150));

        const float mid = p.y + h * 0.53f;
        const double now = ImGui::GetTime();
        const float pxPerBeat = 150.0f;
        const double baseBeatsPerSec = (mode == IRREGULAR) ? 1.9 : 1.25;
        const double beatsPerSec = baseBeatsPerSec * (double)rateScale;

        if (lastTime < 0.0) lastTime = now;
        double dt = now - lastTime;
        lastTime = now;
        if (dt < 0.0 || dt > 0.25) dt = 1.0 / 60.0;
        scroll += dt * beatsPerSec;
        lastWidth = w;
        const float wander = (mode == IRREGULAR) ? 2.5f : 0.8f;

        ImVec2 prev(p.x, mid);
        for (int x = 1; x <= (int)w; ++x) {
            float y = mid;
            float env = 1.0f;
            if (mode != FLATLINE) {
                const double world = (double)x / pxPerBeat + scroll;
                const double beat = std::floor(world);
                float t = (float)(world - beat);
                float amp = 1.0f;

                if (mode == IRREGULAR) {
                    t = std::pow(t, 0.70f + 0.60f * hash01(beat + 17.0));
                    amp = 0.55f + 0.75f * hash01(beat + 41.0);
                } else {
                    amp = 0.96f + 0.08f * hash01(beat + 3.0);
                }

                if (failing) {
                    const double rel = (beat - failStartBeat) / (double)failBeats;
                    if (rel >= 1.0) {
                        env = 0.0f;
                    } else if (rel > 0.0) {
                        const float f = 1.0f - (float)rel;
                        env = f * f * (3.0f - 2.0f * f);
                    }
                } else if (recovering) {
                    const double rel = (beat - recoverStartBeat) / (double)recoverBeats;
                    if (rel <= 0.0) {
                        env = 0.0f;
                    } else if (rel < 1.0) {
                        const float f = (float)rel;
                        env = f * f * (3.0f - 2.0f * f);
                    }
                }

                y += beatShape(t) * amp * env;
                y += std::sin((float)now * 1.7f + (float)x * 0.012f) * wander * env;
            }
            ImVec2 cur(p.x + (float)x, y);
            dl->AddLine(prev, cur, IM_COL32(40, 245, 190, 255), 2.0f);
            prev = cur;
        }
        ImGui::Dummy(ImVec2(w, h));
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + w);
        if (caption != nullptr) {
            ImGui::TextColored(captionColor, "%s", caption);
        } else if (mode == FLATLINE) {
            ImGui::TextColored(ImVec4(0.9f, 0.2f, 0.2f, 1), "SIMULASI: cardiac arrest - garis monitor dibuat datar.");
        } else if (mode == IRREGULAR) {
            ImGui::TextColored(ImVec4(0.85f, 0.35f, 0.12f, 1), "SIMULASI: heart attack - pola EKG ilustratif tidak teratur.");
        } else if (mode == STROKE_ALERT) {
            ImGui::TextColored(ImVec4(0.8f, 0.25f, 0.12f, 1), "PERINGATAN STROKE: kenali FAST - Face, Arm, Speech, Time. Segera cari bantuan darurat.");
        } else {
            ImGui::TextColored(ImVec4(0.0f, 0.65f, 0.45f, 1), "Detak divisualisasikan secara animasi (bukan alat medis).");
        }
        ImGui::TextDisabled("Visualisasi ini hanya untuk pembelajaran, bukan alat diagnosis atau interpretasi EKG.");
        ImGui::PopTextWrapPos();
    }
};

static void drawXrayFigure(ImDrawList* dl, ImVec2 p, ImVec2 size, bool emergency) {
    const ImU32 bg = emergency ? IM_COL32(52, 8, 12, 255) : IM_COL32(8, 25, 45, 255);
    const ImU32 bone = emergency ? IM_COL32(255, 84, 84, 245) : IM_COL32(190, 235, 245, 230);
    dl->AddRectFilled(p, ImVec2(p.x + size.x, p.y + size.y), bg, 8.0f);

    const float s = std::min(size.x / 260.0f, size.y / 220.0f);
    const float ox = p.x + (size.x - 260.0f * s) * 0.5f;
    const float oy = p.y + (size.y - 220.0f * s) * 0.5f;
    auto X = [&](float v) { return ox + v * s; };
    auto Y = [&](float v) { return oy + v * s; };
    auto pt = [&](float x, float y) { return ImVec2(X(x), Y(y)); };
    const float t = std::max(1.5f, 3.0f * s);

    dl->AddCircle(pt(130, 38), 22.0f * s, bone, 32, t);
    dl->AddLine(pt(130, 61), pt(130, 145), bone, t);
    dl->AddLine(pt(75, 82), pt(185, 82), bone, t);
    dl->AddLine(pt(75, 82), pt(55, 145), bone, t);
    dl->AddLine(pt(185, 82), pt(205, 145), bone, t);
    for (int i = 0; i < 6; ++i) {
        const float yy = 75.0f + i * 11.0f;
        dl->AddBezierCubic(pt(130, yy), pt(95, yy - 8), pt(95, yy + 8), pt(130, yy + 7), bone, t);
        dl->AddBezierCubic(pt(130, yy), pt(165, yy - 8), pt(165, yy + 8), pt(130, yy + 7), bone, t);
    }
    dl->AddLine(pt(130, 145), pt(95, 205), bone, t);
    dl->AddLine(pt(130, 145), pt(165, 205), bone, t);

    const ImU32 heartFill = emergency ? IM_COL32(255, 45, 45, 235)
                                      : IM_COL32(232, 120, 145, 210);
    const ImU32 heartLine = emergency ? IM_COL32(255, 130, 130, 245)
                                      : IM_COL32(255, 205, 215, 235);
    ImVec2 heart[40];
    const float hcX = 136.0f, hcY = 109.0f, hs = 0.95f;
    for (int i = 0; i < 40; ++i) {
        const float a = (float)i / 40.0f * 6.2831853f;
        const float hx = 16.0f * std::pow(std::sin(a), 3.0f);
        const float hy = 13.0f * std::cos(a) - 5.0f * std::cos(2.0f * a)
                       - 2.0f * std::cos(3.0f * a) - std::cos(4.0f * a);
        heart[i] = pt(hcX + hx * hs, hcY - hy * hs);
    }
    dl->AddConcavePolyFilled(heart, 40, heartFill);
    dl->AddPolyline(heart, 40, heartLine, ImDrawFlags_Closed, std::max(1.0f, 1.6f * s));
}

static void xrayHeartCircle(ImVec2 p, ImVec2 size, ImVec2& center, float& radius) {
    const float s = std::min(size.x / 260.0f, size.y / 220.0f);
    const float ox = p.x + (size.x - 260.0f * s) * 0.5f;
    const float oy = p.y + (size.y - 220.0f * s) * 0.5f;
    center = ImVec2(ox + 136.0f * s, oy + 110.0f * s);
    radius = 20.0f * s;
}

class HeartFailureSimEgg : public EasterEgg {
    ECGEgg stable{ECGEgg::NORMAL};
    bool threatened = false;
    double casStart = -1.0;
    float cas = 0.0f;
    bool casReadyPlayed = false;
    float casDenied = 0.0f;
    float shockFlash = 0.0f;

    void updateCas() {
        const float dt = ImGui::GetIO().DeltaTime;
        if (casDenied > 0.0f) casDenied = casDenied > dt ? casDenied - dt : 0.0f;
        if (!threatened) {
            cas = 0.0f;
            casStart = -1.0;
            casReadyPlayed = false;
            return;
        }
        if (!stable.isFlatlineDone()) {
            cas = 0.0f;
            casStart = -1.0;
            return;
        }
        const double now = ImGui::GetTime();
        if (casStart < 0.0) casStart = now;
        float v = (float)((now - casStart) / 5.0);
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        cas = v;
        if (cas >= 0.9999f && !casReadyPlayed) {
            casReadyPlayed = true;
            HeartMonitorSound::instance().playCharge();
        }
    }

public:
    void onActivate() override {
        threatened = false;
        cas = 0.0f;
        casStart = -1.0;
        casReadyPlayed = false;
        casDenied = 0.0f;
        shockFlash = 0.0f;
        stable.endFailure();
        stable.endRecovery();
    }
    void setThreatened(bool on) {
        if (on == threatened) return;
        threatened = on;
        cas = 0.0f;
        casStart = -1.0;
        casReadyPlayed = false;
        casDenied = 0.0f;
        if (on) stable.beginFailure();
        else stable.beginRecovery();
    }
    bool isThreatened() const { return threatened; }
    bool isFlatline() const { return threatened && stable.isFlatlineDone(); }
    int casPercent() const { return (int)std::lround(cas * 100.0f); }
    int stabilityPercent() const {
        return (int)std::lround(stability() * 100.0);
    }
    double stability() const {
        if (threatened) {
            const double p = 1.0 - stable.failureProgress();
            return p < 0.0 ? 0.0 : p;
        }
        return stable.recoveryProgress();
    }

    bool clickHeart() {
        updateCas();
        if (!threatened || !stable.isFlatlineDone()) {
            casDenied = 0.9f;
            return false;
        }
        if (cas < 0.9999f) {
            casDenied = 0.9f;
            return false;
        }
        HeartMonitorSound::instance().playShock();
        shockFlash = 0.45f;
        setThreatened(false);
        return true;
    }

    int bpm() const {
        if (threatened) {
            if (stable.isFlatlineDone()) return 0;
            const int v = (int)std::lround(76.0 * (1.0 - stable.failureProgress()));
            return v > 0 ? v : 0;
        }
        const double t = ImGui::GetTime();
        const double v = 76.0
                       + 3.4 * std::sin(t * 0.55)
                       + 1.7 * std::sin(t * 1.37 + 1.1)
                       + 0.8 * std::sin(t * 2.71 + 2.3);
        const int normal = (int)std::lround(v);
        const double p = stable.recoveryProgress();
        const int out = (int)std::lround((double)normal * p);
        return out > 0 ? out : 0;
    }

    int soundMode() const override {
        if (!threatened) return SOUND_BEEP;
        return stable.isFlatlineDone() ? SOUND_FLATLINE : SOUND_BEEP;
    }

    void renderUI(SDL_Renderer* renderer) override {
        const float dt = ImGui::GetIO().DeltaTime;
        if (shockFlash > 0.0f) {
            shockFlash = shockFlash > dt ? shockFlash - dt : 0.0f;
        }
        updateCas();
        const int rate = bpm();
        ImGui::TextColored(threatened ? ImVec4(0.85f, 0.15f, 0.15f, 1)
                                      : ImVec4(0.02f, 0.48f, 0.55f, 1),
                           "Detak jantung: %d BPM", rate);

        if (ImGui::BeginTable("hf_sim_layout", 2,
                ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings)) {
            ImGui::TableSetupColumn("Monitor EKG", ImGuiTableColumnFlags_WidthStretch, 1.9f);
            ImGui::TableSetupColumn("Rontgen", ImGuiTableColumnFlags_WidthStretch, 1.0f);
            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            const ImVec2 monPos = ImGui::GetCursorScreenPos();
            const ImVec2 monAvail = ImGui::GetContentRegionAvail();
            if (threatened) {
                const bool flat = stable.isFlatlineDone();
                stable.setRateScale(1.0f);
                stable.setCaption(flat
                        ? "KONDISI MENGANCAM: flatline - henti jantung."
                        : "KONDISI MENGANCAM: detak melemah menuju flatline...",
                    ImVec4(0.85f, 0.15f, 0.15f, 1.0f));
                stable.renderUI(renderer);
            } else if (stable.isRecovering()) {
                stable.setRateScale(1.0f);
                stable.setCaption("KONDISI MEMULIHKAN: detak kembali menguat...",
                                  ImVec4(0.02f, 0.55f, 0.45f, 1.0f));
                stable.renderUI(renderer);
            } else {
                stable.setRateScale((float)rate / 75.0f);
                stable.setCaption("KONDISI STABIL: EKG normal.",
                                  ImVec4(0.02f, 0.55f, 0.45f, 1.0f));
                stable.renderUI(renderer);
            }

            if (shockFlash > 0.0f) {
                const float a = shockFlash / 0.45f;
                ImGui::GetWindowDrawList()->AddRectFilled(
                    monPos, ImVec2(monPos.x + monAvail.x, monPos.y + 115.0f),
                    IM_COL32(205, 235, 255, (int)(150.0f * a)), 6.0f);
            }

            {
                const double st = stability();
                char stBuf[16], casBuf[16];
                std::snprintf(stBuf, sizeof(stBuf), "%.0f%%", st * 100.0);
                std::snprintf(casBuf, sizeof(casBuf), "%.0f%%", cas * 100.0f);
                ImGui::Dummy(ImVec2(0.0f, 2.0f));
                if (ImGui::BeginTable("hf_bars", 2,
                        ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoSavedSettings)) {
                    ImGui::TableNextColumn();
                    ImGui::TextColored(ImVec4(0.02f, 0.50f, 0.45f, 1), "KESTABILAN PASIEN");
                    float w1 = ImGui::GetContentRegionAvail().x;
                    ImGui::PushStyleColor(ImGuiCol_PlotHistogram,
                        st >= 0.999 ? ImVec4(0.10f, 0.65f, 0.40f, 1)
                                    : ImVec4(0.85f, 0.55f, 0.10f, 1));
                    ImGui::ProgressBar((float)st, ImVec2(w1, 12.0f), stBuf);
                    ImGui::PopStyleColor();

                    ImGui::TableNextColumn();
                    ImGui::TextColored(ImVec4(0.85f, 0.15f, 0.15f, 1), "CAS DEFIBRILATOR");
                    float w2 = ImGui::GetContentRegionAvail().x;
                    ImGui::PushStyleColor(ImGuiCol_PlotHistogram,
                        cas >= 0.999f ? ImVec4(0.95f, 0.75f, 0.10f, 1)
                                      : ImVec4(0.85f, 0.20f, 0.20f, 1));
                    ImGui::ProgressBar(cas, ImVec2(w2, 12.0f), casBuf);
                    ImGui::PopStyleColor();
                    ImGui::EndTable();
                }

                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x);
                if (threatened) {
                    if (!stable.isFlatlineDone())
                        ImGui::TextDisabled("Tunggu garis lurus dulu...");
                    else if (cas < 0.999f)
                        ImGui::TextColored(ImVec4(0.72f, 0.45f, 0.0f, 1),
                            "Cas belum penuh (%d%%) - tunggu sampai 100%%.", casPercent());
                    else
                        ImGui::TextColored(ImVec4(0.85f, 0.20f, 0.10f, 1),
                            "Cas penuh! Klik jantung pasien untuk kejut dan bangunkan.");
                    if (casDenied > 0.0f)
                        ImGui::TextColored(ImVec4(0.9f, 0.15f, 0.15f, 1),
                            "Belum bisa: cas harus 100%% dan garis sudah lurus.");
                } else if (stable.isRecovering()) {
                    ImGui::TextDisabled("Pasien sedang bangun, kestabilan naik...");
                } else {
                    ImGui::TextDisabled("Pasien stabil.");
                }
                ImGui::PopTextWrapPos();
            }

            ImGui::TableSetColumnIndex(1);
            ImGui::TextColored(threatened ? ImVec4(0.85f, 0.15f, 0.15f, 1)
                                          : ImVec4(0.05f, 0.65f, 0.72f, 1),
                               "RONTGEN DADA");
            ImVec2 avail = ImGui::GetContentRegionAvail();
            float xw = avail.x > 100.0f ? avail.x : 100.0f;
            if (xw > 320.0f) xw = 320.0f;
            float xh = xw * 0.80f;
            if (xh > 195.0f) xh = 195.0f;
            ImVec2 xp = ImGui::GetCursorScreenPos();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            drawXrayFigure(dl, xp, ImVec2(xw, xh), threatened);
            ImGui::Dummy(ImVec2(xw, xh));
            const ImVec2 afterImage = ImGui::GetCursorScreenPos();

            ImVec2 hc;
            float hr = 0.0f;
            xrayHeartCircle(xp, ImVec2(xw, xh), hc, hr);
            if (threatened && stable.isFlatlineDone()) {
                const bool ready = cas >= 0.999f;
                const float pulse = 0.5f + 0.5f * std::sin((float)ImGui::GetTime() * 5.0f);
                if (ready)
                    dl->AddCircle(hc, hr * (1.45f + 0.20f * pulse),
                                  IM_COL32(255, 226, 90, (int)(110.0f + 110.0f * pulse)),
                                  28, 2.0f);
                else
                    dl->AddCircle(hc, hr * 1.35f, IM_COL32(235, 175, 70, 200), 24, 2.0f);
                ImGui::SetCursorScreenPos(ImVec2(hc.x - hr * 1.7f, hc.y - hr * 1.7f));
                if (ImGui::InvisibleButton("hf_heart_click", ImVec2(hr * 3.4f, hr * 3.4f)))
                    clickHeart();
                if (ImGui::IsItemHovered()) {
                    if (ready)
                        ImGui::SetTooltip("Klik untuk kejut dan bangunkan pasien.");
                    else
                        ImGui::SetTooltip("Cas belum penuh (%d%%). Tunggu sampai 100%%.", casPercent());
                }
                ImGui::SetCursorScreenPos(afterImage);
            }

            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + xw);
            if (threatened)
                ImGui::TextColored(ImVec4(0.85f, 0.15f, 0.15f, 1),
                                   "GAGAL JANTUNG: gambaran rontgen berubah merah (ilustrasi).");
            else
                ImGui::TextDisabled("Gambaran rontgen normal (ilustrasi).");
            ImGui::PopTextWrapPos();
            ImGui::EndTable();
        }
    }
};

class XRayEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer*) override {
        ImGui::TextColored(ImVec4(0.05f, 0.65f, 0.72f, 1), "X-RAY VIEWER - ILUSTRASI EDUKASI");
        ImVec2 p = ImGui::GetCursorScreenPos();
        ImVec2 size(260, 220);
        drawXrayFigure(ImGui::GetWindowDrawList(), p, size, false);
        ImGui::Dummy(size);
        ImGui::TextDisabled("Gambar konseptual, bukan hasil radiologi pasien.");
    }
};

class EmergencyInfoEgg : public EasterEgg {
    std::string heading, detail, symptoms, action;
    bool urgent;

public:
    EmergencyInfoEgg(const std::string& h, const std::string& d,
                     const std::string& s = std::string(), const std::string& a = std::string(),
                     bool isUrgent = false)
        : heading(h), detail(d), symptoms(s), action(a), urgent(isUrgent) {}

    void renderUI(SDL_Renderer*) override {
        const ImVec4 accent = urgent ? ImVec4(0.82f, 0.22f, 0.20f, 1.0f)
                                     : ImVec4(0.04f, 0.55f, 0.60f, 1.0f);
        ImGui::TextColored(ImVec4(0.05f, 0.65f, 0.72f, 1), "INFORMASI MEDIS");
        ImGui::SameLine();
        ImGui::TextDisabled("| %s", urgent ? "kenali tanda bahaya" : "edukasi kesehatan");
        ImGui::PushStyleColor(ImGuiCol_Text, accent);
        ImGui::TextWrapped("%s", heading.c_str());
        ImGui::PopStyleColor();
        ImGui::Separator();

        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x);
        ImGui::TextWrapped("%s", detail.c_str());
        if (!symptoms.empty()) {
            ImGui::Spacing();
            ImGui::TextColored(accent, "Gejala umum");
            ImGui::TextWrapped("%s", symptoms.c_str());
        }
        if (!action.empty()) {
            ImGui::Spacing();
            ImGui::TextColored(accent, urgent ? "Pertolongan pertama" : "Penanganan awal");
            ImGui::TextWrapped("%s", action.c_str());
        }
        ImGui::Spacing();
        ImGui::TextDisabled("Informasi ini untuk pembelajaran, bukan pengganti pemeriksaan tenaga medis.");
        ImGui::PopTextWrapPos();
    }
};
