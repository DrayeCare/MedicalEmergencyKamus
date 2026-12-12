#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cstring>
#include <algorithm>
#include <vector>
#include <SDL.h>
#include "../libs/imgui/imgui.h"
#include "../libs/imgui/imgui_impl_sdl2.h"
#include "../libs/imgui/imgui_impl_sdlrenderer2.h"
#include "../include/HashMap.hpp"
#include "../include/Gimmicks.hpp"
#include "../include/HeartMonitorSound.hpp"

struct WordPair
{
    const char *en;
    const char *id;
};
static const WordPair WORDS[] = {
    {"insomnia", "insomnia"}, {"amnesia", "amnesia"}, {"vertigo", "vertigo"}, {"cardiac arrest", "henti jantung"}, {"placebo", "plasebo"}, {"migraine", "migrain"}, {"fracture", "patah tulang"}, {"hemorrhage", "perdarahan"}, {"hypertension", "hipertensi"}, {"hypotension", "hipotensi"}, {"dehydration", "dehidrasi"}, {"seizure", "kejang"}, {"stroke", "stroke"}, {"asthma", "asma"}, {"anemia", "anemia"}, {"infection", "infeksi"}, {"fever", "demam"}, {"fainting", "pingsan"}, {"heart attack", "serangan jantung"}, {"x-ray", "rontgen"}, {"nausea", "mual"}, {"burn", "luka bakar"}, {"heart failure progression", "simulasi gagal jantung"}};

static void applyMedicalStyle()
{
    ImGui::StyleColorsLight();
    ImGuiStyle &s = ImGui::GetStyle();
    s.WindowRounding = 10;
    s.FrameRounding = 6;
    s.GrabRounding = 6;
    s.WindowPadding = ImVec2(18, 16);
    s.FramePadding = ImVec2(9, 6);
    s.Colors[ImGuiCol_WindowBg] = ImVec4(0.96f, 0.99f, 1.00f, 1.0f);
    s.Colors[ImGuiCol_Header] = ImVec4(0.70f, 0.91f, 0.94f, 1.0f);
    s.Colors[ImGuiCol_Button] = ImVec4(0.12f, 0.67f, 0.73f, 1.0f);
    s.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.08f, 0.57f, 0.65f, 1.0f);
    s.Colors[ImGuiCol_ButtonActive] = ImVec4(0.04f, 0.45f, 0.54f, 1.0f);
    s.Colors[ImGuiCol_FrameBg] = ImVec4(0.88f, 0.95f, 0.97f, 1.0f);
    s.Colors[ImGuiCol_CheckMark] = ImVec4(0.02f, 0.55f, 0.62f, 1.0f);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0)
    {
        std::cerr << "SDL_Init gagal: " << SDL_GetError() << std::endl;
        return 1;
    }
    SDL_InitSubSystem(SDL_INIT_AUDIO);
    SDL_Window *window = SDL_CreateWindow("Medical Emergency - Kamus Medis", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, 1050, 760, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window)
    {
        std::cerr << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::cerr << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    applyMedicalStyle();
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    HeartMonitorSound &heartMonitor = HeartMonitorSound::instance();
    heartMonitor.init();

    std::vector<EasterEgg *> eggPool;
    auto newEgg = [&eggPool](EasterEgg *egg)
    {
        eggPool.push_back(egg);
        return egg;
    };
    auto newInfo = [&newEgg](const char *h, const char *d, const char *s, const char *a,
                             bool urgent = false)
    {
        return newEgg(new EmergencyInfoEgg(h, d, s, a, urgent));
    };

    EasterEgg *cardiacArrestECG = newEgg(new ECGEgg(ECGEgg::FLATLINE));
    EasterEgg *heartAttackECG = newEgg(new ECGEgg(ECGEgg::IRREGULAR));
    EasterEgg *strokeAlert = newEgg(new ECGEgg(ECGEgg::STROKE_ALERT));
    EasterEgg *xray = newEgg(new XRayEgg());
    HeartFailureSimEgg *heartFailureSim = new HeartFailureSimEgg();
    eggPool.push_back(heartFailureSim);

    EasterEgg *insomniaInfo = newInfo("INSOMNIA",
                                      "Gangguan tidur yang membuat seseorang sulit memulai tidur, sering terbangun, atau tidak merasa segar setelah tidur.",
                                      "Sulit tidur lebih dari 30 menit, terbangun pada malam hari, mudah lelah, sulit fokus, dan mudah tersinggung.",
                                      "Jaga jadwal tidur teratur, hindari kafein dan layar sebelum tidur, serta ciptakan kamar yang gelap dan tenang. Konsultasi bila berlangsung berminggu-minggu atau mengganggu aktivitas.");
    EasterEgg *amnesiaInfo = newInfo("AMNESIA",
                                     "Gangguan kemampuan mengingat informasi atau pengalaman. Bisa sementara atau menetap, tergantung penyebabnya.",
                                     "Lupa kejadian baru atau lama, bingung dengan waktu dan tempat, serta sulit mengenali orang atau benda.",
                                     "Amnesia mendadak, terutama bila disertai bicara pelo, kelemahan satu sisi tubuh, atau cedera kepala, adalah keadaan darurat. Segera bawa ke fasilitas kesehatan.");
    EasterEgg *vertigoInfo = newInfo("VERTIGO",
                                     "Rasa berputar atau lingkungan seolah bergerak, umumnya berasal dari gangguan keseimbangan telinga dalam atau saraf.",
                                     "Pusing berputar, mual, keringat dingin, mata bergerak tak terkendali, dan sulit berdiri dengan stabil.",
                                     "Duduk atau berbaring di tempat aman dan hindari mengemudi. Segera periksa bila disertai bicara pelo, kelemahan anggota gerak, nyeri dada, atau nyeri kepala hebat.");
    EasterEgg *placeboInfo = newInfo("PLACEBO",
                                     "Zat atau tindakan tanpa kandungan terapi spesifik yang dapat menimbulkan efek karena harapan, sugesti, dan konteks pengobatan.",
                                     "Tidak ada gejala khusus; efek yang dirasakan berbeda-beda dan tidak berasal dari zat aktif.",
                                     "Placebo tidak menggantikan pengobatan penyakit serius. Diskusikan dengan tenaga kesehatan bila sedang mengikuti penelitian atau menjalani terapi.");
    EasterEgg *migraineInfo = newInfo("MIGRAIN",
                                      "Nyeri kepala berulang yang biasanya berdenyut di satu sisi dan dapat disertai kepekaan terhadap cahaya atau suara.",
                                      "Nyeri kepala sedang sampai berat, mual, muntah, silau, peka terhadap suara, kadang melihat kilatan cahaya sebelum nyeri.",
                                      "Istirahat di ruang gelap dan tenang. Segera periksa bila nyeri kepala terasa berbeda atau sangat hebat mendadak, disertai demam dan kaku leher, kelemahan, atau gangguan kesadaran.");
    EasterEgg *fractureInfo = newInfo("FRAKTUR (PATAH TULANG)",
                                      "Patah atau retak tulang akibat benturan, jatuh, atau tekanan berulang. Pemeriksaan rontgen sering diperlukan untuk memastikan.",
                                      "Nyeri hebat, bengkak, kemerahan, sulit menggerakkan bagian tubuh yang cedera, kadang bentuk anggota tubuh berubah.",
                                      "Jangan memaksa menggerakkan atau memperbaiki posisi tulang. Imobilisasi area yang cedera, kompres dingin, lalu segera cari bantuan medis.",
                                      true);
    EasterEgg *hemorrhageInfo = newInfo("PERDARAHAN (HEMORRHAGE)",
                                        "Keluarnya darah dari pembuluh darah akibat cedera atau kondisi medis tertentu.",
                                        "Darah keluar terus-menerus, memar luas, pucat, lemas, keringat dingin, denyut nadi cepat, atau penurunan kesadaran pada perdarahan berat.",
                                        "Tekan luka dengan kain atau kasa bersih dan tinggikan area bila memungkinkan. Perdarahan hebat atau disertai tanda syok memerlukan bantuan darurat segera.",
                                        true);
    EasterEgg *hypertensionInfo = newInfo("HIPERTENSI",
                                          "Tekanan darah tinggi yang menetap di atas batas normal dan meningkatkan risiko penyakit jantung, stroke, serta gangguan ginjal.",
                                          "Sering tanpa gejala; sebagian orang merasa pusing, tegang leher, atau nyeri kepala. Hipertensi umumnya ditemukan saat pengukuran tekanan darah.",
                                          "Batasi garam, rutin bergerak, jaga berat badan, dan minum obat sesuai anjuran dokter. Nyeri dada, sesak, kelemahan satu sisi, atau nyeri kepala hebat perlu pertolongan segera.");
    EasterEgg *hypotensionInfo = newInfo("HIPOTENSI",
                                         "Tekanan darah lebih rendah dari normal sehingga aliran darah ke organ tubuh bisa berkurang.",
                                         "Pusing, lemas, pusing saat berdiri, penglihatan kabur, keringat dingin, atau pingsan.",
                                         "Berbaring dan angkat kaki bila merasa akan pingsan. Bila disertai nyeri dada, sesak, perdarahan, atau penurunan kesadaran, segera cari bantuan darurat.");
    EasterEgg *dehydrationInfo = newInfo("DEHIDRASI",
                                         "Kekurangan cairan tubuh akibat kurang minum, muntah, diare, demam, atau aktivitas berat.",
                                         "Haus, mulut kering, urine sedikit dan gelap, lemas, pusing, serta kulit tidak elastis. Pada anak bisa tampak lesu dan mata cekung.",
                                         "Minum cairan sedikit-sedikit tetapi sering. Dehidrasi berat dengan kebingungan, tidak buang air kecil, atau lemas ekstrem memerlukan cairan medis segera.");
    EasterEgg *seizureInfo = newInfo("KEJANG (SEIZURE)",
                                     "Kejang akibat aktivitas listrik otak yang abnormal dan mendadak.",
                                     "Tubuh kaku atau bergetar, kehilangan kesadaran, mata melirik, menggigit lidah, atau bingung setelah kejang.",
                                     "Jauhkan benda berbahaya, jangan memasukkan apa pun ke mulut, dan miringkan tubuh untuk menjaga jalan napas. Kejang lebih dari 5 menit, berulang, atau disertai cedera dan sulit bernapas adalah darurat.",
                                     true);
    EasterEgg *asthmaInfo = newInfo("ASMA",
                                    "Penyakit peradangan saluran napas yang membuat saluran napas menyempit dan sulit bernapas.",
                                    "Sesak, mengi, batuk terutama malam hari, dada terasa sempit, serta sulit berbicara atau beraktivitas saat serangan berat.",
                                    "Gunakan obat pelega sesuai rencana dokter dan duduk tegak. Bila bibir kebiruan, sangat sulit bernapas, atau obat tidak membantu, segera cari bantuan darurat.",
                                    true);
    EasterEgg *anemiaInfo = newInfo("ANEMIA",
                                    "Kondisi kadar hemoglobin atau sel darah merah di bawah normal sehingga pasokan oksigen ke jaringan berkurang.",
                                    "Mudah lelah, pucat, pusing, berdebar, sesak saat aktivitas, dan sulit fokus.",
                                    "Pemeriksaan darah diperlukan untuk menentukan penyebab. Anemia berat, nyeri dada, sesak saat istirahat, atau perdarahan aktif perlu penanganan segera.");
    EasterEgg *infectionInfo = newInfo("INFEKSI",
                                       "Masuknya kuman seperti bakteri, virus, jamur, atau parasit ke tubuh sehingga memicu reaksi imun.",
                                       "Demam, nyeri, kemerahan atau bengkak setempat, batuk, diare, atau lemas tergantung organ yang terkena.",
                                       "Jaga hidrasi dan kebersihan serta gunakan obat sesuai anjuran. Demam tinggi berkepanjangan, sesak, kebingungan, atau tanda syok memerlukan pemeriksaan segera.");
    EasterEgg *feverInfo = newInfo("DEMAM (FEVER)",
                                   "Peningkatan suhu tubuh di atas normal, biasanya merupakan tanda tubuh sedang melawan infeksi.",
                                   "Suhu tubuh meningkat, menggigil, berkeringat, nyeri otot, lemas, dan nafsu makan menurun.",
                                   "Istirahat, minum cukup, dan pantau suhu. Segera periksa bila demam sangat tinggi, disertai kaku leher, ruam, sesak, kejang, atau terjadi pada bayi kecil.");
    EasterEgg *faintingInfo = newInfo("PINGSAN (FAINTING)",
                                      "Kehilangan kesadaran sementara karena aliran darah ke otak menurun sesaat.",
                                      "Pandangan menggelap, pusing, keringat dingin, lemas, lalu hilang kesadaran singkat dan sadar kembali.",
                                      "Baringkan dengan kaki ditinggikan dan longgarkan pakaian. Segera cari bantuan bila tidak segera sadar, disertai nyeri dada, sesak, kejang, atau cedera.");
    EasterEgg *nauseaInfo = newInfo("MUAL (NAUSEA)",
                                    "Perasaan ingin muntah yang dapat disebabkan gangguan pencernaan, infeksi, kehamilan, obat, atau kondisi lain.",
                                    "Mual, perut tidak nyaman, pusing, keringat dingin, dan kadang muntah.",
                                    "Makan porsi kecil, hindari makanan berlemak atau berbau tajam, dan cukupi cairan. Mual disertai nyeri dada, muntah darah, atau tanda dehidrasi perlu pemeriksaan.");
    EasterEgg *burnInfo = newInfo("LUKA BAKAR (BURN)",
                                  "Cedera jaringan akibat panas, listrik, bahan kimia, atau radiasi.",
                                  "Nyeri, kemerahan, bengkak, lepuhan, atau kulit mengelupas. Luka bakar dalam bisa tampak putih atau hangus dan justru kurang nyeri.",
                                  "Alirkan air bersih suhu ruang pada luka sekitar 20 menit, jangan beri es atau pasta gigi, lalu tutup longgar. Luka bakar luas, di wajah atau sendi, akibat listrik atau kimia, atau disertai sesak napas adalah darurat.",
                                  true);

    CustomHashMap enToId, idToEn;

    CustomHashMap gimmickMap;

    struct GimmickPair
    {
        const char *word;
        EasterEgg *egg;
    };
    const GimmickPair gimmickWords[] = {
        {"insomnia", insomniaInfo},
        {"amnesia", amnesiaInfo},
        {"vertigo", vertigoInfo},
        {"cardiac arrest", cardiacArrestECG},
        {"placebo", placeboInfo},
        {"migraine", migraineInfo},
        {"fracture", fractureInfo},
        {"hemorrhage", hemorrhageInfo},
        {"hypertension", hypertensionInfo},
        {"hypotension", hypotensionInfo},
        {"dehydration", dehydrationInfo},
        {"seizure", seizureInfo},
        {"stroke", strokeAlert},
        {"asthma", asthmaInfo},
        {"anemia", anemiaInfo},
        {"infection", infectionInfo},
        {"fever", feverInfo},
        {"fainting", faintingInfo},
        {"heart attack", heartAttackECG},
        {"x-ray", xray},
        {"nausea", nauseaInfo},
        {"burn", burnInfo},
        {"heart failure progression", heartFailureSim},
        {"heart failure", heartFailureSim}};
    for (const GimmickPair &g : gimmickWords)
        gimmickMap.insert(g.word, "", g.egg);

    for (const WordPair &w : WORDS)
    {
        std::string unused;
        EasterEgg *egg = nullptr;
        gimmickMap.search(w.en, unused, egg);
        enToId.insert(w.en, w.id, egg);
        idToEn.insert(w.id, w.en, egg);
    }
    enToId.insert("heart failure", "gagal jantung", heartFailureSim);
    idToEn.insert("gagal jantung", "heart failure", heartFailureSim);
    enToId.insert("rontgen", "rontgen / x-ray", xray);
    idToEn.insert("rontgen", "x-ray", xray);

    char input[128] = "";
    int lang = 0;
    bool searched = false, found = false, reverseLookup = false, showVisualizer = true, soundEnabled = true;
    std::string translation, shownWord;
    EasterEgg *activeGimmick = nullptr;
    bool done = false;

    while (!done)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT)
                done = true;
        }
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("Medical Emergency", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

        ImGui::TextColored(ImVec4(0.02f, 0.53f, 0.62f, 1), "MEDICAL EMERGENCY");
        ImGui::SameLine();
        ImGui::TextDisabled(" | Medical Terms Dictionary");
        ImGui::TextWrapped("Kamus istilah medis dan bahasa awam - media pembelajaran, bukan alat diagnosis.");
        ImGui::Separator();
        ImGui::RadioButton("English -> Indonesia", &lang, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Indonesia -> English", &lang, 1);
        ImGui::SetNextItemWidth(430);
        bool enter = ImGui::InputText("Cari istilah medis", input, sizeof(input), ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        bool click = ImGui::Button("Cari istilah");
        if (enter || click)
        {
            std::string query(input);
            size_t b = query.find_first_not_of(" \t\r\n"), e = query.find_last_not_of(" \t\r\n");
            query = b == std::string::npos ? "" : query.substr(b, e - b + 1);
            shownWord = query;
            searched = true;
            CustomHashMap &map = lang == 0 ? enToId : idToEn;
            found = !query.empty() && map.search(query, translation, activeGimmick);
            reverseLookup = false;
            if (!found && !query.empty())
            {
                CustomHashMap &other = lang == 0 ? idToEn : enToId;
                found = other.search(query, translation, activeGimmick);
                reverseLookup = found;
            }
            if (!found)
                activeGimmick = nullptr;
            else
                activeGimmick->onActivate();
        }

        heartMonitor.setEnabled(soundEnabled);
        heartMonitor.setMode(activeGimmick
                                 ? static_cast<HeartMonitorSound::Mode>(activeGimmick->soundMode())
                                 : HeartMonitorSound::SILENT);
        heartMonitor.setBeepBpm(activeGimmick == heartFailureSim
                                    ? heartFailureSim->bpm()
                                    : 55);
        ImGui::Separator();
        if (searched)
        {
            if (found)
            {
                ImGui::Text("Istilah : %s", shownWord.c_str());
                ImGui::TextColored(ImVec4(0.02f, 0.48f, 0.55f, 1), "Arti    : %s", translation.c_str());
                if (reverseLookup)
                    ImGui::TextDisabled("(ditemukan lewat arah %s)",
                                        lang == 0 ? "Indonesia -> English" : "English -> Indonesia");
            }
            else
                ImGui::TextColored(ImVec4(0.78f, 0.18f, 0.18f, 1), "Istilah '%s' tidak ditemukan dalam kamus.", shownWord.c_str());
        }
        else
            ImGui::TextDisabled("Contoh: insomnia, vertigo, cardiac arrest, henti jantung, migrain, rontgen.");

        if (activeGimmick)
        {
            ImGui::Separator();
            activeGimmick->renderUI(renderer);
            if (activeGimmick == heartFailureSim)
            {
                if (ImGui::Button("Stabil"))
                    heartFailureSim->setThreatened(false);
                ImGui::SameLine();
                if (ImGui::Button("Kondisi Mengancam"))
                    heartFailureSim->setThreatened(true);
                ImGui::SameLine();
                ImGui::TextDisabled("(sekarang: %s)",
                                    heartFailureSim->isThreatened() ? "kondisi mengancam" : "stabil");
            }
        }

        ImGui::Separator();
        ImGui::Checkbox("Suara monitor jantung (heart attack, stroke, henti jantung)", &soundEnabled);
        if (!heartMonitor.available())
        {
            ImGui::SameLine();
            ImGui::TextDisabled("(audio tidak tersedia)");
        }
        ImGui::Checkbox("Tampilkan visualizer bucket Hash Map", &showVisualizer);
        if (showVisualizer)
        {
            ImGui::Text("Hash Map: %d istilah | Bucket: %d | Load factor: %.2f", enToId.size(), enToId.bucketCount(), enToId.loadFactor());
            ImGui::BeginChild("Buckets", ImVec2(0, 175), true);
            for (int i = 0; i < enToId.bucketCount(); ++i)
            {
                int n = enToId.chainLength(i);
                ImGui::Text("Bucket %02d", i);
                ImGui::SameLine(105);
                if (n == 0)
                    ImGui::TextDisabled("kosong");
                else
                {
                    const HashNode *node = enToId.bucketHead(i);
                    while (node)
                    {
                        ImGui::SameLine();
                        ImGui::TextColored(ImVec4(0.02f, 0.52f, 0.60f, 1), "[%s]", node->key.c_str());
                        node = node->next;
                    }
                }
            }
            ImGui::EndChild();
        }
        ImGui::End();
        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 245, 251, 252, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    heartMonitor.shutdown();
    for (EasterEgg *egg : eggPool)
        delete egg;
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
