/*
 * Football Simulator 2027 - esqueleto para PS3 (PSL1GHT)
 * Menu inicial desenhado direto no framebuffer + leitura do controle.
 * A logica do simulador (HTML/JS v41) ainda precisa ser portada para C.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <malloc.h>
#include <ppu-lv2.h>
#include <sys/process.h>
#include <sysutil/sysutil.h>
#include <sysutil/video.h>
#include <io/pad.h>
#include <rsx/gcm_sys.h>
#include <rsx/rsx.h>

#include "font.h"

#define HOST_SIZE (1024 * 1024)
#define CB_SIZE   (0x100000)

static gcmContextData *ctx;
static videoResolution res;
static u32 *buffer[2];
static u32 offset_[2];
static u32 pitch;
static int curr = 0, first = 1;
static volatile int running = 1;

static void sysutil_cb(u64 status, u64 param, void *usrdata)
{
    (void)param; (void)usrdata;
    if (status == SYSUTIL_EXIT_GAME) running = 0;
}

static void video_init(void)
{
    void *host = memalign(1024 * 1024, HOST_SIZE);
    rsxInit(&ctx, CB_SIZE, HOST_SIZE, host);

    videoState st;
    videoGetState(0, 0, &st);
    videoGetResolution(st.displayMode.resolution, &res);

    videoConfiguration vc;
    memset(&vc, 0, sizeof(vc));
    vc.resolution = st.displayMode.resolution;
    vc.format = VIDEO_BUFFER_FORMAT_XRGB;
    vc.pitch = res.width * 4;
    vc.aspect = st.displayMode.aspect;
    videoConfigure(0, &vc, NULL, 0);
    videoGetState(0, 0, &st);

    gcmSetFlipMode(GCM_FLIP_VSYNC);

    pitch = res.width * 4;
    u32 size = pitch * res.height;
    for (int i = 0; i < 2; i++) {
        buffer[i] = (u32 *)rsxMemalign(64, size);
        rsxAddressToOffset(buffer[i], &offset_[i]);
        gcmSetDisplayBuffer(i, offset_[i], pitch, res.width, res.height);
    }
    gcmResetFlipStatus();
}

static void flip(void)
{
    if (!first) {
        while (gcmGetFlipStatus() != 0) usleep(200);
    }
    gcmResetFlipStatus();
    gcmSetFlip(ctx, curr);
    rsxFlushBuffer(ctx);
    gcmSetWaitFlip(ctx);
    curr = !curr;
    first = 0;
}

static void fill(u32 color)
{
    u32 n = res.width * res.height;
    u32 *b = buffer[curr];
    for (u32 i = 0; i < n; i++) b[i] = color;
}

static void rect(int x, int y, int w, int h, u32 color)
{
    for (int j = y; j < y + h; j++) {
        if (j < 0 || j >= (int)res.height) continue;
        for (int i = x; i < x + w; i++) {
            if (i < 0 || i >= (int)res.width) continue;
            buffer[curr][j * res.width + i] = color;
        }
    }
}

static void text(int x, int y, const char *s, int scale, u32 color)
{
    for (; *s; s++, x += 8 * scale) {
        int c = (unsigned char)*s;
        if (c < 32 || c > 126) c = '?';
        const unsigned char *g = &FONT[(c - 32) * 12];
        for (int row = 0; row < 12; row++)
            for (int col = 0; col < 8; col++)
                if (g[row] & (0x80 >> col))
                    rect(x + col * scale, y + row * scale, scale, scale, color);
    }
}

static const char *ITENS[] = {
    "Brasil (ligas, Copa do Brasil, Supercopa)",
    "Ligas nacionais",
    "Copas nacionais",
    "Supercopas",
    "Sair",
};
#define N_ITENS 5

int main(void)
{
    video_init();
    sysUtilRegisterCallback(0, sysutil_cb, NULL);
    ioPadInit(7);

    int sel = 0, aviso = 0;
    u32 prev_btn = 0;
    padInfo pinfo;
    padData pdata;

    while (running) {
        sysUtilCheckCallback();
        ioPadGetInfo(&pinfo);

        u32 btn = 0;
        for (int i = 0; i < MAX_PADS; i++) {
            if (!pinfo.status[i]) continue;
            ioPadGetData(i, &pdata);
            if (pdata.BTN_UP)    btn |= 1;
            if (pdata.BTN_DOWN)  btn |= 2;
            if (pdata.BTN_CROSS) btn |= 4;
            break;
        }
        u32 novo = btn & ~prev_btn;
        prev_btn = btn;

        if (novo & 1) { sel = (sel + N_ITENS - 1) % N_ITENS; aviso = 0; }
        if (novo & 2) { sel = (sel + 1) % N_ITENS; aviso = 0; }
        if (novo & 4) {
            if (sel == N_ITENS - 1) running = 0;
            else aviso = 1;
        }

        fill(0x000E1830);
        text(60, 50, "FOOTBALL SIMULATOR 2027", 4, 0x00FFD700);
        text(60, 110, "Versao PS3 (esqueleto)", 2, 0x00A0B4D0);

        for (int i = 0; i < N_ITENS; i++) {
            int y = 200 + i * 50;
            if (i == sel) rect(50, y - 8, res.width - 100, 40, 0x001E4A90);
            text(70, y, ITENS[i], 2, i == sel ? 0x00FFFFFF : 0x00C0C8D8);
        }
        if (aviso)
            text(60, res.height - 80, "Em desenvolvimento: falta portar esta parte.", 2, 0x00FFB040);
        text(60, res.height - 40, "D-pad: mover   X: escolher", 1, 0x00808FA8);

        flip();
    }

    gcmSetWaitFlip(ctx);
    rsxFinish(ctx, 1);
    ioPadEnd();
    return 0;
}
