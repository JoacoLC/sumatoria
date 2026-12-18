// Using unity / single translation unit build.

#define WIN32_LEAN_AND_MEAN
#define WIN32_EXTRA_LEAN

// Use the DirectSound C interface.
#ifndef CINTERFACE
#define CINTERFACE
#endif // CINTERFACE

#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <mmreg.h>
#include <mmsystem.h>
#include <dsound.h>
#include <xinput.h>
#include "gameinfo.h"
#include "languages.h"
#include "messagebox.h"
#include "timer.h"
#include "input.h"
#include "print.h"
#include "random.h"
#include "deltatime.h"
#ifdef SOINTU
#include "ost.h"
#endif // SOINTU
#ifdef USING_LIBXM
#include "libxm/xm.c"
#endif // USING_LIBXM
#include "sound.h"
#include "sumatoria_gl.h"
#include "game.h"
#include "scenes.h"

MSG  _msg = {};
WORD key_flags;
WORD scan_code;
HWND win_handle;
RECT client_rect;
LARGE_INTEGER p;

LRESULT CALLBACK window_proc(HWND handle, UINT _msg, WPARAM w_param, LPARAM l_param);
void             setup_pxformat(HDC _dev_context);
DWORD WINAPI     sound_proc(LPVOID parameter);

int WINAPI WinMain(HINSTANCE currinst_hnd, HINSTANCE previnst_hnd, PSTR cmd_args, int cmd_show) {
    const char* class_name  = "WinName";
    WNDCLASS win_class      = {};

    win_class.lpfnWndProc   = window_proc;
    win_class.hInstance     = currinst_hnd;
    win_class.lpszClassName = class_name;

    RegisterClass(&win_class);

    win_handle = CreateWindowEx (
        0,                                // Optional window styles.
        class_name,                       // Window class
        GAMENAME,                         // Window text
        WS_MINIMIZEBOX | WS_SYSMENU | WS_VISIBLE |
        CS_OWNDC | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, // Window style

        CW_USEDEFAULT, CW_USEDEFAULT, WIN_WIDTH, WIN_HEIGHT, // Size and position

        NULL,         // Parent window
        NULL,         // Menu
        currinst_hnd, // Instance handle
        NULL          // Additional application data
    );

    scorefile = fopen("hiscore", "r+");

    init_centeredpositions();
    graphics_init();
    seed_set();
    score_init();
    inputs_init();
    sound_init();

    curr_scene = &sc_title;

    while (gameon) curr_scene();

    return 0;
}

void messagebox(const char* title, const char* msg) {
    MessageBoxA(win_handle, msg, title, MB_OK);
}

//  =======================
//  ||...................||
//  ||.....S.O.U.N.D.....||
//  ||.....S.O.U.N.D.....||
//  ||.....S.O.U.N.D.....||
//  ||...................||
//  =======================

#ifndef DSBCAPS_TRUEPLAYPOSITION // Not defined in MinGW dsound headers, so let's add it!
#define DSBCAPS_TRUEPLAYPOSITION 0x00080000
#endif

sample_t audio_buffer[BUFFER_LENGTH];

WAVEFORMATEX wave_format = {
#ifdef SOINTU
    #ifdef SU_SAMPLE_FLOAT
        .wFormatTag = WAVE_FORMAT_IEEE_FLOAT,
    #else
        .wFormatTag = WAVE_FORMAT_PCM,
    #endif // SU_SAMPLE_FLOAT
#else
    .wFormatTag      = WAVE_FORMAT_IEEE_FLOAT,
#endif // SOINTU
    .nChannels       = CHANNEL_COUNT,
	.nSamplesPerSec  = SAMPLE_RATE,
	.nAvgBytesPerSec = SAMPLE_RATE * SAMPLE_SIZE * CHANNEL_COUNT,
	.nBlockAlign     = SAMPLE_SIZE * CHANNEL_COUNT,
	.wBitsPerSample  = SAMPLE_SIZE*8,
	.cbSize          = 0
};

DSBUFFERDESC musicbuf_description = {
	.dwSize          = sizeof(DSBUFFERDESC),
	.dwFlags         = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_TRUEPLAYPOSITION | DSBCAPS_CTRLVOLUME,
	.dwBufferBytes   = PATTERN_BYTES,
	.dwReserved      = 0,
	.lpwfxFormat     = &wave_format,
	.guid3DAlgorithm = {0}
};

DSBUFFERDESC sfxbuf_description = {
    .dwSize          = sizeof(DSBUFFERDESC),
	.dwFlags         = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_TRUEPLAYPOSITION | DSBCAPS_CTRLVOLUME,
	.dwBufferBytes   = PATTERN_BYTES * 8,
	.dwReserved      = 0,
	.lpwfxFormat     = &wave_format,
	.guid3DAlgorithm = {0}
};

LPDIRECTSOUND       direct_sound;
LPDIRECTSOUNDBUFFER music_buffer;
LPVOID              music_bufstart;
DWORD               music_bufsize;
LPDIRECTSOUNDBUFFER sfx_buffer;
LPVOID              sfx_bufstart;
DWORD               sfx_bufsize;
DWORD               audio_whereplaycursor;

#ifdef USING_LIBXM
xm_context_t* module_context;
#endif // USING_LIBXM

void sound_init() {
    #ifdef SOINTU
        #ifdef SU_LOAD_GMDLS
        su_load_gmdls();
        #endif // SU_LOAD_GMDLS

        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)su_render_song, audio_buffer, 0, NULL);
        
        timer_set(TIMER_LOADMUSIC, 4500);

        // TODO: Replace this by a CPU speed agnostic version.             
        // And improve the loading times so it's ideally not needed anyways.
        while(!timers[TIMER_LOADMUSIC]) {
            events_chk();
            if (!gameon) return;
        }
        
        timer_kill(TIMER_LOADMUSIC);
    #endif // SOINTU
    #ifdef USING_LIBXM
        FILE* module = fopen("sfx/jt_pools.xm", "rb");
        if (module == NULL) messagebox(noooo, "No se pudo abrir la musica. :(");

        fseek(module, 0, SEEK_END);
        const uint32_t module_length = ftell(module);
        rewind(module);

        uint8_t module_filestream[module_length];
        fread(module_filestream, (size_t)module_length, 1, module);

        fclose(module);

        xm_prescan_data_t module_prescandata;
        xm_prescan_module(module_filestream, module_length, module_prescandata);
        const uint32_t module_ctxsize = xm_size_for_context(module_prescandata);
        uint8_t module_buffer[module_ctxsize];
        module_context = xm_create_context (
            module_buffer,
            module_prescandata,
            module_filestream,
            module_length
        );
    #endif // USING_LIBXM

    DirectSoundCreate(NULL, &direct_sound, NULL);
	IDirectSound_SetCooperativeLevel(direct_sound, win_handle, DSSCL_PRIORITY);

    IDirectSound_CreateSoundBuffer(direct_sound, &sfxbuf_description, &sfx_buffer, NULL);
    IDirectSoundBuffer_Lock (
        sfx_buffer,
        0,
        PATTERN_BYTES * 8,
        &sfx_bufstart,
        &sfx_bufsize,
        NULL,
        NULL,
        0
    );
    memcpy(sfx_bufstart, audio_buffer, PATTERN_BYTES * 8);
    IDirectSoundBuffer_Unlock(sfx_buffer, &sfx_bufstart, sfx_bufsize, NULL, 0);

    IDirectSound_CreateSoundBuffer(direct_sound, &musicbuf_description, &music_buffer, NULL);

    CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)sound_proc, NULL, 0, NULL);

    #ifdef DEBUG
        if (!music_setvolume(DEFAULT_MUSIC_VOLUME)) {
            MessageBox(win_handle, "Couldn't change volume!", noooo, MB_OK);
        }
    #else
        music_setvolume(DEFAULT_MUSIC_VOLUME);
    #endif // DEBUG
    
    for (int8_t i = 0; i < 2; i++) {
        text_render(0, CELL_SIZE * 2, languages[curr_language].bops_ok);
        render();
    }

    #ifdef ANIM_BACKGROUND
        background.tex = (unsigned char*)audio_buffer;

        texture_free(&background);
        #ifdef DEBUG
        printf("texture_free(&background);\n");
        gl_errorget();
        #endif // DEBUG
        
        glGenTextures(1, &background.name);
        #ifdef DEBUG
        printf("glGenTextures(1, &background.name);\n");
        gl_errorget();
        #endif // DEBUG
        
        glBindTexture(GL_TEXTURE_2D, background.name);
        #ifdef DEBUG
        printf("glBindTexture(GL_TEXTURE_2D, background.name);\n");
        gl_errorget();
        #endif // DEBUG

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        #ifdef DEBUG
        printf("glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);\n");
        gl_errorget();
        #endif // DEBUG
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        #ifdef DEBUG
        printf("glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);\n");
        gl_errorget();
        #endif // DEBUG
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, BACKGROUND_W, BACKGROUND_H, 0, GL_RGBA, GL_UNSIGNED_BYTE, background.tex);
        #ifdef DEBUG
        printf("glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, WIN_WIDTH, WIN_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, background.tex);\n");
        gl_errorget();
        #endif // DEBUG
    #endif // ANIM_BACKGROUND
}

DWORD    write_cursor;
DWORD    write_cursor_last;
DWORD    play_cursor;
uint16_t pattern_n = 8;

DWORD WINAPI sound_proc(LPVOID parameter) {  
    IDirectSoundBuffer_Lock (
        music_buffer,
        0,
        PATTERN_BYTES,
        &music_bufstart,
        &music_bufsize,
        NULL,
        NULL,
        0
    );

    while (true) {
        IDirectSoundBuffer_GetCurrentPosition(music_buffer, &play_cursor, &write_cursor);
        #ifdef SOINTU
        memcpy (
            (int8_t*)music_bufstart + write_cursor,
            &audio_buffer[(PATTERN(pattern_n) + write_cursor) / SAMPLE_SIZE],
            PATTERN_BYTES - write_cursor
        );
        if (write_cursor < write_cursor_last) {
            if (pattern_n < song_end) pattern_n++;
            else pattern_n = 9;
        }

        write_cursor_last = write_cursor;
        #endif // SOINTU
    }

    IDirectSoundBuffer_Unlock(music_buffer, &music_bufstart, music_bufsize, NULL, 0);

    return DS_OK;
}

void music_play(uint32_t position) {
    pattern_n = 8;
    IDirectSoundBuffer_Play(music_buffer, 0, 0, DSBPLAY_LOOPING);
}

void music_stop() {
    IDirectSoundBuffer_Stop(music_buffer);
}

bool music_setvolume(int32_t v) {
    HRESULT h = IDirectSoundBuffer_SetVolume(music_buffer, v);
    if (h == DS_OK) return true;
    else return false;
}

long music_getvolume() {
    IDirectSoundBuffer_GetVolume(music_buffer, &music_volume);
    return music_volume;
}

void sfx_play(uint32_t position, uint32_t milliseconds) {
    if(position != UINT32_MAX) IDirectSoundBuffer_SetCurrentPosition(sfx_buffer, position);
    IDirectSoundBuffer_Play(sfx_buffer, 0, 0, 0);
    timer_set(TIMER_SFXCUT, milliseconds);
}

bool sfx_setvolume(int32_t v) {
    HRESULT h = IDirectSoundBuffer_SetVolume(sfx_buffer, v);
    if (h == DS_OK) return true;
    else return false;
}

long sfx_getvolume() {
    IDirectSoundBuffer_GetVolume(sfx_buffer, &sfx_volume);
    return sfx_volume;
}

//  =======================
//  ||...................||
//  ||.....I.N.P.U.T.....||
//  ||.....I.N.P.U.T.....||
//  ||.....I.N.P.U.T.....||
//  ||...................||
//  =======================

typedef DWORD (*xinput_func)(DWORD, XINPUT_STATE*);

#define MAX_CONTROLLERS 2

HMODULE          xinput;
xinput_func      xinput_getstate;
XINPUT_STATE     xinput_state;
XINPUT_GAMEPAD   xinput_gamepad;
XINPUT_KEYSTROKE xinput_keystroke;

void inputs_init() {
    inputs_key_p1[INP_PAUSE].key   = VK_ESCAPE;
	inputs_key_p1[INP_UP].key 	   = VK_UP;
	inputs_key_p1[INP_LEFT].key    = VK_LEFT;
	inputs_key_p1[INP_DOWN].key    = VK_DOWN;
	inputs_key_p1[INP_RIGHT].key   = VK_RIGHT;
	inputs_key_p1[INP_FLIP].key    = VK_SPACE;
	inputs_key_p1[INP_CONFIRM].key = VK_RETURN;

	inputs_key_p1[INP_LEFT].repeat_timer  = TIMER_P1LEFTKEYREPEAT;
	inputs_key_p1[INP_DOWN].repeat_timer  = TIMER_P1DOWNKEYREPEAT;
	inputs_key_p1[INP_RIGHT].repeat_timer = TIMER_P1RIGHTKEYREPEAT;

	for (int8_t i = 0; i < INPUTS_AMT; i++) {
    	if (!keyname_get(inputs_key_p1[i].key, &inputs_key_p1[i].name)) {
		}
    }
    
    xinput = LoadLibrary("C:\\Windows\\System32\\XInput9_1_0.dll");
    if (xinput == NULL) {
        messagebox(noooo, languages[curr_language].err_input1);
        return;
    }
    xinput_getstate = (xinput_func)GetProcAddress(xinput, "XInputGetState");
    if (xinput_getstate == NULL) messagebox(noooo, languages[curr_language].err_input2);

    inputs_joy_p1[INP_PAUSE].key   = XINPUT_GAMEPAD_START;
	inputs_joy_p1[INP_UP].key 	   = XINPUT_GAMEPAD_DPAD_UP;
	inputs_joy_p1[INP_LEFT].key    = XINPUT_GAMEPAD_DPAD_LEFT;
	inputs_joy_p1[INP_DOWN].key    = XINPUT_GAMEPAD_DPAD_DOWN;
	inputs_joy_p1[INP_RIGHT].key   = XINPUT_GAMEPAD_DPAD_RIGHT;
	inputs_joy_p1[INP_FLIP].key    = XINPUT_GAMEPAD_A;
	inputs_joy_p1[INP_CONFIRM].key = XINPUT_GAMEPAD_X;

	inputs_joy_p1[INP_LEFT].repeat_timer  = TIMER_P1LEFTJOYREPEAT;
	inputs_joy_p1[INP_DOWN].repeat_timer  = TIMER_P1DOWNJOYREPEAT;
	inputs_joy_p1[INP_RIGHT].repeat_timer = TIMER_P1RIGHTJOYREPEAT;
}

void events_chk() {
    inputs_key_p1[INP_ANYKEY].pressed = false;
    inputs_joy_p1[INP_ANYKEY].pressed = false;
    for (uint8_t i = 0; i < TIMERS_AMT; i++) timers[i] = false;

    while (PeekMessage(&_msg, NULL, 0, 0, PM_REMOVE) > 0) {
        TranslateMessage(&_msg);
        DispatchMessage(&_msg);
    }

    #define KEY_DOWN_MASK 0x8000

    // #ifdef DEBUG
    // clear_buf();
    // #endif // DEBUG

    for (uint8_t j = 0; j < INP_ANYKEY; j++) {
        if (GetKeyState(inputs_key_p1[j].key) & KEY_DOWN_MASK) {
            if (inputs_key_p1[j].down) inputs_key_p1[j].pressed = false;
            else { 
                inputs_key_p1[j].pressed = true;
            }

            inputs_key_p1[j].down = true;
        } else { 
            inputs_key_p1[j].down    = false;
            inputs_key_p1[j].pressed = false;
        }

        if (j >= INP_LEFT && j <= INP_DOWN) {
            if (inputs_key_p1[j].pressed) timer_set(inputs_key_p1[j].repeat_timer, KEYREPEAT_TIME);
            if (!inputs_key_p1[j].down)   timer_kill(inputs_key_p1[j].repeat_timer);
            if (timers[inputs_key_p1[j].repeat_timer]) inputs_key_p1[j].pressed = true;
        }

        // #ifdef DEBUG
        // printf("Input %d down:    %d\n",   j, inputs_key_p1[j].down);
        // printf("Input %d pressed: %d\n\n", j, inputs_key_p1[j].pressed);
        // #endif // DEBUG
    }

    if (xinput == NULL || xinput_getstate == NULL) return;

    for (int8_t i = 0; i < XUSER_MAX_COUNT; i++) {
        if (xinput_getstate(i, &xinput_state) != ERROR_SUCCESS) continue;

        xinput_gamepad = xinput_state.Gamepad;
        lastjoypressed = xinput_gamepad.wButtons;
        
        if (lastjoypressed != 0) {
            if (inputs_joy_p1[INP_ANYKEY].down) inputs_joy_p1[INP_ANYKEY].pressed = false;
            else inputs_joy_p1[INP_ANYKEY].pressed = true;
            inputs_joy_p1[INP_ANYKEY].down = true;
        } else { 
            inputs_joy_p1[INP_ANYKEY].down = false;
        }

        for (uint8_t j = 0; j < INP_ANYKEY; j++) {
            if (xinput_gamepad.wButtons & inputs_joy_p1[j].key) {
                lastkeypressed = inputs_joy_p1[j].key;

                if (inputs_joy_p1[j].down) inputs_joy_p1[j].pressed = false;
                else inputs_joy_p1[j].pressed = true;

                inputs_joy_p1[j].down = true;
            } else { 
                inputs_joy_p1[j].down    = false;
                inputs_joy_p1[j].pressed = false;
            }

            if (j >= INP_LEFT && j <= INP_DOWN) {
                if (inputs_joy_p1[j].pressed) timer_set(inputs_joy_p1[j].repeat_timer, KEYREPEAT_TIME);
                if (!inputs_joy_p1[j].down)   timer_kill(inputs_joy_p1[j].repeat_timer);
                if (timers[inputs_joy_p1[j].repeat_timer]) inputs_joy_p1[j].pressed = true;
            }
        }
    }
}

int keyname_get(uintptr_t key, char buffer[1]) {
    uint32_t retval = GetKeyNameText(key, buffer, 1);
    #ifdef DEBUG
        long unsigned error = GetLastError();
        printf("FUCK! Couldn't get key names...\n");
        printf("Error: %lu\n", error);
    #endif // DEBUG
    return retval;
}

LRESULT CALLBACK window_proc(HWND handle, UINT msg, WPARAM w_param, LPARAM l_param) {
    switch (msg) {
        case WM_CREATE: {
            dev_context = GetDC(handle);
            setup_pxformat(dev_context);

            gl_rendercontext = wglCreateContext(dev_context);
            if (gl_rendercontext == NULL) MessageBox(handle, languages[curr_language].err_opengl, noooo, MB_OK);
            wglMakeCurrent(dev_context, gl_rendercontext);
            GetClientRect(handle, &client_rect);
            break;
        } case WM_QUIT:
          case WM_CLOSE: 
          case WM_DESTROY: {
            gameon = false;
            wglMakeCurrent(NULL, NULL);
            wglDeleteContext(gl_rendercontext);
            DestroyWindow(handle);
            PostQuitMessage(0);
            return 0;
        } case WM_KEYDOWN: {
            lastkeypressed = w_param;
            inputs_key_p1[INP_ANYKEY].pressed = true;
            // if (inputs_key_p1[INP_ANYKEY].down)
            //     inputs_key_p1[INP_ANYKEY].pressed = false;
            // else inputs_key_p1[INP_ANYKEY].pressed = true;
            // inputs_key_p1[INP_ANYKEY].down = true;
            break;
        } case WM_MOVING: {
            if (!(curr_scene == &sc_game1p || curr_scene == &sc_title)) break;
            render_clear();
            char t[] = "PARA UN CACHO";
            text_render(WIN_WIDTH / 2 - (lstrlen(t) * text_spacingx) / 1.75, WIN_HEIGHT / 2 - text_spacingy / 2, t);
            render();
            break;
        } case WM_TIMER: {
            timers[w_param] = true;
            if (timers[TIMER_SFXCUT]) {
                IDirectSoundBuffer_Stop(sfx_buffer);
                timer_kill(TIMER_SFXCUT);
            }
            break;
        } default: break;
    }

    return DefWindowProc(handle, msg, w_param, l_param);
}

void setup_pxformat(HDC _dev_context) {
    PIXELFORMATDESCRIPTOR pxformat_desc = {
        .nSize        = sizeof(PIXELFORMATDESCRIPTOR),
        .nVersion     = 1,
        .dwFlags      = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL |
                        PFD_GENERIC_FORMAT | PFD_GENERIC_ACCELERATED |
                        PFD_DOUBLEBUFFER   | PFD_SWAP_LAYER_BUFFERS,
        .iPixelType   = PFD_TYPE_RGBA,
        .cColorBits   = 24,
        .cAccumBits   = 0,
        .cDepthBits   = 1,
        .cStencilBits = 0
    };

    int px_format = ChoosePixelFormat(_dev_context, &pxformat_desc);

    SetPixelFormat(_dev_context, px_format, &pxformat_desc);
}

//  =======================
//  ||...................||
//  ||.....T.I.M.E.R.....||
//  ||.....T.I.M.E.R.....||
//  ||.....T.I.M.E.R.....||
//  ||...................||
//  =======================

void timer_set(uintptr_t id, uint32_t milliseconds) {
    SetTimer(win_handle, id, milliseconds, NULL);
}

void timer_kill(uintptr_t id) {
    KillTimer(win_handle, id);
}

//void deltatime_start() {
//    QueryPerformanceCounter(&p);
//    frame_start = p.HighPart + p.LowPart;
//}
//
//void deltatime_end() {
//    QueryPerformanceCounter(&p);
//    frame_end = p.HighPart + p.LowPart;
//}

void functime_start() {
    QueryPerformanceCounter(&p);
    func_start = p.HighPart + p.LowPart;
}

void functime_end() {
    QueryPerformanceCounter(&p);
    func_start = p.HighPart + p.LowPart;
}

// Code copypasted from https://zetcode.com/gui/winapi/datetime/
// Credit where credit is due.
// I was tired and didn't wanna do this shi myself, ok?

#define WINDOWS_TICKS_PER_SEC 10000000
#define EPOCH_DIFFERENCE      11644473600LL

void seed_set() {
	FILETIME ft = {0};

	GetSystemTimeAsFileTime(&ft);

    LARGE_INTEGER li = {0};

    li.LowPart 	= ft.dwLowDateTime;
    li.HighPart = ft.dwHighDateTime;

    int64_t hns = li.QuadPart;

    seed = hns / WINDOWS_TICKS_PER_SEC - EPOCH_DIFFERENCE;

    for (int8_t i = 0; i < 2; i++) {
        text_render(0, 0, languages[curr_language].ram_ok);
        render();
    }
}

//  =======================
//  ||...................||
//  ||......C..M..D......||
//  ||......C..M..D......||
//  ||......C..M..D......||
//  ||...................||
//  =======================

#ifdef DEBUG
void draw_f(int x, int y, const char* text, int buf_size, ...) {
    {
        COORD position = {x, y};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
    }

    va_list args;
    va_start(args, buf_size);

    char dest[buf_size];

    wsprintf(dest, text, *args);

    va_end(args);

    WriteConsole (
        GetStdHandle(STD_OUTPUT_HANDLE), // Handle to console
        dest,
        buf_size,
        NULL,
        NULL
    );
}

void clear_buf() { // Works by writing all blank characters to the console window.
    COORD start     = {0,0};
    DWORD num_chars = 0;

    FillConsoleOutputCharacter (
        GetStdHandle(STD_OUTPUT_HANDLE), // Handle to console
        ' ',                             // Blank character
        CMD_WIDTH * CMD_HEIGHT,          // Amount of cells to fill
        start,                           // Where to start
        &num_chars                       // Pointer to variable with number of chars written
    );

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), start);
}

#endif // DEBUG