// Mac checks, run by scripts/check-skins.sh. Writes pictures to the folder given as the first argument.
import AppKit

setvbuf(stdout, nil, _IOLBF, 0)
let out = URL(fileURLWithPath: CommandLine.arguments[1])
let root = URL(fileURLWithPath: CommandLine.arguments[2])
var failures = 0
func check(_ ok: Bool, _ what: String) {
    print((ok ? "PASS " : "FAIL ") + what)
    if !ok { failures += 1 }
}
func save(_ image: CGImage, _ name: String) {
    let rep = NSBitmapImageRep(cgImage: image)
    try! rep.representation(using: .jpeg, properties: [.compressionFactor: 0.8])!.write(to: out.appendingPathComponent(name + ".jpg"))
}
func pose(_ n: String) -> CatPhysics {
    let p = CatPhysics()
    p.time = 0.7
    p.tailPhase = 0.9
    switch n {
    case "turnL": p.headYaw.value = -1; p.headPitch.value = -0.65; p.headTilt.value = -0.13
    case "turnR": p.headYaw.value = 1; p.headPitch.value = 0.65; p.headTilt.value = 0.13
    case "typing":
        p.leftPaw.x.value = 150; p.leftPaw.y.value = 262; p.leftPawTyping = true
        p.rightPaw.x.value = 226; p.rightPaw.y.value = 258; p.rightPawTyping = true
        p.headTilt.value = 0.06; p.bodySquash.value = 0.95
    case "sleep": p.sleepiness = 1; p.lieIntensity.value = 1; p.earFold.value = 0.25
    case "music": p.musicIntensity = 1; p.musicPhase = 0.6
    case "drag": p.scruffDrag.value = 1
    case "dizzy": p.dizzyIntensity.value = 1
    default: break
    }
    return p
}
let poses = ["idle", "turnL", "turnR", "typing", "sleep", "music", "drag", "dizzy"]
func context(_ w: Int, _ h: Int) -> CGContext {
    CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: CGColorSpaceCreateDeviceRGB(),
              bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
}
func frame(_ p: CatPhysics, original: Bool = false) -> CGContext {
    let c = context(720, 640)
    c.translateBy(x: 0, y: 640); c.scaleBy(x: 2, y: -2)
    if original { OriginalRenderer.draw(in: c, physics: p, showPermissionPill: false) } else { CatRenderer.draw(in: c, physics: p, showPermissionPill: false) }
    return c
}
func bytes(_ c: CGContext) -> [UInt8] { Array(UnsafeBufferPointer(start: c.data!.assumingMemoryBound(to: UInt8.self), count: c.bytesPerRow * c.height)) }
func sheet(_ cells: [(Int, String)], _ cols: Int, _ name: String) {
    let w = 240, h = 214, rows = (cells.count + cols - 1) / cols, s = context(w * cols, h * rows)
    s.setFillColor(red: 0.455, green: 0.55, blue: 0.627, alpha: 1)
    s.fill(CGRect(x: 0, y: 0, width: s.width, height: s.height))
    for (i, cell) in cells.enumerated() {
        CatSettings.shared.outfit = cell.0 + 1
        Outfits.refresh()
        s.draw(frame(pose(cell.1)).makeImage()!, in: CGRect(x: (i % cols) * w, y: (rows - 1 - i / cols) * h, width: w, height: h))
    }
    save(s.makeImage()!, name)
}
func hasChinese(_ s: String) -> Bool { s.unicodeScalars.contains { (0x2E80...0x9FFF).contains($0.value) || (0xFF00...0xFFEF).contains($0.value) } }

let app = NSApplication.shared
app.setActivationPolicy(.accessory)
let settings = CatSettings.shared
let skinsDir = out.appendingPathComponent("skins")
settings.customSkinsDirectory = skinsDir.path

// 1. With no outfit, every built-in cat must look exactly like the original app.
var same = 0, total = 0
for coat in CatCoatTheme.allCases {
    settings.coatTheme = coat
    for p in poses {
        total += 1
        if bytes(frame(pose(p))) == bytes(frame(pose(p), original: true)) { same += 1 } else { print("  differs: \(coat) \(p)") }
    }
}
check(same == total, "\(same) of \(total) frames without an outfit are identical to the original renderer")

// 2. The calendar must give the same answer as the Windows build for every country and day, 2024-2060.
Outfits.install()
var hash: UInt64 = 14695981039346656037, days = 0
var cal = Calendar(identifier: .gregorian); cal.timeZone = TimeZone(identifier: "UTC")!
for c in 0..<kuro_country_count() {
    let code = kuro_country_code(c)
    let tag = String(UnicodeScalar(UInt8(code >> 8))) + String(UnicodeScalar(UInt8(code & 255)))
    for y in 2024...2060 {
        for m in 1...12 {
            let n = cal.range(of: .day, in: .month, for: cal.date(from: DateComponents(year: y, month: m, day: 1))!)!.count
            for d in 1...n {
                days += 1
                let line = "\(tag) \(y * 10000 + m * 100 + d) \(kuro_outfit_for(Int32(y), Int32(m), Int32(d), c))\n"
                for b in line.utf8 { hash = (hash ^ UInt64(b)) &* 1099511628211 }
            }
        }
    }
}
check(String(hash, radix: 16) == "a4fff0776aa095f2", "\(days) country-days match Windows (\(String(hash, radix: 16)))")

// 3. Country and outfit settings.
check(kuro_country_count() == 54 && kuro_outfit_count() == 33, "54 countries and 33 outfits")
print("  detected: \(Outfits.countryNames[0])")
for i in 0..<Outfits.countryNames.count {
    Outfits.countryRow = i
    if Outfits.countryRow != i { check(false, "country row \(i) round-trips") }
}
settings.outfit = 0
Outfits.countryRow = Outfits.countryNames.firstIndex(of: "Canada")!
check(UserDefaults.standard.integer(forKey: "KuroCat.Country") == 0x4341, "country is saved")
check(Outfits.label(0).hasPrefix("Auto: "), "automatic label: \(Outfits.label(0))")

// 4. The calico imports, and every outfit draws something on it in every pose.
let calico = try! SkinLibrary.shared.importFile(root.appendingPathComponent("skins/calico.kurocat"))
settings.customSkin = calico
check(settings.activeSkin.name == "Calico Cat", "calico skin imports and is active (\(calico))")
for p in poses {
    settings.outfit = 1; Outfits.refresh()
    let bare = bytes(frame(pose(p)))
    for o in 1..<Int(kuro_outfit_count()) {
        settings.outfit = o + 1; Outfits.refresh()
        if bytes(frame(pose(p))) == bare { check(false, "outfit \(o) is visible in pose \(p)") }
    }
}
check(failures == 0, "all 32 outfits are visible in \(poses.count) poses")
sheet((1...32).map { ($0, "idle") }, 8, "outfits")
sheet([18, 8, 10, 17].flatMap { o in poses.map { (o, $0) } }, 8, "poses")

// 5. Menu and settings window, in English.
settings.outfit = 0; Outfits.countryRow = 0; Outfits.refresh()
let delegate = AppDelegate()
delegate.applicationDidFinishLaunching(Notification(name: Notification.Name("test")))
func titles(_ m: NSMenu, _ indent: String) -> [String] { m.items.flatMap { i in [indent + (i.isSeparatorItem ? "---" : i.title)] + (i.submenu.map { titles($0, indent + "    ") } ?? []) } }
let menu = titles(delegate.buildMenu(), "")
print(menu.joined(separator: "\n"))
check(menu.contains { $0.hasPrefix("Outfit") } && !menu.contains { $0.contains("Update") }, "menu has Outfit and no updater")
let win = SettingsWindowController()
win.present()
var texts: [String] = menu
func collect(_ v: NSView) {
    if let t = v as? NSTextField { texts.append(t.stringValue) }
    if let p = v as? NSPopUpButton { texts += p.itemTitles } else if let b = v as? NSButton { texts.append(b.title) }
    v.subviews.forEach(collect)
}
for tab in 0..<3 {
    win.showTab(tab)
    let v = win.window!.contentView!
    v.layoutSubtreeIfNeeded()
    collect(v)
    if let rep = v.bitmapImageRepForCachingDisplay(in: v.bounds) {
        v.cacheDisplay(in: v.bounds, to: rep)
        if let img = rep.cgImage { save(img, "settings\(tab)") }
    }
}
check(texts.contains("Country") && texts.contains("Automatic (" + String(cString: kuro_country_name(kuro_detect_country())) + ")"), "settings have Outfit and Country")
check(!texts.contains(where: hasChinese), "no Chinese text in the menu or settings")
check(!hasChinese(InputEngine.shared.status.rawValue), "no Chinese in the status text")

// 6. Reading skins never goes to the web. check-skins.sh runs a web server on this port and counts the requests.
func requests() -> Int { (try? String(contentsOf: out.appendingPathComponent("web.log"), encoding: .utf8))?.components(separatedBy: "GET /").count ?? 1 }
let before = requests()
for name in ["a.kurocat", "a.kurokb", "a.json"] {
    let web = URL(string: "http://127.0.0.1:8764/" + name)!
    _ = try? SkinLibrary.shared.importFile(web)
    _ = try? KeyboardSkinLibrary.shared.importFile(web)
    _ = try? SkinSpec.load(contentsOf: web)
    _ = try? KeyboardSkinSpec.load(contentsOf: web)
    _ = KeyboardSkinSpec.looksLikeKeyboardJSON(web)
    delegate.application(app, open: [web])
}
Thread.sleep(forTimeInterval: 1)
check(requests() == before, "web links are never downloaded")
_ = try? Data(contentsOf: URL(string: "http://127.0.0.1:8764/control")!)
Thread.sleep(forTimeInterval: 1)
check(requests() == before + 1, "the test server does notice a download")

print(failures == 0 ? "ALL PASSED" : "\(failures) FAILED")
exit(failures == 0 ? 0 : 1)

