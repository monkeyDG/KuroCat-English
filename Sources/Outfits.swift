import AppKit

/// Seasonal outfits. The art and calendar are C++ shared with the Windows app; see macos/Outfits.h.
enum Outfits {
    /// Connects the renderer to the shared art. Call once at launch.
    static func install() {
        CatRenderer.outfitHat = { ctx, head, physics, skin, outline in
            kuro_draw_hat(ctx, Int32(active), Double(physics.time), Double(head.x), Double(head.y), Double(physics.headTilt.value),
                          Double(physics.headYaw.value * 0.50), Double(physics.headPitch.value * 0.36), Double(skin.shape.headScale), outline)
        }
        CatRenderer.outfitNeck = { ctx, at, rot, physics, skin, outline in
            kuro_draw_neck(ctx, Int32(active), Double(physics.time), Double(at.x), Double(at.y), Double(rot),
                           Double(skin.shape.bodyWidth), Double(physics.headYaw.value * 2.0), outline)
        }
        refresh()
    }

    /// The outfit being worn right now.
    private(set) static var active = 0

    /// Works out today's outfit. Returns true if what is drawn has to change.
    @discardableResult
    static func refresh() -> Bool {
        let s = CatSettings.shared
        kuro_use_country(Int32(s.country))
        active = Int(kuro_resolve_outfit(Int32(s.outfit)))
        let key = active << 16 | s.country // national colours depend on the country too
        defer { s.outfitKey = key }
        return key != s.outfitKey
    }

    static func label(_ choice: Int) -> String {
        if choice > 0 { return String(cString: kuro_outfit_name(Int32(choice - 1))) }
        kuro_use_country(Int32(CatSettings.shared.country))
        return "Auto: " + String(cString: kuro_outfit_name(kuro_resolve_outfit(0)))
    }
    static var choices: [String] { (0...Int(kuro_outfit_count())).map(label) }

    static var countryNames: [String] {
        ["Automatic (" + String(cString: kuro_country_name(kuro_detect_country())) + ")"]
            + (0..<Int(kuro_country_count())).map { String(cString: kuro_country_name(Int32($0))) }
    }
    /// Row in countryNames <-> saved setting.
    static var countryRow: Int {
        get { CatSettings.shared.country == 0 ? 0 : Int(kuro_country_index(Int32(CatSettings.shared.country))) + 1 }
        set { CatSettings.shared.country = newValue <= 0 ? 0 : Int(kuro_country_code(Int32(newValue - 1))) }
    }
}

/// Reads files from disk only. The usual Foundation readers are avoided because they also download web addresses.
enum LocalFile {
    static func read(_ url: URL) -> Data? { url.isFileURL ? FileManager.default.contents(atPath: url.path) : nil }
    static func plist(_ url: URL) -> [String: Any]? {
        read(url).flatMap { try? PropertyListSerialization.propertyList(from: $0, format: nil) } as? [String: Any]
    }
}
