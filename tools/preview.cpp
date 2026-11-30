// Offscreen contact-sheet renderer: preview.exe OUT.png skin.kurocat|builtin:N outfitList(csv ints) poseList(csv names) [cols]
#include "../windows/src/CatRenderer.hpp"
#include <cstdio>
#include <cstdlib>
#include <sstream>
using namespace Gdiplus;

static void pose(CatPhysics& p, const std::string& n) {
    p.time = 0.7f; p.tailPhase = 0.9f;
    if (n == "turnL") { p.headYaw.value = -1; p.headPitch.value = -0.65f; p.headTilt.value = -0.13f; }
    else if (n == "turnR") { p.headYaw.value = 1; p.headPitch.value = 0.65f; p.headTilt.value = 0.13f; }
    else if (n == "typing") {
        p.leftPaw.x.value = 150; p.leftPaw.y.value = 262; p.leftPawTyping = true;
        p.rightPaw.x.value = 226; p.rightPaw.y.value = 258; p.rightPawTyping = true;
        p.headTilt.value = 0.06f; p.bodySquash.value = 0.95f; p.tailPhase = 3.6f;
    } else if (n == "sleep") { p.sleepiness = 1; p.lieIntensity.value = 1; p.earFold.value = 0.25f; }
    else if (n == "pet") { p.petHeadIntensity = 0.8f; p.earFold.value = 0.6f; }
    else if (n == "music") { p.musicIntensity = 1; p.musicPhase = 0.6f; }
    else if (n == "drag") { p.scruffDrag.value = 1; }
    else if (n == "dizzy") { p.dizzyIntensity.value = 1; }
    else if (n == "mouse") { p.leftPaw.x.value = 78; p.leftPaw.y.value = 252; p.leftPawOnMouse = true; p.bodyTilt.value = -0.10f; p.headYaw.value = -0.5f; }
}

static std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> v; std::stringstream ss(s); std::string x;
    while (std::getline(ss, x, ',')) v.push_back(x);
    return v;
}

int main(int argc, char** argv) {
    if (argc < 5) return 2;
    GdiplusStartupInput in; ULONG_PTR tok; GdiplusStartup(&tok, &in, nullptr);
    int rc = 0;
    {
        SkinSpec skin; std::string err;
        if (std::string(argv[2]).rfind("builtin:", 0) == 0) skin = builtInSkin((CatCoatTheme)std::atoi(argv[2] + 8));
        else if (!SkinSpec::loadFile(argv[2], skin, err)) { std::printf("REJECTED: %s\n", err.c_str()); return 1; }
        auto outfits = split(argv[3]), poses = split(argv[4]);
        const int S = 2, W = 360 * S, H = 320 * S, n = (int)(outfits.size() * poses.size());
        const int cols = argc > 5 ? std::atoi(argv[5]) : (int)poses.size();
        Bitmap sheet(cols * W, ((n + cols - 1) / cols) * H, PixelFormat32bppARGB);
        Graphics sg(&sheet); sg.Clear(Color(255, 116, 140, 160));
        int k = 0;
        for (auto& o : outfits) for (auto& ps : poses) {
            CatPhysics p; pose(p, ps);
            CatSettings s; s.showKeyLegends = false;
#ifdef KURO_OUTFITS
            s.activeOutfit = std::atoi(o.c_str());
            if (o.find(':') != std::string::npos) outfits::useCountry(outfits::packCode(o.c_str() + o.find(':') + 1));
#endif
            Bitmap cell(W, H, PixelFormat32bppPARGB);
            { Graphics g(&cell); g.Clear(Color(0, 0, 0, 0)); g.ScaleTransform((float)S, (float)S); CatRenderer::draw(g, p, s, skin); }
            sg.DrawImage(&cell, (k % cols) * W, (k / cols) * H, W, H);
            ++k;
        }
        CLSID png = {0x557cf406, 0x1a04, 0x11d3, {0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e}};
        std::wstring out(argv[1], argv[1] + std::strlen(argv[1]));
        rc = sheet.Save(out.c_str(), &png, nullptr) == Ok ? 0 : 3;
        std::printf("%s %d cells rc=%d\n", skin.name.c_str(), k, rc);
        CatRenderer::cleanupGdiplusCaches();
    }
    return rc;
}
