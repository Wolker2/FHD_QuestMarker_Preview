#ifndef QM_RESOLVER_H
#define QM_RESOLVER_H

typedef void *(STDCALL *QmResolveVmtFn)(const char *, u32 *, void **);
typedef void *(STDCALL *QmFindPatternFn)(const char *, int, u32 *);
typedef const void *(STDCALL *QmGetHostV1Fn)(void);
typedef void (STDCALL *QmLogFn)(const u16 *, const u16 *);

static int qm_dynamic_mode = 0;

static void qm_log(const u16 *msg) {
    ptr core = findModule("fhdcore.dll");
    if (!core) return;
    QmGetHostV1Fn gh = (QmGetHostV1Fn)findExport(core, "FHDCore_GetHostV1");
    if (!gh) return;
    const u8 *host = (const u8 *)gh();
    if (!host) return;
    QmLogFn logFn = *(const QmLogFn *)(host + 28);
    if (logFn) logFn(L"FHD_QuestMarker", msg);
}

typedef struct {
    u32 orig_rva;
    u8 kind; /* 0=aob, 1=global, 2=vmt_slot, 3=rel_sym */
    short delta;
    const char *str;
} QmRule;

#define QM_RULE_COUNT 36

static const QmRule k_qm_rules[QM_RULE_COUNT] = {
    {0x161c0u, 0, 0, "53 56 57 8B FA 8B D8 8B 73 08"},
    {0x9e0d0u, 0, 0, "55 ?? ?? ?? ?? 53 56 8B F2 8B D8 33 C0 55 68 ?? ?? ?? ?? 64 FF 30 64 89 20 8D 55 FC 8B 83 28"},
    {0xad12cu, 0, 0, "3A 90 23 01 00 00 74 0B 88 90"},
    {0xad910u, 0, 0, "53 8B D8 8B 83 F0 01 00 00 85"},
    {0xc11bcu, 0, 0, "53 56 8B DA 8B F0 3A 5E 41 74 3D"},
    {0xc5940u, 0, 0, "55 ?? ?? ?? ?? 6A 00 53 56 8B F2 33 D2 55 68 ?? ?? ?? ?? 64 FF 32 64 89 22 8B D6 8B"},
    {0x11ee30u, 0, 0, "53 56 33 D2 89 90 E8 00 00 00"},
    {0x11ee88u, 0, 19, "00 ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? 41 00 00 00 00 00 55 8B EC 83 C4 CC"},
    {0x1211b8u, 0, 0, "55 8B EC 33 C9 51 51 51 51 51 51 53 8B D8 33 C0 55 68 ?? ?? ?? ?? 64 FF 30 64 89 20 8B C3"},
    {0x122760u, 0, 0, "55 8B EC 33 C9 51 51 51 51 51 51 51 53 8B D8 33 C0 55 68 ?? ?? ?? ?? 64 FF 30 64 89 20 FF 8B"},
    {0x122a18u, 0, 0, "55 8B EC 33 C9 51 51 51 51 51 51 51 53 8B D8 33 C0 55 68 ?? ?? ?? ?? 64 FF 30 64 89 20 FF 83"},
    {0x274bb8u, 0, 0, "55 8B EC B9 3E 00 00 00 6A 00 6A 00 49 75 F9 53 56 57 8B D8 33 C0 55 68 ?? ?? ?? ?? 64 FF 30"},
    {0x2777b0u, 0, 2, "00 00 55 8B EC 83 C4 F8 53 56 57 8B 75 08 8D 7D F8 A5 A5 8B D8 A1 ?? ?? ?? ?? 80 38 00 0F"},
    {0x277ac4u, 0, 0, "55 8B EC 83 C4 80 53 56 57 33 D2 89 55 84"},
    {0x2793acu, 0, 0, "55 8B EC B9 22 00 ?? ?? ?? ?? 6A 00"},
    {0x2d6558u, 0, 0, "8B 80 FC 00 00 00 C3 ?? ?? ?? ?? 01"},
    {0x2d6560u, 3, 8, (const char *)(u32)15},
    {0x2d6604u, 0, 0, "53 56 8B F2 8B D8 A1 ?? ?? ?? ?? 83"},
    {0x2d6e6cu, 0, 0, "53 51 8B D8 8B C3 E8 ?? ?? ?? ?? 85"},
    {0x2e25c0u, 0, 0, "53 56 57 83 C4 D8 8B F9 8B F2"},
    {0x2e2694u, 0, 0, "53 56 57 83 C4 E4 8B F9 8B F2"},
    {0x2e2734u, 0, 0, "53 56 83 C4 F0 8B F1 8B DA 8D"},
    {0x2eab98u, 0, 0, "53 56 57 55 83 C4 F4 88 14 24 8B E8"},
    {0x2ead84u, 0, 0, "55 8B EC 51 53 56 57 8B F9 8B DA 8B"},
    {0x2f10e8u, 0, 0, "53 56 83 C4 A4 8B D8 33 F6 8B"},
    {0x2f1ec8u, 0, 0, "53 56 57 55 51 8B DA 8B F0 33"},
    {0x33684cu, 0, 0, "53 56 8B F2 8B D8 8B D6 8D 43"},
    {0x339988u, 0, 0, "53 56 57 8B FA 8B F0 8B D7 8B"},
    {0x347300u, 0, 0, "A1 ?? ?? ?? ?? 35 D3 15 CD B1 C3 90"},
    {0x35c3a2u, 0, 0, "C7 83 B8 00 00 00 ?? ?? ?? ?? 8B 45"},
    {0x35cdb4u, 0, 0, "55 8B EC 83 C4 F8 56 57 8B 75 08 8D 7D F8 A5 A5 8B F0 8D 45 ?? ?? ?? ?? 8B"},
    {0x3f3a84u, 0, 0, "8B 80 D0 00 00 00 0F B6 40 09"},
    {0x41ba28u, 1, 1, "A3 ?? ?? ?? ?? 8D 4D CC BA ?? ?? ?? ?? 8B"},
    {0x41ba98u, 1, 1, "A3 ?? ?? ?? ?? 8D 8D 24 FF FF"},
    {0x41cbb4u, 1, 1, "A3 ?? ?? ?? ?? A1 ?? ?? ?? ?? 8B 15 ?? ?? ?? ?? 89 50 48"},
    {0x41d2a0u, 1, 1, "A1 ?? ?? ?? ?? 83 B8 48 01 00 00 00 75 29"},
};

static u8 *g_qm_resolved[QM_RULE_COUNT];

static int qm_find_idx(u32 orig_rva) {
    int lo = 0, hi = QM_RULE_COUNT - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        u32 v = k_qm_rules[mid].orig_rva;
        if (v == orig_rva) return mid;
        if (v < orig_rva) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

static int qm_resolve_all_with(QmFindPatternFn find_pat, QmResolveVmtFn find_vmt) {
    if (!find_pat || !find_vmt) return 0;
    qm_dynamic_mode = 1;
    int count = 0;
    for (int i = 0; i < QM_RULE_COUNT; ++i) g_qm_resolved[i] = 0;
    for (int i = 0; i < QM_RULE_COUNT; ++i) {
        const QmRule *r = &k_qm_rules[i];
        u8 *val = 0;
        if (r->kind == 0) {
            u32 mc = 0;
            val = (u8 *)find_pat(r->str, (int)r->delta, &mc);
        } else if (r->kind == 1) {
            u32 mc = 0;
            u8 *p = (u8 *)find_pat(r->str, (int)r->delta, &mc);
            if (p) val = (u8 *)(*(const u32 *)p);
        } else if (r->kind == 2) {
            u8 *vmt = (u8 *)find_vmt(r->str, 0, 0);
            if (vmt) val = (u8 *)(*(const u32 *)(vmt + r->delta));
        }
        if (val) { g_qm_resolved[i] = val; count++; }
    }
    for (int i = 0; i < QM_RULE_COUNT; ++i) {
        const QmRule *r = &k_qm_rules[i];
        if (r->kind == 3) {
            int ref = (int)(u32)r->str;
            if (ref >= 0 && ref < QM_RULE_COUNT && g_qm_resolved[ref]) {
                g_qm_resolved[i] = g_qm_resolved[ref] + (int)r->delta;
                count++;
            }
        }
    }
    return count;
}

static int qm_resolve_all(void) {
    ptr core = findModule("fhdcore.dll");
    if (!core) return 0;
    QmFindPatternFn fp = (QmFindPatternFn)findExport(core, "FHDCore_FindPatternA");
    QmResolveVmtFn fv = (QmResolveVmtFn)findExport(core, "FHDCore_ResolveClassVmtA");
    return qm_resolve_all_with(fp, fv);
}

static u8 *qm_ptr(u32 orig_rva) {
    if (!qm_dynamic_mode) return game + orig_rva;
    int idx = qm_find_idx(orig_rva);
    if (idx < 0) return game + orig_rva;
    return g_qm_resolved[idx];
}

static u32 qm_missing_rva(int ordinal) {
    int n = 0;
    for (int i = 0; i < QM_RULE_COUNT; ++i) {
        if (!g_qm_resolved[i]) {
            if (n == ordinal) return k_qm_rules[i].orig_rva;
            n++;
        }
    }
    return 0;
}

#endif
