// C interface to the outfit art and holiday calendar in windows/src, shared with the Windows app.
#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif
int kuro_outfit_count(void);               // includes 0 = None
const char* kuro_outfit_name(int id);
int kuro_country_count(void);
const char* kuro_country_name(int index);
int kuro_country_code(int index);          // two ISO letters packed as (a << 8) | b
int kuro_country_index(int code);          // -1 if unknown
int kuro_detect_country(void);             // index, from System Settings
void kuro_use_country(int code);           // 0 = follow System Settings
int kuro_resolve_outfit(int choice);       // 0 = automatic, 1 = none, otherwise id + 1
int kuro_outfit_for(int y, int m, int d, int country);
/// Hat: head centre, head tilt, yaw, pitch and head scale.
void kuro_draw_hat(CGContextRef ctx, int id, double time, double x, double y, double tilt, double yaw, double pitch, double scale, bool outline);
/// Scarf, bow or collar: attachment point, rotation, body width and sideways shift.
void kuro_draw_neck(CGContextRef ctx, int id, double time, double x, double y, double rot, double width, double shift, bool outline);
#ifdef __cplusplus
}
#endif
