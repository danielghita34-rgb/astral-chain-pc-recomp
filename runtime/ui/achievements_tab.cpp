#include <math.h>
#include <stdio.h>
#include <string.h>
#include "imgui.h"
#include "ui/option_rows.h"
extern "C" {
#include "achievements.h"
}

static bool spanish(void) {
    static const UiTextId probe[] = {UI_MENU_TAB_GAME, UI_MENU_TAB_SOUND, UI_MENU_TAB_CONTROLS};
    for (UiTextId id : probe) {
        if (!ui_text_defined("es", id)) return false;
        if (strcmp(menu_text(id), ui_text_in("es", id)) != 0) return false;
    }
    return true;
}

extern "C" const char *tab_achievements_name(void) { return spanish() ? "Logros" : "Achievements"; }

extern "C" void tab_achievements(float scale) {
    const bool es = spanish();
    static double last = -10;
    double now = ImGui::GetTime();
    if (now - last > 3.0) {
        ach_refresh();
        last = now;
    }
    opt_begin("##achievements", scale);
    if (!ach_have_save()) {
        static char where[600];
        snprintf(where, sizeof where,
            es ? "No se ha encontrado ninguna partida. Busco carpetas llamadas profile* (con save/<cuenta>/SlotData_*.dat) en %s y en la carpeta superior."
            : "No save found. Looked for folders named profile* (with save/<account>/SlotData_*.dat) in %s and in the folder above it.",
            ach_looked_in());
        opt_text_str(where, true);
        opt_end();
        return;
    }
    static char line[320];
    uint32_t t = ach_playtime();
    snprintf(line, sizeof line,
        es ? "Partida: %s (%u:%02u:%02u).  Completados: %d de %d." : "Save: %s (%u:%02u:%02u).  Completed: %d of %d.",
        ach_slot_name(), t / 3600, t / 60 % 60, t % 60, ach_done_count(), ach_count());
    opt_text_str(line);
    static char from[600];
    snprintf(from, sizeof from, es ? "Leído de: %s" : "Read from: %s", ach_save_dir());
    opt_text_str(from);
    const float side = floorf(ImGui::GetTextLineHeight() * 0.95f);
    const float gap = 10.0f * scale;
    const float space = ImGui::CalcTextSize(" ").x;
    int pad = space > 0 ? (int)ceilf((side + gap) / space) : 4;
    if (pad > 12) pad = 12;
    char indent[16];
    memset(indent, ' ', (size_t)pad);
    indent[pad] = 0;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImU32 gold = IM_COL32(236, 190, 92, 255);
    const ImU32 white = IM_COL32(235, 235, 235, 255);
    const ImU32 dim = IM_COL32(235, 235, 235, 80);
    const float border = fmaxf(1.5f, 1.5f * scale);
    for (int i = 0; i < ach_count(); i++) {
        const AchInfo *o = ach_info(i);
        if (o->group) opt_group_text(es ? o->group_es : o->group);
        char id[24], label[200], value[48], desc[640];
        snprintf(id, sizeof id, "##ach%d", i);
        snprintf(label, sizeof label, "%s%s", indent, es ? o->name_es : o->name);
        const char *text = es ? o->desc_es : o->desc;
        uint32_t p = ach_progress(i);
        int done = ach_done(i);
        if (done < 0) {
            snprintf(value, sizeof value, "%u", p);
            snprintf(desc, sizeof desc, es ? "%s\n\nProgreso: %u (objetivo desconocido)" : "%s\n\nProgress: %u (goal not known)", text, p);
        } else {
            snprintf(value, sizeof value, "%u/%u", p > o->target ? o->target : p, o->target);
            snprintf(desc, sizeof desc, es ? "%s\n\nProgreso: %u/%u" : "%s\n\nProgress: %u/%u", text, p, o->target);
        }
        ImVec2 p0 = ImGui::GetCursorScreenPos();
        opt_text_row(id, label, value, nullptr, desc, false);
        ImVec2 p1 = ImGui::GetCursorScreenPos();
        float rowH = p1.y - p0.y - ImGui::GetStyle().ItemSpacing.y;
        if (rowH < side) rowH = side + 8.0f * scale;
        float x = floorf(p0.x + 14.0f * scale);
        float cy = p0.y + rowH * 0.36f;
        float y = floorf(cy - side * 0.5f);
        ImVec2 a(x, y), b(x + side, y + side);
        if (done == 1) {
            dl->AddRectFilled(a, b, gold, 3.0f * scale);
        } else {
            dl->AddRect(a, b, done == 0 ? white : dim, 3.0f * scale, 0, border);
        }
    }
    opt_end();
}