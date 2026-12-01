// Just enough of windows.h for the shared outfit code to compile on macOS.
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <ctime>
typedef unsigned char BYTE;
typedef int INT;
typedef int GEOID;
struct SYSTEMTIME { int wYear, wMonth, wDay; };
inline void GetLocalTime(SYSTEMTIME* st) {
    time_t t = time(nullptr); struct tm v; localtime_r(&t, &v);
    st->wYear = v.tm_year + 1900; st->wMonth = v.tm_mon + 1; st->wDay = v.tm_mday;
}
enum { GEOCLASS_NATION = 16, GEO_ISO2 = 4, GEOID_NOT_AVAILABLE = -1 };
inline GEOID GetUserGeoID(int) { return 0; }
/// Region from System Settings. Returns 3 for a two-letter code, like Windows does.
inline int GetGeoInfoW(GEOID, int, wchar_t* out, int n, int) {
    CFLocaleRef l = CFLocaleCopyCurrent();
    if (!l) return 0;
    CFStringRef c = (CFStringRef)CFLocaleGetValue(l, kCFLocaleCountryCode);
    char b[8] = {};
    int r = 0;
    if (c && n >= 3 && CFStringGetCString(c, b, sizeof b, kCFStringEncodingASCII) && b[0] && b[1] && !b[2]) {
        out[0] = b[0]; out[1] = b[1]; out[2] = 0; r = 3;
    }
    CFRelease(l);
    return r;
}
