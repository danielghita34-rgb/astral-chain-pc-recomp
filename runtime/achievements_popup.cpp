// Achievement pop-up notifications with Astral Chain's futuristic HUD look
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "imgui.h"
#include "imgui_internal.h"
#include "achievements_popup.h"

extern "C" {
#include "achievements.h"
#include "platform/platform.h"
#include "ui_text.h"
}

static bool spanish(void) {
    static const UiTextId probe[] = {UI_MENU_TAB_GAME, UI_MENU_TAB_SOUND, UI_MENU_TAB_CONTROLS};
    for (UiTextId id : probe) {
        if (!ui_text_defined("es", id)) return false;
        if (strcmp(menu_text(id), ui_text_in("es", id)) != 0) return false;
    }
    return true;
}

struct PopupEntry {
    int ach_index;
    uint32_t progress;
    int completed;
};

enum { MAX_QUEUE = 8 };
static PopupEntry g_queue[MAX_QUEUE];
static int g_queue_n = 0;
static uint64_t g_popup_start_ns = 0;
static uint64_t g_popup_duration_ns = 4500000000ull;
static uint32_t g_last_progress[185];
static int g_initialized = 0;
static uint64_t g_last_check_ns = 0;
static int g_first_check_done = 0;

#define PI 3.14159265f

void ach_popup_init(void) {
    if (g_initialized) return;
    g_initialized = 1;
    g_queue_n = 0;
    g_popup_start_ns = 0;
    g_last_check_ns = 0;
    g_first_check_done = 0;
    ach_refresh();
    for (int i = 0; i < 185; i++) g_last_progress[i] = ach_progress(i);
}

void ach_popup_check(void) {
    if (!g_initialized) ach_popup_init();
    uint64_t now = plat_now_ns();
    if (now - g_last_check_ns < 1000000000ull) return;
    g_last_check_ns = now;
    ach_refresh();
    for (int i = 0; i < ach_count(); i++) {
        uint32_t current = ach_progress(i);
        uint32_t previous = g_last_progress[i];
        if (!g_first_check_done) { g_last_progress[i] = current; continue; }
        if (current > previous) {
            int completed = ach_done(i) == 1;
            int in_queue = 0;
            for (int q = 0; q < g_queue_n; q++)
                if (g_queue[q].ach_index == i) { in_queue = 1; break; }
            if (!in_queue && g_queue_n < MAX_QUEUE) {
                g_queue[g_queue_n].ach_index = i;
                g_queue[g_queue_n].progress = current;
                g_queue[g_queue_n].completed = completed;
                g_queue_n++;
            }
        }
        g_last_progress[i] = current;
    }
    g_first_check_done = 1;
}

static void bracket(ImDrawList *dl, ImVec2 c, float dx, float dy, float len, ImU32 col) {
    dl->AddLine(c, ImVec2(c.x + dx * len, c.y), col, 2.0f);
    dl->AddLine(c, ImVec2(c.x, c.y + dy * len), col, 2.0f);
}

void ach_popup_draw(void) {
    if (!g_initialized || g_queue_n == 0) return;
    uint64_t now_ns = plat_now_ns();

    if (g_popup_start_ns == 0 && g_queue_n > 0) g_popup_start_ns = now_ns;
    if (g_popup_start_ns > 0 && now_ns - g_popup_start_ns >= g_popup_duration_ns) {
        for (int i = 0; i < g_queue_n - 1; i++) g_queue[i] = g_queue[i + 1];
        g_queue_n--;
        g_popup_start_ns = 0;
        if (g_queue_n > 0) g_popup_start_ns = now_ns;
    }
    if (g_popup_start_ns == 0 || g_queue_n == 0) return;

    const PopupEntry &entry = g_queue[0];
    const AchInfo *ach = ach_info(entry.ach_index);
    if (!ach) return;

    const bool es = spanish();
    const char *title = entry.completed
        ? (es ? "ORDEN COMPLETA" : "ORDER COMPLETE")
        : (es ? "ORDEN" : "ORDER");
    const char *name = es ? ach->name_es : ach->name;
    const char *desc = es ? ach->desc_es : ach->desc;

    double elapsed = (double)(now_ns - g_popup_start_ns) / 1e9;
    float alpha = 1.0f;
    if (elapsed < 0.4f) alpha = (float)(elapsed / 0.4f);
    else if (elapsed > 4.0f) alpha = (float)((4.5f - elapsed) / 0.5f);
    if (alpha < 0) alpha = 0; if (alpha > 1) alpha = 1;
    float slide = (elapsed < 0.4f) ? (1.0f - (float)(elapsed / 0.4f)) * 24.0f : 0.0f;
    float pulse = 0.6f + 0.4f * sinf((float)(now_ns % 1600000000ull) / 1e9f * 2.0f * PI);

    ImVec2 vp = ImGui::GetMainViewport()->Size;
    float W = 540.0f, H = 132.0f;
    float x = (vp.x - W) * 0.5f;
    float y = 70.0f + slide;

    ImGui::SetNextWindowPos(ImVec2(x, y));
    ImGui::SetNextWindowSize(ImVec2(W, H));
    ImGui::SetNextWindowBgAlpha(0.0f);
    ImGui::Begin("##ach_popup", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);

    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImVec2 p0 = ImGui::GetWindowPos();
    ImVec2 p1(p0.x + W, p0.y + H);

    const ImU32 cyan      = IM_COL32(96, 200, 255, (int)(255 * alpha));
    const ImU32 cyan_soft = IM_COL32(96, 200, 255, (int)(90 * alpha * pulse));
    const ImU32 cyan_dim  = IM_COL32(96, 200, 255, (int)(40 * alpha));
    const ImU32 white     = IM_COL32(235, 248, 255, (int)(255 * alpha));
    const ImU32 grey      = IM_COL32(170, 205, 225, (int)(225 * alpha));

    dl->AddRectFilledMultiColor(p0, p1,
        IM_COL32(8, 22, 40, (int)(235 * alpha)), IM_COL32(8, 22, 40, (int)(235 * alpha)),
        IM_COL32(4, 12, 24, (int)(235 * alpha)), IM_COL32(4, 12, 24, (int)(235 * alpha)));
    dl->AddRect(ImVec2(p0.x - 2, p0.y - 2), ImVec2(p1.x + 2, p1.y + 2), cyan_soft, 6.0f, 0, 5.0f);
    dl->AddRect(p0, p1, cyan, 4.0f, 0, 1.5f);
    dl->AddLine(ImVec2(p0.x + 24, p0.y + 1.5f), ImVec2(p1.x - 24, p0.y + 1.5f), cyan, 2.5f);

    float b = 18.0f;
    bracket(dl, p0,  1,  1, b, cyan);
    bracket(dl, ImVec2(p1.x, p0.y), -1,  1, b, cyan);
    bracket(dl, ImVec2(p0.x, p1.y),  1, -1, b, cyan);
    bracket(dl, p1, -1, -1, b, cyan);

    float hx = p0.x + 62.0f, hy = p0.y + H * 0.5f, hr = 34.0f;
    ImVec2 pts[6];
    for (int i = 0; i < 6; i++) {
        float a = PI / 3.0f * i - PI / 6.0f;
        pts[i] = ImVec2(hx + hr * cosf(a), hy + hr * sinf(a));
    }
    dl->AddConvexPolyFilled(pts, 6, IM_COL32(12, 34, 56, (int)(220 * alpha)));
    dl->AddPolyline(pts, 6, cyan, true, 2.0f);
    dl->AddPolyline(pts, 6, cyan_soft, true, 5.0f);

    if (entry.completed) {
        dl->AddLine(ImVec2(hx - 13, hy + 1), ImVec2(hx - 4, hy + 11), white, 3.5f);
        dl->AddLine(ImVec2(hx - 4, hy + 11), ImVec2(hx + 14, hy - 11), white, 3.5f);
    } else {
        float ratio = ach->target ? (float)entry.progress / (float)ach->target : 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;
        dl->PathClear();
        dl->PathArcTo(ImVec2(hx, hy), 20.0f, -PI * 0.5f, -PI * 0.5f + ratio * 2.0f * PI, 40);
        dl->PathStroke(cyan, 0, 3.5f);
        char pr[16];
        snprintf(pr, sizeof pr, "%u", entry.progress);
        ImFont *f = ImGui::GetFont();
        float pw = f->CalcTextSizeA(15.0f, FLT_MAX, 0, pr).x;
        dl->AddText(f, 15.0f, ImVec2(hx - pw * 0.5f, hy - 9.0f), white, pr);
    }

    float tx = hx + hr + 22.0f, ty = p0.y + 22.0f;
    ImFont *font = ImGui::GetFont();
    dl->AddText(font, 13.0f, ImVec2(tx + 1, ty + 1), cyan_dim, title);
    dl->AddText(font, 13.0f, ImVec2(tx, ty), cyan, title);
    dl->AddText(font, 21.0f, ImVec2(tx, ty + 26.0f), white, name);

    char dbuf[256];
    if (entry.completed) snprintf(dbuf, sizeof dbuf, "%s", desc);
    else snprintf(dbuf, sizeof dbuf, "%s  (%u/%u)", desc, entry.progress, ach->target);
    dl->AddText(font, 13.0f, ImVec2(tx, ty + 56.0f), grey, dbuf);

    float scan = p0.y + 10.0f + (sinf((float)(now_ns % 3000000000ull) / 1e9f * PI) * 0.5f + 0.5f) * (H - 20.0f);
    dl->AddLine(ImVec2(p0.x + 8, scan), ImVec2(p1.x - 8, scan), IM_COL32(96, 200, 255, (int)(28 * alpha)), 1.0f);

    ImGui::End();
}

int ach_popup_active(void) {
    return g_initialized && g_queue_n > 0;
}